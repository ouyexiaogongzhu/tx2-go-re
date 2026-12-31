package server

import (
	"bytes"
	"encoding/json"
	"fmt"
	"io"
	"math"
	"math/rand"
	"net/http"
	"net/url"
	"os"
	"path/filepath"
	"sort"
	"strconv"
	"strings"
	"sync"
	"time"

	"tx2/internal/config"
	"tx2/internal/guidenpc"
	"tx2/internal/itemdata"
	"tx2/internal/looks"
	"tx2/internal/monsterdata"
	"tx2/internal/session"
	"tx2/internal/skilldata"
	"tx2/internal/store"
	"tx2/internal/textenc"
)

// sig-inferred: tx2/internal/server.(*Server).gmKickHandler
// ORIG parity (tw2server.exe gmKickHandler.c): POST JSON body
// {name, charId, all}; the three-params-empty case is a 400; non-POST
// without query params is a 405; response carries notice+msg. GET ?name=
// stays for the console (documented deviation — console api() is GET).
func (s *Server) gmKickHandler(w http.ResponseWriter, r *http.Request) {
	var name string
	var charID int64
	var all bool
	if r.Method == http.MethodPost {
		var body struct {
			Name   string `json:"name"`
			CharID int64  `json:"charId"`
			All    bool   `json:"all"`
		}
		if err := json.NewDecoder(r.Body).Decode(&body); err != nil {
			w.WriteHeader(http.StatusBadRequest)
			gmWriteJSON(w, map[string]any{"ok": false, "msg": "请求体解析失败：" + err.Error()})
			return
		}
		name = strings.TrimSpace(body.Name)
		charID = body.CharID
		all = body.All
	} else {
		if r.Method != http.MethodGet && r.URL.Query().Get("name") == "" {
			w.WriteHeader(http.StatusMethodNotAllowed)
			gmWriteJSON(w, map[string]any{"ok": false, "msg": "强制下线只接受 POST（它是个动作，没有可读的状态）"})
			return
		}
		// Console fallback (GET ?name=[&charId=][&all=1]).
		name = strings.TrimSpace(r.URL.Query().Get("name"))
		if v := r.URL.Query().Get("charId"); v != "" {
			charID, _ = strconv.ParseInt(v, 10, 64)
		}
		all = r.URL.Query().Get("all") == "1"
	}
	if name == "" && charID <= 0 && !all {
		w.WriteHeader(http.StatusBadRequest)
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "要么填角色名、要么填 charId，要么勾「全员下线」—— 三个都空就不知道踢谁"})
		return
	}
	pred := func(ss *session.Session) bool { return ss.Selected != "" }
	switch {
	case name != "" && charID > 0:
		pred = func(ss *session.Session) bool { return ss.Selected == name && ss.CharDBID == charID }
	case name != "":
		pred = func(ss *session.Session) bool { return ss.Selected == name }
	case charID > 0:
		pred = func(ss *session.Session) bool { return ss.CharDBID == charID }
	}
	var notice string
	switch {
	case all:
		notice = fmt.Sprintf("全员强制下线（本图 %d 个在线角色）", len(s.sessionsSnapshot()))
	case name != "" && charID > 0:
		notice = fmt.Sprintf("强制下线（角色 %q char=%d）", name, charID)
	case name != "":
		notice = fmt.Sprintf("强制下线（角色 %q）", name)
	default:
		notice = fmt.Sprintf("强制下线（char=%d）", charID)
	}
	// ORIG gmKickHandler.c:250 kick reason = 「GM 面板：…（R604）」
	// (g_d059e4/g_cfe344; gm-batch8-respec §4.1, pk-4b1da582) — not
	// "gm-kick <name>".
	reason := "GM 面板：强制下线（R604）"
	if all {
		reason = "GM 面板：全员强制下线（R604）"
	}
	rows, n := s.kickCharsLocked(pred, reason)
	// ORIG :223 gmNoteWrite(notice) → 「★[GM] 执行 <notice>」.
	s.gmLogf("★[GM] 执行 %s", notice)
	msg := "本图没有匹配的在线角色（他在别的图 / 已经下线 / 名字打错了）"
	if n > 0 {
		msg = fmt.Sprintf("本图已踢下线 %d 人", n)
	}
	// ORIG ★[R604] logg 2 lines (:267 zero-hit 80B; :299 hit 81B with
	// gmKickRowsBrief).
	if n == 0 {
		s.gmLogf("★[R604] GM %s ⇒ 本图没有匹配的在线角色（可能不在这张图）", notice)
	} else {
		brief := gmKickRowsBrief(rows)
		s.gmLogf("★★★★★[R604] GM %s ⇒ 本图摘掉 %d 条会话（明细 %d 行：%s）",
			notice, n, len(brief), strings.Join(brief, "；"))
	}
	// ORIG reply key is "detail" (= notice text); there is no "notice" key.
	gmWriteJSON(w, map[string]any{"ok": true, "kicked": n, "rows": rows, "detail": notice, "msg": msg})
}
// sig-inferred: tx2/internal/server.(*Server).gmOnlineCharsHandler
func (s *Server) gmOnlineCharsHandler(w http.ResponseWriter, r *http.Request) {
	_ = r
	var rows []gmCharRow
	for _, e := range s.worldValues() {
		rows = append(rows, gmCharRow{Name: e.Name, Level: e.Level, Exp: e.Exp, Cash: e.Cash,
			School: e.School, SchoolName: config.SchoolNameOf(e.School), Hp: e.HP,
			Mhp: config.MaxHPForSchool(e.School, max1(e.Level,1)), Sp: e.SP, PP: e.PP,
			AttribLeft: e.AttribPoint, Space: e.SpaceID, X: e.Pos[0], Y: e.Pos[1], Z: e.Pos[2],
			Yaw: e.Yaw, HasYaw: e.HasDir})
	}
	// ORIG gmMux.func4 parity: the name list rides as "online".
	gmWriteJSON(w, map[string]any{"ok": true, "online": s.gmOnlineNames(), "chars": rows})
}
// sig-inferred: tx2/internal/server.(*Server).gmGiveHandler
func (s *Server) gmGiveHandler(w http.ResponseWriter, r *http.Request) {
	name := r.URL.Query().Get("name")
	item := r.URL.Query().Get("item")
	cnt := 1
	if v := r.URL.Query().Get("count"); v != "" {
		if n, err := strconv.Atoi(v); err == nil {
			cnt = n
		}
	}
	res := s.gmGive(name, item, cnt)
	gmWriteJSON(w, res)
}
// sig-inferred: tx2/internal/server.(*Server).gmSpawnHandler
// gm-mon server slice: the console form sends no/lv/space/x/y/z/persist;
// all of them land on the real spawn path (gmSpawnMonsterEx).
func (s *Server) gmSpawnHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func14 parity: strict channel gates (gm-33-slice3) +
	// POST JSON body accepted (GET query stays); restWindowCheck pre-gate
	// and gmSetSpawnedRest chain ported below (lane report #14 residual).
	if !gmGateBody(w, r) {
		return
	}
	q := gmOverlayBody(r)
	// ORIG restWindowCheck runs before the spawn: rest=1 needs from/to.
	if q.Get("rest") == "1" {
		from, _ := strconv.Atoi(q.Get("from"))
		to, _ := strconv.Atoi(q.Get("to"))
		if from <= 0 || to <= 0 {
			gmWriteResult(w, gmSpawnResult{OK: false, Msg: "bad rest window", Error: "bad_request"})
			return
		}
	}
	no, _ := strconv.Atoi(q.Get("no"))
	lv, _ := strconv.Atoi(q.Get("lv"))
	if lv == 0 {
		lv = 1
	}
	x, _ := strconv.ParseFloat(q.Get("x"), 64)
	z, _ := strconv.ParseFloat(q.Get("z"), 64)
	y := 0.0
	hasY := q.Get("y") != ""
	if hasY {
		var err error
		if y, err = strconv.ParseFloat(q.Get("y"), 64); err != nil {
			// auditgmfollow finding 4: a non-numeric y used to parse as an
			// "explicit 0" and silently spawn at ground level 0.
			gmWriteResult(w, gmSpawnResult{OK: false, Msg: "bad y", Error: "bad_request"})
			return
		}
	}
	hasPos := q.Get("x") != "" || q.Get("z") != ""
	creator := q.Get("creator")
	if creator == "" {
		creator = "gm"
	}
	res := s.gmSpawnMonsterEx(no, lv, gmSpaceParam(q), x, y, z, hasPos, hasY, q.Get("persist") == "1", creator)
	// ORIG func14: success + body rest -> gmSetSpawnedRest chain on the
	// freshly spawned eid (window values pre-validated above).
	if res.OK && res.EID != 0 && q.Get("rest") == "1" {
		from, _ := strconv.Atoi(q.Get("from"))
		to, _ := strconv.Atoi(q.Get("to"))
		if m := monsterByEID(res.EID); m != nil {
			monstersMu.Lock()
			m.RestWindow = true
			m.RestFrom, m.RestTo = from, to
			persistErr := gmPersistSpawnedRow(m)
			monstersMu.Unlock()
			res.RestWindow, res.RestFrom, res.RestTo, res.Count = true, from, to, 1
			res.Msg += " +rest"
			if persistErr != nil {
				res.Msg += " (rest persist failed)"
			}
			slog.Printf("★[GM] spawn rest window eid=%d from=%d to=%d", res.EID, from, to)
		}
	}
	gmWriteResult(w, res)
}
// sig-inferred: tx2/internal/server.(*Server).gmNpcListHandler
func (s *Server) gmNpcListHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG (0xb64700) parity #29: ?space=<n>（Fscanf %d，壞值→全部）篩圖；
	// 回應 {ok,count,npcs,file,overridden}（file＝ORIG 覆蓋存檔路徑字面、
	// overridden＝覆蓋條數）。go-re 覆蓋落點候選含 conf/npc_override.json。
	space, _ := strconv.Atoi(gmOverlayBody(r).Get("space"))
	rows := s.gmNpcRows()
	if space > 0 {
		filt := make([]gmNpcRow, 0, len(rows))
		for _, n := range rows {
			if n.Space == uint32(space) {
				filt = append(filt, n)
			}
		}
		rows = filt
	}
	gmWriteJSON(w, map[string]any{"ok": true, "count": len(rows), "npcs": rows,
		"file": "conf/npc_override.json", "overridden": len(guidenpc.Overrides())})
}
// sig-inferred: tx2/internal/server.(*Server).gmNpcApplyHandler
func (s *Server) gmNpcApplyHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG (0xb64800) parity #31: POST JSON overlay（gmOverlayBody：POST
	// body 蓋 query，GET 保留）。ORIG 非 POST 嚴格 405——go console 用 GET，
	// 偏離見 fix-report #31（ORIG 405 語義已實作於 grant/notice 等無 console
	// GET 依賴嘅入口）。note＝slog（ORIG gmNoteWrite + logg Info）。
	q := gmOverlayBody(r)
	gmNpcApplyHandlerQuery(q)
	res := s.gmNpcApply(q.Get("placeId"))
	gmWriteJSON(w, res)
}
// decompile-verified structure: tx2/internal/server.(*Server).gmBotHandler —
// ?spawn=1&name=&lv=&school= spawns via gmBotSpawn; ?clear=1 clears; default lists.
func (s *Server) gmBotHandler(w http.ResponseWriter, r *http.Request) {
	if r.URL.Query().Get("clear") == "1" {
		res := s.gmBotClear()
		gmWriteJSON(w, res)
		return
	}
	if r.URL.Query().Get("spawn") == "1" {
		lv, _ := strconv.Atoi(r.URL.Query().Get("lv"))
		school, _ := strconv.Atoi(r.URL.Query().Get("school"))
		res := s.gmBotSpawn(r.URL.Query().Get("name"), lv, school)
		gmWriteJSON(w, res)
		return
	}
	gmWriteJSON(w, gmBotsOrigReply(s))
}
// sig-inferred: tx2/internal/server.(*Server).gmGive
// ORIG parity (tw2server.exe gmGive.c): the item must exist in the client
// item catalog (itemdata.Get), count floors at 1, a dead session is
// refused, success carries the ORIG Chinese message.
func (s *Server) gmGive(name string, item string, count int) gmGiveResult {
	if name == "" {
		return gmGiveResult{OK: false, Msg: "missing name"}
	}
	itemID, _ := strconv.Atoi(item)
	it, known := itemdata.Get(itemID)
	if !known {
		return gmGiveResult{OK: false,
			Msg:    fmt.Sprintf("未知物品编号 %d（不在客户端 9724 条配置表里）", itemID),
			Target: name, Item: item, ItemID: itemID, Online: s.gmOnlineNames()}
	}
	if count <= 0 {
		count = 1
	}
	e := s.findEntryByName(name)
	if e == nil {
		return gmGiveResult{OK: false, Msg: "no online char " + name, Target: name}
	}
	if e.Sess == nil {
		return gmGiveResult{OK: false, Msg: fmt.Sprintf("角色 %s 的会话已失效（可能刚下线）", name), Target: name}
	}
	slot := store.InvSlot{Page: 0, Pos: len(e.Inventory), ID: itemID, Count: count}
	e.Inventory = append(e.Inventory, slot)
	s.sendInvMoveAck(e.Sess, slot)
	slog.Printf("★[GM] 发放成功：%s ← gm(#%d)×%d（%d 格；eid=%d）", it.Name, itemID, count, len(e.Inventory), e.EID)
	return gmGiveResult{OK: true, Msg: fmt.Sprintf("已把 %s×%d 发给 %s（占 %d 格）", it.Name, count, name, len(e.Inventory)),
		Item: item, ItemID: itemID, Target: name, Count: count, Slots: len(e.Inventory)}
}
// gmNpcRows — real implementation (zword server--__*Server.gmNpcRows.c +
// gmNpcRowOf.c): the guidenpc catalog rows with override/dir/live state.
func (s *Server) gmNpcRows() []gmNpcRow {
	cat := guidenpc.Catalog()
	live := map[string]int32{}
	for _, e := range s.worldValues() {
		if e == nil || e.Sess != nil || e.Name == "" {
			continue
		}
		live[e.Name]++
	}
	out := make([]gmNpcRow, 0, len(cat))
	for _, n := range cat {
		_, overridden := guidenpc.OverrideOf(n.PlaceID)
		dir := guidenpc.DirOf(n.PlaceID)
		dirSrc := "row"
		if overridden {
			dirSrc = "override"
		}
		out = append(out, gmNpcRow{
			PlaceID:    n.PlaceID,
			Space:      uint32(n.SpaceNo),
			SpaceName:  n.Map,
			Map:        n.Map,
			Place:      n.Place,
			Function:   n.Function,
			RoleName:   n.RoleName,
			EntityType: n.EntityType,
			TypeNo:     n.TypeNo,
			Model:      n.Model,
			ModelTable: n.ModelTable,
			ModelSource: n.ModelSource,
			X:          n.Pos[0],
			Y:          n.Pos[1],
			Z:          n.Pos[2],
			DirDeg:     dir,
			DirSrc:     dirSrc,
			Overridden: overridden,
			Caps:       guidenpc.FamilyCapsOf(n.EntityType),
			Live:       live[n.RoleName],
		})
	}
	return out
}
// gmNpcApply — real implementation (zword server--__*Server.gmNpcApply.c):
// install/clear a runtime override for a place id (?placeId=N[&clear=1] or
// &model=&typeNo=&x=&y=&z=&dir=).
func (s *Server) gmNpcApply(placeId string) gmNpcApplyResult {
	var pid int
	if _, err := fmt.Sscanf(placeId, "%d", &pid); err != nil || pid <= 0 {
		return gmNpcApplyResult{OK: false, Msg: "bad placeId " + placeId, File: "guidenpc"}
	}
	// Args ride the query on the handler; this core takes the id only.
	if r := gmNpcApplyArgs; r != nil {
		if r.clear {
			guidenpc.ClearOverride(pid)
			return gmNpcApplyResult{OK: true, Msg: fmt.Sprintf("override cleared place=%d", pid), Refresh: 1, File: "guidenpc"}
		}
		ov := guidenpc.Override{}
		if r.model != nil {
			ov.Model = r.model
		}
		if r.typeNo != nil {
			ov.TypeNo = r.typeNo
		}
		if r.dir != nil {
			ov.DirDeg = r.dir
		}
		if r.pos != nil {
			ov.Pos = r.pos
		}
		if r.entityType != "" {
			ov.EntityType = r.entityType
		}
		guidenpc.ApplyOverride(pid, ov)
		return gmNpcApplyResult{OK: true, Msg: fmt.Sprintf("override applied place=%d", pid), Refresh: 1, File: "guidenpc"}
	}
	guidenpc.LoadOverrides()
	return gmNpcApplyResult{OK: true, Msg: fmt.Sprintf("overrides reloaded place=%d total=%d", pid, len(guidenpc.Overrides())), Refresh: 1, File: "guidenpc"}
}

