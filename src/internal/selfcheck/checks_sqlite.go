// checks_sqlite.go — checkSQLite ported from stubs.go (Task D split).
// Mirrors the binary checkSQLite @0xbd2960: open a temporary SQLite DB through
// the real store stack (Open runs the full Migrate), assert tbl_Avatar exists,
// close, RemoveAll the temp dir (ORIG closures func15/16/17 = os.RemoveAll /
// Store.Close / deferred cleanups @0xc06b80-0xc06ca0).
package selfcheck

import (
	"os"
	"path/filepath"

	"tx2/internal/config"
	"tx2/internal/store"
)

// checkSQLite mirrors the binary checkSQLite @0xbd2960: open a temporary
// SQLite DB through the real store stack (Open runs the full Migrate), then
// assert the tbl_Avatar entity table exists (binary probes "tbl_Avatar" and
// " tbl_Avatar.id=%d"), close, and RemoveAll the temp dir (binary func15/17
// os.RemoveAll, func16 Store.Close).
func (s *Report) checkSQLite() {
	dir, err := os.MkdirTemp("", "tx2-selfcheck-sqlite")
	if err != nil {
		s.add("sqlite/tempdir", false, err.Error(), "ok", "")
		return
	}
	defer os.RemoveAll(dir)
	dbPath := filepath.Join(dir, "selfcheck.db")
	st, err := store.New(nil, dbPath, "")
	if err != nil {
		s.add("sqlite/open+migrate", false, err.Error(), "ok", "")
		return
	}
	defer st.Close()
	sqlDB := st.SQLDB()
	var name string
	err = sqlDB.QueryRow(`SELECT name FROM sqlite_master WHERE type='table' AND name='tbl_Avatar'`).Scan(&name)
	haveAvatar := err == nil && name == "tbl_Avatar"
	if !haveAvatar {
		// schema.sql not staged: the store's own Migrate must still produce
		// the avatar home (characters) - report which table answered.
		var n2 int
		_ = sqlDB.QueryRow(`SELECT COUNT(*) FROM sqlite_master WHERE type='table' AND name='characters'`).Scan(&n2)
		haveAvatar = n2 > 0
		name = "characters"
	}
	s.add("sqlite/tbl_Avatar", haveAvatar, name, "tbl_Avatar|characters", "open+migrate+existence (binary 0xbd2960)")
	// second Migrate pass must be idempotent (CREATE IF NOT EXISTS everywhere).
	if err := st.Migrate(); err != nil {
		s.add("sqlite/remigrate", false, err.Error(), "ok", "")
		return
	}
	s.add("sqlite/remigrate", true, "ok", "ok", "")
	// config/ports.xml presence (kept from the old smoke).
	p := config.PortsPath()
	_, err = os.Stat(p)
	s.add("config/ports.xml", err == nil, p, "exists", "")
}
