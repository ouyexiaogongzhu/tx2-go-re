package server

// equip_bcbd_test.go — fix/equip-bcbd：live 換裝路徑（onExchangeInvEqu）補
// bc/bb(kind=2)/bd 三行，對齊 ORIG 碼序與 golden 7 窗。
// 證據：reports/obs-v3.2/equip-state-0x99-evidence.md §1.5/§1.6（burst 碼序
// bc,bb,bd,d6,c3,c4,e5,e6,e4,cb,cc,da,e9,c7；win4/7 無 bc+d6、win5 雙 bb 為
// inferred 條件分支）＋ equip-resinsert-bb-verify.md §1.2（kind=2 與 kind=0
// 同形、page=0、pos=裝備槽）。bc/bb/bd 幀 body 由 frames.json 7 窗逐位元組
// 抽取（sha256 d8c16d73…），非推測：
//   bc  body = eid + [0][page][pos]（win1/2/3/6：000000/000001/000002/000005
//       — 被清空的背包格；sendEquipRemove 反編譯 0x9e1da0 byte0=2 與 golden
//       4/4 窗矛盾，低信心 store 序不可靠，以 golden 為準）
//   bb  body = eid + ITEM_INFO（kind=2 presence=1 name id type stype pr rpr
//       wt lv mwrap cwrap other str2 page=0 pos=槽 pad30）
//   bd  body = eid + [06][slot][mdur u16][mdur u16][rpr u32]（6/6 窗；
//       前導 06 與雙 u16 未直讀 ORIG（g_1725606 間接），形取自 golden；
//       mdur/rpr 對上 itemdata：弓130/62 鞋210/1035 冠210/1552 袍220/2712
//       劍260/6412）
// 已知資料差（非線形差）：golden bow pr=10（ORIG 服務端庫），go-re itemdata
// （客戶端 item_data.o）pr=250 → 弓的 bb pr 欄不等（win5 bb kind=0 測試按此
// 豁免 [10:14]；其餘四件 pr 全等）。
// 未覆蓋（inferred，fix-log 明列）：win4/7 重複穿戴（無 bc 無 d6）、win5
// bc 缺席（雙 bb 而無清格行）、d6 條件發送。

import (
	"bytes"
	"encoding/binary"
	"testing"

	"tx2/internal/itemdata"
	"tx2/internal/store"
)

// burstMids 傳回擷取 datagrams 內 9c01 method 幀的 mid 序列（去重不去——
// golden win5 雙 bb，順序即斷言標的）。
func burstMids(t *testing.T, frames [][]byte) []byte {
	t.Helper()
	var mids []byte
	for _, f := range frames {
		if len(f) < 9 || f[0] != 0x9c || f[1] != 0x01 {
			continue
		}
		bl := int(binary.BigEndian.Uint16(f[7:9]))
		if 9+bl > len(f) {
			t.Fatalf("truncated frame mid=%#x: %x", f[6], f)
		}
		mids = append(mids, f[6])
	}
	return mids
}

// burstBody 傳回第 nth 個 mid 幀的 body（含前導 eid u32）。
func burstBody(t *testing.T, frames [][]byte, mid byte, nth int) []byte {
	t.Helper()
	n := 0
	for _, f := range frames {
		if len(f) < 9 || f[0] != 0x9c || f[1] != 0x01 || f[6] != mid {
			continue
		}
		bl := int(binary.BigEndian.Uint16(f[7:9]))
		if nth == n {
			return f[9 : 9+bl]
		}
		n++
	}
	t.Fatalf("mid %#x #%d not found", mid, nth)
	return nil
}

var goldenBurst14 = []byte{0xbc, 0xbb, 0xbd, 0xd6, 0xc3, 0xc4, 0xe5, 0xe6, 0xe4, 0xcb, 0xcc, 0xda, 0xe9, 0xc7}