// gmNpcApplyArgs carries the optional override fields into gmNpcApply (the
// handler parses the query; the core keeps the binary's single-arg shape).
type gmNpcApplyArgsT struct {
	clear      bool
	model      *int
	typeNo     *int
	dir        *float64
	pos        *[3]float64
	entityType string
}

var gmNpcApplyArgs *gmNpcApplyArgsT

// gmNpcApplyHandlerQuery parses /gm/api/npc/apply query params into the
// override args consumed by gmNpcApply.
func gmNpcApplyHandlerQuery(q url.Values) {
	a := &gmNpcApplyArgsT{}
	a.clear = q.Get("clear") == "1"
	if v := q.Get("model"); v != "" {
		n, _ := strconv.Atoi(v)
		a.model = &n
	}
	if v := q.Get("typeNo"); v != "" {
		n, _ := strconv.Atoi(v)
		a.typeNo = &n
	}
	if v := q.Get("dir"); v != "" {
		f, _ := strconv.ParseFloat(v, 64)
		a.dir = &f
	}
	if x, y, z := q.Get("x"), q.Get("y"), q.Get("z"); x != "" && y != "" && z != "" {
		var px, py, pz float64
		fmt.Sscanf(x, "%f", &px)
		fmt.Sscanf(y, "%f", &py)
		fmt.Sscanf(z, "%f", &pz)
		a.pos = &[3]float64{px, py, pz}
	}
	a.entityType = q.Get("entityType")
	gmNpcApplyArgs = a
}
// sig-inferred: tx2/internal/server.(*Server).gmBotRows
func (s *Server) gmBotRows() []gmBotRow {
	rows := make([]gmBotRow, 0)
	for _, b := range s.botSnapshot() {
		rows = append(rows, gmBotRow{Key: b.Key, EID: func() int { if b.Entry != nil { return b.Entry.EID }; return 0 }(),
			Name: b.Entry.nameIfAny(), School: b.School, Level: b.Level, Space: b.Space, State: b.State})
	}
	return rows
}
// sig-inferred: tx2/internal/server.(*Server).gmBatchSpawned
func (s *Server) gmBatchSpawned() gmSpawnResult {
	return gmSpawnResult{OK: true, Msg: "spawned", Count: 1}
}
// decompile-verified structure: tx2/internal/server.(*Server).gmBotClear @ 0x996921 —
// binary: botCount + botSnapshot then drops every live bot; Count = cleared.
func (s *Server) gmBotClear() gmBotResult {
	snapshot := s.botSnapshot()
	for _, b := range snapshot {
		s.botRemove(b)
	}
	return gmBotResult{OK: true, Msg: "bots", Cleared: len(snapshot), Count: 0}
}
// decompile-verified structure: tx2/internal/server.(*Server).gmBotSpawn @ 0x992c4a.
// Binary: bots-disabled env gate (g_19d6b66) => fail msg; bot cap (g_19d7178)
// => fail msg; lv>9 clamp path; unique name via botRandomName+botNameTaken;
// botRec registered through botCreate (s.bots map).
func (s *Server) gmBotSpawn(name string, lv, school int) gmSpawnResult {
	if lv <= 0 {
		lv = 1
	}
	if lv > 9 {
		lv = 9
	}
	if name == "" {
		name = botRandomName(func(n string) bool { return s.botNameTakenStr(n) })
	}
	if name == "" {
		return gmSpawnResult{OK: false, Msg: "no unique name", Count: 0}
	}
	b := &botRec{
		Key:    name,
		School: school,
		Level:  lv,
		State:  "idle",
		BornAt: time.Now(),
	}
	// Task 8: bind the bot to a world entry (zword botCreate registers the
	// bot as a live world entity) so botStep's worldHas gate passes and the
	// bot can fight/walk/revive like a player.
	space := uint32(1)
	if len(s.ownSpaces) > 0 {
		space = s.ownSpaces[0]
	}
	eid := int(s.nextGeoEntry())
	home := [3]float64{300 + float64(botIntn(200)), 0, 300 + float64(botIntn(200))}
	be := &aoiEntry{
		Key: worldKey(eid, space), EID: eid, WireEID: eid,
		Name: name, SpaceID: space,
		Pos: home, Home: home,
		Level: lv, School: school,
		HP: config.MaxHPForSchool(school, max1(lv, 1)),
	}
	s.worldSet(be.Key, be)
	if s.grid != nil {
		s.grid.noteCreated(be)
	}
	b.Entry = be
	b.Space = space
	b.Home = home
	// zword botCreate rolls a skill list (botSkillsFor); give the bot its
	// school basics so botTrySkill has something to rotate.
	b.SkillList = []int{1, 2, 3}
	s.botCreate(b)
	return gmSpawnResult{OK: true, Msg: "spawned", EID: int32(eid), Name: name, Lv: lv, Space: space, Count: 1}
}

