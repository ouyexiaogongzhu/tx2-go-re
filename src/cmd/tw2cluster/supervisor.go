package main

import (
	"context"
	"fmt"
	"os"
	"path/filepath"
	"strings"
	"sync"
	"time"

	"go.opentelemetry.io/otel/attribute"
	"go.opentelemetry.io/otel/codes"

	"tx2/cmd/svclib"
	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/logg"
	"tx2/internal/obstrace"
)

// Sup supervises the boot-set children. Decompile-verified round 6B
// (extract/decompiled/tw2cluster--Sup.*.c):
//
//   - Sup embeds the env cfg inline (Sup.Run logs "参数：体检 %dms · 宽限 %dms ·
//     失败阈值 %d …" straight from the embedded fields).
//   - Run: adoptRunning → (autostart ? bootstrap : log AUTOSTART=0) →
//     ticker(cfg.tickMS) loop of tick(); on signal logs
//     "管理器退出（进程**不会**跟着退 —— …" and returns.
//   - bootstrap: snapshot registry, walk svcStates in dep order; skip running,
//     spawn when depsReady (sleep cfg.startGapMS between spawns), else log
//     "[SKIP] %s 的依赖还没就绪 → 留给监督循环".
//   - tick: ensureNode (registry link) → snapshot → noteRegFlip → probeTick →
//     per-svc evalHealth → decide/decideUp/decideDown with breaker + backoff.
type Sup struct {
	cfg // embedded env knobs (tickMS, graceMS, unhealthyN, backoffMS, backoffMaxMS,
	// windowS, maxRestarts, fatalRetryMS, startGapMS, statMS, autostart,
	// probeTimeoutMS, probeFailN, beatStaleMS)

	mu       sync.Mutex
	svcs     []*svcState
	byName   map[string]*svcState
	ini      *svclib.Conf
	topo     *topo
	lg       *logg.Logger
	node     *cluster.Node
	ticks    int64
	lastBeat time.Time
}

type svcState struct {
	Name     string
	Kind     cluster.Kind
	Exe      string
	Args     []string
	Deps     []string
	Running  bool
	PID      int
	Restarts int
	LastUp   time.Time
	Fails    int
	Dead     bool
}

func (s *svcState) label() string { return s.Name }

func (s *svcState) running() bool {
	if s.Running && s.PID > 0 {
		return svclib.ProcAddr(s.Name, s.PID)
	}
	return svclib.ProcAlive(s.Name)
}

func (s *svcState) uptime() time.Duration {
	if s.LastUp.IsZero() {
		return 0
	}
	return time.Since(s.LastUp)
}

