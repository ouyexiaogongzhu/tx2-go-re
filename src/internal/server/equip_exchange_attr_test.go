package server

// equip_exchange_attr_test.go — R1 修復（fix/equip-derived-orig 追加）：
// 換裝 live 入口 onExchangeInvEqu（dispatchIE case 0x99，ORIG 0x9e2560）必須
// 事件驅動地發 own-attr 行集。golden-1222 逐幀証據（frames.json sha256
// d8c16d73686a41b9…，idx 8768/55248/55304/55361/55427/55485/55542）：
// 每個上游 IE 0x99（body [u32 0][u16BE inv 槽][u8 op]）後 ~3-9ms，ORIG 以
// chanMethodFrame 形推 bc,bb,bd,d6,c3,c4,e5,e6,e4,cb,cc,da,e9,c7（無 cd、
// 無 0x8c）。本票接線發 attr 家族行 d6,c3,c4,e5,e6,e4,cb,cc,da,e9；
// bc/bb/bd（道具卡，需 0xBB builder）不在本票範圍；c7 已由 ea5467f 補發。
// 測試跑真實 live 入口（handler → sendOwnAttrRows → rawSend 回環），
// 錨點取 golden 實測：idx 45722（t=947.81 帶木弓）cb=[26,28,35,32,32,40]
// cc=[50,38,6]；t=1076.081 五件 cb=[101,131,131,159,204,214]；
// 2144 單件 cc1=78（Δ+7 未証不補，§3.2）；空 Equipment 裸公式。

import (
	"encoding/binary"
	"math"
	"testing"

	"tx2/internal/itemdata"
	"tx2/internal/store"
)

// decodeMethodFrames pulls [9c01][key][msgID][lenBE16][body] frames out of
// the captured datagrams (chanMethodFrame shape, golden equip-burst form).
func decodeMethodFrames(t *testing.T, frames [][]byte) map[byte][]byte {
	t.Helper()
	out := map[byte][]byte{}
	for _, f := range frames {
		if len(f) < 9 || f[0] != 0x9c || f[1] != 0x01 {
			continue
		}
		msgID := f[6]
		bl := int(binary.BigEndian.Uint16(f[7:9]))
		if 9+bl > len(f) {
			t.Fatalf("truncated method frame msgID=%#x len=%d: %x", msgID, bl, f)
		}
		if _, dup := out[msgID]; dup {
			t.Fatalf("op %#x sent twice in one burst (golden: exactly once)", msgID)
		}
		out[msgID] = f[9 : 9+bl]
	}
	return out
}

func attrRowVals(t *testing.T, rows map[byte][]byte, op byte, wantN int) []int {
	t.Helper()
	body, ok := rows[op]
	if !ok {
		t.Fatalf("op %#x missing from burst (got %d ops)", op, len(rows))
	}
	if len(body) < 8 {
		t.Fatalf("op %#x body too short: %x", op, body)
	}
	eid := binary.LittleEndian.Uint32(body[0:4])
	if eid != 2 {
		t.Fatalf("op %#x eid=%d want 2 (WireEID)", op, eid)
	}
	n := int(binary.LittleEndian.Uint32(body[4:8]))
	if n != wantN {
		t.Fatalf("op %#x count=%d want %d body=%x", op, n, wantN, body)
	}
	vals := make([]int, 0, n)
	for i := 0; i < n; i++ {
		off := 8 + 2*i
		if off+2 > len(body) {
			t.Fatalf("op %#x body len %d too short for %d u16", op, len(body), n)
		}
		vals = append(vals, int(binary.LittleEndian.Uint16(body[off:off+2])))
	}
	return vals
}

type sessionT = struct{}

func TestExchangeInvEquPushesBowAttrRows(t *testing.T) {
	t.Setenv("TW2_ROOT", "../../..") // itemdata 表；init 時無 env，須 Reload
	itemdata.Reload()
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	e := d20WorldEntry(s, sess)
	e.Level = 70
	e.School = 5
	// R3（equip-state-0x99-evidence §1.2）：body 尾 3B=(page,pos,part)。弓在背包
	// (0,0)，body (0,0,5) → 穿上 part5：互換後 Equipment=[弓@5] 對上 golden
	// idx 45722 cb 錨。
	e.Equipment = nil
	e.Inventory = []store.InvSlot{{Page: 0, Pos: 0, ID: 1104, Count: 1}} // 木弓

	// golden t=466.038 IE 0x99 body：4B 前導 0 + (page,pos,part)=(0,0,5)
	s.onExchangeInvEqu(sess, []byte{0, 0, 0, 0, 0, 0, 5})

	rows := decodeMethodFrames(t, key0Capture(t, rx))
	// golden 行集（attr 家族）：d6,c3,c4,e5,e6,e4,cb,cc,da,e9（bc/bb/bd 本票外；c7 已由 ea5467f 補發，另見 SwapEquipPersistC7）
	for _, op := range []byte{0xd6, 0xc3, 0xc4, 0xe5, 0xe6, 0xe4, 0xcb, 0xcc, 0xda, 0xe9} {
		if _, ok := rows[op]; !ok {
			t.Fatalf("op %#x missing from equip burst", op)
		}
	}
	if _, ok := rows[0xcd]; ok {
		t.Fatal("cd must not ride the equip burst (audit: 0xcd 0 幀 on eid=2 9c01 流)")
	}
	// golden idx 45722（t=947.81 帶弓 lv70 school5）
	if got := attrRowVals(t, rows, 0xcb, 6); !eqInts(got, []int{26, 28, 35, 32, 32, 40}) {
		t.Fatalf("cb=%v want [26 28 35 32 32 40] (golden idx 45722 帶木弓)", got)
	}
	if got := attrRowVals(t, rows, 0xcc, 3); !eqInts(got, []int{50, 38, 6}) {
		t.Fatalf("cc=%v want [50 38 6]", got)
	}
	// 互換生效：弓 (0,0) → part5（前/後值不同）
	if len(e.Equipment) != 1 || e.Equipment[0].Part != 5 || e.Equipment[0].ID != 1104 {
		t.Fatalf("equipment after swap=%+v want bow@part5", e.Equipment)
	}
	if len(e.Inventory) != 0 {
		t.Fatalf("inventory after swap=%+v want (0,0) emptied", e.Inventory)
	}
	// c7：golden win1-4 尾幀 float32 30.0（木弓 itemdata range=30）
	c7, ok := rows[0xc7]
	if !ok || len(c7) != 8 {
		t.Fatalf("c7 missing/short in burst: %v", c7)
	}
	if rng := math.Float32frombits(binary.LittleEndian.Uint32(c7[4:8])); rng != 30.0 {
		t.Fatalf("c7 range=%v want 30.0 (golden win1-4 木弓)", rng)
	}
}

