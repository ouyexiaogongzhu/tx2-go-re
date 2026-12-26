package main

import (
	"os"
	"strings"
	"testing"
)

// obs-l2 wiring guard: every cluster service that builds a server.Server must
// call EnableFacts, otherwise TW2_FACTS_FILE never gets a single business fact
// (the run/facts-<run>.jsonl file stays missing while entry facts exist).
func TestClusterCmdsEnableFacts(t *testing.T) {
	for _, p := range []string{"main.go", "../tw2map/main.go", "../tw2server/main.go", "../tw2e2e/main.go"} {
		b, err := os.ReadFile(p)
		if err != nil {
			t.Fatalf("read %s: %v", p, err)
		}
		if !strings.Contains(string(b), "EnableFacts(") {
			t.Errorf("%s builds server.New but never calls EnableFacts — obs-l2 facts silent", p)
		}
	}
}
