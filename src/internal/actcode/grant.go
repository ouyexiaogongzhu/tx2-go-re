// actcode Manager extensions ported from zword actcode--*.c +
// tw2actcode--actCodeOn/onOff.c: grant/free-code selection, on/off gating
// (env TW2_ACTCODE + account.xml actcode attr), and batch helpers.
package actcode

import (
	"database/sql"
	"errors"
	"strings"
	"time"

	"tx2/internal/store"
)

// ErrNoFreeActCode: the current batch has no unused codes.
var ErrNoFreeActCode = errors.New("actcode: no free codes in batch")

// OnOff reports whether the actcode gate is enabled: env TW2_ACTCODE (off
// when "0"/"false") AND, when accountXMLVal >= 0, the account.xml actcode
// attribute (tw2actcode--actCodeOn.c: env wins only when explicitly set).
func OnOff(envVal string, accountXMLVal int) bool {
	e := strings.TrimSpace(strings.ToLower(envVal))
	if e != "" {
		return e != "0" && e != "false" && e != "off" && e != "no"
	}
	return accountXMLVal != 0
}

// Grant binds a free code from the current batch to account and consumes it
// (actcode--Manager.Consume + store.Db.SetAccountActCode). Returns the code.
// NOTE: store.Db.ConsumeActCode matches `usedAt IS NULL`, but
// ReplaceActCodes inserts the zero value 0 (not NULL) — so the consume runs
// through Tx with a 0-tolerant predicate here (store fix noted in report).
func (s *Manager) Grant(account string) (string, error) {
	batch := s.currentBatch()
	rows, err := s.db.ListActCodes(batch)
	if err != nil {
		return "", err
	}
	for _, r := range rows {
		if r.UsedAt > 0 {
			continue
		}
		now := time.Now().Unix()
		if err := s.db.Tx(func(tx *sql.Tx) error {
			_, err := tx.Exec(`UPDATE act_codes SET usedAt=?, usedBy=? WHERE code=? AND (usedAt IS NULL OR usedAt=0)`, now, account, r.Code)
			return err
		}); err != nil {
			return "", err
		}
		if err := s.db.SetAccountActCode(account, r.Code, time.Now().Format("20060102")); err != nil {
			return "", err
		}
		return r.Code, nil
	}
	return "", ErrNoFreeActCode
}

// currentBatch returns the manager's last generated batch, falling back to
// the store's most recent one (store.Db.ActCodeBatchAt).
func (s *Manager) currentBatch() string {
	s.mu.Lock()
	b := s.lastBatch
	s.mu.Unlock()
	if b != "" {
		return b
	}
	if batch, err := s.db.ActCodeBatchAt(); err == nil && batch != "" {
		return batch
	}
	return time.Now().Format("20060102")
}

// AccountActCode returns the act code bound to an account (store.Db passthrough).
func (s *Manager) AccountActCode(account string) (string, error) {
	return s.db.AccountActCode(account)
}

// FreeCodes returns the unused codes of the current batch (GM listing).
func (s *Manager) FreeCodes(limit int) []store.ActCodeRow {
	rows, err := s.db.ListActCodes(s.currentBatch())
	if err != nil {
		return nil
	}
	var out []store.ActCodeRow
	for _, r := range rows {
		if r.UsedAt == 0 {
			out = append(out, r)
			if limit > 0 && len(out) >= limit {
				break
			}
		}
	}
	return out
}
