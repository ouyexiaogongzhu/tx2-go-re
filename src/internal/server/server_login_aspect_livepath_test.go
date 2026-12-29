package server

// 「角色界面男、入世界女」紅後綠鎖（obs-v3.2 aspect-live-path-analysis §5
// 方案 A，2026-12-26）：docHasHead=true 時進世界 ch=0 屬性流逐帳重放
// data/statics/golden1222-entry.json，其中自身屬性帳（0xd3 名／0xd6 aspect／
// 0xd7 physique）承載 golden 擷取角「顶顶顶顶地方」（女、無裝備）的身分而非
// live 玩家，且帳內 eid 硬編 2（二次登入 live eid=3 時錯位，F5）。本測試構造
// live entry（G2P678625、男裝 2196/2197/2198/1089、physique sex=01），走生產
// 重放路徑（harness select → autoEnterAfterCreate → paced rawSend → UDP 攔截）
// 斷言：三帳以 live 身分重建、eid 對齊 live WireEID、其餘帳逐位元組不動。
// doc 資產檔不改（head9/asset 測試鎖）；遮罩只作用在發送路徑。

import (
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"net"
	"os"
	"path/filepath"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/store"
)

// 與真 doc #586-#590 逐位元組相同的輸入（僅 at 壓小加速測試；位元形＝生產
// 輸入）。#593 為 eid=5 的假想他人 d7 帳（真 doc 無此形）——鎖「eid≠2 不遮罩」。
var aspectLiveDocFrames = []entryReplayFrame{
	{At: 500, Ch: 0, D: "00d7000d020000000902010000803f0002"},             // 擷取角 physique sex=02
	{At: 500, Ch: 0, D: "00d6001302000000000000000000000000000000000000"}, // aspect 15×00
	{At: 500, Ch: 0, D: "00d30011020000000cb6a5b6a5b6a5b6a5b5d8b7bd"},     // 「顶顶顶顶地方」
	{At: 600, Ch: 0, D: "00c100050200000001"},                             // 自身 c1（eid=2 lv=1；replay-ch0 起 eid=2＝擷取角自身）
	{At: 600, Ch: 0, D: "00c30008020000005c000000"},                       // 自身 c3（eid=2 mhp）
	{At: 600, Ch: 0, D: "00d7000d050000000902010000803f0002"},             // eid=5 他人 physique — 不得遮罩
}

func aspectLiveDocSetup(t *testing.T) {
	t.Helper()
	charlistGoldens(t) // itemdata（2196/2197/2198/1089）供 aspectFromEquipCharlist
	b, err := json.Marshal(struct {
		Space  int                `json:"space"`
		Count  int                `json:"count"`
		Frames []entryReplayFrame `json:"frames"`
	}{Space: 0, Count: len(aspectLiveDocFrames), Frames: aspectLiveDocFrames})
	if err != nil {
		t.Fatal(err)
	}
	dir := t.TempDir()
	if err := os.MkdirAll(filepath.Join(dir, "data", "statics"), 0o755); err != nil {
		t.Fatal(err)
	}
	if err := os.WriteFile(filepath.Join(dir, "data", "statics", "golden1222-entry.json"), b, 0o644); err != nil {
		t.Fatal(err)
	}
	t.Setenv("TW2_ROOT", dir)
	entryReplayTestReset(t)
	if entryReplayFrames() == nil {
		t.Fatalf("aspect-live doc not loadable from %s", dir)
	}
}

func aspectLiveChar(t *testing.T, s *Server) {
	t.Helper()
	name := "G2P678625"
	c := &store.Character{
		Account:  "dedupe",
		Name:     name,
		NameHex:  hex.EncodeToString([]byte(name)),
		Level:    1,
		School:   9,
		Physique: "0901000000803f0000", // live G2P678625（sex=01 男）
		Equipment: []store.EquipSlot{
			{Part: 0, ID: 2196, Count: 1},
			{Part: 1, ID: 2197, Count: 1},
			{Part: 3, ID: 2198, Count: 1},
			{Part: 5, ID: 1089, Count: 1},
		},
	}
	if err := s.Store.AddCharacter(c); err != nil {
		t.Fatalf("AddCharacter: %v", err)
	}
}

// aspectLiveBasePlayerEID 從 0006 createBasePlayer 裸幀（00 06 0006 [eid u32le]
// [type u16]）取本次登入的 live wire eid。
func aspectLiveBasePlayerEID(fr []entryRxFrame) (int, bool) {
	for _, f := range fr {
		if len(f.b) == 10 && f.b[0] == 0x00 && f.b[1] == 0x06 && f.b[2] == 0x00 && f.b[3] == 0x06 {
			return int(binary.LittleEndian.Uint32(f.b[4:8])), true
		}
	}
	return 0, false
}

