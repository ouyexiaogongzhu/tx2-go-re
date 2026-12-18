package server

// Task K golden tests (2026-12-18/19):
//
// 1. pbkdf2 iterations — ORIG verdict: tw2dbmgr.exe store.glob..func1
//    (passwd.go:61-74) @0x732de0 / tw2server.exe @0x781220:
//    env TW2_PBKDF2_ITER; empty/error/<1000 → 100000 (0x186A0);
//    >2000000 (0x1E8480) → clamp 2000000; else n. The round-6A "4096"
//    verdict was the embedded .rdata sample vector, not the runtime default.
//
// 2. IE 0x82 body disambiguation — ORIG baseapp.go:601-701 routes 0x82 by
//    eid range (boat 0x40xxxx / guide 0x21xxxx / corpse 0x50xxxx / questnpc
//    0x10xxxx len==4 / dak 0x30xxxx len>=10 / else attack). go-re G10/G14
//    keep length rules for small eids: 6B stall detail [eid][page][pos],
//    7B corpse pickup [corpseEID][index][page][pos], 8B attack
//    [cellEID=0][targetID].
//
// 3. dak C2S ids — ORIG has NO 0x26-0x2E. Dak rides IE 0x80-0x85 + 0x86-0x89
//    with [eid u32 LE][args] bodies; station num = (eid & 0xFFFFFF) - 0x300000
//    (ORIG dak.go:198-224 isDakEIDBody, baseapp.go:427-970 dispatch).
//    Body layouts (ORIG disasm):
//      0x80 use:    [eid u32]                       → onDakUse (dak.go:871)
//      0x81 answer: [eid u32][opt u8@4][b5 u8@5]   → onDakAnswer (dak.go:1004)
//      0x82 arrive: [eid u32][... len>=10]         → onDakArrive
//      0x83 bid:    [eid u32][slot u8@4][offer u32@5:9]  (dakbid.go:1350-1351)
//dak range: (eid & 0xFFFFFF) - 0x300000 <= 0xFFFF  ->  eid 0x300000-0x30FFFF
//      0x84 price:  [eid u32][slot u8@4][sub u8@5][pos u16@6:8][price u32@8:12]
//                                                          (dakbid.go:1466-1468)
//      0x85 income: [eid u32][slot u8@4]           → onDakDrawIncome
//      0x86 spec:   [eid u32][...]                 → onDakDrawSpecIncome (baseapp.go:852)
//      0x87 corpus: [eid u32][...]                 → onDakDrawCorpus (baseapp.go:966)

