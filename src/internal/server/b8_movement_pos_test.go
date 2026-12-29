package server

// RED TEST first (fix/movepos): the opaque movement family currently only
// acks — ORIG 0x958580/0x9578e0 parse the inline f32x3 and move the avatar
// (pos @0x98, dirty @0xb0, yaw byte payload12 / record+0x48). These tests
// feed REAL captured frames (same verbatim hex as b8_opaque_movement_test.go)
// and assert (1) the entry Pos/YawB land on the parsed coordinates and
// (2) the wire output is UNCHANGED: exactly one 15B 9c01 ack per frame, same
// key/ctr/echo/trailer — the family stays opaque, ack shape untouched.
//
// Layouts verified byte-by-byte against these captures:
//   31B [02]: f32x3 LE @inner[1:13], yaw byte @inner[13]
//   39B [03]: f32x3 LE @inner[9:21]   (sub byte @inner[1])
//   39B [05]: f32x3 LE @inner[13:25]  (sub byte @inner[1])

import (
	"encoding/binary"
	"encoding/hex"
	"math"
	"testing"
	"time"
)

// b8MovementPosFrames — verbatim live/golden captures with their ORIG-parsed
// f32x3 expectations (computed from the raw bytes, not invented).
var b8MovementPosFrames = []struct {
	name string
	hex  string
	pos  [3]float64
	yawB int8
}{
	// golden-1222 frames.json t=397.957: 1582,1,-302 spawn block.
	{"golden31-0200", "b801ba853d8a0200c0c5440000803f000097c30000002e01d20100cd000000",
		[3]float64{1582, 1, -302}, 0},
	// golden31-0239: yaw byte inner[13]=0xeb=-21.
	{"golden31-0239", "b801ba853d8a023943c544aaa8bcbe7e5d90c3eb00002affdf80004c020000",
		[3]float64{1578.1007080078125, -0.3684743046760559, -288.73040771484375}, -21},
	{"golden39-0301", "b801ba853d8a030100000000000000a603c344ae727fbf25f580c3d9ea000118fffe3905060000",
		[3]float64{1560.114013671875, -0.9978436231613159, -257.9151916503906}, 0},
	{"golden39-0302", "b801ba853d8a03020000000000000033a3304400800743295c0b4500000000c287b569381d0000",
		[3]float64{706.5499877929688, 135.5, 2229.760009765625}, 0},
	{"live39-0502-sid51897", "b801fee650e705020000000100000000000000469ebc44339577bfb7398dc3c4f3000094050000",
		[3]float64{1508.946044921875, -0.967120349407196, -282.4508972167969}, 0},
	// movecap digest 20261230 (lane ⑨, session ae63d760, mouse period
	// 157.3-221.4s): the ORIG 0x02 uplink body is 20B with NO eid prefix —
	// pos f32x3 + 8B tail — verbatim sample hex from report.md §3. b8
	// envelope key/seq synthetic (same shape-synthetic precedent as the
	// dropKeyZero cases); inner layout [02][12B pos][8B tail] = 21B,
	// parsed @region[1:13] — the no-eid format moveop-impl pins.
	{"movecap02-20b", "b801ba853d8a020d52c744aaa8bcbeeb3988c30000003affef000005060000",
		[3]float64{1594.5640869140625, -0.3684743046760559, -272.4524841308594}, 0},
}

