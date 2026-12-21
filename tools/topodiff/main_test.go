package main

import (
	"path/filepath"
	"testing"
)

func td(t *testing.T, rel string) string {
	t.Helper()
	return filepath.Join("testdata", rel)
}

// TestGoldenDiff — W3 gate golden: 3 Go functions vs 3 ORIG functions,
// verifies the set difference both ways.
//
// Go side   (testdata/go_sample, module tx2, pkg sample):
//
//	Alpha -> Beta, Alpha -> Gamma, Beta -> Gamma
//
// ORIG side (testdata/orig_edges_sample.tsv):
//
//	Alpha -> Beta, Alpha -> Delta, Beta -> Delta
//
// Expect: matched = {Alpha->Beta}
//
//	ORIG-only = {Alpha->Delta, Beta->Delta}   (Delta missing in Go)
//	Go-only   = {Alpha->Gamma, Beta->Gamma}   (Gamma missing in ORIG)
func TestGoldenDiff(t *testing.T) {
	goEdges, _, err := extractGoEdges(td(t, "go_sample"))
	if err != nil {
		t.Fatalf("extractGoEdges: %v", err)
	}
	origEdges, err := loadOrigEdges(filepath.Join("testdata", "orig_edges_sample.tsv"), true)
	if err != nil {
		t.Fatalf("loadOrigEdges: %v", err)
	}
	matched, origOnly, goOnly := diffEdges(goEdges, origEdges)

	wantMatched := []edge{{"tx2/sample.Alpha", "tx2/sample.Beta"}}
	wantOrigOnly := []edge{
		{"tx2/sample.Alpha", "tx2/sample.Delta"},
		{"tx2/sample.Beta", "tx2/sample.Delta"},
	}
	wantGoOnly := []edge{
		{"tx2/sample.Alpha", "tx2/sample.Gamma"},
		{"tx2/sample.Beta", "tx2/sample.Gamma"},
	}
	assertEdges(t, "matched", matched, wantMatched)
	assertEdges(t, "ORIG-only", origOnly, wantOrigOnly)
	assertEdges(t, "Go-only", goOnly, wantGoOnly)
}

// TestMethodResolution — receiver/pointer-receiver method edges resolve to
// the same fully-qualified symbol shape ORIG uses (pkg.(*T).Method).
func TestMethodResolution(t *testing.T) {
	goEdges, st, err := extractGoEdges(td(t, "go_sample2"))
	if err != nil {
		t.Fatalf("extractGoEdges: %v", err)
	}
	want := map[edge]bool{
		{"tx2/mt.(*Runner).Start", "tx2/mt.(*Runner).step"}: false,
		{"tx2/mt.Launch", "tx2/mt.(*Runner).Start"}:         false,
	}
	for e := range want {
		if !goEdges[e] {
			t.Errorf("missing expected edge %s; got %d edges", e, len(goEdges))
		}
	}
	if len(goEdges) != len(want) {
		t.Errorf("unexpected extra edges: got %d want %d", len(goEdges), len(want))
		for e := range goEdges {
			t.Logf("  got: %s", e)
		}
	}
	if st.unresolvMethod+st.unresolvOther != 0 {
		t.Errorf("unexpected unresolved calls: method=%d other=%d", st.unresolvMethod, st.unresolvOther)
	}
}

// TestFuncLitStripping — ORIG closure suffixes (.funcN) normalize away.
func TestFuncLitStripping(t *testing.T) {
	orig, err := loadOrigEdges(filepath.Join("testdata", "orig_funclit_sample.tsv"), true)
	if err != nil {
		t.Fatalf("loadOrigEdges: %v", err)
	}
	want := edge{"tx2/sample.Alpha", "tx2/sample.Gamma"}
	if !orig[want] {
		t.Errorf("missing stripped edge %s", want)
	}
	if len(orig) != 1 {
		t.Errorf("want 1 edge, got %d", len(orig))
	}
}

func assertEdges(t *testing.T, label string, got, want []edge) {
	t.Helper()
	if len(got) != len(want) {
		t.Errorf("%s: got %d edges, want %d", label, len(got), len(want))
		for _, e := range got {
			t.Logf("  got %s: %s", label, e)
		}
		return
	}
	for i := range want {
		if got[i] != want[i] {
			t.Errorf("%s[%d]: got %s, want %s", label, i, got[i], want[i])
		}
	}
}
