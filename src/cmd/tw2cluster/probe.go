package main

import (
	"fmt"
	"net"
	"os"
	"strconv"
	"strings"
	"time"

	"tx2/cmd/svclib"
)

// probeTCP dials addr with the supervisor probe timeout (main.probeTCP).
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

// probeAll probes the registry, remotedb and every live child's expected
// endpoint (main.probeAll). Returns a health verdict string (main.evalHealth).
func probeAll(tp *topo, sup *Sup) string {
	type target struct{ name, addr string }
	type udpTarget struct {
		name string
		port int
	}
	var targets []target
	var udpTargets []udpTarget
	targets = append(targets, target{"registry", tp.registry}, target{"db", tp.db})

	sup.mu.Lock()
	names := append([]string(nil), sup.order...)
	sup.mu.Unlock()

	for _, name := range names {
		if !sup.procAlive(name) {
			continue
		}
		switch {
		case name == "dbmgr":
			// registry+db already covered.
		case name == "gate":
			udpTargets = append(udpTargets, udpTarget{name: "gate-login", port: tp.login},
				udpTarget{name: "gate-baseapp", port: tp.baseapp})
		case len(name) > 4 && name[:4] == "map-":
			var space int
			if _, err := fmt.Sscanf(name, "map-%d", &space); err == nil {
				for _, m := range tp.maps {
					if int(m.Space) == space {
						udpTargets = append(udpTargets, udpTarget{name: name, port: m.Port})
					}
				}
			}
		case name == "gm":
			targets = append(targets, target{"gm", fmt.Sprintf("127.0.0.1:%d", tp.gm)})
		}
	}

	up, down := 0, 0
	var downNames []string
	for _, t := range targets {
		if probeTCP(t.addr, 500) {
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
	return evalHealth(up, down, downNames, svclib.EnvInt("TW2_CLUSTER_UNHEALTHY_N", 3))
}
