package server

// shopfix golden tests — shop-replay-verify.md §1.2-1.4 (2026-12-27):
// 1) 0x83 ITEM_INFO cwrap 恆 1（即使 mwrap=30，32 幀實測）；
// 2) 購入後發 0x9a 賬目 [playerEID u32][u8 len][GBK]「买下 %s ×%d，花费 %s。」；
// 3) 購入/開窗 cash push varlen mid=0xd8（body 8B 同 BuildCashProp24）。
// 先紅：修前 cwrap=30、無 0x9a、mid 0x58。

import (
	"bytes"
	"encoding/binary"
	"testing"

	"tx2/internal/itemdata"
	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/textenc"
)

// stallParseItemInfo walks ITEM_INFO fields up to (mwrap,cwrap).
// ii = [0x01 presence][packed GBK name][id u16][type][stype][pr u32][rpr u32]
//      [wt u16][lv][mwrap u16][cwrap u16]...
func stallParseItemInfo(ii []byte) (mwrap, cwrap uint16) {
	if ii[0] != 0x01 {
		return 0, 0
	}
	p := 1
	nl := int(ii[p])
	p++
	if nl == 0xff { // stallPackedInt long form
		nl = int(ii[p]) | int(ii[p+1])<<8 | int(ii[p+2])<<16
		p += 3
	}
	p += nl + 2 + 1 + 1 + 4 + 4 + 2 + 1 // name + id + type + stype + pr + rpr + wt + lv
	mwrap = binary.LittleEndian.Uint16(ii[p:])
	cwrap = binary.LittleEndian.Uint16(ii[p+2:])
	return mwrap, cwrap
}

// TestStallDetailCwrapAlwaysOne — golden §1.2: 32/32 幀 cwrap=1，即使 mwrap=30。
// 修前紅：stallDetail 傳 stallPageRows 的 cwrap（=mwrap）→ 編出 cwrap=30。
func TestStallDetailCwrapAlwaysOne(t *testing.T) {
	charlistGoldens(t)
	it, ok := itemdata.Get(4796) // 邪影真言：golden 方玄窗 mwrap=30 符咒族
	if !ok || it.Mwrap != 30 {
		t.Fatalf("itemdata 4796 mwrap=%v ok=%v, want 30", it, ok)
	}
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()
	sh := &stallShop{EID: 0x2100aa, ShopType: 170, Goods: []int{4796}, Buy: map[int]int{4796: 729000}}
	s.stallDetail(sess, sh, []byte{0, 0})
	f := d1ReadFrame(t, ln)
	if f[0] != 0x83 {
		t.Fatalf("mid=0x%02x want 0x83", f[0])
	}
	if len(f) < 9+2 {
		t.Fatalf("frame too short len=%d", len(f))
	}
	ii := f[3+8:] // body = eid u32 + npc u16 + page u8 + pos u8
	mw, cw := stallParseItemInfo(ii)
	if mw != 30 {
		t.Fatalf("mwrap=%d want 30 (parse error?)", mw)
	}
	if cw != 1 {
		t.Fatalf("cwrap=%d want 1 — golden §1.2: 0x83 cwrap 恆 1 即使 mwrap=30", cw)
	}
}

// TestStallSellLedger9aAndCashD8 — golden §1.3/§1.4（shop-bag-insert-verify.md
// §1.4 + orig-resinsert-bb-evidence.md §1.2）：購入後依序 0xBB res_insert
// → 0x9a 賬目 → cash push mid=0xd8（木弓 250 → 2银50铜）。
// 修前紅：購入路徑發 0xAE、且 d8 在 9a 之前。
func TestStallSellLedger9aAndCashD8(t *testing.T) {
	charlistGoldens(t)
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()
	e := &aoiEntry{Name: "L2Buy", Sess: sess, EID: 2, WireEID: 2, Cash: 100000000}
	sh := &stallShop{EID: 0x210087, ShopType: 135, Goods: []int{1104}, Buy: map[int]int{1104: 250}} // 木弓 pr=250
	s.stallSellToPlayer(sess, e, sh, []byte{0, 0, 1, 0, 0, 0, 0, 0}, 2)

	fBB := d1ReadFrame(t, ln)
	if fBB[0] != 0xBB {
		t.Fatalf("frame1 mid=0x%02x want 0xBB — golden §1.4: 購入背包寫入走 0xBB res_insert", fBB[0])
	}
	f9a := d1ReadFrame(t, ln)
	if f9a[0] != 0x9a {
		t.Fatalf("frame2 mid=0x%02x want 0x9a — golden §1.3: 購入賬目幀（BB 之後、d8 之前）", f9a[0])
	}
	want, err := textenc.EncodeGBK("买下 木弓 ×1，花费 2银50铜。")
	if err != nil {
		t.Fatalf("gbk: %v", err)
	}
	body := f9a[3:]
	if n := int(f9a[1])<<8 | int(f9a[2]); n != len(body) {
		t.Fatalf("lenBE16=%d want %d", n, len(body))
	}
	if binary.LittleEndian.Uint32(body[0:4]) != 2 {
		t.Fatalf("playerEID=%d want 2", binary.LittleEndian.Uint32(body[0:4]))
	}
	if int(body[4]) != len(want) || !bytes.Equal(body[5:], want) {
		t.Fatalf("ledger text=%q want GBK(%x)", body[5:], want)
	}
	fCash := d1ReadFrame(t, ln)
	if fCash[0] != 0xd8 {
		t.Fatalf("frame3 mid=0x%02x want 0xd8 — golden §1.4: 購入 cash push 走 0xd8（墊在 9a 之後）", fCash[0])
	}
	wantCash := make([]byte, 8)
	binary.LittleEndian.PutUint32(wantCash[0:4], 2)             // playerEID
	binary.LittleEndian.PutUint32(wantCash[4:8], 100000000-250) // golden 135 窗差值 250
	if !bytes.Equal(fCash[3:], wantCash) {
		t.Fatalf("cash body=%x want %x", fCash[3:], wantCash)
	}
}

