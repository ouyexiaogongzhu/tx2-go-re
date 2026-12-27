package server

// sellfix tests — shop-sell-evidence.md §1.4/§1.5/§4（2026-12-27，auditsell FAIL 返工版）：
// 賣出（c2s 0x83 → stallBuyFromPlayer）下行 mid 對齊 ORIG builders
// 0xBC（res_remove）/ 0xBB（res_insert）/ 0xD8（cash）；count 解碼 ORIG
// 連續寬 LE（decomp onGuideBuy :141-143 遞減迴圈＋objdump afc771-afc788；
// 寬=len-6 ⇒ args 去 eid 後 = LE(args[2:])）；cash 方向 +=。
// 修前紅（BE 誤解）：反例 wire {01,00} 解 256 而非 1。
// golden 全 session 賣出 0 幀 ⇒ 賣出幀序無 golden 對窗（ORIG decomp 單源）。

import (
	"bytes"
	"encoding/binary"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/store"
)

// TestStallBuyFromPlayerResInsertBBCashD8LECount — 餘量路徑：賣 1 件留 1 件 →
// 0xBB res_insert → 0xD8 cash。count bytes {01,00}：ORIG LE 解 1（反例：
// BE 誤解 256 → clamp 疊量 2 → cash 1500、清格發 0xBC，三處全紅）。
// cash 加錢方向 += 250。
func TestStallBuyFromPlayerResInsertBBCashD8LECount(t *testing.T) {
	charlistGoldens(t)
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()
	e := &aoiEntry{Name: "SellFixLE", Sess: sess, EID: 2, WireEID: 2, Cash: 1000,
		Inventory: []store.InvSlot{{Page: 0, Pos: 3, ID: 1104, Count: 2}}}
	sh := &stallShop{EID: 0x210087, ShopType: 135, Goods: []int{1104},
		Sell: map[int]int{1104: 250}, LastSold: map[uint32]stallLastSold{}}
	// ORIG payload [eid u32][page][pos][count 連續寬 LE 寬=len-6]；args 去 eid：
	// page=0 pos=3 count=LE{01,00}=1（decomp :141-143 遞減迴圈＝LSB 在前）
	s.stallBuyFromPlayer(sess, e, sh, []byte{0, 3, 0x01, 0x00}, 2)

	if e.Cash != 1250 {
		t.Fatalf("cash=%d want 1250 — ORIG count 連續寬 LE（{01,00}=1 件×250，加錢方向 +=）；BE 誤解 256→clamp 2→1500", e.Cash)
	}
	if len(e.Inventory) != 1 || e.Inventory[0].Count != 1 {
		t.Fatalf("inventory=%+v want 餘 1 格 1 件（LE count=1，非清格）", e.Inventory)
	}
	f1 := d1ReadFrame(t, ln)
	if f1[0] != 0xBB {
		t.Fatalf("frame1 mid=0x%02x want 0xBB — ORIG BuildResInsert=0xBB（shop-sell-evidence.md §1.4；修前 0xAE）", f1[0])
	}
	f2 := d1ReadFrame(t, ln)
	if f2[0] != 0xd8 {
		t.Fatalf("frame2 mid=0x%02x want 0xd8 — ORIG BuildCashPropUpdate=0xD8（§1.4；修前 0x58）", f2[0])
	}
	want := make([]byte, 8)
	binary.LittleEndian.PutUint32(want[0:4], 2)
	binary.LittleEndian.PutUint32(want[4:8], 1250)
	if !bytes.Equal(f2[3:], want) {
		t.Fatalf("cash body=% x want % x", f2[3:], want)
	}
}

