// Command tx2seed seeds a test account + character (+ actcode batch) into a
// tx2-go-re SQLite store so the E2E harness (tw2e2e) can log in with known
// credentials.
//
// Password convention (server_login.go onLoginPacketLocked + store):
//   - the client wire digest is md5 hex of the plaintext (store.ClientPwdDigest)
//   - the stored value is pbkdf2 of that digest (store.HashPassword)
//   - the E2E login packet carries the digest after the account in the tail
//
// Usage:
//
//	tx2seed -db data/tw2.db [-schema data/schema.sql] [-account e2euser]
//	        [-password e2epass] [-char SeedChar] [-slot 1] [-actcode-batch e2e]
//
// Exit 0 on success; prints a one-line summary plus the wire digest.
package main

import (
	"encoding/hex"
	"flag"
	"fmt"
	"os"
	"path/filepath"
	"database/sql"
	"strings"
	"time"

	"tx2/internal/actcode"
	"tx2/internal/logg"
	"tx2/internal/store"
)

func main() {
	db := flag.String("db", "data/tw2.db", "sqlite db file")
	schema := flag.String("schema", "", `schema.sql path (optional; empty auto-detects <dbdir>/schema.sql)`)
	account := flag.String("account", "e2euser", "account name")
	password := flag.String("password", "e2epass", "plaintext password")
	charName := flag.String("char", "SeedChar", "character name")
	slot := flag.Int("slot", 1, "character slot")
	level := flag.Int("level", 1, "character level")
	school := flag.Int("school", 0, "character school")
	birthplace := flag.Int("birthplace", 1, "birthplace index")
	batch := flag.String("actcode-batch", "e2e", "actcode batch name")
	numCodes := flag.Int("actcodes", 8, "actcode rows to seed")
	quiet := flag.Bool("q", false, "only print the summary line")
	flag.Parse()

	if err := run(*db, *schema, *account, *password, *charName, *slot, *level, *school, *birthplace, *batch, *numCodes, *quiet); err != nil {
		fmt.Fprintf(os.Stderr, "tx2seed: %v\n", err)
		os.Exit(1)
	}
}