// newSup builds the supervisor (main.newSup): svcStates come from the ini
// roster plus the ports.xml map list, sorted by dependency order.
func newSup(c *cfg, tp *topo, ini *svclib.Conf, lg *logg.Logger) *Sup {
	s := &Sup{cfg: *c, ini: ini, topo: tp, lg: lg, byName: map[string]*svcState{}}
	seen := map[string]bool{}
	add := func(name string, kind cluster.Kind, exe string, args []string, deps []string) {
		if seen[name] {
			return
		}
		seen[name] = true
		st := &svcState{Name: name, Kind: kind, Exe: exe, Args: args, Deps: deps}
		s.svcs = append(s.svcs, st)
		s.byName[name] = st
	}
	// Roster from cluster.ini sections (dbmgr/gate/map-N/game/chat/team/actcode/gm).
	for _, svc := range ini.Enabled() {
		kind := kindFor(svc.Name)
		add(svc.Name, kind, svc.Exe, svc.Args, depsFor(svc.Name))
	}
	// G12: per-zone gates from cluster.ini [zoneN] sections. Zone 1 is the
	// plain [gate] service (ports.xml login/baseapp); zones 2..N spawn one
	// tw2gate process each, binding the zone's own port pair
	// (ORIG server.ini: 32200 stepping 40 per zone).
	hasGate := false
	for _, svc := range ini.Services {
		if svc.Name == "gate" && svc.Enable {
			hasGate = true
		}
	}
	for _, z := range ini.Zones {
		if !z.Enable {
			continue
		}
		if z.No == 1 && hasGate {
			continue // [gate] already serves zone 1
		}
		name := fmt.Sprintf("zone-%d", z.No)
		space := z.Space
		if space == 0 {
			space = uint32(z.No)
		}
		exe := z.Exe
		if exe == "" {
			exe = "bin/tw2gate"
		}
		args := z.Args
		if len(args) == 0 {
			args = []string{"--space", fmt.Sprint(space), "--name", name}
		}
		add(name, cluster.KindGate, exe, args, []string{"dbmgr"})
	}
	// Map spaces from ports.xml without an explicit [map-N] section.
	mapExe, mapArgs := "bin/tw2map", []string(nil)
	if svc, ok := findSvc(ini, "map"); ok {
		mapExe, mapArgs = svc.Exe, svc.Args
	}
	for _, m := range tp.maps {
		name := fmt.Sprintf("map-%d", m.Space)
		if seen[name] {
			continue
		}
		args := mapArgs
		if len(args) == 0 {
			args = []string{"--space", fmt.Sprint(m.Space)}
		} else {
			args = append([]string(nil), args...)
			for i := 0; i < len(args)-1; i++ {
				if args[i] == "--space" {
					args[i+1] = fmt.Sprint(m.Space)
				}
			}
		}
		add(name, cluster.KindMap, mapExe, args, []string{"dbmgr", "gate"})
	}
	// Dependency-order sort (newSup sort.Slice): stable by dep rank.
	rank := func(st *svcState) int {
		switch {
		case st.Name == "dbmgr":
			return 0
		case st.Name == "gate", strings.HasPrefix(st.Name, "zone-"):
			return 1
		case strings.HasPrefix(st.Name, "map-"):
			return 2
		case st.Name == "game":
			return 3
		case st.Name == "chat", st.Name == "team", st.Name == "actcode":
			return 4
		case st.Name == "gm":
			return 5
		default:
			return 6
		}
	}
	for i := 1; i < len(s.svcs); i++ {
		for j := i; j > 0 && rank(s.svcs[j]) < rank(s.svcs[j-1]); j-- {
			s.svcs[j], s.svcs[j-1] = s.svcs[j-1], s.svcs[j]
		}
	}
	return s
}

func kindFor(name string) cluster.Kind {
	base := name
	if i := strings.Index(name, "-"); i > 0 {
		base = name[:i]
	}
	switch base {
	case "dbmgr":
		return cluster.KindDBMgr
	case "gate", "zone":
		return cluster.KindGate
	case "map":
		return cluster.KindMap
	case "game":
		return cluster.KindGame
	case "chat":
		return cluster.KindChat
	case "team":
		return cluster.KindTeam
	case "actcode":
		return cluster.KindActCode
	case "gm":
		return cluster.KindGM
	default:
		return cluster.KindServer
	}
}

