// Command tw2mini is a headless miniclient bot (miniclient 48/44 + mercury).
// Recovered: D:/tx2-go/cmd/tw2mini (shipped but not in cluster.ini).
package main

import "tx2/internal/console"

import (
	"flag"
	"fmt"
	"os"

	"tx2/cmd/svclib"
	"tx2/internal/miniclient"
)

func main() {
	console.Enable("mini")
	console.StartDisclaimer("mini")
	host := flag.String("host", "127.0.0.1", "gate login host")
	port := flag.Int("port", 32200, "gate login port")
	account := flag.String("account", "minibot", "account name")
	password := flag.String("password", "minibot", "account password")
	flag.Parse()

	lg := svclib.NewLogger("mini", "")
	lg.Infof("tw2mini starting (%s)", svclib.Version)
	svclib.EmitManifest(lg, "mini", "none", "")

	sess := miniclient.New(*host, *port, *account, *password)
	fmt.Fprintf(os.Stdout, "[mini] driving %s:%d account=%s\n", *host, *port, *account)
	if err := sess.Run(); err != nil {
		lg.Errorf("session: %v", err)
		fmt.Fprintf(os.Stdout, "[mini] session ended: %v\n", err)
	} else {
		fmt.Fprintf(os.Stdout, "[mini] session ended cleanly at stage %s\n", sess.Stage())
	}
	sess.Close()
}
