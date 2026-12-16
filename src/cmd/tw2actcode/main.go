// Command tw2actcode is the activation-code generator/validator.
// Recovered: D:/tx2-go/cmd/tw2actcode (symbols: actcode/store/remotedb; CLI: serve).
package main

import "tx2/internal/console"

import (
	"encoding/xml"
	"flag"
	"fmt"
	"os"

	"tx2/cmd/svclib"
	"tx2/internal/actcode"
	"tx2/internal/cluster"
	"tx2/internal/store"
)

func main() {
	console.Enable("actcode")
	console.StartDisclaimer("actcode")
	serve := flag.Bool("serve", false, "run the serve loop (positional 'serve' also accepted)")
	name := flag.String("name", "actcode", "service name")
	flag.Parse()
	for _, a := range flag.Args() {
		if a == "serve" {
			*serve = true
		}
	}
	if !*serve {
		fmt.Fprintln(os.Stderr, "usage: tw2actcode serve")
		os.Exit(2)
	}

	lg := svclib.NewLogger(*name, "")
	lg.Infof("tw2actcode starting (%s)", svclib.Version)

	schema := ""
	if p := svclib.SchemaFile(); p != "" {
		if b, err := os.ReadFile(p); err == nil {
			schema = string(b)
		}
	}
	db, err := store.Open(svclib.DBFile(), schema, lg)
	if err != nil {
		lg.Errorf("store open: %v", err)
		fmt.Fprintf(os.Stderr, "tw2actcode: store: %v\n", err)
		os.Exit(1)
	}

		// account.xml (original: actcode=1 daily=30 hour=4 length=16)
	daily, hour, length := 30, 4, 16
	if b, err := os.ReadFile("data/account.xml"); err == nil {
		var acct struct {
			Actcode int `xml:"actcode,attr"`
			Daily   int `xml:"daily,attr"`
			Hour    int `xml:"hour,attr"`
			Length  int `xml:"length,attr"`
		}
		if xml.Unmarshal(b, &acct) == nil {
			if acct.Daily > 0 { daily = acct.Daily }
			if acct.Hour > 0 { hour = acct.Hour }
			if acct.Length > 0 { length = acct.Length }
		}
	}
	mgr := actcode.New(db, lg, daily, hour, length, svclib.Dir("log/actcodes.log"))
	mgr.Start()
	lg.Infof("actcode manager started (daily=1 hour=4 length=100)")

	addr := svclib.ServeTCP(lg, *name, svclib.EnvStr("TW2_ACTCODE_ADDR", "127.0.0.1:32233"))
	stop := svclib.Enroll(lg, cluster.KindActCode, *name, nil, 2000)

	fmt.Fprintf(os.Stdout, "[actcode] ready serve console=%s free=%d\n", addr, mgr.CountFree())
	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		stop()
		_ = db.Close()
	})
}
