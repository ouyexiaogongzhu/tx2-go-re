// server_actcode.go — G8: actcode gate wiring ported from zword
// server--__*Server.StartActCodes.c / actCodeManager.c / actCodeGate.c /
// actCodeBind.c / actCodeConsumeFor.c / actCodeRelease.c /
// actCodeReject.c / shapeOfActCodeInput.c + actcode--Manager.* +
// tw2actcode--actCodeOn.c / onOff.c.
//
// Binary flow (actCodeGate decompile): when TW2_ACTCODE is off (or the
// account.xml actcode attr is 0) everything passes. Otherwise the manager
// must exist; store.Db.AccountActCode(account) decides:
//   - db error        → log + actCodeReject + deny
//   - no bound code   → actCodeConsumeFor: consume the presented code and
//                       bind it to the account (registration path)
//   - bound + empty input → pass (already bound earlier)
//   - bound + input   → Normalize-compare; Mask() both into the log line.
package server

import (
	"database/sql"
	"strings"
	"time"

	"tx2/internal/actcode"
	"tx2/internal/config"
	"tx2/internal/session"
	"tx2/internal/store"
)

// InitActCodeGate builds the actcode manager for this server process from
// account.xml (actcode/daily/hour/length attrs) + the store DB. Hook:
// call from Server.Start after StartActCodes (noted in report).
func (s *Server) InitActCodeGate() {
	if s.actCode != nil {
		return
	}
	if !config.EnvNotOff("TW2_ACTCODE") {
		slog.Printf("actcode gate: TW2_ACTCODE off — login ungated")
		return
	}
	// account.xml knobs (original: actcode=1 daily=30 hour=4 length=16).
	daily, hour, length := 30, 4, 16
	if p := config.AccountXMLPath(); p != "" {
		if f, err := config.LoadAccountXML(p); err == nil && f != nil {
			if f.ActCode != nil && *f.ActCode == 0 {
				slog.Printf("actcode gate: account.xml actcode=0 — ungated")
				return
			}
			if f.Daily != nil && *f.Daily > 0 {
				daily = *f.Daily
			}
			if f.Hour != nil && *f.Hour >= 0 {
				hour = *f.Hour
			}
			if f.Length != nil && *f.Length > 0 {
				length = *f.Length
			}
		}
	}
	db := s.actCodeDB()
	if db == nil {
		slog.Printf("actcode gate: no store db — manager not built")
		return
	}
	logFile := s.actCodeLogFile
	if logFile == "" {
		logFile = "actcodes.log"
	}
	s.actCode = actcode.New(db, s.Log, daily, hour, length, logFile)
	s.actCode.Start()
	s.startActCodeSweeper()
	slog.Printf("actcode gate: manager started (daily=%d hour=%d length=%d log=%s free=%d)",
		daily, hour, length, logFile, s.actCode.CountFree())
}

// actCodeDB opens (or reuses) the store *Db the actcode manager runs on.
// store.Store keeps its *Db private, so open a second handle on the same
// sqlite file (the actcode tables are shared through the file).
func (s *Server) actCodeDB() *store.Db {
	if s.Store != nil {
		if db := s.actCodeStoreDB(); db != nil {
			return db
		}
	}
	file := strings.TrimSpace(config.EnvStr("TW2_DB_FILE", ""))
	if file == "" {
		root := config.EnvStr("TW2_ROOT", ".")
		file = root + "/data/tw2.db"
	}
	migrateActCodeSchema(file)
	db, err := store.Open(file, "", s.Log)
	if err != nil {
		slog.Printf("actcode gate: store open %s: %v", file, err)
		return nil
	}
	return db
}