func assertAspectLiveAccounts(t *testing.T, fr []entryRxFrame, liveEID int) {
	t.Helper()
	var d3, d6, d7 []byte
	seen := map[string]int{}
	for _, f := range fr {
		if len(f.b) >= 2 && f.b[0] == 0x00 {
			seen[hex.EncodeToString(f.b)]++
			// 自身帳＝帳內 eid 對上 live WireEID 的那筆（eid=5 旁觀者另以
			// seen 釘死原樣）
			if len(f.b) >= 8 && binary.LittleEndian.Uint32(f.b[4:8]) != uint32(liveEID) {
				continue
			}
			switch f.b[1] {
			case 0xd3:
				d3 = f.b
			case 0xd6:
				d6 = f.b
			case 0xd7:
				d7 = f.b
			}
		}
	}
	// c1/c3（eid=2）＝擷取角自身 lv/mhp 帳（非旁觀者，2026-12-27 replay-ch0）：
	// 遮罩後帶 live eid；live lv1 mhp=92 → 數值欄與 golden 同值。
	eidHex := hex.EncodeToString(u32le(uint32(liveEID)))
	if seen["00c10005"+eidHex+"01"] != 1 || seen["00c30008"+eidHex+"5c000000"] != 1 {
		t.Fatalf("自身 c1/c3 帳漂移: %v", seen)
	}
	if n := seen["00d7000d050000000902010000803f0002"]; n != 1 {
		t.Fatalf("eid=5 他人 physique 帳應逐位元組原樣 1 次，got %d（%v）", n, seen)
	}
	if d3 == nil || d6 == nil || d7 == nil {
		t.Fatalf("缺自身屬性帳: d3=%v d6=%v d7=%v", d3, d6, d7)
	}
	want := map[string]string{
		// [00][op][len u16be][eid u32le][payload]
		"d6": "00d60013" + eidHex + "940895089608000041040000000000",
		"d7": "00d7000d" + eidHex + "0901000000803f0000",
		"d3": "00d3000e" + eidHex + "09" + hex.EncodeToString([]byte("G2P678625")),
	}
	got := map[string]string{"d6": hex.EncodeToString(d6), "d7": hex.EncodeToString(d7), "d3": hex.EncodeToString(d3)}
	for _, op := range []string{"d6", "d7", "d3"} {
		if got[op] != want[op] {
			t.Fatalf("0x%s 帳應為 live 身分（eid=%d）:\n got  %s\n want %s", op, liveEID, got[op], want[op])
		}
	}
}

func TestAspectLivePathRewritesSelfIdentityAccounts(t *testing.T) {
	t.Run("firstLoginEID2", func(t *testing.T) {
		aspectLiveDocSetup(t)
		s, sess, rx := c3DedupeTestHarness(t)
		aspectLiveChar(t, s)
		t0 := time.Now()
		c3FireSelect(s, sess, "G2P678625")
		// 程序首個 entry 有 ~0.4-0.7s 惰性起步延遲（head9 測試實測），窗口
		// 放寬到 2.8s 蓋過 at=500/600 的 doc 幀
		fr := entryDrainWindow(t, rx, t0, 2800*time.Millisecond)
		liveEID, ok := aspectLiveBasePlayerEID(fr)
		if !ok {
			t.Fatal("窗口內無 0006 createBasePlayer 幀")
		}
		assertAspectLiveAccounts(t, fr, liveEID)
	})

	// F5（二次登入 eid=3）：同一 server 第二個 session 選角 → live WireEID=3，
	// doc 自身帳 eid=2 必須改指向 3，且 payload 同為 live 身分。
	t.Run("secondLoginEID3RepointsEID", func(t *testing.T) {
		aspectLiveDocSetup(t)
		s, sess, rx := c3DedupeTestHarness(t)
		aspectLiveChar(t, s)
		c3FireSelect(s, sess, "G2P678625") // 第一次登入：playerEidSeq → 2
		time.Sleep(900 * time.Millisecond) // 等第一輪 paced 幀（max at=600ms）送完
		// 共用 rx：清掉第一輪積壓（含其 0006 eid=2），避免污染第二窗口
		rx.SetReadDeadline(time.Now().Add(80 * time.Millisecond))
		dbuf := make([]byte, 65535)
		for {
			if _, _, err := rx.ReadFromUDP(dbuf); err != nil {
				break
			}
		}
		rx.SetReadDeadline(time.Time{})

		sess2 := session.New(&logg.Logger{}, 2)
		sess2.Account = "dedupe"
		sess2.LoginPeer = rx.LocalAddr().(*net.UDPAddr)
		sess2.ChannelKey = 0x12345678
		t0 := time.Now()
		c3FireSelect(s, sess2, "G2P678625")
		fr := entryDrainWindow(t, rx, t0, 1500*time.Millisecond)
		liveEID, ok := aspectLiveBasePlayerEID(fr)
		if !ok {
			t.Fatal("第二登入窗口內無 0006 createBasePlayer 幀")
		}
		if liveEID != 3 {
			t.Fatalf("二次登入 live WireEID=%d want 3（playerEidSeq）", liveEID)
		}
		assertAspectLiveAccounts(t, fr, liveEID)
	})
}
