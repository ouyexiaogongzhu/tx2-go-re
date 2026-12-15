package main

import (
	"fmt"
	"os"
	"strings"
	"sync"
	"time"

	"tx2/cmd/svclib"
	"tx2/internal/config"
)

// Sup supervises the boot-set children (main.newSup / main.(*Sup)).
type Sup struct {
	cfg  *svclib.Conf
	topo *topo

	mu     sync.Mutex
	children map[string]*child
	order    []string
	halted  bool

	startGapMS int
	maxRestarts int
	probeFailN  int
	probeTimeoutMS int
	backoffMaxMS int
	fatalRetryMS int
	graceMS      int
}

type child struct {
	name      string
	exe       string
	args      []string
	restarts  int
	lastStart time.Time
	dead      bool
}

// newSup builds the supervisor from conf + topo, honoring the env knobs
// recovered from symbols-tw2cluster.txt.
func newSup(cfg *svclib.Conf, tp *topo) *Sup {
	s := &Sup{
		cfg:            cfg,
		topo:           tp,
		children:       map[string]*child{},
		startGapMS:     svclib.EnvInt("TW2_CLUSTER_START_GAP_MS", 250),
		maxRestarts:    svclib.EnvInt("TW2_CLUSTER_MAX_RESTARTS", 5),
		probeFailN:     svclib.EnvInt("TW2_CLUSTER_PROBE_FAIL_N", 3),
		probeTimeoutMS: svclib.EnvInt("TW2_CLUSTER_PROBE_TIMEOUT_MS", 1000),
		backoffMaxMS:   svclib.EnvInt("TW2_CLUSTER_BACKOFF_MAX_MS", 15000),
		fatalRetryMS:   svclib.EnvInt("TW2_CLUSTER_FATAL_RETRY_MS", 30000),
		graceMS:        svclib.EnvInt("TW2_CLUSTER_GRACE_MS", 2000),
	}
	return s
}

// bootstrap spawns the ordered boot set: dbmgr first, then gate, then the
// ports.xml map roster (map-<space>), then game/chat/team/actcode/gm.
func (s *Sup) bootstrap() {
	// Export topo endpoints so children resolve registry/db without ports.xml
	// path assumptions.
	_ = os.Setenv("TX2_REGISTRY_ADDR", s.topo.registry)
	_ = os.Setenv("TX2_DB_ADDR", s.topo.db)

	// dbmgr + gate + roster services from cluster.ini. A [map] section is a
	// template for the ports.xml map roster, not a process of its own.
	mapExe := ""
	mapArgs := []string(nil)
	for _, svc := range s.cfg.Enabled() {
		if svc.Name == "map" {
			mapExe, mapArgs = svc.Exe, svc.Args
			continue
		}
		s.spawn(svc.Name, svc.Exe, svc.Args)
		svclib.SleepMS(s.startGapMS)
	}

	// Map spaces from ports.xml that have no explicit [map-N] section.
	have := map[string]bool{}
	for _, svc := range s.cfg.Enabled() {
		have[svc.Name] = true
	}
	if mapExe == "" {
		mapExe = "bin/tw2map"
	}
	for _, m := range s.topo.maps {
		name := fmt.Sprintf("map-%d", m.Space)
		if have[name] {
			continue
		}
		args := mapArgs
		if len(args) == 0 {
			args = []string{"--space", fmt.Sprint(m.Space)}
		} else {
			// template args: replace any --space <n> value.
			args = append([]string(nil), args...)
			for i := 0; i < len(args)-1; i++ {
				if args[i] == "--space" {
					args[i+1] = fmt.Sprint(m.Space)
				}
			}
		}
		s.spawn(name, mapExe, args)
		svclib.SleepMS(s.startGapMS)
	}
}

func findSvc(c *svclib.Conf, name string) (svclib.Svc, bool) {
	for _, s := range c.Services {
		if s.Name == name {
			return s, true
		}
	}
	return svclib.Svc{}, false
}

