package server

// Lane #49 pose-update-uplink: corpus replay of the 39B b801 kind-03 frames.
// ORIG evidence chain: ParseBaseAppPacketWith 0x7e19a0 splits IEs and routes
// IE id 3 -> protocol.ParsePoseUpdate 0x803520; onBaseAppPacketLocked 0x9502c0
// routes id 3 -> Server.onPoseUpdate 0x9578e0 (ack first, unconditional). The
// real frame layout, verified byte-by-byte against the verbatim golden-1222
// captures below (same hex as b8_movement_pos_test.go):
//
//	[b8 01][key u32][03][eid u32][lead u32][pos f32x3 @IE8:20]
//	[yawB pitchB @IE0x14/0x15][tail f32x2][seq u32]
//
// Assertions: (1) pos lands (movementFramePos half, unchanged), (2) the turn
// bytes land per ORIG 0x9578e0, (3) the wire stays [15B 9c01 ack][44B 0x33]
// (digest 20261230 pins the dn 0x33 movement broadcast), (4) malformed kind-03
// frames (short body / NaN / out-of-range coord) are REJECTED whole — no pos,
// no turn, ack only — per ParsePoseUpdate returning nil, and (5) IE id 2
// never touches the pose parser (ORIG routes id 2 to onAvatarUpdate 0x958580).

import (
	"encoding/binary"
	"encoding/hex"
	"math"
	"testing"
	"time"
)

func kind03AckOnlyChecks(t *testing.T, name, frameHex string, got []string, seededCtr uint32) {
	t.Helper()
	if len(got) != 1 {
		t.Fatalf("%s: want exactly 1 wire frame (15B ack, no broadcast), got %d: %v", name, len(got), got)
	}
	b, _ := hex.DecodeString(got[0])
	frame, _ := hex.DecodeString(frameHex)
	key := binary.LittleEndian.Uint32(frame[2:6])
	wantSeq := binary.LittleEndian.Uint32(frame[len(frame)-4:])
	if len(b) != 15 || b[0] != 0x9c || b[1] != 0x01 || b[14] != 0x01 {
		t.Fatalf("%s: ack must be the 15B 9c01 form, got %dB %x", name, len(b), b)
	}
	if binary.LittleEndian.Uint32(b[2:6]) != key {
		t.Errorf("%s: ack key %08x, want %08x", name, binary.LittleEndian.Uint32(b[2:6]), key)
	}
	if c := binary.LittleEndian.Uint32(b[6:10]); c != seededCtr {
		t.Errorf("%s: ack ctr %d, want %d (ORIG acks even a rejected pose)", name, c, seededCtr)
	}
	if c := binary.LittleEndian.Uint32(b[10:14]); c != wantSeq {
		t.Errorf("%s: ack echo %d, want %d", name, c, wantSeq)
	}
}

func TestB801Kind03PoseUplinkCorpusReplay(t *testing.T) {
	cases := []struct {
		name         string
		hex          string
		pos          [3]float64
		yawB, pitchB int8
	}{
		// golden-1222 frames.json verbatim (b8_movement_pos_test.go);
		// IE body bytes: eid=1, lead=0, yawB/pitchB = data[0x14]/[0x15].
		{"golden39-0301", "b801ba853d8a030100000000000000a603c344ae727fbf25f580c3d9ea000118fffe3905060000",
			[3]float64{1560.114013671875, -0.9978436231613159, -257.9151916503906}, -39, -22},
		{"golden39-0302", "b801ba853d8a03020000000000000033a3304400800743295c0b4500000000c287b569381d0000",
			[3]float64{706.5499877929688, 135.5, 2229.760009765625}, 0, 0},
	}
	for _, tc := range cases {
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
				t.Errorf("%s: e.Pos[%d]=%.5f, want %.5f", tc.name, i, e.Pos[i], want)
			}
		}
		if tc.yawB != 0 || tc.pitchB != 0 {
			if e.YawB != tc.yawB || e.PitchB != tc.pitchB || !e.HasPoseDir {
				t.Errorf("%s: turn bytes not applied: YawB=%d PitchB=%d HasPoseDir=%v, want %d/%d/true",
					tc.name, e.YawB, e.PitchB, e.HasPoseDir, tc.yawB, tc.pitchB)
			}
		} else if e.HasPoseDir {
			t.Errorf("%s: zero turn bytes must not set HasPoseDir (ORIG onPoseUpdate applies dir only when nonzero)", tc.name)
		}
		if sess.PoseUpdates != 1 {
			t.Errorf("%s: sess.PoseUpdates=%d, want 1 (ORIG 0x9578e0 sess+0x138 counter)", tc.name, sess.PoseUpdates)
		}

		// Wire unchanged: exactly [15B 9c01 ack][44B 9c01/0x33 detailedPosition].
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
			t.Fatalf("%s: want exactly 2 wire frames (ack + 0x33), got %d: %v", tc.name, len(got), got)
		}
		b, _ := hex.DecodeString(got[0])
		if len(b) != 15 || b[0] != 0x9c || b[1] != 0x01 || b[14] != 0x01 {
			t.Fatalf("%s: ack must be the 15B 9c01 form, got %dB %x", tc.name, len(b), b)
		}
		if binary.LittleEndian.Uint32(b[6:10]) != seededCtr ||
			binary.LittleEndian.Uint32(b[10:14]) != wantSeq {
			t.Errorf("%s: ack ctr/echo drift: %x", tc.name, b)
		}
		p, _ := hex.DecodeString(got[1])
		if len(p) != 44 || p[0] != 0x9c || p[1] != 0x01 || p[6] != 0x33 {
			t.Fatalf("%s: broadcast must be the 44B 9c01/0x33 form, got %dB %x", tc.name, len(p), p)
		}
		if eid := binary.LittleEndian.Uint32(p[7:11]); eid != 2 {
			t.Errorf("%s: broadcast eid %d, want 2", tc.name, eid)
		}
		for i := 0; i < 3; i++ {
			gotf := math.Float32frombits(binary.LittleEndian.Uint32(p[11+4*i:]))
			if d := float64(gotf) - tc.pos[i]; d < -1e-3 || d > 1e-3 {
				t.Errorf("%s: broadcast pos[%d]=%f, want %f", tc.name, i, gotf, tc.pos[i])
			}
		}
		if c := binary.LittleEndian.Uint32(p[35:39]); c != seededCtr+1 {
			t.Errorf("%s: broadcast seq %d, want %d", tc.name, c, seededCtr+1)
		}
		if sess.SentCharList {
			t.Fatalf("%s: ghost dispatch leaked into the charlist path", tc.name)
		}
	}
}