// TestStallPriceTextGoldenSamples — 金=10000/银=100/铜=1，零單位省略
//（golden 25 樣本：250→2银50铜、729000→72金90银、10000000→1000金）。
func TestStallPriceTextGoldenSamples(t *testing.T) {
	cases := []struct {
		in   int
		want string
	}{
		{250, "2银50铜"},
		{729000, "72金90银"},
		{10000000, "1000金"},
		{1000, "10银"},
		{10000, "1金"},
		{1, "1铜"},
		{10001, "1金1铜"}, // 中間單位為零時省略
		{0, "0铜"},        // 零金額邊界：全零單位不留空串
	}
	for _, c := range cases {
		if got := stallPriceText(c.in); got != c.want {
			t.Fatalf("stallPriceText(%d)=%q want %q", c.in, got, c.want)
		}
	}
}

// TestStallSellD5SameKeyDifferentDestPos — shop-d5-uplink-verify.md 胡洞兩幀
// t=1039.141/1039.384 args=(0,6,1,0,02) vs (0,6,1,0,03)：同 (page,pos,count) 隔
// destPos 不同 → att 不同，ORIG 兩筆全額處理（0xd8 各扣＋兩筆 0x9a 賬目）。
// 修前紅：att=factAttemptID(sess,item,page,pos,count) 不含 destPos →
// 第二筆誤判 duplicate_attempt 拒收、只扣一次。
func TestStallSellD5SameKeyDifferentDestPos(t *testing.T) {
	charlistGoldens(t)
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()
	e := &aoiEntry{Name: "D5Buy", Sess: sess, EID: 2, WireEID: 2, Cash: 100000000}
	sh := &stallShop{EID: 0x210087, ShopType: 135,
		Goods: []int{0, 0, 0, 0, 0, 0, 1104}, Buy: map[int]int{1104: 250}} // pos=6 → 木弓
	s.stallSellToPlayer(sess, e, sh, []byte{0, 6, 1, 0, 2}, 2)
	s.stallSellToPlayer(sess, e, sh, []byte{0, 6, 1, 0, 3}, 2)
	if e.Cash != 100000000-2*250 {
		t.Fatalf("cash=%d want %d — D5 golden: 同鍵不同 destPos 兩筆都要扣款", e.Cash, 100000000-2*250)
	}
	for i := 0; i < 6; i++ {
		f := d1ReadFrame(t, ln)
		want := []byte{0xBB, 0x9a, 0xd8}[i%3]
		if f[0] != want {
			t.Fatalf("frame%d mid=0x%02x want 0x%02x — 第二筆也要 BB/9a/d8 全額處理", i, f[0], want)
		}
	}
}

// TestStallSellD5IdenticalResendStillDeduped — 報告 §四：位元組完全相同重送在
// 本 capture 無樣本（NOT_RUN，無 golden 正例）。D5 修後保留推斷行為：同鍵
//（含 destPos）重送仍 duplicate_attempt 拒收、不重複扣款（inferred，
// 決定性：只比 att，不看時間窗）。
func TestStallSellD5IdenticalResendStillDeduped(t *testing.T) {
	charlistGoldens(t)
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()
	e := &aoiEntry{Name: "D5Dup", Sess: sess, EID: 2, WireEID: 2, Cash: 100000000}
	sh := &stallShop{EID: 0x210087, ShopType: 135, Goods: []int{1104}, Buy: map[int]int{1104: 250}}
	args := []byte{0, 0, 1, 0, 0}
	s.stallSellToPlayer(sess, e, sh, args, 2)
	s.stallSellToPlayer(sess, e, sh, args, 2) // 位元組完全相同重送
	if e.Cash != 100000000-250 {
		t.Fatalf("cash=%d want %d — 完全相同重送仍應去重拒收（inferred，無 golden 正例）", e.Cash, 100000000-250)
	}
	for i := 0; i < 3; i++ {
		f := d1ReadFrame(t, ln)
		if want := []byte{0xBB, 0x9a, 0xd8}[i]; f[0] != want {
			t.Fatalf("frame%d mid=0x%02x want 0x%02x — 拒收不應產生第二組下行", i, f[0], want)
		}
	}
}
