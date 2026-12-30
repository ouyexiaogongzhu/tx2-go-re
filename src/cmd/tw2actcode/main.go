// Command tw2actcode is the activation-code generator/validator.
//
// Ported from zword tw2actcode--*.c: main.c (console.Enable + serve
// dispatch + cmdGrant/cmdList/cmdRefresh/cmdStatus subcommands),
// cmdServe.c (account.xml load → actcode.New → manager.Start → query
// server + admin API listeners), queryServer.handle/allow/authOKWith/note
// (GET query endpoint: loopback allowlist + querypwd auth from
// account.xml), adminAPI.handleGive/handleChars/handleChar +
// passPassword/passWithPassword/passWrite (POST admin endpoints),
// openDB.c, buildMux.c, prettyCode.c, actCodeOn.c/onOff.c,
// isLoopbackListenAddr.c/loopbackListenAddr.c, gmAddrText.c,
// resolveServeAuth.c, writeQueryJSON.c, readAdminBody.c, newManagerForRefresh.c.
//
// account.xml (original: actcode=1 daily=30 hour=4 length=16 queryport=8099).
package main

import (
	"encoding/json"
	"encoding/xml"
	"flag"
	"fmt"
	"io"
	"net"
	"net/http"
	"os"
	"strings"
	"sync/atomic"
	"time"

	"tx2/cmd/svclib"
	"tx2/internal/actcode"
	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/console"
	"tx2/internal/logg"
	"tx2/internal/store"
)

type acctXML struct {
	Actcode   *int   `xml:"actcode,attr"`
	Daily     *int   `xml:"daily,attr"`
	Hour      *int   `xml:"hour,attr"`
	Length    *int   `xml:"length,attr"`
	QueryPwd  string `xml:"querypwd,attr"`
	QueryPort int    `xml:"queryport,attr"`
	Write     *int   `xml:"write,attr"`
}

