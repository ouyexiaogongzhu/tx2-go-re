// Command matrix runs B5 UDP scenario packets against a gate (--target).
package main

import (
	"flag"
	"fmt"
	"log"
	"os"

	"tx2/tools/matrix"
)

func main() {
	target := flag.String("target", "", "UDP gate addr (default scenarios.yaml)")
	list := flag.Bool("list", false, "list scenarios and status")
	scenario := flag.String("scenario", "", "run one scenario id")
	flag.Parse()

	f, err := matrix.LoadScenarios()
	if err != nil {
		log.Fatal(err)
	}
	if *list {
		for _, sc := range f.Scenarios {
			fmt.Printf("%-22s %s\t%s\n", sc.ID, sc.Status, sc.Name)
		}
		return
	}
	if *scenario == "" {
		fmt.Fprintln(os.Stderr, "usage: matrix -scenario <id> [-target host:port]")
		os.Exit(2)
	}
	r := &matrix.Runner{Target: *target, File: f}
	if _, err := r.RunScenario(*scenario); err != nil {
		log.Fatal(err)
	}
	fmt.Println("ok", *scenario)
}