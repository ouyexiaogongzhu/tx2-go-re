// actcode Manager ported from zword actcode--Manager.*.c + actcode.New
// (tw2server.exe). New @0x7d41a0 builds the manager over the store DB with
// the original's defaults (daily<=0 -> 30, hour>23 -> 4, length outside
// [8,32] -> 16) and a random-keyed Gen (NewGen @0x7d34a0). RefreshNow feeds
// the batch through (*Gen).Next @0x7d3600.
package actcode

import (
	"database/sql"
	"os"
	"strings"
	"time"

	"tx2/internal/store"
)

// New builds a Manager over the store DB. daily/hour/length configure the
// regeneration schedule; logFile receives the generated batch. nil db or log
// is rejected (the original logs and returns nil).
func New(db *store.Db, log store.Logger, daily, hour, length int, logFile string) *Manager {
	if db == nil {
		return nil
	}
	if log == nil {
		return nil
	}
	gen := NewGen()
	if gen == nil {
		return nil
	}
	if daily <= 0 {
		daily = 30
	}
	if hour > 23 {
		hour = 4
	}
	if length < 8 || length > 32 {
		length = 16
	}
	return &Manager{
		db:      db,
		log:     log,
		gen:     gen,
		daily:   daily,
		hour:    hour,
		length:  length,
		logFile: logFile,
	}
}

// Start kicks off the regeneration timer.
func (s *Manager) Start() {
	s.scheduleNext()
}

func (s *Manager) scheduleNext() {
	if s.stopped != 0 {
		return
	}
	now := time.Now()
	next := time.Date(now.Year(), now.Month(), now.Day(), s.hour, 0, 0, 0, now.Location())
	if !next.After(now) {
		next = next.Add(time.Duration(s.daily) * 24 * time.Hour)
	}
	s.timer = time.AfterFunc(time.Until(next), func() { s.tick() })
}

func (s *Manager) tick() {
	if s.stopped != 0 {
		return
	}
	s.RefreshNow()
	s.scheduleNext()
}

// tick_fm is the func-value form recovered from symbols.
func (s *Manager) tick_fm() { s.tick() }

// RefreshNow regenerates the current batch and persists it. The batch holds
// `daily` codes of `length` characters (the original passes daily as the Next
// count and length as the code width).
func (s *Manager) RefreshNow() {
	batch := time.Now().Format("20060102")
	codes := s.gen.Next(s.daily, s.length)
	rows := make([]store.ActCodeRow, 0, len(codes))
	now := time.Now().Unix()
	for _, c := range codes {
		rows = append(rows, store.ActCodeRow{Code: c, Batch: batch, CreatedAt: now})
	}
	if err := s.db.ReplaceActCodes(rows); err != nil {
		if s.log != nil {
			s.log.Error("actcode refresh", err)
		}
		return
	}
	s.mu.Lock()
	s.lastBatch = batch
	s.mu.Unlock()
	s.writeLogFile()
}

func (s *Manager) writeLogFile() {
	if s.logFile == "" {
		return
	}
	s.mu.Lock()
	batch := s.lastBatch
	s.mu.Unlock()
	rows, err := s.db.ListActCodes(batch)
	if err != nil {
		return
	}
	var sb strings.Builder
	for _, r := range rows {
		sb.WriteString(r.Code)
		sb.WriteByte('\n')
	}
	_ = os.WriteFile(s.logFile, []byte(sb.String()), 0o644)
}

// Bind attaches a code to an account.
func (s *Manager) Bind(account, code string) error {
	c := Normalize(code)
	batch := time.Now().Format("20060102")
	return s.db.SetAccountActCode(account, c, batch)
}

// Consume marks a code used by account. store.Db.ConsumeActCode matches
// `usedAt IS NULL` but ReplaceActCodes stores the zero value 0 — run a
// 0-tolerant update here (store fix noted in report).
func (s *Manager) Consume(code, by string) error {
	c := Normalize(code)
	return s.db.Tx(func(tx *sql.Tx) error {
		_, err := tx.Exec(`UPDATE act_codes SET usedAt=?, usedBy=? WHERE code=? AND (usedAt IS NULL OR usedAt=0)`, time.Now().Unix(), by, c)
		return err
	})
}

// Release frees a consumed code.
func (s *Manager) Release(code string) error {
	return s.db.ReleaseActCode(Normalize(code), "")
}

// CountFree returns the number of unused codes in the current batch.
func (s *Manager) CountFree() int {
	// CountActCodes counts `usedAt IS NULL`, but ReplaceActCodes inserts the
	// zero UsedAt as 0 (not NULL) — count the batch rows directly instead.
	rows := s.FreeCodes(0)
	if len(rows) > 0 {
		return len(rows)
	}
	s.mu.Lock()
	batch := s.lastBatch
	s.mu.Unlock()
	if batch == "" {
		batch = time.Now().Format("20060102")
	}
	total, err := s.db.CountActCodes(batch)
	if err != nil {
		return 0
	}
	used := 0
	rows2, err := s.db.ListActCodes(batch)
	if err == nil {
		for _, r := range rows2 {
			if r.UsedAt > 0 {
				used++
			}
		}
	}
	if total-used < 0 {
		return 0
	}
	return total - used
}

// Normalize upper-cases and strips separators from a user-entered code.
func Normalize(s string) string {
	var sb strings.Builder
	for _, r := range strings.ToUpper(strings.TrimSpace(s)) {
		if strings.ContainsRune(alphabet, r) {
			sb.WriteRune(r)
		}
	}
	return sb.String()
}

// LooksLikeCode reports whether every byte of s is in the code alphabet.
// decompile-verified: actcode--LooksLikeCode.c - IndexByteString over the
// alphabet for each byte; any miss returns false. No normalization, no length window.
func LooksLikeCode(s string) bool {
	for i := 0; i < len(s); i++ {
		if strings.IndexByte(alphabet, s[i]) < 0 {
			return false
		}
	}
	return true
}

// Mask renders a code for logs: first4....last4.
func Mask(s string) string {
	n := Normalize(s)
	if len(n) <= 8 {
		return n
	}
	return n[:4] + "…" + n[len(n)-4:]
}
// ListActCodes returns every code incl. used rows (ORIG func29 calls
// store.Db.ListActCodes(db, 0, 0) = batch "", limit 0 = full list;
// gm-batch8-respec §1.3, pk-4b1da582).
func (s *Manager) ListActCodes() ([]store.ActCodeRow, error) {
	return s.db.ListActCodes("", 0)
}


// Config getters for the GM actcode list (ORIG mgr+0x20/0x28/0x30/0x38;
// gm-batch8-respec §1.1 top keys daily/hour/length/logFile).
func (s *Manager) Daily() int    { return s.daily }
func (s *Manager) Hour() int     { return s.hour }
func (s *Manager) Length() int   { return s.length }
func (s *Manager) LogFile() string { return s.logFile }
