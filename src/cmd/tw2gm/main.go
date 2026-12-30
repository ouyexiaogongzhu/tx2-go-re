// Command tw2gm is the GM web console (ports.xml gm=8081).
//
// Ported from zword tw2gm--*.c (main.c, gmServer.mux.c + mux.func1..23,
// gmServer.gather.c, gmServer.mergedChars.c, gmServer.mergedSpawned.c,
// gmServer.findByEID.c, gmServer.findByName.c, gmServer.firstLive.c,
// gmServer.anyLive.c, gmServer.getOne.c, gmServer.postOne.c,
// gmServer.writeJSON.c, gmServer.accessLog.c, targetsFromPorts.c,
// statusRecorder.c, npcRowSig.c, urlQueryEscape.c, gmHost.c) +
// console--*.c (Enable/StartDisclaimer/PrintDisclaimer).
//
// The original tw2gm.exe is a STANDALONE GM proxy: it dials every live
// server's HTTP endpoint (targets from -targets/env/ports roster), serves
// the GM UI on 8081, gathers list endpoints from all targets in parallel
// (WaitGroup + mergedChars/mergedSpawned dedupe by row signature), and
// forwards write endpoints to one live target (postOne → firstLive /
// findByName / findByEID).
package main

import (
	"encoding/json"
	"flag"
	"fmt"
	"io"
	"log"
	"net"
	"net/http"
	"net/url"
	"os"
	"strings"
	"sync"
	"sync/atomic"
	"time"

	"tx2/cmd/svclib"
	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/console"
	"tx2/internal/server"
)

type gmServer struct {
	targets []string
	client  *http.Client
	access  *log.Logger
	// task #19 monitoring: total requests, token-denied requests, and
	// forwarded command (POST) requests.
	reqs, denied, cmds atomic.Int64
	started            time.Time
}

func newGmServer(targets []string) *gmServer {
	return &gmServer{
		targets: targets,
		client:  &http.Client{Timeout: 8 * time.Second},
		access:  log.New(os.Stdout, "[gm-access] ", log.LstdFlags|log.Lmicroseconds),
		started: time.Now(),
	}
}

func main() {
	console.Enable("gm")
	console.StartDisclaimer("gm")
	name := flag.String("name", "gm", "service name")
	addr := flag.String("addr", config.EnvStr("TW2_GM_WEB_ADDR", "127.0.0.1:8081"), "listen address")
	targetsFlag := flag.String("targets", config.EnvStr("TW2_GM_TARGETS", ""), "comma-separated live server HTTP targets (host:port or http://...)")
	flag.Parse()

	lg := svclib.NewLogger(*name, "")
	lg.Infof("tw2gm starting (%s)", svclib.Version)
	svclib.EmitManifest(lg, *name, "none", "")

	targets := parseTargets(*targetsFlag)
	if len(targets) == 0 {
		// targetsFromPorts.c parity: with no explicit roster fall back to
		// the local game HTTP endpoint (the in-process gmMux).
		targets = []string{config.EnvStr("TW2_HTTP_ADDR", "127.0.0.1:18081")}
	}
	gms := newGmServer(targets)
	lg.Infof("gm targets: %v", targets)

	mux := server.GMTokenAuth(gms.mux())
	ln, err := net.Listen("tcp", *addr)
	if err != nil {
		lg.Errorf("gm listen %s: %v", *addr, err)
		fmt.Fprintf(os.Stderr, "tw2gm: %v\n", err)
		os.Exit(1)
	}
	go func() {
		if err := http.Serve(ln, gms.accessLog(mux)); err != nil && err != http.ErrServerClosed {
			lg.Errorf("gm http: %v", err)
		}
	}()

	// task #19: 60s heartbeat with the request/command/deny counters.
	go func() {
		t := time.NewTicker(60 * time.Second)
		defer t.Stop()
		for range t.C {
			lg.Infof("gm hb uptime=%s reqs=%d denied=%d cmds=%d targets=%d",
				time.Since(gms.started).Round(time.Second),
				gms.reqs.Load(), gms.denied.Load(), gms.cmds.Load(), len(gms.targets))
		}
	}()

	stop := svclib.Enroll(lg, cluster.KindGM, *name, nil, 2000)
	fmt.Fprintf(os.Stdout, "[gm] ready http=%s targets=%v\n", ln.Addr(), targets)
	svclib.WaitSignal(func() {
		lg.Infof("shutting down")
		stop()
		_ = ln.Close()
	})
}

// parseTargets splits the -targets/env list, normalizing to host:port.
func parseTargets(spec string) []string {
	var out []string
	for _, p := range strings.Split(spec, ",") {
		p = strings.TrimSpace(p)
		if p == "" {
			continue
		}
		p = strings.TrimPrefix(p, "http://")
		p = strings.TrimPrefix(p, "https://")
		p = strings.TrimSuffix(p, "/")
		out = append(out, p)
	}
	return out
}

