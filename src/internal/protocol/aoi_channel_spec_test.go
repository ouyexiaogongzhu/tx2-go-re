package protocol

// aoi_channel_spec_test.go — AoI/channel family spec lock-in (Wave 3
// migration, plan v5.0 Hybrid scope B). Mirrors the S1/Phase 1 pattern:
// declarative JSON specs in data/wire/ + this validator locks the live
// builders against ORIG samples (ValidateAttrStream pattern: every spec
// sample must validate through the live builder byte-exact; negative
// cases report the diverging byte offset).
//
// Specs covered here: aoi_9c01_storm.json (9c01 0x33/0xed/0x0c/0x0a +
// appearance runs), aoi_b801_createentity.json (mercury reliable-channel
// createEntity). The 9801/9c01-ack builders live in internal/server and
// are locked by server/aoi_channel_spec_test.go.

import (
	"bytes"
	"encoding/binary"
	"encoding/hex"
	"math"
	"testing"
)

// mustHexAoI decodes a spec sample hex, failing the test on bad input.
func mustHexAoI(t *testing.T, s string) []byte {
	t.Helper()
	b, err := hex.DecodeString(s)
	if err != nil {
		t.Fatalf("bad hex: %v", err)
	}
	return b
}

// firstDiff returns the offset of the first differing byte; if the lengths
// differ it returns min(len(a), len(b)).
func firstDiff(a, b []byte) int {
	n := len(a)
	if len(b) < n {
		n = len(b)
	}
	for i := 0; i < n; i++ {
		if a[i] != b[i] {
			return i
		}
	}
	return n
}

// TestAoIStormSpecLocked: every aoi_9c01_storm.json sample validates
// through the live builder of its ie class — parameters are decoded FROM
// the ORIG sample bytes per the spec layout and the builder output must be
// byte-exact (ValidateAttrStream pattern).
func TestAoIStormSpecLocked(t *testing.T) {
	s := loadWireSpec(t, "aoi_9c01_storm.json")
	if len(s.OrigSamples) == 0 {
		t.Fatal("aoi_9c01_storm.json: no orig_samples")
	}
	for _, sm := range s.OrigSamples {
		sm := sm
		t.Run(sm.Desc, func(t *testing.T) {
			b := mustHexAoI(t, sm.Hex)
			if len(b) < 8 || b[0] != 0x9c || b[1] != 0x01 {
				t.Fatalf("sample is not a 9c01 frame: %s", sm.Hex)
			}
			key := binary.LittleEndian.Uint32(b[2:6])
			var got []byte
			switch ie := b[6]; ie {
			case 0x33:
				if len(b) != 44 {
					t.Fatalf("0x33 sample len %d, want 44", len(b))
				}
				var pos, heading [3]float32
				for i := 0; i < 3; i++ {
					pos[i] = math.Float32frombits(binary.LittleEndian.Uint32(b[11+4*i:]))
					heading[i] = math.Float32frombits(binary.LittleEndian.Uint32(b[23+4*i:]))
				}
				var echo33 [4]byte
				copy(echo33[:], b[39:43])
				got = BuildChanDetailedPosition(key, binary.LittleEndian.Uint32(b[7:11]),
					binary.LittleEndian.Uint32(b[35:39]), pos, heading, echo33)
			case 0xed:
				if len(b) != 30 {
					t.Fatalf("0xed sample len %d, want 30", len(b))
				}
				var echoEd [4]byte
				copy(echoEd[:], b[25:29])
				got = BuildChanShapeshift(key, binary.LittleEndian.Uint32(b[21:25]), echoEd)
			case 0x0c:
				if len(b) != 21 {
					t.Fatalf("0x0c sample len %d, want 21", len(b))
				}
				var echo0c [4]byte
				copy(echo0c[:], b[16:20])
				got = BuildChanAttrRow(key, binary.LittleEndian.Uint32(b[7:11]), b[11],
					binary.LittleEndian.Uint32(b[12:16]), echo0c)
			case 0x0a:
				if len(b) < 41 {
					t.Fatalf("0x0a sample too short: %d", len(b))
				}
				var pos [3]float32
				for i := 0; i < 3; i++ {
					pos[i] = math.Float32frombits(binary.LittleEndian.Uint32(b[15+4*i:]))
				}
				var echo0a [4]byte
				copy(echo0a[:], b[len(b)-5:len(b)-1])
				got = BuildChanAvatarUpdate(key, binary.LittleEndian.Uint32(b[9:13]),
					binary.LittleEndian.Uint16(b[13:15]), pos,
					binary.LittleEndian.Uint32(b[27:31]),
					b[32:len(b)-9], binary.LittleEndian.Uint32(b[len(b)-9:]), echo0a)
			default:
				t.Fatalf("unknown ieId 0x%02x in sample", b[6])
			}
			if !bytes.Equal(got, b) {
				off := firstDiff(got, b)
				t.Fatalf("builder output != ORIG sample (first diff at byte %d)\n got  %x\n want %x", off, got, b)
			}
			// field-level spot checks pinned by the spec layout
			assertBytesAt(t, got, b[0:7], 0, "envelope [9c01][key][ieId]")
		})
	}
}

