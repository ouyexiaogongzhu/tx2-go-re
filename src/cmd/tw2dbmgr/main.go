// Command tw2dbmgr is the DB owner and cluster registry host.
// Recovered: D:/tx2-go/cmd/tw2dbmgr (symbols: remotedb/store/cluster/console/logg).
package main

import "tx2/internal/console"

import (
	"context"
	"flag"
	"fmt"
	"os"
	"time"

	"tx2/cmd/svclib"
	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/obstrace"
	"tx2/internal/remotedb"
	"tx2/internal/store"
)

func main() {
	console.Enable("dbmgr")
	console.StartDisclaimer("dbmgr")
	name := flag.String("name", "dbmgr", "service name")
	flag.Parse()

	lg := svclib.NewLogger(*name, "")
	lg.Infof("tw2dbmgr starting (%s)", svclib.Version)

	// svc.boot（chat/team 前例）：dbmgr 進程級 span，令進程喺本地 file sink
	// 可見；存檔路徑 span（db.query/db.exec）已喺 remotedb wire.go，唔重複 hook。
	_, span := obstrace.StartSpan(context.Background(), "svc.boot")
	span.End()

	// SQLite owner.
	schema := ""
	if p := svclib.SchemaFile(); p != "" {
		b, err := os.ReadFile(p)
		if err == nil {
			schema = string(b)
		} else {
			lg.Errorf("read schema %s: %v", p, err)
		}
	}
	st, err := store.New(lg, svclib.DBFile(), schema)
	if err != nil {
		lg.Errorf("store open %s: %v", svclib.DBFile(), err)
		fmt.Fprintf(os.Stderr, "tw2dbmgr: store: %v\n", err)
		os.Exit(1)
	}
	lg.Infof("store open %s", svclib.DBFile())
	svclib.EmitManifest(lg, *name, "sqlite", schema)

	// remotedb wire endpoint (:32220 in the shipped ports.xml).
	dbAddr := config.DBAddr()
	rdb := remotedb.NewServer(st.SQLDB(), lg, config.EnvInt("TW2_DB_FLUSH_MS", 50))
	if err := rdb.Listen(dbAddr); err != nil {
		lg.Errorf("remotedb listen %s: %v", dbAddr, err)
		fmt.Fprintf(os.Stderr, "tw2dbmgr: remotedb: %v\n", err)
		os.Exit(1)
	}
	lg.Infof("remotedb listening on %s", dbAddr)

	// Cluster registry (:32210).
	regAddr := config.RegistryAddr()
	reg, err := cluster.NewRegistry(lg, regAddr, 10000, 3)
	if err != nil {
		lg.Errorf("registry listen %s: %v", regAddr, err)
		fmt.Fprintf(os.Stderr, "tw2dbmgr: registry: %v\n", err)
		os.Exit(1)
	}
	lg.Infof("registry listening on %s", regAddr)

	// silent-log lane #17: 60s heartbeat — dbmgr 的 log 2874 行全 conn 類
	//（v8 實測），qps＋讀寫 verb 分布＋registry 現況在此常駐可見。
	prev := rdb.Stats()
	last := time.Now()
	svclib.Heartbeat(lg, *name, func() string {
		now := time.Now()
		dt := now.Sub(last).Seconds()
		last = now
		st := rdb.Stats()
		svcs, subs := reg.Counts()
		qps := float64(st.Exec+st.Query-prev.Exec-prev.Query) / dt
		prev = st
		return fmt.Sprintf("conns=%d qps=%.2f exec=%d query=%d err=%d verbs=%s regs=%d subs=%d",
			st.Conns, qps, st.Exec, st.Query, st.Err, st.Verbs, svcs, subs)
	})

	stop := svclib.Enroll(lg, cluster.KindDBMgr, *name, nil, 2000)
	defer stop()

	fmt.Fprintf(os.Stdout, "[dbmgr] ready registry=%s db=%s store=%s\n", regAddr, dbAddr, svclib.DBFile())
	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		reg.Close()
		st.Close()
	})
}