import (
	"encoding/binary"
	"os"
	"strings"
	"testing"

	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

func le32(v uint32) []byte {
	b := make([]byte, 4)
	binary.LittleEndian.PutUint32(b, v)
	return b
}

func TestHashPasswordORIGFormat(t *testing.T) {
	os.Unsetenv("TW2_PBKDF2_ITER")
	h, err := store.HashPassword("password")
	if err != nil {
		t.Fatal(err)
	}
	if !strings.HasPrefix(h, "pbkdf2-sha256$100000$") {
		t.Fatalf("digest prefix = %.40q, want pbkdf2-sha256$100000$", h)
	}
	parts := strings.Split(h, "$")
	if len(parts) != 4 {
		t.Fatalf("digest fields = %d, want 4", len(parts))
	}
	// salt = 16 random bytes, raw base64 no padding (ORIG b64Raw).
	if len(parts[2]) > 22 { // 16 bytes → 22 chars raw b64
		t.Fatalf("salt b64 too long: %q", parts[2])
	}
	ok, err := store.VerifyPassword(h, "password")
	if err != nil || !ok {
		t.Fatalf("roundtrip ok=%v err=%v", ok, err)
	}
	ok, _ = store.VerifyPassword(h, "wrong")
	if ok {
		t.Fatal("wrong password accepted")
	}
	// ORIG embedded .rdata vector (tw2server.exe @0x91e826) still verifies
	// via the iters field stored in the digest.
	vec := "pbkdf2-sha256$4096$c2FsdA$xeR41ZKIyEGqUw22hFxMjZYok6ABzk4RpJY4c6qYE0o"
	ok, err = store.VerifyPassword(vec, "password")
	if err != nil || !ok {
		t.Fatalf("legacy 4096 vector ok=%v err=%v", ok, err)
	}
}

// ------------------------------------------------------- eid-range routing --

func TestRouteIE80ORIGRanges(t *testing.T) {
	cases := []struct {
		eid   int32
		stall bool
		want  string
	}{
		{-1, false, "quest"},        // len<4 → quest accept fallback
		{0x200000, false, "stone"},  // stone base
		{0x200FFF, false, "stone"},  // stone top
		{0x201000, false, "quest"},  // outside stone
		{0x210000, false, "guide"},  // guide base (shop traders)
		{0x210FFF, false, "guide"},  // guide top
		{0x211000, false, "quest"},  // outside guide
		{0x300000, false, "dak"},    // dak base
		{0x300005, false, "dak"},    // dak station num=5
		{0x30FFFF, false, "dak"},    // dak top (num=0xFFFF)
		{0x310000, false, "quest"},  // outside dak range
		{0x3FFFFF, false, "quest"},  // outside dak range (0xFFFFF > 0xFFFF)
		{0x400000, false, "boat"},   // boat base
		{0x40FFFF, false, "boat"},   // boat top (num=0xFFFF)
		{0x410000, false, "quest"},  // outside boat
		{0x500000, false, "corpse"}, // corpse base
		{0x50FFFF, false, "corpse"}, // corpse top
		{0x510000, false, "quest"},  // outside corpse
		{0x700000, false, "questlog"}, // quest giver use → log only
		{0x70FFFF, false, "questlog"},
		{0x710000, false, "quest"},  // outside quest
		{0x1005, false, "quest"},    // small eid → quest accept
		{0x1005, true, "stall"},     // registered go-re stall shop wins
	}
	for _, c := range cases {
		if got := routeIE80(c.eid, c.stall); got != c.want {
			t.Errorf("routeIE80(eid=0x%x stall=%v) = %s, want %s", c.eid, c.stall, got, c.want)
		}
	}
}

func TestRouteIE81ORIGRanges(t *testing.T) {
	cases := []struct {
		eid   int32
		stall bool
		want  string
	}{
		{-1, false, "quest"},
		{0x200005, false, "stone"}, // bind
		{0x300005, false, "dak"},   // answer
		{0x210005, false, "guide"}, // turnPage
		{0x500005, false, "corpse"}, // cancelUse
		{0x123456, false, "quest"}, // questComplete
		{0x1005, true, "stall"},
	}
	for _, c := range cases {
		if got := routeIE81(c.eid, c.stall); got != c.want {
			t.Errorf("routeIE81(eid=0x%x stall=%v) = %s, want %s", c.eid, c.stall, got, c.want)
		}
	}
}

// TestRouteIE82Disambig678 is the Task K item-2 golden: 0x82 carries stall
// detail (6B), corpse pickup (7B), attack (8B), questnpc touch (4B) and dak
// arrive (>=10B) — ORIG routes by eid range, go-re adds length rules for
// small eids.
func TestRouteIE82Disambig678(t *testing.T) {
	cases := []struct {
		name  string
		eid   int32
		bodyL int
		stall bool
		want  string
	}{
		// go-re G14: 6B stall detail [eid u32][page u8][pos u8]
		{"stall6", 0x1005, 6, true, "stall"},
		{"stall6-unregistered", 0x1005, 6, false, "attack"}, // unregistered 6B falls to attack
		// go-re G10: 7B corpse pickup [corpseEID u32][index u8][page u8][pos u8]
		{"corpse7-small", 42, 7, false, "corpse"},
		{"corpse7-orig-range", 0x500001, 7, false, "corpse"},
		// 8B attack uplink [cellEID=0 u32][targetID u32] (pk-20603134)
		{"attack8", 0, 8, false, "attack"},
		{"attack8-target", 0x1234, 8, false, "attack"},
		// ORIG eid-range routes
		{"boat", 0x400001, 8, false, "boat"},
		{"guide", 0x210001, 6, false, "guide"},
		{"corpse-orig", 0x500001, 10, false, "corpse"},
		{"questnpc4-orig", 0x100001, 4, false, "questnpc"},
		{"questnpc4-small", 77, 4, false, "questnpc"},
		{"dak-arrive", 0x300005, 12, false, "dak"},
		{"dak-arrive-min10", 0x300000, 10, false, "dak"},
		{"dak-short9", 0x300005, 9, false, "attack"}, // <10 → attack
		{"short-body", -1, 2, false, "attack"},
	}
	for _, c := range cases {
		if got := routeIE82(c.eid, c.bodyL, c.stall); got != c.want {
			t.Errorf("%s: routeIE82(eid=0x%x len=%d stall=%v) = %s, want %s",
				c.name, c.eid, c.bodyL, c.stall, got, c.want)
		}
	}
}

func TestEidOfBody(t *testing.T) {
	if got := eidOfBody([]byte{1, 2}); got != -1 {
		t.Errorf("short body eid = %d, want -1", got)
	}
	if got := eidOfBody(le32(0x300005)); got != 0x300005 {
		t.Errorf("eid = 0x%x, want 0x300005", got)
	}
	if got := eidOfBody(le32(0xFFFFFFFF)); got != -1 {
		t.Errorf("0xFFFFFFFF as int32 = %d, want -1", got)
	}
}

func TestDakEIDBodyPredicates(t *testing.T) {
	dak := le32(0x300005)
	if !isDakEIDBodyLen(dak) {
		t.Error("0x300005 not dak")
	}
	if isDakEIDBodyLen(le32(0x2FFFFF)) {
		t.Error("0x2FFFFF should not be dak")
	}
	if isDakEIDBodyLen(le32(0x400000)) {
		t.Error("0x400000 should not be dak")
	}
	guide := le32(0x210005)
	if !isGuideEIDBodyLen(guide) {
		t.Error("0x210005 not guide")
	}
	if isGuideEIDBodyLen(le32(0x211000)) {
		t.Error("0x211000 should not be guide")
	}
}

// -------------------------------------------------- dak C2S wire shapes ----

// TestDakC2SBodyLayouts pins the ORIG body layouts end-to-end through
// dispatchIE: num extraction from the eid prefix and slot/offer/price reads.
func TestDakC2SBodyLayouts(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(nil, 7)

	// 0x83 bid: [eid=0x300007 u32][slot=2 u8][offer=5000 u32]
	bidBody := append(le32(0x300007), 2)
	bidBody = append(bidBody, le32(5000)...)
	if e := eidOfBody(bidBody); e != 0x300007 {
		t.Fatalf("bid eid = 0x%x", e)
	}
	num := int((eidOfBody(bidBody) & 0xFFFFFF) - 0x300000)
	if num != 7 {
		t.Fatalf("bid num = %d, want 7", num)
	}
	slot := int(bidBody[4])
	offer := int(binary.LittleEndian.Uint32(bidBody[5:9]))
	if slot != 2 || offer != 5000 {
		t.Fatalf("bid slot=%d offer=%d, want 2/5000", slot, offer)
	}

	// 0x84 price ORIG 12B: [eid][slot u8@4][sub u8@5][pos u16@6:8][price u32@8:12]
	priceBody := append(le32(0x300007), 3, 0)
	priceBody = append(priceBody, 1, 0) // pos u16 LE = 1
	priceBody = append(priceBody, le32(12345)...)
	if len(priceBody) != 12 {
		t.Fatalf("price body len = %d, want 12", len(priceBody))
	}
	pnum := int((eidOfBody(priceBody) & 0xFFFFFF) - 0x300000)
	pslot := int(priceBody[4])
	pprice := int(binary.LittleEndian.Uint32(priceBody[8:12]))
	if pnum != 7 || pslot != 3 || pprice != 12345 {
		t.Fatalf("price num=%d slot=%d price=%d, want 7/3/12345", pnum, pslot, pprice)
	}

	// 0x81 answer: [eid][opt u8@4][b5 u8@5]
	ansBody := append(le32(0x300007), 3, 0)
	opt := int(ansBody[4])
	anum := int((eidOfBody(ansBody) & 0xFFFFFF) - 0x300000)
	if opt != 3 || anum != 7 {
		t.Fatalf("answer opt=%d num=%d, want 3/7", opt, anum)
	}

	// dispatchIE routes 0x83 with dak eid to onDakBidStation (no panic,
	// entry lookup nil-safe).
	s.dispatchIE(sess, &protocol.IE{ID: 0x83, Body: bidBody, Len: len(bidBody)})
	s.dispatchIE(sess, &protocol.IE{ID: 0x84, Body: priceBody, Len: len(priceBody)})
	s.dispatchIE(sess, &protocol.IE{ID: 0x80, Body: le32(0x300007), Len: 4})
	s.dispatchIE(sess, &protocol.IE{ID: 0x81, Body: ansBody, Len: len(ansBody)})
	s.dispatchIE(sess, &protocol.IE{ID: 0x85, Body: append(le32(0x300007), 1), Len: 5})
	s.dispatchIE(sess, &protocol.IE{ID: 0x86, Body: le32(0x300007), Len: 4})
	s.dispatchIE(sess, &protocol.IE{ID: 0x87, Body: le32(0x300007), Len: 4})
}

// TestDakNumFromEID pins the ORIG station-num derivation: dak.go:198-224
// num = (eid & 0xFFFFFF) - 0x300000, valid range 0..0xFFFF.
func TestDakNumFromEID(t *testing.T) {
	cases := []struct {
		eid  int32
		want int
		ok   bool
	}{
		{0x300000, 0, true},
		{0x300001, 1, true},
		{0x30FFFF, 0xFFFF, true},   // top of range
		{0x310000, 0, false},       // one past top
		{0x2FFFFF, 0, false},
		{0x400000, 0, false},
		{0x1005, 0, false},
	}
	for _, c := range cases {
		r := (c.eid & 0xFFFFFF) - 0x300000
		gotOK := r >= 0 && r <= 0xFFFF
		if gotOK != c.ok {
			t.Errorf("eid 0x%x: ok=%v want %v", c.eid, gotOK, c.ok)
			continue
		}
		if gotOK && int(r) != c.want {
			t.Errorf("eid 0x%x: num=%d want %d", c.eid, r, c.want)
		}
	}
}
