package server

import (
	"testing"
	"time"
)

// dakWindow 對應 ORIG map value（memmove 0x70 = 7 × 16 bytes）：7 個 slot，每個 (from,to) int64。
type dakWindow struct {
	from  int64
	to    int64
	start time.Time // TODO-orphan: ORIG +0x10 時間戳；TestDakInWindow 冇設 start，elapsed 語義待 ORIG 對齊
}

// dakInWindow 移植自 tx2/internal/config.DakInWindow。
// table 取代 g_c586a0（rule 4）；slot 上限 7 係 wire 層常量，唔可調。
func dakInWindow(table map[uint64][7]dakWindow, id uint64, slot int, now time.Time) bool {
	w, ok := table[id]
	if !ok {
		return false
	}
	if slot < 0 || slot > 6 { // ORIG: if (v7 <= 6)
		return false
	}
	e := w[slot]
	if e.from == 0 && e.to == 0 {
		return false
	}
	elapsed := int64(now.Sub(e.start)) / int64(time.Second) // ORIG: time.Sub + magic 0x44b82fa09b5a52cc >>28 = /1e9
	if elapsed < 0 {
		return false
	}
	if id == 6 { // ORIG 特例分支；返回值被 Ghidra 混疊成 (quot&~0xff)|bool
		return e.from <= elapsed
	}
	if e.from > elapsed {
		return false
	}
	return e.to > elapsed
}

func TestDakInWindow(t *testing.T) {
	base := time.Unix(1000, 0)
	table := map[uint64][7]dakWindow{
		1: {{from: 10, to: 20}, {}, {}, {}, {}, {}, {}},
		6: {{from: 5, to: 99}},
	}
	if dakInWindow(table, 2, 0, base) {
		t.Fatal("missing key must be false")
	}
	if dakInWindow(table, 1, 7, base) {
		t.Fatal("slot > 6 must be false")
	}
	if dakInWindow(table, 1, 1, base) {
		t.Fatal("zero window must be false")
	}
	if !dakInWindow(table, 1, 0, base.Add(15*time.Second)) {
		t.Fatal("15 in [10,20] must be true")
	}
	if dakInWindow(table, 1, 0, base.Add(25*time.Second)) {
		t.Fatal("25 > to=20 must be false")
	}
	if !dakInWindow(table, 6, 0, base.Add(5*time.Second)) {
		t.Fatal("id==6 special case must use from only")
	}
}
