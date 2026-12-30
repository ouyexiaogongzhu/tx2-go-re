// Command tw2map serves one map space.
// Recovered: D:/tx2-go/cmd/tw2map (symbols: server/protocol/store/config/cluster/remotedb).
package main

import "tx2/internal/console"

import (
	"context"
	"database/sql"
	"flag"
	"fmt"
	"os"
	"time"

	"tx2/cmd/svclib"
	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/logg"
	"tx2/internal/obstrace"
	"tx2/internal/remotedb"
	"tx2/internal/server"
	"tx2/internal/store"
)

func main() {
	console.Enable("map")
	console.StartDisclaimer("map")
	space := flag.Int("space", 1, "map space number")
	name := flag.String("name", "", "service name (default map-<space>)")
	flag.Parse()
	if *name == "" {
		*name = fmt.Sprintf("map-%d", *space)
	}

	lg := svclib.NewLogger(*name, "")
	lg.Infof("tw2map starting (%s)", svclib.Version)

	// svc.boot（chat/team 前例）：tw2map 進程級 span，令進程喺本地 file sink
	// 可見；map 活躍路徑 span（map.spawned_tick）喺 server 包，唔重複 hook。
	_, span := obstrace.StartSpan(context.Background(), "svc.boot")
	span.End()

	// Bind the space's UDP port from ports.xml unless overridden.
	mapPort := 0
	if pf, err := config.LoadPorts(svclib.PortsXML("")); err == nil {
		for _, m := range pf.Maps {
			if int(m.Space) == *space {
				mapPort = m.Port
			}
		}
	}
	applyMapPorts(lg, mapPort)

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
			fmt.Fprintf(os.Stderr, "tw2map: store: %v\n", err)
			os.Exit(1)
		}
		lg.Infof("store: local sqlite %s", svclib.DBFile())
	}
	svclib.EmitManifest(lg, *name, storeBackend, schemaContent)

	srv := server.New(st, lg)
	srv.EnableFacts(*name) // obs-l2: run/facts-map-<space>.jsonl (TW2_FACTS_FILE wins)
	srv.Start()

	// task5c: verify the bind actually happened. The old code printed
	// "ready port=32301" from ports.xml unconditionally while startUDP had
	// silently failed (cluster.ini [env] hands every child the gate's
	// 32200/32201, so all 9 maps fought the gate for the same ports and
	// lost — ss showed zero UDP sockets).
	loginAddr, baseAddr := srv.UDPAddrs()
	if baseAddr == "" && loginAddr == "" {
		lg.Errorf("FATAL map-%d: no UDP socket bound (want port %d) — port conflict or bad TW2_BASE_ADDR/TW2_LOGIN_ADDR", *space, mapPort)
	} else {
		lg.Infof("map-%d bound login=%s base=%s", *space, loginAddr, baseAddr)
	}

	// silent-log lane #17: 60s heartbeat（logg `INFO map-N` 前綴，topology
	// 頁可見）。關鍵路徑行證偽：spawn push（spawnedTick 1s）、npc spawn、
	// grid dispatch、建立會話/session-drop 已有 log；chat relay 與 team
	// ops 在 map 內係無 caller 的 stub，唔硬造事件行 — sessions/world/bots
	// 計數即玩家活動可觀測點。
	svclib.Heartbeat(lg, *name, func() string {
		return srv.StatsLine()
	})

	stop := svclib.Enroll(lg, cluster.KindMap, *name, []uint32{uint32(*space)}, 2000)

	fmt.Fprintf(os.Stdout, "[map-%d] ready port=%d bound=%s http=%s gm=%s\n", *space, mapPort, baseAddr,
		config.EnvStr("TW2_HTTP_ADDR", "127.0.0.1:18081"), config.EnvStr("TW2_GM_ADDR", "127.0.0.1:18082"))

	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		stop()
		srv.Stop()
		st.Close()
	})
}

func applyMapPorts(lg *logg.Logger, mapPort int) {
	if mapPort <= 0 {
		lg.Errorf("map port: no <map> entry in ports.xml for this space — inheriting TW2_BASE_ADDR=%q TW2_LOGIN_ADDR=%q",
			os.Getenv("TW2_BASE_ADDR"), os.Getenv("TW2_LOGIN_ADDR"))
		return
	}
	ip := "0.0.0.0"
	if pf, err := config.LoadPorts(svclib.PortsXML("")); err == nil && pf.Public.IP != "" {
		ip = pf.Public.IP
	}
	inherited := os.Getenv("TW2_BASE_ADDR")
	addr := fmt.Sprintf("%s:%d", ip, mapPort)
	// task5c root fix: cluster.ini [env] exports the GATE's 127.0.0.1:32200/
	// 32201 to every child. The old code returned early when TW2_BASE_ADDR was
	// already set, so all 9 maps tried (and lost, EADDRINUSE) to bind the
	// gate's ports while still printing "ready port=32301" from ports.xml.
	// Override both channels with this map's own space port; server.startUDP
	// then binds ONE shared socket when login==base.
	_ = os.Setenv("TW2_BASE_ADDR", addr)
	_ = os.Setenv("TW2_LOGIN_ADDR", addr)
	lg.Infof("map port login=base=%s (space port %d, overrides inherited TW2_BASE_ADDR=%q)", addr, mapPort, inherited)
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
