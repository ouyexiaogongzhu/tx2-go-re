package server

// G13 Task I golden: 0082 charlist rows byte-exact vs the ORIG live capture
// 2026-12-18 (VM tw2cluster v1.0.106, acct v, chars T10/T11/X1; raw frames
// in capture/orig-live-20261218/orig_replay.log, DB rows in ORIG
// tw2106serverc/data/tw2.db characters table).

import (
	"encoding/hex"
	"os"
	"path/filepath"
	"testing"

	"tx2/internal/itemdata"
	"tx2/internal/store"
)

// ORIG live capture rows (mercury body after [00][82][len BE16]):
const (
	origRowT10 = "01000000035431300a0000000000000000000000000000000802030000803f000301"
	origRowT11 = "0100000003543131420000000000000000000000000000000502010000803f010001"
	origRowX1  = "01000000025831469d089e089f080000440400000000000602030000803f020101"
	orig81     = "010000000303025831"          // [eid=1][number=3][create=3][nameLen=2][X1]
	orig80     = "010000000200"                // [status=1][flag=2][00]
)

func charlistGoldens(t *testing.T) {
	t.Helper()
	// itemdata loads item_attr.json from TW2_ROOT at package init; tests run
	// with cwd=src/internal/server so force a reload from the repo root.
	root, err := filepath.Abs("../../..")
	if err != nil {
		t.Fatal(err)
	}
	if _, err := os.Stat(filepath.Join(root, "data", "item_attr.json")); err != nil {
		t.Skipf("item_attr.json not reachable from %s: %v", root, err)
	}
	os.Setenv("TW2_ROOT", root)
	itemdata.Reload()
	if _, ok := itemdata.Get(2205); !ok {
		t.Fatalf("itemdata missing 2205 after reload (root=%s)", root)
	}
}

func TestCharlistRowGoldenvsORIGLive(t *testing.T) {
	charlistGoldens(t)
	chars := []*store.Character{
		{ // ORIG tw2.db id=6 slot=0
			Account: "v", Slot: 0, Name: "T10", NameHex: "543130",
			Level: 10, Appearance: "000000000000000000000000000000",
			Physique: "0802030000803f0003", Birthplace: 3, BirthBP: 1, School: 8,
		},
		{ // ORIG tw2.db id=7 slot=1
			Account: "v", Slot: 1, Name: "T11", NameHex: "543131",
			Level: 66, Appearance: "000000000000000000000000000000",
			Physique: "0502010000803f0100", Birthplace: 2, BirthBP: 1, School: 5,
		},
		{ // ORIG tw2.db id=8 slot=2 — equipment drives the 15B aspect
			Account: "v", Slot: 2, Name: "X1", NameHex: "5831",
			Level: 70, Appearance: "000000000000000000000000000000",
			Physique: "0602030000803f0201", Birthplace: 2, BirthBP: 1, School: 6,
			Equipment: []store.EquipSlot{
				{Part: 5, ID: 1092, Count: 1, Dur: 124, WearMilli: 600},
				{Part: 0, ID: 2205, Count: 1},
				{Part: 3, ID: 2207, Count: 1},
				{Part: 1, ID: 2206, Count: 1},
			},
		},
	}
	want := []string{origRowT10, origRowT11, origRowX1}
	for i, c := range chars {
		got := hex.EncodeToString(charlistDetailRow(c))
		if got != want[i] {
			t.Errorf("row %d (%s):\n got  %s\n want %s", i, c.Name, got, want[i])
		}
	}
}

func TestCharlistAspectFromEquipGolden(t *testing.T) {
	charlistGoldens(t)
	// X1 equip -> ORIG wire look 9d08 9e08 9f08 0000 4404 + 00x5:
	// 2205 stype2 -> u16@0, 2206 stype1 -> u16@2, 2207 stype4 -> u16@4,
	// 1092 type1 weapon -> u16@8; stars stay 0.
	got := aspectFromEquipCharlist([]store.EquipSlot{
		{Part: 5, ID: 1092}, {Part: 0, ID: 2205}, {Part: 3, ID: 2207}, {Part: 1, ID: 2206},
	})
	if hex.EncodeToString(got[:]) != "9d089e089f08000044040000000000" {
		t.Errorf("aspect mismatch: %x", got)
	}
	// Empty equip (T10/T11) -> all zeros, matching ORIG.
	if z := aspectFromEquipCharlist(nil); z != [15]byte{} {
		t.Errorf("empty equip aspect: %x", z)
	}
}

func TestCharlistCountAndStatusGolden(t *testing.T) {
	// 0081 [eid=1][number=3][create=6-3=3][nameLen=2][X1] and 0080
	// [status=1 u32][flag=2][00] — sendCharCountRow/mercLoginStatus shapes.
	charlistGoldens(t)
	// direct body builds (no store needed): replicate sendCharCountRow math
	chars := 3
	number := byte(chars)
	createByte := byte(6 - chars)
	nb := []byte{0x58, 0x31} // X1 GBK
	body81 := append(append([]byte{}, u32le(charlistAccountEID)...), number, createByte, byte(len(nb)))
	body81 = append(body81, nb...)
	if hex.EncodeToString(body81) != orig81 {
		t.Errorf("0081 body: got %s want %s", hex.EncodeToString(body81), orig81)
	}
	if hex.EncodeToString(mercLoginStatus(1, 2)[4:]) != orig80 {
		t.Errorf("0080 body: got %s want %s", hex.EncodeToString(mercLoginStatus(1, 2)[4:]), orig80)
	}
}