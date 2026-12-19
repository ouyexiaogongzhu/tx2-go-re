import re, os

REPO = os.path.expanduser("~/rea-work/tx2-go-re")

# === 1. types.go: Remove AoiChanSeq, update B801ChanCtr comment ===
tf = os.path.join(REPO, "src/internal/session/types.go")
txt = open(tf).read()

# Replace the B801ChanCtr + AoiChanSeq block with single counter
old = """    // ORIG b801/bc01 reliable-channel accounting (live VM capture
    // 2026-12-18): every b801 frame draws a 9c01 ack whose ieId is a
    // per-session server channel counter (observed 01,02,04..0f,11,12);
    // the first frame also provisions the 0006 account entity.
    B801ChanCtr uint32
    B801First   bool
    // AoiChanSeq: 0-based index of the next 9c01/9801 channel frame in the
    // session channel stream (ORIG origF: 3x 9801 auth + 1x 9c01 create-ack
    // precede the world-entry storm, so the first storm frame carries seq=4;
    // 0x0c/0x0a carry it as u16, 0x33 as u32).
    AoiChanSeq uint32"""

new = """    // ORIG b801/bc01 reliable-channel accounting: ONE contiguous u32 counter
    // (ORIG onBaseApp 0x876780 + origF 697-frame capture: counter 0x00->0x14
    // no gap in orig_replay; 0x00->673 in origF). Every 9c01/9801 S>C channel
    // frame consumes one slot. The counter appears as:
    //   - 9c01 ACK ieId byte = counter mod 256
    //   - 9801 AUTH/heartbeat/create-burst kind byte = counter mod 256
    //   - 0x33/0xed storm seq field = full u32 counter
    //   - 0xe5/e6/e7 entID = full u32 counter
    //   - 0x0c/0x0a seq = u16 counter (truncated)
    // chanSeqSend increments this after each frame; nextSeq() (storm) also
    // uses it. Previously Go had TWO counters (B801ChanCtr + AoiChanSeq) that
    // diverged because the AoI storm only bumped AoiChanSeq.
    B801ChanCtr uint32
    B801First   bool"""

assert old in txt, "types.go: old block not found"
txt = txt.replace(old, new)
open(tf, "w").write(txt)
print("types.go: OK")

# === 2. server_login.go: multiple patches ===
lf = os.path.join(REPO, "src/internal/server/server_login.go")
txt = open(lf).read()

# 2a. chanSeqSend: AoiChanSeq++ -> B801ChanCtr++
old = """func (s *Server) chanSeqSend(sess *session.Session, frame []byte) {
	sess.AoiChanSeq++
	s.rawSend(sess, frame)
}"""
new = """func (s *Server) chanSeqSend(sess *session.Session, frame []byte) {
	sess.B801ChanCtr++
	s.rawSend(sess, frame)
}"""
assert old in txt, "chanSeqSend not found"
txt = txt.replace(old, new)
print("chanSeqSend: OK")

# 2b. onB8Channel C0 path: remove explicit B801ChanCtr++
old = """	case 0xC0:
		sess.B801ChanCtr++
		s.chanSeqSend(sess, b8AckFrame(key, byte(sess.B801ChanCtr), seq))
		s.onBaseLoginWrapped(sess, inner[1:])
		return"""
new = """	case 0xC0:
		s.chanSeqSend(sess, b8AckFrame(key, byte(sess.B801ChanCtr), seq))
		s.onBaseLoginWrapped(sess, inner[1:])
		return"""
assert old in txt, "C0 path not found"
txt = txt.replace(old, new)
print("C0 path: OK")

# 2c. onB8Channel C2/C3 path: remove explicit B801ChanCtr++
old = """	case 0xC2, 0xC3:
		reconstructed := append([]byte{inner[1]}, inner[2:]...)
		sess.B801ChanCtr++
		nameEnd := 2 + int(inner[1])"""
new = """	case 0xC2, 0xC3:
		reconstructed := append([]byte{inner[1]}, inner[2:]...)
		nameEnd := 2 + int(inner[1])"""
assert old in txt, "C2/C3 path not found"
txt = txt.replace(old, new)
print("C2/C3 path: OK")