// mux registers the GM routes (tw2gm--gmServer.mux.c: UI + healthz + the
// /gm/api/* surface; list endpoints gather across targets, write endpoints
// post to one live target).
func (g *gmServer) mux() *http.ServeMux {
	m := http.NewServeMux()
	m.HandleFunc("/", g.handleUI)
	m.HandleFunc("/healthz", func(w http.ResponseWriter, r *http.Request) { fmt.Fprintln(w, "ok") })
	// list endpoints — gather across all targets.
	m.HandleFunc("/gm/api/online", g.handleGatherList("/gm/api/online", "chars"))
	m.HandleFunc("/gm/api/chars", g.handleGatherList("/gm/api/chars", "chars"))
	m.HandleFunc("/gm/api/spawned", g.handleGatherList("/gm/api/spawned", "spawned"))
	m.HandleFunc("/gm/api/npcs", g.handleGatherList("/gm/api/npcs", "npcs"))
	m.HandleFunc("/gm/api/bots", g.handleGatherList("/gm/api/bots", "bots"))
	m.HandleFunc("/gm/api/catalog", g.handleGatherList("/gm/api/catalog", "monsters"))
	m.HandleFunc("/gm/api/monsters", g.handleGatherList("/gm/api/monsters", "monsters"))
	m.HandleFunc("/gm/api/scenes", g.handleGatherList("/gm/api/scenes", "scenes"))
	m.HandleFunc("/gm/api/skills", g.handleGatherList("/gm/api/skills", "skills"))
	m.HandleFunc("/gm/api/skillcatalog", g.handleGatherList("/gm/api/skillcatalog", "skills"))
	m.HandleFunc("/gm/api/actcode", g.handleGatherList("/gm/api/actcode", "actcodes"))
	m.HandleFunc("/gm/api/scenemap", g.handleGatherList("/gm/api/scenemap", "scenes"))
	// write/action endpoints — post to one live target.
	m.HandleFunc("/gm/api/give", g.handlePost("/gm/api/give"))
	m.HandleFunc("/gm/api/kick", g.handlePost("/gm/api/kick"))
	m.HandleFunc("/gm/api/spawn", g.handlePost("/gm/api/spawn"))
	m.HandleFunc("/gm/api/spawned/delete", g.handlePost("/gm/api/spawned/delete"))
	m.HandleFunc("/gm/api/spawned/persist", g.handlePost("/gm/api/spawned/persist"))
	m.HandleFunc("/gm/api/spawned/patrol", g.handlePost("/gm/api/spawned/patrol"))
	m.HandleFunc("/gm/api/spawned/rest", g.handlePost("/gm/api/spawned/rest"))
	m.HandleFunc("/gm/api/spawned/batch", g.handlePost("/gm/api/spawned/batch"))
	m.HandleFunc("/gm/api/spawned/route", g.handlePost("/gm/api/spawned/route"))
	m.HandleFunc("/gm/api/spawned/snap_y", g.handlePost("/gm/api/spawned/snap_y"))
	m.HandleFunc("/gm/api/spawn_area", g.handlePost("/gm/api/spawn_area"))
	m.HandleFunc("/gm/api/ratemul", g.handlePost("/gm/api/ratemul"))
	m.HandleFunc("/gm/api/npc/models", g.handlePost("/gm/api/npc/models"))
	m.HandleFunc("/gm/api/character", g.handlePost("/gm/api/character"))
	m.HandleFunc("/gm/api/skill", g.handlePost("/gm/api/skill"))
	m.HandleFunc("/gm/api/bot/spawn", g.handlePost("/gm/api/bot/spawn"))
	m.HandleFunc("/gm/api/bot/clear", g.handlePost("/gm/api/bot/clear"))
	m.HandleFunc("/gm/api/npc/apply", g.handlePost("/gm/api/npc/apply"))
	m.HandleFunc("/gm/api/npc/refresh", g.handlePost("/gm/api/npc/refresh"))
	m.HandleFunc("/gm/api/actcode/grant", g.handlePost("/gm/api/actcode/grant"))
	m.HandleFunc("/gm/api/notice", g.handlePost("/gm/api/notice"))
	// Wave-2/3 tier-1 surface (GM console pages proxy through here too).
	m.HandleFunc("/gm/api/account", g.handlePost("/gm/api/account"))
	m.HandleFunc("/gm/api/charop", g.handlePost("/gm/api/charop"))
	m.HandleFunc("/gm/api/tele", g.handlePost("/gm/api/tele"))
	m.HandleFunc("/gm/api/modify", g.handlePost("/gm/api/modify"))
	m.HandleFunc("/gm/api/skillt1", g.handlePost("/gm/api/skillt1"))
	m.HandleFunc("/gm/api/announce", g.handlePost("/gm/api/announce"))
	m.HandleFunc("/gm/api/gmnotify", g.handlePost("/gm/api/gmnotify"))
	m.HandleFunc("/gm/api/showarea", g.handlePost("/gm/api/showarea"))
	m.HandleFunc("/gm/api/lookup", g.handlePost("/gm/api/lookup"))
	m.HandleFunc("/gm/api/dak", g.handlePost("/gm/api/dak"))
	m.HandleFunc("/gm/api/item-attr", g.handlePost("/gm/api/item-attr"))
	m.HandleFunc("/gm/api/audit", g.handlePost("/gm/api/audit"))
	m.HandleFunc("/gm/api/teleport", g.handlePost("/gm/api/teleport"))
	m.HandleFunc("/gm/api/ban", g.handlePost("/gm/api/ban"))
	m.HandleFunc("/gm/api/mail", g.handlePost("/gm/api/mail"))
	m.HandleFunc("/gm/api/zones", g.handlePost("/gm/api/zones"))
	m.HandleFunc("/gm/api/worldclock", g.handlePost("/gm/api/worldclock"))
	m.HandleFunc("/gm/mapimg/", g.handlePost("/gm/mapimg/"))
	m.HandleFunc("/diag", g.handlePost("/diag"))
	return m
}

