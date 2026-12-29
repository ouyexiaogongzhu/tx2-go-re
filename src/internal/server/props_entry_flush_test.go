package server

// props-entry-fix (lane ⑪): world-entry inventory flush must emit one 0xBB
// res_insert per inventory cell, byte-exact vs BuildResInsertBBBody (ORIG
// aoiEnter.func9 -> flushInventoryPend, lane ⑧ anchors 1-4), and nothing
// for an empty bag (ORIG anchor 0).

import (
	"bytes"
	"encoding/binary"
	"testing"
	"time"

	"tx2/internal/itemdata"
	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

func TestEntryFlushInventoryPendBBRows(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()

	mkEntry := func(inv []store.InvSlot) *aoiEntry {
		return &aoiEntry{Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2,
			SpaceID: 1, Type: 4, Name: "propsP", Inventory: inv}
	}
	inv := []store.InvSlot{
		{Page: 0, Pos: 1, ID: 1104, Count: 1}, // 木弓
		{Page: 0, Pos: 2, ID: 1103, Count: 1}, // 短弓
	}

	// anchor 0: empty bag sends zero frames.
	s.flushInventoryPend(mkEntry(nil))
	ln.SetReadDeadline(time.Now().Add(200 * time.Millisecond))
	buf := make([]byte, 4096)
	if _, _, err := ln.ReadFromUDP(buf); err == nil {
		t.Fatalf("empty bag must not send any frame (ORIG anchor 0)")
	}

	// anchors 1-4: one 0xBB per cell, byte-exact vs the builder.
	s.flushInventoryPend(mkEntry(inv))
	for i, c := range inv {
		f := d1ReadFrame(t, ln)
		if len(f) < 9 || f[6] != 0xbb {
			t.Fatalf("cell %d: frame msgID=%v want 0xbb", i, f[6])
		}
		n := int(binary.BigEndian.Uint16(f[7:9]))
		if len(f) < 9+n {
			t.Fatalf("cell %d: frame %d shorter than body %d", i, len(f), 9+n)
		}
		// chanMethodFrame appends [ctr u32][seq u32][01] after the body.
		if tail := f[9+n:]; len(tail) != 9 {
			t.Fatalf("cell %d: chanMethodFrame tail len=%d want 9", i, len(tail))
		}
		info, nameB := stallInfoFields(c.ID, c.Count, 0)
		want := protocol.BuildResInsertBBBody(uint32(2), uint16(c.ID), nameB, info, 0, uint8(c.Page), uint8(c.Pos))
		if !bytes.Equal(f[9:9+n], want) {
			t.Fatalf("cell %d: body mismatch\n got %x\nwant %x", i, f[9:], want)
		}
	}
}

func TestSendResInsertBBNot0x12(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()

	e := &aoiEntry{Key: worldKey(3, 1), Sess: sess, EID: 3, WireEID: 3, SpaceID: 1, Type: 4, Name: "propsR"}
	s.sendResInsert(e, store.InvSlot{Page: 1, Pos: 2, ID: 1060, Count: 1})
	f := d1ReadFrame(t, ln)
	if f[6] != 0xbb {
		t.Fatalf("sendResInsert msgID=%v want 0xbb (op 0x12 placeholder regression)", f[6])
	}
}

// TestEntryFlushGoldenAnchor1Fields — ORIG 錨1 (props_ops.csv pkt85, lane ⑧)
// 欄位級 fixture：木弓 1104 page0/pos1 kind0，逐欄對 Go builder 輸出。
func TestEntryFlushGoldenAnchor1Fields(t *testing.T) {
	itemdata.Reload()
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()

	e := &aoiEntry{Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2,
		SpaceID: 1, Type: 4, Name: "propsP",
		Inventory: []store.InvSlot{{Page: 0, Pos: 1, ID: 1104, Count: 1}}}
	s.flushInventoryPend(e)
	f := d1ReadFrame(t, ln)
	n := int(binary.BigEndian.Uint16(f[7:9]))
	b := f[9 : 9+n]
	if n != 67 { // 63B 固定 + nameLen 4（木弓 GBK）
		t.Fatalf("body len=%d want 67", n)
	}
	be := func(o int) uint32 { return uint32(b[o]) | uint32(b[o+1])<<8 | uint32(b[o+2])<<16 | uint32(b[o+3])<<24 }
	b16 := func(o int) int { return int(b[o]) | int(b[o+1])<<8 }
	chk := func(why string, got, want any) {
		if got != want {
			t.Fatalf("%s: got %v (%T) want %v (%T)", why, got, got, want, want)
		}
	}
	chk("eid", be(0), uint32(2))
	chk("kind", b[4], byte(0))
	chk("pres", b[5], byte(1))
	chk("nameLen", b[6], byte(4))
	chk("name", hexString(b[7:11]), "c4beb9ad") // 木弓 GBK
	chk("itemID", b16(11), 1104)
	chk("type", b[13], byte(1))
	chk("stype", b[14], byte(10))
	chk("pr", be(15), uint32(250))
	chk("rpr", be(19), uint32(62))
	chk("wt", b16(23), 50)
	chk("lv", b[25], byte(5))
	chk("mwrap", b16(26), 1)
	chk("cwrap", b16(28), 1) // cwrap=count（入口 carry 1）
	chk("other", be(30), uint32(0))
	chk("str2len", b[34], byte(0))
	chk("page", b[35], byte(0))
	chk("pos", b[36], byte(1))
	for i := 37; i < 67; i++ {
		if b[i] != 0 {
			t.Fatalf("pad30 not zero at %d: %02x", i, b[i])
		}
	}
}

func hexString(b []byte) string {
	const digits = "0123456789abcdef"
	out := make([]byte, 0, len(b)*2)
	for _, v := range b {
		out = append(out, digits[v>>4], digits[v&0xf])
	}
	return string(out)
}