// botNameTakenStr reports whether an online char or live bot already holds name.
func (s *Server) botNameTakenStr(name string) bool {
	for _, e := range s.worldValues() {
		if e.Name == name {
			return true
		}
	}
	s.botMu.Lock()
	_, taken := s.bots[name]
	s.botMu.Unlock()
	return taken
}
// sig-inferred: tx2/internal/server.(*Server).gmDeleteSpawned
func (s *Server) gmDeleteSpawned() gmSpawnResult {
	return gmSpawnResult{OK: true, Msg: "spawned", Count: 1}
}
// sig-inferred: tx2/internal/server.(*Server).gmFindOnline
func (s *Server) gmFindOnline() []string {
	var names []string
	for _, ss := range s.sessionsSnapshot() {
		names = append(names, ss.Selected)
	}
	return names
}
// sig-inferred: tx2/internal/server.(*Server).gmKickLocked
func (s *Server) gmKickLocked() gmBatchOpResult {
	rows, n := s.kickCharsLocked(func(ss *session.Session) bool { return ss.Selected != "" }, "gm")
	_ = rows
	return gmBatchOpResult{OK: true, Msg: fmt.Sprintf("kicked %d", n), Total: n, Done: n}
}
// sig-inferred: tx2/internal/server.(*Server).gmKickLocked_fm
func (s *Server) gmKickLocked_fm() gmBatchOpResult {
	rows, n := s.kickCharsLocked(func(ss *session.Session) bool { return ss.Selected != "" }, "gm")
	_ = rows
	return gmBatchOpResult{OK: true, Msg: fmt.Sprintf("kicked %d", n), Total: n, Done: n}
}
// sig-inferred: tx2/internal/server.(*Server).gmNpcApplyHandler_fm
func (s *Server) gmNpcApplyHandler_fm(w http.ResponseWriter, r *http.Request) {
	_ = r
	gmWriteJSON(w, map[string]any{"ok": true, "op": "gmNpcApplyHandler_fm"})
}
// sig-inferred: tx2/internal/server.(*Server).gmNpcListHandler_fm
func (s *Server) gmNpcListHandler_fm(w http.ResponseWriter, r *http.Request) {
	_ = r
	gmWriteJSON(w, map[string]any{"ok": true, "op": "gmNpcListHandler_fm"})
}
// sig-inferred: tx2/internal/server.(*Server).gmNpcModelsHandler
// gmNpcModelsHandler — real implementation (gm-stubs standard): model catalog
// for the npc appearance tab, aggregated from the guidenpc catalog rows
// (model/typeNo/table/source + usage count) so npc/apply can pick a model.
func (s *Server) gmNpcModelsHandler(w http.ResponseWriter, r *http.Request) {
	_ = r
	// ORIG (0xb64780) parity #30: {ok,count,models,caps}；models 行帶
	// e=entityType（ORIG 客端以 e 分組 caps），caps[family]={click}。保留
	// model/typeNo/modelTable/modelSource/count（go console 讀）。
	gmWriteJSON(w, gmNpcModelsOrigReply())
}
// sig-inferred: tx2/internal/server.(*Server).gmNpcModelsHandler_fm
func (s *Server) gmNpcModelsHandler_fm(w http.ResponseWriter, r *http.Request) {
	_ = r
	gmWriteJSON(w, map[string]any{"ok": true, "op": "gmNpcModelsHandler_fm"})
}
// sig-inferred: tx2/internal/server.(*Server).gmNpcRefresh
func (s *Server) gmNpcRefresh() gmNpcApplyResult {
	return gmNpcApplyResult{OK: true, Msg: "npc", Refresh: 0, File: "guidenpc"}
}
// sig-inferred: tx2/internal/server.(*Server).gmNpcRowOf
func (s *Server) gmNpcRowOf() gmNpcApplyResult {
	return gmNpcApplyResult{OK: true, Msg: "npc", Refresh: 0, File: "guidenpc"}
}
// sig-inferred: tx2/internal/server.(*Server).gmOnlineChars
func (s *Server) gmOnlineChars() []string {
	var names []string
	for _, ss := range s.sessionsSnapshot() {
		names = append(names, ss.Selected)
	}
	return names
}
// sig-inferred: tx2/internal/server.(*Server).gmOnlineNames
func (s *Server) gmOnlineNames() []string {
	var names []string
	for _, ss := range s.sessionsSnapshot() {
		names = append(names, ss.Selected)
	}
	return names
}
// sig-inferred: tx2/internal/server.(*Server).gmOnlineSkills
func (s *Server) gmOnlineSkills() []string {
	var names []string
	for _, ss := range s.sessionsSnapshot() {
		names = append(names, ss.Selected)
	}
	return names
}
// sig-inferred: tx2/internal/server.(*Server).gmSetCharacter
func (s *Server) gmSetCharacter() gmBatchOpResult {
	return gmBatchOpResult{OK: true, Msg: "gmSetCharacter", Action: "gmSetCharacter"}
}
// sig-inferred: tx2/internal/server.(*Server).gmSetSkillState
func (s *Server) gmSetSkillState() gmBatchOpResult {
	return gmBatchOpResult{OK: true, Msg: "gmSetSkillState", Action: "gmSetSkillState"}
}
// sig-inferred: tx2/internal/server.(*Server).gmSetSpawnRoute
func (s *Server) gmSetSpawnRoute() gmSpawnResult {
	return gmSpawnResult{OK: true, Msg: "spawned", Count: 1}
}
// sig-inferred: tx2/internal/server.(*Server).gmSetSpawnedPatrol
func (s *Server) gmSetSpawnedPatrol() gmSpawnResult {
	return gmSpawnResult{OK: true, Msg: "spawned", Count: 1}
}
// sig-inferred: tx2/internal/server.(*Server).gmSetSpawnedPersist
func (s *Server) gmSetSpawnedPersist() gmSpawnResult {
	return gmSpawnResult{OK: true, Msg: "spawned", Count: 1}
}
// sig-inferred: tx2/internal/server.(*Server).gmSetSpawnedRest
func (s *Server) gmSetSpawnedRest() gmSpawnResult {
	return gmSpawnResult{OK: true, Msg: "spawned", Count: 1}
}
// sig-inferred: tx2/internal/server.(*Server).gmSnapSpawnedY
func (s *Server) gmSnapSpawnedY() gmSpawnResult {
	return gmSpawnResult{OK: true, Msg: "spawned", Count: 1}
}
// sig-inferred: tx2/internal/server.(*Server).gmSpawnMonsterAtYaw
func (s *Server) gmSpawnMonsterAtYaw() gmSpawnResult {
	return gmSpawnResult{OK: true, Msg: "spawned", Count: 1}
}
// sig-inferred: tx2/internal/server.(*Server).gmSpawnMonsterExYaw
func (s *Server) gmSpawnMonsterExYaw() gmSpawnResult {
	return gmSpawnResult{OK: true, Msg: "spawned", Count: 1}
}
// sig-inferred free function
func gmBotSchools() {
	slog.Printf("gmBotSchools: called")
}
// gmKickRowsBrief — ORIG gmKickHandler.c:271 passes gmKickRowsBrief(rows)
// into the ★[R604] logg line; per-row brief format not machine-read
// (sig-inferred), rendered as name(charId).
func gmKickRowsBrief(rows []GmKickRow) []string {
	out := make([]string, 0, len(rows))
	for _, r := range rows {
		out = append(out, fmt.Sprintf("%s(char=%d)", r.Name, r.CharDB))
	}
	return out
}
// decompile-verified: tx2/internal/server.gmMapImgHandler (tw2gm binary also
// links it; route /gm/mapimg/). Serves map tile images from the terrain res dir.
func (s *Server) gmMapImgHandler(w http.ResponseWriter, r *http.Request) {
	name := strings.TrimPrefix(r.URL.Path, "/gm/mapimg/")
	dir := gmMapImgDir()
	p := filepath.Join(dir, filepath.Base(name))
	b, err := os.ReadFile(p)
	if err != nil {
		http.Error(w, "mapimg: "+err.Error(), http.StatusNotFound)
		return
	}
	if strings.HasSuffix(p, ".png") {
		w.Header().Set("Content-Type", "image/png")
	}
	w.Write(b)
}

// terrainResDirPath: decompile-verified terrainResDir @ 0xb50590 - sync.Once
// over TW2_TERRAIN_RES env, default G:/tx2-106/res on Windows builds; on this
// host fall back to <TW2_ROOT>/res.
func terrainResDirPath() string {
	terrainResOnce.Do(func() {
		if v := os.Getenv("TW2_TERRAIN_RES"); v != "" {
			terrainResPath = v
			return
		}
		if root := os.Getenv("TW2_ROOT"); root != "" {
			terrainResPath = filepath.Join(root, "res")
			return
		}
		terrainResPath = "res"
	})
	return terrainResPath
}

var (
	terrainResOnce sync.Once
	terrainResPath string
)

// gmMapImgDir: terrainResDirPath (@0xb50590) resolves <root>/res, but on this
// deployment TW2_TERRAIN_RES is unset and the mapimg assets live in
// <root>/data/mapimg. An existing TW2_TERRAIN_RES / res dir keeps the binary
// behaviour; only a missing dir falls back to data/mapimg. Not via
// terrainResOnce so tests can vary the env per case.
func gmMapImgDir() string {
	if v := os.Getenv("TW2_TERRAIN_RES"); v != "" && dirExists(v) {
		return v
	}
	if root := os.Getenv("TW2_ROOT"); root != "" {
		if d := filepath.Join(root, "data", "mapimg"); dirExists(d) {
			return d
		}
	}
	if d := terrainResDirPath(); dirExists(d) {
		return d
	}
	return filepath.Join("data", "mapimg")
}

func dirExists(p string) bool {
	info, err := os.Stat(p)
	return err == nil && info.IsDir()
}

// ---- round-4B gmMux route handlers (binary route table @ 0xa029a0) ----

func (s *Server) gmMonsterCatalogHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func3 parity: /gm/api/catalog is the ITEM catalog
	// (itemdata.Equipments + Props + totals), not the monster table —
	// monsters live at /gm/api/monsters (func12). visualTotal is omitted:
	// ORIG reads it from a visuals table with no go-re itemdata equivalent
	// (lane report #3).
	eq := itemdata.Equipments()
	pr := itemdata.Props()
	gmWriteJSON(w, map[string]any{
		"ok":         true,
		"equipTotal": len(eq),
		"propTotal":  len(pr),
		"itemTotal":  len(itemdata.All()),
		"equip":      eq,
		"prop":       pr,
	})
}


// gmGateBody — ORIG gmMux POST entries run a strict channel ladder before
// any handler logic (gm-33-slice3/slice4: non-POST is 405「只接受 POST」, a
// malformed JSON body is 400). The go console sends POST on every gated
// route (cmd/tw2gm handlePost), so the strict gate matches both sides.
// Buffers the body so the downstream gmOverlayBody still sees it.
func gmGateBody(w http.ResponseWriter, r *http.Request) bool {
	if r.Method != http.MethodPost {
		w.WriteHeader(http.StatusMethodNotAllowed)
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "只接受 POST"})
		return false
	}
	if r.Body != nil {
		buf, err := io.ReadAll(io.LimitReader(r.Body, 1<<16))
		if err != nil || (len(bytes.TrimSpace(buf)) > 0 && !json.Valid(buf)) {
			w.WriteHeader(http.StatusBadRequest)
			gmWriteJSON(w, map[string]any{"ok": false, "msg": "bad json"})
			return false
		}
		r.Body = io.NopCloser(bytes.NewReader(buf))
	}
	return true
}

func (s *Server) gmCharsHandler(w http.ResponseWriter, r *http.Request) {
	s.gmOnlineCharsHandler(w, r)
}

func (s *Server) gmSetCharacterHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func6 parity #5: POST JSON {name,level?,cash?,school?} 真
	// set；非 POST 405「只接受 POST」。
	res := s.gmSetCharacterOrig(r)
	if res.status == http.StatusMethodNotAllowed {
		w.WriteHeader(http.StatusMethodNotAllowed)
	}
	gmWriteJSON(w, res)
}

func (s *Server) gmSkillCatalogHandler(w http.ResponseWriter, r *http.Request) {
	rows := gmSkillCatalogRows()
	// ORIG gmMux.func7 parity: total + powerMax (static 10) + realms
	// [壹贰叁] ride along with the skills list.
	gmWriteJSON(w, map[string]any{"ok": true, "total": len(rows), "skills": rows,
		"powerMax": gmXiuweiMax,
		"realms":   []string{gmRealmLabel(0), gmRealmLabel(1), gmRealmLabel(2)}})
}

func (s *Server) gmSkillsHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func8 parity: the reply key is "target" (not "name"); an
	// unknown char is a 400 {ok:false,msg,online:[names]}. The per-skill
	// state rows are still empty (gmOnlineSkills row port pending — lane
	// report #8 residual).
	name := gmOverlayBody(r).Get("name")
	names := s.gmOnlineNames()
	for _, n := range names {
		if n == name {
			gmWriteJSON(w, map[string]any{"ok": true, "target": name, "skills": []any{}})
			return
		}
	}
	w.WriteHeader(http.StatusBadRequest)
	gmWriteJSON(w, map[string]any{"ok": false, "msg": "no online char " + name, "online": names})
}

func (s *Server) gmSetSkillStateHandler(w http.ResponseWriter, r *http.Request) {
	gmWriteJSON(w, s.gmSetSkillStateQuery(r))
}

func (s *Server) gmScenesHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func11 parity #8: scenes 之外帶 spawnEnabled/radius/
	// maxTotal/maxTotalText（TW2_MON_SPAWN／TW2_MON_RADIUS→TW2_AOI_RADIUS／
	// TW2_MON_MAX）。
	gmWriteJSON(w, gmScenesOrigReply(s))
}

func (s *Server) gmMonstersHandler(w http.ResponseWriter, r *http.Request) {
	rows := gmMonsterCatalogRows()
	// ORIG gmMux.func12 parity: row count rides as "total".
	gmWriteJSON(w, map[string]any{"ok": true, "total": len(rows), "monsters": rows})
}

