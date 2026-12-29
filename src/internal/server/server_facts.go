// obs-l2 (task-1bc6bf89): purchase-chain fact emission — observation glue
// only. Every helper is append-only logging around existing business
// statements; no business branch reads any of it (只記不改行為).
package server

import (
	"fmt"
	"hash/fnv"

	"tx2/internal/obs"
	"tx2/internal/session"
)

// EnableFacts turns on obs-l2 emission (TW2_FACTS_FILE or
// run/facts-<service>.jsonl). The game service main calls it; unit tests
// leave facts nil so no run/ artifacts appear under src/.
func (s *Server) EnableFacts(service string) {
	if s.facts != nil {
		return
	}
	if s.tracker == nil {
		s.tracker = obs.NewTracker()
	}
	s.facts = obs.OpenFacts(s.tracker, service)
}

// factAttemptID: stable attempt identity = fnv32a of the request tuple
// (session|item|page|pos|count|destPos). A byte-identical re-sent frame
// hashes equal so R-PUR-06 can flag the second debit under one attempt;
// a genuine repurchase with a different count/slot/destPos hashes apart
// (D5: golden 同鍵不同 destPos 隔 242ms 兩筆全額，shop-d5-uplink-verify.md).
func factAttemptID(sessTag string, itemID int, page, pos int, count uint32, destPos int) string {
	h := fnv.New32a()
	fmt.Fprintf(h, "%s|%d|%d|%d|%d|%d", sessTag, itemID, page, pos, count, destPos)
	return fmt.Sprintf("att-%08x", h.Sum32())
}

func sessTagOf(sess *session.Session) string {
	if sess == nil {
		return ""
	}
	return sess.Tag
}

// factNewAction mints a fresh action id; "" when facts are off.
func (s *Server) factNewAction() string {
	if s.tracker == nil {
		return ""
	}
	return fmt.Sprintf("act-%d", s.tracker.NextSeq())
}

// factCharRef maps an entry name to its stable anonymous ref.
func (s *Server) factCharRef(e *aoiEntry) string {
	if s.tracker == nil || e == nil {
		return ""
	}
	return s.tracker.CharRef(e.Name)
}

// factCtx builds the correlation header for one event; zero Fact when facts
// are off (Emit on the zero value is still a no-op).
func (s *Server) factCtx(sess *session.Session, e *aoiEntry, actionID, attemptID, event string) obs.Fact {
	if s.facts == nil {
		return obs.Fact{}
	}
	tag, epoch := "", int64(0)
	if sess != nil {
		tag, epoch = sess.Tag, sess.ObsEpoch
	}
	return s.facts.Ctx(tag, epoch, s.factCharRef(e), actionID, attemptID, event)
}

func (s *Server) factEmit(f obs.Fact) { s.facts.Emit(f) } // Emit is nil-safe

// factNoteAction records a pending purchase action so the next persist round
// reports the action_ids its snapshot covers; bounded because a nil-store
// entry never drains.
func (e *aoiEntry) factNoteAction(id string) {
	if id == "" {
		return
	}
	e.factActs = append(e.factActs, id)
	if len(e.factActs) > 16 {
		e.factActs = e.factActs[len(e.factActs)-16:]
	}
}

func (e *aoiEntry) factDrainActions() []string {
	out := e.factActs
	e.factActs = nil
	return out
}

func (s *Server) factPersistSkipped(e *aoiEntry, reason string) {
	f := s.factCtx(e.Sess, e, "", "", obs.FactPersistAttempted)
	f.Reason = reason
	s.factEmit(f)
}

// factStoreUnavailable snapshots the pending covered actions — no save
// happened, so nothing drains.
func (s *Server) factStoreUnavailable(e *aoiEntry) {
	f := s.factCtx(e.Sess, e, "", "", obs.FactStoreUnavailable)
	f.CoveredActions = e.factActs
	s.factEmit(f)
}

func (s *Server) factPersistAttempted(e *aoiEntry, saveID string, rev int64, covered []string) {
	f := s.factCtx(e.Sess, e, "", "", obs.FactPersistAttempted)
	f.SaveID, f.SnapshotRevision, f.CoveredActions = saveID, rev, covered
	s.factEmit(f)
}

// factPersistResult records one table write. rows stays nil: the fact layer
// carries only ok/err (未知絕不記成 0); a zero-row write surfaces as
// err=sql.ErrNoRows since D2 (fix-w1).
func (s *Server) factPersistResult(e *aoiEntry, saveID, target string, err error) {
	f := s.factCtx(e.Sess, e, "", "", obs.FactPersistResult)
	f.SaveID, f.Target, f.OK = saveID, target, err == nil
	if err != nil {
		f.Err = err.Error()
	}
	s.factEmit(f)
}

// factPersistPartial marks a persist round where at least one table write
// failed (D3 fix-w1); saved/failed are honest counters over the attempted
// tables.
func (s *Server) factPersistPartial(e *aoiEntry, saveID string, saved, failed int) {
	f := s.factCtx(e.Sess, e, "", "", obs.FactPersistPartial)
	f.SaveID, f.OK, f.Reason = saveID, false, "persist_partial"
	f.Count, f.Total = int64(saved), int64(saved+failed)
	s.factEmit(f)
}

// factTradePersistFailed reports a trade side whose post-swap persist failed
// (D4 fix-w1); the swap already moved items/cash, so the failure must surface.
func (s *Server) factTradePersistFailed(side string, e *aoiEntry, tradeID string, errs int) {
	f := s.factCtx(e.Sess, e, tradeID, "", obs.FactTradePersistFailed)
	f.Side, f.TradeID, f.OK, f.Reason = side, tradeID, false, "persist_failed"
	f.Count = int64(errs)
	s.factEmit(f)
}

// factTradeSwap records one executed side of a trade (items granted to this
// side come from the counterpart).
func (s *Server) factTradeSwap(side string, e, cp *aoiEntry, tradeID string, cashDelta, items int) {
	f := s.factCtx(e.Sess, e, tradeID, "", obs.FactTradeSwap)
	f.Side, f.CounterpartRef, f.DeltaCash, f.Count = side, s.factCharRef(cp), int64(cashDelta), int64(items)
	s.factEmit(f)
}
