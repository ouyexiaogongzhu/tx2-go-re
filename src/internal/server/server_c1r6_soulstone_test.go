package server

import (
	"bytes"
	"log"
	"strings"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

func newC1r6Server() *Server {
	return &Server{
		world:            make(map[string]*aoiEntry),
		Log:              logg.New("c1r6-test", false, ""),
		stoneSeen:        map[string]map[int32]int32{},
		npcAliases:       map[int32]int{},
		npcAliasSpace:    map[int32]uint32{},
		npcAliasRefs:     map[int32]int{},
		npcAliasLastSeen: map[int32]time.Time{},
		teamVitalFP:      map[string]teamVitalStamp{},
		tickStats:        tickStats{m: map[string]*tickStatCell{}},
	}
}

func captureC1r6Logs(t *testing.T) *bytes.Buffer {
	t.Helper()
	var buf bytes.Buffer
	old := slog
	slog = log.New(&buf, "", 0)
	t.Cleanup(func() { slog = old })
	return &buf
}

// ---- 组A: soulTick (0xb23fa0) over the c1r4 soul trio ----

func TestSoulTickEndsExpiredShift(t *testing.T) {
	s := newC1r6Server()
	past := time.Now().Add(-time.Minute).Unix()
	future := time.Now().Add(time.Hour).Unix()
	expired := &aoiEntry{
		Name: "expired", Sess: &session.Session{Tag: "s1"}, EID: 7,
		HP: 10, SP: 5,
		Souls:     []protocol.SoulVal{{Index: 2, Prototype: 42, Power: 9, SsTime: 9}},
		SoulShift: &soulShiftState{Slot: 2, EndAt: past},
	}
	running := &aoiEntry{
		Name: "running", Sess: &session.Session{Tag: "s2"}, EID: 8,
		Souls:     []protocol.SoulVal{{Index: 3, Prototype: 43, Power: 9, SsTime: 9}},
		SoulShift: &soulShiftState{Slot: 3, EndAt: future},
	}
	s.world["expired"] = expired
	s.world["running"] = running

	captureC1r6Logs(t)
	s.soulTick()

	if expired.SoulShift != nil {
		t.Fatalf("expired shift not ended: %+v", expired.SoulShift)
	}
	if expired.Souls[0].SsTime != 0 {
		t.Fatalf("expired SsTime not zeroed: %v", expired.Souls[0].SsTime)
	}
	if running.SoulShift == nil || running.SoulShift.EndAt != future {
		t.Fatalf("future shift must stay: %+v", running.SoulShift)
	}
}

func TestSoulTickUnsetDeadlineEndsLikeOrig(t *testing.T) {
	// ORIG arithmetic: EndAt(0) <= now.Unix() always → an unset deadline
	// ends immediately (0xE7791F700 unixToInternal subtraction).
	s := newC1r6Server()
	e := &aoiEntry{
		Name: "zero", Sess: &session.Session{Tag: "s3"}, EID: 9,
		Souls:     []protocol.SoulVal{{Index: 1, Prototype: 7, Power: 3}},
		SoulShift: &soulShiftState{Slot: 1},
	}
	s.world["zero"] = e
	captureC1r6Logs(t)
	s.soulTick()
	if e.SoulShift != nil {
		t.Fatalf("unset EndAt must end the shift (ORIG EndAt<=now)")
	}
}

func TestSoulTickGateDisables(t *testing.T) {
	s := newC1r6Server()
	e := &aoiEntry{
		Name: "gated", Sess: &session.Session{Tag: "s4"}, EID: 10,
		SoulShift: &soulShiftState{Slot: 1},
	}
	s.world["gated"] = e
	old := soulTickEnabled
	soulTickEnabled = false
	defer func() { soulTickEnabled = old }()
	captureC1r6Logs(t)
	s.soulTick()
	if e.SoulShift == nil {
		t.Fatalf("gated soulTick must not end shifts")
	}
}

func TestSoulTickNoShiftEntriesSkipped(t *testing.T) {
	s := newC1r6Server()
	s.world["plain"] = &aoiEntry{Name: "plain", Sess: &session.Session{Tag: "s5"}, EID: 11}
	buf := captureC1r6Logs(t)
	s.soulTick()
	if strings.Contains(buf.String(), "soulEndShift") {
		t.Fatalf("no-shift entry must not reach soulEndShift: %s", buf.String())
	}
}

// ---- soul trio (cherry-pick of c1r4 组2, 0xb1c440 / 0xb225c0 / 0xb1bf60) ----

func TestSoulHunPunishDeductsPowerAndSettles(t *testing.T) {
	s := newC1r6Server()
	e := &aoiEntry{
		Name:      "soulman",
		Souls:     []protocol.SoulVal{{Index: 3, Prototype: 777, Power: 100}},
		SoulShift: &soulShiftState{Slot: 3},
	}
	soulHunPunishAmount = 30
	defer func() { soulHunPunishAmount = 0 }()
	captureC1r6Logs(t)
	s.soulHunPunish(e, "death")
	if e.Souls[0].Power != 70 {
		t.Fatalf("soul power = %d, want 70 (100-30)", e.Souls[0].Power)
	}
	if !e.SoulShift.HunSettled {
		t.Fatalf("shift slot not marked HunSettled")
	}
}

func TestSoulHunPunishNoopByDefault(t *testing.T) {
	s := newC1r6Server()
	e := &aoiEntry{
		Name:      "soulman",
		Souls:     []protocol.SoulVal{{Index: 3, Prototype: 777, Power: 100}},
		SoulShift: &soulShiftState{Slot: 3},
	}
	captureC1r6Logs(t)
	s.soulHunPunish(e, "death")
	if e.Souls[0].Power != 100 || e.SoulShift.HunSettled {
		t.Fatalf("default config must keep hun punish inert: power=%d settled=%v",
			e.Souls[0].Power, e.SoulShift.HunSettled)
	}
}

func TestSoulEndShiftClearsSlotRestoresVitals(t *testing.T) {
	s := newC1r6Server()
	sess := &session.Session{Tag: "s1"}
	e := &aoiEntry{
		Name: "shifter", Sess: sess, HP: 1, SP: 2,
		Souls:     []protocol.SoulVal{{Index: 5, Prototype: 42, Power: 100, SsTime: 3.5}},
		SoulShift: &soulShiftState{Slot: 5, HunSettled: true, SavedHP: 500, SavedSP: 200},
	}
	buf := captureC1r6Logs(t)
	s.soulEndShift(sess, e, "death")
	if e.SoulShift != nil {
		t.Fatalf("soul shift slot not cleared")
	}
	if e.Souls[0].SsTime != 0 {
		t.Fatalf("SsTime not zeroed: %v", e.Souls[0].SsTime)
	}
	if e.HP != 500 || e.SP != 200 {
		t.Fatalf("saved vitals not restored: hp=%d sp=%d, want 500/200", e.HP, e.SP)
	}
	if !strings.Contains(buf.String(), "broadcastShapeshift") {
		t.Fatalf("broadcastShapeshift missing; logs:\n%s", buf.String())
	}
}

func TestSoulEndShiftNoSlotPushesShapeAndReturns(t *testing.T) {
	s := newC1r6Server()
	sess := &session.Session{Tag: "s2"}
	e := &aoiEntry{Name: "plain", Sess: sess, Souls: []protocol.SoulVal{{Index: 1, Prototype: 9, Power: 5}}}
	buf := captureC1r6Logs(t)
	s.soulEndShift(sess, e, "death")
	if !strings.Contains(buf.String(), "pushShapeshift") {
		t.Fatalf("no-slot path must pushShapeshift and return; logs:\n%s", buf.String())
	}
	if e.SoulShift != nil {
		t.Fatalf("soul shift slot appeared out of nowhere")
	}
}

func TestSoulDropIfEmptyRemovesOnlyEmptySlotMatch(t *testing.T) {
	s := newC1r6Server()
	sess := &session.Session{Tag: "s3"}
	e := &aoiEntry{Souls: []protocol.SoulVal{
		{Index: 1, Prototype: 55, Power: 0},
		{Index: 2, Prototype: 56, Power: 10},
	}}
	if !s.soulDropIfEmpty(sess, e, 1, "death") {
		t.Fatalf("empty soul (slot 1) not dropped")
	}
	if len(e.Souls) != 1 || e.Souls[0].Index != 2 {
		t.Fatalf("wrong soul removed: %+v", e.Souls)
	}
	if s.soulDropIfEmpty(sess, e, 2, "death") {
		t.Fatalf("non-empty soul dropped")
	}
	if s.soulDropIfEmpty(sess, e, 9, "death") {
		t.Fatalf("dropped soul with no slot match")
	}
	if len(e.Souls) != 1 {
		t.Fatalf("souls mutated on no-op drops: %+v", e.Souls)
	}
}