func main() {
	console.Enable("actcode")
	console.StartDisclaimer("actcode")
	serve := flag.Bool("serve", false, "run the serve loop (positional 'serve' also accepted)")
	name := flag.String("name", "actcode", "service name")
	grant := flag.String("grant", "", "cmdGrant: bind a free code to this account and exit")
	list := flag.Bool("list", false, "cmdList: dump the current batch and exit")
	refresh := flag.Bool("refresh", false, "cmdRefresh: regenerate the batch and exit")
	status := flag.Bool("status", false, "cmdStatus: print free/total and exit")
	flag.Parse()
	for i, a := range flag.Args() {
		switch a {
		case "serve":
			*serve = true
		case "list":
			*list = true
		case "refresh":
			*refresh = true
		case "status":
			*status = true
		case "grant":
			// grant <account>: consume the next positional as the account.
			if i+1 < len(flag.Args()) {
				*grant = flag.Args()[i+1]
			}
		}
	}

	lg := svclib.NewLogger(*name, "")
	lg.Infof("tw2actcode starting (%s)", svclib.Version)

	// Lane #18 log/monitoring: key-path counters (cumulative since start)
	// + a 60s heartbeat aggregate line in the main log (#17 style).
	var nGranted, nVerified, nDenied, nBound atomic.Int64
	startAt := time.Now()

	schema := ""
	if p := svclib.SchemaFile(); p != "" {
		if b, err := os.ReadFile(p); err == nil {
			schema = string(b)
		}
	}
	db, err := store.Open(svclib.DBFile(), schema, lg)
	if err != nil {
		lg.Errorf("store open: %v", err)
		fmt.Fprintf(os.Stderr, "tw2actcode: store: %v\n", err)
		os.Exit(1)
	}
	svclib.EmitManifest(lg, *name, "sqlite", schema)

	// account.xml (cmdServe.c: LoadAccountXML; original actcode=1 daily=30
	// hour=4 length=16 queryport=8099).
	acct := acctXML{Daily: intPtr(30), Hour: intPtr(4), Length: intPtr(16), QueryPort: 8099}
	if p := config.AccountXMLPath(); p != "" {
		if b, err := os.ReadFile(p); err == nil {
			if xml.Unmarshal(b, &acct) == nil {
				if acct.Actcode == nil {
					acct.Actcode = intPtr(1)
				}
			}
		}
	}
	daily, hour, length := 30, 4, 16
	if acct.Daily != nil && *acct.Daily > 0 {
		daily = *acct.Daily
	}
	if acct.Hour != nil && *acct.Hour >= 0 {
		hour = *acct.Hour
	}
	if acct.Length != nil && *acct.Length > 0 {
		length = *acct.Length
	}
	gateOn := actcode.OnOff(os.Getenv("TW2_ACTCODE"), deref(acct.Actcode, 1))
	lg.Infof("actcode config: gate=%v daily=%d hour=%d length=%d queryport=%d", gateOn, daily, hour, length, acct.QueryPort)

	mgr := actcode.New(db, lg, daily, hour, length, svclib.Dir("log/actcodes.log"))

	// One-shot subcommands (cmdGrant/cmdList/cmdRefresh/cmdStatus).
	switch {
	case *grant != "":
		code, err := mgr.Grant(*grant)
		if err != nil {
			fmt.Fprintf(os.Stderr, "grant %q: %v\n", *grant, err)
			os.Exit(1)
		}
		fmt.Printf("granted %s -> %s\n", code, *grant)
		_ = db.Close()
		return
	case *list:
		mgr.Start()
		rows := mgr.FreeCodes(0)
		for _, r := range rows {
			fmt.Printf("%s\tbatch=%s\tfree=%v\n", r.Code, r.Batch, r.UsedAt == 0)
		}
		fmt.Printf("total free=%d\n", len(rows))
		_ = db.Close()
		return
	case *refresh:
		mgr.RefreshNow()
		fmt.Printf("refreshed: free=%d\n", mgr.CountFree())
		_ = db.Close()
		return
	case *status:
		fmt.Printf("free=%d batch-free=%d\n", mgr.CountFree(), len(mgr.FreeCodes(0)))
		_ = db.Close()
		return
	case !*serve:
		fmt.Fprintln(os.Stderr, "usage: tw2actcode serve|list|refresh|status|grant <account>")
		os.Exit(2)
	}

	mgr.Start()

	// queryServer + adminAPI (cmdServe.c): the query endpoint serves the
	// game-side allow checks (GET, loopback allowlist + querypwd), the admin
	// API serves the tw2actcodeq GUI (POST give/chars/char, password auth).
	queryAddr := fmt.Sprintf("127.0.0.1:%d", acct.QueryPort)
	if v := os.Getenv("TW2_ACTCODE_QUERY_ADDR"); v != "" {
		queryAddr = v
	}
	adminAddr := svclib.EnvStr("TW2_ACTCODE_ADDR", "127.0.0.1:32233")

	qSrv := &http.Server{Addr: queryAddr, Handler: queryMux(mgr, acct.QueryPwd, lg, &nVerified, &nDenied)}
	aSrv := &http.Server{Addr: adminAddr, Handler: adminMux(mgr, db, acct.QueryPwd, lg, &nGranted, &nBound)}
	go func() {
		if err := qSrv.ListenAndServe(); err != nil && err != http.ErrServerClosed {
			lg.Errorf("query server %s: %v", queryAddr, err)
		}
	}()
	go func() {
		if err := aSrv.ListenAndServe(); err != nil && err != http.ErrServerClosed {
			lg.Errorf("admin api %s: %v", adminAddr, err)
		}
	}()

	stop := svclib.Enroll(lg, cluster.KindActCode, *name, nil, 2000)
	fmt.Fprintf(os.Stdout, "[actcode] ready query=%s admin=%s free=%d gate=%v\n", queryAddr, adminAddr, mgr.CountFree(), gateOn)

	// 60s heartbeat aggregate line (#17 style: key=value into the main log).
	go func() {
		t := time.NewTicker(60 * time.Second)
		defer t.Stop()
		for range t.C {
			lg.Infof("hb up_s=%d free=%d granted=%d verified=%d denied=%d",
				int(time.Since(startAt).Seconds()), mgr.CountFree(),
				nGranted.Load(), nVerified.Load(), nDenied.Load())
		}
	}()

	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		stop()
		_ = qSrv.Close()
		_ = aSrv.Close()
		_ = db.Close()
	})
}

// queryMux — queryServer.handle.c: GET /query?account=&server= answers the
// game server's allow check. allow(): loopback peers always pass
// (isLoopbackListenAddr.c); remote peers need the querypwd (authOKWith.c).
func queryMux(mgr *actcode.Manager, queryPwd string, lg *logg.Logger, nVerified, nDenied *atomic.Int64) *http.ServeMux {
	m := http.NewServeMux()
	m.HandleFunc("/query", func(w http.ResponseWriter, r *http.Request) {
		host, _, err := net.SplitHostPort(r.RemoteAddr)
		if err != nil {
			host = r.RemoteAddr
		}
		allowed := isLoopback(host)
		if !allowed && queryPwd != "" {
			allowed = r.URL.Query().Get("pwd") == queryPwd
		}
		if !allowed {
			nDenied.Add(1)
			lg.Infof("query deny from %s", host)
			writeQueryJSON(w, map[string]any{"ok": false, "err": "denied", "host": host})
			return
		}
		account := r.URL.Query().Get("account")
		bound, dbErr := mgr.AccountActCode(account)
		nVerified.Add(1)
		lg.Infof("query verify account=%s bound=%v free=%d err=%v", account, bound != "", mgr.CountFree(), dbErr)
		writeQueryJSON(w, map[string]any{
			"ok": dbErr == nil, "account": account, "bound": bound != "",
			"free": mgr.CountFree(), "host": host,
		})
	})
	m.HandleFunc("/healthz", func(w http.ResponseWriter, r *http.Request) { fmt.Fprintln(w, "ok") })
	return m
}

