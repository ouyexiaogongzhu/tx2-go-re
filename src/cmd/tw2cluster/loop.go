package main

import (
	"fmt"
	"os"
	"os/signal"
	"path/filepath"
	"syscall"
	"time"

	"tx2/cmd/svclib"
	"tx2/internal/config"
	"tx2/internal/logg"
)

func termSignal() syscall.Signal { return syscall.SIGTERM }
func killSignal() syscall.Signal { return syscall.SIGKILL }

func defaultPortsXML() string { return svclib.PortsXML("") }

// cmdRun is the supervisor entry (main.cmdRun, decompile-verified):
//
//	acquireLock(run/tw2cluster.lock) → newLogger → defer unlock →
//	os.Remove(run/tw2cluster.halt) → loadCfg (env) → newSup →
//	signal.Notify(SIGINT/SIGTERM) → go signal-watcher (logs
//	"收到退出信号…" then closes done) → go probe/stat loop → Sup.Run →
//	<-done → os.Remove(halt) → unlock.
func cmdRun(tp *topo, conf string) {
	lockPath := filepath.Join(svclib.EnsureDir("run"), "tw2cluster.lock")
	unlock, err := acquireLock(lockPath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "❌ %v\n", err)
		os.Exit(1)
	}
	defer unlock()

	lg := logg.New("tw2cluster", true, filepath.Join(svclib.EnsureDir("log"), "tw2cluster.log"))
	svclib.EmitManifest(lg, "tw2cluster", "none", "")
	haltPath := filepath.Join(svclib.EnsureDir("run"), "tw2cluster.halt")
	_ = os.Remove(haltPath)

	c := loadCfg()
	ini := loadCfgIni(conf)
	sup := newSup(c, tp, ini, lg)

	// Export topo endpoints so children resolve registry/db without ports.xml
	// path assumptions.
	_ = os.Setenv("TW2_REGISTRY_ADDR", tp.registry)
	_ = os.Setenv("TW2_DB_ADDR", tp.db)
	for _, kv := range ini.Env {
		_ = os.Setenv(kv[0], kv[1])
	}
	_ = config.EnvWarnings()

	sig := make(chan os.Signal, 2)
	signal.Notify(sig, syscall.SIGINT, syscall.SIGTERM)
	done := make(chan struct{})
	go func() {
		<-sig
		lg.Info("☑R386 收到退出信号，通知监督循环收尾（子进程**不会**被杀，交给 halt/下次 run）")
		close(done)
	}()

	sup.Run(lg, done)
	<-done
	_ = os.Remove(haltPath)
}

// Run is the supervisor main loop (Sup.Run): adopt → bootstrap (unless
// AUTOSTART=0) → tick every cfg.tickMS until done.
func (s *Sup) Run(lg *logg.Logger, done <-chan struct{}) {
	s.adoptRunning()
	lg.Infof("☑R386 集群自动管理器启动：root=%s registry=%s db=%s maps=%d",
		svclib.Root(), s.topo.registry, s.topo.db, len(s.topo.maps))
	lg.Infof("☑R386 参数：体检 %dms · 宽限 %dms · 失败阈值 %d · 重启上限 %d · 退避 %d→%dms · 启动间隔 %dms",
		s.tickMS, s.graceMS, s.probeFailN, s.maxRestarts, s.backoffMS, s.backoffMaxMS, s.startGapMS)
	if !s.autostart {
		lg.Info("☑R386 【AUTOSTART=0】只监视、不主动拉活 —— 现状保留")
	} else {
		s.bootstrap()
	}
	ticker := time.NewTicker(time.Duration(s.tickMS) * time.Millisecond)
	defer ticker.Stop()
	statTicker := time.NewTicker(time.Duration(s.statMS) * time.Millisecond)
	defer statTicker.Stop()
	statJSONTicker := time.NewTicker(statJSONMS)
	defer statJSONTicker.Stop()
	for {
		select {
		case <-done:
			lg.Info("☑R386 管理器退出（进程**不会**跟着退 —— 子进程继续运行）")
			return
		case now := <-ticker.C:
			s.tick(now)
		case <-statTicker.C:
			lg.Infof("☑R386 stat: %s", s.statusString())
		case <-statJSONTicker.C:
			lg.Infof("stat-json %s", s.statJSON())
		}
	}
}