func depsFor(name string) []string {
	switch {
	case name == "dbmgr":
		return nil
	case name == "gate":
		return []string{"dbmgr"}
	case strings.HasPrefix(name, "map-"):
		return []string{"dbmgr", "gate"}
	case name == "game", name == "chat", name == "team", name == "actcode":
		return []string{"dbmgr", "gate"}
	case name == "gm":
		return []string{"dbmgr"}
	default:
		return []string{"dbmgr"}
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

// adoptRunning marks already-running children (run/<name>.pid) as up instead
// of respawning them (Sup.adoptRunning; Run logs "…没有 pid 文件（从未…）"
// when the roster is empty).
func (s *Sup) adoptRunning() {
	s.mu.Lock()
	defer s.mu.Unlock()
	for _, st := range s.svcs {
		if pid, err := svclib.ReadPid(st.Name); err == nil && svclib.ProcAddr(st.Name, pid) {
			st.Running = true
			st.PID = pid
			st.LastUp = time.Now()
		}
	}
}

// bootstrap spawns the roster in dependency order (Sup.bootstrap).
func (s *Sup) bootstrap() {
	s.lg.Info("☑R386 按依赖序拉起 …")
	s.mu.Lock()
	states := append([]*svcState(nil), s.svcs...)
	s.mu.Unlock()
	started := 0
	for _, st := range states {
		if st.running() {
			continue
		}
		if !s.depsReady(st) {
			s.lg.Infof("☑R386 [SKIP] %s 的依赖还没就绪 → 留给监督循环", st.label())
			continue
		}
		if s.spawn(st, time.Now()) {
			started++
			time.Sleep(time.Duration(s.startGapMS) * time.Millisecond)
		}
	}
	s.lg.Infof("☑R386 首轮拉起 %d 个服务（其余等监督循环）根=%s", started, svclib.Root())
}

func (s *Sup) depsReady(st *svcState) bool {
	for _, d := range st.Deps {
		dep, ok := s.byName[d]
		if !ok {
			continue // dep not in roster: don't block
		}
		if !dep.running() && !dep.Dead {
			return false
		}
	}
	return true
}

// spawn starts one child and records it (Sup.spawn → svclib.Spawn writes
// run/<name>.pid; buildEnv layers the ini [env] block + per-map ports).
func (s *Sup) spawn(st *svcState, now time.Time) bool {
	env := s.ini.ChildEnv()
	if strings.HasPrefix(st.Name, "map-") {
		var space int
		if _, err := fmt.Sscanf(st.Name, "map-%d", &space); err == nil {
			env = append(env,
				fmt.Sprintf("TW2_HTTP_ADDR=127.0.0.1:%d", 18100+space),
				fmt.Sprintf("TW2_GM_ADDR=127.0.0.1:%d", 18200+space))
		}
	}
	// G12: per-zone gates bind their own login/base port pair (ORIG
	// server.ini zones: 32200 stepping 40) plus their own HTTP/GM addrs so
	// the zone processes do not fight the main gate for 18091/18092.
	if strings.HasPrefix(st.Name, "zone-") {
		var no int
		if _, err := fmt.Sscanf(st.Name, "zone-%d", &no); err == nil {
			port := 32200 + 40*(no-1)
			base := port + 1
			space := uint32(no)
			for _, z := range s.ini.Zones {
				if z.No == no {
					if z.Port > 0 {
						port = z.Port
					}
					if z.Base > 0 {
						base = z.Base
					}
					if z.Space > 0 {
						space = z.Space
					}
					break
				}
			}
			ip := s.topo.publicIP
			if ip == "" {
				ip = "0.0.0.0"
			}
			env = append(env,
				fmt.Sprintf("TW2_ZONE=%d", no),
				fmt.Sprintf("TW2_ZONE_SPACE=%d", space),
				fmt.Sprintf("TW2_LOGIN_ADDR=%s:%d", ip, port),
				fmt.Sprintf("TW2_BASE_ADDR=%s:%d", ip, base),
				fmt.Sprintf("TW2_HTTP_ADDR=127.0.0.1:%d", 18500+no),
				fmt.Sprintf("TW2_GM_ADDR=127.0.0.1:%d", 18600+no))
		}
	}
	// OBS-L5 (span-local-sink): lifecycle span per child (re)spawn — the
	// supervisor's own visibility; event-frequency, so no sampling concern.
	_, span := obstrace.StartSpan(context.Background(), "sup.spawn",
		attribute.String("tx2.svc", st.Name))
	proc, err := svclib.Spawn(st.Name, st.Exe, st.Args, env, os.Stdout)
	if err != nil {
		span.SetStatus(codes.Error, "spawn_fail")
		span.End()
		s.lg.Errorf("spawn %s", err)
		return false
	}
	span.SetAttributes(attribute.Int("tx2.pid", proc.Pid))
	span.End()
	s.mu.Lock()
	st.Running = true
	st.PID = proc.Pid
	st.LastUp = now
	st.Fails = 0
	s.mu.Unlock()
	s.lg.Infof("☑R386 spawned %s pid=%d exe=%s args=%s", st.Name, proc.Pid, st.Exe, strings.Join(st.Args, " "))
	return true
}

// ensureNode keeps the registry link alive (Sup.ensureNode; clusterDialQuiet
// dials without logging when the registry is still booting).
func (s *Sup) ensureNode(now time.Time) {
	if s.node != nil {
		return
	}
	addr := s.topo.registry
	if addr == "" {
		addr = config.RegistryAddr()
	}
	n, err := cluster.Dial(addr, cluster.Hello{Kind: cluster.KindCtl, Name: "tw2cluster", Addr: ""}, s.lg, s.tickMS, nil, nil, nil)
	if err != nil {
		return
	}
	s.node = n
	s.lastBeat = now
}

// tick is the supervisor loop body (Sup.tick): registry upkeep, probes,
// health verdicts and restart decisions.
func (s *Sup) tick(now time.Time) {
	s.ticks++
	s.ensureNode(now)

	s.mu.Lock()
	states := append([]*svcState(nil), s.svcs...)
	s.mu.Unlock()

	for _, st := range states {
		alive := st.running()
		if alive {
			st.Running = true
			st.Fails = 0
			if st.LastUp.IsZero() {
				st.LastUp = now
			}
			continue
		}
		if !st.Running {
			// 51 插曲 (pk-c1a3c201): bootstrap 對依賴未就緒／spawn 失敗嘅服務
			// [SKIP] 留給監督循環，但舊邏輯喺呢度 continue，never-started 服務
			// 永不補拉（殘留進程＋stale pidfile 令 round-1 只起 gate 後全卡死）。
			// running() 已判 false＝pidfile 過期／缺失，無 live 行程認領 →
			// 視為 not-running，交返 decide() 退避補拉；live pidfile 走上面
			// alive 分支照舊只採用，服務發現語義不變。
			if st.Dead {
				continue
			}
			st.Fails++
			if st.Fails < s.probeFailN {
				continue
			}
			s.decide(st, now)
		}
		st.Running = false
		st.Fails++
		if st.Fails < s.probeFailN {
			continue // wait for probeFailN consecutive misses
		}
		s.decide(st, now)
	}
}

// decide applies the restart policy (Sup.decide/decideUp/decideDown,
// Sup.breakerOpen): exponential backoff cfg.backoffMS doubling to
// cfg.backoffMaxMS, up to cfg.maxRestarts; fatal gives up until
// cfg.fatalRetryMS.
func (s *Sup) decide(st *svcState, now time.Time) {
	if st.Dead {
		return
	}
	s.captureCrash(st, now)
	if st.Restarts >= s.maxRestarts {
		st.Dead = true
		s.lg.Infof("☑R386 %s: 重启次数达上限 %d，放弃（等 %dms 人工介入）", st.Name, s.maxRestarts, s.fatalRetryMS)
		svclib.RemovePid(st.Name)
		return
	}
	backoff := time.Duration(s.backoffMS) * time.Millisecond
	for i := 0; i < st.Restarts; i++ {
		backoff *= 2
		if backoff >= time.Duration(s.backoffMaxMS)*time.Millisecond {
			backoff = time.Duration(s.backoffMaxMS) * time.Millisecond
			break
		}
	}
	st.Restarts++
	s.lg.Infof("☑R386 %s: 掉线，%dms 后第 %d/%d 次拉起", st.Name, backoff.Milliseconds(), st.Restarts, s.maxRestarts)
	// OBS-L5 (span-local-sink): the down-leg of the child lifecycle, paired
	// with sup.spawn — one span per crash/restart event.
	_, span := obstrace.StartSpan(context.Background(), "sup.child_down",
		attribute.String("tx2.svc", st.Name),
		attribute.Int("tx2.restarts", st.Restarts))
	span.End()
	go func(st *svcState, d time.Duration) {
		time.Sleep(d)
		s.mu.Lock()
		dead := st.Dead
		s.mu.Unlock()
		if dead {
			return
		}
		s.spawn(st, time.Now())
	}(st, backoff)
}

// halt stops every child in reverse order (cmdStopAll / SIGTERM path):
// run/tw2cluster.halt marker first, SIGTERM, grace, SIGKILL stragglers.
func (s *Sup) halt() {
	s.mu.Lock()
	states := append([]*svcState(nil), s.svcs...)
	s.mu.Unlock()
	_ = os.WriteFile(svclib.HaltPath(), []byte(fmt.Sprint(time.Now().UnixMilli())+"\n"), 0o644)
	s.lg.Infof("☑R386 halting %d children (shutdown_ms=%d)", len(states), s.ini.ShutdownMS)
	for i := len(states) - 1; i >= 0; i-- {
		st := states[i]
		// stopPids covers pid-file pids AND name-matched orphans, so stop
		// can't leak a roster child whose pid file went stale (觀察3).
		for _, pid := range s.stopPids(st) {
			if err := svclib.SignalPid(pid, termSignal()); err != nil {
				s.lg.Errorf("halt %s pid=%d: %v", st.Name, pid, err)
				continue
			}
			s.lg.Infof("☑R386 SIGTERM → %s pid=%d", st.Name, pid)
		}
	}
	deadline := time.Now().Add(time.Duration(s.ini.ShutdownMS) * time.Millisecond)
	for time.Now().Before(deadline) {
		alive := 0
		for _, st := range states {
			alive += len(s.stopPids(st))
		}
		if alive == 0 {
			break
		}
		time.Sleep(100 * time.Millisecond)
	}
	for _, st := range states {
		for _, pid := range s.stopPids(st) {
			_ = svclib.SignalPid(pid, killSignal())
			s.lg.Infof("☑R386 SIGKILL → %s pid=%d", st.Name, pid)
		}
		svclib.RemovePid(st.Name)
	}
	_ = os.Remove(svclib.HaltPath())
	s.lg.Info("☑R386 halt done")
}

// absExe resolves the roster entry's binary the same way svclib.Spawn does
// (relative exe → Root()-joined), so stop's boundary checks compare against
// the path the child actually exec'd.
func (st *svcState) absExe() string {
	exe := st.Exe
	if !filepath.IsAbs(exe) {
		exe = filepath.Join(svclib.Root(), exe)
	}
	return filepath.Clean(exe)
}

// stopPids lists every live pid halt must reap for st: the pid-file pid plus
// any orphan named after the exe. Both lists are bounded to THIS conf by
// /proc/<pid>/exe == the entry's own binary: a pid-file pid whose slot was
// reused by an unrelated process (or a zombie) is skipped, and the name
// sweep only takes pids running this root's exe — another conf's same-named
// service is not ours to kill (#28: machine-wide pgrep -x killed production12
// + relogin12 from one stop).
func (s *Sup) stopPids(st *svcState) []int {
	var out []int
	exe := st.absExe()
	if st.running() {
		if pid, err := svclib.ReadPid(st.Name); err == nil && pid > 0 && svclib.IsExe(pid, exe) {
			out = append(out, pid)
		}
	}
	for _, pid := range svclib.PidsByName(filepath.Base(st.Exe)) {
		if pid == os.Getpid() || !svclib.IsExe(pid, exe) {
			continue
		}
		dup := false
		for _, p := range out {
			if p == pid {
				dup = true
				break
			}
		}
		if !dup {
			out = append(out, pid)
		}
	}
	return out
}

// statusString renders the roster (status/check commands).
func (s *Sup) statusString() string {
	s.mu.Lock()
	defer s.mu.Unlock()
	var b strings.Builder
	for _, st := range s.svcs {
		state := "stopped"
		if st.running() {
			state = fmt.Sprintf("alive pid=%d up=%s r%d", st.PID, st.uptime().Round(time.Second), st.Restarts)
		} else if st.Dead {
			state = "dead"
		}
		fmt.Fprintf(&b, "%s=%s ", st.Name, state)
	}
	return strings.TrimSpace(b.String())
}

var _ = filepath.Join
