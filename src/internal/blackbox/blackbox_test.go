package blackbox

import (
	"errors"
	"os"
	"path/filepath"
	"strings"
	"sync"
	"testing"
	"time"
)

// bbSetup：設定 env、重讀 config、清空全域狀態（測試序貫執行）。
func bbSetup(t *testing.T, env map[string]string) {
	t.Helper()
	for k, v := range env {
		t.Setenv(k, v)
	}
	resetCfg()
	mu.Lock()
	rings = map[string]*ring{}
	st = Stats{}
	snapSeq = 0
	mu.Unlock()
	t.Cleanup(resetCfg)
}

func fullEnv(t *testing.T) string {
	t.Helper()
	dir := filepath.Join(t.TempDir(), "bb")
	bbSetup(t, map[string]string{
		"TW2_BLACKBOX":             "1",
		"TW2_BLACKBOX_SESSION_CAP": "3",
		"TW2_BLACKBOX_TOTAL_CAP":   "100",
		"TW2_BLACKBOX_DIR":         dir,
	})
	return dir
}

func TestRingFullOverwrite(t *testing.T) {
	fullEnv(t)
	for i := 1; i <= 5; i++ {
		Record("s1", Event{Op: "e", Dir: "ev"})
	}
	evs, ok := Export("s1")
	if !ok || len(evs) != 3 {
		t.Fatalf("export len=%d ok=%v, want 3 true", len(evs), ok)
	}
	if evs[0].Seq != 3 || evs[2].Seq != 5 {
		t.Fatalf("seqs=%d..%d, want oldest 3 newest 5 (覆寫最舊)", evs[0].Seq, evs[2].Seq)
	}
	got := GetStats()
	if got.Overwritten != 2 || got.Stored != 3 {
		t.Fatalf("stats %+v, want overwritten=2 stored=3", got)
	}
}

func TestGlobalCapReject(t *testing.T) {
	bbSetup(t, map[string]string{
		"TW2_BLACKBOX":             "1",
		"TW2_BLACKBOX_SESSION_CAP": "10",
		"TW2_BLACKBOX_TOTAL_CAP":   "5",
		"TW2_BLACKBOX_DIR":         filepath.Join(t.TempDir(), "bb"),
	})
	for i := 0; i < 5; i++ {
		Record("s1", Event{Op: "e", Dir: "ev"})
	}
	for i := 0; i < 3; i++ {
		Record("s2", Event{Op: "e", Dir: "ev"}) // 全域滿 → 拒收
	}
	got := GetStats()
	if got.Stored != 5 || got.Rejected != 3 {
		t.Fatalf("stats %+v, want stored=5 rejected=3（不得無限成長）", got)
	}
	if evs, _ := Export("s1"); len(evs) != 5 {
		t.Fatalf("s1 len=%d, want 5", len(evs))
	}
}

func TestSnapshotFileAndMask(t *testing.T) {
	fullEnv(t)
	Record("s1", Event{Op: "actcode_gate", Dir: "ev", Flags: "anomaly",
		Note: "acct=alice pwd=CorrectHorse1 token=tok1234567890abcdef digest=5f4dcc3b5aa765d61d8327deb882cf99 skey=29b9b0da 5bec55ec"})
	Record("s1", Event{Op: "e2", Dir: "ev"})
	p1, err := Snapshot("s1", "actcode rejected")
	if err != nil {
		t.Fatalf("snapshot: %v", err)
	}
	data, err := os.ReadFile(p1)
	if err != nil {
		t.Fatalf("read %s: %v", p1, err)
	}
	s := string(data)
	for _, secret := range []string{"alice", "CorrectHorse1", "tok1234567890abcdef", "5f4dcc3b", "29b9b0da", "5bec55ec"} {
		if strings.Contains(s, secret) {
			t.Fatalf("快照洩漏敏感值 %q:\n%s", secret, s)
		}
	}
	if !strings.Contains(s, `"session":"s1"`) || !strings.Contains(s, `"op":"actcode_gate"`) {
		t.Fatalf("快照缺 header/op:\n%s", s)
	}
	if strings.Count(s, "=***") < 4 {
		t.Fatalf("遮罩數不足:\n%s", s)
	}
	p2, err := Snapshot("s1", "again")
	if err != nil {
		t.Fatalf("snapshot2: %v", err)
	}
	if p1 == p2 {
		t.Fatalf("序號未遞增：%s", p1)
	}
	if got := GetStats(); got.ExportOK != 2 {
		t.Fatalf("export_ok=%d, want 2", got.ExportOK)
	}
	if strings.Contains(filepath.Base(p2), "/") || !strings.HasPrefix(filepath.Base(p2), "bb-s1-") {
		t.Fatalf("檔名格式：%s", filepath.Base(p2))
	}
}

