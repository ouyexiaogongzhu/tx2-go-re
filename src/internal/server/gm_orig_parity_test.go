package server

// GM ORIG-parity unit tests (lane gm-orig-parity): pins gmKickHandler /
// gmGive / gmSetSkillState behaviour against tw2server.exe pseudocode
// (gmKickHandler.c / gmGive.c / gmSetSkillState.c). Isolated harness —
// no live cluster, no tw2.db.

import (
	"bytes"
	"encoding/json"
	"net/http"
	"net/http/httptest"
	"strconv"
	"strings"
	"testing"

	"tx2/internal/itemdata"
	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/skilldata"
)

func gmParityServer() *Server {
	// Log: give-success path rawSends an inv ack (wiregate stats WARN on nil
	// logger); no-op logger matches the house test pattern New(nil, &logg.Logger{}).
	s := &Server{world: map[string]*aoiEntry{}, Log: &logg.Logger{}}
	s.worldSet("7/1", &aoiEntry{Key: "7/1", Name: "hero", EID: 1, SpaceID: 7,
		Sess: &session.Session{}, Skills: []int{101}})
	// "ghost" is in the world map but carries a dead (nil) session —
	// ORIG gmGive/gmSetSkillState refuse those with 会话已失效.
	s.worldSet("7/2", &aoiEntry{Key: "7/2", Name: "ghost", EID: 2, SpaceID: 7})
	return s
}

func gmParityJSON(t *testing.T, code int, h http.HandlerFunc, req *http.Request) map[string]any {
	t.Helper()
	rec := httptest.NewRecorder()
	h(rec, req)
	if rec.Code != code {
		t.Fatalf("http %d want %d body=%s", rec.Code, code, rec.Body.String())
	}
	var out map[string]any
	if err := json.Unmarshal(rec.Body.Bytes(), &out); err != nil {
		t.Fatalf("bad json: %v body=%s", err, rec.Body.String())
	}
	return out
}

func gmParityPost(t *testing.T, target, body string) *http.Request {
	t.Helper()
	req := httptest.NewRequest("POST", target, bytes.NewBufferString(body))
	return req
}

func TestGMKickOrigParity(t *testing.T) {
	s := gmParityServer()
	h := s.gmKickHandler

	// POST JSON {name} → 200 with ORIG notice/msg keys (no registered
	// session rows in the harness, so kicked=0 and the no-match msg).
	r := gmParityJSON(t, http.StatusOK, h, gmParityPost(t, "/gm/api/kick", `{"name":"hero"}`))
	if r["ok"] != true || r["kicked"] != float64(0) {
		t.Fatalf("kick by name: %+v", r)
	}
	if r["notice"] != "强制下线（角色 \"hero\"）" {
		t.Fatalf("kick notice: %+v", r["notice"])
	}
	if msg, _ := r["msg"].(string); msg == "" {
		t.Fatalf("kick msg missing: %+v", r)
	}

	// All three params empty → 400 + ORIG message.
	r = gmParityJSON(t, http.StatusBadRequest, h, gmParityPost(t, "/gm/api/kick", `{}`))
	if msg, _ := r["msg"].(string); len(msg) == 0 || r["ok"] != false {
		t.Fatalf("kick empty: %+v", r)
	}

	// Bad JSON body → 400 请求体解析失败.
	r = gmParityJSON(t, http.StatusBadRequest, h, gmParityPost(t, "/gm/api/kick", `{bad`))
	if msg, _ := r["msg"].(string); len(msg) == 0 {
		t.Fatalf("kick bad body: %+v", r)
	}

	// Non-POST without query → 405 with the ORIG message.
	r = gmParityJSON(t, http.StatusMethodNotAllowed, h, httptest.NewRequest("PUT", "/gm/api/kick", nil))
	if msg, _ := r["msg"].(string); len(msg) == 0 {
		t.Fatalf("kick 405: %+v", r)
	}

	// GET ?name= stays 200 (console compat — documented deviation).
	r = gmParityJSON(t, http.StatusOK, h, httptest.NewRequest("GET", "/gm/api/kick?name=hero", nil))
	if r["ok"] != true {
		t.Fatalf("kick GET fallback: %+v", r)
	}
}

func TestGMGiveOrigParity(t *testing.T) {
	s := gmParityServer()
	// itemdata only loads when TW2_ROOT is set at init; reload here so this
	// test doesn't depend on whatever root another test left in the global
	// catalog (full-suite run previously hit the literal item=1 cases).
	t.Setenv("TW2_ROOT", "../../..")
	itemdata.Reload()
	all := itemdata.All()
	if len(all) == 0 {
		t.Skip("itemdata catalog empty in test env")
	}
	good := strconv.Itoa(all[0].ID)
	h := s.gmGiveHandler

	// Unknown item id → ORIG message, ok=false, online list attached.
	r := gmParityJSON(t, http.StatusOK, h, httptest.NewRequest("GET", "/gm/api/give?name=hero&item=999999999", nil))
	if r["ok"] != false {
		t.Fatalf("give unknown item: %+v", r)
	}
	if msg, _ := r["msg"].(string); msg != "未知物品编号 999999999（不在客户端 9724 条配置表里）" {
		t.Fatalf("give unknown msg: %+v", r["msg"])
	}

	// Known item, offline char → no online char.
	r = gmParityJSON(t, http.StatusOK, h, httptest.NewRequest("GET", "/gm/api/give?name=nobody&item="+good, nil))
	if r["ok"] != false {
		t.Fatalf("give offline: %+v", r)
	}

	// Known item, dead-session char → 会话已失效.
	r = gmParityJSON(t, http.StatusOK, h, httptest.NewRequest("GET", "/gm/api/give?name=ghost&item="+good, nil))
	if msg, _ := r["msg"].(string); msg != "角色 ghost 的会话已失效（可能刚下线）" {
		t.Fatalf("give dead session: %+v", r["msg"])
	}

	// Known item, live char, count 0 → floors to 1, ORIG success message.
	e := s.findEntryByName("hero")
	base := len(e.Inventory)
	r = gmParityJSON(t, http.StatusOK, h, httptest.NewRequest("GET", "/gm/api/give?name=hero&item="+good, nil))
	if r["ok"] != true || r["count"] != float64(1) {
		t.Fatalf("give floor: %+v", r)
	}
	if msg, _ := r["msg"].(string); !strings.HasPrefix(msg, "已把") {
		t.Fatalf("give success msg: %+v", r["msg"])
	}
	if len(e.Inventory) != base+1 {
		t.Fatalf("give did not append inventory")
	}
}

