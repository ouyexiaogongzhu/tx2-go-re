// console provides the interactive admin console for tw2 services.
package console

import (
	"bufio"
	"fmt"
	"os"
	"strconv"
	"strings"
	"sync"
	"time"
)

var disclaimerOn bool

// disclaimerOnce 對齊 ORIG console.disclaimerOnce（符號表實證）。
var disclaimerOnce sync.Once

func init() {
	disclaimerOn = disclaimerEnabled()
}

// decompile-verified: console--disclaimerEnabled.c:13-31 — env TW2_DISCLAIMER
// (tw2game.exe strings 14B 實證），TrimSpace 無 ToLower；"0"/"no"/"off"/"false"
// 回 false，其餘（含空值/未知值）一律 true。
func disclaimerEnabled() bool {
	switch strings.TrimSpace(os.Getenv("TW2_DISCLAIMER")) {
	case "0", "no", "off", "false":
		return false
	}
	return true
}

// decompile-verified: console--disclaimerInterval.c:14-24 — env
// TW2_DISCLAIMER_MS (17B strings 實證），單位 ms；空/解析失敗→10000，
// 下限 clamp 1000。
func disclaimerInterval() time.Duration {
	ms := int64(10000)
	if v := strings.TrimSpace(os.Getenv("TW2_DISCLAIMER_MS")); v != "" {
		if n, err := strconv.Atoi(v); err == nil {
			ms = int64(n)
		}
	}
	if ms < 1000 {
		ms = 1000
	}
	return time.Duration(ms) * time.Millisecond
}

func stdoutIsTerminal() bool {
	st, err := os.Stdout.Stat()
	if err != nil {
		return false
	}
	return st.Mode()&os.ModeCharDevice != 0
}

// PrintDisclaimer prints the service banner once.
func PrintDisclaimer(svc string) {
	if !disclaimerOn || !stdoutIsTerminal() {
		return
	}
	fmt.Fprintf(os.Stdout, "[console] %s attached — type 'help' for commands, 'quit' to exit\n", svc)
}

// StartDisclaimer reprints the banner on a ticker until the process exits.
// sync.Once 對齊 ORIG console.disclaimerOnce（StartDisclaimer.c:14 doSlow）—
// cmd main 同時呼叫 Enable+StartDisclaimer，無 Once 會重複起 ticker。
func StartDisclaimer(svc string) {
	disclaimerOnce.Do(func() {
		if !disclaimerOn || !stdoutIsTerminal() {
			return
		}
		go func() {
			t := time.NewTicker(disclaimerInterval())
			defer t.Stop()
			for range t.C {
				PrintDisclaimer(svc)
			}
		}()
	})
}

// Enable starts the command loop on stdin; the goroutine ends when stdin closes.
// Commands: help, quit/exit, echo <msg>.
func Enable(svc string) {
	PrintDisclaimer(svc)
	StartDisclaimer(svc)
	go func() {
		sc := bufio.NewScanner(os.Stdin)
		for sc.Scan() {
			line := strings.TrimSpace(sc.Text())
			if line == "" {
				continue
			}
			switch {
			case line == "quit", line == "exit":
				Exit()
				return
			case line == "help":
				fmt.Fprintln(os.Stdout, "commands: help | quit | echo <msg>")
			case strings.HasPrefix(line, "echo "):
				fmt.Fprintln(os.Stdout, strings.TrimPrefix(line, "echo "))
			default:
				fmt.Fprintf(os.Stdout, "unknown command: %s\n", line)
			}
		}
	}()
}

// Exit terminates the process (console quit).
func Exit() {
	os.Exit(0)
}

// glob_ stands in for the recovered console.glob..func1 anonymous initializer.
func glob_() {}
