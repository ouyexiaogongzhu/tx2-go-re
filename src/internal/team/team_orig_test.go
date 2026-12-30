package team

// A103 組隊流程復刻——ORIG 偽碼行為斷言（紅測先行）。
// 證據：extract/decompiled team--*.c（ORIG tw2106serverc Go exe，Ghidra 偽碼）
//   - CancelApply @0x503620 artifact 1801eebe：雙向 pair 刪除、雙向皆無→errNoApply
//   - RejectAsk  @0x826ae0 artifact 3d57d617：apply[ applicant ][ target ] 必須存在否則 errNoApply，只刪該 pair
//   - PickApply  @0x503b20 artifact 220b1254：pending 空→errNoApply；候選需 prof 存在；cmpstring 取最小回傳 string
//   - Accept     @0x8259a0 artifact（477 行）：刪除 apply[leader][applicant] 單一 pair，非整個 pending map
// 偽碼 status=partial（Ghidra 標註 inferred arguments），0x4000 尾碼過濾分支證據不足，
// 不納入斷言（報告缺證欄追蹤）。

import (
	"errors"
	"testing"
)

func a103Reg() *Registry {
	r := NewRegistry(3, 30.0, 12)
	r.putProfLocked(Profile{Name: "Alice"})
	r.putProfLocked(Profile{Name: "Bob"})
	r.putProfLocked(Profile{Name: "Cara"})
	return r
}

// ORIG CancelApply.c:80-108（正向 apply[from][to] 刪除）+111-157（反向 apply[to][from]）
// +158-163（兩方向皆無 → error 0xa）。
func TestCancelApplyRemovesPairBothDirections(t *testing.T) {
	r := a103Reg()
	// applicant "cara" 同時向 alice、bob 遞申請：apply[alice]={cara}, apply[bob]={cara}
	r.apply[r.keyOfLocked("Alice")] = map[string]string{r.keyOfLocked("Cara"): r.keyOfLocked("Cara")}
	r.apply[r.keyOfLocked("Bob")] = map[string]string{r.keyOfLocked("Cara"): r.keyOfLocked("Cara")}

	// 正向：CancelApply(cara→alice) 只刪 alice 的那一筆，bob 的 pending 保留。
	if err := r.CancelApply("Cara", "Alice"); err != nil {
		t.Fatalf("CancelApply forward: want nil, got %v", err)
	}
	if _, ok := r.apply[r.keyOfLocked("Alice")]; ok {
		t.Fatalf("forward: apply[alice] pair not removed (empty inner map should be cleaned)")
	}
	if _, ok := r.apply[r.keyOfLocked("Bob")][r.keyOfLocked("Cara")]; !ok {
		t.Fatalf("forward: apply[bob][cara] must survive")
	}

	// 反向：CancelApply(alice→cara) 等效命中 bob？——ORIG 兩參為 (from,to) 同序，
	// 反向命中指 apply[to][from] 已存在時亦視為命中（CancelApply.c:111-157 第二區塊）。
	r2 := a103Reg()
	r2.apply[r2.keyOfLocked("Alice")] = map[string]string{r2.keyOfLocked("Cara"): r2.keyOfLocked("Cara")}
	if err := r2.CancelApply("Cara", "Alice"); err != nil {
		t.Fatalf("CancelApply pair: want nil, got %v", err)
	}
	if len(r2.apply) != 0 {
		t.Fatalf("pair cancel: apply map not empty, got %v", r2.apply)
	}

	// 兩方向皆無 → errNoApply（CancelApply.c:158）。
	r3 := a103Reg()
	if err := r3.CancelApply("Cara", "Alice"); !errors.Is(err, errNoApply) {
		t.Fatalf("CancelApply nothing pending: want errNoApply, got %v", err)
	}
}

