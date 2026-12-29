package protocol

// ORIG alignment test for ParsePoseUpdate (zword decompile
// extract/decompiled/protocol--ParsePoseUpdate.c @0x803520):
// len >= 0x1c, EID u32 @data[0], Lead u32 @data[4], pos f32x3 (widened
// f64) @data[8]/[12]/[16], YawB/PitchB i8 @data[0x14]/[0x15], finite +
// bounded pos (nil on violation).
// GP-06 (tx2/reports/golden-w3-gp06-fields.md): b801|39 body = packet[7:]
// with sub@7 X@15 Y@19 Z@23 (packet offsets) = body[0]/[8]/[12]/[16] —
// the live 39B frame must decode as (1328.78, 8.47, -249.56), not the
// old 0x7e21e0 port's (8.47, -249.56, ~0).

import (
	"encoding/binary"
	"encoding/hex"
	"math"
	"testing"
)

// live39Body — live 12:24:16 39B pose frame (sid=34342), body = packet[7:] = 32B.
const live39Body = "0100000000000000cf18a64480750741368f79c31cf80001300806e123080000"

func TestParsePoseUpdateORIG(t *testing.T) {
	body, err := hex.DecodeString(live39Body)
	if err != nil {
		t.Fatalf("hex: %v", err)
	}
	pu, err := ParsePoseUpdate(body)
	if err != nil {
		t.Fatalf("live 39B body rejected: %v", err)
	}
	// ① live frame: pos (1328.78, 8.47, -249.56), yaw/pitch from 0x14/0x15.
	if math.Abs(pu.Pos[0]-1328.78) > 0.01 || math.Abs(pu.Pos[1]-8.47) > 0.01 || math.Abs(pu.Pos[2]+249.56) > 0.01 {
		t.Fatalf("pos = (%.2f, %.2f, %.2f), want (1328.78, 8.47, -249.56)", pu.Pos[0], pu.Pos[1], pu.Pos[2])
	}
	if pu.YawB != 0x1c || pu.PitchB != -8 {
		t.Fatalf("yaw/pitch = %d/%d, want 28/-8 (body[0x14]/[0x15])", pu.YawB, pu.PitchB)
	}

	// ② len < 0x1c must error (ORIG: len < 0x1c -> return nil).
	if _, err := ParsePoseUpdate(body[:0x1b]); err == nil {
		t.Fatalf("27B body accepted, want error (ORIG len<0x1c -> nil)")
	}

	// ③ NaN / out-of-bounds pos must error (ORIG validates all three pos
	// floats: finite, inside upper/lower bounds, |v| < magnitude bound).
	nan := make([]byte, 0x1c)
	binary.LittleEndian.PutUint32(nan[0:4], 1)
	binary.LittleEndian.PutUint32(nan[8:12], math.Float32bits(float32(math.NaN())))
	if _, err := ParsePoseUpdate(nan); err == nil {
		t.Fatalf("NaN pos accepted, want error")
	}
	far := make([]byte, 0x1c)
	binary.LittleEndian.PutUint32(far[0:4], 1)
	binary.LittleEndian.PutUint32(far[8:12], math.Float32bits(1e9))
	if _, err := ParsePoseUpdate(far); err == nil {
		t.Fatalf("1e9 pos accepted, want error (bounds)")
	}

	// ④ sub=02 (stop/rest) variant of the same live frame must parse with
	// the same pos (GP-06: sub rides body[0], pos layout unchanged).
	body[0] = 0x02
	pu2, err := ParsePoseUpdate(body)
	if err != nil {
		t.Fatalf("sub=02 body rejected: %v", err)
	}
	if pu2.Pos[0] != pu.Pos[0] || pu2.Pos[1] != pu.Pos[1] || pu2.Pos[2] != pu.Pos[2] {
		t.Fatalf("sub=02 pos = %v, want same as sub=01 %v", pu2.Pos, pu.Pos)
	}
}
