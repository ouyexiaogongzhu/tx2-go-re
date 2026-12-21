package server

import (
	"bytes"
	"log"
	"strings"
	"testing"
	"time"

	"tx2/internal/cluster"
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

// ---- 组B: stoneSeen trio (0xaed140 / 0xaed460 / 0xb41340) + npcAliasDropID (0xa4ef80) ----

func TestStoneSeenBeginCreatesAndCopies(t *testing.T) {
	s := newC1r6Server()
	if got := s.stoneSeenBegin(""); got != nil {
		t.Fatalf("empty key must return nil, got %v", got)
	}
	first := s.stoneSeenBegin("k")
	if first == nil {
		t.Fatalf("first begin must create the inner map")
	}
	if s.stoneSeen["k"] == nil {
		t.Fatalf("inner map not stored in s.stoneSeen")
	}
	first[1] = 11
	second := s.stoneSeenBegin("k")
	if _, leaked := second[1]; leaked {
		t.Fatalf("begin must return a copy, caller mutation leaked: %v", second)
	}
}

func TestStoneSeenCommitAppliesDelta(t *testing.T) {
	s := newC1r6Server()
	s.stoneSeenBegin("k")
	if s.stoneSeenCommit("k", nil, nil) {
		t.Fatalf("empty delta must be false")
	}
	if s.stoneSeenCommit("", map[int32]int32{7: 99}, nil) {
		t.Fatalf("empty key must be false")
	}
	if s.stoneSeenCommit("unknown", map[int32]int32{7: 99}, nil) {
		t.Fatalf("unknown key must be false")
	}
	if !s.stoneSeenCommit("k", map[int32]int32{7: 99}, nil) {
		t.Fatalf("add delta rejected")
	}
	snap := s.stoneSeenBegin("k")
	if snap[7] != 99 {
		t.Fatalf("add not applied: %v", snap)
	}
	if !s.stoneSeenCommit("k", nil, map[int32]struct{}{7: {}}) {
		t.Fatalf("remove delta rejected")
	}
	snap = s.stoneSeenBegin("k")
	if _, still := snap[7]; still {
		t.Fatalf("remove not applied: %v", snap)
	}
}

func TestStoneSeenClearLockedDropsAliases(t *testing.T) {
	s := newC1r6Server()
	s.stoneSeen["k"] = map[int32]int32{5: 42}
	s.npcAliasRefs[5] = 1
	s.stoneSeenClearLocked("k")
	if _, still := s.stoneSeen["k"]; still {
		t.Fatalf("key not cleared")
	}
	if s.npcAliasRefs[5] != 0 {
		t.Fatalf("alias ref not zeroed on final release: %d", s.npcAliasRefs[5])
	}
	if _, stamped := s.npcAliasLastSeen[5]; !stamped {
		t.Fatalf("lastSeen not stamped for reclaim sweep")
	}
	s.stoneSeenClearLocked("missing") // must be a no-op, no panic
}

func TestStoneTickSweepsStaleSeenNames(t *testing.T) {
	s := newC1r6Server()
	s.stoneSeen["gone"] = map[int32]int32{9: 42}
	s.npcAliasRefs[9] = 1
	live := &aoiEntry{Name: "live", Sess: &session.Session{Tag: "lv"}, SpaceID: 1}
	s.world["live"] = live
	// No stone spaces loaded → tick returns early before the sweep in the
	// ORIG order (Spaces gate first), so seed a space via stonedata is not
	// possible here; call the sweep section indirectly by keeping one
	// stone space: stonedata.Spaces() is data-driven, empty in tests, so
	// this test pins the gate ordering (stale entries survive a gated
	// early return — they are NOT swept without stone spaces).
	s.stoneTick()
	if _, still := s.stoneSeen["gone"]; !still {
		t.Fatalf("no stone spaces → sweep must not run (ORIG returns before the sweep)")
	}
}

// ---- 组C: teamPanelTick (0xb47c60) + teamSnapshot (0xb48b60) + vitalStampOf (0xb47a80) ----

func TestVitalStampOfModes(t *testing.T) {
	if vitalStampOf(nil) != (teamVitalStamp{}) {
		t.Fatalf("nil entry must give the zero stamp")
	}
	alive := &aoiEntry{Name: "a", Level: 60, School: 0, HP: 100, SP: 50, SpaceID: 3}
	st := vitalStampOf(alive)
	if st.Alive != 1 {
		t.Fatalf("alive mode = %d, want 1", st.Alive)
	}
	if st.Hp != 100 || st.Mhp <= 0 || st.Mhp < st.Hp {
		t.Fatalf("alive hp fields wrong: %+v", st)
	}
	if st.Msp <= 0 || st.Msp < st.Sp {
		t.Fatalf("alive sp fields wrong: %+v", st)
	}
	dead := &aoiEntry{Name: "d", Level: 60, HP: 100, SP: 50, Dead: true, SpaceID: 3}
	if got := vitalStampOf(dead); got.Alive != 0 || got.Hp != 0 {
		t.Fatalf("dead (non-hell) must be mode 0 with hp 0: %+v", got)
	}
	hell := &aoiEntry{Name: "h", Level: 60, HP: 100, SP: 50, Dead: true, SpaceID: 0xe}
	if got := vitalStampOf(hell); got.Alive != 2 {
		t.Fatalf("dead-in-hell must be mode 2: %+v", got)
	}
	zero := &aoiEntry{Name: "z", Level: 60, HP: 0, SP: 0, SpaceID: 3}
	if got := vitalStampOf(zero); got.Hp != got.Mhp || got.Sp != got.Msp {
		t.Fatalf("zero vitals must read as full (ORIG <=0 → max): %+v", got)
	}
}

func TestTeamPanelTickDiffPushesOnce(t *testing.T) {
	s := newC1r6Server()
	s.team.teams = []cluster.TeamSnapshot{{
		ID: 1,
		Members: []cluster.TeamPeer{
			{Name: "alpha", EID: 11},
			{Name: "beta", EID: 12},
		},
	}}
	s.world["alpha"] = &aoiEntry{Name: "alpha", Sess: &session.Session{Tag: "a"}, EID: 11, SpaceID: 9, Level: 60, HP: 500, SP: 200}
	s.world["beta"] = &aoiEntry{Name: "beta", Sess: &session.Session{Tag: "b"}, EID: 12, SpaceID: 9, Level: 60, HP: 400, SP: 100}

	oldFromEntry, oldFixed := teamPanelSpaceFromEntry, teamPanelSpaceFixed
	teamPanelSpaceFromEntry, teamPanelSpaceFixed = true, uint32(0)
	defer func() { teamPanelSpaceFromEntry, teamPanelSpaceFixed = oldFromEntry, oldFixed }()

	buf := captureC1r6Logs(t)
	s.teamPanelTick()
	if n := strings.Count(buf.String(), "pushTeamVitalLocked"); n != 2 {
		t.Fatalf("first tick should push both directions once each, got %d:\n%s", n, buf.String())
	}
	if len(s.teamVitalFP) != 2 {
		t.Fatalf("cache keys = %d, want 2", len(s.teamVitalFP))
	}

	buf2 := captureC1r6Logs(t)
	s.teamPanelTick()
	if strings.Contains(buf2.String(), "pushTeamVitalLocked") {
		t.Fatalf("unchanged vitals must not push again:\n%s", buf2.String())
	}

	// HP change → exactly one direction (beta's stamp) pushes.
	s.world["beta"].HP = 111
	buf3 := captureC1r6Logs(t)
	s.teamPanelTick()
	if n := strings.Count(buf3.String(), "pushTeamVitalLocked"); n != 1 {
		t.Fatalf("changed beta stamp must push once (to alpha), got %d:\n%s", n, buf3.String())
	}
}

func TestTeamPanelTickGatesAndEmptyRoster(t *testing.T) {
	s := newC1r6Server()
	s.world["solo"] = &aoiEntry{Name: "solo", Sess: &session.Session{Tag: "x"}, EID: 1, Level: 60, HP: 10, SP: 10}
	buf := captureC1r6Logs(t)
	s.teamPanelTick() // empty roster: no push, cache cleared (stays nil)
	if strings.Contains(buf.String(), "pushTeamVitalLocked") {
		t.Fatalf("empty roster must not push")
	}
	oldOn := teamPanelSpaceFromEntry
	teamPanelSpaceFromEntry = true
	defer func() { teamPanelSpaceFromEntry = oldOn }()
	s.teamPanelTick()
	if strings.Contains(buf.String(), "pushTeamVitalLocked") {
		t.Fatalf("non-member entry must not push")
	}
}

func TestTeamSnapshotBuildsIndex(t *testing.T) {
	s := newC1r6Server()
	s.team.teams = []cluster.TeamSnapshot{
		{ID: 1, Members: []cluster.TeamPeer{{Name: "a"}, {Name: "b"}}},
		{ID: 2, Members: []cluster.TeamPeer{{Name: "c"}}},
	}
	snap := s.teamSnapshot()
	if len(snap.members) != 3 || snap.idx["c"] != 2 {
		t.Fatalf("flatten/index wrong: %+v", snap)
	}
}

// ---- 组D: LoadTierOfEntry (0xa2b860) + monsterAggroDrop (0xa37720) SEM-DIFF fixes ----

func TestLoadTierOfEntryOrigThresholds(t *testing.T) {
	mk := func(load, cap int) *aoiEntry {
		return &aoiEntry{LoadCur: load, LoadMax: cap, Level: 50}
	}
	if LoadTierOfEntry(nil) != 1 {
		t.Fatalf("nil entry must be tier 1 (ORIG zero-info default)")
	}
	if got := LoadTierOfEntry(mk(0, 0)); got != 1 {
		t.Fatalf("no cap → tier 1, got %d", got)
	}
	if got := LoadTierOfEntry(mk(10, 100)); got != 0 {
		t.Fatalf("load<=cap/2 → tier 0, got %d", got)
	}
	if got := LoadTierOfEntry(mk(50, 100)); got != 0 {
		t.Fatalf("load == cap/2 is tier 0 (ORIG >= is inclusive), got %d", got)
	}
	if got := LoadTierOfEntry(mk(51, 100)); got != 1 {
		t.Fatalf("cap/2 < load <= cap → tier 1, got %d", got)
	}
	if got := LoadTierOfEntry(mk(150, 100)); got != 2 {
		t.Fatalf("cap < load <= 2*cap → tier 2, got %d", got)
	}
	if got := LoadTierOfEntry(mk(201, 100)); got != 3 {
		t.Fatalf("load > 2*cap → tier 3, got %d", got)
	}
	if got := LoadTierOfEntry(mk(200, 100)); got != 2 {
		t.Fatalf("load == 2*cap is tier 2 (cap*200 < l100 false), got %d", got)
	}
}

func TestMonsterAggroDropClearsTargetEID(t *testing.T) {
	s := newC1r6Server()
	m := &monsterRec{Aggro: map[int32]float64{7: 1.5, 8: 2.5}, TargetEID: 7}
	s.monsterAggroDrop(m, 7)
	if _, still := m.Aggro[7]; still {
		t.Fatalf("aggro entry not removed")
	}
	if m.TargetEID != 0 {
		t.Fatalf("TargetEID not zeroed when dropping the current target: %d", m.TargetEID)
	}
	m.TargetEID = 9
	s.monsterAggroDrop(m, 8)
	if m.TargetEID != 9 {
		t.Fatalf("TargetEID must survive drops of other eids: %d", m.TargetEID)
	}
	s.monsterAggroDrop(nil, 1) // no panic
}
