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

// gmFullJSONStatus — like gmFullJSON but only checks the transport code.
func gmFullPost(t *testing.T, code int, h http.HandlerFunc, body string) map[string]any {
	t.Helper()
	req := httptest.NewRequest("POST", "/gm/api/x", bytes.NewBufferString(body))
	req.Header.Set("Content-Type", "application/json")
	return gmFullJSON(t, code, h, req)
}

// TestGMActCodeGrantUnlockOrigParity — func30: /gm/api/actcode/grant 是
// 「解鎖」唔係「發碼」：非 POST 405「只接受 POST」；空 account 400
// 「账号不能为空（填的是账号，不是角色名）」。無 db 嘅 harness 走唔到
// Bind 成功路（唔好喺測試開真庫），只 pin 狀態語義。
func TestGMActCodeGrantUnlockOrigParity(t *testing.T) {
	s := gmParityServer()
	out := gmFullJSON(t, 405, s.gmActCodeGrantHandler, httptest.NewRequest("GET", "/gm/api/actcode/grant", nil))
	if out["msg"] != "只接受 POST" {
		t.Fatalf("grant 405 msg %v", out["msg"])
	}
	out = gmFullPost(t, 400, s.gmActCodeGrantHandler, `{"account":"  "}`)
	if out["msg"] != "账号不能为空（填的是账号，不是角色名）" {
		t.Fatalf("grant empty-account msg %v", out["msg"])
	}
}

// TestGMCharacterOrigParity — func6: 真 set 語義嘅校驗（ORIG 字串）＋
// 不在線目標回應。校驗先於查找，唔需要在線 entry。
func TestGMCharacterOrigParity(t *testing.T) {
	s := gmParityServer()
	out := gmFullJSON(t, 405, s.gmSetCharacterHandler, httptest.NewRequest("GET", "/gm/api/character?name=hero", nil))
	if out["msg"] != "只接受 POST" {
		t.Fatalf("character 405 msg %v", out["msg"])
	}
	out = gmFullPost(t, 200, s.gmSetCharacterHandler, `{"name":"hero","level":101}`)
	if out["msg"] != "等级 101 超出范围（1 ~ 100）" {
		t.Fatalf("character level msg %v", out["msg"])
	}
	out = gmFullPost(t, 200, s.gmSetCharacterHandler, `{"name":"hero","cash":-5}`)
	if out["msg"] != "金币不能为负（收到 -5）" {
		t.Fatalf("character cash msg %v", out["msg"])
	}
	out = gmFullPost(t, 200, s.gmSetCharacterHandler, `{"name":"hero","school":12}`)
	if out["msg"] != "门派编号不合法（收到 12；0=无门派 1-8 正式门派 9=新手）" {
		t.Fatalf("character school msg %v", out["msg"])
	}
	// ghost 喺 world 但無 session（ORIG gmFindOnline 只認在線）——
	// 真 set 需要活 session＋store，測試只 pin 不在線/死會話失敗路。
	out = gmFullPost(t, 200, s.gmSetCharacterHandler, `{"name":"ghost","level":50}`)
	if out["ok"] != false {
		t.Fatalf("character dead-session should fail: %v", out)
	}
	if _, ok := out["online"]; !ok {
		t.Fatalf("character fail missing online list")
	}
}

// TestGMScenesOrigKeys — func11: spawnEnabled/radius/maxTotal/maxTotalText。
func TestGMScenesOrigKeys(t *testing.T) {
	s := gmParityServer()
	out := gmFullJSON(t, 200, s.gmScenesHandler, httptest.NewRequest("GET", "/gm/api/scenes", nil))
	for _, k := range []string{"scenes", "spawnEnabled", "radius", "maxTotal", "maxTotalText"} {
		if _, ok := out[k]; !ok {
			t.Fatalf("scenes missing %q", k)
		}
	}
	if out["maxTotalText"] != "不限" {
		t.Fatalf("scenes maxTotalText %v (TW2_MON_MAX unset → 不限)", out["maxTotalText"])
	}
}

// TestGMBotsOrigKeys — func24 12 鍵。
func TestGMBotsOrigKeys(t *testing.T) {
	s := gmParityServer()
	out := gmFullJSON(t, 200, s.gmBotHandler, httptest.NewRequest("GET", "/gm/api/bots", nil))
	for _, k := range []string{"ok", "count", "bots", "max", "schools", "enabled", "tickMs",
		"patrolM", "chatMs", "engageM", "minLevel", "maxLevel"} {
		if _, ok := out[k]; !ok {
			t.Fatalf("bots missing %q", k)
		}
	}
	if out["minLevel"] != float64(1) || out["maxLevel"] != float64(100) {
		t.Fatalf("bots min/max %v %v", out["minLevel"], out["maxLevel"])
	}
}

