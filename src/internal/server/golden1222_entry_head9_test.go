package server

// golden1222_entry_head9_test.go — entryReplay 資產頭 9 幀鎖（G5 覆核最小修法
// 2026-12-26，report tx2/reports/golden-g5-worldentry.md）。窗口 C2-rel
// 1390→1078（at 起點前移至 ≈1000）後，入口 bundle 頭 9 幀（ORIG #426-#435）
// 補進 golden1222-entry.json。本測試只鎖資產（replay 輸入），不驅動 live
// 發送路徑：
//  1. 恰 1 幀 ch=0 且 raw == 00800006010000000600（0080 loginReply flag=6）；
//  2. 0x81/0x82（選角族）不得出現在 entry replay（歸選角資產）；
//  3. 頭 9 幀順序 ack ca/cb → 0006 → 0008×2 → 0007 → 0080 → 9c 33 →
//     9c ed 逐幀逐欄釘死（d 字面量直接取自資產檔），第 10 幀即既有風暴
//     首幀（1391）——既有 720 幀前綴未動。

import (
	"bytes"
	"encoding/json"
	"net"
	"os"
	"path/filepath"
	"strings"
	"testing"
	"time"
)

func TestGolden1222EntryReplayHead9Asset(t *testing.T) {
	root, err := filepath.Abs("../../..")
	if err != nil {
		t.Fatal(err)
	}
	b, err := os.ReadFile(filepath.Join(root, "data", "statics", "golden1222-entry.json"))
	if err != nil {
		t.Fatalf("golden1222-entry.json missing: %v", err)
	}
	var doc struct {
		Space  int                `json:"space"`
		Count  int                `json:"count"`
		Frames []entryReplayFrame `json:"frames"`
	}
	if err := json.Unmarshal(b, &doc); err != nil {
		t.Fatalf("json: %v", err)
	}
	if doc.Space != 0 {
		t.Fatalf("space=%d want 0（loadStatics 忽略前提）", doc.Space)
	}
	if doc.Count != len(doc.Frames) {
		t.Fatalf("count=%d frames=%d 不一致", doc.Count, len(doc.Frames))
	}
	if len(doc.Frames) != 729 {
		t.Fatalf("frames=%d want 729（720 既有 + 9 頭幀）", len(doc.Frames))
	}

	// ① 恰 1 幀 ch=0 0080 flag=6（ORIG 進世界 bundle 尾幀，10B 裸幀）
	flag6 := 0
	for _, f := range doc.Frames {
		if f.Ch == 0 && f.D == "00800006010000000600" {
			flag6++
		}
	}
	if flag6 != 1 {
		t.Fatalf("ch=0 flag6 幀數=%d want 1", flag6)
	}

	// ② 0x81/0x82 不得出現：ch=0 看 raw op 頭 2B，ch=1 看 body 首 byte
	for i, f := range doc.Frames {
		if f.Ch == 0 && len(f.D) >= 4 && (f.D[:4] == "0081" || f.D[:4] == "0082") {
			t.Fatalf("frames[%d]: 選角族 0x81/0x82 混入 entry replay（%s…）", i, f.D[:12])
		}
		if f.Ch == 1 && len(f.D) >= 2 && (f.D[:2] == "81" || f.D[:2] == "82") {
			t.Fatalf("frames[%d]: 選角族 body op 0x81/0x82 混入 entry replay", i)
		}
	}

	// ③ 頭 9 幀逐幀逐欄釘死（at = 實擬合 1000.000×(t−360.594)；ch=1 d=datagram[6:-9]，
	//    15B ack 無 body；ch=0 d=裸 datagram raw）
	head := []struct {
		at int
		ch int
		d  string
	}{
		{at: 1068, ch: 1, d: ""},
		{at: 1131, ch: 1, d: ""},
		{at: 1146, ch: 0, d: "00060006020000000400"},
		{at: 1146, ch: 0, d: "" +
			"0008005d01000000000000000000000001000000803f00000000000000000000" +
			"0000000000000000803f000000000000000000000000000000000000803f0000" +
			"00000000000000000000000000000000803f756e697665727365732f65672f6a" +
			"6e"},
		{at: 1146, ch: 0, d: "000800160100000000000000000000000000c9b8ad4600000041"},
		{at: 1160, ch: 0, d: "" +
			"0007026d010000000000000000c0c5440000803f000097c30000000000000000" +
			"0000000000010200000000005c000000f0000000020000000000000000000000" +
			"000000803f030000004a01300000000300000000000000000006000000030003" +
			"0006000400040006000300000006000600000008000000060006000000000000" +
			"0000000000000003000000000000000000180000000000000000000000000000" +
			"0000000000000000000000000000000000ff000000000000000000000000000c" +
			"b6a5b6a5b6a5b6a5b5d8b7bd0000000000000000000000000000000000090201" +
			"0000803f00020000000000007800010000000000000000000000000000000000" +
			"0000000000000000000000000000000000000000010600060006000600060006" +
			"0006000600060006000600060006005c000000f0000000000000000000000000" +
			"000000000002000000000000000000000000020000000580024b002e0580024b" +
			"002e00000000000000000680027d71002e000000000000000000000680027d71" +
			"002e0000000000000000000000000680027d71002e0000000000000000000000" +
			"0000000000060000001a80025d7100285d7101284b004b00655d7102284b004b" +
			"0065652e1a80025d7100285d7101284b004b00655d7102284b004b0065652e1a" +
			"80025d7100285d7101284b004b00655d7102284b004b0065652e1a80025d7100" +
			"285d7101284b004b00655d7102284b004b0065652e1a80025d7100285d710128" +
			"4b004b00655d7102284b004b0065652e1a80025d7100285d7101284b004b0065" +
			"5d7102284b004b0065652e0680027d71002e0400000000000000000000000000" +
			"0000000000000000000000000000000000"},
		{at: 1160, ch: 0, d: "00800006010000000600"},
		{at: 1161, ch: 1, d: "330200000000c0c5440000803f000097c3000000000000000000000000"},
		{at: 1311, ch: 1, d: "ed000c020000000200000000000000"},
	}
	for i, w := range head {
		g := doc.Frames[i]
		if g.At != w.at || g.Ch != w.ch {
			t.Fatalf("head[%d]: got {at=%d ch=%d} want {at=%d ch=%d}", i, g.At, g.Ch, w.at, w.ch)
		}
		if g.D != w.d {
			t.Fatalf("head[%d]: d 不符（at=%d）\n got  %s\n want %s", i, w.at, g.D, w.d)
		}
	}

	// 既有 720 幀前綴未動：第 10 幀 = 舊首幀（風暴頭），末幀不變
	if g := doc.Frames[9]; g.At != 1391 || g.Ch != 1 || g.D != "0c010040000a" {
		t.Fatalf("frames[9]={%d %d %s} want {1391 1 0c010040000a}", g.At, g.Ch, g.D)
	}
	if g := doc.Frames[728]; g.At != 23961 || g.D != "e60008020000000a000000" {
		t.Fatalf("frames[728]={%d %s} want {23961 e60008020000000a000000}", g.At, g.D)
	}

	// at 單調非遞減（paced 發送順序前提）
	for i := 1; i < len(doc.Frames); i++ {
		if doc.Frames[i].At < doc.Frames[i-1].At {
			t.Fatalf("at 非單調 @%d: %d < %d", i, doc.Frames[i].At, doc.Frames[i-1].At)
		}
	}
}

