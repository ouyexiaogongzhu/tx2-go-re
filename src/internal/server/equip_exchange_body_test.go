package server

// equip_exchange_body_test.go — R3（fix/equip-derived-orig 追加）：0x99 body
// 解析＋inv↔equ 狀態互換＋立即持久化＋burst 補 c7。
// 證據：reports/obs-v3.2/equip-state-0x99-evidence.md（sha256 ba3b54f9…）
//   §1.2 ParseExchangeInvEqu @0x9e03a0：body 尾 3B=(page,pos,part)、part>=0xa 拒、
//        前導非 0 存疑仍收、背包格空且裝備位無物 -> 拒（空閘 @0xd10218）
//   §1.4 Equipment 狀態（player +0x300）互換後 handler 同步 SaveCharacterEquipment
//   §1.5/§1.6 burst 尾幀 c7：float32 武器射程——golden win1-4 弓=30.0、win5-7 近戰=3.0
// 窗4/窗7 無 bc/無 d6 的條件分支未實作（分支條件屬推論，evidence §2）；
// bc/bb/bd 已由 fix/equip-bcbd 補發（sendExchangeItemRows，fix-log 明列）。

import (
	"encoding/binary"
	"math"
	"testing"

	"tx2/internal/itemdata"
	"tx2/internal/store"
)

// 合法 7B body -> 互換生效（前/後值不同）＋寫庫＋c7 在 burst 內。
func TestExchangeInvEquSwapEquipPersistC7(t *testing.T) {
	t.Setenv("TW2_ROOT", "../../..")
	itemdata.Reload()
	s, sess, rx := c2c3AckHarness(t, "v", []string{"D20Tester"}, 0x32850cc3, 7)
	seeded, err := s.Store.FindCharacterByNameGlobal("D20Tester")
	if err != nil {
		t.Fatalf("seed char: %v", err)
	}
	sess.CharDBID = seeded.ID // persistRoleData/roleToCharacter 的角色身分
	e := d20WorldEntry(s, sess)
	e.Level = 70
	e.School = 5
	e.Equipment = nil
	e.Inventory = []store.InvSlot{{Page: 0, Pos: 0, ID: 1104, Count: 1}} // 木弓在 (0,0)

	// golden t=466.038 形：4B 前導 0 + (page,pos,part)=(0,0,5)
	s.onExchangeInvEqu(sess, []byte{0, 0, 0, 0, 0, 0, 5})

	rows := decodeMethodFrames(t, key0Capture(t, rx))
	// 互換生效
	if len(e.Equipment) != 1 || e.Equipment[0].Part != 5 || e.Equipment[0].ID != 1104 {
		t.Fatalf("equipment after swap=%+v want bow@part5", e.Equipment)
	}
	if len(e.Inventory) != 0 {
		t.Fatalf("inventory after swap=%+v want (0,0) emptied", e.Inventory)
	}
	// 持久化（ORIG 換裝當下 SaveCharacterEquipment，§1.4）
	saved, err := s.Store.FindCharacterByNameGlobal("D20Tester")
	if err != nil {
		t.Fatalf("readback: %v", err)
	}
	if len(saved.Equipment) != 1 || saved.Equipment[0].ID != 1104 {
		t.Fatalf("persisted equipment=%+v want bow@part5", saved.Equipment)
	}
	// c7：eid + float32 30.0（木弓 itemdata range=30；golden win1-4）
	c7, ok := rows[0xc7]
	if !ok || len(c7) != 8 {
		t.Fatalf("c7 missing/short in burst: %v", c7)
	}
	if rng := math.Float32frombits(binary.LittleEndian.Uint32(c7[4:8])); rng != 30.0 {
		t.Fatalf("c7 range=%v want 30.0 (golden win1-4 木弓)", rng)
	}
}

// part>=0xa -> 拒且無變更、無 burst。
func TestExchangeInvEquPartOverflowReject(t *testing.T) {
	t.Setenv("TW2_ROOT", "../../..")
	itemdata.Reload()
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	e := d20WorldEntry(s, sess)
	e.Inventory = []store.InvSlot{{Page: 0, Pos: 0, ID: 1104, Count: 1}}

	s.onExchangeInvEqu(sess, []byte{0, 0, 0, 0, 0, 0, 10}) // part=10=0xa

	if frames := key0Capture(t, rx); len(frames) != 0 {
		t.Fatalf("part overflow must reject without burst, got %d frames", len(frames))
	}
	if len(e.Equipment) != 0 || len(e.Inventory) != 1 {
		t.Fatalf("part overflow must not change state: equ=%v inv=%v", e.Equipment, e.Inventory)
	}
}

// 前導非 0 -> 存疑仍收（evidence §1.2 @0xd0fe9f）：互換照常發生。
func TestExchangeInvEquSuspiciousPrefixAccepted(t *testing.T) {
	t.Setenv("TW2_ROOT", "../../..")
	itemdata.Reload()
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x32850cc3, 7)
	e := d20WorldEntry(s, sess)
	e.Inventory = []store.InvSlot{{Page: 0, Pos: 0, ID: 1104, Count: 1}}

	s.onExchangeInvEqu(sess, []byte{1, 2, 3, 4, 0, 0, 5}) // 前導非 0

	rows := decodeMethodFrames(t, key0Capture(t, rx))
	if len(e.Equipment) != 1 || e.Equipment[0].ID != 1104 {
		t.Fatalf("suspicious prefix must still swap: equ=%v", e.Equipment)
	}
	if _, ok := rows[0xcb]; !ok {
		t.Fatal("suspicious prefix must still burst")
	}
}