// TestB8MovementFrameUpdatesPos — feeding a real movement frame must move
// the in-world entry to the frame's f32x3 coordinates and leave the wire
// output at exactly one 15B 9c01 ack (the pre-fix ack, byte-identical).
func TestB8MovementFrameUpdatesPos(t *testing.T) {
	for _, tc := range b8MovementPosFrames {
		frame, err := hex.DecodeString(tc.hex)
		if err != nil {
			t.Fatalf("%s: hex: %v", tc.name, err)
		}
		key := binary.LittleEndian.Uint32(frame[2:6])
		wantSeq := binary.LittleEndian.Uint32(frame[len(frame)-4:])
		const seededCtr = 7
		s, sess, rx := c2c3AckHarness(t, "v", nil, key, seededCtr)
		e := &aoiEntry{
			Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2, SpaceID: 1,
			Name: "v", Pos: [3]float64{1582, 1, -302},
		}
		s.worldSet(e.Key, e)

		s.onB8Channel(sess, frame)

		const eps = 1e-4
		for i, want := range tc.pos {
			if d := e.Pos[i] - want; d < -eps || d > eps {
				t.Errorf("%s: e.Pos[%d]=%.5f, want %.5f (before=%v)", tc.name, i, e.Pos[i], want, [3]float64{1582, 1, -302})
			}
		}
		if !e.HasLastPos {
			t.Errorf("%s: HasLastPos not set (position pipeline not run)", tc.name)
		}
		if tc.yawB != 0 && e.YawB != tc.yawB {
			t.Errorf("%s: YawB=%d, want %d", tc.name, e.YawB, tc.yawB)
		}

		// Wire unchanged except the ORIG movement broadcast (moveop-impl):
		// exactly [15B 9c01 ack][44B 9c01/0x33 detailedPosition] — the ack
		// byte-identical, then the dn 0x33 the move now draws (digest
		// 20261230: 4,786 dn_33, all 44B; self included per own-33 x20).
		var got []string
		buf := make([]byte, 65535)
		rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
		for {
			n, _, err := rx.ReadFromUDP(buf)
			if err != nil {
				break
			}
			got = append(got, hex.EncodeToString(buf[:n]))
			rx.SetReadDeadline(time.Now().Add(60 * time.Millisecond))
		}
		if len(got) != 2 {
			t.Fatalf("%s: want exactly 2 wire frames (ack + 0x33 broadcast), got %d: %v", tc.name, len(got), got)
		}
		b, _ := hex.DecodeString(got[0])
		if len(b) != 15 || b[0] != 0x9c || b[1] != 0x01 {
			t.Fatalf("%s: ack must be the 15B 9c01 form, got %dB %x", tc.name, len(b), b)
		}
		if binary.LittleEndian.Uint32(b[2:6]) != key {
			t.Errorf("%s: ack key %08x, want %08x", tc.name, binary.LittleEndian.Uint32(b[2:6]), key)
		}
		if c := binary.LittleEndian.Uint32(b[6:10]); c != seededCtr {
			t.Errorf("%s: ack ctr %d, want pre-increment ctr %d", tc.name, c, seededCtr)
		}
		if c := binary.LittleEndian.Uint32(b[10:14]); c != wantSeq {
			t.Errorf("%s: ack echo %d, want frame tail seq %d", tc.name, c, wantSeq)
		}
		if b[14] != 0x01 {
			t.Errorf("%s: ack trailer %02x, want 01", tc.name, b[14])
		}
		// chanBroadcastPos: 44B 9c01/0x33 to the mover's own session —
		// key, eid=WireEID, pos = the parsed f32x3, seq = next ctr slot
		// (seededCtr+1, ack took seededCtr), echo = B8EchoTail, trailer 01.
		p, _ := hex.DecodeString(got[1])
		if len(p) != 44 || p[0] != 0x9c || p[1] != 0x01 || p[6] != 0x33 {
			t.Fatalf("%s: broadcast must be the 44B 9c01/0x33 form, got %dB %x", tc.name, len(p), p)
		}
		if binary.LittleEndian.Uint32(p[2:6]) != key {
			t.Errorf("%s: broadcast key %08x, want %08x", tc.name, binary.LittleEndian.Uint32(p[2:6]), key)
		}
		if eid := binary.LittleEndian.Uint32(p[7:11]); eid != 2 {
			t.Errorf("%s: broadcast eid %d, want 2 (WireEID)", tc.name, eid)
		}
		for i := 0; i < 3; i++ {
			want := float32(tc.pos[i])
			gotf := math.Float32frombits(binary.LittleEndian.Uint32(p[11+4*i:]))
			if d := float64(gotf) - tc.pos[i]; d < -1e-3 || d > 1e-3 {
				t.Errorf("%s: broadcast pos[%d]=%f, want %f", tc.name, i, gotf, want)
			}
		}
		if c := binary.LittleEndian.Uint32(p[35:39]); c != seededCtr+1 {
			t.Errorf("%s: broadcast seq %d, want ctr slot %d", tc.name, c, seededCtr+1)
		}
		if p[43] != 0x01 {
			t.Errorf("%s: broadcast trailer %02x, want 01", tc.name, p[43])
		}
		if sess.SentCharList {
			t.Fatalf("%s: ghost dispatch leaked into the charlist path", tc.name)
		}
	}
}