// ---- replayOnly live window（2026-12-26）：doc 含頭 → 合成頭整段跳過 ----

// entryReplayTestReset 清掉 package 級 doc 快取，讓單一測試釘死下一次
// 進世界會載到哪份 doc（快取正常永不重置；收尾清回未載入狀態＝今日
// 首次 probe 行為，不影響其他測試）。
func entryReplayTestReset(t *testing.T) {
	t.Helper()
	reset := func() {
		entryReplayMu.Lock()
		entryReplayFound = false
		entryReplayCached = nil
		entryReplayMu.Unlock()
	}
	reset()
	t.Cleanup(reset)
}

type entryRxFrame struct {
	atMs int
	b    []byte
}

// 全窗口 drain：synth flag6@resetAt+222ms、doc flag6@+1160ms — 舊 dedupe
// 測 ~250ms 即 break，結構上抓不到雙送；本 drain 收滿 3200ms，蓋過 doc
// 頭全段（-paced +1311ms）與風暴首段（+1391ms）。
func entryDrainWindow(t *testing.T, rx *net.UDPConn, t0 time.Time, total time.Duration) []entryRxFrame {
	t.Helper()
	end := t0.Add(total)
	rx.SetReadDeadline(end)
	buf := make([]byte, 65535)
	var out []entryRxFrame
	for time.Now().Before(end) {
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			continue
		}
		b := make([]byte, n)
		copy(b, buf[:n])
		out = append(out, entryRxFrame{int(time.Since(t0).Milliseconds()), b})
	}
	return out
}

