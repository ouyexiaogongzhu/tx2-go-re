package main

import (
	"os"
	"path/filepath"
	"strings"
	"testing"
)

// obs-l2 wiring guard: every cluster service that builds a server.Server must
// call EnableFacts, otherwise TW2_FACTS_FILE never gets a single business fact
// (run/facts-<run>.jsonl stays missing while entry facts exist).
// M3 (auditobsdailyl2): scan cmd/ instead of a hardcoded list so a newly
// added service is covered automatically; found==0 keeps the guard from
// silently going blind if the server.New( spelling ever changes.
func TestClusterCmdsEnableFacts(t *testing.T) {
	entries, err := os.ReadDir("..") // cwd is src/cmd/tw2gate during go test
	if err != nil {
		t.Fatalf("read cmd dir: %v", err)
	}
	found := 0
	for _, e := range entries {
		if !e.IsDir() {
			continue
		}
		b, err := os.ReadFile(filepath.Join("..", e.Name(), "main.go"))
		if err != nil {
			continue // not a main package
		}
		if !strings.Contains(string(b), "server.New(") {
			continue // does not build a server.Server
		}
		found++
		if !strings.Contains(string(b), "EnableFacts(") {
			t.Errorf("%s builds server.New but never calls EnableFacts -- obs-l2 facts silent", e.Name())
		}
	}
	if found == 0 {
		t.Fatal("scan found no server.New( caller -- guard is blind")
	}
	t.Logf("scanned %d server-building cmds, all require EnableFacts", found)
}
