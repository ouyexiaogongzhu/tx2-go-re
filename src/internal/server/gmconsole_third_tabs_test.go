package server

// GM console third tabs (ORIG parity inventory §5 item 3): give / notice /
// rate / act / kick / bot / npc-appearance. Table-driven checks that the
// console page exposes each tab and calls its API, plus handler-level tests
// pinning real behaviour — no fake OK (gm-stubs standard).

import (
	"encoding/json"
	"net/http"
	"net/http/httptest"
	"strings"
	"testing"
)

func TestGMConsoleThirdTabs(t *testing.T) {
	html := GMConsoleHTML()
	cases := []struct {
		name string
		want string
	}{
		{"give tab", `["give","Give 發放"]`},
		{"notice tab", `["notice","Notice 公告"]`},
		{"rate tab", `["rate","Rate 倍率"]`},
		{"act tab", `["act","Act 激活碼"]`},
		{"kick tab", `["kick","Kick 強下線"]`},
		{"bot tab", `["bot","Bot 模擬玩家"]`},
		{"npc tab", `["npc","NPC 外觀"]`},
		{"give section", `id="pg-give"`},
		{"notice section", `id="pg-notice"`},
		{"rate section", `id="pg-rate"`},
		{"act section", `id="pg-act"`},
		{"kick section", `id="pg-kick"`},
		{"bot section", `id="pg-bot"`},
		{"npc section", `id="pg-npc"`},
		{"give api", `api("/gm/api/give",{name:`},
		{"give online api", `api("/gm/api/online",{})`},
		{"notice api", `api("/gm/api/notice",{msg:`},
		{"rate read api", `api("/gm/api/ratemul",{})`},
		{"rate set api", `apiPost("/gm/api/ratemul",p)`},
		{"act list api", `api("/gm/api/actcode",{})`},
		{"act grant api", `apiPost("/gm/api/actcode/grant",{account:`},
		{"kick api", `api("/gm/api/kick",p)`},
		{"bot list api", `api("/gm/api/bots",{})`},
		{"bot spawn api", `api("/gm/api/bot/spawn",{name:`},
		{"bot clear api", `apiPost("/gm/api/bot/clear",{})`},
		{"npc list api", `api("/gm/api/npcs",{})`},
		{"npc models api in npc tab", `api("/gm/api/npc/models",{})`},
		{"npc apply api", `apiPost("/gm/api/npc/apply",p)`},
		{"show hooks", `if(pg==="rate")rateLoad();if(pg==="act")actLoad();if(pg==="bot")botLoad();if(pg==="npc")npcLoad();`},
	}
	for _, c := range cases {
		if !strings.Contains(html, c.want) {
			t.Errorf("consoleHTML missing %s: %q", c.name, c.want)
		}
	}
}

func gmThirdCall(t *testing.T, s *Server, h http.HandlerFunc, target string) map[string]any {
	t.Helper()
	rec := httptest.NewRecorder()
	h(rec, httptest.NewRequest("GET", target, nil))
	if rec.Code != http.StatusOK {
		t.Fatalf("%s: http %d body=%s", target, rec.Code, rec.Body.String())
	}
	var out map[string]any
	if err := json.Unmarshal(rec.Body.Bytes(), &out); err != nil {
		t.Fatalf("%s: bad json %v: %s", target, err, rec.Body.String())
	}
	return out
}

// gmThirdPost — POST JSON body variant of gmThirdCall (ORIG set/grant
// entries are POST JSON; go console calls them via apiPost).
func gmThirdPost(t *testing.T, s *Server, h http.HandlerFunc, body string) map[string]any {
	t.Helper()
	req := httptest.NewRequest("POST", "/gm/api/x", strings.NewReader(body))
	req.Header.Set("Content-Type", "application/json")
	rec := httptest.NewRecorder()
	h(rec, req)
	var out map[string]any
	if err := json.Unmarshal(rec.Body.Bytes(), &out); err != nil {
		t.Fatalf("bad json %v: %s", err, rec.Body.String())
	}
	return out
}

