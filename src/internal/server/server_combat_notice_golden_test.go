package server

import (
	"bytes"
	"encoding/hex"
	"testing"
)

// ORIG loopcap2.pcap frame idx72 inner (orig-spec-0x9a-20261231 §4 #1):
// 9a 0021 02000000 1c 2357bbf7...baa6 = "#W击中了蜜蜂，造成了13点伤害" GBK.
func TestCombatNoticeFrameGolden(t *testing.T) {
	e := &aoiEntry{WireEID: 2}
	pkt, ok := combatNoticeFrame(e, "#W击中了蜜蜂，造成了13点伤害")
	if !ok {
		t.Fatal("gbk encode failed")
	}
	want, _ := hex.DecodeString(
		"9a0021" + "02000000" + "1c" +
			"2357bbf7d6d0c1cbc3dbb7e4a3acd4ecb3c9c1cb3133b5e3c9cbbaa6")
	if !bytes.Equal(pkt, want) {
		t.Fatalf("combat notice frame:\n got %x\nwant %x", pkt, want)
	}
}