// handleUI serves the GM page (mux.func1.c: embed FS index.html; the go-re
// tree serves server.GMUIHTML instead).
func (g *gmServer) handleUI(w http.ResponseWriter, r *http.Request) {
	if r.URL.Path != "/" && r.URL.Path != "/gm" && !strings.HasPrefix(r.URL.Path, "/gm/") {
		http.NotFound(w, r)
		return
	}
	w.Header().Set("Content-Type", "text/html; charset=utf-8")
	fmt.Fprint(w, server.GMConsoleHTML())
}

// handleGatherList returns a handler that GETs path from every target in
// parallel and merges the named JSON array key (gather.c +
// mergedChars/mergedSpawned.c dedupe by row signature).
func (g *gmServer) handleGatherList(path, key string) http.HandlerFunc {
	return func(w http.ResponseWriter, r *http.Request) {
		type result struct {
			target string
			doc    map[string]any
			err    error
		}
		var (
			mu      sync.Mutex
			wg      sync.WaitGroup
			results []result
		)
		for _, t := range g.targets {
			wg.Add(1)
			go func(target string) {
				defer wg.Done()
				doc, err := g.getOne(target, path+"?"+r.URL.RawQuery)
				mu.Lock()
				results = append(results, result{target: target, doc: doc, err: err})
				mu.Unlock()
			}(t)
		}
		wg.Wait()
		merged := []any{}
		seen := map[string]bool{}
		errs := []string{}
		for _, res := range results {
			if res.err != nil {
				errs = append(errs, res.target+": "+res.err.Error())
				continue
			}
			rows, ok := res.doc[key].([]any)
			if !ok {
				continue
			}
			for _, row := range rows {
				if id := rowSig(row); id != "" {
					if seen[id] {
						continue
					}
					seen[id] = true
				}
				if m, ok := row.(map[string]any); ok {
					m["_target"] = res.target
				}
				merged = append(merged, row)
			}
		}
		g.writeJSON(w, map[string]any{"ok": len(errs) < len(g.targets), "merged": key,
			"count": len(merged), key: merged, "errors": errs, "targets": g.targets})
	}
}

// handlePost forwards the request (method+path+query+body) to one live
// target (postOne.c → firstLive/anyLive; findByName/findByID pick the
// target hosting the named char/eid when the query carries them).
func (g *gmServer) handlePost(path string) http.HandlerFunc {
	return func(w http.ResponseWriter, r *http.Request) {
		target := g.pickTarget(r)
		if target == "" {
			g.writeJSON(w, map[string]any{"ok": false, "msg": "no live target", "targets": g.targets})
			return
		}
		u := fmt.Sprintf("http://%s%s", target, path)
		if r.URL.RawQuery != "" {
			u += "?" + r.URL.RawQuery
		}
		var body io.Reader
		if r.Body != nil {
			b, _ := io.ReadAll(io.LimitReader(r.Body, 1<<20))
			body = strings.NewReader(string(b))
		}
		req, err := http.NewRequest(r.Method, u, body)
		if err != nil {
			g.writeJSON(w, map[string]any{"ok": false, "msg": err.Error()})
			return
		}
		req.Header.Set("Content-Type", r.Header.Get("Content-Type"))
		resp, err := g.client.Do(req)
		if err != nil {
			g.writeJSON(w, map[string]any{"ok": false, "msg": "target " + target + ": " + err.Error()})
			return
		}
		defer resp.Body.Close()
		w.Header().Set("Content-Type", "application/json")
		w.WriteHeader(resp.StatusCode)
		_, _ = io.Copy(w, resp.Body)
	}
}

