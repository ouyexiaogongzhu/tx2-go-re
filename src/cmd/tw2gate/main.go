// Command tw2gate is the client login + baseapp proxy.
// Recovered: D:/tx2-go/cmd/tw2gate (symbols: server/store/protocol/config/cluster/remotedb/itemdata/guidenpc).
package main

import "tx2/internal/console"

import (
	"database/sql"
	"flag"
	"fmt"
	"os"
	"time"

	"tx2/cmd/svclib"
	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/logg"
	"tx2/internal/remotedb"
	"tx2/internal/server"
	"tx2/internal/store"
)

// gateIdleReapSec — fixed idle-reap threshold for gate sessions (rx silence
// tears the session down). Deliberately a constant, not a config knob
// (ticket 2026-12-28 方向A).
const gateIdleReapSec = 300

func main() {
	console.Enable("gate")
	console.StartDisclaimer("gate")
	space := flag.Int("space", 1, "space served")
	name := flag.String("name", "gate", "service name")
	flag.Parse()

	lg := svclib.NewLogger(*name, "")
	lg.Infof("tw2gate starting (%s)", svclib.Version)
	lg.Infof("build=%s", server.BuildSha())

	// Bind the client-facing UDP ports from ports.xml when not overridden.
	applyPorts(lg, *space, 0)

	// Prefer the remotedb owner (tw2dbmgr); fall back to a local SQLite file.
	var st *store.Store
	storeBackend, schemaContent := "sqlite", ""
	if addr := config.DBAddr(); addr != "" {
		if rdb := waitRemotedb(lg, addr, 12); rdb != nil {
			st = store.NewRemote(lg, rdb)
			storeBackend = "remotedb"
			lg.Infof("store: remotedb %s", addr)
		}
	}
	if st == nil {
		if p := svclib.SchemaFile(); p != "" {
			if b, err := os.ReadFile(p); err == nil {
				schemaContent = string(b)
			}
		}
		var err error
		st, err = store.New(lg, svclib.DBFile(), schemaContent)
		if err != nil {
			lg.Errorf("store open: %v", err)
			fmt.Fprintf(os.Stderr, "tw2gate: store: %v\n", err)
			os.Exit(1)
		}
		lg.Infof("store: local sqlite %s", svclib.DBFile())
	}
	svclib.EmitManifest(lg, *name, storeBackend, schemaContent)

	srv := server.New(st, lg)
	srv.EnableFacts(*name) // obs-l2: run/facts-gate.jsonl (TW2_FACTS_FILE wins)
	srv.Start()
	// frame-fields: per-session 5s summary on the main log (disconnect lines
	// are emitted from dropSessionLocked independently).
	go srv.FrameSummaryLoop(5 * time.Second)
	// lane obs2: wire-gate flagged-frame family counters, 60s aggregate line.
	go srv.WireGateStatsLoop(60 * time.Second)

	// zombie reap (ticket zombie-gate-session-ticket-20261228): the generic
	// sweep (TW2_SESSION_IDLE_SEC=900) let a dead client's session keep
	// synth-heartbeat tx climbing for 15+ min; reap after 300s of rx silence
	// (fixed constant — no new config knob).
	go func() {
		t := time.NewTicker(30 * time.Second)
		defer t.Stop()
		for range t.C {
			srv.ReapIdleSessions(gateIdleReapSec * time.Second)
		}
	}()

	stop := svclib.Enroll(lg, cluster.KindGate, *name, []uint32{uint32(*space)}, 2000)

	fmt.Fprintf(os.Stdout, "[gate] ready space=%d login=%s baseapp=%s http=%s gm=%s\n",
		*space, config.EnvStr("TW2_LOGIN_ADDR", "0.0.0.0:32200"), config.EnvStr("TW2_BASE_ADDR", "0.0.0.0:32201"),
		config.EnvStr("TW2_HTTP_ADDR", "127.0.0.1:18081"), config.EnvStr("TW2_GM_ADDR", "127.0.0.1:18082"))

	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		stop()
		srv.Stop()
		st.Close()
	})
}

// applyPorts exports TW2_LOGIN_ADDR/TW2_BASE_ADDR from ports.xml unless the
// environment already sets them.
func applyPorts(lg *logg.Logger, space, mapPort int) {
	if os.Getenv("TW2_LOGIN_ADDR") == "" || os.Getenv("TW2_BASE_ADDR") == "" {
		pf, err := config.LoadPorts(svclib.PortsXML(""))
		if err != nil {
			lg.Infof("ports.xml: %v (using server defaults)", err)
			return
		}
		login, base := pf.Ports.Login, pf.Ports.BaseApp
		if mapPort > 0 {
			base = mapPort
		}
		ip := pf.Public.IP
		if ip == "" {
			ip = "0.0.0.0"
		}
		if os.Getenv("TW2_LOGIN_ADDR") == "" && login > 0 {
			_ = os.Setenv("TW2_LOGIN_ADDR", fmt.Sprintf("%s:%d", ip, login))
		}
		if os.Getenv("TW2_BASE_ADDR") == "" && base > 0 {
			_ = os.Setenv("TW2_BASE_ADDR", fmt.Sprintf("%s:%d", ip, base))
		}
	}
}

// waitRemotedb dials the remotedb owner with retries (dbmgr may still be
// migrating its schema). Returns nil when the owner never comes up.
func waitRemotedb(lg *logg.Logger, addr string, tries int) *sql.DB {
	for i := 0; i < tries; i++ {
		if rdb, err := remotedb.Dialable(addr); err == nil {
			return rdb
		} else if i == tries-1 {
			lg.Infof("store: remotedb %s unavailable after %d tries: %v", addr, tries, err)
		}
		time.Sleep(500 * time.Millisecond)
	}
	return nil
}
