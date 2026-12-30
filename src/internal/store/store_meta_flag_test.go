package store

import (
	"path/filepath"
	"testing"
)

// consign-db-persist (#94): Migrate writes the meta schema_hash +
// schema_version flags and takes the short path on a matching hash
// (ORIG Db.Migrate @0x771f60 L91-104 + L356-381, 防重複遷移).
func TestMigrateWritesSchemaFlags(t *testing.T) {
	file := filepath.Join(t.TempDir(), "m.db")
	schema := "CREATE TABLE IF NOT EXISTS flagprobe (id INTEGER);"
	s, err := Open(file, schema, nil)
	if err != nil {
		t.Fatalf("open: %v", err)
	}
	defer s.Close()

	var hash string
	if err := s.db.QueryRow(`SELECT value FROM meta WHERE key = 'schema_hash'`).Scan(&hash); err != nil {
		t.Fatalf("schema_hash flag missing: %v", err)
	}
	if hash == "" {
		t.Fatal("schema_hash flag empty")
	}
	var ver string
	if err := s.db.QueryRow(`SELECT value FROM meta WHERE key = 'schema_version'`).Scan(&ver); err != nil || ver != "1" {
		t.Fatalf("schema_version flag = %q err=%v, want \"1\"", ver, err)
	}
	s.Close()

	// reopen with the SAME schema: hash matches -> short path, flags kept
	s2, err := Open(file, schema, nil)
	if err != nil {
		t.Fatalf("reopen: %v", err)
	}
	defer s2.Close()
	var hash2 string
	if err := s2.db.QueryRow(`SELECT value FROM meta WHERE key = 'schema_hash'`).Scan(&hash2); err != nil || hash2 != hash {
		t.Fatalf("flag after reopen = %q err=%v, want %q", hash2, err, hash)
	}
}
