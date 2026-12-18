// selfcheck runs startup validation of config, data tables and protocol
// vectors, producing a Report for the operator log.
//
// Task D (2026-12-18): stubs.go split into named files (report.go / checks.go /
// checks_sqlite.go / checks_textlooks.go / helpers.go / statics.go) +
// boot/runtime gate bodies ported from zword decompiles
// (extract/decompiled/selfcheck--*.c, binary tw2106serverc-v1.1).
package selfcheck

import (
	"fmt"
	"io"
)

// Run executes every check (ORIG BuildReport order) and prints the operator
// report to w, mirroring the binary selfcheck.Run @0xb67740:
//   - per result: 6-char ok/fail marker + name ("ok    name" / "FAIL  name")
//   - failures also print got/want lines (ORIG 19-byte formats g_ce39e7/g_ce39d4)
//   - every Notes entry on its own line (ORIG 10-byte format g_cd68a6)
//   - summary line pass/total (ORIG 63-byte format g_d1bafc)
//   - first failing check name (ORIG 30-byte g_cf8785) or all-ok line (26-byte g_cf2580)
//
// Returns true when every result passed (ORIG returns 1/0).
func Run(w io.Writer) bool {
	r := BuildReport()
	pass := 0
	for _, res := range r.Results {
		if res.OK {
			pass++
		}
	}
	for _, res := range r.Results {
		mark := "FAIL  "
		if res.OK {
			mark = "ok    "
		}
		// ORIG g_cd22d3: 6-byte per-result format ("%s %s\n").
		fmt.Fprintf(w, "%s %s\n", mark, res.Name)
		if !res.OK {
			fmt.Fprintf(w, "  got  = %s\n       ", res.Got)
			fmt.Fprintf(w, "  want = %s\n       ", res.Want)
		}
	}
	for _, n := range r.Notes {
		fmt.Fprintf(w, " notes:%s\n", n)
	}
	fmt.Fprintf(w, "selfcheck: %d/%d checks passed (%d failed); report follows\n",
		pass, len(r.Results), len(r.Results)-pass)
	firstFail := ""
	for _, res := range r.Results {
		if !res.OK {
			firstFail = res.Name
			break
		}
	}
	if firstFail == "" {
		fmt.Fprintf(w, "all selfcheck items ok!!!\n")
	} else {
		fmt.Fprintf(w, "selfcheck failure (first): %s\n", firstFail)
	}
	return pass == len(r.Results)
}

// BuildReport runs the check suite in ORIG order. Binary
// tx2/internal/selfcheck.BuildReport @0xb67ca0 calls, in order:
// checkProtocolVectors, checkFixedLenTable, checkDefsTables, checkTextAndLooks,
// checkAttackGate, checkDiscard, checkLootAttrs, checkBots, checkHenshin,
// checkRateMul, checkTeam, checkNotice, checkChat, checkTrade, checkSpace,
// checkCellSplit, checkAoiScale, checkCharList, checkRoleSave, checkWorldclock,
// checkEnvGuards, checkSQLite.
func BuildReport() *Report {
	r := &Report{}
	r.checkProtocolVectors()
	r.checkFixedLenTable()
	r.checkDefsTables()
	r.checkTextAndLooks()
	r.checkAttackGate()
	r.checkDiscard()
	r.checkLootAttrs()
	r.checkBots()
	r.checkHenshin()
	r.checkRateMul()
	r.checkTeam()
	r.checkNotice()
	r.checkChat()
	r.checkTrade()
	r.checkSpace()
	r.checkCellSplit()
	r.checkAoiScale()
	r.checkCharList()
	r.checkRoleSave()
	r.checkWorldclock()
	r.checkEnvGuards()
	r.checkSQLite()
	return r
}

func (s *Report) add(name string, ok bool, got, want, note string) {
	s.Results = append(s.Results, Result{Name: name, OK: ok, Got: got, Want: want, Note: note})
	if !ok {
		s.Notes = append(s.Notes, name+": got "+got+" want "+want)
	}
}

func (s *Report) eqInt(name string, got, want int) {
	s.add(name, got == want, fmt.Sprint(got), fmt.Sprint(want), "")
}

func (s *Report) eqStr(name, got, want string) {
	s.add(name, got == want, got, want, "")
}

func (s *Report) eqBytes(name string, got, want []byte) {
	s.add(name, string(got) == string(want), mustHex(string(got)), mustHex(string(want)), "")
}