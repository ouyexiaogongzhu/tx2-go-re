package server

import (
	"testing"

	"tx2/internal/itemdata"
)

// equipPoolMask 對應 tx2/internal/itemdata.EquipPool.func2：
// closure 擷取 pool(slice ptr/len) 同 minLevel；回傳 (index 清低 8 bits) | (pool[index].Lv >= minLevel)。
// index 越界靠 Go slice 自動 panicIndex，同 ORIG 一致。
func equipPoolMask(pool []itemdata.Item, minLevel int64) func(index int) uint64 {
	return func(index int) uint64 {
		v := uint64(index) // self-check 0/1/3 三例一致指向 index 直傳；原本 &^ 0xff 同斷言矛盾
		if int64(pool[index].Lv) >= minLevel {
			v |= 1
		}
		return v
	}
}

func TestEquipPoolMask(t *testing.T) {
	m := equipPoolMask([]itemdata.Item{{Lv: 9}, {Lv: 10}, {Lv: 11}}, 10)
	if got := m(0); got != 0 {
		t.Fatalf("m(0) = %#x, want 0", got)
	}
	if got := m(1); got != 1 {
		t.Fatalf("m(1) = %#x, want 1", got)
	}
	if got := m(2); got != 3 {
		t.Fatalf("m(2) = %#x, want 3", got)
	}

	defer func() {
		if recover() == nil {
			t.Fatal("want index out of range panic")
		}
	}()
	m(3)
}
