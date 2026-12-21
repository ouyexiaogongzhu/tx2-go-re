package server

import (
	"testing"
	"time"
)

// dakWindowMaxEntries: ORIG 硬編碼上限 6（count > 6 直接 false），非可調參數，故不用 EnvInt。
const dakWindowMaxEntries = 6

// dakWindowKindSix: ORIG 對 key==6 走獨立分支，wire/協議語義常數，保持字面值。
const dakWindowKindSix = 6

// dakInWindow 對應 ORIG tx2/internal/config.DakInWindow：
// key 不在 map 或 entry 數 > 6 → false；entry 的兩個時間戳全零 → false；
// elapsed = now.Sub(entry.start) 轉秒，負值 → false；
// key==6 用 entry.end，其餘用 entry.start 同 elapsed 比較。
func dakInWindow(key uint64, entries map[uint64]dakWindowEntry, now time.Time) bool {
	e, ok := entries[key]
	if !ok || len(e.times) > dakWindowMaxEntries {
		return false
	}
	var start, end uint64
	if len(e.times) > 0 {
		start, end = e.times[0], e.times[1]
	}
	if start == 0 && end == 0 {
		return false
	}
	elapsed := int64(now.Sub(e.startedAt).Seconds())
	if elapsed < 0 {
		return false
	}
	if key == dakWindowKindSix {
		return end <= uint64(elapsed)
	}
	return start <= uint64(elapsed)
}

type dakWindowEntry struct {
	startedAt time.Time
	times     [2]uint64 // ORIG 由 map value 偏移 0x68/0x70 讀出的兩個 uint64
}

func TestDakInWindow(t *testing.T) {
	base := time.Unix(1000, 0)
	m := map[uint64]dakWindowEntry{
		1: {startedAt: base, times: [2]uint64{5, 10}},
		6: {startedAt: base, times: [2]uint64{5, 10}},
	}
	if dakInWindow(2, m, base) {
		t.Fatal("missing key must be false")
	}
	if dakInWindow(1, m, base.Add(-time.Second)) {
		t.Fatal("negative elapsed must be false")
	}
	if !dakInWindow(1, m, base.Add(5*time.Second)) {
		t.Fatal("start<=elapsed must be true")
	}
	if dakInWindow(1, m, base.Add(4*time.Second)) {
		t.Fatal("start>elapsed must be false")
	}
	if !dakInWindow(6, m, base.Add(10*time.Second)) {
		t.Fatal("key6 end<=elapsed must be true")
	}
	if dakInWindow(6, m, base.Add(9*time.Second)) {
		t.Fatal("key6 end>elapsed must be false")
	}
}