// TestGMRateMulOrigKeysAndClamp — func27: 讀取鍵形＋POST clamp
// （經驗/掉落 0~100、攻擊/血量/閃避/角色攻擊 ≥0.01、上限 100）。
func TestGMRateMulOrigKeysAndClamp(t *testing.T) {
	s := gmParityServer()
	// 保存／還原全域倍率（gRateMul 係 package 全域，唔好泄漏去第啲測試）。
	gRateMul.mu.RLock()
	svExp, svDrop, svAtk, svHp, svDodge, svCha := gRateMul.exp, gRateMul.drop,
		gRateMul.atk, gRateMul.hp, gRateMul.dodge, gRateMul.chaAtk
	svAN, svAE, svAB := gRateMul.atkNormal, gRateMul.atkElite, gRateMul.atkBoss
	svHN, svHE, svHB := gRateMul.hpNormal, gRateMul.hpElite, gRateMul.hpBoss
	svDN, svDE, svDB := gRateMul.dodgeNormal, gRateMul.dodgeElite, gRateMul.dodgeBoss
	gRateMul.mu.RUnlock()
	t.Cleanup(func() {
		gRateMul.mu.Lock()
		defer gRateMul.mu.Unlock()
		gRateMul.exp, gRateMul.drop, gRateMul.atk, gRateMul.hp = svExp, svDrop, svAtk, svHp
		gRateMul.dodge, gRateMul.chaAtk = svDodge, svCha
		gRateMul.atkNormal, gRateMul.atkElite, gRateMul.atkBoss = svAN, svAE, svAB
		gRateMul.hpNormal, gRateMul.hpElite, gRateMul.hpBoss = svHN, svHE, svHB
		gRateMul.dodgeNormal, gRateMul.dodgeElite, gRateMul.dodgeBoss = svDN, svDE, svDB
	})
	out := gmFullJSON(t, 200, s.gmRateMulHandler, httptest.NewRequest("GET", "/gm/api/ratemul", nil))
	for _, k := range []string{"exp", "drop", "atk", "hp", "dodge", "charAtk",
		"atkKinds", "hpKinds", "dodgeKinds", "kindNames", "defExp", "defDrop",
		"defAtk", "defHp", "defDodge", "defCharAtk", "max", "file", "fileBase",
		"loaded", "loadErr", "clamped", "hpApplied", "hpRescaled", "saveErr",
		"consistent", "mapsLive", "mapsTotal", "maps"} {
		if _, ok := out[k]; !ok {
			t.Fatalf("ratemul missing %q", k)
		}
	}
	if kn, ok := out["kindNames"].([]any); !ok || len(kn) != 3 {
		t.Fatalf("ratemul kindNames %v", out["kindNames"])
	}
	out = gmFullPost(t, 200, s.gmRateMulHandler, `{"atk":-5,"exp":999}`)
	if out["clamped"] != true {
		t.Fatalf("ratemul clamped %v", out["clamped"])
	}
	if out["atk"] != 0.01 {
		t.Fatalf("ratemul atk clamp %v want 0.01", out["atk"])
	}
	if out["exp"] != 100.0 {
		t.Fatalf("ratemul exp clamp %v want 100", out["exp"])
	}
	out = gmFullJSON(t, 405, s.gmRateMulHandler, httptest.NewRequest("DELETE", "/gm/api/ratemul", nil))
	if out["msg"] != "只接受 GET / POST" {
		t.Fatalf("ratemul 405 msg %v", out["msg"])
	}
}

// TestGMNpcsOrigKeys — 0xb64700: {ok,count,npcs,file,overridden}＋?space 篩圖。
func TestGMNpcsOrigKeys(t *testing.T) {
	s := gmParityServer()
	out := gmFullJSON(t, 200, s.gmNpcListHandler, httptest.NewRequest("GET", "/gm/api/npcs", nil))
	for _, k := range []string{"ok", "count", "npcs", "file", "overridden"} {
		if _, ok := out[k]; !ok {
			t.Fatalf("npcs missing %q", k)
		}
	}
	out = gmFullJSON(t, 200, s.gmNpcListHandler, httptest.NewRequest("GET", "/gm/api/npcs?space=7", nil))
	if c, _ := out["count"].(float64); int(c) != len(out["npcs"].([]any)) {
		t.Fatalf("npcs space filter count mismatch")
	}
}

// TestGMNpcModelsOrigKeys — 0xb64780: {ok,count,models,caps}。
func TestGMNpcModelsOrigKeys(t *testing.T) {
	s := gmParityServer()
	out := gmFullJSON(t, 200, s.gmNpcModelsHandler, httptest.NewRequest("GET", "/gm/api/npc/models", nil))
	for _, k := range []string{"ok", "count", "models", "caps"} {
		if _, ok := out[k]; !ok {
			t.Fatalf("npc models missing %q", k)
		}
	}
}

// TestGMBotClearSceneOverlay — func26: POST JSON {scene} overlay；scene>0
// 只清該圖（空 world → cleared 0，回應 ok）。
func TestGMBotClearSceneOverlay(t *testing.T) {
	s := gmParityServer()
	out := gmFullPost(t, 200, s.gmBotClearHandler, `{"scene":7}`)
	if out["ok"] != true {
		t.Fatalf("bot clear %v", out)
	}
	if _, ok := out["count"]; !ok {
		t.Fatalf("bot clear missing count")
	}
}
