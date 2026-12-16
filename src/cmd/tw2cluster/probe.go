package main

import (
	"fmt"
	"net"
	"os"
	"strconv"
	"strings"
	"time"
)

// probeTCP dials addr with the supervisor probe timeout (main.probeTCP;
// evalHealth calls it with the registry addr and cfg.probeTimeoutMS).
func probeTCP(addr string, timeoutMS int) bool {
	nc, err := net.DialTimeout("tcp", addr, time.Duration(timeoutMS)*time.Millisecond)
	if err != nil {
		return false
	}
	_ = nc.Close()
	return true
}

// probeUDP checks a UDP listener by scanning /proc/net/udp for the port
// (a connected UDP dial always succeeds, so it proves nothing).
func probeUDP(port int) bool {
	b, err := os.ReadFile("/proc/net/udp")
	if err != nil {
		return false
	}
	for _, line := range strings.Split(string(b), "\n")[1:] {
		f := strings.Fields(line)
		if len(f) < 3 {
			continue
		}
		i := strings.LastIndex(f[1], ":")
		if i < 0 {
			continue
		}
		if p, err := strconv.ParseInt(f[1][i+1:], 16, 32); err == nil && int(p) == port {
			return true
		}
	}
	return false
}

// probeAll probes the registry, db and every live child's expected endpoint
// (main.probeAll) and returns the health verdict (main.evalHealth).
func probeAll(tp *topo, sup *Sup, c *cfg) string {
	type target struct{ name, addr string }
	type udpTarget struct {
		name string
		port int
	}
	var targets []target
	var udpTargets []udpTarget
	targets = append(targets, target{"registry", tp.registry}, target{"db", tp.db})

	sup.mu.Lock()
	states := append([]*svcState(nil), sup.svcs...)
	sup.mu.Unlock()

	for _, st := range states {
		if !st.running() {
			continue
		}
		switch {
		case st.Name == "dbmgr":
			// registry+db already covered.
		case st.Name == "gate":
			udpTargets = append(udpTargets, udpTarget{name: "gate-login", port: tp.login},
				udpTarget{name: "gate-baseapp", port: tp.baseapp})
		case len(st.Name) > 4 && st.Name[:4] == "map-":
			var space int
			if _, err := fmt.Sscanf(st.Name, "map-%d", &space); err == nil {
				for _, m := range tp.maps {
					if int(m.Space) == space {
						udpTargets = append(udpTargets, udpTarget{name: st.Name, port: m.Port})
					}
				}
			}
		case st.Name == "gm":
			targets = append(targets, target{"gm", fmt.Sprintf("127.0.0.1:%d", tp.gm)})
		}
	}

	up, down := 0, 0
	var downNames []string
	for _, t := range targets {
		if probeTCP(t.addr, c.probeTimeoutMS) {
			up++
		} else {
			down++
			downNames = append(downNames, t.name)
		}
	}
	for _, t := range udpTargets {
		if probeUDP(t.port) {
			up++
		} else {
			down++
			downNames = append(downNames, t.name)
		}
	}
	return evalHealth(up, down, downNames, c.unhealthyN)
}
