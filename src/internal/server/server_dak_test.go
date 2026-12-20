package server

import (
	"testing"

	"tx2/internal/store"
)

func newDakTestBook() *dakBidBook {
	return &dakBidBook{
		slots:   map[dakBidKey]*dakSlot{},
		escrows: map[string][]store.DakEscrowRec{},
	}
}

// takeCorpus refunds the bidder's own escrowed offer, once (CORPUS phase).
func TestDakBookTakeCorpusRefundsOwnBid(t *testing.T) {
	b := newDakTestBook()
	b.place(573, 1, 1000, "tagA", "alice", 11, 500)
	b.place(573, 1, 1000, "tagB", "bob", 22, 300)

	got, sl := b.takeCorpus(573, 1, 1000, "alice")
	if got != 500 || sl == nil {
		t.Fatalf("takeCorpus alice: got=%d sl=%v, want 500 + slot", got, sl)
	}
	for _, bid := range sl.Bids {
		if bid.BidderName == "alice" && bid.Offer != 0 {
			t.Fatalf("alice offer after corpus draw = %d, want 0", bid.Offer)
		}
		if bid.BidderName == "bob" && bid.Offer != 300 {
			t.Fatalf("bob offer disturbed by alice draw: %d", bid.Offer)
		}
	}
	if got, _ := b.takeCorpus(573, 1, 1000, "alice"); got != 0 {
		t.Fatalf("second alice corpus draw got=%d, want 0 (already drawn)", got)
	}
	if got, _ := b.takeCorpus(573, 1, 1000, "carol"); got != 0 {
		t.Fatalf("carol (no bid) corpus draw got=%d, want 0", got)
	}
	if got, sl := b.takeCorpus(573, 1, 1000, "bob"); got != 300 || sl == nil {
		t.Fatalf("bob corpus draw got=%d sl=%v, want 300 + slot", got, sl)
	}
}

// takeIncome pays the income cell once and returns the slot for persistence.
func TestDakBookTakeIncomeOnce(t *testing.T) {
	b := newDakTestBook()
	b.place(573, 2, 2000, "tagA", "alice", 11, 500)
	b.setPrice(573, 2, 2000, 120)

	got, sl := b.takeIncome(573, 2, 2000, 0)
	if got != 120 || sl == nil {
		t.Fatalf("takeIncome got=%d sl=%v, want 120 + slot", got, sl)
	}
	if got, _ := b.takeIncome(573, 2, 2000, 0); got != 0 {
		t.Fatalf("second takeIncome got=%d, want 0 (paid)", got)
	}
	bid := b.winnerLocked(573, 2, 2000)
	if !bid.IncomePaid || bid.Income != 120 {
		t.Fatalf("income cell not marked paid: %+v", bid)
	}
	if got, _ := b.takeIncome(573, 9, 2000, 0); got != 0 {
		t.Fatalf("takeIncome on missing slot got=%d, want 0", got)
	}
}

// takeSpecIncome shares the income ledger cell (UNVERIFIED semantics).
func TestDakBookTakeSpecIncomeSharesCell(t *testing.T) {
	b := newDakTestBook()
	b.place(1, 3, 3000, "tagA", "alice", 11, 100)
	b.setPrice(1, 3, 3000, 80)
	if got, _ := b.takeSpecIncome(1, 3, 3000, 0); got != 80 {
		t.Fatalf("takeSpecIncome got=%d, want 80", got)
	}
	if got, _ := b.takeSpecIncome(1, 3, 3000, 0); got != 0 {
		t.Fatalf("second takeSpecIncome got=%d, want 0", got)
	}
}

// attach / escrowsFor / dropEscrow keep the claim ledger deduped and exact.
func TestDakBookEscrowLedger(t *testing.T) {
	b := newDakTestBook()
	rec := store.DakEscrowRec{RoleName: "alice", RoleDBID: 11, Num: 573, Slot: 1, Outset: 1000, Amount: 500}
	b.attach(rec)
	b.attach(rec) // idempotent
	if got := b.escrowsFor("alice"); len(got) != 1 {
		t.Fatalf("escrowsFor(alice) len=%d, want 1 (dedup)", len(got))
	}
	if got := b.escrowsFor("bob"); len(got) != 0 {
		t.Fatalf("escrowsFor(bob) len=%d, want 0", len(got))
	}
	if !b.dropEscrow("alice", 573, 1, 1000) {
		t.Fatal("dropEscrow(alice) = false, want true")
	}
	if b.dropEscrow("alice", 573, 1, 1000) {
		t.Fatal("second dropEscrow = true, want false")
	}
	if got := b.escrowsFor("alice"); len(got) != 0 {
		t.Fatalf("escrowsFor(alice) after drop len=%d, want 0", len(got))
	}
}

// pruneLocked / pruneEscrowsLocked return exactly what the caller must drop
// from the store (dropBidLocked / dropEscrowLocked).
func TestDakBookPruneReturnsDropped(t *testing.T) {
	b := newDakTestBook()
	b.place(1, 1, 100, "t", "old", 1, 10)
	b.place(1, 2, 9000, "t", "new", 2, 20)
	b.attach(store.DakEscrowRec{RoleName: "old", Num: 1, Slot: 1, Outset: 100, Amount: 10})
	b.attach(store.DakEscrowRec{RoleName: "new", Num: 1, Slot: 2, Outset: 9000, Amount: 20})

	dropped := b.pruneLocked(500)
	if len(dropped) != 1 || dropped[0] != (dakBidKey{Num: 1, Slot: 1, Outset: 100}) {
		t.Fatalf("pruneLocked dropped=%v, want [{1 1 100}]", dropped)
	}
	edropped := b.pruneEscrowsLocked(500)
	if len(edropped) != 1 || edropped[0].RoleName != "old" {
		t.Fatalf("pruneEscrowsLocked dropped=%v, want [old]", edropped)
	}
	if b.escrowsFor("new")[0].Amount != 20 {
		t.Fatal("prune removed the fresh escrow row")
	}
}
