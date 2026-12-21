package server

import "log"

// sqliteSelfcheckPrefix: ORIG concatstring2 嗰個 0x12 (18 bytes) 常數字串，
// 內容只由長度反推，改動時要同 ORIG 對齊。
const sqliteSelfcheckPrefix = "sqlite selfcheck: "

// checkSQLite 係 ORIG checkSQLite.func3：跑 R237 smoke probe，通過就回 true；
// 唔通過就印出 prefix + 擷取字串（ORIG 個 27 bytes captured string）再回 false。
func checkSQLite(s *Store, target string) bool {
	if R237SmokeForTest(s) {
		return true
	}
	log.Printf("%s%s", sqliteSelfcheckPrefix, target)
	return false
}

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// 真 Store 在 tx2/internal/store/types.go:257（log/db/dbFile/schemaSQL）。
// 真 R237SmokeForTest 在 tx2/internal/server/server_gm.go:792，簽名 () string 無參數，
// 同本 draft 嘅 (s *Store) bool 形唔同，未能直接 import；合併時對齊真形。
type Store struct{}

func R237SmokeForTest(s *Store) bool { return true }
