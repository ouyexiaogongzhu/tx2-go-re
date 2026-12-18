
package main

import (
	"fmt"
	"tx2/internal/selfcheck"
	"tx2/internal/server"
)

func main() {
	for _, f := range []struct{ name string; fn func() string }{
		{"R48", server.R48SmokeForTest},
		{"R50", server.R50SmokeForTest},
		{"R51", server.R51SmokeForTest},
		{"R52", server.R52SmokeForTest},
		{"R53", server.R53SmokeForTest},
		{"R86", server.R86SmokeForTest},
		{"R87", server.R87SmokeForTest},
		{"R96", server.R96SmokeForTest},
		{"R193", server.R193SmokeForTest},
		{"R196", server.R196SmokeForTest},
		{"R209", server.R209SmokeForTest},
		{"R246", server.R246SmokeForTest},
	} {
		fmt.Println(f.name, "->", f.fn())
	}
	rep := selfcheck.BuildReport()
	for _, r := range rep.Results {
		st := "ok"
		if !r.OK { st = "FAIL" }
		fmt.Printf("%-4s %-24s got=%q want=%q note=%q\n", st, r.Name, r.Got, r.Want, r.Note)
	}
}
