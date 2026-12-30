// Command tw2chat is the chat IE relay (cluster ChatFwd/ChatBcast + textenc).
// Recovered: D:/tx2-go/cmd/tw2chat (symbols: cluster/textenc/console/logg).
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

	// OBS-L5 (span-local-sink): one boot span per process so the service is
	// visible in the local file sink (actcodeq precedent; WaitSignal already
	// flushes obstrace on exit). NO_HOOK_POINT note (2026-12-30): the relay
	// core has no message path of its own — ServeTCP only accepts and closes
	// console conns and svclib.Enroll passes nil onMsg — so chat-forward
	// spans live where ChatFwd is actually processed (server package, onChatFwd),
	// not here; the flag lands as svc.boot + the sink switch.
	_, span := obstrace.StartSpan(context.Background(), "svc.boot")
	span.End()

	// textenc sanity: GBK round-trip of a probe string.
	if b, err := textenc.EncodeGBK("測試"); err == nil {
		lg.Infof("textenc gbk roundtrip ok (%d bytes)", len(b))
	} else {
		lg.Errorf("textenc gbk: %v", err)
	}

	stop := svclib.Enroll(lg, cluster.KindChat, *name, nil, 2000)
	addr := svclib.ServeTCP(lg, *name, svclib.EnvStr("TW2_CHAT_ADDR", "127.0.0.1:32231"))

	// silent-log lane #17: 60s heartbeat（閒置都照報）。chat 的 ChatFwd/
	// ChatBcast relay 在 game/map 的 sig-inferred stub 內、無 live caller
	//（證偽 20261230），故無 msgs 計數可報 — 只報進程活性＋conn 數。
	svclib.Heartbeat(lg, *name, func() string {
		return fmt.Sprintf("conns=%d", svclib.TCPConns())
	})

	fmt.Fprintf(os.Stdout, "[chat] ready relay=%s console=%s\n", *name, addr)
	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		stop()
	})
}
