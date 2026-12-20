package server

// aoi_channel_spec_test.go — AoI/channel family spec lock-in, server side
// (Wave 3 migration, plan v5.0 Hybrid scope B). Locks the 9801 channel
// push and the 9c01 ack / entity-notification builders against the ORIG
// samples in data/wire/aoi_9801_chanpush.json and
// data/wire/aoi_9c01_chanack.json (ValidateAttrStream pattern: every spec
// sample validates through the live builder byte-exact; parameters are
// decoded FROM the sample bytes per the spec layout). The 9c01 storm and
// b801 createEntity builders are locked in protocol/aoi_channel_spec_test.go.

import (
	"bytes"
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"os"
	"path/filepath"
	"testing"
)

// aoiSpecSample is the subset of the wire-spec sample shape this test reads.
type aoiSpecSample struct {
	Hex        string         `json:"hex"`
	Desc       string         `json:"desc"`
	Provenance string         `json:"provenance"`
	Sources    []string       `json:"sources"`
	Decoded    map[string]any `json:"decoded"`
}

type aoiSpecFile struct {
	Frame       string          `json:"frame"`
	OrigSamples []aoiSpecSample `json:"orig_samples"`
}

// loadAoISpec reads a data/wire/ spec (src/internal/server -> repo root is
// ../../..) and enforces the v2.4 provenance quarantine on samples.
func loadAoISpec(t *testing.T, name string) aoiSpecFile {
	t.Helper()
	root, err := filepath.Abs("../../..")
	if err != nil {
		t.Fatal(err)
	}
	raw, err := os.ReadFile(filepath.Join(root, "data", "wire", name))
	if err != nil {
		t.Fatalf("read spec %s: %v", name, err)
	}
	var s aoiSpecFile
	if err := json.Unmarshal(raw, &s); err != nil {
		t.Fatalf("parse spec %s: %v", name, err)
	}
	if s.Frame == "" || len(s.OrigSamples) == 0 {
		t.Fatalf("%s: empty spec", name)
	}
	for _, sm := range s.OrigSamples {
		switch sm.Provenance {
		case "tx2-runtime", "tx2-decompile", "tx2-asset":
		default:
			t.Fatalf("%s: sample %q provenance %q not tx2-* (quarantine rule 1)", name, sm.Hex, sm.Provenance)
		}
		if len(sm.Sources) == 0 {
			t.Fatalf("%s: sample %q has no sources", name, sm.Hex)
		}
	}
	return s
}

// aoIFirstDiff returns the offset of the first differing byte; length
// mismatch reports min(len(a), len(b)).
func aoIFirstDiff(a, b []byte) int {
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

func aoIMustHex(t *testing.T, s string) []byte {
	t.Helper()
	b, err := hex.DecodeString(s)
	if err != nil {
		t.Fatalf("bad hex: %v", err)
	}
	return b
}

// TestChan98FrameSpecLocked: every aoi_9801_chanpush.json sample rebuilds
// byte-exact through chan98Frame (key/kind/sub decoded from the sample).
func TestChan98FrameSpecLocked(t *testing.T) {
	s := loadAoISpec(t, "aoi_9801_chanpush.json")
	for _, sm := range s.OrigSamples {
		b := aoIMustHex(t, sm.Hex)
		if len(b) != 10 || b[0] != 0x98 || b[1] != 0x01 {
			t.Fatalf("sample not a 10B 9801 frame: %s", sm.Hex)
		}
		got := chan98Frame(binary.LittleEndian.Uint32(b[2:6]), b[6], b[7])
		if !bytes.Equal(got, b) {
			off := aoIFirstDiff(got, b)
			t.Fatalf("chan98Frame != ORIG %s (first diff at byte %d)\n got  %x\n want %x", sm.Desc, off, got, b)
		}
	}
	// negative: sub byte is load-bearing (Go pre-fix sent sub=00 everywhere)
	got := chan98Frame(0x95790965, 0x90, 0x00)
	want := aoIMustHex(t, "98016509799590020000")
	if bytes.Equal(got, want) {
		t.Fatal("sub=00 must NOT reproduce the create-burst 9801 frame (ORIG fr679 carries sub=02)")
	}
}

// TestChan9cAckSpecLocked: every aoi_9c01_chanack.json sample rebuilds
// byte-exact through the matching builder (chan9cAck / chanSelectAck /
// chanEntFrame7 / chanEntFrame).
func TestChan9cAckSpecLocked(t *testing.T) {
	s := loadAoISpec(t, "aoi_9c01_chanack.json")
	for _, sm := range s.OrigSamples {
		b := aoIMustHex(t, sm.Hex)
		if len(b) < 8 || b[0] != 0x9c || b[1] != 0x01 {
			t.Fatalf("sample not a 9c01 frame: %s", sm.Hex)
		}
		key := binary.LittleEndian.Uint32(b[2:6])
		var got []byte
		switch ie := b[6]; ie {
		case 0x03:
			if len(b) != 15 {
				t.Fatalf("ack sample len %d, want 15", len(b))
			}
			got = chan9cAck(key, b[6], b[7])
		case 0x98:
			got = chanSelectAck(key, b[10:len(b)-1])
		case 0xe7:
			if len(b) != 24 {
				t.Fatalf("e7 sample len %d, want 24", len(b))
			}
			got = chanEntFrame7(key, binary.LittleEndian.Uint16(b[13:15]),
				binary.LittleEndian.Uint32(b[15:19]))
		case 0xe5, 0xe6:
			if len(b) != 26 {
				t.Fatalf("e5/e6 sample len %d, want 26", len(b))
			}
			got = chanEntFrame(key, b[6], binary.LittleEndian.Uint32(b[13:17]),
				binary.LittleEndian.Uint32(b[17:21]), b[21:len(b)-1])
		default:
			t.Fatalf("unknown ieId 0x%02x in sample", b[6])
		}
		if !bytes.Equal(got, b) {
			off := aoIFirstDiff(got, b)
			t.Fatalf("builder != ORIG %s (first diff at byte %d)\n got  %x\n want %x", sm.Desc, off, got, b)
		}
	}
}