// acquireLock creates run/tw2cluster.lock exclusively (2 attempts, then the
// holder is considered stale when its pid is gone) and returns the unlock func
// (main.acquireLock: os.OpenFile O_CREATE|O_EXCL|O_RDWR 0644, writes pid).
func acquireLock(path string) (func(), error) {
	if err := os.MkdirAll(filepath.Dir(path), 0o755); err != nil {
		return nil, fmt.Errorf("建 run 目录失败: %w", err)
	}
	var f *os.File
	var err error
	for attempt := 0; attempt < 2; attempt++ {
		f, err = os.OpenFile(path, os.O_CREATE|os.O_EXCL|os.O_RDWR, 0o644)
		if err == nil {
			break
		}
		// Stale lock? Reap when the recorded pid is dead.
		if b, rerr := os.ReadFile(path); rerr == nil {
			var pid int
			if _, e := fmt.Sscanf(string(b), "%d", &pid); e == nil && !pidAlive(pid) {
				_ = os.Remove(path)
				continue
			}
		}
		if attempt == 0 {
			time.Sleep(200 * time.Millisecond)
		}
	}
	if err != nil {
		return nil, fmt.Errorf("tw2cluster 已在运行（lock %s）: %w", path, err)
	}
	fmt.Fprintf(f, "%d\n", os.Getpid())
	_ = f.Close()
	return func() { _ = os.Remove(path) }, nil
}

func pidAlive(pid int) bool {
	p, err := os.FindProcess(pid)
	if err != nil {
		return false
	}
	return p.Signal(syscall.Signal(0)) == nil
}

// cmdList prints the boot order and dependency graph (main.cmdList):
// "工程根：%s / 注册中心：%s / 数据库：%s" + "启动顺序与依赖图（共 %d 个）".
func cmdList(tp *topo, conf string) {
	ini := loadCfgIni(conf)
	fmt.Printf("工程根：%s\n注册中心：%s\n数据库：%s\n", svclib.Root(), tp.registry, tp.db)
	if len(ini.Services) == 0 {
		fmt.Println("（未启用 —— 各进程各开本地库）")
		fmt.Println()
	}
	fmt.Printf("\n启动顺序与依赖图（共 %d 个）：\n", len(ini.Enabled()))
	for i, svc := range ini.Enabled() {
		deps := depsFor(svc.Name)
		d := "-"
		if len(deps) > 0 {
			d = joinDeps(deps)
		}
		fmt.Printf("%2d. %-10s exe=%-18s args=%-16s deps=%s\n",
			i+1, svc.Name, svc.Exe, joinArgs(svc.Args), d)
	}
}

func joinDeps(deps []string) string {
	out := ""
	for i, d := range deps {
		if i > 0 {
			out += ","
		}
		out += d
	}
	return out
}

func joinArgs(args []string) string {
	out := ""
	for i, a := range args {
		if i > 0 {
			out += " "
		}
		out += a
	}
	return out
}

// cmdStopAll stops the whole roster (main.cmdStopAll → Sup.halt semantics:
// halt marker, reverse-order SIGTERM, grace, SIGKILL).
func cmdStopAll(tp *topo, conf string) {
	ini := loadCfgIni(conf)
	c := loadCfg()
	sup := newSup(c, tp, ini, logg.New("tw2cluster", true, ""))
	sup.adoptRunning()
	sup.halt()
}

// cmdStatus renders per-service state (main.cmdStatus).
func cmdStatus(tp *topo, conf string) {
	ini := loadCfgIni(conf)
	c := loadCfg()
	sup := newSup(c, tp, ini, logg.New("tw2cluster", true, ""))
	sup.adoptRunning()
	fmt.Println(sup.statusString())
}

// cmdCheck runs the endpoint health check (main.cmdCheck): registry, db and
// every live child's expected endpoint via probeAll.
func cmdCheck(tp *topo, conf string) {
	ini := loadCfgIni(conf)
	c := loadCfg()
	sup := newSup(c, tp, ini, logg.New("tw2cluster", true, ""))
	sup.adoptRunning()
	verdict := probeAll(tp, sup, c)
	fmt.Println(verdict)
}

// cmdProbe probes the registry/db/map endpoints and prints verdicts
// (main.cmdProbe → probeVerdict: up/down counts + uptime ratio).
func cmdProbe(tp *topo, conf string) {
	c := loadCfg()
	fmt.Printf("registry %s: %s\n", tp.registry, verdictOf(probeTCP(tp.registry, c.probeTimeoutMS)))
	fmt.Printf("db %s: %s\n", tp.db, verdictOf(probeTCP(tp.db, c.probeTimeoutMS)))
	fmt.Printf("login udp %d: %s\n", tp.login, verdictOf(probeUDP(tp.login)))
	fmt.Printf("baseapp udp %d: %s\n", tp.baseapp, verdictOf(probeUDP(tp.baseapp)))
	for _, m := range tp.maps {
		fmt.Printf("map-%d udp %d: %s\n", m.Space, m.Port, verdictOf(probeUDP(m.Port)))
	}
}

func verdictOf(up bool) string {
	if up {
		return "✓ up"
	}
	return "✗ down"
}
