package server

// GM full-replica tests (lane gm-orig-fullreplica): pins the restored ORIG
// gm_ui.html page (byte-exact embed), the ORIG reply shapes fixed this lane,
// and the POST JSON overlay. Isolated harness — no live cluster, no tw2.db.

import (
	"bytes"
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"net/http"
	"net/http/httptest"
	"testing"
)

func gmFullJSON(t *testing.T, code int, h http.HandlerFunc, req *http.Request) map[string]any {
	t.Helper()
	rec := httptest.NewRecorder()
	h(rec, req)
	if rec.Code != code {
		t.Fatalf("http %d want %d body=%s", rec.Code, code, rec.Body.String())
	}
	var out map[string]any
	if err := json.Unmarshal(rec.Body.Bytes(), &out); err != nil {
		t.Fatalf("bad json: %v body=%.200s", err, rec.Body.String())
	}
	return out
}

// TestGMOrigPageByteExact — the /gm page is the byte-exact ORIG gm_ui.html
// embed (gmMux.func2: ReadFile("gm_ui.html"), text/html; charset=utf-8,
// Cache-Control no-store, 200).
func TestGMOrigPageByteExact(t *testing.T) {
	// sha256 of the PE-extracted gm_ui.html (tw2server.exe embed.FS file).
	const wantSHA = "54f6b1640ada3c8e4497d06c7177408ee8d5c3fed27fc7e4d45f8f11cf940f3f"
	sum := sha256.Sum256(gmUIHTML)
	if got := hex.EncodeToString(sum[:]); got != wantSHA {
		t.Fatalf("gm_ui.html sha %s want %s", got, wantSHA)
	}
	rec := httptest.NewRecorder()
	gmOrigPageHandler(rec, httptest.NewRequest("GET", "/gm", nil))
	if rec.Code != 200 {
		t.Fatalf("page http %d", rec.Code)
	}
	if got := rec.Header().Get("Content-Type"); got != "text/html; charset=utf-8" {
		t.Fatalf("content-type %q", got)
	}
	if got := rec.Header().Get("Cache-Control"); got != "no-store" {
		t.Fatalf("cache-control %q", got)
	}
	if !bytes.Equal(rec.Body.Bytes(), gmUIHTML) {
		t.Fatalf("page body differs from embed")
	}
}

// TestGMShapesOrigParity — ORIG reply keys fixed this lane.
func TestGMShapesOrigParity(t *testing.T) {
	s := gmParityServer()
	// catalog = item catalog (func3)
	out := gmFullJSON(t, 200, s.gmMonsterCatalogHandler, httptest.NewRequest("GET", "/gm/api/catalog", nil))
	for _, k := range []string{"equipTotal", "propTotal", "itemTotal", "equip", "prop"} {
		if _, ok := out[k]; !ok {
			t.Fatalf("catalog missing %q", k)
		}
	}
	if _, bad := out["monsters"]; bad {
		t.Fatalf("catalog must not carry monsters")
	}
	// online carries both keys (func4)
	out = gmFullJSON(t, 200, s.gmOnlineCharsHandler, httptest.NewRequest("GET", "/gm/api/online", nil))
	if _, ok := out["online"]; !ok {
		t.Fatalf("online missing online key")
	}
	// monsters carries total (func12)
	out = gmFullJSON(t, 200, s.gmMonstersHandler, httptest.NewRequest("GET", "/gm/api/monsters", nil))
	if _, ok := out["total"]; !ok {
		t.Fatalf("monsters missing total")
	}
	// skillcatalog carries total/powerMax/realms (func7)
	out = gmFullJSON(t, 200, s.gmSkillCatalogHandler, httptest.NewRequest("GET", "/gm/api/skillcatalog", nil))
	if _, ok := out["powerMax"]; !ok {
		t.Fatalf("skillcatalog missing powerMax")
	}
	if rl, ok := out["realms"].([]any); !ok || len(rl) != 3 {
		t.Fatalf("skillcatalog realms %v", out["realms"])
	}
	// spawned carries count/persist metadata (func13)
	out = gmFullJSON(t, 200, s.gmSpawnedHandler, httptest.NewRequest("GET", "/gm/api/spawned", nil))
	for _, k := range []string{"count", "persistDir", "persistPattern"} {
		if _, ok := out[k]; !ok {
			t.Fatalf("spawned missing %q", k)
		}
	}
}

// TestGMScenemapBadSpaceOrigParity — func22: bad space → 400 "space 参数非法".
func TestGMScenemapBadSpaceOrigParity(t *testing.T) {
	s := gmParityServer()
	out := gmFullJSON(t, 400, s.gmSceneMapHandler, httptest.NewRequest("GET", "/gm/api/scenemap?space=abc", nil))
	if msg, _ := out["msg"].(string); msg != `space 参数非法："abc"` {
		t.Fatalf("scenemap msg %q", msg)
	}
}

// TestGMNoticePOSTJSONOrigParity — func28: POST JSON {text} broadcast + ORIG keys.
func TestGMNoticePOSTJSONOrigParity(t *testing.T) {
	s := gmParityServer()
	req := httptest.NewRequest("POST", "/gm/api/notice", bytes.NewBufferString(`{"text":"维护测试"}`))
	req.Header.Set("Content-Type", "application/json")
	out := gmFullJSON(t, 200, s.gmNoticeHandler, req)
	if out["text"] != "维护测试" {
		t.Fatalf("notice text %v", out["text"])
	}
	if _, ok := out["sent"]; !ok {
		t.Fatalf("notice missing sent")
	}
	// GET msg fallback stays for the console.
	out = gmFullJSON(t, 200, s.gmNoticeHandler, httptest.NewRequest("GET", "/gm/api/notice?msg=hi", nil))
	if out["text"] != "hi" {
		t.Fatalf("notice fallback text %v", out["text"])
	}
}

// TestGMOverlayBodyOrigParity — spawned/delete takes a POST JSON {eid}
// body (func15) while the GET query stays valid; skills rejects unknown
// chars with a 400 + online list (func8).
func TestGMOverlayBodyOrigParity(t *testing.T) {
	s := gmParityServer()
	req := httptest.NewRequest("POST", "/gm/api/spawned/delete", bytes.NewBufferString(`{"eid":424242}`))
	req.Header.Set("Content-Type", "application/json")
	out := gmFullJSON(t, 400, s.gmSpawnedDeleteHandler, req)
	if out["ok"] != false {
		t.Fatalf("delete unknown eid should fail: %v", out)
	}
	req2 := httptest.NewRequest("POST", "/gm/api/skills", bytes.NewBufferString(`{"name":"nobody"}`))
	req2.Header.Set("Content-Type", "application/json")
	out = gmFullJSON(t, 400, s.gmSkillsHandler, req2)
	if _, ok := out["online"]; !ok {
		t.Fatalf("skills 400 missing online list")
	}
}
