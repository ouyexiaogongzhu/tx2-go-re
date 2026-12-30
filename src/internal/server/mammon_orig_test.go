package server

// ORIG 斂財鬼 summonMammon 回歸（fix/mammon-orig）。
// 證據：extract/pseudo-text/server/__*Server.onSummonMammon.c（R241 錨點，
// artifact 6bd8b48a）、__*Server.mammonCoolPush.c（e152f965）、R241SmokeForTest.c
// （ORIG 二進制自帶 smoke：mammon= kobold 同形 builder、sub 相異、鍵4 CD 線）、
// config/init.c 936-939（0xBD/sub21；EnvNotOff TW2_MAMMON；EnvIntMin
// TW2_MAMMON_COOL 預設 0x3c=60 下限 0；binary 直讀 0x8d517a="TW2_MAMMON"、
// 0x8db5d3="TW2_MAMMON_COOL"）、orig-kobold-evidence.md R241（TW2_ORDER_CD
// 鍵=4，與神石鍵1/土地公公鍵3 分槽共用 builder）。
// 線形沿 kobold 同族 BuildEntityClientMethodSub：summon 0xBD/sub21、cool
// 0xBD/sub46 鍵4。捕獲沿用 c2c3/key0 loopback harness（kobold_orig_test.go 同款）。

import (
	"bytes"
	"testing"

	"tx2/internal/session"
)

const (
	// summon：body=nil → eid=2, sub=21(0x15) → b801 00000000 bd 0005 02000000 15 00000000
	// cool ：body=[id u32=4][cd u32=60] → eid=2, sub=0x2e → 13B payload。
	mammonSummonWant = "b80100000000bd0005020000001500000000"
	mammonCoolWant   = "b80100000000bd000d020000002e040000003c00000000000000"
)

func mammonWorldEntry(s *Server, sess *session.Session) *aoiEntry {
	e := &aoiEntry{Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2,
		SpaceID: 1, Name: "MammonTester"}
	s.worldSet(e.Key, e)
	return e
}

// onSummonMammon.c 成功路徑（L117-144）= 0xBD/sub21 零參回包 + mammonCoolPush
// （0xBD/sub46 鍵4），都只發本人；L63 帶體只進 log、不消費、繼續往下。
func TestMammonSummonSuccessReplyAndCooldown(t *testing.T) {
	t.Setenv("TW2_MAMMON", "") // 預設開（EnvNotOff，init.c L938）
	t.Setenv("TW2_MAMMON_COOL", "60")
	s, sess, rx := c2c3AckHarness(t, "mammon", nil, 0, 7)
	mammonWorldEntry(s, sess)

	s.onSummonMammon(sess, nil)

	frames := key0Capture(t, rx)
	if len(frames) != 2 {
		t.Fatalf("success path: want 2 frames (reply+cool), got %d:%s", len(frames), key0Hexes(frames))
	}
	if got := frames[0]; !bytes.Equal(got, mustHex(t, mammonSummonWant)) {
		t.Fatalf("summon reply shape:\n got  %x\n want %s", got, mammonSummonWant)
	}
	if got := frames[1]; !bytes.Equal(got, mustHex(t, mammonCoolWant)) {
		t.Fatalf("order cool shape:\n got  %x\n want %s", got, mammonCoolWant)
	}

	// 帶體照樣回包，線形不變（R241SmokeForTest L346 帶 3B body 仍走完全鏈）。
	s.onSummonMammon(sess, []byte{0x01, 0x02, 0x03})
	frames = key0Capture(t, rx)
	if len(frames) != 2 {
		t.Fatalf("extra-args path: want 2 frames, got %d:%s", len(frames), key0Hexes(frames))
	}
	if !bytes.Equal(frames[0], mustHex(t, mammonSummonWant)) || !bytes.Equal(frames[1], mustHex(t, mammonCoolWant)) {
		t.Fatalf("extra-args frames diverge: %s", key0Hexes(frames))
	}
}

// onSummonMammon.c L91-92：SpaceID==0xe（黃泉幽境）hellOrderBlocked ⇒ 靜默拒絕，
// 無 combat notice、無任何幀（與 kobold 的擋手打 notice 不同）。
func TestMammonSummonHellSpaceSilentReject(t *testing.T) {
	t.Setenv("TW2_MAMMON", "")
	t.Setenv("TW2_MAMMON_COOL", "60")
	s, sess, rx := c2c3AckHarness(t, "mammonhell", nil, 0, 7)
	e := mammonWorldEntry(s, sess)
	e.SpaceID = tpHellSpace

	s.onSummonMammon(sess, nil)

	if frames := key0Capture(t, rx); len(frames) != 0 {
		t.Fatalf("hell path: want 0 frames (silent reject), got %d:%s", len(frames), key0Hexes(frames))
	}
}

// onSummonMammon.c L95-97：TW2_MAMMON=0 ⇒ 不回包。
func TestMammonSummonDisabledNoReply(t *testing.T) {
	t.Setenv("TW2_MAMMON", "0")
	s, sess, rx := c2c3AckHarness(t, "mammonoff", nil, 0, 7)
	mammonWorldEntry(s, sess)

	s.onSummonMammon(sess, nil)

	if frames := key0Capture(t, rx); len(frames) != 0 {
		t.Fatalf("disabled: want 0 frames, got %d:%s", len(frames), key0Hexes(frames))
	}
}

// onSummonMammon.c L81-90：world 表無本會話條目 ⇒ 忽略。
func TestMammonSummonWorldMissIgnored(t *testing.T) {
	t.Setenv("TW2_MAMMON", "")
	s, sess, rx := c2c3AckHarness(t, "mammonmiss", nil, 0, 7)
	_ = s
	// sess 未入 world 表。

	s.onSummonMammon(sess, nil)

	if frames := key0Capture(t, rx); len(frames) != 0 {
		t.Fatalf("world-miss: want 0 frames, got %d:%s", len(frames), key0Hexes(frames))
	}
}

// mammonCoolPush.c L30 早退：entry nil / 無 conn / cool<=0 都不發；cool=0 時
// 召喚回包照發、冷卻幀不發。
func TestMammonCoolPushGuards(t *testing.T) {
	t.Setenv("TW2_MAMMON", "")
	s, _, rx := c2c3AckHarness(t, "mammoncool", nil, 0, 7)

	s.mammonCoolPush(nil) // 不 panic、不發
	s.mammonCoolPush(&aoiEntry{EID: 2, WireEID: 2, Sess: nil})
	if frames := key0Capture(t, rx); len(frames) != 0 {
		t.Fatalf("guards: want 0 frames, got %d:%s", len(frames), key0Hexes(frames))
	}

	t.Setenv("TW2_MAMMON_COOL", "0")
	s2, sess2, rx2 := c2c3AckHarness(t, "mammoncool0", nil, 0, 7)
	mammonWorldEntry(s2, sess2)
	s2.onSummonMammon(sess2, nil)
	frames := key0Capture(t, rx2)
	if len(frames) != 1 || !bytes.Equal(frames[0], mustHex(t, mammonSummonWant)) {
		t.Fatalf("cool=0: want only summon reply, got %d:%s", len(frames), key0Hexes(frames))
	}
}
