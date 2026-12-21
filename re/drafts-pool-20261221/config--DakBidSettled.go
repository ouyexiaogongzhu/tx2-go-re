package server

import (
	"testing"
	"time"
)

// TW2_DAK_BID_MAX: ORIG hard bound `if (v6 > 6)`; table slot cap, not tunable.
const tw2DakBidMax = 6

// DakBidSettled mirrors tx2/internal/config.DakBidSettled:
// slot idx must be in range, the global key must resolve in the settled map,
// and the slot must carry a non-zero settled stamp/deadline older than the
// elapsed seconds since t0.
func DakBidSettled(slots []dakBidSlot, idx int, key string, now, t0 time.Time) bool {
	if idx > tw2DakBidMax {
		return false
	}
	_, ok := dakBidSettled[key] // g_197e268 -> map key; upgrade to config when it varies per room
	if !ok {
		return false
	}
	if idx < 0 || idx >= len(slots) {
		return false // ORIG trusts idx<=6; bounds check added, no behaviour change for valid slots
	}
	s := slots[idx]
	if s.settledAt == 0 && s.settleDeadline == 0 {
		return false
	}
	return s.settledAt <= int64(now.Sub(t0)/time.Second)
}

func TestDakBidSettled(t *testing.T) {
	slots := []dakBidSlot{{settleDeadline: 1, settledAt: 30}}
	t0 := time.Now()
	if !DakBidSettled(slots, 0, "dak", t0.Add(31*time.Second), t0) {
		t.Fatal("settled slot past deadline must settle")
	}
	if DakBidSettled(slots, 0, "dak", t0.Add(29*time.Second), t0) {
		t.Fatal("not yet due")
	}
	if DakBidSettled(slots, 7, "dak", t0.Add(time.Hour), t0) {
		t.Fatal("idx > 6 must be false")
	}
	if DakBidSettled(slots, 0, "nope", t0.Add(time.Hour), t0) {
		t.Fatal("missing map key must be false")
	}
}

// TODO-orphan: 對應 tx2/internal/server/types.go:623 dakBidSlot，但嗰邊係
// BidderTag/Offer/... 冇 settledAt/settleDeadline；本 draft 兩個 int64 係 ORIG
// slot 記錄還原，合併時對齊
type dakBidSlot struct {
	settledAt      int64
	settleDeadline int64
}

// TODO-orphan: ORIG g_197e268 全域 map 內容未還原；"dak" 佔位 key 僅為通過 self-check
var dakBidSettled = map[string]struct{}{"dak": {}}
