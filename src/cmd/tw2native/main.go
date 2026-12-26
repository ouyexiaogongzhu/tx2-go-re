// Command tw2native is the native headless bot client (miniclient variant).
// Recovered: D:/tx2-go/cmd/tw2native (shipped but not in cluster.ini).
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
	console.Enable("native")
	console.StartDisclaimer("native")
	host := flag.String("host", "127.0.0.1", "gate login host")
	port := flag.Int("port", 32200, "gate login port")
	account := flag.String("account", "nativebot", "account name")
	password := flag.String("password", "nativebot", "account password")
	space := flag.Int("space", 1, "target space")
	flag.Parse()

	lg := svclib.NewLogger("native", "")
	lg.Infof("tw2native starting (%s)", svclib.Version)
	svclib.EmitManifest(lg, "native", "none", "")

	sess := miniclient.New(*host, *port, *account, *password)
	fmt.Fprintf(os.Stdout, "[native] driving %s:%d account=%s space=%d\n", *host, *port, *account, *space)
	if err := sess.Run(); err != nil {
		lg.Errorf("session: %v", err)
		fmt.Fprintf(os.Stdout, "[native] session ended: %v\n", err)
	} else {
		fmt.Fprintf(os.Stdout, "[native] session ended cleanly at stage %s\n", sess.Stage())
	}
	sess.Close()
}