// F2 審計反例：冒號／空白分隔形敏感值必須全遮；無關欄位不得被砸碎。
func TestMaskColonAndBareForms(t *testing.T) {
	fullEnv(t)
	Record("s1", Event{Op: "note", Dir: "ev",
		Note: "password: hunter2 token: zebra9xyz account: alice"})
	Record("s1", Event{Op: "reason", Dir: "ev", Note: "pwd: secret123"})
	Record("s1", Event{Op: "keep", Dir: "ev",
		Note: "op=shop_buy denied no_item cash=5000 inv=3"})
	p, err := Snapshot("s1", "F2 colon leak check")
	if err != nil {
		t.Fatalf("snapshot: %v", err)
	}
	b, err := os.ReadFile(p)
	if err != nil {
		t.Fatalf("read %s: %v", p, err)
	}
	s := string(b)
	for _, secret := range []string{"hunter2", "zebra9xyz", "alice", "secret123"} {
		if strings.Contains(s, secret) {
			t.Fatalf("F2: 冒號/空白形敏感值 %q 外洩:\n%s", secret, s)
		}
	}
	if !strings.Contains(s, "op=shop_buy denied no_item cash=5000 inv=3") {
		t.Fatalf("F2: 無關內容被過度遮罩:\n%s", s)
	}
}

func TestReleaseNoResidual(t *testing.T) {
	fullEnv(t)
	Record("s1", Event{Op: "e", Dir: "ev"})
	Record("s1", Event{Op: "e", Dir: "ev"})
	if !Release("s1") {
		t.Fatal("Release want true")
	}
	if _, ok := Export("s1"); ok {
		t.Fatal("釋放後 Export 仍可讀（殘留）")
	}
	got := GetStats()
	if got.Stored != 0 || got.Sessions != 0 || got.Released != 1 {
		t.Fatalf("stats %+v, want stored=0 sessions=0 released=1", got)
	}
	if Release("s1") || Release("nope") {
		t.Fatal("重複／未知 session Release 應回 false")
	}
	Record("s1", Event{Op: "e2", Dir: "ev"}) // 釋放後可回收
	if evs, ok := Export("s1"); !ok || len(evs) != 1 || evs[0].Seq != 1 {
		t.Fatalf("回收失敗 evs=%v ok=%v", evs, ok)
	}
}

func TestDisabledZeroCost(t *testing.T) {
	dir := filepath.Join(t.TempDir(), "bb-off")
	bbSetup(t, map[string]string{"TW2_BLACKBOX": "", "TW2_BLACKBOX_DIR": dir})
	Record("s1", Event{Op: "e", Dir: "ev"})
	if Enabled() {
		t.Fatal("關閉時 Enabled() 應為 false")
	}
	if _, ok := Export("s1"); ok {
		t.Fatal("關閉時 Export 不應有資料")
	}
	if _, err := Snapshot("s1", "r"); !errors.Is(err, ErrDisabled) {
		t.Fatalf("關閉時 Snapshot err=%v, want ErrDisabled", err)
	}
	if got := GetStats(); got.Stored != 0 || got.Sessions != 0 {
		t.Fatalf("關閉時 stats %+v, want 零", got)
	}
	if _, err := os.Stat(dir); !os.IsNotExist(err) {
		t.Fatalf("關閉時不應建目錄 %s (err=%v)", dir, err)
	}
}

func TestIdleSweep(t *testing.T) {
	fullEnv(t)
	oldTTL, oldNow := idleTTL, nowFunc
	idleTTL = time.Minute
	fake := time.Now()
	nowFunc = func() time.Time { return fake }
	t.Cleanup(func() { idleTTL, nowFunc = oldTTL, oldNow })

	Record("s1", Event{Op: "e", Dir: "ev"})
	fake = fake.Add(2 * time.Minute)
	Record("s2", Event{Op: "e", Dir: "ev"}) // sweep 應回收 s1
	if _, ok := Export("s1"); ok {
		t.Fatal("閒置 session 未回收")
	}
	if _, ok := Export("s2"); !ok {
		t.Fatal("新 session 被誤回收")
	}
}

func TestConcurrent(t *testing.T) {
	fullEnv(t)
	for _, id := range []string{"a", "b", "c", "d"} {
		Record(id, Event{Op: "seed", Dir: "ev"}) // 播種，Snapshot 不致空環
	}
	var wg sync.WaitGroup
	for g := 0; g < 8; g++ {
		wg.Add(1)
		go func(g int) {
			defer wg.Done()
			for i := 0; i < 25; i++ {
				Record(string(rune('a'+g%4)), Event{Op: "e", Dir: "ev"})
			}
		}(g)
	}
	for k := 0; k < 4; k++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			for i := 0; i < 5; i++ {
				if _, err := Snapshot("a", "concurrent"); err != nil {
					t.Errorf("snapshot: %v", err)
				}
				_ = GetStats()
			}
		}()
	}
	wg.Wait()
	total := 0
	for _, id := range []string{"a", "b", "c", "d"} {
		evs, ok := Export(id)
		if !ok {
			t.Fatalf("session %s 環遺失", id)
		}
		if len(evs) > 3 {
			t.Fatalf("session %s 環上限失守 len=%d", id, len(evs))
		}
		total += len(evs)
	}
	got := GetStats()
	if int64(total) != got.Stored {
		t.Fatalf("stored %d != 各環合計 %d", got.Stored, total)
	}
	if got.Overwritten != int64(204-total) {
		t.Fatalf("overwritten=%d, want %d", got.Overwritten, 204-total)
	}
	if got.ExportOK == 0 || got.ExportFail != 0 {
		t.Fatalf("stats %+v", got)
	}
}