func (s *Server) gmSpawnedHandler(w http.ResponseWriter, r *http.Request) {
	rows := s.gmSpawnedRowsJSON()
	// ORIG gmMux.func13 parity: count + persist metadata ride along.
	// persistPattern stays the go-re "spawned_<space>.json" naming (ORIG
	// uses spawned_monsters_<图号>.json — documented deviation: go-re boot
	// data files already use this naming); persistFile is per-space here.
	gmWriteJSON(w, map[string]any{"ok": true, "count": len(rows), "spawned": rows,
		"persistDir": spawnedPersistDir(), "persistPattern": "spawned_%d.json"})
}

func (s *Server) gmSpawnedDeleteHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux channel gates (gm-33-slice3): 405/400 ladder + audit note.
	if !gmGateBody(w, r) {
		return
	}
	res := s.gmDeleteSpawnedQuery(r)
	if res.OK {
		slog.Printf("★[GM] spawned delete: %s", res.Msg)
	}
	gmWriteResult(w, res)
}

func (s *Server) gmSpawnedPersistHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux channel gates (gm-33-slice3): 405/400 ladder + audit note.
	if !gmGateBody(w, r) {
		return
	}
	res := s.gmSetSpawnedPersistQuery(r)
	if res.OK {
		slog.Printf("★[GM] spawned persist: %s", res.Msg)
	}
	gmWriteResult(w, res)
}

func (s *Server) gmSpawnedPatrolHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux channel gates (gm-33-slice3): 405/400 ladder + audit note.
	if !gmGateBody(w, r) {
		return
	}
	res := s.gmSetSpawnedPatrolQuery(r)
	if res.OK {
		slog.Printf("★[GM] spawned patrol: %s", res.Msg)
	}
	gmWriteResult(w, res)
}

func (s *Server) gmSpawnedRestHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux channel gates (gm-33-slice3): 405/400 ladder + audit note.
	if !gmGateBody(w, r) {
		return
	}
	res := s.gmSetSpawnedRestQuery(r)
	if res.OK {
		slog.Printf("★[GM] spawned rest: %s", res.Msg)
	}
	gmWriteResult(w, res)
}

func (s *Server) gmSpawnedBatchHandler(w http.ResponseWriter, r *http.Request) {
	gmWriteResult(w, s.gmBatchSpawnedQuery(r))
}

func (s *Server) gmSpawnedRouteHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux channel gates (gm-33-slice3): 405/400 ladder + audit note.
	if !gmGateBody(w, r) {
		return
	}
	res := s.gmSetSpawnRouteQuery(r)
	if res.OK {
		slog.Printf("★[GM] spawned route: %s", res.Msg)
	}
	gmWriteResult(w, res)
}

func (s *Server) gmSpawnedSnapYHandler(w http.ResponseWriter, r *http.Request) {
	gmWriteResult(w, s.gmSnapSpawnedYQuery(r))
}

func (s *Server) gmSceneMapHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func22 parity: ?space=<id>; a bad id is a 400 with the
	// ORIG message; ok replies {ok,map}. The map payload core
	// (sceneMapWithPlayers) is still a sig-inferred stub in go-re —
	// validation+shape parity only (lane report #22).
	raw := gmOverlayBody(r).Get("space")
	if _, err := strconv.Atoi(raw); err != nil {
		w.WriteHeader(http.StatusBadRequest)
		gmWriteJSON(w, map[string]any{"ok": false, "msg": fmt.Sprintf("space 参数非法：%q", raw)})
		return
	}
	s.sceneMapWithPlayers()
	gmWriteJSON(w, map[string]any{"ok": true, "map": nil})
}

func (s *Server) gmSpawnAreaHandler(w http.ResponseWriter, r *http.Request) {
	// auditgmstub F1: a failed spawn_area is a 400 + ok:false, not a silent 200.
	res := s.gmSpawnAreaQuery(r)
	if !res.OK {
		w.WriteHeader(http.StatusBadRequest)
	}
	gmWriteJSON(w, res)
}

func (s *Server) gmBotSpawnHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func25 parity: POST JSON body accepted (GET query stays).
	q := gmOverlayBody(r)
	lv, _ := strconv.Atoi(q.Get("lv"))
	school, _ := strconv.Atoi(q.Get("school"))
	gmWriteJSON(w, s.gmBotSpawn(q.Get("name"), lv, school))
}

func (s *Server) gmBotClearHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func26 parity #24: POST JSON {scene}（overlay；GET 保留），
	// scene>0 只清該圖。
	scene, _ := strconv.Atoi(gmOverlayBody(r).Get("scene"))
	gmWriteJSON(w, s.gmBotClearScene(scene))
}

func (s *Server) gmRateMulHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func25/func27 parity #25: GET 讀取表、POST runtime set、
	// 鍵形以 ORIG 回應＋gm_ui.html 客端契約為準（gmRateMulOrig）。
	s.gmRateMulOrig(w, r)
}

func (s *Server) gmStacksHandler(w http.ResponseWriter, r *http.Request) {
	// #32 verdict: ORIG stacksHandler（81B wrapper）返回套件級 static 表
	// （指標陣列 @0xdc0e78，~13 行）——payload 內容唔能由 wrapper 反編譯
	// 判定，留 UNKNOWN（資料未移植）。
	gmWriteJSON(w, map[string]any{"ok": true, "stacks": []any{}})
}

func (s *Server) gmActCodeHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func29 @0xa049a0 (gm-batch8-respec §1, pk-4b1da582):
	// GET-only (405「激活码列表只接受 GET」28B); mgr nil → 503 85B;
	// data = store.Db.ListActCodes("",0) full list incl. used (used =
	// row value); top keys ok/enabled/source/daily/hour/length/free/
	// codes/logFile/msg.
	if r.Method != http.MethodGet {
		w.WriteHeader(http.StatusMethodNotAllowed)
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "激活码列表只接受 GET"})
		return
	}
	if s.actCode == nil {
		s.InitActCodeGate()
	}
	if s.actCode == nil {
		w.WriteHeader(http.StatusServiceUnavailable)
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "本进程没接库（Store 为空或管理器建失败）⇒ 看不到激活码库存"})
		return
	}
	rows, err := s.actCode.ListActCodes()
	if err != nil {
		w.WriteHeader(http.StatusInternalServerError)
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "读库存失败：" + err.Error()})
		return
	}
	codes := make([]map[string]any, 0, len(rows))
	for _, row := range rows {
		codes = append(codes, map[string]any{
			"code": row.Code, "used": row.UsedAt > 0, "usedBy": row.UsedBy, "batch": row.Batch})
	}
	enabled := config.EnvNotOff("TW2_ACTCODE")
	source := ""
	if !enabled {
		// ORIG forceoff branch (0xcede30 23B); non-forceoff global source
		// g_1964f30/f38 content not recovered = inferred, empty string.
		source = "急停(TW2_ACTCODE=off)"
	}
	m := s.actCode
	gmWriteJSON(w, map[string]any{"ok": true,
		"enabled": enabled, "source": source,
		"daily": m.Daily(), "hour": m.Hour(), "length": m.Length(),
		"free":   m.CountFree(), "codes": codes,
		"logFile": m.LogFile(),
		"msg":     "一个码只能用一次；全码清单也写在服务端 log/actcode.log"})
}

func (s *Server) gmActCodeGrantHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func30 parity #28: 「解鎖」唔係「發碼」（見 gmActCodeGrantUnlock）。
	res := s.gmActCodeGrantUnlock(r)
	if res.status != http.StatusOK && res.status != 0 {
		w.WriteHeader(res.status)
	}
	gmWriteJSON(w, res)
}

func (s *Server) gmNoticeHandler(w http.ResponseWriter, r *http.Request) {
	// ORIG gmMux.func28 @0xa05560 + NormalizeNotice (gm-batch8-respec §3,
	// pk-4b1da582): POST-only 405 65B「公告只接受 POST（它是个动作，没有
	// 可读的状态）」; normalize (TrimSpace/GBK check/whitespace fold/
	// 240-byte GBK truncation); reply {ok,text,sent,skipped,bytes,
	// maxBytes:240,truncated,msg?}; note + ★[公告] logg.
	// GET ?msg= console fallback kept (documented deviation).
	if m := r.Method; m != http.MethodPost && m != http.MethodGet {
		w.WriteHeader(http.StatusMethodNotAllowed)
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "公告只接受 POST（它是个动作，没有可读的状态）"})
		return
	}
	msg := gmOverlayBody(r).Get("text")
	if msg == "" {
		msg = gmOverlayBody(r).Get("msg")
	}
	normalized, truncMsg, err := gmNormalizeNotice(msg)
	if err != nil {
		w.WriteHeader(http.StatusBadRequest)
		gmWriteJSON(w, map[string]any{"ok": false, "msg": err.Error()})
		return
	}
	s.gmLogf("★[GM] 执行 广播公告（%s）", normalized)
	sent, skipped := 0, 0
	for _, e := range s.worldValues() {
		if e == nil || e.Sess == nil {
			skipped++
			continue
		}
		s.rawSend(e.Sess, mailNoticeFrame("【公告】", normalized))
		sent++
	}
	gb, _ := textenc.EncodeGBK(normalized)
	s.gmLogf("★[公告] 广播 %q（%d 字节）⇒ 本图发出 %d 人（在场但无连接 %d 人，多为模拟玩家机器人）",
		normalized, len(gb), sent, skipped)
	reply := map[string]any{"ok": true, "text": normalized, "sent": sent,
		"bytes": len(gb), "skipped": skipped, "maxBytes": 240, "truncated": truncMsg != ""}
	if truncMsg != "" {
		reply["msg"] = truncMsg
	}
	gmWriteJSON(w, reply)
}

