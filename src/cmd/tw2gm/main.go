// Command tw2gm is the GM web console (ports.xml gm=8081).
// Recovered: D:/tx2-go/cmd/tw2gm (run/gm.pid in the shipped distro).
package main

import "tx2/internal/console"

import (
	"flag"
	"fmt"
	"net"
	"net/http"
	"os"

	"tx2/cmd/svclib"
	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/server"
)

func main() {
	console.Enable("gm")
	console.StartDisclaimer("gm")
	name := flag.String("name", "gm", "service name")
	flag.Parse()

	lg := svclib.NewLogger(*name, "")
	lg.Infof("tw2gm starting (%s)", svclib.Version)

	addr := config.EnvStr("TW2_GM_WEB_ADDR", "127.0.0.1:8081")
	mux := http.NewServeMux()
	mux.HandleFunc("/", func(w http.ResponseWriter, r *http.Request) {
		w.Header().Set("Content-Type", "text/html; charset=utf-8")
		fmt.Fprint(w, server.GMUIHTML())
	})
	mux.HandleFunc("/healthz", func(w http.ResponseWriter, r *http.Request) {
		fmt.Fprintln(w, "ok")
	})
	ln, err := net.Listen("tcp", addr)
	if err != nil {
		lg.Errorf("gm listen %s: %v", addr, err)
		fmt.Fprintf(os.Stderr, "tw2gm: %v\n", err)
		os.Exit(1)
	}
	go func() {
		if err := http.Serve(ln, mux); err != nil && err != http.ErrServerClosed {
			lg.Errorf("gm http: %v", err)
		}
	}()

	stop := svclib.Enroll(lg, cluster.KindGM, *name, nil, 2000)

	fmt.Fprintf(os.Stdout, "[gm] ready http=%s\n", ln.Addr().String())
	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		stop()
		_ = ln.Close()
	})
}