// spawn starts one child and records it (main.(*Sup).spawn).
func (s *Sup) spawn(name, exe string, args []string) {
	env := s.cfg.ChildEnv()
	// Per-child HTTP/GM console ports so map-N processes don't collide on the
	// server defaults (18081/18082). gate keeps the defaults.
	if len(name) > 4 && name[:4] == "map-" {
		var space int
		if _, err := fmt.Sscanf(name, "map-%d", &space); err == nil {
			env = append(env,
				fmt.Sprintf("TX2_HTTP_ADDR=127.0.0.1:%d", 18100+space),
				fmt.Sprintf("TX2_GM_ADDR=127.0.0.1:%d", 18200+space))
		}
	}
	proc, err := svclib.Spawn(name, exe, args, env, os.Stdout)
	if err != nil {
		fmt.Fprintf(os.Stdout, "[tw2cluster] spawn %s: %v\n", name, err)
		return
	}
	s.mu.Lock()
	s.children[name] = &child{name: name, exe: exe, args: args, lastStart: time.Now()}
	s.order = append(s.order, name)
	s.mu.Unlock()
	fmt.Fprintf(os.Stdout, "[tw2cluster] spawned %s pid=%d exe=%s args=%s\n", name, proc.Pid, exe, strings.Join(args, " "))
}

// procAlive reports child liveness via run/<name>.pid (main.procAlive).
func (s *Sup) procAlive(name string) bool {
	return svclib.ProcAlive(name)
}

// halt writes the run/halt marker and SIGTERMs every child in reverse order
// (一键关闭 semantics: tw2ctl stop → halt file → graceful children).
func (s *Sup) halt() {
	s.mu.Lock()
	if s.halted {
		s.mu.Unlock()
		return
	}
	s.halted = true
	order := append([]string(nil), s.order...)
	s.mu.Unlock()

	_ = os.WriteFile(svclib.HaltPath(), []byte(fmt.Sprint(time.Now().UnixMilli())+"\n"), 0o644)
	fmt.Fprintf(os.Stdout, "[tw2cluster] halting %d children (shutdown_ms=%d)\n", len(order), s.cfg.ShutdownMS)
	for i := len(order) - 1; i >= 0; i-- {
		name := order[i]
		if err := svclib.Signal(name, termSignal()); err != nil {
			fmt.Fprintf(os.Stdout, "[tw2cluster] halt %s: %v\n", name, err)
			continue
		}
		fmt.Fprintf(os.Stdout, "[tw2cluster] SIGTERM → %s\n", name)
	}
	// grace, then SIGKILL stragglers.
	deadline := time.Now().Add(time.Duration(s.cfg.ShutdownMS) * time.Millisecond)
	for time.Now().Before(deadline) {
		alive := 0
		for _, name := range order {
			if s.procAlive(name) {
				alive++
			}
		}
		if alive == 0 {
			break
		}
		time.Sleep(100 * time.Millisecond)
	}
	for _, name := range order {
		if s.procAlive(name) {
			_ = svclib.Signal(name, killSignal())
			fmt.Fprintf(os.Stdout, "[tw2cluster] SIGKILL → %s\n", name)
		}
		svclib.RemovePid(name)
	}
	_ = os.Remove(svclib.HaltPath())
	fmt.Fprintf(os.Stdout, "[tw2cluster] halt done\n")
}

// statusString renders the roster for logging (main.evalHealth input).
func (s *Sup) statusString() string {
	s.mu.Lock()
	defer s.mu.Unlock()
	var b strings.Builder
	for _, name := range s.order {
		c := s.children[name]
		state := "dead"
		if s.procAlive(name) {
			state = "alive"
		}
		fmt.Fprintf(&b, "%s=%s(r%d) ", name, state, c.restarts)
	}
	return strings.TrimSpace(b.String())
}

// ensureEnv exports the cluster env block into this process too so probe and
// children agree.
func (s *Sup) ensureEnv() {
	for _, kv := range s.cfg.Env {
		_ = os.Setenv(kv[0], kv[1])
	}
	_ = config.EnvWarnings()
}