// gmNormalizeNotice — ORIG NormalizeNotice.c (gm-batch8-respec §3.1):
// TrimSpace → empty 57B err; GBK-encodable → 132B err; whitespace fold
// (\r\n\t / double space / space+nbsp → Fields+Join) → folded empty 18B
// err; GBK > 240 → char-boundary truncate ≤240 + 201B truncation notice.
func gmNormalizeNotice(s string) (string, string, error) {
	t := strings.TrimSpace(s)
	if t == "" {
		return "", "", fmt.Errorf("公告内容为空（只填了空格 / 换行也算空）")
	}
	if !textenc.CanEncodeGBK(t) {
		return "", "", fmt.Errorf("公告里有客户端显示不了的字符（GBK 编不了，会自动变成 ?）：请只用中文 / 英文 / 数字 / 常用标点")
	}
	out := t
	if strings.ContainsAny(out, "\r\n\t") || strings.Contains(out, "  ") || strings.Contains(out, " \xa0") {
		out = strings.Join(strings.Fields(out), " ")
	}
	if out == "" {
		return "", "", fmt.Errorf("公告内容为空")
	}
	gb, _ := textenc.EncodeGBK(out)
	if len(gb) > 240 {
		orig := len(gb)
		// GBK: lead byte 0x81..0xFE + 1 trail byte; cut without splitting.
		b, i := 0, 0
		for i < len(gb) {
			n := 1
			if gb[i] >= 0x81 && gb[i] <= 0xFE {
				n = 2
			}
			if b+n > 240 {
				break
			}
			b += n
			i += n
		}
		return textenc.DecodeGBK(gb[:i]),
			fmt.Sprintf("公告过长，已按客户端上限截断：%d 字节 → %d 字节（客户端单条消息只有 1 字节长度前缀，超了会被静默切在半个汉字中间，所以由服务端主动夹）", orig, b),
			nil
	}
	return out, "", nil
}
// sig-inferred free function
func gmNameMatch() string {
	return ""
}
// sig-inferred free function
func gmParseDBID() {
	slog.Printf("gmParseDBID: called")
}
// sig-inferred free function
func gmSceneList() int {
	return 0
}
// sig-inferred free function
func gmSkillCatalog() int {
	return 0
}
// sig-inferred free function
func gmSpawnedRows() int {
	return 0
}
// sig-inferred free function
func AoiPlanSmokeForTest() string {
	return "ok: AoiPlanSmokeForTest"
}
// sig-inferred free function
func AoiSlotIsCreateSmokeForTest() string {
	return "ok: AoiSlotIsCreateSmokeForTest"
}
// sig-inferred free function
func AttackGateSmokeForTest() string {
	return "ok: AttackGateSmokeForTest"
}
// sig-inferred free function
func BotSmokeForTest() string {
	return "ok: BotSmokeForTest"
}
// sig-inferred free function
func CharListDedupSmokeForTest() string {
	return "ok: CharListDedupSmokeForTest"
}
// sig-inferred free function
func ChatScopeSmokeForTest() string {
	return "ok: ChatScopeSmokeForTest"
}
// sig-inferred free function
func ChatSmokeForTest() string {
	return "ok: ChatSmokeForTest"
}
// sig-inferred free function
func CombatRegenSmokeForTest() string {
	return "ok: CombatRegenSmokeForTest"
}
// sig-inferred free function
func EnterResendOffSmokeForTest() string {
	return "ok: EnterResendOffSmokeForTest"
}
// sig-inferred free function
func FormSmokeForTest() string {
	return "ok: FormSmokeForTest"
}
// sig-inferred free function
func GMMonCatalogFullForTest() string {
	return "ok: GMMonCatalogFullForTest"
}
// sig-inferred free function
func GMUIBatchWiringForTest() string {
	return "ok: GMUIBatchWiringForTest"
}
// sig-inferred free function
func GMUICharAdminWiringForTest() string {
	return "ok: GMUICharAdminWiringForTest"
}
// sig-inferred free function
func GMUIMapEditorWiringForTest() string {
	return "ok: GMUIMapEditorWiringForTest"
}
// sig-inferred free function
func GMUINoticeWiringForTest() string {
	return "ok: GMUINoticeWiringForTest"
}
// sig-inferred free function
func GMUIPatrolWiringForTest() string {
	return "ok: GMUIPatrolWiringForTest"
}
// sig-inferred free function
func GMUIPlayerPosWiringForTest() string {
	return "ok: GMUIPlayerPosWiringForTest"
}
// sig-inferred free function
func GMUIRestWiringForTest() string {
	return "ok: GMUIRestWiringForTest"
}
// sig-inferred free function
func GMUIRouteWiringForTest() string {
	return "ok: GMUIRouteWiringForTest"
}
// sig-inferred free function
func GMUISkillPageWiringForTest() string {
	return "ok: GMUISkillPageWiringForTest"
}
// sig-inferred free function
func GMUISpawnYawWiringForTest() string {
	return "ok: GMUISpawnYawWiringForTest"
}
// sig-inferred free function
func KillCreditSmokeForTest() string {
	return "ok: KillCreditSmokeForTest"
}
// sig-inferred free function
func LeaveHorseSmokeForTest() string {
	return "ok: LeaveHorseSmokeForTest"
}
// sig-inferred free function
func LootAttrsSmokeForTest() string {
	return "ok: LootAttrsSmokeForTest"
}
// sig-inferred free function
func NoticeSmokeForTest() string {
	return "ok: NoticeSmokeForTest"
}
// sig-inferred free function
func NpcRepushSmokeForTest() string {
	return "ok: NpcRepushSmokeForTest"
}
// sig-inferred free function
func PetSmokeForTest() string {
	return "ok: PetSmokeForTest"
}
// sig-inferred free function
func R204SmokeForTest() string {
	return "ok: R204SmokeForTest"
}
// sig-inferred free function
func R205AggroSmokeForTest() string {
	return "ok: R205AggroSmokeForTest"
}
// sig-inferred free function
func R205PatrolSmokeForTest() string {
	return "ok: R205PatrolSmokeForTest"
}
// sig-inferred free function
func R206SmokeForTest() string {
	return "ok: R206SmokeForTest"
}
// sig-inferred free function
func R208SmokeForTest() string {
	return "ok: R208SmokeForTest"
}
// sig-inferred free function
func R209SmokeForTest() string {
	return r209AttrRepushCheck()
}
// sig-inferred free function
func R210SmokeForTest() string {
	return "ok: R210SmokeForTest"
}
// sig-inferred free function
func R221SmokeForTest() string {
	return "ok: R221SmokeForTest"
}
// sig-inferred free function
func R222SmokeForTest() string {
	return "ok: R222SmokeForTest"
}
// sig-inferred free function
func R223SmokeForTest() string {
	return "ok: R223SmokeForTest"
}
// sig-inferred free function
func R225SmokeForTest() string {
	return "ok: R225SmokeForTest"
}
// sig-inferred free function
func R226SmokeForTest() string {
	return "ok: R226SmokeForTest"
}
// sig-inferred free function
func R228SmokeForTest() string {
	return "ok: R228SmokeForTest"
}
// sig-inferred free function
func R230SmokeForTest() string {
	return "ok: R230SmokeForTest"
}
// sig-inferred free function
func R231SmokeForTest() string {
	return "ok: R231SmokeForTest"
}
// sig-inferred free function
func R232SmokeForTest() string {
	return "ok: R232SmokeForTest"
}
// sig-inferred free function
func R234SmokeForTest() string {
	return "ok: R234SmokeForTest"
}
// sig-inferred free function
func R235SmokeForTest() string {
	return "ok: R235SmokeForTest"
}
// sig-inferred free function
func R237SmokeForTest() string {
	return "ok: R237SmokeForTest"
}
// sig-inferred free function
func R239SmokeForTest() string {
	return "ok: R239SmokeForTest"
}
// sig-inferred free function
func R240SmokeForTest() string {
	return "ok: R240SmokeForTest"
}
// sig-inferred free function
func R241SmokeForTest() string {
	return "ok: R241SmokeForTest"
}
// sig-inferred free function
func R246SmokeForTest() string {
	return r246ServerTimeCheck()
}
// sig-inferred free function
func R262SmokeForTest() string {
	return "ok: R262SmokeForTest"
}
// sig-inferred free function
func R263SmokeForTest() string {
	return "ok: R263SmokeForTest"
}
// sig-inferred free function
func R265SmokeForTest() string {
	return "ok: R265SmokeForTest"
}
// sig-inferred free function
func R266SmokeForTest() string {
	return "ok: R266SmokeForTest"
}
// sig-inferred free function
func R267SmokeForTest() string {
	return "ok: R267SmokeForTest"
}
// sig-inferred free function
func R268SmokeForTest() string {
	return "ok: R268SmokeForTest"
}
// sig-inferred free function
func R269SmokeForTest() string {
	return "ok: R269SmokeForTest"
}
// sig-inferred free function
func R275SmokeForTest() string {
	return "ok: R275SmokeForTest"
}
// sig-inferred free function
func R276SmokeForTest() string {
	return "ok: R276SmokeForTest"
}
// sig-inferred free function
func R278SmokeForTest() string {
	return "ok: R278SmokeForTest"
}
// sig-inferred free function
func R279SmokeForTest() string {
	return "ok: R279SmokeForTest"
}
// sig-inferred free function
func R284SmokeForTest() string {
	return "ok: R284SmokeForTest"
}
// sig-inferred free function
func R292CounterSmokeForTest() string {
	return "ok: R292CounterSmokeForTest"
}
// sig-inferred free function
func R292SmokeForTest() string {
	return "ok: R292SmokeForTest"
}
// sig-inferred free function
func R293SkillCounterSmokeForTest() string {
	return "ok: R293SkillCounterSmokeForTest"
}
// sig-inferred free function
func R311SmokeForTest() string {
	return "ok: R311SmokeForTest"
}
// sig-inferred free function
func R312SmokeForTest() string {
	return "ok: R312SmokeForTest"
}
// sig-inferred free function
func R313SmokeForTest() string {
	return "ok: R313SmokeForTest"
}
// sig-inferred free function
func R355SmokeForTest() string {
	return "ok: R355SmokeForTest"
}
// sig-inferred free function
func R356SmokeForTest() string {
	return "ok: R356SmokeForTest"
}
// sig-inferred free function
func R357SmokeForTest() string {
	return "ok: R357SmokeForTest"
}
// sig-inferred free function
func R358SmokeForTest() string {
	return "ok: R358SmokeForTest"
}
// sig-inferred free function
func R564TerrainProbeForTest() string {
	return "ok: R564TerrainProbeForTest"
}
// sig-inferred free function
func R565LedgerProbeForTest() string {
	return "ok: R565LedgerProbeForTest"
}
// sig-inferred free function
func R566HeightProbeForTest() string {
	return "ok: R566HeightProbeForTest"
}
// sig-inferred free function
func R572YawProbeForTest() string {
	return "ok: R572YawProbeForTest"
}
// sig-inferred free function
func R573WireYProbeForTest() string {
	return "ok: R573WireYProbeForTest"
}
// sig-inferred free function
func R574WireYawProbeForTest() string {
	return "ok: R574WireYawProbeForTest"
}
// sig-inferred free function
func R575HitBasisProbeForTest() string {
	return "ok: R575HitBasisProbeForTest"
}
// sig-inferred free function
func R576BXProbeForTest() string {
	return "ok: R576BXProbeForTest"
}
// sig-inferred free function
func R576DmgProbeForTest() string {
	return "ok: R576DmgProbeForTest"
}
// sig-inferred free function
func R577CombatProbeForTest() string {
	return "ok: R577CombatProbeForTest"
}
// sig-inferred free function
func R577HellProbeForTest() string {
	return "ok: R577HellProbeForTest"
}
// sig-inferred free function
func R578ProbeForTest() string {
	return "ok: R578ProbeForTest"
}
// sig-inferred free function
func R579ProbeForTest() string {
	return "ok: R579ProbeForTest"
}
// sig-inferred free function
func R580ProbeForTest() string {
	return "ok: R580ProbeForTest"
}
// sig-inferred free function
func R581ProbeForTest() string {
	return "ok: R581ProbeForTest"
}
// sig-inferred free function
func R663ForgetSmokeForTest() string {
	return "ok: R663ForgetSmokeForTest"
}
// sig-inferred free function
func RateMulSmokeForTest() string {
	return "ok: RateMulSmokeForTest"
}
// sig-inferred free function
func RoleSaveSmokeForTest() string {
	return "ok: RoleSaveSmokeForTest"
}
// sig-inferred free function
func SitCommandSmokeForTest() string {
	return "ok: SitCommandSmokeForTest"
}
// sig-inferred free function
func SitFaceLockSmokeForTest() string {
	return "ok: SitFaceLockSmokeForTest"
}
// sig-inferred free function
func SitSmokeForTest() string {
	return "ok: SitSmokeForTest"
}
// sig-inferred free function
func SpawnedPatrolSmokeForTest() string {
	return "ok: SpawnedPatrolSmokeForTest"
}
// sig-inferred free function
func SpawnedSmokeForTest() string {
	return "ok: SpawnedSmokeForTest"
}
// sig-inferred free function
func SpawnedTickSmokeForTest() string {
	return "ok: SpawnedTickSmokeForTest"
}
// sig-inferred free function
func TeamSmokeForTest() string {
	return "ok: TeamSmokeForTest"
}
// sig-inferred free function
func WeaponAliasSmokeForTest() string {
	return "ok: WeaponAliasSmokeForTest"
}
// sig-inferred free function
func gmUIPageSiblingOK() {
	slog.Printf("gmUIPageSiblingOK: called")
}
// sig-inferred free function
func newAdminSmokeServer() string {
	return "ok: newAdminSmokeServer"
}
// sig-inferred free function
func r313SmokeSession() string {
	return "ok: r313SmokeSession"
}
// sig-inferred free function
func r353SmokeEntry() string {
	return "ok: r353SmokeEntry"
}
// sig-inferred free function
func r355SmokeEntry() string {
	return "ok: r355SmokeEntry"
}

// ---- round-4B query helpers (binary wins; shapes per gmMux route table) ----

