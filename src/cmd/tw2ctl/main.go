// Command tw2ctl is the operator CLI (start/stop/status/list; --only map-1).
// Recovered: D:/tx2-go/cmd/tw2ctl/main.go (strings: map-%d, tw2gm.exe, --registry, json:"order").
package main

import "tx2/internal/console"

import (
	"encoding/json"
	"flag"
	"fmt"
	"os"
	"path/filepath"
	"strings"
	"syscall"
	"time"

	"tx2/cmd/svclib"
	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/remotedb"
)

func termSig() syscall.Signal { return syscall.SIGTERM }

// resolveRoot mirrors main.resolveRoot (decompile-verified 6B): when --conf is
// given, root = filepath.Dir(filepath.Dir(filepath.Abs(conf))) — the package
// root two levels above the ini (conf/cluster.ini → root). Otherwise the
// svclib root (exe dir, parent when under bin/).
func resolveRoot(conf string) string {
	if strings.TrimSpace(conf) != "" {
		abs, err := filepath.Abs(conf)
		if err == nil {
			return filepath.Dir(filepath.Dir(abs))
		}
	}
	return svclib.Root()
}

func main() {
	console.Enable("tw2ctl")
	console.StartDisclaimer("tw2ctl")
	if len(os.Args) < 2 {
		usage()
		os.Exit(2)
	}
	cmd := os.Args[1]
	os.Args = append(os.Args[:1], os.Args[2:]...)
	fs := flag.NewFlagSet("tw2ctl "+cmd, flag.ExitOnError)
	confPath := fs.String("conf", "", "cluster.ini path")
	only := fs.String("only", "", "restrict to one service (e.g. map-1)")
	asJSON := fs.Bool("json", false, "json output")
	_ = fs.Parse(os.Args[1:])

	root := resolveRoot(*confPath)
	_ = os.Setenv("TW2_ROOT", root)
	cfgPath2 := *confPath
	if cfgPath2 == "" {
		cfgPath2 = filepath.Join(root, "conf", "cluster.ini")
	}
	cfg, err := svclib.LoadConf(cfgPath2)
	if err != nil {
		fmt.Fprintf(os.Stderr, "tw2ctl: %v\n", err)
		os.Exit(1)
	}

	switch cmd {
	case "list":
		list(cfg, *only, *asJSON)
	case "status":
		status(cfg, *only, *asJSON)
	case "stop":
		stop(cfg, *only)
	case "start":
		start(cfg, *only)
	case "version":
		fmt.Println("tw2ctl", svclib.Version)
	default:
		usage()
		os.Exit(2)
	}
}

func usage() {
	fmt.Println(`usage: tw2ctl <list|status|start|stop> [--conf cluster.ini] [--only map-1] [--json]`)
}

func selected(cfg *svclib.Conf, only string) []svclib.Svc {
	var out []svclib.Svc
	for _, s := range cfg.Enabled() {
		if only != "" && s.Name != only {
			continue
		}
		out = append(out, s)
	}
	return out
}

func list(cfg *svclib.Conf, only string, asJSON bool) {
	svcs := selected(cfg, only)
	if asJSON {
		b, _ := json.Marshal(map[string]interface{}{"order": svcs})
		fmt.Println(string(b))
		return
	}
	for i, s := range svcs {
		fmt.Printf("%d. %s\t%s %s\n", i+1, s.Name, s.Exe, strings.Join(s.Args, " "))
	}
}

func status(cfg *svclib.Conf, only string, asJSON bool) {
	svcs := selected(cfg, only)
	type row struct {
		Name   string `json:"name"`
		Alive  bool   `json:"alive"`
		Pid    int    `json:"pid"`
		Health string `json:"health"`
	}
	var rows []row
	for _, s := range svcs {
		r := row{Name: s.Name}
		if pid, err := svclib.ReadPid(s.Name); err == nil {
			r.Pid = pid
			r.Alive = svclib.ProcAlive(s.Name)
		}
		r.Health = svcHealth(s.Name)
		rows = append(rows, r)
	}
	if asJSON {
		b, _ := json.Marshal(map[string]interface{}{"order": rows})
		fmt.Println(string(b))
		return
	}
	for _, r := range rows {
		state := "stopped"
		if r.Alive {
			state = fmt.Sprintf("alive pid=%d", r.Pid)
		}
		fmt.Printf("%-10s %-18s health=%s\n", r.Name, state, r.Health)
	}
}

func stop(cfg *svclib.Conf, only string) {
	svcs := selected(cfg, only)
	// Reverse order: gm/team/... first, dbmgr last (一键关闭 semantics).
	for i := len(svcs) - 1; i >= 0; i-- {
		s := svcs[i]
		if !svclib.ProcAlive(s.Name) {
			fmt.Printf("[tw2ctl] %s not running\n", s.Name)
			continue
		}
		sendShutdown(s.Name)
		if err := svclib.Signal(s.Name, termSig()); err != nil {
			fmt.Fprintf(os.Stderr, "[tw2ctl] stop %s: %v\n", s.Name, err)
			continue
		}
		fmt.Printf("[tw2ctl] SIGTERM → %s\n", s.Name)
	}
	_ = os.Remove(svclib.HaltPath())
}

func start(cfg *svclib.Conf, only string) {
	svcs := selected(cfg, only)
	env := cfg.ChildEnv()
	for _, s := range svcs {
		if svclib.ProcAlive(s.Name) {
			fmt.Printf("[tw2ctl] %s already running\n", s.Name)
			continue
		}
		proc, err := svclib.Spawn(s.Name, s.Exe, s.Args, env, os.Stdout)
		if err != nil {
			fmt.Fprintf(os.Stderr, "[tw2ctl] start %s: %v\n", s.Name, err)
			continue
		}
		fmt.Printf("[tw2ctl] started %s pid=%d\n", s.Name, proc.Pid)
		svclib.SleepMS(250)
	}
}

// svcHealth probes the service's backing endpoint (main.svcHealthTCP:
// kind registry → config.RegistryAddr, dbmgr/10 → config.DBAddr, else
// remotedb.Dialable on the formatted addr).
func svcHealth(name string) string {
	base := name
	if i := strings.Index(name, "-"); i > 0 {
		base = name[:i]
	}
	switch base {
	case "dbmgr":
		addr := config.DBAddr()
		if addr == "" {
			return "no-db"
		}
		if _, err := remotedb.Dialable(addr); err != nil {
			return "db-down"
		}
		return "db-ok"
	case "gate", "map":
		addr := config.RegistryAddr()
		if addr == "" {
			return "no-registry"
		}
		if _, err := remotedb.Dialable(addr); err != nil {
			return "registry-down"
		}
		return "registry-ok"
	default:
		return "-"
	}
}

// sendShutdown delivers the cluster Shutdown envelope to a service's registry
// address on a best-effort basis (main.sendShutdown).
func sendShutdown(name string) {
	addr := config.RegistryAddr()
	if addr == "" {
		return
	}
	n, err := cluster.Dial(addr, cluster.Hello{Kind: cluster.KindCtl, Name: "tw2ctl", Addr: ""}, nil, 2000, nil, nil, nil)
	if err != nil {
		return
	}
	defer n.Close()
	_ = n.SendEnvelop((&cluster.Shutdown{Reason: name, MS: time.Now().UnixMilli()}).Encode())
}