# 2d. onB8Channel general path: remove two explicit B801ChanCtr++
old = """	// frame ack (ORIG acks EVERY b801 frame; ieId = channel counter).
	sess.B801ChanCtr++
	ackId := byte(sess.B801ChanCtr)
	if enableEnt {
		s.chanSeqSend(sess, b8AckFrame(key, ackId, seq))
		sess.B801ChanCtr++
		s.chanSeqSend(sess, chan98Frame(key, byte(sess.B801ChanCtr), 0x00))"""
new = """	// frame ack (ORIG acks EVERY b801 frame; ieId = channel counter).
	ackId := byte(sess.B801ChanCtr)
	if enableEnt {
		s.chanSeqSend(sess, b8AckFrame(key, ackId, seq))
		s.chanSeqSend(sess, chan98Frame(key, byte(sess.B801ChanCtr), 0x00))"""
assert old in txt, "general path not found"
txt = txt.replace(old, new)
print("general path: OK")

# 2e. nextSeq(): AoiChanSeq -> B801ChanCtr
old = """	nextSeq := func() uint32 {
		v := sess.AoiChanSeq
		sess.AoiChanSeq++
		return v
	}"""
new = """	nextSeq := func() uint32 {
		v := sess.B801ChanCtr
		sess.B801ChanCtr++
		return v
	}"""
assert old in txt, "nextSeq not found"
txt = txt.replace(old, new)
print("nextSeq: OK")

# 2f. aoiStorm log line
old = """	slog.Printf(\"aoiStorm: eid=%d space=%d npcs=%d chanSeq=%d\", e.EID, e.SpaceID, len(npcs), sess.AoiChanSeq)"""
new = """	slog.Printf(\"aoiStorm: eid=%d space=%d npcs=%d chanSeq=%d\", e.EID, e.SpaceID, len(npcs), sess.B801ChanCtr)"""
assert old in txt, "aoiStorm log not found"
txt = txt.replace(old, new)
print("aoiStorm log: OK")

# 2g. Post-storm create-burst: AoiChanSeq -> B801ChanCtr, hardcoded 9801 kind -> counter
old = """	createName := []byte{0x00, 0x00, 0x00, 0x01}
	s.chanSeqSend(sess, chan98Frame(chKey, 0x90, 0x02))
	s.chanSeqSend(sess, chanEntFrame7(chKey, 1, sess.AoiChanSeq))
	s.chanSeqSend(sess, chanEntFrame(chKey, 0xe5, 1, sess.AoiChanSeq, createName))
	s.chanSeqSend(sess, chanEntFrame(chKey, 0xe6, 2, sess.AoiChanSeq, createName))
	s.chanSeqSend(sess, chan98Frame(chKey, 0x94, 0x02))
	s.chanSeqSend(sess, chanEntFrame(chKey, 0xe5, 2, sess.AoiChanSeq, createName))
	s.chanSeqSend(sess, chanEntFrame(chKey, 0xe6, 4, sess.AoiChanSeq, createName))
	s.chanSeqSend(sess, chan98Frame(chKey, 0x97, 0x02))"""
new = """	createName := []byte{0x00, 0x00, 0x00, 0x01}
	// ORIG origF fr679-686: 9801 kind = counter mod 256 (fr679 ctr=656
	// kind=0x90=656%256; fr683 ctr=660 kind=0x94=660%256; fr686 ctr=663
	// kind=0x97=663%256). e5/e6/e7 entID = full u32 counter.
	s.chanSeqSend(sess, chan98Frame(chKey, byte(sess.B801ChanCtr), 0x02))
	s.chanSeqSend(sess, chanEntFrame7(chKey, 1, sess.B801ChanCtr))
	s.chanSeqSend(sess, chanEntFrame(chKey, 0xe5, 1, sess.B801ChanCtr, createName))
	s.chanSeqSend(sess, chanEntFrame(chKey, 0xe6, 2, sess.B801ChanCtr, createName))
	s.chanSeqSend(sess, chan98Frame(chKey, byte(sess.B801ChanCtr), 0x02))
	s.chanSeqSend(sess, chanEntFrame(chKey, 0xe5, 2, sess.B801ChanCtr, createName))
	s.chanSeqSend(sess, chanEntFrame(chKey, 0xe6, 4, sess.B801ChanCtr, createName))
	s.chanSeqSend(sess, chan98Frame(chKey, byte(sess.B801ChanCtr), 0x02))"""
