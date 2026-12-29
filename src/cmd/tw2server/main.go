// Command tw2server is the all-in-one monolith (server + selfcheck + team).
// Recovered: D:/tx2-go/cmd/tw2server (shipped but not in cluster.ini).
package main

import "tx2/internal/console"

import (
	"flag"
	"fmt"
	"os"

	"tx2/cmd/svclib"
	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/remotedb"
	"tx2/internal/selfcheck"
	"tx2/internal/server"
	"tx2/internal/store"
)

func main() {
	console.Enable("server")
	console.StartDisclaimer("server")
	name := flag.String("name", "server", "service name")
	flag.Parse()

	lg := svclib.NewLogger(*name, "")
	lg.Infof("tw2server starting (%s)", svclib.Version)

	// Startup validation report (the selfcheck runner lives here).
	// ORIG selfcheck.Run @0xb67740 prints the operator report to its writer
	// and returns all-ok (Task D port); keep the per-FAIL lg lines.
	rep := selfcheck.BuildReport()
	ok, bad := 0, 0
	for _, r := range rep.Results {
		if r.OK {
			ok++
		} else {
			bad++
			lg.Infof("selfcheck FAIL %s got=%q want=%q %s", r.Name, r.Got, r.Want, r.Note)
		}
	}
	lg.Infof("selfcheck: %d ok, %d failed", ok, bad)
	if !selfcheck.Run(os.Stdout) {
		lg.Infof("selfcheck: ORIG report printed with failures")
	}

	var st *store.Store
	storeBackend, schemaContent := "sqlite", ""
	if addr := config.DBAddr(); addr != "" {
		if rdb, err := remotedb.Dialable(addr); err == nil {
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
			fmt.Fprintf(os.Stderr, "tw2server: store: %v\n", err)
			os.Exit(1)
		}
	}
	svclib.EmitManifest(lg, *name, storeBackend, schemaContent)

	srv := server.New(st, lg)
	srv.EnableFacts(*name) // obs-l2: run/facts-server.jsonl (TW2_FACTS_FILE wins)
	srv.Start()
	stop := svclib.Enroll(lg, cluster.KindServer, *name, []uint32{1}, 2000)

	fmt.Fprintf(os.Stdout, "[server] monolith ready selfcheck=%d/%d http=%s gm=%s\n", ok, ok+bad,
		config.EnvStr("TW2_HTTP_ADDR", "127.0.0.1:18081"), config.EnvStr("TW2_GM_ADDR", "127.0.0.1:18082"))
	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		stop()
		srv.Stop()
		st.Close()
	})
}