func run(db, schema, account, password, charName string, slot, level, school, birthplace int, batch string, numCodes int, quiet bool) error {
	if err := os.MkdirAll(filepath.Dir(db), 0o755); err != nil {
		return err
	}
	schemaSQL := ""
	if schema != "" {
		b, err := os.ReadFile(schema)
		if err != nil {
			return fmt.Errorf("read schema: %w", err)
		}
		schemaSQL = string(b)
	} else if cand := filepath.Join(filepath.Dir(db), "schema.sql"); fileExists(cand) {
		b, err := os.ReadFile(cand)
		if err == nil {
			schemaSQL = string(b)
		}
	}

	lg := logg.New("tx2seed", false, "")
	st, err := store.New(lg, db, schemaSQL)
	if err != nil {
		return fmt.Errorf("store open: %w", err)
	}
	defer st.Close()

	// ---- account + password ------------------------------------------------
	wireDigest := store.ClientPwdDigest(password) // md5 hex, what the client puts on the wire
	stored, err := store.HashPassword(wireDigest) // pbkdf2 of the wire digest
	if err != nil {
		return fmt.Errorf("hash: %w", err)
	}
	sqlDB := st.SQLDB()
	if sqlDB == nil {
		return fmt.Errorf("store has no sql db")
	}
	_, err = sqlDB.Exec(`INSERT INTO accounts(account,credential,createdAt) VALUES(?,?,?)
		ON CONFLICT(account) DO UPDATE SET credential=excluded.credential`,
		strings.TrimSpace(account), stored, time.Now().Format(time.RFC3339))
	if err != nil {
		return fmt.Errorf("upsert account: %w", err)
	}
	// self-check: the exact verification the server performs at login
	ok, err := st.Login(account, wireDigest)
	if err != nil {
		return fmt.Errorf("login verify: %w", err)
	}
	if !ok {
		return fmt.Errorf("login verify failed for %q (stored digest does not verify against wire digest)", account)
	}
	// HashPassword/VerifyPassword round trip on the plaintext too (task req).
	if ok2, err := store.VerifyPassword(stored, wireDigest); err != nil || !ok2 {
		return fmt.Errorf("VerifyPassword round trip: ok=%v err=%v", ok2, err)
	}

	// ---- character ----------------------------------------------------------
	// Appearance: 25-byte look blob as hex (5 x u16 parts + 5 x u8 stars = 15B
	// padded to 25B); Physique: 9B (school,sex,face,scale f32,hair,hairColor).
	look := make([]byte, 25)
	for i := range look {
		look[i] = byte(0x30 + i%10)
	}
	physique := []byte{byte(school & 7), 1, byte(birthplace & 0xff), 0x00, 0x80, 0x3f, 0, 0, 0}
	nameHex := hex.EncodeToString([]byte(charName))
	c := &store.Character{
		Account:    account,
		Slot:       slot,
		Name:       charName,
		NameHex:    nameHex,
		Level:      level,
		Appearance: hex.EncodeToString(look),
		Physique:   hex.EncodeToString(physique),
		School:     school,
		Birthplace: birthplace,
		BirthBP:    birthplace,
	}
	// characters has no UNIQUE index, so AddCharacter never conflicts — look
	// the row up first or every re-seed inserts a duplicate (observed live).
	var seedID int64
	err = sqlDB.QueryRow(`SELECT id FROM characters WHERE account=? AND name=?`,
		account, charName).Scan(&seedID)
	switch {
	case err == sql.ErrNoRows:
		if err := st.AddCharacter(c); err != nil {
			return fmt.Errorf("add character: %w", err)
		}
	case err != nil:
		return fmt.Errorf("lookup character: %w", err)
	default:
		// idempotent re-seed: refresh the existing row instead of inserting
		if _, err := sqlDB.Exec(`UPDATE characters SET name=?, nameHex=?, level=?, appearance=?, physique=?, school=?, birthplace=?
			WHERE id=?`,
			charName, nameHex, level, c.Appearance, c.Physique, school, birthplace, seedID); err != nil {
			return fmt.Errorf("reseed character: %w", err)
		}
		c.ID = seedID
	}
	if err := st.EnsureAvatar(c); err != nil {
		return fmt.Errorf("ensure avatar: %w", err)
	}
	// spawn position + space so selectCharacter lands somewhere sane
	// (single-table schema: posX/posY/posZ/spaceID live on characters)
	if _, err := sqlDB.Exec(`UPDATE characters SET posX=?, posY=?, posZ=?, spaceID=?, savedAt=? WHERE id=?`,
		100.0, 0.0, 100.0, 1, time.Now().Format(time.RFC3339), c.ID); err != nil {
		return fmt.Errorf("seed position: %w", err)
	}

	// ---- actcodes -----------------------------------------------------------
	codeCount := 0
	if numCodes > 0 {
		gen := actcode.NewGenSeed("tx2seed-" + batch)
		codes := gen.Next(numCodes, 16)
		now := time.Now().Unix()
		for i, code := range codes {
			_, err := sqlDB.Exec(`INSERT INTO act_codes (code, batch, createdAt, usedAt, usedBy)
				VALUES (?,?,?,NULL,'') ON CONFLICT(code) DO UPDATE SET batch=excluded.batch`,
				code, batch, now+int64(i))
			if err != nil {
				return fmt.Errorf("seed actcode %s: %w", code, err)
			}
			codeCount++
		}
		_, err = sqlDB.Exec(`INSERT INTO accounts(account,actCode,createdAt) VALUES(?,?,?) ON CONFLICT(account) DO UPDATE SET actCode=excluded.actCode`,
			account, codes[0], time.Now().Format(time.RFC3339))
		if err != nil {
			return fmt.Errorf("bind actcode: %w", err)
		}
	}

	if !quiet {
		fmt.Fprintf(os.Stderr, "tx2seed: db=%s account=%s pwd=%s wireDigest=md5:%s char=%q id=%d slot=%d space=1 pos=(100,0,100) actcodes=%d batch=%s\n",
			db, account, password, wireDigest, charName, c.ID, slot, codeCount, batch)
	}
	fmt.Printf("TX2SEED_OK account=%s pwd=%s digest=%s char=%s charID=%d slot=%d actcodes=%d\n",
		account, password, wireDigest, charName, c.ID, slot, codeCount)
	return nil
}

func fileExists(p string) bool {
	_, err := os.Stat(p)
	return err == nil
}