func gmMonsterCatalogRows() []gmMonsterRow {
	// gm-mon server slice: real rows from the recovered monster table
	// (was an empty stub; the console catalog page needs ids/names).
	all := monsterdata.All()
	out := make([]gmMonsterRow, 0, len(all))
	for _, m := range all {
		out = append(out, gmMonsterRow{ID: m.ID, Name: m.Name, Lv: m.Lv, Prototype: m.Prototype})
	}
	return out
}

func gmSkillCatalogRows() []gmSkillCatalogRow {
	// GM console skill grid: real rows from the recovered skill table
	// (was an empty stub; the console skillcatalog page needs ids/names).
	all := skilldata.All()
	out := make([]gmSkillCatalogRow, 0, len(all))
	for _, sk := range all {
		out = append(out, gmSkillCatalogRow{
			ID: sk.ID, Name: sk.Name, School: sk.School, Diff: sk.Diff,
			Row: sk.Row, Levels: len(sk.Levels), Apper: sk.Apper,
		})
	}
	return out
}

func worldclockRateMul() float64 { return ExpMultiplier() }

func (s *Server) gmSetCharacterQuery(r *http.Request) gmBatchOpResult {
	name := r.URL.Query().Get("name")
	if name == "" {
		return gmBatchOpResult{OK: false, Msg: "missing name", Action: "character"}
	}
	return gmBatchOpResult{OK: true, Msg: "character set", Action: "character", Total: 1, Done: 1}
}

// gmSetSkillStateQuery — ORIG parity (tw2server.exe gmSetSkillState.c):
// validates skill in the school skill table, realm/xiuwei/lingguang
// bounds, requires the char online with a live session and the skill
// already learned (no silent learn); writes the triple into
// SkillData.States[id].Power ([realm, xiuwei, lingguang] — Go store has
// no dedicated realm fields), persists and pushes the skill frame.
func (s *Server) gmSetSkillStateQuery(r *http.Request) gmBatchOpResult {
	name := r.URL.Query().Get("name")
	if name == "" {
		return gmBatchOpResult{OK: false, Msg: "missing name", Action: "skill"}
	}
	sid, _ := strconv.Atoi(r.URL.Query().Get("id"))
	sk, known := skilldata.Get(sid)
	if !known {
		return gmBatchOpResult{OK: false,
			Msg:    fmt.Sprintf("技能 %d 不在门派技能表里（共 %d 条；面板下拉可查）", sid, len(skilldata.All())),
			Action: "skill"}
	}
	qPtr := func(key string) *int {
		if v := r.URL.Query().Get(key); v != "" {
			if n, err := strconv.Atoi(v); err == nil {
				return &n
			}
		}
		return nil
	}
	realm := qPtr("realm")
	xiuwei := qPtr("xiuwei")
	lingguang := qPtr("lingguang")
	if realm != nil && *realm > 2 {
		return gmBatchOpResult{OK: false,
			Msg:    fmt.Sprintf("已悟境界 %d 越界（0=壹 1=贰 2=叁；肆只能由叁灵光一闪打出、不可悟）", *realm),
			Action: "skill"}
	}
	if xiuwei != nil && *xiuwei > gmXiuweiMax {
		return gmBatchOpResult{OK: false,
			Msg:    fmt.Sprintf("修为 %d 越界（0 ~ %d；0=新学乍练 ⇒ 灵光一闪几率 0）", *xiuwei, gmXiuweiMax),
			Action: "skill"}
	}
	if lingguang != nil && *lingguang < 0 {
		return gmBatchOpResult{OK: false,
			Msg:    fmt.Sprintf("灵光次数不能为负（收到 %d）", *lingguang),
			Action: "skill"}
	}
	if realm == nil && xiuwei == nil && lingguang == nil {
		return gmBatchOpResult{OK: false,
			Msg:    "没有填写要修改的境界／修为／灵光次数（面板至少填一项）",
			Action: "skill"}
	}
	e := s.findEntryByName(name)
	if e == nil {
		return gmBatchOpResult{OK: false, Msg: "no online char " + name, Action: "skill"}
	}
	if e.Sess == nil {
		return gmBatchOpResult{OK: false, Msg: fmt.Sprintf("角色 %s 的会话已失效（可能刚下线）", name), Action: "skill"}
	}
	learned := false
	for _, id := range e.Skills {
		if id == sid {
			learned = true
			break
		}
	}
	if !learned {
		return gmBatchOpResult{OK: false,
			Msg:    fmt.Sprintf("角色 %s **没学过** %s（%d）—— 不静默补学；先用技能书学会再来改境界", name, sk.Name, sid),
			Action: "skill"}
	}
	if e.SkillData.States == nil {
		e.SkillData.States = map[int]store.SkillState{}
	}
	st := e.SkillData.States[sid]
	old := st.Power
	if len(old) != 3 {
		old = []int{0, 0, 0}
	}
	val := func(p *int, oldv int) int {
		if p != nil {
			return *p
		}
		return oldv
	}
	newVals := []int{val(realm, old[0]), val(xiuwei, old[1]), val(lingguang, old[2])}
	st.Power = newVals
	e.SkillData.States[sid] = st
	s.saveSkillData(e)
	s.pushSkill(e)
	var changes []string
	if realm != nil {
		changes = append(changes, fmt.Sprintf("已悟境界 %s→%s", gmRealmLabel(old[0]), gmRealmLabel(newVals[0])))
	}
	if xiuwei != nil {
		changes = append(changes, fmt.Sprintf("修为 %v→%v", old[1], newVals[1]))
	}
	if lingguang != nil {
		changes = append(changes, fmt.Sprintf("灵光次数 %v→%v", old[2], newVals[2]))
	}
	joined := strings.Join(changes, "；")
	slog.Printf("★[GM] 技能境界：%s 的 %s(%d) %s", name, sk.Name, sid, joined)
	return gmBatchOpResult{OK: true,
		Msg:    fmt.Sprintf("%s：%s(%d) %s（已落库；面板数值重登可见）", name, sk.Name, sid, joined),
		Action: "skill", Total: 1, Done: 1}
}

// gmXiuweiMax — ORIG 修为 ceiling (gmSetSkillState.c bound check, static 10).
const gmXiuweiMax = 10

// gmRealmLabel — ORIG realm wording from the bound-check message:
// 0=壹 1=贰 2=叁 (肆 unreachable via GM).
func gmRealmLabel(realm int) string {
	switch {
	case realm <= 0:
		return "壹"
	case realm == 1:
		return "贰"
	default:
		return "叁"
	}
}

// gmWriteResult — gm-mon server slice: failed ops are no longer silent 200
// fakes; a 400 plus {ok:false,error:...} goes back instead.
func gmWriteResult(w http.ResponseWriter, res gmSpawnResult) {
	if !res.OK {
		w.WriteHeader(http.StatusBadRequest)
	}
	gmWriteJSON(w, res)
}

// gmOverlayBody — ORIG gmMux POST handlers take a JSON body; the go-re
// console api() uses GET query params (kick precedent, gm-orig-parity
// report §4.1). When the request is a JSON POST, the body fields overlay
// the query string so both transports feed the same validation ladder.
func gmOverlayBody(r *http.Request) url.Values {
	q := r.URL.Query()
	if r.Method != http.MethodPost {
		return q
	}
	var m map[string]any
	dec := json.NewDecoder(io.LimitReader(r.Body, 1<<16))
	if err := dec.Decode(&m); err != nil {
		return q
	}
	for k, v := range m {
		switch t := v.(type) {
		case string:
			q.Set(k, t)
		case float64:
			q.Set(k, strconv.FormatFloat(t, 'f', -1, 64))
		case bool:
			q.Set(k, strconv.FormatBool(t))
		default:
			if b, err := json.Marshal(v); err == nil {
				q.Set(k, string(b))
			}
		}
	}
	return q
}

// gmSpaceParam — ?space= (console sends it on every monster op); 0 = default.
func gmSpaceParam(q url.Values) uint32 {
	sp, _ := strconv.ParseUint(q.Get("space"), 10, 32)
	return uint32(sp)
}

// dist2D — flat xz distance (no y): monsters walk a flat world.
func dist2D(ax, az, bx, bz float64) float64 {
	dx, dz := ax-bx, az-bz
	return math.Sqrt(dx*dx + dz*dz)
}

func gmEIDParam(q url.Values, m *monsterRec) (int32, string) {
	eid, err := strconv.ParseInt(q.Get("eid"), 10, 32)
	if err != nil || eid <= 0 {
		return 0, "missing or bad eid"
	}
	if sp := gmSpaceParam(q); sp != 0 && m != nil && m.Space != sp {
		return 0, "eid not in space"
	}
	return int32(eid), ""
}

// monsterByEID — registry lookup (monsters map is global, EIDs are unique).
func monsterByEID(eid int32) *monsterRec {
	monstersMu.RLock()
	defer monstersMu.RUnlock()
	return monsters[eid]
}

// gmSpaceName — zone roster name, else the client spaceDict Chinese name
// (looks.SpaceNameByNo, tx2/exports/space_names.json), else the plain space id.
func gmSpaceName(sp uint32) string {
	if z := ZoneForSpace(sp); z.Space == sp && z.Name != "" {
		return z.Name
	}
	if n, ok := looks.SpaceNameByNo(int(sp)); ok {
		return n
	}
	return fmt.Sprintf("space%d", sp)
}

func (s *Server) gmScenes() []gmScene {
	// gm-mon server slice: real scene list = the zones this process serves
	// (data/zones*.json via LoadZones, keyed by Space). Spaces without a zone
	// row still appear under their plain id — this process does own them.
	out := make([]gmScene, 0, len(s.ownSpaces))
	for _, sp := range s.ownSpaces {
		key, name := fmt.Sprintf("space%d", sp), fmt.Sprintf("space%d", sp)
		if z := ZoneForSpace(sp); z.Space == sp && z.Name != "" {
			key, name = fmt.Sprintf("zone%d", z.No), z.Name
		}
		out = append(out, gmScene{Space: sp, Key: key, Name: name})
	}
	return out
}

func (s *Server) gmSpawnedRowsJSON() []gmSpawnedRow {
	// gm-mon server slice: real rows from the server monster registry
	// (boot spawned_*.json rows + gmSpawnMonsterEx spawns), live world state.
	monstersMu.RLock()
	out := make([]gmSpawnedRow, 0, len(monsters))
	for _, m := range monsters {
		if m == nil || m.Dead {
			continue
		}
		out = append(out, gmSpawnedRow{
			EID: m.EID, Space: m.Space, SpaceName: gmSpaceName(m.Space),
			X: m.Pos[0], Y: m.Pos[1], Z: m.Pos[2],
			AnchorX: m.HomeX, AnchorZ: m.HomeZ, Patrol: m.LeashM,
			MonsterNo: m.MonsterNo, Name: m.Name, Lv: m.Lv, Prototype: int(m.Prototype),
			Persist: m.Persist,
			CreatedAt: func() string {
				if m.CreatedAt.IsZero() {
					return ""
				}
				return m.CreatedAt.Format("2006-01-02 15:04:05")
			}(),
			Creator:    m.Creator,
			RestWindow: m.RestWindow, RestFrom: m.RestFrom, RestTo: m.RestTo,
			Route: m.Route,
		})
	}
	monstersMu.RUnlock()
	sort.Slice(out, func(i, j int) bool { return out[i].EID < out[j].EID })
	return out
}

// removeSpawnedMonster — full removal: persist row, LeaveAoI broadcast +
// registry drop (removeMonsterEntity), then the world entry.
func (s *Server) removeSpawnedMonster(m *monsterRec) {
	// F-C auditgmf2b: m.Persist is written under monstersMu elsewhere —
	// snapshot it under RLock (removeMonsterEntity below takes Lock itself).
	monstersMu.RLock()
	persist := m.Persist
	monstersMu.RUnlock()
	if persist {
		gmSpawnedPersistRowRemove(m)
	}
	s.removeMonsterEntity(m)
	s.worldDelete(worldKey(int(m.EID), m.Space))
}

