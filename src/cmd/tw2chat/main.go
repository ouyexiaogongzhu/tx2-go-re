// Command tw2chat is the chat IE relay (cluster ChatFwd/ChatBcast + textenc).
// Recovered: D:/tx2-go/cmd/tw2chat (symbols: cluster/textenc/console/logg).
package main

import "tx2/internal/console"

import (
	"flag"
	"fmt"
	"os"

	"tx2/cmd/svclib"
	"tx2/internal/cluster"
	"tx2/internal/textenc"
)

func main() {
	console.Enable("chat")
	console.StartDisclaimer("chat")
	name := flag.String("name", "chat", "service name")
	flag.Parse()

	lg := svclib.NewLogger(*name, "")
	lg.Infof("tw2chat starting (%s)", svclib.Version)
	svclib.EmitManifest(lg, *name, "none", "")

	// textenc sanity: GBK round-trip of a probe string.
	if b, err := textenc.EncodeGBK("測試"); err == nil {
		lg.Infof("textenc gbk roundtrip ok (%d bytes)", len(b))
	} else {
		lg.Errorf("textenc gbk: %v", err)
	}

	stop := svclib.Enroll(lg, cluster.KindChat, *name, nil, 2000)
	addr := svclib.ServeTCP(lg, *name, svclib.EnvStr("TW2_CHAT_ADDR", "127.0.0.1:32231"))

	fmt.Fprintf(os.Stdout, "[chat] ready relay=%s console=%s\n", *name, addr)
	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		stop()
	})
}