// entryWireFamily：mercury [00][id]（合成 mercFrame 與 ch=0 bare replay
// 同形）→ id；9c01 通道信封 → body 首 byte（op）。15B 空 body ack 無 op —
// len≥16 才取 b[6]，避免把 seq byte 當 op。
func entryWireFamily(b []byte) (byte, bool) {
	if len(b) >= 4 && b[0] == 0x00 {
		return b[1], true
	}
	if len(b) >= 16 && b[0] == 0x9c && b[1] == 0x01 {
		return b[6], true
	}
	return 0, false
}

// entrySplitHead 頭窗切割：首幀 → 首個 0xed 通道幀 +30ms。不用固定壁鐘窗
// — 程序第一個 entry 有 ~0.4-0.7s 惰性起步延遲（實測 epoch 441/663ms，
// paced 間距本身不變），斷言對象是 schedule 相對序列（0005→ed 全程
// 1311ms > 票面要求的 ≥1006ms 窗）；風暴首幀在 ed+80ms，+30ms 餘量把
// 頭窗與風暴/維護切開。
func entrySplitHead(fr []entryRxFrame) (head, rest []entryRxFrame) {
	edIdx := -1
	for i, f := range fr {
		if fam, ok := entryWireFamily(f.b); ok && fam == 0xed {
			edIdx = i
			break
		}
	}
	if edIdx < 0 {
		return fr, nil
	}
	cut := fr[edIdx].atMs + 30
	for _, f := range fr {
		if f.atMs <= cut {
			head = append(head, f)
		} else {
			rest = append(rest, f)
		}
	}
	return head, rest
}

func TestGolden1222EntryReplayHeadLiveWindow(t *testing.T) {
	root, err := filepath.Abs("../../..")
	if err != nil {
		t.Fatal(err)
	}

	countFam := func(fr []entryRxFrame) map[byte]int {
		m := map[byte]int{}
		for _, f := range fr {
			if fam, ok := entryWireFamily(f.b); ok {
				m[fam]++
			}
		}
		return m
	}
	countFlag6 := func(fr []entryRxFrame) int {
		n := 0
		for _, f := range fr {
			// 合成 mercLoginStatus(1,6) 與 doc raw 同為 10B 00800006010000000600
			if bytes.HasPrefix(f.b, []byte{0x00, 0x80, 0x00, 0x06, 0x01, 0x00, 0x00, 0x00, 0x06}) {
				n++
			}
		}
		return n
	}
	assertHeadOnce := func(t *testing.T, m map[byte]int) {
		t.Helper()
		for fam, want := range map[byte]int{0x06: 1, 0x08: 2, 0x07: 1, 0x33: 1, 0xed: 1} {
			if m[fam] != want {
				t.Errorf("head window family %02x: got %d, want %d", fam, m[fam], want)
			}
		}
	}

	// ① doc 無頭（舊資產/fallback）→ 合成頭照舊：頭窗每族恰 1 次。
	t.Run("docAbsentSynthHeadUnchanged", func(t *testing.T) {
		entryReplayTestReset(t)
		t.Setenv("TW2_ROOT", t.TempDir()) // probe 落空 → entryReplayFrames()==nil
		s, sess, rx := c3DedupeTestHarness(t)
		t0 := time.Now()
		c3FireSelect(s, sess, "C3DedupeChar")
		fr := entryDrainWindow(t, rx, t0, 3200*time.Millisecond)
		head, _ := entrySplitHead(fr)
		m := countFam(head)
		assertHeadOnce(t, m)
		if m[0x80] != 1 {
			t.Errorf("head window family 80: got %d, want 1", m[0x80])
		}
		if n := countFlag6(fr); n != 1 { // 全窗口 flag=6 恰 1（禁項）
			t.Errorf("flag=6 frames (full window): got %d, want 1", n)
		}
	})

	// ② doc 含頭（真 729 幀資產）→ replayOnly 短路：整段窗口每族恰 1 次
	//（pre-fix：合成頭＋doc 頭同槽雙送 flag=6×2；post-fix：synth 頭跳過），
	// 既有 720 幀風暴不被丢（0x0c 風暴幀在 ed+80ms 後仍到）。
	t.Run("docPresentReplayOnlyHeadOnce", func(t *testing.T) {
		entryReplayTestReset(t)
		t.Setenv("TW2_ROOT", root)
		if entryReplayFrames() == nil {
			t.Fatalf("entryReplay doc not loadable from %s", root)
		}
		s, sess, rx := c3DedupeTestHarness(t)
		t0 := time.Now()
		c3FireSelect(s, sess, "C3DedupeChar")
		fr := entryDrainWindow(t, rx, t0, 3200*time.Millisecond)
		head, rest := entrySplitHead(fr)
		m := countFam(head)
		assertHeadOnce(t, m)
		if m[0x80] != 1 {
			t.Errorf("head window family 80: got %d, want 1", m[0x80])
		}
		if n := countFlag6(fr); n != 1 { // 「入場只 1 次」禁項：flag=6 全窗口恰 1
			t.Errorf("flag=6 frames (full window): got %d, want 1", n)
		}
		storm := 0
		for _, f := range rest {
			if fam, ok := entryWireFamily(f.b); ok && fam == 0x0c {
				storm++
			}
		}
		if storm == 0 {
			t.Errorf("no 0x0c storm frame after head window — doc replay dropped the 720-frame storm head")
		}
	})
}

