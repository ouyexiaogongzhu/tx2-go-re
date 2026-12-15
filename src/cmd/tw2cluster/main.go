// Command tw2cluster is the cluster supervisor (一键托管.bat → bin\tw2cluster.exe run).
// Recovered file layout: D:/tx2-go/cmd/tw2cluster/{main,conf,supervisor,loop,probe,health}.go
package main

import (
	"flag"
	"fmt"
	"os"

	"tx2/cmd/svclib"
)

func main() {
	if len(os.Args) > 1 && os.Args[1] == "version" {
		fmt.Println("tw2cluster", svclib.Version)
		return
	}
	cmd := "run"
	if len(os.Args) > 1 && os.Args[1][0] != '-' {
		cmd = os.Args[1]
		os.Args = append(os.Args[:1], os.Args[2:]...)
	}
	fs := flag.NewFlagSet("tw2cluster "+cmd, flag.ExitOnError)
	confPath := fs.String("conf", "", "cluster.ini path (default <root>/conf/cluster.ini)")
	portsXML := fs.String("ports", "", "ports.xml path (default <root>/data/ports.xml)")
	_ = fs.Parse(os.Args[1:])

	switch cmd {
	case "run":
		cmdRun(*confPath, *portsXML)
	case "help", "-h", "--help":
		fmt.Println("usage: tw2cluster run [--conf cluster.ini] [--ports ports.xml]")
		fmt.Println("       tw2cluster version")
	default:
		fmt.Fprintf(os.Stderr, "tw2cluster: unknown command %q\n", cmd)
		os.Exit(2)
	}
}
