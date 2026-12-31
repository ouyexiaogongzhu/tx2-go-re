package protocol

import (
	"bytes"
	"encoding/hex"
	"testing"
)

// orig-spec-0x83-20261231 §4 raw samples (loopcap2.pcap).
func TestAttackResult83Golden(t *testing.T) {
	cases := []struct {
		name string
		atk, def uint32
		flag bool
		dmg  uint32
		kill bool
		want string
	}{
		{"damage13", 2, 0x00500cb7, true, 13, false,
			"83" + "001b" + "02000000" + "b70c5000" + "01" + "0000" + "0d000000" +
				"048002292e00" + "048002292e00"},
		{"kill100", 2, 0x00500cd1, true, 100, true,
			"83" + "001b" + "02000000" + "d10c5000" + "01" + "0000" + "64000000" +
				"048002292e01" + "048002292e00"},
		{"miss", 2, 0x00500cb7, false, 0, false,
			"83" + "001b" + "02000000" + "b70c5000" + "00" + "0000" + "00000000" +
				"048002292e00" + "048002292e00"},
	}
	for _, c := range cases {
		got := BuildAttackResult83(c.atk, c.def, c.flag, c.dmg, c.kill)
		want, _ := hex.DecodeString(c.want)
		if !bytes.Equal(got, want) {
			t.Errorf("%s:\n got %x\nwant %x", c.name, got, want)
		}
	}
}

// §4 sample 3: 短弓 popup, plen=38, slot=0x87 subslot=1.
func TestMonsterShowItem83Golden(t *testing.T) {
	it := StallItemInfo{Type: 1, Stype: 10, Pr: 120, Rpr: 30, Wt: 20, Lv: 1,
		Mwrap: 1, Cwrap: 1}
	got := BuildMonsterShowItem83(0x87, 1, 1103, []byte{0xb6, 0xcc, 0xb9, 0xad}, it)
	want, _ := hex.DecodeString("83" + "0026" +
		"87002100" + "8700" + "00" + "01" +
		"01" + "04" + "b6ccb9ad" +
		"4f04" + "01" + "0a" + "78000000" + "1e000000" + "1400" + "01" +
		"0100" + "0100" + "00" + "00" + "00" + "00" + "00")
	if !bytes.Equal(got, want) {
		t.Fatalf("\n got %x\nwant %x", got, want)
	}
}
