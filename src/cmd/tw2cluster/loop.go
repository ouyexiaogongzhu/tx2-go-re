package main

import (
	"fmt"
	"os"
	"os/signal"
	"syscall"
	"time"

	"tx2/cmd/svclib"
)

func termSignal() syscall.Signal { return syscall.SIGTERM }
func killSignal() syscall.Signal { return syscall.SIGKILL }

// cmdRun is the supervisor entry (main.cmdRun).
func cmdRun(confPath, portsXML string) {
	cfg, err := loadCfg(confPath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "tw2cluster: %v\n", err)
		os.Exit(1)
	}
	tp := loadTopo(portsXML)
	sup := newSup(cfg, tp)
	sup.ensureEnv()

	fmt.Fprintf(os.Stdout, "[tw2cluster] %s root=%s conf=%s\n", svclib.Version, svclib.Root(), cfg.Path)
	fmt.Fprintf(os.Stdout, "[tw2cluster] registry=%s db=%s login=%d baseapp=%d gm=%d maps=%d\n",
		tp.registry, tp.db, tp.login, tp.baseapp, tp.gm, len(tp.maps))

	sup.bootstrap()

	// Supervise until signal.
	sig := make(chan os.Signal, 1)
	signal.Notify(sig, syscall.SIGINT, syscall.SIGTERM)

	tick := time.NewTicker(500 * time.Millisecond)
	defer tick.Stop()
	probeTick := time.NewTicker(2 * time.Second)
	defer probeTick.Stop()

	fails := map[string]int{}
	for {
		select {
		case <-sig:
			sup.halt()
			return
		case <-tick.C:
			sup.mu.Lock()
			names := append([]string(nil), sup.order...)
			kids := sup.children
			sup.mu.Unlock()
			for _, name := range names {
				c := kids[name]
				if sup.procAlive(name) {
					fails[name] = 0
					continue
				}
				if c == nil || c.dead {
					continue
				}
				fails[name]++
				if fails[name] < sup.probeFailN {
					continue
				}
				// Restart with backoff up to maxRestarts.
				if c.restarts >= sup.maxRestarts {
					c.dead = true
					fmt.Fprintf(os.Stdout, "[tw2cluster] %s: max restarts (%d) reached, giving up\n", name, sup.maxRestarts)
					continue
				}
				backoff := time.Duration(sup.backoffMaxMS) * time.Millisecond
				if c.restarts > 0 {
					bo := backoff / 2
					if bo < time.Second {
						bo = time.Second
					}
					backoff = bo
				}
				c.restarts++
				fmt.Fprintf(os.Stdout, "[tw2cluster] %s: crashed, restart #%d in %s\n", name, c.restarts, backoff)
				go func(name string, c *child, d time.Duration) {
					time.Sleep(d)
					sup.spawn(name, c.exe, c.args)
				}(name, c, backoff)
				fails[name] = 0
			}
		case <-probeTick.C:
			health := probeAll(sup.topo, sup)
			fmt.Fprintf(os.Stdout, "[tw2cluster] health: %s | %s\n", health, sup.statusString())
		}
	}
}
