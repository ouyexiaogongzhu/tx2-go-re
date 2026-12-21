package main

import (
	"fmt"
	"os"
	"strings"
	"testing"

	"tx2/internal/logg"
)

type sinkFunc func(string)

func (f sinkFunc) Info(m string)  { f(m) }
func (f sinkFunc) Error(m string) { f(m) }

func TestAnnounceLogPathBranches(t *testing.T) {
	var got []string
	sink := sinkFunc(func(m string) { got = append(got, m) })

	announceLogPath(&logPathConfig{Log: sink}) // nil path -> Info only
	if len(got) != 1 || got[0] != logPathUnsetMsg {
		t.Fatalf("nil path: %v", got)
	}

	got = got[:0]
	announceLogPath(&logPathConfig{Log: sink, Path: "/tmp/a.log", Flag: true, Detail: "rot=7"})
	if len(got) != 1 || got[0] != logPathDetailPre+"/tmp/a.log"+"rot=7" {
		t.Fatalf("flag branch: %v", got)
	}

	got = got[:0]
	announceLogPath(&logPathConfig{Log: sink, Path: "/tmp/a.log", Detail: "rot=7"})
	want := fmt.Sprintf(logPathErrFormat, "/tmp/a.log", "rot=7")
	if len(got) != 1 || got[0] != want {
		t.Fatalf("error branch: %v", got)
	}
}

func TestPrintEnvWarningsNilLogger(t *testing.T) {
	old := os.Stderr
	r, w, _ := os.Pipe()
	os.Stderr = w
	printEnvWarnings(nil) // nil logger → stderr path, must not panic
	w.Close()
	os.Stderr = old
	out, err := readAll(r)
	if err != nil {
		t.Fatalf("readAll: %v", err)
	}
	for _, line := range strings.Split(strings.TrimRight(string(out), "\n"), "\n") {
		if line == "" {
			continue
		}
		if !strings.Contains(line, "TW2") && !strings.HasPrefix(line, "env: ") {
			t.Fatalf("unexpected line %q", line)
		}
	}
}

func TestResetDBFreshPath(t *testing.T) {
	dir := t.TempDir()
	dbPath := dir + "/fresh.db"
	lg := logg.New("test", false, "")
	resetDB(lg, dbPath) // 無舊檔：行 no-rotate 分支，重建 store
	if _, err := os.Stat(dbPath); err != nil {
		t.Fatalf("db not created: %v", err)
	}
}
