package store

import (
	"database/sql"
	"errors"
	"testing"
)

// N1 (audit-fix-w1): the seven direct globalDB.Exec UPDATE saves discard
// sql.Result, so a zero-row UPDATE (character row vanished mid-session)
// passes as success. Same zero-row rule as updateCharCol (D2).
func TestSaveCharacterZeroRowsIsError(t *testing.T) {
	s, err := New(nil, t.TempDir()+"/n1zrow.db", "")
	if err != nil {
		t.Fatal(err)
	}
	defer s.Close()
	c := &Character{Account: "n1zrow", Name: "N1ZRow", Level: 1}
	if err := s.AddCharacter(c); err != nil {
		t.Fatal(err)
	}
	s.db.bindGlobal()
	ghost := &Character{ID: c.ID + 99999}
	saves := []struct {
		name string
		fn   func() error
	}{
		{"SaveCharacterAttrib", func() error { return s.db.SaveCharacterAttrib(ghost) }},
		{"SaveCharacterDeath", func() error { return s.db.SaveCharacterDeath(ghost) }},
		{"SaveCharacterVitals", func() error { return s.db.SaveCharacterVitals(ghost) }},
		{"SaveCharacterPosition", func() error { return s.db.SaveCharacterPosition(ghost) }},
		{"SaveCharacterQuests", func() error { return s.db.SaveCharacterQuests(ghost) }},
		{"SaveCharacterRevive", func() error { return s.db.SaveCharacterRevive(ghost) }},
		{"UpdateCharacterBirthplacePos", func() error { return s.db.UpdateCharacterBirthplacePos(ghost.ID, 1, 1, 2, 3, 0) }},
	}
	for _, sv := range saves {
		if err := sv.fn(); err == nil {
			t.Errorf("%s: zero-row UPDATE must fail, got nil (fake success)", sv.name)
		} else if !errors.Is(err, sql.ErrNoRows) {
			t.Errorf("%s: want sql.ErrNoRows, got %v", sv.name, err)
		}
	}
	// existing row: every save stays clean
	if err := s.db.SaveCharacterAttrib(c); err != nil {
		t.Fatalf("existing Attrib: %v", err)
	}
	if err := s.db.SaveCharacterDeath(c); err != nil {
		t.Fatalf("existing Death: %v", err)
	}
	if err := s.db.SaveCharacterVitals(c); err != nil {
		t.Fatalf("existing Vitals: %v", err)
	}
	if err := s.db.SaveCharacterPosition(c); err != nil {
		t.Fatalf("existing Position: %v", err)
	}
	if err := s.db.SaveCharacterQuests(c); err != nil {
		t.Fatalf("existing Quests: %v", err)
	}
	if err := s.db.SaveCharacterRevive(c); err != nil {
		t.Fatalf("existing Revive: %v", err)
	}
	if err := s.db.UpdateCharacterBirthplacePos(c.ID, 1, 1, 2, 3, 0); err != nil {
		t.Fatalf("existing Birthplace: %v", err)
	}
}