func TestGMSetSkillStateOrigParity(t *testing.T) {
	s := gmParityServer()
	q := func(target string) *http.Request { return httptest.NewRequest("GET", target, nil) }

	// Missing name.
	r := s.gmSetSkillStateQuery(q("/gm/api/skill"))
	if r.OK || r.Msg != "missing name" {
		t.Fatalf("skill missing name: %+v", r)
	}

	// Unknown skill id → ORIG message.
	r = s.gmSetSkillStateQuery(q("/gm/api/skill?name=hero&id=999999&realm=1"))
	if r.OK || len(r.Msg) == 0 || !bytes.Contains([]byte(r.Msg), []byte("不在门派技能表里")) {
		t.Fatalf("skill unknown id: %+v", r)
	}

	// Pick a real skill id from the table for the bound / learned cases.
	allSk := skilldata.All()
	if len(allSk) == 0 {
		t.Skip("skilldata table empty in test env")
	}
	sid := allSk[0].ID
	sname := allSk[0].Name

	// Realm / xiuwei / lingguang bound checks (ORIG exact messages).
	r = s.gmSetSkillStateQuery(q("/gm/api/skill?name=hero&id=" + strconv.Itoa(sid) + "&realm=3"))
	if r.OK || !bytes.Contains([]byte(r.Msg), []byte("已悟境界 3 越界")) {
		t.Fatalf("skill realm bound: %+v", r)
	}
	r = s.gmSetSkillStateQuery(q("/gm/api/skill?name=hero&id=" + strconv.Itoa(sid) + "&xiuwei=11"))
	if r.OK || !bytes.Contains([]byte(r.Msg), []byte("修为 11 越界")) {
		t.Fatalf("skill xiuwei bound: %+v", r)
	}
	r = s.gmSetSkillStateQuery(q("/gm/api/skill?name=hero&id=" + strconv.Itoa(sid) + "&lingguang=-1"))
	if r.OK || !bytes.Contains([]byte(r.Msg), []byte("灵光次数不能为负")) {
		t.Fatalf("skill lingguang bound: %+v", r)
	}

	// Nothing to change → ORIG message.
	r = s.gmSetSkillStateQuery(q("/gm/api/skill?name=hero&id=" + strconv.Itoa(sid)))
	if r.OK || !bytes.Contains([]byte(r.Msg), []byte("没有填写要修改")) {
		t.Fatalf("skill empty change: %+v", r)
	}

	// Offline char.
	r = s.gmSetSkillStateQuery(q("/gm/api/skill?name=nobody&id=" + strconv.Itoa(sid) + "&realm=1"))
	if r.OK || !bytes.Contains([]byte(r.Msg), []byte("no online char")) {
		t.Fatalf("skill offline: %+v", r)
	}

	// Dead session → 会话已失效.
	r = s.gmSetSkillStateQuery(q("/gm/api/skill?name=ghost&id=" + strconv.Itoa(sid) + "&realm=1"))
	if r.OK || !bytes.Contains([]byte(r.Msg), []byte("会话已失效")) {
		t.Fatalf("skill dead session: %+v", r)
	}

	// Pick a real skill id from the table for the learned/unlearned cases.

	// Not learned → no silent learn (ORIG exact message).
	r = s.gmSetSkillStateQuery(q("/gm/api/skill?name=hero&id=" + strconv.Itoa(sid) + "&realm=1"))
	if r.OK || !bytes.Contains([]byte(r.Msg), []byte("**没学过** "+sname)) {
		t.Fatalf("skill not learned: %+v", r)
	}

	// Learned → success, state triple written, 已落库 message.
	e := s.findEntryByName("hero")
	e.Skills = append(e.Skills, sid)
	r = s.gmSetSkillStateQuery(q("/gm/api/skill?name=hero&id=" + strconv.Itoa(sid) + "&realm=2&xiuwei=5&lingguang=3"))
	if !r.OK || !bytes.Contains([]byte(r.Msg), []byte("已落库")) {
		t.Fatalf("skill success: %+v", r)
	}
	st, ok := e.SkillData.States[sid]
	if !ok || len(st.Power) != 3 || st.Power[0] != 2 || st.Power[1] != 5 || st.Power[2] != 3 {
		t.Fatalf("skill state write: %+v %+v", ok, st)
	}
}