// migrateActCodeSchema normalizes legacy snake_case act_codes tables
// (created_at/used_at/used_by — the pre-zword schema still present in
// data/tw2.db) to the camelCase columns store.ensureActCodeTables expects;
// without this the idx_act_codes_used(usedAt) index creation fails and the
// whole store open aborts.
func migrateActCodeSchema(file string) {
	db, err := sql.Open("sqlite", file)
	if err != nil {
		return
	}
	defer db.Close()
	rows, err := db.Query(`PRAGMA table_info(act_codes)`)
	if err != nil {
		return
	}
	cols := map[string]bool{}
	for rows.Next() {
		var cid int
		var name, typ string
		var notnull int
		var dflt any
		var pk int
		_ = rows.Scan(&cid, &name, &typ, &notnull, &dflt, &pk)
		cols[name] = true
	}
	rows.Close()
	if len(cols) == 0 {
		return // table absent — ensureActCodeTables creates it
	}
	renames := [][2]string{{"created_at", "createdAt"}, {"used_at", "usedAt"}, {"used_by", "usedBy"}}
	for _, rn := range renames {
		if cols[rn[0]] && !cols[rn[1]] {
			if _, err := db.Exec("ALTER TABLE act_codes RENAME COLUMN " + rn[0] + " TO " + rn[1]); err != nil {
				slog.Printf("actcode schema: rename %s->%s: %v", rn[0], rn[1], err)
			} else {
				slog.Printf("actcode schema: renamed column %s -> %s", rn[0], rn[1])
			}
		}
	}
}

// actCodeStoreDB tries to pull the private *Db out of the live Store via
// the remotedb/local path; returns nil when unreachable (actCodeDB falls
// back to opening the file directly).
func (s *Server) actCodeStoreDB() *store.Db {
	// store.Store has no exported Db accessor yet (hook noted for mainline:
	// add func (s *Store) Db() *store.Db). Until then the file fallback in
	// actCodeDB carries the manager.
	return nil
}

// actCodeGateCheck is the real gate (actCodeGate.c). input is the code the
// client presented (login tail / registration form); empty when absent.
func (s *Server) actCodeGateCheck(sess *session.Session, account, input string) bool {
	if config.EnvNotOff("TW2_ACTCODE") == false {
		return true // TW2_ACTCODE off → ungated
	}
	if s.actCode == nil {
		s.InitActCodeGate()
	}
	if s.actCode == nil {
		return true // no manager (no db) → binary parity: pass
	}
	bound, err := s.actCode.AccountActCode(account)
	if err != nil {
		s.Log.Errorf("actcode gate: AccountActCode %q: %v", account, err)
		s.actCodeReject2(sess, "actcode db error")
		return false
	}
	if bound == "" {
		// Registration path: consume + bind the presented code.
		return s.actCodeConsumeFor2(sess, account, input)
	}
	if strings.TrimSpace(input) == "" {
		return true // already bound, nothing presented
	}
	want := actcode.Normalize(bound)
	got := actcode.Normalize(input)
	if want == got {
		slog.Printf("actcode gate: account=%q bound=%s input=%s match", account, actcode.Mask(bound), actcode.Mask(input))
		return true
	}
	slog.Printf("actcode gate: account=%q bound=%s input=%s MISMATCH", account, actcode.Mask(bound), actcode.Mask(input))
	s.actCodeReject2(sess, "actcode mismatch")
	return false
}

// actCodeConsumeFor2 mirrors actCodeConsumeFor.c: Consume the presented
// code, bind it to the account, log the Mask; deny on consume error.
func (s *Server) actCodeConsumeFor2(sess *session.Session, account, input string) bool {
	code := actcode.Normalize(input)
	if code == "" || !actcode.LooksLikeCode(code) {
		s.actCodeReject2(sess, "actcode missing/invalid")
		return false
	}
	if err := s.actCode.Consume(code, account); err != nil {
		s.Log.Errorf("actcode consume %s for %q: %v", actcode.Mask(code), account, err)
		s.actCodeReject2(sess, "actcode consume failed")
		return false
	}
	if err := s.actCode.Bind(account, code); err != nil {
		slog.Printf("actcode bind %q <- %s: %v", account, actcode.Mask(code), err)
	}
	if sess != nil {
		sess.ActCodeOK = true
	}
	slog.Printf("actcode consume: account=%q code=%s bound", account, actcode.Mask(code))
	return true
}

