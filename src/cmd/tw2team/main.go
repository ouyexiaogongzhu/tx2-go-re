// Command tw2team is the party roster service.
// Recovered: D:/tx2-go/cmd/tw2team (symbols: team/cluster).
package main

import "tx2/internal/console"

import (
	"flag"
	"fmt"
	"os"

	"tx2/cmd/svclib"
	"tx2/internal/cluster"
	"tx2/internal/team"
)

func main() {
	console.Enable("team")
	console.StartDisclaimer("team")
	name := flag.String("name", "team", "service name")
	flag.Parse()

	lg := svclib.NewLogger(*name, "")
	lg.Infof("tw2team starting (%s)", svclib.Version)

	reg := team.NewRegistry(6, 30.0, 12)
	lg.Infof("team registry ready (max=6 dist=30)")

	addr := svclib.ServeTCP(lg, *name, svclib.EnvStr("TW2_TEAM_ADDR", "127.0.0.1:32232"))
	stop := svclib.Enroll(lg, cluster.KindTeam, *name, nil, 2000)

	// silent-log lane #17: 60s heartbeat。team.Registry 的 invite/apply/
	// accept 路徑無任何 wire input（onTeamAsk callback 從未接線，證偽
	// 20261230），故淨報 registry 現況，唔硬造組隊事件行。
	svclib.Heartbeat(lg, *name, func() string {
		teams, members := reg.Counts()
		return fmt.Sprintf("teams=%d members=%d conns=%d", teams, members, svclib.TCPConns())
	})

	fmt.Fprintf(os.Stdout, "[team] ready registry=%s console=%s\n", "in-process", addr)
	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		stop()
		_ = reg
	})
}
