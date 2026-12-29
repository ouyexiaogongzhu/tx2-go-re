package store

import "testing"

// D2 (fix-w1): updateCharCol discards sql.Result, so a zero-row UPDATE (e.g.
// the character row vanished mid-session) is indistinguishable from success.
// The persist chain above needs zero rows to surface as an error.
func TestUpdateCharColZeroRowsIsError(t *testing.T) {
	s, err := New(nil, t.TempDir()+"/zrow.db", "")
	if err != nil {
		t.Fatal(err)
	}
	defer s.Close()
	c := &Character{Account: "zrow", Name: "ZRowChar", Level: 1}
	if err := s.AddCharacter(c); err != nil {
		t.Fatal(err)
	}
	s.db.bindGlobal() // updateCharCol rides the package-level handle, like saveCharSimple
	if err := updateCharCol(c.ID, "cash", 7); err != nil {
		t.Fatalf("existing row must save clean: %v", err)
	}
	if err := updateCharCol(c.ID+99999, "cash", 7); err == nil {
		t.Fatal("zero-row UPDATE must fail, got nil (fake success)")
	}
}
