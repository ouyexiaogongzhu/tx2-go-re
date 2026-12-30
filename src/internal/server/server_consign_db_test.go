package server

import (
	"encoding/binary"
	"path/filepath"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/store"
)

// consignListBody: parseConsignRecords wire shape (LE, recovered
// 0x7e7c00): [count u8][kind u8][id u64 LE][price u32 LE][count u32 LE]
// [nameLen u8][name].
func consignListBody(t *testing.T, kind byte, id uint64, price, count uint32, name string) []byte {
	t.Helper()
	body := []byte{1, kind}
	body = binary.LittleEndian.AppendUint64(body, id)
	body = binary.LittleEndian.AppendUint32(body, price)
	body = binary.LittleEndian.AppendUint32(body, count)
	body = append(body, byte(len(name)))
	body = append(body, name...)
	return body
}

// consign-db-persist (#94): the listing must survive a restart —
// onConsignItem INSERTs into consign_item (ORIG onConsignItem @0x9ae740
// L467) and a fresh Server over the same DB reads the row back at UI-open
// (ORIG consignPushAllMine LoadConsignsByOwner @0x9ad3a0).
func TestConsignListSurvivesRestart(t *testing.T) {
	db := filepath.Join(t.TempDir(), "consign.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store open: %v", err)
	}
	s := New(st, nil)
	_, sess := d1SeedEntry(t, st, s, "PcConsign", 4)

	body := consignListBody(t, 0, 9001, 500, 2, "长剑")
	s.onConsignItem(sess, body)

	got, err := st.ConsignByDbID("C1")
	if err != nil {
		t.Fatalf("row after listing: %v", err)
	}
	if got.OwnerName != "PcConsign" || got.Price != 500 || got.State != 0 {
		t.Fatalf("row fields: owner=%q price=%d state=%d", got.OwnerName, got.Price, got.State)
	}
	if got.Interval != 86400 || got.EndT-got.StartT != 86400 {
		t.Fatalf("interval: iv=%d span=%d", got.Interval, got.EndT-got.StartT)
	}
	st.Close()

	// restart: fresh Server, same DB, SAME character id — lazy UI-open
	// read-back (d1SeedEntry would mint a fresh character row, so the
	// entry is built by hand pinned to got.OwnerDBID)
	st2, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("reopen: %v", err)
	}
	defer st2.Close()
	s2 := New(st2, nil)
	sess2 := session.New(&logg.Logger{}, 1)
	sess2.Account = "v"
	sess2.CharDBID = got.OwnerDBID
	e2 := &aoiEntry{
		Key: worldKey(2, 4), Sess: sess2, EID: 2, WireEID: 2,
		Name: "PcConsign", NameHex: hexOf("PcConsign"), SpaceID: 4,
		EnteredAt: time.Now(),
	}
	s2.worldSet(e2.Key, e2)
	if n := s2.consignPushAllMineRows(e2); n != 1 {
		t.Fatalf("read-back rows=%d, want 1", n)
	}
	s2.consignMu.Lock()
	parked := s2.consigns["PcConsign"]
	s2.consignMu.Unlock()
	if len(parked) != 1 || parked[0].Price != 500 || parked[0].ID != 1 || parked[0].Kind != 0 {
		t.Fatalf("hydrated s.consigns: %+v", parked)
	}
}

// settle is lazy, not a timer (ORIG consignSettleDue @0x9ade20; single
// caller onShowConsign @0x9b0720 L76): only the UI-open refresh flips an
// expired listing to state 2.
func TestConsignSettleLazyAtUIOpen(t *testing.T) {
	db := filepath.Join(t.TempDir(), "consign.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store open: %v", err)
	}
	defer st.Close()
	s := New(st, nil)
	e, sess := d1SeedEntry(t, st, s, "PcConsign", 4)

	body := consignListBody(t, 1, 9002, 700, 1, "玄鐵")
	s.onConsignItem(sess, body)

	// backdate the window: endT in the past, endT+interval still ahead
	now := time.Now().Unix()
	if err := st.UpdateConsignRelaunch("C1", 700, "", 86400, now-7200-3600, now-3600, 0); err != nil {
		t.Fatalf("backdate: %v", err)
	}

	// no timer ran the settle — the row is still on sale
	got, _ := st.ConsignByDbID("C1")
	if got.State != 0 {
		t.Fatalf("state before UI-open = %d, want 0 (lazy)", got.State)
	}

	if settled := s.consignSettleDue(e); settled != 1 {
		t.Fatalf("settled=%d, want 1", settled)
	}
	got, _ = st.ConsignByDbID("C1")
	if got.State != 2 {
		t.Fatalf("state after UI-open = %d, want 2", got.State)
	}
}

// a113-consign-buyback: the ORIG reclaim credit is a FIXED 1 coin per row —
// consignSettleDue calls dakCreditCash with `mov $0x1,%edi` (ORIG 0x9ae2b8 →
// call 0x9ae2d3; callee 0x9d1820 rejects amount<=0, 0x9d1851 adds into
// e+0x148). The listing price is NOT credited and no discount applies.
func TestConsignBuybackCreditFixedOne(t *testing.T) {
	db := filepath.Join(t.TempDir(), "consign.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store open: %v", err)
	}
	defer st.Close()
	s := New(st, nil)
	e, sess := d1SeedEntry(t, st, s, "PcBuyback", 4)

	s.onConsignItem(sess, consignListBody(t, 1, 9003, 700, 1, "玄鐵"))
	now := time.Now().Unix()
	// expire the listing (state 0 -> 2)
	if err := st.UpdateConsignRelaunch("C1", 700, "", 86400, now-7200-3600, now-3600, 2); err != nil {
		t.Fatalf("backdate: %v", err)
	}
	// push past the 7d buyback window: endT+interval <= now
	if err := st.UpdateConsignRelaunch("C1", 700, "", 86400, now-86400*2-3600, now-86400-7200, 2); err != nil {
		t.Fatalf("backdate2: %v", err)
	}

	if settled := s.consignSettleDue(e); settled != 0 {
		t.Fatalf("settled=%d, want 0 (row already state 2)", settled)
	}
	got, _ := st.ConsignByDbID("C1")
	if got.State != 3 {
		t.Fatalf("state after settle = %d, want 3 (buyback)", got.State)
	}
	if e.Cash != 501 {
		t.Fatalf("entry cash after buyback = %d, want 501 (fixed +1, not price 700)", e.Cash)
	}
	c, err := st.FindCharacterByNameGlobal("PcBuyback")
	if err != nil {
		t.Fatalf("read back char: %v", err)
	}
	if c.Cash != 501 {
		t.Fatalf("DB cash after buyback = %d, want 501 (persisted)", c.Cash)
	}
}
