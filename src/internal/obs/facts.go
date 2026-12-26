// obs-l2 (task-1bc6bf89): business fact events at purchase-chain boundaries
// — one JSON object per line, stable key set. LOG ONLY: emission never
// alters business behavior and write failures are swallowed (best-effort
// evidence). rows is *int64: nil means "rows unknown" — 未知絕不記成 0
// (since D2 fix-w1 a zero-row write surfaces as sql.ErrNoRows in the store,
// but the fact layer still carries only ok/err, so unknown stays nil).
package obs

import (
	"encoding/json"
	"fmt"
	"os"
	"path/filepath"
	"sync"
	"sync/atomic"
)

// Fact event names — stable discriminator values of the "event" key.
const (
	FactPurchaseRequested  = "purchase_requested"
	FactPurchaseDecision   = "purchase_decision"
	FactCurrencyDebited    = "currency_debited"
	FactInventoryGranted   = "inventory_granted"
	FactResponseSent       = "response_sent"
	FactPersistAttempted   = "persist_attempted"
	FactPersistResult      = "persist_result"
	FactStoreUnavailable   = "store_unavailable"
	FactPersistPartial     = "partially_saved"
	FactTradeSwap          = "trade_swap"
	FactTradePersistFailed = "trade_persist_failed"
)

// Fact: struct order = JSON key order = the stable line format. Zero values
// are real values (cash 0, count 0) so nothing is omitempty; only rows is a
// pointer because "unknown" and "zero" must stay distinguishable.
type Fact struct {
	RunID        string `json:"run_id"`
	Event        string `json:"event"`
	SessionID    string `json:"session_id"`
	SessionEpoch int64  `json:"session_epoch"`
	CharacterRef string `json:"character_ref"`
	ActionID     string `json:"action_id"`
	AttemptID    string `json:"attempt_id"`
	EventSeq     uint64 `json:"event_seq"`

	Decision string `json:"decision"`
	Reason   string `json:"reason"`

	Unit     int64 `json:"unit"`
	Count    int64 `json:"count"`
	Total    int64 `json:"total"`
	ItemID   int64 `json:"item_id"`
	Page     int64 `json:"page"`
	Pos      int64 `json:"pos"`
	Slot     int64 `json:"slot"`
	DestPage int64 `json:"dest_page"`
	DestPos  int64 `json:"dest_pos"`

	CashBefore   int64 `json:"cash_before"`
	CashAfter    int64 `json:"cash_after"`
	DeltaCash    int64 `json:"delta_cash"`
	InvLenBefore int64 `json:"inv_len_before"`
	InvLenAfter  int64 `json:"inv_len_after"`

	ResultCode string   `json:"result_code"`
	FrameOps   []string `json:"frame_ops"`

	Target           string   `json:"target"`
	OK               bool     `json:"ok"`
	Err              string   `json:"err"`
	Rows             *int64   `json:"rows"`
	SaveID           string   `json:"save_id"`
	SnapshotRevision int64    `json:"snapshot_revision"`
	CoveredActions   []string `json:"covered_action_ids"`
	Side             string   `json:"side"`
	CounterpartRef   string   `json:"counterpart_ref"`
	TradeID          string   `json:"trade_id"`

	// SnapKnown: the cash/inv fields above were actually read from live
	// state for this purchase decision — false = snapshot absent (F3:
	// unknown must stay distinguishable from a real zero, same rule as
	// *Rows; a deny without it is never judgeable as "untouched").
	SnapKnown bool `json:"snap_known"`
}

// Facts writes fact lines to one JSONL file. Path: TW2_FACTS_FILE or
// run/facts-<service>.jsonl. The file opens lazily on the first event so an
// idle service leaves no artifacts.
type Facts struct {
	mu    sync.Mutex
	path  string
	f     *os.File
	tr    *Tracker
	runID string
	saves atomic.Int64
}

// OpenFacts resolves the output path (env wins over the run/ default) but
// does not touch the filesystem yet.
func OpenFacts(tr *Tracker, service string) *Facts {
	p := os.Getenv("TW2_FACTS_FILE")
	if p == "" {
		p = filepath.Join("run", "facts-"+service+".jsonl")
	}
	return &Facts{path: p, tr: tr, runID: envOr("TW2_RUN_ID", "unknown")}
}

// Path reports the resolved output path (for tests and ops tooling).
func (f *Facts) Path() string {
	if f == nil {
		return ""
	}
	return f.path
}

// Ctx fills the correlation header for one event (L1 Tracker keys).
func (f *Facts) Ctx(sessionID string, epoch int64, charRef, actionID, attemptID, event string) Fact {
	fct := Fact{
		RunID: f.runID, Event: event,
		SessionID: sessionID, SessionEpoch: epoch,
		CharacterRef: charRef, ActionID: actionID, AttemptID: attemptID,
	}
	if f != nil && f.tr != nil {
		fct.EventSeq = f.tr.NextSeq()
	}
	return fct
}

// NextSaveID hands out the next persist round id (save-N) and its ordinal
// (doubles as the snapshot revision: one version per full save round).
func (f *Facts) NextSaveID() (string, int64) {
	n := f.saves.Add(1)
	return fmt.Sprintf("save-%d", n), n
}

// Emit appends one line, opening the file lazily. Open or write failures are
// swallowed on purpose: facts are best-effort evidence and must never break
// the business path.
func (f *Facts) Emit(fct Fact) {
	if f == nil {
		return
	}
	b, err := json.Marshal(fct)
	if err != nil {
		return
	}
	f.mu.Lock()
	defer f.mu.Unlock()
	if f.f == nil {
		if err := os.MkdirAll(filepath.Dir(f.path), 0o755); err != nil {
			return
		}
		f.f, err = os.OpenFile(f.path, os.O_CREATE|os.O_WRONLY|os.O_APPEND, 0o644)
		if err != nil {
			f.f = nil
			return
		}
	}
	_, _ = f.f.Write(append(b, '\n'))
}
