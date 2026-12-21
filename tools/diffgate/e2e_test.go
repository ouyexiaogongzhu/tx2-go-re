package diffgate

import (
	"strings"
	"testing"
)

// Snippets from gate.log (lines 1-3 vs modified byte).
const origSnippet = `2026-12-21T16:06:44.238 INFO gate 发 clientInterface(b801) 26B → 192.168.100.183:34900
2026-12-21T16:06:44.238 INFO gate 发 clientInterface(b801) (26B)
2026-12-21T16:06:44.238 INFO gate     9c 01 0e ea 5c eb e5 00 08 02 00 00 00 82 01 00
2026-12-21T16:06:44.238 INFO gate     00 05 06 00 00 38 36 32 35 01
`

const goSnippetMatch = origSnippet

const goSnippetDiff = `2026-12-21T16:06:44.238 INFO gate 发 clientInterface(b801) 26B → 192.168.100.183:34900
2026-12-21T16:06:44.238 INFO gate 发 clientInterface(b801) (26B)
2026-12-21T16:06:44.238 INFO gate     9c 01 0e ea 5c eb e5 00 08 02 00 00 00 82 01 00
2026-12-21T16:06:44.238 INFO gate     00 05 06 00 00 38 36 32 35 02
`

func TestE2E_identical(t *testing.T) {
	orig, err := ParseLog(strings.NewReader(origSnippet))
	if err != nil {
		t.Fatal(err)
	}
	goF, err := ParseLog(strings.NewReader(goSnippetMatch))
	if err != nil {
		t.Fatal(err)
	}
	_, hasDiff := Compare(orig, goF)
	if hasDiff {
		t.Fatal("expected no diff")
	}
}

func TestE2E_byteDiff(t *testing.T) {
	orig, _ := ParseLog(strings.NewReader(origSnippet))
	goF, _ := ParseLog(strings.NewReader(goSnippetDiff))
	report, hasDiff := Compare(orig, goF)
	if !hasDiff {
		t.Fatal("expected diff")
	}
	if !strings.Contains(report, "DIFF") {
		t.Fatal("report missing DIFF")
	}
}