// TestAoIStormSpecNegative: tampering one payload byte of a sample must be
// detected — the rebuilt frame diverges exactly at the tampered offset
// (byte-offset reporting requirement).
func TestAoIStormSpecNegative(t *testing.T) {
	s := loadWireSpec(t, "aoi_9c01_storm.json")
	pristine := mustHexAoI(t, s.OrigSamples[0].Hex) // fr022 0x33 detailedPosition
	b := append([]byte(nil), pristine...)
	b[36] ^= 0xff // tamper seq byte 1
	key := binary.LittleEndian.Uint32(pristine[2:6])
	var pos, heading [3]float32
	for i := 0; i < 3; i++ {
		pos[i] = math.Float32frombits(binary.LittleEndian.Uint32(pristine[11+4*i:]))
		heading[i] = math.Float32frombits(binary.LittleEndian.Uint32(pristine[23+4*i:]))
	}
	var echoT [4]byte
	copy(echoT[:], pristine[39:43])
	got := BuildChanDetailedPosition(key, binary.LittleEndian.Uint32(pristine[7:11]),
		binary.LittleEndian.Uint32(pristine[35:39]), pos, heading, echoT)
	if off := firstDiff(got, b); off != 36 {
		t.Fatalf("tampered byte 36, first diff reported at %d (want 36)", off)
	}
}

// TestB801CreateEntitySpecLocked: the aoi_b801_createentity.json sample
// assembles byte-exact through the live BuildCreateEntity (decoded values
// -> bytes == sample hex), envelope at 0..9 and trailing a6 at len-4.
func TestB801CreateEntitySpecLocked(t *testing.T) {
	s := loadWireSpec(t, "aoi_b801_createentity.json")
	if len(s.OrigSamples) == 0 {
		t.Fatal("aoi_b801_createentity.json: no orig_samples")
	}
	b := mustHexAoI(t, s.OrigSamples[0].Hex)
	if len(b) < 17 || b[0] != 0xb8 || b[1] != 0x01 {
		t.Fatalf("sample is not a b801 frame: %s", s.OrigSamples[0].Hex)
	}
	bodyLen := int(binary.BigEndian.Uint16(b[7:9]))
	if 9+bodyLen+4 != len(b) {
		t.Fatalf("bodyLen %d inconsistent with frame len %d", bodyLen, len(b))
	}
	eid := binary.LittleEndian.Uint32(b[9:13])
	typ := binary.LittleEndian.Uint16(b[13:15])
	var pos [3]float32
	for i := 0; i < 3; i++ {
		pos[i] = math.Float32frombits(binary.LittleEndian.Uint32(b[15+4*i:]))
	}
	// angles are one-way quantized (AngleToInt8): the spec pins the 0-rad
	// case (00 00 00); a non-zero angle byte cannot be inverted here.
	for i := 0; i < 3; i++ {
		if b[27+i] != 0 {
			t.Fatalf("angle byte %d = %02x, spec sample pins the 0-rad shape only", i, b[27+i])
		}
	}
	if b[6] != 0x0a {
		t.Fatalf("sample msgID = %02x, want 0x0a (ciID create_entity default)", b[6])
	}
	payload := b[30 : 9+bodyLen]
	// methodOverride -1 -> ciID("create_entity", 0x0a) default (tests never
	// set the TW2_* env overrides)
	got := BuildCreateEntity(eid, typ, pos, [3]float64{0, 0, 0}, payload, -1, 0, 0)
	if !bytes.Equal(got, b) {
		off := firstDiff(got, b)
		t.Fatalf("BuildCreateEntity output != sample (first diff at byte %d)\n got  %x\n want %x", off, got, b)
	}
	assertBytesAt(t, got, b[0:9], 0, "b801 envelope [tag][a5][msgID][bodyLen]")
	assertBytesAt(t, got, b[len(b)-4:], len(got)-4, "trailing a6 u32")
}