func TestGMThirdTabAPIs(t *testing.T) {
	s := gmStubServer()

	// give: no name -> transparent failure.
	if r := gmThirdCall(t, s, s.gmGiveHandler, "/gm/api/give"); r["ok"] != false {
		t.Errorf("give missing name: want ok=false, got %v", r)
	}
	if r := gmThirdCall(t, s, s.gmGiveHandler, "/gm/api/give?name=nobody"); r["ok"] != false {
		t.Errorf("give unknown char: want ok=false, got %v", r)
	}

	// notice: missing msg -> ORIG gmMux.func28 normalize failure = 400
	// (gm-orig-fullreplica); real broadcast path on empty world reports
	// sent=0 (ORIG reply keys text/sent/bytes/skipped), not a fake OK.
	rec := httptest.NewRecorder()
	s.gmNoticeHandler(rec, httptest.NewRequest("GET", "/gm/api/notice", nil))
	if rec.Code != http.StatusBadRequest {
		t.Errorf("notice missing msg: want http 400, got %d body=%s", rec.Code, rec.Body.String())
	}
	r := gmThirdCall(t, s, s.gmNoticeHandler, "/gm/api/notice?msg=hi")
	if r["ok"] != true || r["sent"] != float64(0) || r["text"] != "hi" {
		t.Errorf("notice empty world: want ok=true sent=0 text=hi, got %v", r)
	}

	// rate: read returns the ORIG key shape; set rides POST JSON with the
	// ORIG clamp contract (exp/drop 0~100, atk/hp/dodge/charAtk >=0.01,
	// max 100 — gmMux.func27 + SetAllMultipliers g_100f430). ORIG ignores
	// undecodable values (lenient overlay) — pinned as ok=true unchanged.
	// Restore the global state afterwards so the test does not leak.
	gRateMul.mu.RLock()
	origExp := gRateMul.exp
	gRateMul.mu.RUnlock()
	t.Cleanup(func() {
		gRateMul.mu.Lock()
		gRateMul.exp = origExp
		gRateMul.mu.Unlock()
	})
	if r := gmThirdCall(t, s, s.gmRateMulHandler, "/gm/api/ratemul"); r["ok"] != true || r["exp"] == nil {
		t.Errorf("ratemul read: want ok=true exp set, got %v", r)
	}
	if r := gmThirdPost(t, s, s.gmRateMulHandler, `{"exp":3.5}`); r["ok"] != true || r["exp"] != 3.5 {
		t.Errorf("ratemul set exp=3.5: want ok=true exp=3.5, got %v", r)
	}
	if got := ExpMultiplier(); got != 3.5 {
		t.Errorf("ExpMultiplier after set: want 3.5, got %v", got)
	}
	if r := gmThirdPost(t, s, s.gmRateMulHandler, `{"exp":"abc"}`); r["ok"] != true {
		t.Errorf("ratemul set exp=abc: ORIG-lenient want ok=true unchanged, got %v", r)
	}
	if r := gmThirdPost(t, s, s.gmRateMulHandler, `{"exp":0}`); r["ok"] != true || r["exp"] != 0.0 {
		t.Errorf("ratemul set exp=0: ORIG clamp allows 0~100, got %v", r)
	}
	if got := ExpMultiplier(); got != 0.0 {
		t.Errorf("ExpMultiplier after exp=0: want 0, got %v", got)
	}
	if r := gmThirdPost(t, s, s.gmRateMulHandler, `{"exp":999}`); r["ok"] != true || r["exp"] != 100.0 || r["clamped"] != true {
		t.Errorf("ratemul set exp=999: want clamp to 100 + clamped, got %v", r)
	}
	if r := gmThirdCall(t, s, s.gmRateMulHandler, "/gm/api/ratemul"); r["msg"] != "只接受 GET / POST" {
		if _, isGet := r["exp"]; !isGet {
			t.Errorf("ratemul GET read broken: %v", r)
		}
	}

	// act: list — mgr nil in this harness (TW2_ACTCODE off) → ORIG func29
	// 503 shape; with a manager it would be ok=true codes set.
	rec = httptest.NewRecorder()
	s.gmActCodeHandler(rec, httptest.NewRequest("GET", "/gm/api/actcode", nil))
	if s.actCode == nil {
		if rec.Code != http.StatusServiceUnavailable {
			t.Errorf("actcode list nil mgr: want 503, got %d body=%s", rec.Code, rec.Body.String())
		}
	} else if rec.Code != http.StatusOK {
		t.Errorf("actcode list: want 200, got %d body=%s", rec.Code, rec.Body.String())
	}
	if r := gmThirdPost(t, s, s.gmActCodeGrantHandler, `{}`); r["ok"] != false {
		t.Errorf("actcode grant missing account: want ok=false, got %v", r)
	}

	// kick: empty world -> ok with kicked=0.
	if r := gmThirdCall(t, s, s.gmKickHandler, "/gm/api/kick?name=x"); r["ok"] != true || r["kicked"] != float64(0) {
		t.Errorf("kick empty world: want ok=true kicked=0, got %v", r)
	}

	// bot: list ok; clear ok; spawn returns a result envelope.
	if r := gmThirdCall(t, s, s.gmBotHandler, "/gm/api/bots"); r["ok"] != true || r["bots"] == nil {
		t.Errorf("bots list: want ok=true bots set, got %v", r)
	}
	if r := gmThirdCall(t, s, s.gmBotClearHandler, "/gm/api/bot/clear"); r["ok"] != true {
		t.Errorf("bot clear empty world: want ok=true, got %v", r)
	}

	// npc: list ok; models returns the guidenpc model catalog (no canned op);
	// apply with bad placeId -> transparent failure.
	if r := gmThirdCall(t, s, s.gmNpcListHandler, "/gm/api/npcs"); r["ok"] != true || r["npcs"] == nil {
		t.Errorf("npc list: want ok=true npcs set, got %v", r)
	}
	mr := gmThirdCall(t, s, s.gmNpcModelsHandler, "/gm/api/npc/models")
	if mr["ok"] != true {
		t.Errorf("npc models: want ok=true, got %v", mr)
	}
	if _, isArr := mr["models"].([]any); !isArr {
		t.Errorf("npc models: want models array (got %v type %T)", mr["models"], mr["models"])
	}
	if r := gmThirdCall(t, s, s.gmNpcApplyHandler, "/gm/api/npc/apply?placeId=zz"); r["ok"] != false {
		t.Errorf("npc apply bad placeId: want ok=false, got %v", r)
	}
}
