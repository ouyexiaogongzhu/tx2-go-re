// console provides the interactive admin console for tw2 services.
package console

import (
	"bufio"
	"fmt"
	"os"
	"strings"
	"time"
)

var disclaimerOn bool

func init() {
	disclaimerOn = disclaimerEnabled()
}

func disclaimerEnabled() bool {
	v := strings.ToLower(strings.TrimSpace(os.Getenv("TW2_CONSOLE_DISCLAIMER")))
	return v == "" || v == "1" || v == "true" || v == "on"
}

func disclaimerInterval() time.Duration {
	return 5 * time.Minute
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
func StartDisclaimer(svc string) {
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
