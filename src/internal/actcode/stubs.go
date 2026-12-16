// actcode generates and manages activation codes (cdkey) over the store DB.
package actcode

import (
	"crypto/aes"
	"crypto/sha256"
	"database/sql"
	"encoding/binary"
	"fmt"
	"os"
	"strings"
	"time"

	"tx2/internal/store"
)

const alphabet = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789" // no I/O/0/1

// NewGen builds a code generator. key material is stretched to 32 bytes (AES-256).
func NewGen(seed string) *Gen {
	sum := sha256.Sum256([]byte(seed))
	blk, err := aes.NewCipher(sum[:])
	if err != nil {
		blk = nil // degenerate config; one() falls back to time-based codes
	}
	return &Gen{block: blk}
}

// Next returns a fresh batch of codes.
func (s *Gen) Next(n int) []string {
	out := make([]string, 0, n)
	for i := 0; i < n; i++ {
		out = append(out, s.one())
	}
	return out
}

// one encodes a counter through the block cipher into a 16-char code.
// behavior-inferred: seq encrypted with AES then mapped onto the alphabet.
func (s *Gen) one() string {
	s.mu.Lock()
	s.seq++
	seq := s.seq
	s.mu.Unlock()
	var raw [16]byte
	binary.LittleEndian.PutUint64(raw[0:8], uint64(time.Now().UnixNano()))
	binary.LittleEndian.PutUint64(raw[8:16], uint64(seq))
	if s.block != nil {
		var e [16]byte
		s.block.Encrypt(e[:], raw[:])
		raw = e
	}
	var sb strings.Builder
	for i := 0; i < 16; i += 4 {
		if i > 0 {
			sb.WriteByte('-')
		}
		v := binary.LittleEndian.Uint32(raw[i : i+4])
		for j := 0; j < 4; j++ {
			sb.WriteByte(alphabet[(v>>uint(j*5))%uint32(len(alphabet))])
		}
	}
	return sb.String()
}

// group4 renders a raw byte slice as grouped alphabet chars.
func group4(b []byte) string {
	var sb strings.Builder
	for i := 0; i+1 <= len(b); i += 2 {
		if i > 0 {
			sb.WriteByte('-')
		}
		v := uint32(b[i])<<8 | uint32(b[i+1])
		for j := 0; j < 4; j++ {
			sb.WriteByte(alphabet[(v>>uint(j*5))%uint32(len(alphabet))])
		}
	}
	return sb.String()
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

// New builds a Manager over the store DB. daily/hour/length configure the
// regeneration schedule; logFile receives the generated batch.
func New(db *store.Db, log store.Logger, daily, hour, length int, logFile string) *Manager {
	if daily <= 0 {
		daily = 1
	}
	if length <= 0 {
		length = 100
	}
	return &Manager{
		db:      db,
		log:     log,
		gen:     NewGen(os.Getenv("TW2_ACTCODE_SEED")),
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

// RefreshNow regenerates the current batch and persists it.
func (s *Manager) RefreshNow() {
	batch := time.Now().Format("20060102")
	codes := s.gen.Next(s.length)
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

var _ = fmt.Sprintf
