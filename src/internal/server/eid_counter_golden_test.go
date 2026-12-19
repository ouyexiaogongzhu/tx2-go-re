package server

import (
	"encoding/hex"
	"testing"
)

// Task F golden: e5/e6/e7 entID = the frame own 0-based channel seq
// (ORIG origF fr679-697, byte-exact). Channel key 0x95790965 (wire LE
// 65097995), select name GBK b1fbb6a1.
func TestChanEntFrameGoldenOrigF(t *testing.T) {
	key := uint32(0x95790965)
	name := []byte{0xb1, 0xfb, 0xb6, 0xa1}
	cName := []byte{0x00, 0x00, 0x00, 0x01} // create-burst name field (fr681)

	cases := []struct {
		name string
		got  []byte
		want string
	}{
		// create burst (fr680-685): entID = own chanseq 657..662
		{"fr680 e7 n=1 ent=657", chanEntFrame7(key, 1, 657),
			"9c0165097995e70006020000000100910200000000000101"},
		{"fr681 e5 n=1 ent=658", chanEntFrame(key, 0xe5, 1, 658, cName),
			"9c0165097995e500080200000001000000920200000000000101"},
		{"fr682 e6 n=2 ent=659", chanEntFrame(key, 0xe6, 2, 659, cName),
			"9c0165097995e600080200000002000000930200000000000101"},
		{"fr684 e5 n=2 ent=661", chanEntFrame(key, 0xe5, 2, 661, cName),
			"9c0165097995e500080200000002000000950200000000000101"},
		{"fr685 e6 n=4 ent=662", chanEntFrame(key, 0xe6, 4, 662, cName),
			"9c0165097995e600080200000004000000960200000000000101"},
		// select burst (fr689-696): entID = own chanseq 665..672
		{"fr689 e5 n=3 ent=665", chanEntFrame(key, 0xe5, 3, 665, name),
			"9c0165097995e50008020000000300000099020000b1fbb6a101"},
		{"fr690 e6 n=6 ent=666", chanEntFrame(key, 0xe6, 6, 666, name),
			"9c0165097995e6000802000000060000009a020000b1fbb6a101"},
		{"fr692 e5 n=4 ent=668", chanEntFrame(key, 0xe5, 4, 668, name),
			"9c0165097995e5000802000000040000009c020000b1fbb6a101"},
		{"fr693 e6 n=8 ent=669", chanEntFrame(key, 0xe6, 8, 669, name),
			"9c0165097995e6000802000000080000009d020000b1fbb6a101"},
		{"fr695 e5 n=5 ent=671", chanEntFrame(key, 0xe5, 5, 671, name),
			"9c0165097995e5000802000000050000009f020000b1fbb6a101"},
		{"fr696 e6 n=10 ent=672", chanEntFrame(key, 0xe6, 10, 672, name),
			"9c0165097995e60008020000000a000000a0020000b1fbb6a101"},
	}
	for _, c := range cases {
		if got := hex.EncodeToString(c.got); got != c.want {
			t.Errorf("%s:\n got %s\nwant %s", c.name, got, c.want)
		}
	}
}

// Task F: the select-burst entID sequence the Go server must produce matches
// ORIG (entID = frame own chanseq). Simulates chanSeqSend pre-increment:
// after the select ack at index M, the 6 e5/e6 frames carry M+1..M+8 with
// 9801 kinds 0x9b/0x9e/0xa1 at M+3/M+6/M+9.
func TestSelectBurstEntIDSequence(t *testing.T) {
	M := uint32(664) // ORIG ack index (fr688)
	seq := M + 1     // B801ChanCtr after chanSeqSend(ack)
	var e5e6 []uint32
	for i := 0; i < 3; i++ {
		e5e6 = append(e5e6, seq) // e5 ent
		seq++
		e5e6 = append(e5e6, seq) // e6 ent
		seq++
		seq++ // 9801
	}
	want := []uint32{665, 666, 668, 669, 671, 672}
	for i := range want {
		if e5e6[i] != want[i] {
			t.Fatalf("select burst entID[%d]=%d want %d", i, e5e6[i], want[i])
		}
	}
}

// Task F: entity-eid bands are disjoint — players (2..4095), NPCs
// (4096..), monsters/props (8192..) never collide in the bare world map key.
func TestEidBandsDisjoint(t *testing.T) {
	if npcEidBase != 4096 || geoEidBase != 8192 {
		t.Fatalf("bands changed: npc=%d geo=%d", npcEidBase, geoEidBase)
	}
	// ORIG NPC local eids fit the 0x21/0x20 fam-tagged wire eid (16-bit local).
	const maxNPCs = 415 // loadNPCsOnce total across spaces 1-6+16
	if npcEidBase+maxNPCs >= geoEidBase {
		t.Fatalf("NPC band overflows into geo band")
	}
	// Monsters: 3253 spawned rows + GM/quest/boat growth must stay < 65536
	// so fam<<16|local wire eids keep the family byte intact.
	const maxMonsters = 3253 + 4096 // headroom for GM/quest/boat spawns
	if geoEidBase+maxMonsters >= 65536 {
		t.Fatalf("geo band overflows 16-bit local: %d", geoEidBase+maxMonsters)
	}
}