// TestStallBuyFromPlayerCountWidthLE — 寬度覆蓋（寬=len-6）：args 3/4/6 形
//（寬 1/2/4）連續寬 LE 皆解同一 count=7（price=1 ⇒ cash=7）。BE 誤解時
// 寬 2 解 0x0700=1792、寬 4 解 0x00070000，clamp 疊量 1000 後 cash≠7（紅）。
func TestStallBuyFromPlayerCountWidthLE(t *testing.T) {
	charlistGoldens(t)
	cases := [][]byte{
		{0, 0, 0x07},
		{0, 0, 0x07, 0x00},
		{0, 0, 0x07, 0x00, 0x00, 0x00},
	}
	for i, args := range cases {
		s := New(nil, nil)
		sess := session.New(&logg.Logger{}, 1)
		ln := d1UDPCapture(t, s, sess)
		e := &aoiEntry{Name: "SellFixWidth", Sess: sess, EID: 2, WireEID: 2, Cash: 0,
			Inventory: []store.InvSlot{{Page: 0, Pos: 0, ID: 1104, Count: 1000}}}
		sh := &stallShop{EID: 0x210087, ShopType: 135, Goods: []int{1104},
			Sell: map[int]int{1104: 1}, LastSold: map[uint32]stallLastSold{}}
		s.stallBuyFromPlayer(sess, e, sh, args, 2)
		if e.Cash != 7 {
			t.Fatalf("case %d args_len=%d: cash=%d want 7 — 連續寬 LE（寬=len-6）count=7", i, len(args), e.Cash)
		}
		if len(e.Inventory) != 1 || e.Inventory[0].Count != 993 {
			t.Fatalf("case %d: count=%d want 993（1000-7，無 clamp）", i, e.Inventory[0].Count)
		}
		f1 := d1ReadFrame(t, ln) // 餘量路徑 0xBB
		if f1[0] != 0xBB {
			t.Fatalf("case %d: frame1 mid=0x%02x want 0xBB", i, f1[0])
		}
		f2 := d1ReadFrame(t, ln) // 0xD8 cash
		if f2[0] != 0xd8 {
			t.Fatalf("case %d: frame2 mid=0x%02x want 0xd8", i, f2[0])
		}
		ln.Close()
	}
}

// TestStallBuyFromPlayerRemoveBCAndClamp — 清格路徑：count={05}=5 > 疊量 1 →
// clamp 1（ORIG onGuideBuy §1.5 :199-201，decomp 實際行）→ 0xBC res_remove（ORIG
// BuildResRemove__810200.c → func_803a60(0xffffffbc)；golden 0xBC×23 帶體 7B
// [eid u32][kind][page][pos]，§1.3/§1.4；修前 0xAF）→ 0xD8 cash。
func TestStallBuyFromPlayerRemoveBCAndClamp(t *testing.T) {
	charlistGoldens(t)
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()
	e := &aoiEntry{Name: "SellFixBC", Sess: sess, EID: 2, WireEID: 2, Cash: 1000,
		Inventory: []store.InvSlot{{Page: 0, Pos: 3, ID: 1104, Count: 1}}}
	sh := &stallShop{EID: 0x210087, ShopType: 135, Goods: []int{1104},
		Sell: map[int]int{1104: 250}, LastSold: map[uint32]stallLastSold{}}
	s.stallBuyFromPlayer(sess, e, sh, []byte{0, 3, 0x05}, 2)

	if e.Cash != 1250 {
		t.Fatalf("cash=%d want 1250 — clamp 到疊量 1：1 件×250", e.Cash)
	}
	if len(e.Inventory) != 0 {
		t.Fatalf("inventory=%+v want 清格", e.Inventory)
	}
	f1 := d1ReadFrame(t, ln)
	if f1[0] != 0xBC {
		t.Fatalf("frame1 mid=0x%02x want 0xBC — ORIG BuildResRemove=0xBC（shop-sell-evidence.md §1.4；修前 0xAF）", f1[0])
	}
	if n := int(f1[1])<<8 | int(f1[2]); n != 7 {
		t.Fatalf("lenBE16=%d want 7 — golden 0xBC 帶體 7B [eid u32][kind][page][pos]（§1.3）", n)
	}
	if !bytes.Equal(f1[3:10], []byte{2, 0, 0, 0, 0, 0, 3}) { // f1 len=10，勿切進 underlying buffer 殘值
		t.Fatalf("body=% x want eid=2 kind=0 page=0 pos=3", f1[3:11])
	}
	f2 := d1ReadFrame(t, ln)
	if f2[0] != 0xd8 {
		t.Fatalf("frame2 mid=0x%02x want 0xd8 — ORIG BuildCashPropUpdate=0xD8（§1.4；修前 0x58）", f2[0])
	}
}