// TestGolden1222EntryReplayNoSessionKey — replay-pacer 票（fix/replay-pacer
// 2026-12-26）defect(b) verdict 鎖：replay 資產不得帶 golden-1222 會話 key
// ba853d8a（任一位元組序）——資產帶 key 會讓 ch=0 裸幀把外會 key 直送客戶端、
// ch=1 重建雙層 envelope。ch=0 也不得存 9c01 envelope：envelope（key/seq/echo）
// 只能由 server_login.go:2687 的 ch=1 路徑以當前 sess key 重建。
func TestGolden1222EntryReplayNoSessionKey(t *testing.T) {
	root, err := filepath.Abs("../../..")
	if err != nil {
		t.Fatal(err)
	}
	b, err := os.ReadFile(filepath.Join(root, "data", "statics", "golden1222-entry.json"))
	if err != nil {
		t.Fatalf("golden1222-entry.json missing: %v", err)
	}
	var doc struct {
		Frames []entryReplayFrame `json:"frames"`
	}
	if err := json.Unmarshal(b, &doc); err != nil {
		t.Fatalf("json: %v", err)
	}
	for i, f := range doc.Frames {
		d := strings.ToLower(f.D)
		if strings.Contains(d, "ba853d8a") || strings.Contains(d, "8a3d85ba") {
			t.Fatalf("frames[%d] ch=%d 帶 golden-1222 會話 key ba853d8a（資產必須無 key，envelope 由 ch=1 重建路徑以當前 sess key 合成）", i, f.Ch)
		}
		if f.Ch == 0 && strings.HasPrefix(d, "9c01") {
			t.Fatalf("frames[%d] ch=0 帶 9c01 envelope（ch=0 只准裸 clientInterface 幀；envelope 歸 ch=1 重建路徑）", i)
		}
	}
}

// TestEntryReplayPacerStopsOnTeardown — replay-pacer 票 defect(a) verdict 鎖
// （2026-12-26）：paced entry replay 必須在 entry teardown 後停送。生產登出
// 鏈 onDisconnect 蓋 C0LogoutAt → c0LogoutTick（寬限 TW2_C0_LOGOUT_MS 預設
// 1200ms）→ freeEntry＝aoiLeave+worldDelete+gridDrop，只從 world map 刪除、
// 不 nil Sess（全 src 樹無 `Sess = nil`）→ 迴圈外提升的 ee 三項 guard
// （ee/ee.Sess/ee.SpaceID，server_login.go:2933）結構上永不觸發；sessDead
// 預設 30s（TW2_DEAD_CLIENT_SEC）大於重放窗尾 23961ms，同樣擋不住。本測試
// 走同一生產 teardown 鏈，斷言 teardown 時點後（80ms 排程容差）不再有幀：
// doc-absent legacy 尾步 selfPos@1161/selfEd@1311 在 pre-fix 會於 teardown
// 後到達（紅），post-fix 每步以 worldGet(ee.Key)!=ee 身分複檢即中止（綠）。
func TestEntryReplayPacerStopsOnTeardown(t *testing.T) {
	t.Setenv("TW2_ROOT", t.TempDir()) // doc absent → legacy synth（ paced 尾 ~1311ms）
	entryReplayTestReset(t)
	s, sess, rx := c3DedupeTestHarness(t)
	t0 := time.Now()
	c3FireSelect(s, sess, "C3DedupeChar")

	// 首批 paced 幀（cold 0006@+208ms）落地後，走生產 teardown 鏈：
	time.Sleep(400 * time.Millisecond)
	sess.C0LogoutAt = time.Now().Add(-2 * time.Second) // 越過 1200ms 寬限
	s.c0LogoutTick()                                   // teamForget + freeEntry
	teardownMs := int(time.Since(t0).Milliseconds())

	fr := entryDrainWindow(t, rx, t0, 2500*time.Millisecond)
	for _, f := range fr {
		if f.atMs > teardownMs+80 {
			t.Fatalf("entry teardown(+%dms) 後 paced 仍續送 @+%dms hex=%x", teardownMs, f.atMs, f.b)
		}
	}
}