func TestB801Kind03InvalidPoseRejected(t *testing.T) {
	// Synthetic 39B-shaped frames (same [03][IE body][seq] skeleton, poisoned
	// payloads). ParsePoseUpdate 0x803520 must reject each (nil) and ORIG
	// semantics apply NOTHING beyond the unconditional ack.
	cases := []struct {
		name string
		hex  string
	}{
		// short IE body (20B < 0x1c): pos half must NOT apply either (the
		// pre-lane raw-byte movementFramePos would have moved the avatar).
		{"short-body", "b801ba853d8a030100000000000000a603c344ae727fbf25f580c305060000"},
		// NaN coord at IE data[8] (0x7fc00000).
		{"nan-coord", "b801ba853d8a0301000000000000000000c07f000080bf000080c00506000118fffe3906000000"},
		// out-of-range coord 50000.0 (> the ±20000 ORIG-bound stand-in).
		{"out-of-range", "b801ba853d8a030100000000000000c3f54847000080bf000080c00506000118fffe3907000000"},
	}
	for _, tc := range cases {
		frame, err := hex.DecodeString(tc.hex)
		if err != nil {
			t.Fatalf("%s: hex: %v", tc.name, err)
		}
		key := binary.LittleEndian.Uint32(frame[2:6])
		s, sess, rx := c2c3AckHarness(t, "v", nil, key, 7)
		e := &aoiEntry{
			Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2, SpaceID: 1,
			Name: "v", Pos: [3]float64{1582, 1, -302},
		}
		s.worldSet(e.Key, e)

		s.onB8Channel(sess, frame)

		if e.Pos != [3]float64{1582, 1, -302} {
			t.Errorf("%s: rejected pose moved the avatar: %v", tc.name, e.Pos)
		}
		if e.YawB != 0 || e.PitchB != 0 || e.HasPoseDir {
			t.Errorf("%s: rejected pose applied turn bytes: %d/%d/%v", tc.name, e.YawB, e.PitchB, e.HasPoseDir)
		}
		if sess.PoseUpdates != 0 {
			t.Errorf("%s: sess.PoseUpdates=%d, want 0", tc.name, sess.PoseUpdates)
		}
		if sess.SentCharList {
			t.Fatalf("%s: ghost dispatch leaked into the charlist path", tc.name)
		}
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
		kind03AckOnlyChecks(t, tc.name, tc.hex, got, 7)
	}
}

func TestB801Kind02StaysAvatarUpdate(t *testing.T) {
	// golden31-0200 verbatim (b8_movement_pos_test.go): IE id 2 is
	// onAvatarUpdate 0x958580 (no-eid pos @inner[1:13]) — the pose parser
	// (which would reject a 21B body) must stay off this path.
	frame, err := hex.DecodeString("b801ba853d8a0200c0c5440000803f000097c30000002e01d20100cd000000")
	if err != nil {
		t.Fatalf("hex: %v", err)
	}
	key := binary.LittleEndian.Uint32(frame[2:6])
	s, sess, _ := c2c3AckHarness(t, "v", nil, key, 7)
	e := &aoiEntry{
		Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2, SpaceID: 1,
		Name: "v", Pos: [3]float64{0, 0, 0},
	}
	s.worldSet(e.Key, e)

	s.onB8Channel(sess, frame)

	if e.Pos[0] != 1582 || e.Pos[1] != 1 || e.Pos[2] != -302 {
		t.Errorf("kind-02 pos pipeline broke: %v", e.Pos)
	}
	if sess.PoseUpdates != 0 {
		t.Errorf("kind-02 leaked into the pose parser: PoseUpdates=%d", sess.PoseUpdates)
	}
}
