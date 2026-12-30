// Command tw2game owns the world clock and game logic heartbeat.
// Recovered: D:/tx2-go/cmd/tw2game (symbols: worldclock/cluster/console/logg).
package main

import "tx2/internal/console"

import (
	"context"
	"flag"
	"fmt"
	"os"

	"tx2/cmd/svclib"
	"tx2/internal/cluster"
	"tx2/internal/obstrace"
	"tx2/internal/worldclock"
)

func main() {
	console.Enable("game")
	console.StartDisclaimer("game")
	name := flag.String("name", "game", "service name")
	flag.Parse()

	lg := svclib.NewLogger(*name, "")
	lg.Infof("tw2game starting (%s)", svclib.Version)
	svclib.EmitManifest(lg, *name, "none", "")

	// svc.boot（chat/team 前例）：game 進程級 span，令進程喺本地 file sink
	// 可見；此進程只擁有 worldclock，session/persist span 喺 server 包。
	_, span := obstrace.StartSpan(context.Background(), "svc.boot")
	span.End()

	worldclock.SetAuthoritative(true)
	lg.Infof("worldclock authoritative: %s", worldclock.Describe())

	stop := svclib.Enroll(lg, cluster.KindGame, *name, nil, 2000)
	addr := svclib.ServeTCP(lg, *name, svclib.EnvStr("TW2_GAME_ADDR", "127.0.0.1:32234"))

	// Heartbeat log so the process is observably alive.
	done := make(chan struct{})
	go func() {
		for {
			select {
			case <-done:
				return
			default:
			}
			lg.Infof("worldclock %s", worldclock.LogLine())
			svclib.SleepMS(5000)
		}
	}()

	fmt.Fprintf(os.Stdout, "[game] ready worldclock=authoritative console=%s\n", addr)
	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		close(done)
		stop()
	})
}