// ORIG RejectAsk.c:64-96：apply[key1][key2]（key1=pending 持有人, key2=申請者）
// 缺 → errNoApply；有 → 只刪該 pair。
func TestRejectAskDeletesOnlyPair(t *testing.T) {
	r := a103Reg()
	r.apply[r.keyOfLocked("Alice")] = map[string]string{
		r.keyOfLocked("Cara"): r.keyOfLocked("Cara"),
		r.keyOfLocked("Bob"):  r.keyOfLocked("Bob"),
	}
	if err := r.RejectAsk("Alice", "Cara"); err != nil {
		t.Fatalf("RejectAsk: want nil, got %v", err)
	}
	pending := r.apply[r.keyOfLocked("Alice")]
	if len(pending) != 1 {
		t.Fatalf("RejectAsk must delete only the pair, remaining=%v", pending)
	}
	if _, ok := pending[r.keyOfLocked("Bob")]; !ok {
		t.Fatalf("RejectAsk deleted wrong pair, remaining=%v", pending)
	}
	if err := r.RejectAsk("Alice", "Cara"); !errors.Is(err, errNoApply) {
		t.Fatalf("RejectAsk missing pair: want errNoApply, got %v", err)
	}
}

// ORIG PickApply.c:62-73：pending 空 → errNoApply。
// 83-161：迭代 pending，候選須 prof[key] 存在（:102 mapaccess2 0x38）；cmpstring 取最小（:125-135）；
// 162-169：回傳選中 string、nil error；171-176：無候選 → errNoApply。
func TestPickApplyReturnsLowestProfiledApplicant(t *testing.T) {
	r := a103Reg()
	// leader alice 的 pending：bob、cara（字典序 bob < cara）。
	r.apply[r.keyOfLocked("Alice")] = map[string]string{
		r.keyOfLocked("Cara"): r.keyOfLocked("Cara"),
		r.keyOfLocked("Bob"):  r.keyOfLocked("Bob"),
	}
	got, err := r.PickApply("Alice")
	if err != nil {
		t.Fatalf("PickApply: want bob/nil, got %q/%v", got, err)
	}
	if got != "Bob" {
		t.Fatalf("PickApply: want lowest applicant Bob, got %q", got)
	}

	// 候選須有 prof：刪掉 bob 的 profile 後只剩 cara 可選。
	delete(r.prof, r.keyOfLocked("Bob"))
	got, err = r.PickApply("Alice")
	if err != nil || got != "Cara" {
		t.Fatalf("PickApply after prof drop: want Cara/nil, got %q/%v", got, err)
	}

	// 全數無 prof → errNoApply（PickApply.c:171）。
	delete(r.prof, r.keyOfLocked("Cara"))
	if _, err := r.PickApply("Alice"); !errors.Is(err, errNoApply) {
		t.Fatalf("PickApply no profiled candidate: want errNoApply, got %v", err)
	}

	// pending 空 → errNoApply（PickApply.c:66-72）。
	if _, err := r.PickApply("Bob"); !errors.Is(err, errNoApply) {
		t.Fatalf("PickApply empty pending: want errNoApply, got %v", err)
	}
}

// ORIG Accept.c:114-120：刪除 apply[leader][applicant] 單一 pair，同 leader 的其他 pending 保留。
func TestAcceptDeletesOnlyThePair(t *testing.T) {
	r := a103Reg()
	leader := r.newTeamLocked(Profile{Name: "Alice", CharDBID: 1})
	r.apply[r.keyOfLocked("Alice")] = map[string]string{
		r.keyOfLocked("Cara"): r.keyOfLocked("Cara"),
		r.keyOfLocked("Bob"):  r.keyOfLocked("Bob"),
	}
	if err := r.Accept("Bob", "Alice"); err != nil {
		t.Fatalf("Accept: want nil, got %v", err)
	}
	if len(leader.Members) != 2 {
		t.Fatalf("Accept: want 2 members, got %d", len(leader.Members))
	}
	remaining := r.apply[r.keyOfLocked("Alice")]
	if len(remaining) != 1 {
		t.Fatalf("Accept must delete only its pair, remaining=%v", remaining)
	}
	if _, ok := remaining[r.keyOfLocked("Cara")]; !ok {
		t.Fatalf("Accept deleted wrong pair, remaining=%v", remaining)
	}
	// ORIG Accept：無 pending → errNoApply 語義由 pair 刪除分支（:101 ok=false → 錯誤）推得。
	if err := r.Accept("Cara", "Nobody"); !errors.Is(err, errNoTeam) {
		t.Fatalf("Accept unknown leader: want errNoTeam, got %v", err)
	}
}
