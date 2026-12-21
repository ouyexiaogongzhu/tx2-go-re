package server

// D20 (audit/d20 branch, D19 gap table A1-A11, pk-36c8358e): dispatchIE key
// alignment with the ORIG raw wire ids (onBaseAppPacketLocked else-if chain,
// tw2106serverc-v1.1 tw2server.exe). Slice tests added per A-group commit.

import (
	"encoding/binary"
	"math"
	"path/filepath"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

// d20WorldEntry parks a live in-world entry for sess (no login flow needed —
// the dispatch handlers are nil-safe but most state asserts need an entry).
func d20WorldEntry(s *Server, sess *session.Session) *aoiEntry {
	e := &aoiEntry{Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2,
		SpaceID: 1, Type: 4, Name: "D20Tester"}
	s.worldSet(e.Key, e)
	return e
}

// d20AvatarBody builds a 20B avatarUpdate body (f64 x, f64 y, yaw, pitch +2).
func d20AvatarBody(x, y float64) []byte {
	b := make([]byte, 20)
	binary.LittleEndian.PutUint64(b[0:8], math.Float64bits(x))
	binary.LittleEndian.PutUint64(b[8:16], math.Float64bits(y))
	b[16] = 1
	b[17] = 2
	return b
}

// d20PoseBody builds a 24B poseUpdate body (ParsePoseUpdate >=0x14, pos
// f32bits at 12/16/20, yaw/pitch ride 0x14/0x15).
func d20PoseBody(x, y float32) []byte {
	b := make([]byte, 24)
	b[0] = 0x01 // kind
	binary.LittleEndian.PutUint32(b[4:8], 2) // eid
	binary.LittleEndian.PutUint32(b[12:16], math.Float32bits(x))
	binary.LittleEndian.PutUint32(b[16:20], math.Float32bits(y))
	return b
}

// d20CreateBody matches protocol.ParseCreateCharacter:
// [kind=3][nameLen][name][sex][face u32][rate f32][hair u32][hairColor][birthplace].
func d20CreateBody(name string) []byte {
	b := []byte{0x03, byte(len(name))}
	b = append(b, name...)
	b = append(b, 1) // sex
	b = append(b, 0, 0, 0, 0)
	b = append(b, []byte{0, 0, 0x80, 0x3f}...) // rate 1.0f
	b = append(b, 0, 0, 0, 0)
	b = append(b, 0, 1)
	return b
}

// TestD20A1AvatarKeyIsNotSelect: ORIG bVar3==2 -> onAvatarUpdate (baseapp.go
// 1948, 0x958580). The old miniclient select alias re-sent the world-entry
// burst / spammed sendLoginFail when the real client's 20B avatar frames hit
// the select path (A1 symptom); the key is re-keyed, selects ride 0xC3.
func TestD20A1AvatarKeyIsNotSelect(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)

	s.dispatchIE(sess, &protocol.IE{ID: 0x02, Body: d20AvatarBody(5.5, 7.25), Len: 20})
	// worldSet hooks bump AvatarUpdates once at entry park; the dispatch must
	// add exactly one more.
	if sess.AvatarUpdates != 2 {
		t.Fatalf("raw 0x02 did not reach onAvatarUpdate (AvatarUpdates=%d)", sess.AvatarUpdates)
	}
	if e.Pos[0] != 5.5 || e.Pos[1] != 7.25 {
		t.Fatalf("avatar pos not applied: %v", e.Pos)
	}
	if sess.Selected != "" {
		t.Fatalf("A1 symptom: raw 0x02 selected a character (Selected=%q)", sess.Selected)
	}
	if s.unknownIeCount[0x02] != 0 {
		t.Fatalf("raw 0x02 fell through to logUnknownIe")
	}
}

// TestD20A2PoseKey: ORIG bVar3==3 -> onPoseUpdate (baseapp.go 1850,
// 0x9578e0); the old onCreateCharacter alias dropped every pose frame.
func TestD20A2PoseKey(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)

	s.dispatchIE(sess, &protocol.IE{ID: 0x03, Body: d20PoseBody(6.5, 8.25), Len: 24})
	if sess.PoseUpdates != 1 {
		t.Fatalf("raw 0x03 did not reach onPoseUpdate (PoseUpdates=%d)", sess.PoseUpdates)
	}
	if e.Pos[0] != 6.5 || e.Pos[1] != 8.25 {
		t.Fatalf("pose pos not applied: %v", e.Pos)
	}
	if s.unknownIeCount[0x03] != 0 {
		t.Fatalf("raw 0x03 fell through to logUnknownIe")
	}
}

// TestD20RawSelectCreateKeys: ORIG bVar3==0xc2/0xc3 (baseapp.go 3753/4220) —
// create/select keep working on their raw wire ids through dispatchIE
// (miniclient/e2e/probes raw ParseBaseAppPacket path).
func TestD20RawSelectCreateKeys(t *testing.T) {
	st, err := store.New(nil, filepath.Join(t.TempDir(), "d20.db"), "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})

	creator := session.New(&logg.Logger{}, 1)
	creator.Account = "d20acct"
	s.dispatchIE(creator, &protocol.IE{ID: 0xC2, Body: d20CreateBody("D20Char"), Len: len(d20CreateBody("D20Char"))})
	if _, err := st.FindCharacterByNameGlobal("D20Char"); err != nil {
		t.Fatalf("raw 0xC2 did not create the char: %v", err)
	}

	sel := session.New(&logg.Logger{}, 2)
	sel.Account = "d20acct"
	body := append([]byte{0x02, 7}, []byte("D20Char")...) // [kind][nameLen][name]
	s.dispatchIE(sel, &protocol.IE{ID: 0xC3, Body: body, Len: len(body)})
	if sel.Selected != "D20Char" {
		t.Fatalf("raw 0xC3 select failed (Selected=%q)", sel.Selected)
	}
}
