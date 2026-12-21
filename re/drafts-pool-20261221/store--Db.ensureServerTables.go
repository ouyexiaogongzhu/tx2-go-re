package server

import (
	"context"
	"database/sql"
	"fmt"
)

// 由 byte-length 反推嘅 SQL 字面量；長度對得上，內容要對返 binary 核實。
const (
	sqlServerSchema = ""                                   // 0x2c0: CREATE TABLE IF NOT EXISTS ... 一批 server 表
	sqlListTables   = ""                                   // 0x1d : SELECT name FROM sqlite_master WHERE type='table'
	sqlCreateTable  = "CREATE TABLE IF NOT EXISTS %s (%s)" // TODO-orphan：ORIG 字面量 0x22+name+1B+ddl 未還原，殼帶 %s 供 Sprintf（vet printf 檢查）
	sqlServerIndex  = ""                                   // 0x40
	sqlServerCount  = ""                                   // 0x13: SELECT COUNT(*) ...
	sqlServerSeed   = ""                                   // 0x3d
	sqlServerSeedUp = ""                                   // 0x26: UPDATE ... SET ... = ? WHERE ... = ?
	sqlServerDone   = ""                                   // 0x17
)

var serverTables = [30]struct{ name, ddl string }{} // 0x1e 個 {name,ddl} descriptor

func (s *Db) ensureServerTables(ctx context.Context) error {
	if _, err := s.db.ExecContext(ctx, sqlServerSchema); err != nil {
		return err
	}

	rows, err := s.db.QueryContext(ctx, sqlListTables)
	if err != nil {
		return err
	}
	have := make(map[string]bool)
	for rows.Next() {
		var name string
		if err := rows.Scan(&name); err != nil {
			continue // scan 失敗當冇呢張表，下面照樣 CREATE IF NOT EXISTS
		}
		have[name] = true
	}
	rows.Close()

	for _, t := range serverTables {
		if have[t.name] {
			continue
		}
		if _, err := s.db.ExecContext(ctx, fmt.Sprintf(sqlCreateTable, t.name, t.ddl)); err != nil {
			return err
		}
	}

	if _, err := s.db.ExecContext(ctx, sqlServerIndex); err != nil {
		return err
	}
	if err := s.ensureColumn(ctx, serverColTable, serverColName, serverColDef); err != nil {
		return err
	}
	if err := s.backfillCharacterSchool(ctx); err != nil {
		return err
	}
	if err := s.backfillShortcutMirror(ctx); err != nil {
		return err
	}
	if err := s.ensureDakTables(ctx); err != nil {
		return err
	}
	if err := s.ensureConsignTables(ctx); err != nil {
		return err
	}
	if err := s.ensureActCodeTables(ctx); err != nil {
		return err
	}

	var n int
	if err := s.db.QueryRowContext(ctx, sqlServerCount).Scan(&n); err != nil || n >= 1 {
		return nil
	}

	seedRows, err := s.db.QueryContext(ctx, sqlServerSeed)
	if err != nil {
		return nil // ORIG 食呢個 error，直接 return nil
	}
	type seedRow struct {
		name string
		a, b int64
	}
	var seeds []seedRow
	for seedRows.Next() {
		var r seedRow
		if err := seedRows.Scan(&r.name, &r.a, &r.b); err != nil {
			continue // scan 失敗就跳過呢行
		}
		seeds = append(seeds, r)
	}
	seedRows.Close()

	if len(seeds) == 0 {
		_, err := s.db.ExecContext(ctx, sqlServerDone)
		return err
	}
	for _, r := range seeds {
		if v, ok := scaleFor(r.b); ok {
			if _, err := s.db.ExecContext(ctx, sqlServerSeedUp, v, r.name); err != nil {
				return err
			}
		}
	}
	_, err = s.db.ExecContext(ctx, sqlServerDone)
	return err
}

// scaleFor 對應 ORIG 度 g_13f5380[min(b,100)] 嗰張表；b<=1 係 0（唔寫），b>100 clamp 到 100。
// shortcut: 未知原表內容，先用 10^b 頂住；查到真表就換成 lookup slice。
func scaleFor(b int64) (int64, bool) {
	if b <= 1 {
		return 0, false
	}
	if b > 100 {
		b = 100
	}
	v := int64(1)
	for i := int64(0); i < b; i++ {
		nv := v * 10
		if nv < v { // overflow guard，對應 ORIG 個 v86 != v89 check
			return 0, false
		}
		v = nv
	}
	return v, true
}

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// 真 Db 在 tx2/internal/store/types.go:129（file/schemaSQL/log/db *sql.DB/remote/tables/…）。
// 真方法無 ctx 參數：ensureColumn(table, column, decl)（store_impl.go:1223）、
// backfillCharacterSchool(:1394)、backfillShortcutMirror(:1447)、ensureDakTables(:1365)、
// ensureConsignTables(:1349)、ensureActCodeTables(:1295)。本 draft 帶 ctx 形 + 三個 serverCol*
// 常數真體未還原；合併時搬入 store 包對齊真簽名。
type Db struct{ db *sql.DB }

func (s *Db) ensureColumn(ctx context.Context, table, column, decl string) error {
	_, _, _, _ = ctx, table, column, decl
	return nil
}

func (s *Db) backfillCharacterSchool(ctx context.Context) error { _ = ctx; return nil }
func (s *Db) backfillShortcutMirror(ctx context.Context) error  { _ = ctx; return nil }
func (s *Db) ensureDakTables(ctx context.Context) error         { _ = ctx; return nil }
func (s *Db) ensureConsignTables(ctx context.Context) error     { _ = ctx; return nil }
func (s *Db) ensureActCodeTables(ctx context.Context) error     { _ = ctx; return nil }

const (
	serverColTable = "servers" // TODO-orphan：ORIG 字面量未還原
	serverColName  = "name"
	serverColDef   = "TEXT"
)