assert old in txt, "post-storm create-burst not found"
txt = txt.replace(old, new)
print("post-storm create-burst: OK")

# 2h. Select-burst: AoiChanSeq -> B801ChanCtr, hardcoded 9801 kind -> counter
old = """		// ORIG origF fr689-696: e5/e6 entID = the frame OWN 0-based channel
		// seq (ent==chanseq byte-exact: fr689 665, fr696 672). The old
		// base=AvatarID(=2) produced entIDs 2,5,8/3,6,9 vs ORIG 665,666,
		// 668,669,671,672. chanSeqSend pre-increments AoiChanSeq, so the
		// frame about to be sent carries index = AoiChanSeq at build time.
		for i := 0; i < 3; i++ {
			s.chanSeqSend(sess, chanEntFrame(chKey, 0xe5, uint32(3+i), sess.AoiChanSeq, nameGBK))
			s.chanSeqSend(sess, chanEntFrame(chKey, 0xe6, uint32(6+2*i), sess.AoiChanSeq, nameGBK))
			s.chanSeqSend(sess, chan98Frame(chKey, byte(0x9b+3*i), 0x02))
		}"""
new = """		// ORIG origF fr689-697: e5/e6 entID = the frame OWN 0-based channel
		// counter (ent==chanseq byte-exact: fr689 665, fr696 672). 9801 kind
		// = counter mod 256 (fr691 ctr=667 kind=0x9b, fr694 ctr=670 kind=0x9e,
		// fr697 ctr=673 kind=0xa1). chanSeqSend increments B801ChanCtr after
		// each frame, so the frame about to be sent carries the current counter.
		for i := 0; i < 3; i++ {
			s.chanSeqSend(sess, chanEntFrame(chKey, 0xe5, uint32(3+i), sess.B801ChanCtr, nameGBK))
			s.chanSeqSend(sess, chanEntFrame(chKey, 0xe6, uint32(6+2*i), sess.B801ChanCtr, nameGBK))
			s.chanSeqSend(sess, chan98Frame(chKey, byte(sess.B801ChanCtr), 0x02))
		}"""
assert old in txt, "select-burst not found"
txt = txt.replace(old, new)
print("select-burst: OK")

# 2i. Post-claim 9801 push: hardcoded 0x00 -> byte(B801ChanCtr) (same value=0, but consistent)
old = """	s.chanSeqSend(sess, chan98Frame(sess.ChannelKey, 0x00, 0x00))"""
new = """	s.chanSeqSend(sess, chan98Frame(sess.ChannelKey, byte(sess.B801ChanCtr), 0x00))"""
assert old in txt, "post-claim 9801 not found"
txt = txt.replace(old, new)
print("post-claim 9801: OK")

# 2j. chanSeqSend comment update
old = """// chanSeqSend sends a 9c01/9801 channel frame and advances the session
// channel counter (ORIG origF: the world-entry storm seq is the 0-based
// index of the frame in the session channel stream — 3x 9801 auth + 1x
// 9c01 create-ack precede it, so the first storm frame carries seq=4)."""
new = """// chanSeqSend sends a 9c01/9801 channel frame and advances the single
// per-session channel counter B801ChanCtr (ORIG onBaseApp 0x876780: one
// contiguous counter, origF ctr 0x00->673 no gap). The frame is built with
// the CURRENT counter value (pre-increment); chanSeqSend increments after
// sending so the next frame gets the next value."""
assert old in txt, "chanSeqSend comment not found"
txt = txt.replace(old, new)
print("chanSeqSend comment: OK")

open(lf, "w").write(txt)
print("server_login.go: ALL OK")

# === 3. server_core.go: readProbeTick remove explicit B801ChanCtr++ ===
cf = os.path.join(REPO, "src/internal/server/server_core.go")
txt = open(cf).read()

old = """		sess.B801ChanCtr++
		s.chanSeqSend(sess, chan98Frame(sess.ChannelKey, byte(sess.B801ChanCtr), 0x00))"""
new = """		s.chanSeqSend(sess, chan98Frame(sess.ChannelKey, byte(sess.B801ChanCtr), 0x00))"""
assert old in txt, "readProbeTick not found"
txt = txt.replace(old, new)
open(cf, "w").write(txt)
print("server_core.go readProbeTick: OK")

print("\n=== ALL PATCHES APPLIED ===")