// adminMux — adminAPI.handleGive/handleChars/handleChar.c: POST endpoints
// for the tw2actcodeq GUI. passPassword.c: when querypwd is set, the body
// or X-Actcode-Pwd header must carry it.
func adminMux(mgr *actcode.Manager, db *store.Db, queryPwd string, lg *logg.Logger, nGranted, nBound *atomic.Int64) *http.ServeMux {
	m := http.NewServeMux()
	authOK := func(r *http.Request) bool {
		if queryPwd == "" {
			return true
		}
		if r.Header.Get("X-Actcode-Pwd") == queryPwd {
			return true
		}
		b, _ := io.ReadAll(io.LimitReader(r.Body, 1<<16))
		r.Body = io.NopCloser(strings.NewReader(string(b)))
		var body struct {
			Pwd string `json:"pwd"`
		}
		if json.Unmarshal(b, &body) == nil && body.Pwd == queryPwd {
			return true
		}
		return strings.Contains(string(b), queryPwd)
	}
	m.HandleFunc("/admin/give", func(w http.ResponseWriter, r *http.Request) {
		if r.Method != http.MethodPost {
			http.Error(w, "POST only", 405)
			return
		}
		if !authOK(r) {
			writeQueryJSON(w, map[string]any{"ok": false, "err": "auth"})
			return
		}
		var req struct {
			Account string `json:"account"`
			Code    string `json:"code"`
		}
		_ = json.NewDecoder(r.Body).Decode(&req)
		if req.Account == "" {
			writeQueryJSON(w, map[string]any{"ok": false, "err": "missing account"})
			return
		}
		code := req.Code
		var err error
		if code == "" {
			code, err = mgr.Grant(req.Account)
		} else {
			err = mgr.Bind(req.Account, code)
		}
		if err != nil {
			writeQueryJSON(w, map[string]any{"ok": false, "err": err.Error()})
			return
		}
		nGranted.Add(1)
		lg.Infof("code grant account=%s code=%s free=%d", req.Account, prettyCode(code), mgr.CountFree())
		writeQueryJSON(w, map[string]any{"ok": true, "account": req.Account, "code": code})
	})
	m.HandleFunc("/admin/chars", func(w http.ResponseWriter, r *http.Request) {
		if !authOK(r) {
			writeQueryJSON(w, map[string]any{"ok": false, "err": "auth"})
			return
		}
		rows := mgr.FreeCodes(500)
		chars := make([]map[string]any, 0, len(rows))
		for _, row := range rows {
			chars = append(chars, map[string]any{"code": row.Code, "batch": row.Batch})
		}
		writeQueryJSON(w, map[string]any{"ok": true, "chars": chars, "free": len(chars)})
	})
	m.HandleFunc("/admin/char", func(w http.ResponseWriter, r *http.Request) {
		if r.Method != http.MethodPost || !authOK(r) {
			http.Error(w, "POST only", 405)
			return
		}
		var req struct {
			Account string `json:"account"`
			Code    string `json:"code"`
		}
		_ = json.NewDecoder(r.Body).Decode(&req)
		if req.Account == "" || req.Code == "" {
			writeQueryJSON(w, map[string]any{"ok": false, "err": "missing account/code"})
			return
		}
		if err := mgr.Bind(req.Account, req.Code); err != nil {
			writeQueryJSON(w, map[string]any{"ok": false, "err": err.Error()})
			return
		}
		nBound.Add(1)
		lg.Infof("code bind account=%s code=%s", req.Account, prettyCode(req.Code))
		writeQueryJSON(w, map[string]any{"ok": true, "account": req.Account, "code": prettyCode(req.Code)})
	})
	m.HandleFunc("/admin/status", func(w http.ResponseWriter, r *http.Request) {
		writeQueryJSON(w, map[string]any{"ok": true, "free": mgr.CountFree()})
	})
	m.HandleFunc("/healthz", func(w http.ResponseWriter, r *http.Request) { fmt.Fprintln(w, "ok") })
	return m
}

func writeQueryJSON(w http.ResponseWriter, v any) {
	b, _ := json.Marshal(v)
	w.Header().Set("Content-Type", "application/json")
	_, _ = w.Write(b)
}

// isLoopback mirrors isLoopbackListenAddr.c: 127.0.0.0/8 + ::1.
func isLoopback(host string) bool {
	ip := net.ParseIP(host)
	return ip != nil && ip.IsLoopback()
}

// prettyCode mirrors prettyCode.c: grouped display form.
func prettyCode(code string) string {
	n := actcode.Normalize(code)
	if len(n) <= 8 {
		return n
	}
	var b strings.Builder
	for i, c := range n {
		if i > 0 && i%4 == 0 {
			b.WriteByte('-')
		}
		b.WriteRune(c)
	}
	return b.String()
}

func intPtr(v int) *int { return &v }
func deref(p *int, d int) int {
	if p == nil {
		return d
	}
	return *p
}