// win2（t=1073.506）逐位元組：伏魔履 2144 自背包 (0,1) 上 part3。
func TestExchangeInvEquBcbdWin2ShoesBytes(t *testing.T) {
	t.Setenv("TW2_ROOT", "../../..")
	itemdata.Reload()
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	e := d20WorldEntry(s, sess)
	e.Equipment = nil
	e.Inventory = []store.InvSlot{{Page: 0, Pos: 1, ID: 2144, Count: 1}} // 伏魔履

	// golden 窗形 body：4B 前導 0 + (page,pos,part)=(0,1,3)
	s.onExchangeInvEqu(sess, []byte{0, 0, 0, 0, 0, 1, 3})

	frames := key0Capture(t, rx)
	if got := burstMids(t, frames); !bytes.Equal(got, goldenBurst14) {
		t.Fatalf("burst mids=% x want golden 14-row order bc,bb,bd,d6,c3,c4,e5,e6,e4,cb,cc,da,e9,c7", got)
	}
	// bc：eid + [0][page][pos]（golden win2 `000001`）
	bc := burstBody(t, frames, 0xbc, 0)
	if !bytes.Equal(bc[4:], []byte{0, 0, 1}) {
		t.Fatalf("bc body=% x want eid+[00 00 01] (golden win2 清背包格 (0,1))", bc)
	}
	// bb kind=2：golden win2 全 body（真位元組，含 page=0 pos=3 pad30）
	wantBB := append([]byte{2, 0, 0, 0}, mustHexB(t,
		"020106b7fcc4a7c2c4600802042c1000000b0400000f00460100010000000000000003000000000000000000000000000000000000000000000000000000000000")...)
	if bb := burstBody(t, frames, 0xbb, 0); !bytes.Equal(bb, wantBB) {
		t.Fatalf("bb body=% x want golden win2 kind=2 伏魔履 pos3", bb)
	}
	// bd：eid + [06][slot][mdur][mdur][rpr]（golden win2 `0603d200d2000b040000`）
	wantBD := append([]byte{2, 0, 0, 0}, mustHexB(t, "0603d200d2000b040000")...)
	if bd := burstBody(t, frames, 0xbd, 0); !bytes.Equal(bd, wantBD) {
		t.Fatalf("bd body=% x want eid+0603d200d2000b040000 (golden win2)", bd)
	}
}

// win1（t=466.038）真 golden body (5,3,1)：行集順序逐 mid 一致（本票驗收
// 標的）。清格/落槽位址採 body 直讀模型（bc=[0][5][3]），與 golden 位元組
// [0][0][0] 的 ORIG 自掃描語義不同——該語義屬缺證（evidence §2/§3），只斷
// mid 序列不斷此三行 body。
func TestExchangeInvEquBcbdWin1GoldenBodySequence(t *testing.T) {
	t.Setenv("TW2_ROOT", "../../..")
	itemdata.Reload()
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	e := d20WorldEntry(s, sess)
	e.Equipment = nil
	e.Inventory = []store.InvSlot{{Page: 5, Pos: 3, ID: 1104, Count: 1}} // 木弓在 (5,3)

	// golden 7 窗共同真 body：4B 前導 0 + (page,pos,part)=(5,3,1)
	s.onExchangeInvEqu(sess, []byte{0, 0, 0, 0, 5, 3, 1})

	if got := burstMids(t, key0Capture(t, rx)); !bytes.Equal(got, goldenBurst14) {
		t.Fatalf("burst mids=% x want golden win1 14-row order", got)
	}
}

// 卸下（equ→inv，格空）：模型行 = 只發 bb kind=0（背包格插入），無 bc、無
// bd、無 kind=2。golden 無純卸下窗（win5 為混合形且分支 inferred）——本測
// 蓋 diff 模型行為，非 golden 逐位元組（fix-log 明列）。
func TestExchangeInvEquBcbdUnequipCellInsert(t *testing.T) {
	t.Setenv("TW2_ROOT", "../../..")
	itemdata.Reload()
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	e := d20WorldEntry(s, sess)
	e.Equipment = []store.EquipSlot{{Part: 5, ID: 1104, Count: 1}} // 木弓@part5
	e.Inventory = nil

	s.onExchangeInvEqu(sess, []byte{0, 0, 0, 0, 0, 0, 5})

	frames := key0Capture(t, rx)
	mids := burstMids(t, frames)
	if len(mids) == 0 || mids[0] != 0xbb {
		t.Fatalf("first mid=% x want 0xbb (kind=0 cell insert first, ORIG syncInvCell row)", mids)
	}
	for _, m := range mids[1:] {
		if m == 0xbc || m == 0xbd {
			t.Fatalf("pure unequip must not emit bc/bd, mids=% x", mids)
		}
	}
	if bytes.Contains(mids[1:], []byte{0xbb}) {
		t.Fatalf("pure unequip must emit exactly one bb, mids=% x", mids)
	}
	bb := burstBody(t, frames, 0xbb, 0)
	if bb[4] != 0x00 || bb[5] != 0x01 { // kind=0, presence=1
		t.Fatalf("bb kind=%#x presence=%#x want kind=0 (背包格插入)", bb[4], bb[5])
	}
	if bb[len(bb)-32] != 0 || bb[len(bb)-31] != 0 { // page,pos（pad30 前）
		t.Fatalf("bb page/pos=% x want (0,0)", bb[len(bb)-32:len(bb)-30])
	}
}

func mustHexB(t *testing.T, s string) []byte {
	t.Helper()
	b, err := hexDecodeString(s)
	if err != nil {
		t.Fatalf("bad hex: %v", err)
	}
	return b
}
