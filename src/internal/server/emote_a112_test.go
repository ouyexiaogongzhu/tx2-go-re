package server

// emote_a112_test.go — A112 emote 對齊（fix/a112-emote, 2026-12-30）。
// ORIG 證據：onDoEmote 0xa7bec0 / ParseDoEmote 0xa7b800 / pushEmote 0xa7c480
// 偽 C（235 /tmp/emote-full.log，2026-12-30 21:58 Ghidra 全取證）：
//   - body=[count][pickle ints] → (id,target)；count/len 不足 = error path 不推；
//   - (0,0) 心跳/復位：部署預設（TW2_EMOTE_* 全 unset）零推送
//     （0xd5487f 自回推 skip＋0xd5690b 廣播 skip；R469/R433）；
//   - 有名 emote：emoteID 透傳、F0 正形自回推＋AOI per-viewer 推送
//     （broadcastToViewersOfPlayer 家族）；
//   - TW2_EMOTE_ALWAYS=='0' 啟用 entry+0x448/+0x450 防重複閘（拒重複）。
// 心跳 bytes＝movecap frames.tsv 真實幀（lane 56 同源）。

import (
	"bytes"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/session"
)

// corpus heartbeat doEmote body (bd 0x83 sub-slot args = body[5:]):
// [count=0x0a][pickle tuple (0,0)] — bytes straight from frames.tsv.
var emoteHeartbeatBody = []byte{0x0a, 0x80, 0x02, 0x4b, 0x00, 0x4b, 0x00, 0x86, 0x71, 0x01, 0x2e}

// named emote (id=101, target=0), same pickle shape.
var emoteNamedBody = []byte{0x0a, 0x80, 0x02, 0x4b, 101, 0x4b, 0x00, 0x86, 0x71, 0x01, 0x2e}

// parse error path: count=0x20 but body too short — ORIG errors, no push.
var emoteShortBody = []byte{0x20, 0x80, 0x02}

func emoteEntryAt(s *Server, key string, space uint32, x, z float64) *aoiEntry {
	e := &aoiEntry{Key: key, Sess: session.New(&logg.Logger{}, 1), EID: 1, WireEID: 101,
		SpaceID: space}
	e.Pos = [3]float64{x, 0, z}
	s.worldSet(key, e)
	return e
}

// §0xa7b800 parse＋§0xa7c480 (0,0) gate：心跳 → 零推送。
func TestA112HeartbeatZeroPush(t *testing.T) {
	s := New(nil, &logg.Logger{})
	e := emoteEntryAt(s, "p1", 1, 0, 0)

	s.onDoEmote(e.Sess, emoteHeartbeatBody)
	if e.Sess.AvatarUpdates != 0 {
		t.Fatalf("(0,0) heartbeat must push nothing: AvatarUpdates=%d", e.Sess.AvatarUpdates)
	}
}

// §0xa7b800 error path：count 聲稱超過實際 len → 不推。
func TestA112ShortBodyNoPush(t *testing.T) {
	s := New(nil, &logg.Logger{})
	e := emoteEntryAt(s, "p2", 1, 0, 0)

	s.onDoEmote(e.Sess, emoteShortBody)
	if e.Sess.AvatarUpdates != 0 {
		t.Fatalf("short body must not push: AvatarUpdates=%d", e.Sess.AvatarUpdates)
	}
}

// §0xa7bec0 透傳＋F0 正形：有名 emote 自回推 frame 逐 byte 對 F0 golden 形
// （eid=2, id=101, target=0）。
func TestA112NamedEmotePassthroughSelfF0(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "emote", nil, 0, 7)
	e := &aoiEntry{Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2, SpaceID: 1}
	s.worldSet(e.Key, e)

	s.onDoEmote(sess, emoteNamedBody)

	frames := key0Capture(t, rx)
	if len(frames) != 1 {
		t.Fatalf("named emote: want 1 self F0 frame, got %d: %s", len(frames), key0Hexes(frames))
	}
	// b801|a5 00000000|f0|len 0014|eid 02000000|[u32 2][seg 101][seg 0]|a6 0
	want := "b80100000000f0001402000000020000000580024b652e0580024b002e00000000"
	if got := frames[0]; !bytes.Equal(got, mustHex(t, want)) {
		t.Fatalf("self F0 form:\n got  %x\n want %s", got, want)
	}
}

// §0xa7c480 AOI 面：同空間視野內嘅其他玩家收到 F0(id 透傳)；超出視野／
// 異空間唔收；本人唔重複收。
func TestA112NamedEmoteAoIViewerPush(t *testing.T) {
	s := New(nil, &logg.Logger{})
	actor := emoteEntryAt(s, "act", 1, 100, 100)
	near := emoteEntryAt(s, "near", 1, 110, 100)   // within 50m
	far := emoteEntryAt(s, "far", 1, 200, 100)     // beyond 50m
	other := emoteEntryAt(s, "othr", 2, 100, 100)  // other space

	s.onDoEmote(actor.Sess, emoteNamedBody)

	if actor.Sess.AvatarUpdates != 1 {
		t.Fatalf("actor self push: want 1, got %d", actor.Sess.AvatarUpdates)
	}
	if near.Sess.AvatarUpdates != 1 {
		t.Fatalf("near viewer must receive the emote: got %d", near.Sess.AvatarUpdates)
	}
	if far.Sess.AvatarUpdates != 0 {
		t.Fatalf("far viewer must not receive: got %d", far.Sess.AvatarUpdates)
	}
	if other.Sess.AvatarUpdates != 0 {
		t.Fatalf("other-space viewer must not receive: got %d", other.Sess.AvatarUpdates)
	}
}

// §0xa7bec0 dedupe：TW2_EMOTE_ALWAYS=='0' 時相同 (id,target) 拒推；
// unset（部署預設）閘關閉照推。
func TestA112DedupeGate(t *testing.T) {
	s := New(nil, &logg.Logger{})
	e := emoteEntryAt(s, "dd", 1, 0, 0)

	t.Setenv("TW2_EMOTE_ALWAYS", "0")
	s.onDoEmote(e.Sess, emoteNamedBody)
	s.onDoEmote(e.Sess, emoteNamedBody)
	if e.Sess.AvatarUpdates != 1 {
		t.Fatalf("duplicate under TW2_EMOTE_ALWAYS=0 must be suppressed: got %d",
			e.Sess.AvatarUpdates)
	}
}

func TestA112NoDedupeWhenEnvUnset(t *testing.T) {
	s := New(nil, &logg.Logger{})
	e := emoteEntryAt(s, "dd2", 1, 0, 0)

	s.onDoEmote(e.Sess, emoteNamedBody)
	s.onDoEmote(e.Sess, emoteNamedBody)
	if e.Sess.AvatarUpdates != 2 {
		t.Fatalf("env unset = no dedupe (deploy default): got %d", e.Sess.AvatarUpdates)
	}
}
