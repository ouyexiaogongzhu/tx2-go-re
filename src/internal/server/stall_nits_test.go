package server

// stall nits tests（2026-12-27，stall nits 票）：只加斷言，不改產品碼。
// a) 賣出（c2s 0x83 → stallBuyFromPlayer）count==0→1；b) args 長度閘
//（len<3 拒、len>11=payload 16>15 拒）＋寬 5..9 現碼實際行為（uint32 回繞，
// server_stall.go 既有註解 auditsell nits#3，不猜改）；c) 寬 3 形
//（args len 5，len-6=3）。clamp 上限已由 stall_sellfix_test.go
// TestStallBuyFromPlayerRemoveBCAndClamp 覆蓋（count 5>疊量 1→clamp 1）。

import (
	"testing"

	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/store"
)

// TestStallBuyFromPlayerCountZeroToOne — count bytes {00,00}=0 → 現碼 count=1：
// 賣 1 件 ×250，疊量 5 餘 4，餘量路徑 0xBB + 0xD8。
func TestStallBuyFromPlayerCountZeroToOne(t *testing.T) {
	charlistGoldens(t)
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()
	e := &aoiEntry{Name: "StallNitsC0", Sess: sess, EID: 2, WireEID: 2, Cash: 1000,
		Inventory: []store.InvSlot{{Page: 0, Pos: 3, ID: 1104, Count: 5}}}
	sh := &stallShop{EID: 0x210087, ShopType: 135, Goods: []int{1104},
		Sell: map[int]int{1104: 250}, LastSold: map[uint32]stallLastSold{}}
	s.stallBuyFromPlayer(sess, e, sh, []byte{0, 3, 0x00, 0x00}, 2)
	if e.Cash != 1250 {
		t.Fatalf("cash=%d want 1250 — count==0→1（1 件×250，非 0 件）", e.Cash)
	}
	if len(e.Inventory) != 1 || e.Inventory[0].Count != 4 {
		t.Fatalf("inventory=%+v want 餘 4（count==0→1，非 0 或全清）", e.Inventory)
	}
	if f := d1ReadFrame(t, ln); f[0] != 0xBB {
		t.Fatalf("frame1 mid=0x%02x want 0xBB", f[0])
	}
	if f := d1ReadFrame(t, ln); f[0] != 0xd8 {
		t.Fatalf("frame2 mid=0x%02x want 0xd8", f[0])
	}
}

// TestStallBuyFromPlayerArgsLenGate — 長度閘（shop-sell-evidence.md §1.5
// :124-125）：args len 2（payload 6<7）與 len 12（payload 16>15）皆拒收：
// 無幀、cash/背包原樣。
func TestStallBuyFromPlayerArgsLenGate(t *testing.T) {
	charlistGoldens(t)
	cases := [][]byte{
		{0, 3},                               // len 2 <3 拒
		{0, 3, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0}, // len 12 >11 拒（payload 16>15）
	}
	for i, args := range cases {
		s := New(nil, nil)
		sess := session.New(&logg.Logger{}, 1)
		ln := d1UDPCapture(t, s, sess)
		e := &aoiEntry{Name: "StallNitsGate", Sess: sess, EID: 2, WireEID: 2, Cash: 1000,
			Inventory: []store.InvSlot{{Page: 0, Pos: 3, ID: 1104, Count: 5}}}
		sh := &stallShop{EID: 0x210087, ShopType: 135, Goods: []int{1104},
			Sell: map[int]int{1104: 250}, LastSold: map[uint32]stallLastSold{}}
		s.stallBuyFromPlayer(sess, e, sh, args, 2)
		if e.Cash != 1000 || len(e.Inventory) != 1 || e.Inventory[0].Count != 5 {
			t.Fatalf("case %d len=%d: cash=%d inv=%+v want 原樣（閘外拒收，無幀無變動）",
				i, len(args), e.Cash, e.Inventory)
		}
		ln.Close()
	}
}

// TestStallBuyFromPlayerWide5to9Actual — 寬 5..9（args len 7..11）現碼實際行為：
// 寬 5 {01,00,00,00,01} LE=0x100000001>2^32 → uint32 回繞 count=1（ORIG 64-bit
// %rax 累進為 4294967297→clamp 疊量；分歧為 server_stall.go 既有註解
// auditsell nits#3，本票不猜改）；寬 9 邊界 {07,00×8}=7 正常解。
func TestStallBuyFromPlayerWide5to9Actual(t *testing.T) {
	charlistGoldens(t)
	cases := []struct {
		name     string
		args     []byte
		wantCash int // price 1 ⇒ cash=count
		wantLeft int
	}{
		{"width5-wrap", []byte{0, 0, 0x01, 0x00, 0x00, 0x00, 0x01}, 1, 999},
		{"width9-boundary", []byte{0, 0, 0x07, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00}, 7, 993},
	}
	for _, c := range cases {
		s := New(nil, nil)
		sess := session.New(&logg.Logger{}, 1)
		ln := d1UDPCapture(t, s, sess)
		e := &aoiEntry{Name: "StallNitsWide", Sess: sess, EID: 2, WireEID: 2, Cash: 0,
			Inventory: []store.InvSlot{{Page: 0, Pos: 0, ID: 1104, Count: 1000}}}
		sh := &stallShop{EID: 0x210087, ShopType: 135, Goods: []int{1104},
			Sell: map[int]int{1104: 1}, LastSold: map[uint32]stallLastSold{}}
		s.stallBuyFromPlayer(sess, e, sh, c.args, 2)
		if e.Cash != c.wantCash {
			t.Fatalf("%s args_len=%d: cash=%d want %d — 現碼 uint32 實際行為", c.name, len(c.args), e.Cash, c.wantCash)
		}
		if e.Inventory[0].Count != c.wantLeft {
			t.Fatalf("%s: left=%d want %d", c.name, e.Inventory[0].Count, c.wantLeft)
		}
		ln.Close()
	}
}

// TestStallBuyFromPlayerWidth3Form — 寬 3 形（args len 5，len-6=3）：
// {07,00,00} LE=7 → cash 7（price 1），餘 993。
func TestStallBuyFromPlayerWidth3Form(t *testing.T) {
	charlistGoldens(t)
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()
	e := &aoiEntry{Name: "StallNitsW3", Sess: sess, EID: 2, WireEID: 2, Cash: 0,
		Inventory: []store.InvSlot{{Page: 0, Pos: 0, ID: 1104, Count: 1000}}}
	sh := &stallShop{EID: 0x210087, ShopType: 135, Goods: []int{1104},
		Sell: map[int]int{1104: 1}, LastSold: map[uint32]stallLastSold{}}
	s.stallBuyFromPlayer(sess, e, sh, []byte{0, 0, 0x07, 0x00, 0x00}, 2)
	if e.Cash != 7 {
		t.Fatalf("cash=%d want 7 — 寬 3 形 LE(args[2:])=7", e.Cash)
	}
	if e.Inventory[0].Count != 993 {
		t.Fatalf("left=%d want 993", e.Inventory[0].Count)
	}
}