// pickTarget chooses the forwarding target: name=/id=/eid= query picks the
// target whose gather sees that char/eid (findByName/findByEID parity);
// otherwise the first live one (firstLive/anyLive parity).
func (g *gmServer) pickTarget(r *http.Request) string {
	q := r.URL.Query()
	if name := q.Get("name"); name != "" {
		for _, t := range g.targets {
			doc, err := g.getOne(t, "/gm/api/online")
			if err != nil {
				continue
			}
			rows, _ := doc["chars"].([]any)
			for _, row := range rows {
				if m, ok := row.(map[string]any); ok {
					if n, _ := m["name"].(string); strings.EqualFold(n, name) {
						return t
					}
				}
			}
		}
	}
	if id := q.Get("id"); id != "" {
		for _, t := range g.targets {
			doc, err := g.getOne(t, "/gm/api/spawned")
			if err != nil {
				continue
			}
			rows, _ := doc["spawned"].([]any)
			for _, row := range rows {
				if m, ok := row.(map[string]any); ok {
					if fmt.Sprint(m["eid"]) == id || fmt.Sprint(m["id"]) == id {
						return t
					}
				}
			}
		}
	}
	// firstLive
	for _, t := range g.targets {
		if _, err := g.getOne(t, "/healthz"); err == nil {
			return t
		}
	}
	if len(g.targets) > 0 {
		return g.targets[0]
	}
	return ""
}

func (g *gmServer) getOne(target, path string) (map[string]any, error) {
	resp, err := g.client.Get("http://" + target + path)
	if err != nil {
		return nil, err
	}
	defer resp.Body.Close()
	b, err := io.ReadAll(io.LimitReader(resp.Body, 8<<20))
	if err != nil {
		return nil, err
	}
	var doc map[string]any
	if err := json.Unmarshal(b, &doc); err != nil {
		return nil, fmt.Errorf("bad json from %s: %w", target, err)
	}
	return doc, nil
}

func (g *gmServer) writeJSON(w http.ResponseWriter, v any) {
	b, _ := json.Marshal(v)
	w.Header().Set("Content-Type", "application/json")
	_, _ = w.Write(b)
}

// accessLog mirrors gmServer.accessLog.c + statusRecorder.c: one line per
// request with method, path, status, duration, client ip. The shared token
// is redacted from the logged URI (secret must not land in logs).
func (g *gmServer) accessLog(next http.Handler) http.Handler {
	return http.HandlerFunc(func(w http.ResponseWriter, r *http.Request) {
		sr := &statusRecorder{ResponseWriter: w, status: 200}
		t0 := time.Now()
		next.ServeHTTP(sr, r)
		g.reqs.Add(1)
		switch {
		case sr.status == http.StatusUnauthorized:
			g.denied.Add(1)
		case r.Method == http.MethodPost:
			g.cmds.Add(1)
		}
		uri := r.URL.RequestURI()
		if r.URL.Query().Get("token") != "" {
			q := r.URL.Query()
			q.Del("token")
			if rest := q.Encode(); rest != "" {
				uri = r.URL.Path + "?" + rest + "&token=***"
			} else {
				uri = r.URL.Path + "?token=***"
			}
		}
		ip, _, _ := net.SplitHostPort(r.RemoteAddr)
		g.access.Printf("%s %s -> %d (%s) ip=%s targets=%d", r.Method, uri, sr.status,
			time.Since(t0).Round(time.Millisecond), ip, len(g.targets))
	})
}

type statusRecorder struct {
	http.ResponseWriter
	status int
}

func (sr *statusRecorder) WriteHeader(code int) {
	sr.status = code
	sr.ResponseWriter.WriteHeader(code)
}

// rowSig is the npcRowSig.c dedupe signature: name|id|eid|placeId|code joined.
func rowSig(row any) string {
	m, ok := row.(map[string]any)
	if !ok {
		return ""
	}
	parts := []string{}
	for _, k := range []string{"name", "id", "eid", "placeId", "code", "monsterNo"} {
		if v, ok := m[k]; ok {
			parts = append(parts, fmt.Sprint(v))
		}
	}
	return strings.Join(parts, "|")
}

// urlQueryEscape parity (urlQueryEscape.c).
func gmQueryEscape(s string) string { return url.QueryEscape(s) }

var _ = gmQueryEscape
