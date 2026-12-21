package server

// C2 semantic-audit slice tests (2026-12-21): pins the ORIG-ported behavior
// fixed this round — FoodVerdict/dakBidErr String name tables (0x9e84e0 /
// 0x9c3b60), npcAliasDrop refcount semantics (0xa4ef80), and the removed
// onCorpseCancelUse ack (0x9b5c80 log-only).

import (
	"testing"
)

func TestFoodVerdictStringNameTable(t *testing.T) {
	want := map[int]string{
		0: "OK", 1: "无此物品模板", 2: "不是食物", 3: "等级不足", 4: "等级过高",
		5: "门派不符", 6: "已死亡", 7: "没有坐下", 8: "正在进食中", 9: "冷却中",
		10: "生命与技力已满",
	}
	for val, name := range want {
		v := FoodVerdict(val)
		if got := v.String(); got != name {
			t.Fatalf("FoodVerdict(%d).String = %q, want %q", val, got, name)
		}
	}
	v := FoodVerdict(99)
	if got := v.String(); got != "未知(99)" {
		t.Fatalf("FoodVerdict(99).String = %q, want default 未知(99)", got)
	}
	var nv *FoodVerdict
	if got := nv.String(); got != "FoodVerdict(nil)" {
		t.Fatalf("nil FoodVerdict.String = %q", got)
	}
}

func TestDakBidErrStringNameTable(t *testing.T) {
	want := map[int]string{
		0: "成交成功", 1: "时段号越界", 2: "本轮已截止（不再受理出价）",
		3: "低于最低加价", 4: "银两不足",
	}
	for val, name := range want {
		v := dakBidErr(val)
		if got := v.String(); got != name {
			t.Fatalf("dakBidErr(%d).String = %q, want %q", val, got, name)
		}
	}
	v := dakBidErr(7)
	if got := v.String(); got != "未知" {
		t.Fatalf("dakBidErr(7).String = %q, want default 未知", got)
	}
	var nv *dakBidErr
	if got := nv.String(); got != "dakBidErr(nil)" {
		t.Fatalf("nil dakBidErr.String = %q", got)
	}
}

func TestNpcAliasDropRefcount(t *testing.T) {
	s := &Server{npcAliases: map[int32]int{}, npcAliasRefs: map[int32]int{}, npcAliasSpace: map[int32]uint32{}}
	e := &aoiEntry{EID: 7, SpaceID: 1}
	// hold twice ⇒ refs=2 (ORIG 0xa4ea40 increments on re-hold)
	s.npcAliasHoldAt(e)
	s.npcAliasHoldAt(e)
	if s.npcAliasRefs[7] != 2 {
		t.Fatalf("after 2 holds refs = %d, want 2", s.npcAliasRefs[7])
	}
	// drop ⇒ refs-1 (ORIG 0xa4ef80 >1 branch)
	s.npcAliasDrop(e)
	if s.npcAliasRefs[7] != 1 {
		t.Fatalf("after 1 drop refs = %d, want 1", s.npcAliasRefs[7])
	}
	// drop at refs<=1 ⇒ zero the slot, not delete (ORIG <=1 branch)
	s.npcAliasDrop(e)
	r, ok := s.npcAliasRefs[7]
	if !ok || r != 0 {
		t.Fatalf("after final drop refs = (%v,%v), want (0,true)", r, ok)
	}
	// alias slot itself is kept until the boatTick sweep frees it
	if s.npcAliases[7] == 0 {
		t.Fatalf("alias slot freed by drop; sweep owns freeing")
	}
	// unknown key ⇒ no-op, no map growth
	before := len(s.npcAliasRefs)
	s.npcAliasDrop(&aoiEntry{EID: 999})
	if len(s.npcAliasRefs) != before {
		t.Fatalf("drop of unknown key grew refcount map")
	}
	// nil entry ⇒ no panic
	s.npcAliasDrop(nil)
	// re-hold after zeroed refs returns the same alias and bumps refs back
	alias := s.npcAliasHoldAt(e)
	if alias == 0 || s.npcAliasRefs[7] != 1 {
		t.Fatalf("re-hold alias=%d refs=%d, want alias>0 refs=1", alias, s.npcAliasRefs[7])
	}
}
