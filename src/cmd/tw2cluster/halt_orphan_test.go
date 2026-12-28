package main

import (
	"os"
	"os/exec"
	"path/filepath"
	"strconv"
	"strings"
	"testing"

	"tx2/cmd/svclib"
	"tx2/internal/logg"
)

// procNotZombie: kill(pid,0) 對 zombie 都回成功（未 Wait 收屍），要睇 state。
func procNotZombie(pid int) bool {
	b, err := os.ReadFile("/proc/" + strconv.Itoa(pid) + "/stat")
	if err != nil {
		return false
	}
	fields := strings.Fields(string(b))
	if len(fields) < 3 {
		return false
	}
	return fields[2] != "Z"
}

// startFakeSvc copies /bin/sleep under a unique name (its comm becomes that
// name, so pgrep -x can find it) and starts it.
func startFakeSvc(t *testing.T, name string) (pid int, exe string) {
	t.Helper()
	exe = filepath.Join(t.TempDir(), name)
	b, err := os.ReadFile("/bin/sleep")
	if err != nil {
		t.Skipf("cannot stage fake svc binary: %v", err)
	}
	if err := os.WriteFile(exe, b, 0o755); err != nil {
		t.Skipf("cannot stage fake svc binary: %v", err)
	}
	cmd := exec.Command(exe, "120")
	if err := cmd.Start(); err != nil {
		t.Fatalf("start %s: %v", name, err)
	}
	pid = cmd.Process.Pid
	if !procNotZombie(pid) {
		t.Fatalf("%s died immediately", name)
	}
	t.Cleanup(func() {
		_ = cmd.Process.Kill()
		_, _ = cmd.Process.Wait()
	})
	return pid, exe
}

func newHaltSup(shutdownMS int, svcs ...*svcState) *Sup {
	s := &Sup{ini: &svclib.Conf{ShutdownMS: shutdownMS}, lg: logg.New("tw2cluster-test", false, ""), byName: map[string]*svcState{}}
	s.svcs = append(s.svcs, svcs...)
	for _, st := range svcs {
		s.byName[st.Name] = st
	}
	return s
}

// RED (fix-log 20261228 附錄R7 觀察3): run/<name>.pid 過期／缺失嘅孤兒子進程
// （r5 時代 tw2chat/tw2team）喺 `tw2cluster stop` 後存活成晚。halt 必須用
// 行程名收割 roster 全部子進程，唔可以淨係信 pid 檔。
func TestHaltReapsOrphanWithoutPidFile(t *testing.T) {
	tmp := t.TempDir()
	t.Setenv("TW2_ROOT", tmp) // run/ 產物全部落 temp，唔掂 repo run/

	const fakeName = "tw2haltorphan"
	pid, exe := startFakeSvc(t, fakeName)
	// 冇寫 pid 檔＝模擬孤兒（stale/missing run/<name>.pid）

	st := &svcState{Name: fakeName, Exe: exe}
	sup := newHaltSup(1500, st)
	sup.halt()

	if procNotZombie(pid) {
		t.Fatalf("orphan %s pid=%d survived halt (no pid file)", fakeName, pid)
	}
}

// 回歸保護：pid 檔健在嘅子進程照舊被 TERM。
func TestHaltStillReapsPidFileChild(t *testing.T) {
	tmp := t.TempDir()
	t.Setenv("TW2_ROOT", tmp)

	const fakeName = "tw2haltchild"
	pid, exe := startFakeSvc(t, fakeName)
	if err := os.WriteFile(filepath.Join(svclib.EnsureDir("run"), fakeName+".pid"), []byte(strconv.Itoa(pid)+"\n"), 0o644); err != nil {
		t.Fatalf("write pid file: %v", err)
	}

	st := &svcState{Name: fakeName, Exe: exe}
	sup := newHaltSup(1500, st)
	sup.halt()

	if procNotZombie(pid) {
		t.Fatalf("pid-file child %s pid=%d survived halt", fakeName, pid)
	}
}
