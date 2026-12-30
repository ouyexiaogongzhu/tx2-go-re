package main

import (
	"os"
	"os/exec"
	"path/filepath"
	"strconv"
	"strings"
	"testing"
	"time"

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

// buildFakeExe compiles the tiny sleeper binary (see startFakeSvc).
func buildFakeExe(t *testing.T, name string) string {
	t.Helper()
	dir := t.TempDir()
	exe := filepath.Join(dir, name)
	src := filepath.Join(dir, "main.go")
	srcCode := `package main

import (
	"os"
	"strconv"
	"time"
)

func main() {
	if len(os.Args) < 2 {
		os.Exit(1) // no args: exit at once (zombie test path)
	}
	n, err := strconv.Atoi(os.Args[1])
	if err != nil || n <= 0 {
		os.Exit(1)
	}
	time.Sleep(time.Duration(n) * time.Second)
}
`
	if err := os.WriteFile(src, []byte(srcCode), 0o644); err != nil {
		t.Skipf("cannot stage fake svc source: %v", err)
	}
	build := exec.Command("go", "build", "-o", exe, src)
	if out, err := build.CombinedOutput(); err != nil {
		t.Skipf("cannot build fake svc binary: %v: %s", err, out)
	}
	return exe
}

// startFakeSvc builds a tiny Go sleeper under a unique name (its comm becomes
// that name, so pgrep -x can find it) and starts it. 唔可以用 copy /bin/sleep：
// 呢部機嘅 coreutils 係 multicall（uutils 按 argv[0] 派發），copy 改名後即刻
// usage-exit，fake svc 未 halt 已經變 zombie，kill 斷言全部空轉（lane34
// 20261230 發現；原有兩條 halt 測試一直 pass 喺空轉上）。
func startFakeSvc(t *testing.T, name string) (pid int, exe string) {
	t.Helper()
	exe = buildFakeExe(t, name)
	cmd := exec.Command(exe, "600")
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

// RED (#28 事故 20261230 14:18-14:25): `tw2cluster stop` 經 PidsByName 全機
// pgrep -x 誤殺同機其他 conf（production12＋relogin12）同名服務。新邊界：
// 名字掃到嘅候選必須 /proc/<pid>/exe 等於本 conf 自己嘅 exe 路徑先可以殺，
// 唔同 root 嘅同名服務要原全無事。
func TestHaltSparesOtherConfSameExeName(t *testing.T) {
	rootA := t.TempDir()
	t.Setenv("TW2_ROOT", rootA)

	const fakeName = "tw2lane34conf"
	ownPID, ownExe := startFakeSvc(t, fakeName)     // 本 conf 孤兒（無 pid 檔）
	otherPID, otherExe := startFakeSvc(t, fakeName) // 另一 conf 同名服務
	if filepath.Dir(otherExe) == filepath.Dir(ownExe) {
		t.Fatalf("two confs must use separate roots, got %s twice", filepath.Dir(ownExe))
	}

	st := &svcState{Name: fakeName, Exe: ownExe} // 只註冊本 conf 嘅 exe 路徑
	sup := newHaltSup(1500, st)
	sup.halt()

	if procNotZombie(ownPID) {
		t.Fatalf("own conf orphan pid=%d survived halt", ownPID)
	}
	if !procNotZombie(otherPID) {
		t.Fatalf("OTHER conf same-named service pid=%d was killed by our stop (#28 regression)", otherPID)
	}
}

// pid 檔俾第個 conf 嘅活 pid 佔咗（pid 重用／stale pidfile 指住他人）：唔可以
// 照殺，本 conf 真正嘅孤兒照樣要收割。
func TestHaltSparesPidfileReusedByOtherConf(t *testing.T) {
	rootA := t.TempDir()
	t.Setenv("TW2_ROOT", rootA)

	const fakeName = "tw2lane34pid"
	ownPID, ownExe := startFakeSvc(t, fakeName)
	otherPID, _ := startFakeSvc(t, fakeName)
	if err := os.WriteFile(filepath.Join(svclib.EnsureDir("run"), fakeName+".pid"), []byte(strconv.Itoa(otherPID)+"\n"), 0o644); err != nil {
		t.Fatalf("write pid file: %v", err)
	}

	st := &svcState{Name: fakeName, Exe: ownExe}
	sup := newHaltSup(1500, st)
	sup.halt()

	if procNotZombie(ownPID) {
		t.Fatalf("own conf orphan pid=%d survived halt", ownPID)
	}
	if !procNotZombie(otherPID) {
		t.Fatalf("pid-file pid=%d (other conf's live service) was signalled — pidfile must be exe-validated", otherPID)
	}
}

// zombie 未收屍時 kill(pid,0) 仲回成功，但 /proc/<pid>/exe 已經消失 ——
// IsExe 必須回 false，zombie 唔會被當活而照殺（#28 取證：defunct 被當活）。
func TestIsExeFalseForZombie(t *testing.T) {
	exe := buildFakeExe(t, "tw2lane34zombie")
	cmd := exec.Command(exe) // 冇參數 → 即刻退出，測試進程冇 Wait → zombie
	if err := cmd.Start(); err != nil {
		t.Fatalf("start: %v", err)
	}
	pid := cmd.Process.Pid
	t.Cleanup(func() { _, _ = cmd.Process.Wait() })

	dead := false
	for i := 0; i < 100; i++ {
		b, err := os.ReadFile("/proc/" + strconv.Itoa(pid) + "/stat")
		if err == nil {
			f := strings.Fields(string(b))
			if len(f) >= 3 && f[2] == "Z" {
				dead = true
				break
			}
		} else {
			t.Fatalf("pid %d gone entirely (reaped?) — cannot test zombie path", pid)
		}
		time.Sleep(20 * time.Millisecond)
	}
	if !dead {
		t.Skipf("pid %d never became zombie", pid)
	}
	if _, ok := svclib.PidExe(pid); ok {
		t.Fatalf("zombie pid=%d still resolves /proc/<pid>/exe", pid)
	}
	if svclib.IsExe(pid, exe) {
		t.Fatalf("IsExe says zombie pid=%d runs %s", pid, exe)
	}
}