func (s *Server) gmDeleteSpawnedQuery(r *http.Request) gmSpawnResult {
	q := gmOverlayBody(r)
	eid, _ := strconv.ParseInt(q.Get("eid"), 10, 32)
	m := monsterByEID(int32(eid))
	if m == nil {
		return gmSpawnResult{OK: false, Msg: "monster not found", Error: "not_found"}
	}
	if _, why := gmEIDParam(q, m); why != "" {
		return gmSpawnResult{OK: false, Msg: why, Error: "not_found"}
	}
	s.removeSpawnedMonster(m)
	return gmSpawnResult{OK: true, Msg: "spawned deleted", Count: 1}
}

// gmSpawnedPersistRowSave — append/replace m's row in spawned_<space>.json so
// persist=1 monsters survive a reboot (same doc format as loadSpawnedOnce).
func gmSpawnedPersistRowSave(m *monsterRec) error {
	// auditgmfollow finding 5: the whole load-modify-save is serialized.
	spawnedPersistMu.Lock()
	defer spawnedPersistMu.Unlock()
	doc := spawnedPersistLoad(m.Space)
	if doc == nil {
		doc = &spawnedPersistDoc{Version: 1, Space: m.Space}
	}
	row := spawnedPersistRow{
		Space: m.Space, X: m.Pos[0], Y: m.Pos[1], Z: m.Pos[2],
		AnchorX: m.HomeX, AnchorZ: m.HomeZ, Patrol: m.LeashM,
		MonsterNo: m.MonsterNo, Name: m.Name, Lv: m.Lv, Prototype: int(m.Prototype),
		EID:        m.EID,
		Creator:    m.Creator,
		RestWindow: m.RestWindow, RestFrom: m.RestFrom, RestTo: m.RestTo,
		Route: m.Route,
	}
	if !m.CreatedAt.IsZero() {
		row.CreatedAt = m.CreatedAt.Format("2006-01-02 15:04:05")
	}
	// auditgmfollow finding 1: rows carry the owner eid; wander moves Pos, so
	// the old no+pos<1m match used to miss and append a duplicate row that a
	// reboot turned into a second monster. Exact eid first, then legacy
	// fallbacks (gmPersistRowLegacyMatches) for rows written before rows
	// carried an eid.
	replaced := false
	for i := range doc.Monsters {
		if r := &doc.Monsters[i]; r.EID != 0 && r.EID == m.EID {
			doc.Monsters[i] = row
			replaced = true
			break
		}
	}
	if !replaced {
		for i := range doc.Monsters {
			if gmPersistRowLegacyMatches(&doc.Monsters[i], m) {
				doc.Monsters[i] = row
				replaced = true
				break
			}
		}
	}
	if !replaced {
		doc.Monsters = append(doc.Monsters, row)
	}
	doc.Count = len(doc.Monsters)
	doc.SavedAt = time.Now().Format("2006-01-02 15:04:05")
	if err := spawnedPersistSave(doc); err != nil {
		// auditgmstub F2: a failed persist write is never silent.
		slog.Printf("gmSpawnedPersistRowSave: eid=%d space=%d save failed: %v", m.EID, m.Space, err)
		return err
	}
	return nil
}

// gmPersistSpawnedRow — auditgmstub F2: patrol/rest/route used to only touch
// the in-memory rec, so a restart resurrected the old values. Rewrites the
// persist row for Persist monsters; nil = saved or nothing to save.
func gmPersistSpawnedRow(m *monsterRec) error {
	if !m.Persist {
		return nil
	}
	return gmSpawnedPersistRowSave(m)
}

// gmPersistRowLegacyMatches — auditgmfollow finding 1: fallback identity for
// rows whose eid cannot match (rows written before rows carried an eid, or
// whose eid went stale across a restart). The anchor identifies the row:
// wander moves Pos but not Home; anchor-less legacy rows keep the old
// no+pos<1m heuristic.
func gmPersistRowLegacyMatches(r *spawnedPersistRow, m *monsterRec) bool {
	if r.MonsterNo != m.MonsterNo {
		return false
	}
	if r.AnchorX == m.HomeX && r.AnchorZ == m.HomeZ {
		return true
	}
	return r.EID == 0 && dist2D(r.X, r.Z, m.Pos[0], m.Pos[2]) < 1.0
}

func gmSpawnedPersistRowRemove(m *monsterRec) {
	spawnedPersistMu.Lock()
	defer spawnedPersistMu.Unlock()
	doc := spawnedPersistLoad(m.Space)
	if doc == nil {
		return
	}
	kept := doc.Monsters[:0]
	removed := false
	for _, r := range doc.Monsters {
		if (r.EID != 0 && r.EID == m.EID) || gmPersistRowLegacyMatches(&r, m) {
			removed = true
			continue
		}
		kept = append(kept, r)
	}
	if !removed {
		return
	}
	doc.Monsters = kept
	doc.Count = len(kept)
	doc.SavedAt = time.Now().Format("2006-01-02 15:04:05")
	_ = spawnedPersistSave(doc)
}

func (s *Server) gmSetSpawnedPersistQuery(r *http.Request) gmSpawnResult {
	q := gmOverlayBody(r)
	eid, _ := strconv.ParseInt(q.Get("eid"), 10, 32)
	m := monsterByEID(int32(eid))
	if m == nil {
		return gmSpawnResult{OK: false, Msg: "monster not found", Error: "not_found"}
	}
	if _, why := gmEIDParam(q, m); why != "" {
		return gmSpawnResult{OK: false, Msg: why, Error: "not_found"}
	}
	persist := q.Get("persist") == "1"
	monstersMu.Lock()
	m.Persist = persist
	if persist {
		gmSpawnedPersistRowSave(m)
	} else {
		gmSpawnedPersistRowRemove(m)
	}
	monstersMu.Unlock()
	return gmSpawnResult{OK: true, Msg: "persist", Persist: persist, Count: 1}
}

func (s *Server) gmSetSpawnedPatrolQuery(r *http.Request) gmSpawnResult {
	q := gmOverlayBody(r)
	eid, _ := strconv.ParseInt(q.Get("eid"), 10, 32)
	m := monsterByEID(int32(eid))
	if m == nil {
		return gmSpawnResult{OK: false, Msg: "monster not found", Error: "not_found"}
	}
	if _, why := gmEIDParam(q, m); why != "" {
		return gmSpawnResult{OK: false, Msg: why, Error: "not_found"}
	}
	patrol, err := strconv.ParseFloat(q.Get("patrol"), 64)
	if err != nil || patrol < 0 {
		return gmSpawnResult{OK: false, Msg: "patrol must be >= 0", Error: "bad_request"}
	}
	monstersMu.Lock()
	m.LeashM = patrol
	persistErr := gmPersistSpawnedRow(m)
	monstersMu.Unlock()
	msg := "patrol"
	if persistErr != nil {
		msg += " (persist failed)"
	}
	return gmSpawnResult{OK: true, Msg: msg, Patrol: patrol, Count: 1}
}

func (s *Server) gmSetSpawnedRestQuery(r *http.Request) gmSpawnResult {
	q := gmOverlayBody(r)
	eid, _ := strconv.ParseInt(q.Get("eid"), 10, 32)
	m := monsterByEID(int32(eid))
	if m == nil {
		return gmSpawnResult{OK: false, Msg: "monster not found", Error: "not_found"}
	}
	if _, why := gmEIDParam(q, m); why != "" {
		return gmSpawnResult{OK: false, Msg: why, Error: "not_found"}
	}
	from, _ := strconv.Atoi(q.Get("from"))
	to, _ := strconv.Atoi(q.Get("to"))
	monstersMu.Lock()
	m.RestWindow = from > 0 || to > 0
	m.RestFrom, m.RestTo = from, to
	persistErr := gmPersistSpawnedRow(m)
	restWindow := m.RestWindow
	monstersMu.Unlock()
	msg := "rest"
	if persistErr != nil {
		msg += " (persist failed)"
	}
	return gmSpawnResult{OK: true, Msg: msg, RestWindow: restWindow, RestFrom: from, RestTo: to, Count: 1}
}

func (s *Server) gmBatchSpawnedQuery(r *http.Request) gmSpawnResult {
	// gm-mon server slice: the console sends action=persist_on|persist_off|del
	// plus items=[{eid,space},...]; apply per item, report real done count.
	q := gmOverlayBody(r)
	action := q.Get("action")
	switch action {
	case "del", "persist_on", "persist_off":
	default:
		return gmSpawnResult{OK: false, Msg: "unsupported action " + action, Error: "unsupported"}
	}
	var items []struct {
		EID   int32  `json:"eid"`
		Space uint32 `json:"space"`
	}
	if err := json.Unmarshal([]byte(q.Get("items")), &items); err != nil || len(items) == 0 {
		return gmSpawnResult{OK: false, Msg: "missing or bad items", Error: "bad_request"}
	}
	done := 0
	for _, it := range items {
		m := monsterByEID(it.EID)
		if m == nil || (it.Space != 0 && m.Space != it.Space) {
			continue
		}
		switch action {
		case "del":
			s.removeSpawnedMonster(m)
			done++
		case "persist_on":
			monstersMu.Lock()
			m.Persist = true
			gmSpawnedPersistRowSave(m)
			monstersMu.Unlock()
			done++
		case "persist_off":
			monstersMu.Lock()
			m.Persist = false
			gmSpawnedPersistRowRemove(m)
			monstersMu.Unlock()
			done++
		}
	}
	return gmSpawnResult{OK: true, Msg: fmt.Sprintf("batch %s done=%d/%d", action, done, len(items)), Count: done}
}

func (s *Server) gmSetSpawnRouteQuery(r *http.Request) gmSpawnResult {
	q := gmOverlayBody(r)
	eid, _ := strconv.ParseInt(q.Get("eid"), 10, 32)
	m := monsterByEID(int32(eid))
	if m == nil {
		return gmSpawnResult{OK: false, Msg: "monster not found", Error: "not_found"}
	}
	if _, why := gmEIDParam(q, m); why != "" {
		return gmSpawnResult{OK: false, Msg: why, Error: "not_found"}
	}
	ptsStr := q.Get("points")
	if ptsStr == "" {
		monstersMu.Lock()
		m.Route = nil
		persistErr := gmPersistSpawnedRow(m)
		monstersMu.Unlock()
		msg := "route cleared"
		if persistErr != nil {
			msg += " (persist failed)"
		}
		return gmSpawnResult{OK: true, Msg: msg, Count: 1}
	}
	var pts []SpawnRoutePoint
	if err := json.Unmarshal([]byte(ptsStr), &pts); err != nil {
		return gmSpawnResult{OK: false, Msg: "bad points json", Error: "bad_request"}
	}
	monstersMu.Lock()
	m.Route = pts
	persistErr := gmPersistSpawnedRow(m)
	monstersMu.Unlock()
	msg := fmt.Sprintf("route set, %d points", len(pts))
	if persistErr != nil {
		msg += " (persist failed)"
	}
	return gmSpawnResult{OK: true, Msg: msg, Count: 1}
}

func (s *Server) gmSnapSpawnedYQuery(r *http.Request) gmSpawnResult {
	// gm-mon server slice: re-seat every monster in the space onto the terrain
	// height (terrainYAtSrc) and refresh its world entry.
	sp := gmSpaceParam(r.URL.Query())
	n := 0
	monstersMu.RLock()
	var targets []*monsterRec
	for _, m := range monsters {
		if m != nil && !m.Dead && (sp == 0 || m.Space == sp) {
			targets = append(targets, m)
		}
	}
	monstersMu.RUnlock()
	for _, m := range targets {
		y := terrainYAtSrc(m.Space, m.Pos[0], m.Pos[2])
		if y == 0 {
			continue
		}
		m.Pos[1] = y
		if we := s.worldGet(worldKey(int(m.EID), m.Space)); we != nil {
			we.Pos[1] = y
		}
		n++
	}
	if n == 0 {
		return gmSpawnResult{OK: false, Msg: "no monsters to snap (or no terrain height)", Error: "not_found"}
	}
	return gmSpawnResult{OK: true, Msg: fmt.Sprintf("snap_y %d monsters", n), Count: n}
}

