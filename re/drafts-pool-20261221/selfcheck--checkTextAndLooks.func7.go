package server

import "testing"

// checkTextAndLooks 嘅 looks 驗證 closure（原 checkTextAndLooks.func7）。
// recs 係 0x78 stride 嘅 looks record；looks 係原本嘅全域 g_c589a0（fieldID -> 值）。
func checkLooks(recs []looksRec, looks map[uint64]uint64) bool {
	if len(recs) != 16 {
		return false
	}
	for i := range recs {
		looks[recs[i].fieldID()]++
	}
	if looks[6] != 1 || looks[4] != 3 || looks[2] != 5 {
		return false
	}
	if looks[1] != 4 || looks[3] != 1 {
		return false
	}
	if looks[5] != 1 || looks[0x10] != 1 {
		return false
	}
	return looks[0x10] == 7
}

func TestCheckLooksChain(t *testing.T) {
	ok := map[uint64]uint64{6: 1, 4: 3, 2: 5, 1: 4, 3: 1, 5: 1, 0x10: 7}
	if !checkLooks(make([]looksRec, 16), ok) {
		t.Fatal("want true")
	}
	ok[2] = 4
	if checkLooks(make([]looksRec, 16), ok) {
		t.Fatal("want false")
	}
	if checkLooks(make([]looksRec, 15), map[uint64]uint64{}) {
		t.Fatal("want false on len!=16")
	}
}

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// looksRec（ORIG 0x78 stride record）真體未還原：internal/looks 無此型，全域 g_c589a0 未 dump。
// 殼只提供 fieldID() 供本檔 vet；合併時接真 looks record 型。
type looksRec struct{ raw uint64 }

func (r looksRec) fieldID() uint64 { return r.raw }