func TestExchangeInvEquFullFiveAndBare(t *testing.T) {
	t.Setenv("TW2_ROOT", "../../..") // itemdata 表；init 時無 env，須 Reload
	itemdata.Reload()
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	e := d20WorldEntry(s, sess)
	e.Level = 70
	e.School = 5
	// R3：天羅劍在背包 (0,3)，part0 原持 2197；body (0,3,0) → 互換後四件在身
	//（1066@part0），cb 錨 t=1076.081 不變（派生只看 id 集合）。
	e.Equipment = []store.EquipSlot{
		{Part: 0, ID: 2197, Count: 1}, // 原持（互換後回背包）
		{Part: 1, ID: 2142, Count: 1}, // 真武道冠
		{Part: 3, ID: 2143, Count: 1}, // 真武伏魔道袍
		{Part: 4, ID: 2144, Count: 1}, // 伏魔履
	}
	e.Inventory = []store.InvSlot{{Page: 0, Pos: 3, ID: 1066, Count: 1}} // 天羅劍
	s.onExchangeInvEqu(sess, []byte{0, 0, 0, 0, 0, 3, 0})
	rows := decodeMethodFrames(t, key0Capture(t, rx))
	// golden t=1076.081
	if got := attrRowVals(t, rows, 0xcb, 6); !eqInts(got, []int{101, 131, 131, 159, 204, 214}) {
		t.Fatalf("cb=%v want [101 131 131 159 204 214] (golden t=1076.081)", got)
	}
	// cc1=38+40=78：Δ+7 未証不補（§3.2）
	if got := attrRowVals(t, rows, 0xcc, 3); !eqInts(got, []int{50, 78, 6}) {
		t.Fatalf("cc=%v want [50 78 6] (2144 avoid 40, Δ+7 不補)", got)
	}
	// c7：golden win5-7 float32 3.0（天羅劍 itemdata range=3，近戰）
	c7, ok := rows[0xc7]
	if !ok || len(c7) != 8 {
		t.Fatalf("c7 missing/short in burst: %v", c7)
	}
	if rng := math.Float32frombits(binary.LittleEndian.Uint32(c7[4:8])); rng != 3.0 {
		t.Fatalf("c7 range=%v want 3.0 (golden win5-7 近戰)", rng)
	}

	// 空閘（evidence §1.2 @0xd10218）：背包格空且裝備位無物 → 拒、無 burst。
	// 原「裸公式經 0x99」案例在互換語義下不成立（全空 0x99 是空操作）；
	// 裸公式輸出改為直接打 sendOwnAttrRows 覆蓋（＝非 golden 幀值，公式輸出）。
	e.Equipment = nil
	e.Inventory = nil
	s.onExchangeInvEqu(sess, []byte{0, 0, 0, 0, 0, 0, 0})
	if frames := key0Capture(t, rx); len(frames) != 0 {
		t.Fatalf("empty gate must not burst, got %d frames", len(frames))
	}
	if len(e.Equipment) != 0 || len(e.Inventory) != 0 {
		t.Fatalf("empty gate must not change state: equ=%v inv=%v", e.Equipment, e.Inventory)
	}
	s.sendOwnAttrRows(e)
	rows = decodeMethodFrames(t, key0Capture(t, rx))
	if got := attrRowVals(t, rows, 0xcb, 6); !eqInts(got, []int{17, 17, 35, 32, 32, 40}) {
		t.Fatalf("bare cb=%v want [17 17 35 32 32 40]", got)
	}
	if got := attrRowVals(t, rows, 0xcc, 3); !eqInts(got, []int{50, 38, 6}) {
		t.Fatalf("bare cc=%v want [50 38 6]", got)
	}
}

func eqInts(a, b []int) bool {
	if len(a) != len(b) {
		return false
	}
	for i := range a {
		if a[i] != b[i] {
			return false
		}
	}
	return true
}
