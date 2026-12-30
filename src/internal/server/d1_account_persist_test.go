package server

import (
	"path/filepath"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

// D1 (w4-d1-20261221) slice tests — 帳號/角色生命週期落盤閉環.
// ORIG anchors: persistRoleData @0xae7f40, roleSaveTick @0xae9ac0,
// c0LogoutTick @0x9848e0, roleSaveSkipReason / roleSaveFingerprint @0xae8d40
// (pseudo server--__*Server.*.c / server--roleSave*.c).
//
// Lifecycle under test: 登入 → 選角 → 改屬性 → 登出 → 重登, with the
// characters row surviving a store reopen (the cluster-restart analogue) and
// matching the persisted-column pattern of the ORIG tbl_Avatar rows
// (tw2-snap.db, 51 avatar rows) for the shared domains:
// cash / spaceNo↔spaceID / hp / sp / pp / exp / attrib / attrib_point /
// quests / equipment / inv / real_skills / shortcut / friends.

func d1SeedEntry(t *testing.T, st *store.Store, s *Server, name string, space uint32) (*aoiEntry, *session.Session) {
	t.Helper()
	c := &store.Character{
		Account: "v", Name: name, NameHex: hexOf(name), Level: 70,
		Cash: 500, HP: 100, SP: 80, PP: 10, Exp: 1234, SpaceID: space,
	}
	c.PosX, c.PosY, c.PosZ = 1.0, 2.0, 3.0
	if err := st.AddCharacter(c); err != nil {
		t.Fatalf("AddCharacter %q: %v", name, err)
	}
	sess := session.New(&logg.Logger{}, 1)
	sess.Account = "v"
	sess.Selected = name
	sess.CharDBID = c.ID
	sess.AvatarDbid = c.AvatarDbid
	e := &aoiEntry{
		Key: worldKey(2, space), Sess: sess, EID: 2, WireEID: 2,
		Name: name, NameHex: hexOf(name), SpaceID: space,
		Pos: [3]float64{1.0, 2.0, 3.0}, Home: [3]float64{1.0, 2.0, 3.0},
		RoleLoaded: true, Cash: c.Cash, PP: c.PP, HP: c.HP, SP: c.SP,
		Level: c.Level, Exp: c.Exp,
		EnteredAt: time.Now(),
	}
	s.worldSet(e.Key, e)
	return e, sess
}

func hexOf(s string) string {
	const hexd = "0123456789abcdef"
	out := make([]byte, 0, len(s)*2)
	for i := 0; i < len(s); i++ {
		out = append(out, hexd[s[i]>>4], hexd[s[i]&0xf])
	}
	return string(out)
}

func TestD1RoleSaveSkipReason(t *testing.T) {
	if got := roleSaveSkipReason(nil); got == "" {
		t.Fatalf("nil entry must yield a skip reason")
	}
	e := &aoiEntry{}
	if got := roleSaveSkipReason(e); got == "" {
		t.Fatalf("session-less entry must yield a skip reason")
	}
	e.Sess = &session.Session{CharDBID: 0}
	if got := roleSaveSkipReason(e); got == "" {
		t.Fatalf("charDBID=0 entry must yield a skip reason (ORIG id<=0 gate)")
	}
	e.Sess = &session.Session{CharDBID: 42}
	if got := roleSaveSkipReason(e); got != "" {
		t.Fatalf("charDBID>0 must NOT skip, got %q", got)
	}
}

func TestD1PersistRoleDataFullChain(t *testing.T) {
	db := filepath.Join(t.TempDir(), "d1chain.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})
	e, _ := d1SeedEntry(t, st, s, "D1Chain", 4)
	e.Shortcut = []uint8{1, 2, 3, 4}
	e.Quests = []int{9001, 9002}
	e.QuestFlags = []uint32{7}
	e.Inventory = []store.InvSlot{{Page: 0, Pos: 0, ID: 111, Count: 3}}
	e.Equipment = []store.EquipSlot{{Part: 1, ID: 222, Count: 1}}
	e.Skills = []int{5001}
	e.SkillData = store.SkillData{Memory: [6][2][2]int{{{3, 5001}}}}
	e.AttribAdd = [6]int{5, 0, 0, 0, 0, 0}
	e.AttribPoint = 5

	if errs := s.persistRoleData(e, "test"); errs != 0 {
		t.Fatalf("persistRoleData returned %d errors, want 0", errs)
	}
	// 改屬性 persistence rides the attr-op path (ORIG saves attrib in the
	// attr handler, not in persistRoleData) — mirror gm3's save.
	s.gmSaveCharAttrib(e)
	// ORIG: the fp commit belongs to roleSaveTick on success, not here.
	if e.roleSavedN != 0 {
		t.Fatalf("persistRoleData must not commit roleSavedN (ORIG +0x140 is roleSaveTick's), got %d", e.roleSavedN)
	}
	st.Close()

	st2, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("reopen: %v", err)
	}
	defer st2.Close()
	rows, err := st2.ListCharacters("v")
	if err != nil || len(rows) != 1 {
		t.Fatalf("ListCharacters: %v n=%d", err, len(rows))
	}
	got := rows[0]
	if got.Cash != 500 || got.Exp != 1234 || got.Level != 70 || got.HP != 100 || got.SP != 80 {
		t.Fatalf("vitals/exp/cash pattern drifted: %+v", got)
	}
	if got.SpaceID != 4 || got.PosX != 1.0 || got.PosY != 2.0 || got.PosZ != 3.0 {
		t.Fatalf("ORIG spaceNo/pos pattern (ORIG exp write carries ToLocal) got space=%d pos=(%v,%v,%v)", got.SpaceID, got.PosX, got.PosY, got.PosZ)
	}
	if len(got.Inventory) != 1 || got.Inventory[0].ID != 111 {
		t.Fatalf("inventory row lost: %+v", got.Inventory)
	}
	if len(got.Equipment) != 1 || got.Equipment[0].ID != 222 {
		t.Fatalf("equipment row lost: %+v", got.Equipment)
	}
	if len(got.Skills) != 1 || got.Skills[0] != 5001 {
		t.Fatalf("skills lost: %+v", got.Skills)
	}
	if got.SkillData.Memory[0][0][0] != 3 || got.SkillData.Memory[0][0][1] != 5001 {
		t.Fatalf("skillData lost: %+v", got.SkillData.Memory)
	}
	if len(got.Shortcut) != 4 {
		t.Fatalf("shortcut lost: %+v", got.Shortcut)
	}
	if len(got.Quests) != 2 || got.Quests[0] != 9001 {
		t.Fatalf("quests lost: %+v", got.Quests)
	}
	if got.AttribAdd[0] != 5 || got.AttribPoint != 5 {
		t.Fatalf("attrib lost: add=%v point=%d", got.AttribAdd, got.AttribPoint)
	}
}

func TestD1RoleSaveTickFingerprintDedup(t *testing.T) {
	t.Setenv("TW2_ROLE_SAVE_MS", "1")
	db := filepath.Join(t.TempDir(), "d1tick.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})
	e, _ := d1SeedEntry(t, st, s, "D1Tick", 4)

	s.roleSaveTick()
	if e.roleSavedN != 1 {
		t.Fatalf("first tick must save (roleSavedN=1), got %d", e.roleSavedN)
	}
	// unchanged entry: fingerprint-equal -> skip, no second write
	// R351 gate: roleSaveTick now honours TW2_ROLE_SAVE_MS as scan cadence;
	// rewind the scan clock to exercise the dedup logic itself.
	s.roleScanAt = time.Now().Add(-time.Hour)
	s.roleSaveTick()
	if e.roleSavedN != 1 {
		t.Fatalf("unchanged entry must be deduped (roleSavedN=1), got %d", e.roleSavedN)
	}
	// 改個屬性-style change: fingerprint must move, tick must re-save
	e.AttribAdd[2] += 3
	e.Exp += 9
	s.gmSaveCharAttrib(e) // attr-op persist path (ORIG attrib saves live in the attr handler)
	if roleSaveFingerprint(e) == e.roleSavedFP {
		t.Fatalf("fingerprint did not move after attribute/exp change")
	}
	s.roleScanAt = time.Now().Add(-time.Hour)
	s.roleSaveTick()
	if e.roleSavedN != 2 {
		t.Fatalf("changed entry must re-save (roleSavedN=2), got %d", e.roleSavedN)
	}
	rows, _ := st.ListCharacters("v")
	if len(rows) != 1 || rows[0].Exp != 1243 || rows[0].AttribAdd[2] != 3 {
		t.Fatalf("re-login readback drifted: exp=%v add=%v", rows[0].Exp, rows[0].AttribAdd)
	}
	// disabled interval: TW2_ROLE_SAVE_MS<=0 must be a no-op (ORIG g_19d74f8 gate)
	t.Setenv("TW2_ROLE_SAVE_MS", "0")
	e.roleSavedN = 0
	s.roleSaveTick()
	if e.roleSavedN != 0 {
		t.Fatalf("disabled interval must not save")
	}
}

func TestD1LogoutSweepReLogin(t *testing.T) {
	t.Setenv("TW2_C0_LOGOUT_MS", "50")
	db := filepath.Join(t.TempDir(), "d1logout.db")
	st, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	s := New(st, &logg.Logger{})
	e, sess := d1SeedEntry(t, st, s, "D1Logout", 4)
	e.Cash += 77 // mid-session gain before logout

	// 登出: onDisconnect persists immediately, avatar lingers in-world
	// (ORIG logout stamp +0xad0) until the c0LogoutTick grace expires.
	s.onDisconnect(sess)
	if got := s.worldGet(e.Key); got == nil {
		t.Fatalf("avatar must linger in-world during the logout grace (ORIG c0LogoutTick semantics)")
	}
	if sess.C0LogoutAt.IsZero() {
		t.Fatalf("logout stamp (ORIG +0xad0) not set on session")
	}
	// within grace: sweep must NOT remove
	s.c0LogoutTick()
	if s.worldGet(e.Key) == nil {
		t.Fatalf("avatar swept before the TW2_C0_LOGOUT_MS grace expired")
	}
	// after grace: sweep removes (teamForget + aoiLeave + world teardown)
	time.Sleep(70 * time.Millisecond)
	s.c0LogoutTick()
	if s.worldGet(e.Key) != nil {
		t.Fatalf("avatar not swept after grace expiry")
	}
	// bots are exempt from the sweep (ORIG name[0:4]=="bota:" check)
	eb, sb := d1SeedEntry(t, st, s, "bot:x1", 4)
	sb.C0LogoutAt = time.Now().Add(-time.Hour)
	s.c0LogoutTick()
	if s.worldGet(eb.Key) == nil {
		t.Fatalf("bot-prefixed avatar must be exempt from the c0LogoutTick sweep")
	}
	st.Close()

	// 重登: reopen the store — rows must carry the logout-time values.
	st2, err := store.New(nil, db, "")
	if err != nil {
		t.Fatalf("reopen: %v", err)
	}
	defer st2.Close()
	rows, err := st2.ListCharacters("v")
	if err != nil {
		t.Fatalf("ListCharacters: %v", err)
	}
	var got *store.Character
	for _, r := range rows {
		if r.Name == "D1Logout" {
			got = r
		}
	}
	if got == nil {
		t.Fatalf("D1Logout row missing after logout+relogin")
	}
	if got.Cash != 577 {
		t.Fatalf("mid-session cash gain not persisted: cash=%d want 577", got.Cash)
	}
	if got.Level != 70 || got.SpaceID != 4 {
		t.Fatalf("ORIG row pattern drifted on relogin: %+v", got)
	}
}

func TestD1FingerprintCoversPersistedDomains(t *testing.T) {
	e := &aoiEntry{HP: 10, SP: 20, Exp: 30, Cash: 40, Level: 5}
	base := roleSaveFingerprint(e)
	same := roleSaveFingerprint(e)
	if same != base {
		t.Fatalf("fingerprint not stable for identical state")
	}
	// every ORIG fingerprint domain must move the hash
	bump := func(f func()) {
		f()
		if roleSaveFingerprint(e) == base {
			t.Fatalf("fingerprint ignored a domain change")
		}
		e = &aoiEntry{HP: 10, SP: 20, Exp: 30, Cash: 40, Level: 5}
	}
	bump(func() { e.Cash = 41 })
	bump(func() { e.PP = 2 })
	bump(func() { e.HP = 11 })
	bump(func() { e.SP = 21 })
	bump(func() { e.Exp = 31 })
	bump(func() { e.Level = 6 })
	bump(func() { e.Quests = []int{1} })
	bump(func() { e.QuestFlags = []uint32{1} })
	bump(func() { e.QuestProgress = map[int]map[int]int{1: {2: 3}} })
	bump(func() { e.Inventory = []store.InvSlot{{ID: 9}} })
	bump(func() { e.Equipment = []store.EquipSlot{{ID: 9}} })
	bump(func() { e.Skills = []int{9} })
	bump(func() { e.SkillData = store.SkillData{Memory: [6][2][2]int{{{1, 2}}}} })
	bump(func() { e.Shortcut = []uint8{9} })
	bump(func() { e.Souls = append(e.Souls, protocol.SoulVal{Index: 1, Prototype: 2}) })
}
