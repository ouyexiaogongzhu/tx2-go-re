package main

import (
	"os"
	"os/exec"
	"path/filepath"
	"strconv"
	"testing"
	"time"

	"tx2/cmd/svclib"
	"tx2/internal/logg"
)

// 51 插曲 (pk-c1a3c201) 重現素材：bootstrap round-1 只起 gate，其餘服務
// never-started（st.Running==false）＋stale pidfile，舊 tick() 一律 continue
// 永不補拉。本檔釘死：pidfile 過期（無 live 行程認領）→ tick 補拉；
// pidfile 健在 → 照舊只採用、唔 spawn 第二條（服務發現語義不變）。

// stageFakeExe copies /bin/sleep under a unique name without starting it
// (spawn target for supervisor pull-up tests).
func stageFakeExe(t *testing.T, name string) string {
	t.Helper()
	exe := filepath.Join(t.TempDir(), name)
	b, err := os.ReadFile("/bin/sleep")
	if err != nil {
		t.Skipf("cannot stage fake svc binary: %v", err)
	}
	if err := os.WriteFile(exe, b, 0o755); err != nil {
		t.Skipf("cannot stage fake svc binary: %v", err)
	}
	return exe
}

// deadPid returns a pid that is dead AND reaped (kill(pid,0) fails).
func deadPid(t *testing.T) int {
	t.Helper()
	exe := stageFakeExe(t, "tw2sbrdead")
	cmd := exec.Command(exe, "120")
	if err := cmd.Start(); err != nil {
		t.Fatalf("start throwaway: %v", err)
	}
	pid := cmd.Process.Pid
	_ = cmd.Process.Kill()
	_, _ = cmd.Process.Wait()
	return pid
}

func newTickSup(svcs ...*svcState) *Sup {
	s := &Sup{
		cfg: cfg{tickMS: 20, probeFailN: 1, backoffMS: 10, backoffMaxMS: 20, maxRestarts: 3, fatalRetryMS: 1000},
		ini: &svclib.Conf{ShutdownMS: 100}, topo: &topo{},
		lg:  logg.New("tw2cluster-test", false, ""),
	}
	s.byName = map[string]*svcState{}
	for _, st := range svcs {
		s.svcs = append(s.svcs, st)
		s.byName[st.Name] = st
	}
	return s
}

// RED（51 插曲 pk-c1a3c201）：never-started＋stale pidfile（指住已死 pid）嘅
// 服務，tick() 必須視為 not-running 補拉，唔可以 continue 跳過永不補。
func TestTickPullsNeverStartedWithStalePidFile(t *testing.T) {
	tmp := t.TempDir()
	t.Setenv("TW2_ROOT", tmp) // run/ 產物全部落 temp，唔掂 repo run/

	const fakeName = "tw2sbrpull"
	if err := os.WriteFile(filepath.Join(svclib.EnsureDir("run"), fakeName+".pid"), []byte(strconv.Itoa(deadPid(t))+"\n"), 0o644); err != nil {
		t.Fatalf("write stale pid file: %v", err)
	}
	exe := stageFakeExe(t, fakeName)

	st := &svcState{Name: fakeName, Exe: exe, Args: []string{"120"}} // never started
	sup := newTickSup(st)

	deadline := time.Now().Add(5 * time.Second)
	for time.Now().Before(deadline) {
		sup.tick(time.Now())
		sup.mu.Lock()
		running := st.Running
		sup.mu.Unlock()
		if running && svclib.ProcAlive(fakeName) {
			// 收拾 spawn 出嚟嘅子進程
			if pid, err := svclib.ReadPid(fakeName); err == nil {
				_ = svclib.SignalPid(pid, termSignal())
			}
			return
		}
		time.Sleep(20 * time.Millisecond)
	}
	t.Fatalf("never-started %s with stale pidfile was never pulled by tick() (Running=%v)", fakeName, st.Running)
}

// 回歸保護：pidfile 健在（live 行程認領）嘅 never-started 服務照舊只採用，
// tick 唔可以 spawn 第二條（服務發現語義不變）。
func TestTickAdoptsLivePidFileWithoutRespawn(t *testing.T) {
	tmp := t.TempDir()
	t.Setenv("TW2_ROOT", tmp)

	const fakeName = "tw2sbradopt"
	pid, exe := startFakeSvc(t, fakeName)
	if err := os.WriteFile(filepath.Join(svclib.EnsureDir("run"), fakeName+".pid"), []byte(strconv.Itoa(pid)+"\n"), 0o644); err != nil {
		t.Fatalf("write pid file: %v", err)
	}

	st := &svcState{Name: fakeName, Exe: exe, Args: []string{"120"}} // never started, but live owner exists
	sup := newTickSup(st)

	for i := 0; i < 5; i++ {
		sup.tick(time.Now())
		time.Sleep(10 * time.Millisecond)
	}
	sup.mu.Lock()
	defer sup.mu.Unlock()
	if !st.Running {
		t.Fatalf("live pidfile owner not adopted: %s Running=false", fakeName)
	}
	cur, err := svclib.ReadPid(fakeName)
	if err != nil || cur != pid {
		t.Fatalf("pid file rewritten %v→%d (unexpected respawn)", err, cur)
	}
}