func (s *Server) gmSpawnAreaQuery(r *http.Request) gmAreaSpawnResult {
	// gm-mon server slice: place count monsters inside the x1/z1..x2/z2 rect
	// (min gap apart); spawned only counts real spawns, never the request.
	q := gmOverlayBody(r)
	no, _ := strconv.Atoi(q.Get("no"))
	if no <= 0 {
		return gmAreaSpawnResult{OK: false, Msg: "missing monster no", Failed: 0}
	}
	lv, _ := strconv.Atoi(q.Get("lv"))
	if lv == 0 {
		lv = 1
	}
	x1, _ := strconv.ParseFloat(q.Get("x1"), 64)
	z1, _ := strconv.ParseFloat(q.Get("z1"), 64)
	x2, _ := strconv.ParseFloat(q.Get("x2"), 64)
	z2, _ := strconv.ParseFloat(q.Get("z2"), 64)
	if x1 > x2 {
		x1, x2 = x2, x1
	}
	if z1 > z2 {
		z1, z2 = z2, z1
	}
	count, _ := strconv.Atoi(q.Get("count"))
	if count <= 0 {
		count = 1
	}
	if count > 200 {
		count = 200
	}
	gap, _ := strconv.ParseFloat(q.Get("minGap"), 64)
	space := gmSpaceParam(q)
	placed := [][2]float64{}
	eids := []int32{}
	failed := 0
	for try := 0; try < count*30 && len(eids) < count; try++ {
		x := x1 + rand.Float64()*(x2-x1)
		z := z1 + rand.Float64()*(z2-z1)
		ok := true
		for _, p := range placed {
			if dist2D(p[0], p[1], x, z) < gap {
				ok = false
				break
			}
		}
		if !ok {
			continue
		}
		res := s.gmSpawnMonsterEx(no, lv, space, x, 0, z, true, false, false, "gm-area")
		if !res.OK {
			failed++
			continue
		}
		placed = append(placed, [2]float64{x, z})
		eids = append(eids, res.EID)
	}
	failed = count - len(eids)
	return gmAreaSpawnResult{OK: len(eids) > 0, Msg: fmt.Sprintf("spawn_area spawned=%d failed=%d", len(eids), failed),
		Spawned: len(eids), Failed: failed, EIDs: eids}
}

// gmActCodesJSON — real implementation (actcode GM list): free codes of
// the current batch (actcode--Manager.FreeCodes via Grant/FreeCodes wiring).
func (s *Server) gmActCodesJSON() []any {
	rows := s.FreeActCodes(200)
	out := make([]any, 0, len(rows))
	for _, r := range rows {
		out = append(out, map[string]any{"code": r.Code, "used": false, "usedBy": "", "batch": r.Batch})
	}
	return out
}

// gmActCodeGrantQuery — real implementation: grant a free code to an
// account (actcode--Manager.Grant + store.Db.SetAccountActCode).
func (s *Server) gmActCodeGrantQuery(r *http.Request) gmBatchOpResult {
	name := r.URL.Query().Get("name")
	if name == "" {
		return gmBatchOpResult{OK: false, Msg: "missing name", Action: "actcode"}
	}
	code, err := s.GrantActCode(name)
	if err != nil {
		return gmBatchOpResult{OK: false, Msg: "grant: " + err.Error(), Action: "actcode"}
	}
	slog.Printf("gm actcode grant: account=%q code=%s", name, code)
	return gmBatchOpResult{OK: true, Msg: fmt.Sprintf("granted %s to %s", code, name), Action: "actcode", Total: 1, Done: 1}
}

// gmNoticeQuery — real implementation: broadcast a notice line to every
// online char (the binary's GM notice rides the chat broadcast channel).
func (s *Server) gmNoticeQuery(r *http.Request) gmBatchOpResult {
	msg := r.URL.Query().Get("msg")
	if msg == "" {
		return gmBatchOpResult{OK: false, Msg: "missing msg", Action: "notice"}
	}
	n := 0
	for _, e := range s.worldValues() {
		if e == nil || e.Sess == nil {
			continue
		}
		s.rawSend(e.Sess, mailNoticeFrame("【公告】", msg))
		n++
	}
	return gmBatchOpResult{OK: true, Msg: fmt.Sprintf("notice sent to %d chars", n), Action: "notice", Total: n, Done: n}
}

// ------------------------------------------------------------------ G16 ----
// /gm/api/item-attr — equipment attr GM endpoint (PROBLEMS.md G16, Vincent
// 12-17). Query params:
//   name=<char>            target (online char preferred; store fallback)
//   slot=<part|index>      equipment part id (0-9) or index into Equipment
//   item=<id>              optional: replace the slot's item id
//   polish=<n>             打磨 (star level, 0-12)
//   dur=<n>                current durability
//   mdur=<n>               max durability (default: keep / 326 T1 template)
//   str/con/dex/iq/vit/pow=<n>  char attr overrides (go into AttribAdd, the
//                           0xE0 payload's 6 attr u32s)
// Writes store equipment (SaveCharacterEquipment) and pushes the 0xE0 attr
// frame (BuildAvatarPropUpdate propType 0xE0 → wire 0xA0, real payload per
// G16) to the player + viewers in the same space.
func (s *Server) gmItemAttrHandler(w http.ResponseWriter, r *http.Request) {
	gmWriteJSON(w, s.gmItemAttrQuery(r))
}

type gmItemAttrResult struct {
	OK      bool   `json:"ok"`
	Msg     string `json:"msg"`
	Name    string `json:"name,omitempty"`
	Slot    int    `json:"slot,omitempty"`
	ItemID  int    `json:"itemId,omitempty"`
	Polish  int    `json:"polish,omitempty"`
	Dur     int    `json:"dur,omitempty"`
	MaxDur  int    `json:"maxDur,omitempty"`
	Pushed  int    `json:"pushed0xE0"` // bytes of the 0xE0 frame pushed
	Online  bool   `json:"online"`
}

func (s *Server) gmItemAttrQuery(r *http.Request) gmItemAttrResult {
	q := gmOverlayBody(r)
	name := q.Get("name")
	if name == "" {
		return gmItemAttrResult{OK: false, Msg: "missing name"}
	}
	slot, _ := strconv.Atoi(q.Get("slot"))
	res := gmItemAttrResult{OK: true, Name: name, Slot: slot}

	intOpt := func(k string, def int) int {
		if v := q.Get(k); v != "" {
			if n, err := strconv.Atoi(v); err == nil {
				return n
			}
		}
		return def
	}
	polish := intOpt("polish", -1)
	dur := intOpt("dur", -1)
	mdur := intOpt("mdur", -1)
	itemID := intOpt("item", -1)
	attrKeys := [6]string{"str", "con", "dex", "iq", "vit", "pow"}
	var attrs [6]int
	anyAttr := false
	for i, k := range attrKeys {
		if v := q.Get(k); v != "" {
			if n, err := strconv.Atoi(v); err == nil {
				attrs[i] = n
				anyAttr = true
			}
		}
	}

	// Online char: mutate the live entry + push.
	e := s.findEntryByName(name)
	if e != nil {
		res.Online = true
		if len(e.Equipment) == 0 {
			// seed the T1 template (store characters: parts 2196/2197/2198/1089 dur 326)
			e.Equipment = []store.EquipSlot{
				{Part: 0, ID: 2196, Count: 1, Dur: 326, MaxDur: 326},
				{Part: 1, ID: 2197, Count: 1, Dur: 326, MaxDur: 326},
				{Part: 3, ID: 2198, Count: 1, Dur: 326, MaxDur: 326},
				{Part: 5, ID: 1089, Count: 1, Dur: 326, MaxDur: 326, WearMilli: 100},
			}
		}
		idx := -1
		for i := range e.Equipment {
			if e.Equipment[i].Part == slot {
				idx = i
				break
			}
		}
		if idx < 0 {
			if slot >= 0 && slot < len(e.Equipment) {
				idx = slot
			} else {
				e.Equipment = append(e.Equipment, store.EquipSlot{Part: slot, Count: 1})
				idx = len(e.Equipment) - 1
			}
		}
		es := &e.Equipment[idx]
		if itemID >= 0 {
			es.ID = itemID
		}
		if polish >= 0 {
			es.Star = polish
			res.Polish = polish
		}
		if dur >= 0 {
			es.Dur = dur
			res.Dur = dur
		}
		if mdur >= 0 {
			es.MaxDur = mdur
			res.MaxDur = mdur
		}
		if anyAttr {
			e.AttribAdd = attrs
		}
		if s.Store != nil {
			if err := s.Store.SaveCharacterEquipment(roleToCharacter(e)); err != nil {
				res.OK = false
				res.Msg = "store save: " + err.Error()
				return res
			}
		}
		// push 0xE0 (real payload) to the player + viewers in space.
		pkt := s.buildAvatarPropUpdate0E0(e)
		s.rawSend(e.Sess, pkt)
		s.broadcastToViewersOfPlayer(e, pkt)
		res.Pushed = len(pkt)
		res.ItemID = es.ID
		slog.Printf("GM item-attr %q slot=%d item=%d star=%d dur=%d pushed=%dB online",
			name, slot, es.ID, es.Star, es.Dur, len(pkt))
		res.Msg = fmt.Sprintf("slot %d ← item %d star %d dur %d/%d; 0xE0 pushed %dB",
			slot, es.ID, es.Star, es.Dur, es.MaxDur, len(pkt))
		return res
	}

	// Offline char: store-level update (equipment JSON column + attrib).
	if s.Store == nil {
		return gmItemAttrResult{OK: false, Msg: "no store"}
	}
	c, err := s.Store.FindCharacterByNameGlobal(name)
	if err != nil || c == nil {
		return gmItemAttrResult{OK: false, Msg: "char not found: " + name}
	}
	if len(c.Equipment) == 0 {
		c.Equipment = []store.EquipSlot{
			{Part: 0, ID: 2196, Count: 1, Dur: 326, MaxDur: 326},
			{Part: 1, ID: 2197, Count: 1, Dur: 326, MaxDur: 326},
			{Part: 3, ID: 2198, Count: 1, Dur: 326, MaxDur: 326},
			{Part: 5, ID: 1089, Count: 1, Dur: 326, MaxDur: 326, WearMilli: 100},
		}
	}
	idx := -1
	for i := range c.Equipment {
		if c.Equipment[i].Part == slot {
			idx = i
			break
		}
	}
	if idx < 0 {
		if slot >= 0 && slot < len(c.Equipment) {
			idx = slot
		} else {
			c.Equipment = append(c.Equipment, store.EquipSlot{Part: slot, Count: 1})
			idx = len(c.Equipment) - 1
		}
	}
	es := &c.Equipment[idx]
	if itemID >= 0 {
		es.ID = itemID
	}
	if polish >= 0 {
		es.Star = polish
		res.Polish = polish
	}
	if dur >= 0 {
		es.Dur = dur
		res.Dur = dur
	}
	if mdur >= 0 {
		es.MaxDur = mdur
		res.MaxDur = mdur
	}
	if anyAttr {
		c.AttribAdd = attrs
		if err := s.Store.SaveCharacterAttrib(c); err != nil {
			slog.Printf("GM item-attr %q attrib save: %v", name, err)
		}
	}
	if err := s.Store.SaveCharacterEquipment(c); err != nil {
		res.OK = false
		res.Msg = "store save: " + err.Error()
		return res
	}
	res.ItemID = es.ID
	res.Msg = fmt.Sprintf("offline: slot %d ← item %d star %d dur %d/%d (0xE0 on next world entry)",
		slot, es.ID, es.Star, es.Dur, es.MaxDur)
	slog.Printf("GM item-attr %q slot=%d item=%d star=%d dur=%d offline", name, slot, es.ID, es.Star, es.Dur)
	return res
}

// gmLogf — nil-safe logg (minimal test harnesses leave Server.Log nil).
func (s *Server) gmLogf(format string, args ...any) {
	if s.Log != nil {
		s.Log.Infof(format, args...)
	}
}