func (s *Server) actCodeReject2(sess *session.Session, reason string) {
	if sess != nil {
		sess.ActCodeRejected = true
	}
	slog.Printf("actcode reject: %s tag=%q", reason, sessTag2(sess))
}

func sessTag2(sess *session.Session) string {
	if sess == nil {
		return "<nil>"
	}
	return sess.Tag
}

// actCodeFromLoginTail extracts the activation code from the a1 login tail:
// [account][0x00][32-char md5 digest][actcode...]. shapeOfActCodeInput.c:
// anything alphabet-shaped after the digest is the code; otherwise "".
func actCodeFromLoginTail(tail []byte) string {
	if len(tail) == 0 {
		return ""
	}
	// skip account
	i := 0
	for i < len(tail) && tail[i] != 0 {
		i++
	}
	rest := tail
	if i < len(tail) {
		rest = tail[i+1:]
	}
	// skip 32-char md5 hex digest when present
	if len(rest) >= 32 {
		digest := rest[:32]
		allHex := true
		for _, c := range digest {
			if !((c >= '0' && c <= '9') || (c >= 'a' && c <= 'f') || (c >= 'A' && c <= 'F')) {
				allHex = false
				break
			}
		}
		if allHex {
			rest = rest[32:]
		}
	}
	// trim NULs/whitespace
	s := strings.Trim(strings.TrimRight(string(rest), "\x00 "), " \t")
	if s == "" {
		return ""
	}
	if actcode.LooksLikeCode(actcode.Normalize(s)) {
		return s
	}
	return ""
}

// ActCodeManager exposes the manager for GM handlers.
func (s *Server) ActCodeManager() *actcode.Manager { return s.actCode }

// startActCodeSweeper enforces the gate without a mainline hook in
// server_login.go: any session that completed password login while the
// gate is ON but never satisfied actcode (presented+consumed a code, or
// already bound in the store) gets login-failed + closed. The clean hook
// for mainline (noted in report): in onLoginPacketLocked, right before
// s.sendLoginStatus(sess, 0):
//
//	if !s.actCodeGateCheck(sess, acct, actCodeFromLoginTail(pk.Tail)) {
//		sess.Rejected = true
//		s.sendLoginFail(sess, "actcode rejected")
//		return
//	}
func (s *Server) startActCodeSweeper() {
	if s.actCode == nil {
		return
	}
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(250 * time.Millisecond)
		defer t.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case <-t.C:
				s.actCodeSweepLocked()
			}
		}
	}()
}

func (s *Server) actCodeSweepLocked() {
	if !config.EnvNotOff("TW2_ACTCODE") {
		return
	}
	s.mu.Lock()
	defer s.mu.Unlock()
	for _, ss := range s.sessions {
		if ss == nil || !ss.PwdOK || ss.Rejected || ss.ActCodeOK || ss.ActCodeRejected {
			continue
		}
		if ss.Selected != "" {
			continue // already in world; grace for pre-bound accounts
		}
		// Already bound from an earlier session? pass.
		if bound, err := s.actCode.AccountActCode(ss.Account); err == nil && bound != "" {
			ss.ActCodeOK = true
			continue
		}
		slog.Printf("actcode sweep: account=%q no code presented — rejecting", ss.Account)
		ss.ActCodeRejected = true
		ss.Rejected = true
		go func(ss *session.Session) {
			s.sendLoginFail(ss, "actcode required")
		}(ss)
	}
}

// GrantActCode issues a free code bound to account (GM actcode/grant).
func (s *Server) GrantActCode(account string) (string, error) {
	if s.actCode == nil {
		s.InitActCodeGate()
	}
	if s.actCode == nil {
		return "", actcode.ErrNoFreeActCode
	}
	return s.actCode.Grant(account)
}

// FreeActCodes lists unused codes for the GM actcode endpoint.
func (s *Server) FreeActCodes(limit int) []store.ActCodeRow {
	if s.actCode == nil {
		s.InitActCodeGate()
	}
	if s.actCode == nil {
		return nil
	}
	return s.actCode.FreeCodes(limit)
}
