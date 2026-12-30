package server

// GM audit-log viewer endpoint + token auth for the GM web console.
//
// /gm/api/audit?n=100 tails data/gm_audit.jsonl (TW2_GM_AUDIT env, same
// path gmAudit writes) and returns the last n rows newest-last. The GM
// console page (GMConsoleHTML) consumes it.
//
// Auth: when TW2_GM_TOKEN is set, every GM HTTP request (console pages and
// /gm/api/*) must carry ?token=*** or Authorization: Bearer *** Unset
// token = open (servers bind 127.0.0.1 by default).

import (
	"encoding/json"
	"net/http"
	"os"
	"strconv"
	"strings"

	"tx2/internal/config"
)

// GMTokenAuth wraps a GM handler with the optional shared-token gate
// (TW2_GM_TOKEN). Exported for cmd/tw2gm.
func GMTokenAuth(next http.Handler) http.Handler { return gmTokenAuth(next) }

// gmTokenAuth wraps a GM handler with the optional shared-token gate.
func gmTokenAuth(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		// os.Getenv (not EnvStr): EnvStr lower-cases the value (ORIG
		// semantics), which would silently rewrite a mixed-case TW2_GM_TOKEN
		// and make the literal env value fail the gate.
		tok := strings.TrimSpace(os.Getenv("TW2_GM_TOKEN"))
		if tok == "" {
			next.ServeHTTP(w, r)
			return
		}
		if r.URL.Query().Get("token") == tok {
			next.ServeHTTP(w, r)
			return
		}
		if r.Header.Get("Authorization") == "Bearer "+tok {
			next.ServeHTTP(w, r)
			return
		}
		// 401 (not 200): monitoring keys off the status line; and the
		// challenge header must precede the body write or it is dropped.
		w.Header().Set("Content-Type", "application/json")
		w.Header().Set("WWW-Authenticate", "Bearer realm=tx2gm")
		w.WriteHeader(http.StatusUnauthorized)
		b, _ := json.Marshal(map[string]any{"ok": false, "msg": "gm token required (?token=*** or Authorization: Bearer)"})
		_, _ = w.Write(b)
	})
}

// gmAuditHandler: GET /gm/api/audit?n=N — last N jsonl rows (default 100,
// max 2000). Rows are the raw gmAuditRow objects (ts/event/operator/level/
// cmd/ok/result/via/note).
func (s *Server) gmAuditHandler(w http.ResponseWriter, r *http.Request) {
	n, _ := strconv.Atoi(r.URL.Query().Get("n"))
	if n <= 0 || n > 2000 {
		n = 100
	}
	path := config.EnvStr("TW2_GM_AUDIT", "data/gm_audit.jsonl")
	b, err := os.ReadFile(path)
	rows := make([]map[string]any, 0)
	msg := ""
	if err != nil {
		msg = "no audit file: " + err.Error()
	} else {
		lines := strings.Split(strings.TrimRight(string(b), "\n"), "\n")
		if len(lines) > n {
			lines = lines[len(lines)-n:]
		}
		for _, ln := range lines {
			ln = strings.TrimSpace(ln)
			if ln == "" {
				continue
			}
			var m map[string]any
			if json.Unmarshal([]byte(ln), &m) == nil {
				rows = append(rows, m)
			}
		}
		msg = strconv.Itoa(len(rows)) + " audit rows (tail of " + path + ")"
	}
	gmWriteJSON(w, map[string]any{"ok": err == nil, "msg": msg, "count": len(rows), "rows": rows})
}
