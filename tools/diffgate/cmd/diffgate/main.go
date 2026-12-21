package main

import (
	"flag"
	"fmt"
	"os"

	"tx2/tools/diffgate"
)

func main() {
	origPath := flag.String("orig", "", "ORIG server gate.log path")
	goPath := flag.String("go", "", "Go rewrite gate.log path")
	outPath := flag.String("out", "", "markdown report output path")
	flag.Parse()

	if *origPath == "" || *goPath == "" || *outPath == "" {
		fmt.Fprintln(os.Stderr, "usage: diffgate --orig <log> --go <log> --out report.md")
		os.Exit(2)
	}

	origF, err := os.Open(*origPath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "open orig: %v\n", err)
		os.Exit(2)
	}
	defer origF.Close()

	goF, err := os.Open(*goPath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "open go: %v\n", err)
		os.Exit(2)
	}
	defer goF.Close()

	origFrames, err := diffgate.ParseLog(origF)
	if err != nil {
		fmt.Fprintf(os.Stderr, "parse orig: %v\n", err)
		os.Exit(2)
	}
	goFrames, err := diffgate.ParseLog(goF)
	if err != nil {
		fmt.Fprintf(os.Stderr, "parse go: %v\n", err)
		os.Exit(2)
	}

	report, hasDiff := diffgate.Compare(origFrames, goFrames)
	if err := os.WriteFile(*outPath, []byte(report), 0644); err != nil {
		fmt.Fprintf(os.Stderr, "write out: %v\n", err)
		os.Exit(2)
	}

	if hasDiff {
		os.Exit(1)
	}
	os.Exit(0)
}