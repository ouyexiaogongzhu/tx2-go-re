package server

// ORIG 土地公公 summonKobold 回歸（fix/kobold-orig）。
// 證據：orig-kobold-evidence.md §1.2（onSummonKobold @0xa2ab60 逐分支）、
// §1.4（koboldCoolPush @0xa2b120）、§1.5（config 常數 0xBD/sub20、0xBD/sub46、
// order 鍵 3、KoboldEnabled 預設開、KoboldCoolSec 預設 2 下限 0）。
// 捕獲沿用 c2c3/key0 loopback harness；keyless session（ChannelKey=0）讓
// rawSend 原樣出幀，可做逐位元組形斷言。

import (
	"bytes"
	"testing"

	"tx2/internal/session"
)

// koboldSummonWant / koboldCoolWant — BuildEntityClientMethodSub 線形（手算對照
// golden169 的 BuildClientInterface 幀式：b801[a5 u32][msgID][len BE16][eid u32]
// [sub u8][body][a6 u32]）。
// summon：body=nil → eid=2, sub=0x14 → b801 00000000 bd 0005 02000000 14 00000000
// cool ：body=[id u32=3][cd u32=2] → eid=2, sub=0x2e → 13B payload。
const (
	koboldSummonWant = "b80100000000bd0005020000001400000000"
	koboldCoolWant   = "b80100000000bd000d020000002e030000000200000000000000"
)

func koboldWorldEntry(s *Server, sess *session.Session) *aoiEntry {
	e := &aoiEntry{Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2,
		SpaceID: 1, Name: "KoboldTester"}
	s.worldSet(e.Key, e)
	return e
}

// §1.2 f + §1.4：成功路徑 = 0xBD/sub20 零參回包 + 0xBD/sub46 冷卻推送，
// 都只發本人（rx 只收這兩幀）；§1.2 a：帶體只進 log、不消費、繼續往下。
func TestKoboldSummonSuccessReplyAndCooldown(t *testing.T) {
	t.Setenv("TW2_KOBOLD", "") // 預設開
	t.Setenv("TW2_KOBOLD_COOL", "2")
	s, sess, rx := c2c3AckHarness(t, "kobold", nil, 0, 7)
	koboldWorldEntry(s, sess)

	s.onSummonKobold(sess, nil)

	frames := key0Capture(t, rx)
	if len(frames) != 2 {
		t.Fatalf("success path: want 2 frames (reply+cool), got %d:%s", len(frames), key0Hexes(frames))
	}
	if got := frames[0]; !bytes.Equal(got, mustHex(t, koboldSummonWant)) {
		t.Fatalf("summon reply shape:\n got  %x\n want %s", got, koboldSummonWant)
	}
	if got := frames[1]; !bytes.Equal(got, mustHex(t, koboldCoolWant)) {
		t.Fatalf("order cool shape:\n got  %x\n want %s", got, koboldCoolWant)
	}

	// 帶體（def 聲明無參）照樣回包，線形不變。
	s.onSummonKobold(sess, []byte{0xde, 0xad})
	frames = key0Capture(t, rx)
	if len(frames) != 2 {
		t.Fatalf("extra-args path: want 2 frames, got %d:%s", len(frames), key0Hexes(frames))
	}
	if !bytes.Equal(frames[0], mustHex(t, koboldSummonWant)) || !bytes.Equal(frames[1], mustHex(t, koboldCoolWant)) {
		t.Fatalf("extra-args frames diverge: %s", key0Hexes(frames))
	}
}

// §1.2 d：SpaceID==tpHellSpace（黃泉幽境，0x0e）拒絕：只發 combat notice，不發 summon/cool 幀。
func TestKoboldSummonHellSpaceRejected(t *testing.T) {
	t.Setenv("TW2_KOBOLD", "")
	t.Setenv("TW2_KOBOLD_COOL", "2")
	s, sess, rx := c2c3AckHarness(t, "kobold", nil, 0, 7)
	e := koboldWorldEntry(s, sess)
	e.SpaceID = tpHellSpace

	s.onSummonKobold(sess, nil)

	frames := key0Capture(t, rx)
	if len(frames) != 1 {
		t.Fatalf("hell path: want exactly 1 frame (combat notice), got %d:%s", len(frames), key0Hexes(frames))
	}
	if bytes.Equal(frames[0], mustHex(t, koboldSummonWant)) || bytes.Equal(frames[0], mustHex(t, koboldCoolWant)) {
		t.Fatalf("hell path must not emit summon/cool frames: %s", key0Hexes(frames))
	}
}

// §1.2 c：TW2_KOBOLD=0 ⇒ 不回包。
func TestKoboldSummonDisabledNoReply(t *testing.T) {
	t.Setenv("TW2_KOBOLD", "0")
	s, sess, rx := c2c3AckHarness(t, "kobold", nil, 0, 7)
	koboldWorldEntry(s, sess)

	s.onSummonKobold(sess, nil)

	if frames := key0Capture(t, rx); len(frames) != 0 {
		t.Fatalf("disabled: want 0 frames, got %d:%s", len(frames), key0Hexes(frames))
	}
}

// §1.2 b：world 表無本會話條目 ⇒ 忽略。
func TestKoboldSummonWorldMissIgnored(t *testing.T) {
	t.Setenv("TW2_KOBOLD", "")
	s, sess, rx := c2c3AckHarness(t, "kobold", nil, 0, 7)
	_ = s
	// sess 未入 world 表。

	s.onSummonKobold(sess, nil)

	if frames := key0Capture(t, rx); len(frames) != 0 {
		t.Fatalf("world-miss: want 0 frames, got %d:%s", len(frames), key0Hexes(frames))
	}
}

// §1.4 早退：entry nil / 無 conn / cool<=0 都不發。
func TestKoboldCoolPushGuards(t *testing.T) {
	t.Setenv("TW2_KOBOLD", "")
	s, _, rx := c2c3AckHarness(t, "kobold", nil, 0, 7)

	s.koboldCoolPush(nil) // 不 panic、不發
	s.koboldCoolPush(&aoiEntry{EID: 2, WireEID: 2, Sess: nil})
	if frames := key0Capture(t, rx); len(frames) != 0 {
		t.Fatalf("guards: want 0 frames, got %d:%s", len(frames), key0Hexes(frames))
	}

	// cool<=0：召喚回包照發，冷卻幀不发。
	t.Setenv("TW2_KOBOLD_COOL", "0")
	s2, sess2, rx2 := c2c3AckHarness(t, "kobold2", nil, 0, 7)
	koboldWorldEntry(s2, sess2)
	s2.onSummonKobold(sess2, nil)
	frames := key0Capture(t, rx2)
	if len(frames) != 1 || !bytes.Equal(frames[0], mustHex(t, koboldSummonWant)) {
		t.Fatalf("cool=0: want only summon reply, got %d:%s", len(frames), key0Hexes(frames))
	}
}

func mustHex(t *testing.T, s string) []byte {
	t.Helper()
	b := make([]byte, len(s)/2)
	for i := 0; i < len(b); i++ {
		hi, lo := s[2*i], s[2*i+1]
		b[i] = byte(hexVal(hi)<<4 | hexVal(lo))
	}
	return b
}

func hexVal(c byte) byte {
	switch {
	case c >= '0' && c <= '9':
		return c - '0'
	case c >= 'a' && c <= 'f':
		return c - 'a' + 10
	case c >= 'A' && c <= 'F':
		return c - 'A' + 10
	}
	panic("bad hex " + string(c))
}
