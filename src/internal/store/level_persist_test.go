package store

import "testing"

// Lane 85 level-persist-load (2026-12-30): ORIG SaveCharacterExp writes the
// combined `UPDATE characters SET level=?, exp=? WHERE id=?` (47 chars =
// 0x2f query in the tw2106serverc binary string table; roleSaveFingerprint
// domain "{exp, level}" corroborates). The Go port dropped the level=? column,
// so DB level stayed at the creation value and relogin reset the level
// (tw2cluster-20261230.log: persistRoleData level=2 exp=40 -> level=1 exp=40).
func TestSaveCharacterExpKeepsLevel(t *testing.T) {
	s, err := New(nil, t.TempDir()+"/lpl.db", "")
	if err != nil {
		t.Fatal(err)
	}
	defer s.Close()
	c := &Character{Account: "lpl", Name: "LvlPersist", Level: 1}
	if err := s.AddCharacter(c); err != nil {
		t.Fatal(err)
	}
	c.Level, c.Exp = 2, 40 // levelup advanced session memory only
	if err := s.SaveCharacterExp(c); err != nil {
		t.Fatal(err)
	}
	got, err := s.FindCharacterByNameGlobal("LvlPersist")
	if err != nil || got == nil {
		t.Fatal("reload:", err)
	}
	if got.Level != 2 {
		t.Fatalf("reload level = %d, want 2 (exp=%d kept): DB level not updated by SaveCharacterExp", got.Level, got.Exp)
	}
	if got.Exp != 40 {
		t.Fatalf("reload exp = %d, want 40", got.Exp)
	}
}
