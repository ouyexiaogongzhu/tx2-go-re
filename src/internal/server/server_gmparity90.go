package server

// server_gmparity90.go — lane #90 gm-parity-remainder: ORIG 行為收尾。
// 每條以 gmMux funcN 反編譯閉包＋ORIG PE 字串（tw2server.exe）＋gm_ui.html
// 客端 JS 為準；未 recover 到嘅 ORIG 常量以註解標注，唔硬 MATCH。

import (
	"math"
	"net/http"
	"path/filepath"
	"strconv"
	"time"

	"tx2/internal/actcode"
	"tx2/internal/config"
	"tx2/internal/guidenpc"
	"tx2/internal/protocol"
)

// ---- #28 actcode/grant：解鎖，唔係發碼（ORIG gmMux.func30）----

// gmActCodeGrantResult — ORIG func30 reply 鍵序 {account, mark=GRANT-ts,
// msg=長文案}（g_cd3be8/g_cd1626/g_cd0d42 PE 實解；無 code 鍵；
// gm-batch8-respec §2.1）＋明確 HTTP status（405/400/503/200）。
type gmActCodeGrantResult struct {
	OK      bool   `json:"ok"`
	Msg     string `json:"msg,omitempty"`
	Account string `json:"account,omitempty"`
	Mark    string `json:"mark,omitempty"`

	status int
}

// gmActCodeGrantUnlock — ORIG func30：POST JSON {account}；normalize 帳號後
// Manager.Bind(account, "GRANT-"+時間戳)＝手動認定該帳號已通過，即刻可以登入
// （PE 字串：note「解锁账号（账号=%q）」、log「★[激活码] GM 手动解锁：账号
// %q ⇒ actCode=%q（自救通道，非发码）」、msg「已认定该账号通过（actCode=…），
// 现在可以正常登录了」）。Bind 失敗係 500 {ok:false, msg:"写库失败："+err}
//（ORIG func30.c:211 = 0x1f4；gm-batch8-respec §2.1）。
func (s *Server) gmActCodeGrantUnlock(r *http.Request) gmActCodeGrantResult {
	if r.Method != http.MethodPost {
		return gmActCodeGrantResult{Msg: "只接受 POST", status: http.StatusMethodNotAllowed}
	}
	account := gmOverlayBody(r).Get("account")
	// ORIG func30.c:120 gmNoteWrite before normalize (raw input):
	// 「★[GM] 执行 解锁账号（账号=%q）」.
	s.gmLogf("★[GM] 执行 解锁账号（账号=%q）", account)
	if actcode.Normalize(account) == "" {
		return gmActCodeGrantResult{Msg: "账号不能为空（填的是账号，不是角色名）", status: http.StatusBadRequest}
	}
	if s.actCode == nil {
		s.InitActCodeGate()
	}
	if s.actCode == nil {
		return gmActCodeGrantResult{Msg: "本进程没接库 ⇒ 无法解锁", status: http.StatusServiceUnavailable}
	}
	// ORIG bindCode = "GRANT-" + time.Now().Format(<layout>)；layout 常量
	// 未由偽碼 recover，取等價 Go 時間戳（碼字面只作辨識用）。
	code := "GRANT-" + time.Now().Format("20060102.150405.000")
	if err := s.actCode.Bind(account, code); err != nil {
		// ORIG func30.c:199/211: Bind err → 0x1f4(500), not 200
		// (gmparity90 舊註解「Bind 失敗係 200」實錯).
		return gmActCodeGrantResult{Msg: "写库失败：" + err.Error(), status: http.StatusInternalServerError}
	}
	s.Log.Infof("★[激活码] GM 手动解锁：账号 %q ⇒ actCode=%q（自救通道，非发码）", account, code)
	// ORIG reply keys: account=帳號, mark=GRANT-ts, msg=長文案.
	return gmActCodeGrantResult{OK: true, Account: account, Mark: code,
		Msg:    "已认定该账号通过（actCode=" + code + "），现在可以正常登录了",
		status: http.StatusOK}
}

// ---- #5 character：真 set（ORIG gmMux.func6 + gmSetCharacter @0xa00560）----

// gmCharSetResult — ORIG 回應 {ok, msg, online}（校驗失敗帶在線名單，空集都帶）。
type gmCharSetResult struct {
	OK     bool     `json:"ok"`
	Msg    string   `json:"msg"`
	Online []string `json:"online"`

	status int
}

// gmSetCharacterOrig — POST JSON {name, level?, cash?, school?}（未填=不改，
// ORIG「不改」字串）。校驗（ORIG PE 字串）：等級 1~100；金幣 ≥0；門派 0-9
// （0=無門派 1-8 正式 9=新手）。真 set：Level→BuildLvPropUpdate+BuildLevelUp
// push（ORIG pushLevelCurve 順序）＋存盤；Cash→BuildCashPropUpdate＋存盤；
// School→存盤＋log（ORIG「★[GM] 改门派：%s %s(%d) → %s(%d)」）。
func (s *Server) gmSetCharacterOrig(r *http.Request) gmCharSetResult {
	if r.Method != http.MethodPost {
		return gmCharSetResult{Msg: "只接受 POST", Online: s.gmOnlineNames(),
			status: http.StatusMethodNotAllowed}
	}
	q := gmOverlayBody(r)
	name := q.Get("name")
	online := s.gmOnlineNames()
	if online == nil {
		online = []string{}
	}
	fail := func(msg string) gmCharSetResult {
		return gmCharSetResult{Msg: msg, Online: online}
	}
	var level, cash, school *int
	if v := q.Get("level"); v != "" {
		n, err := strconv.Atoi(v)
		if err != nil {
			return fail("等级参数非法：" + v)
		}
		level = &n
	}
	if v := q.Get("cash"); v != "" {
		n, err := strconv.Atoi(v)
		if err != nil {
			return fail("金币参数非法：" + v)
		}
		cash = &n
	}
	if v := q.Get("school"); v != "" {
		n, err := strconv.Atoi(v)
		if err != nil {
			return fail("门派参数非法：" + v)
		}
		school = &n
	}
	if level != nil && (*level < 1 || *level > 100) {
		return fail("等级 " + strconv.Itoa(*level) + " 超出范围（1 ~ 100）")
	}
	if cash != nil && *cash < 0 {
		return fail("金币不能为负（收到 " + strconv.Itoa(*cash) + "）")
	}
	if school != nil && (*school < 0 || *school > 9) {
		return fail("门派编号不合法（收到 " + strconv.Itoa(*school) +
			"；0=无门派 1-8 正式门派 9=新手）")
	}
	e := s.findEntryByName(name)
	if e == nil || e.Sess == nil {
		// ORIG not-online 回應 msg 未由偽碼 recover；帶在線名單（ORIG 行為）。
		return fail("目标不在线（" + name + "）")
	}
	done := ""
	if level != nil {
		// ORIG：leveldata.ToLocal + pushLevelCurve（newLv>oldLv guard）→
		// BuildExpPropUpdate/push；go-re 等價：set Level + lv push + 存盤。
		e.Level = *level
		s.rawSend(e.Sess, protocol.BuildLvPropUpdate(uint32(e.EID), uint32(*level), 0, 0))
		s.rawSend(e.Sess, protocol.BuildLevelUp(uint32(e.EID), uint32(*level), 0, 0))
		s.gmSaveCharCol(e, "level", *level)
		done = "等级=" + strconv.Itoa(*level)
	}
	if cash != nil {
		e.Cash = *cash
		s.rawSend(e.Sess, protocol.BuildCashPropUpdate(uint32(*cash), 0, 0, 0))
		s.gmSaveCharCol(e, "cash", *cash)
		done += " 金币=" + strconv.Itoa(*cash)
	}
	if school != nil {
		old := e.School
		e.School = *school
		s.gmSaveCharCol(e, "school", *school)
		s.Log.Infof("★[GM] 改门派：%s %s(%d) → %s(%d)", name,
			config.SchoolNameOf(old), old, config.SchoolNameOf(*school), *school)
		done += " 门派=" + strconv.Itoa(*school)
	}
	if done == "" {
		done = "不改"
	}
	return gmCharSetResult{OK: true, Msg: "已调整 " + done, status: http.StatusOK}
}

// ---- #8 scenes：補 4 鍵（ORIG gmMux.func11）----

// gmScenesOrigReply — ORIG func11 在 scenes 之外帶
// spawnEnabled/radius/maxTotal/maxTotalText；值源＝ORIG config 全域
// g_1981858/g_1981860/g_1981870，env 名由 config--init/applyAoiRadius 閉包
// recover：TW2_MON_SPAWN、TW2_MON_RADIUS（fallback TW2_AOI_RADIUS）、
// TW2_MON_MAX；maxTotal==0 → maxTotalText「不限」。
func gmScenesOrigReply(s *Server) map[string]any {
	radius := config.EnvFloat("TW2_MON_RADIUS", 0)
	if radius == 0 {
		radius = config.EnvFloat("TW2_AOI_RADIUS", 0)
	}
	maxTotal := config.EnvInt("TW2_MON_MAX", 0)
	mtt := "不限"
	if maxTotal > 0 {
		mtt = strconv.Itoa(maxTotal)
	}
	return map[string]any{"ok": true, "scenes": s.gmScenes(),
		"spawnEnabled":  config.EnvNotOff("TW2_MON_SPAWN"),
		"radius":        radius,
		"maxTotal":      maxTotal,
		"maxTotalText":  mtt,
	}
}

// ---- #22 bots：補 10 鍵（ORIG gmMux.func24）----

// gmBotsOrigReply — ORIG func24 鍵集 count/bots/max/schools/enabled/tickMs/
// patrolM/chatMs/engageM/minLevel/maxLevel（count/bots 已有）；env 名由閉包
// recover（TW2_BOT、TW2_BOT_MAX、TW2_BOT_TICK_MS、TW2_BOT_PATROL_M、
// TW2_BOT_CHAT_MS、TW2_BOT_ENGAGE_M），minLevel/maxLevel＝1/100（ORIG
// static @0x100fc98/@0x100fd08）。schools 行（id,name）：ORIG gmBotSchools
// 行集未全 recover，僅 config 6 條；ORIG 頁面空集時回退客端 SCHOOLS 表。
func gmBotsOrigReply(s *Server) map[string]any {
	bots := s.gmBotRows()
	schools := []map[string]any{}
	for id := 1; id <= 6; id++ {
		schools = append(schools, map[string]any{"id": id, "name": config.SchoolNameOf(id - 1)})
	}
	return map[string]any{"ok": true, "count": len(bots), "bots": bots,
		"enabled":  config.EnvNotOff("TW2_BOT"),
		"max":      config.EnvInt("TW2_BOT_MAX", 32),
		"schools":  schools,
		"tickMs":   config.EnvInt("TW2_BOT_TICK_MS", 500),
		"patrolM":  config.EnvFloat("TW2_BOT_PATROL_M", 0),
		"chatMs":   config.EnvInt("TW2_BOT_CHAT_MS", 25000),
		"engageM":  config.EnvFloat("TW2_BOT_ENGAGE_M", 0),
		"minLevel": 1,
		"maxLevel": 100,
	}
}

// ---- #24 bot/clear：scene 過濾（ORIG gmMux.func26）----

// gmBotClearScene — ORIG func26 POST JSON {scene} → gmBotClear(scene,…)：
// scene>0 只清該圖。ORIG note「清理机器人（图 %d…）」完整前綴未 recover。
func (s *Server) gmBotClearScene(scene int) gmBotResult {
	snap := s.botSnapshot()
	cleared := 0
	for _, b := range snap {
		if scene > 0 && b.Space != uint32(scene) {
			continue
		}
		s.botRemove(b)
		cleared++
	}
	msg := "bots"
	if scene > 0 {
		msg = "bots 图 " + strconv.Itoa(scene)
	}
	return gmBotResult{OK: true, Msg: msg, Cleared: cleared, Count: len(snap) - cleared}
}

// ---- #25 ratemul：ORIG 鍵形（ORIG gmMux.func27 + gm_ui.html 客端契約）----

// gmRateMulOrig — GET＝讀取表；POST＝runtime set＋同一鍵形回應；其他 405
// {ok:false,msg:"只接受 GET / POST"}。客端契約（gm_ui.html renderRateMul）：
// clamp 經驗/掉落 0~100，攻擊/血量/閃避/角色攻擊 ≥0.01、上限 100
// （SetAllMultipliers g_100f430=100.0 實錘）；kindNames＝普通/精英/头目。
// defX（出廠預設）＝1.0（reset「恢复出厂默认」語義）；hpApplied/hpRescaled
// ＝0（go-re 無 applyMonHpMulToAll 對應）；saveErr=""（go-re runtime-only）。
func (s *Server) gmRateMulOrig(w http.ResponseWriter, r *http.Request) {
	if m := r.Method; m != http.MethodGet && m != http.MethodPost {
		w.WriteHeader(http.StatusMethodNotAllowed)
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "只接受 GET / POST"})
		return
	}
	st := &gRateMul
	clamped := false
	if r.Method == http.MethodPost {
		q := gmOverlayBody(r)
		st.mu.Lock()
		setOne := func(key string, lo float64) {
			f, err := strconv.ParseFloat(q.Get(key), 64)
			if q.Get(key) == "" || err != nil || math.IsNaN(f) || math.IsInf(f, 0) {
				return
			}
			if f < lo {
				f = lo
				clamped = true
			}
			if f > 100 {
				f = 100
				clamped = true
			}
			switch key {
			case "exp":
				st.exp = f
			case "drop":
				st.drop = f
			case "atk":
				st.atk, st.atkNormal, st.atkElite, st.atkBoss = f, f, f, f
			case "hp":
				st.hp, st.hpNormal, st.hpElite, st.hpBoss = f, f, f, f
			case "dodge":
				st.dodge, st.dodgeNormal, st.dodgeElite, st.dodgeBoss = f, f, f, f
			case "charAtk":
				st.chaAtk = f
			}
		}
		setOne("exp", 0)
		setOne("drop", 0)
		setOne("atk", 0.01)
		setOne("hp", 0.01)
		setOne("dodge", 0.01)
		setOne("charAtk", 0.01)
		st.mu.Unlock()
	}
	st.mu.RLock()
	kinds := func(n, e, b float64) []float64 { return []float64{n, e, b} }
	file := config.EnvStr("TW2_RATE_MUL_XML", "data/rate_mul.xml")
	scenes := s.gmScenes()
	mapsRows := make([]map[string]any, 0, len(scenes))
	for _, sc := range scenes {
		mapsRows = append(mapsRows, map[string]any{"space": sc.Space, "name": sc.Name,
			"live": true, "exp": st.exp, "drop": st.drop,
			"atkKinds":   kinds(st.atkNormal, st.atkElite, st.atkBoss),
			"hpKinds":    kinds(st.hpNormal, st.hpElite, st.hpBoss),
			"dodgeKinds": kinds(st.dodgeNormal, st.dodgeElite, st.dodgeBoss),
			"loaded":     rateMulLoaded()})
	}
	out := map[string]any{"ok": true,
		"exp": st.exp, "drop": st.drop, "atk": st.atk, "hp": st.hp,
		"dodge": st.dodge, "charAtk": st.chaAtk,
		"atkKinds":   kinds(st.atkNormal, st.atkElite, st.atkBoss),
		"hpKinds":    kinds(st.hpNormal, st.hpElite, st.hpBoss),
		"dodgeKinds": kinds(st.dodgeNormal, st.dodgeElite, st.dodgeBoss),
		"kindNames":  []string{"普通", "精英", "头目"},
		"defExp":     1.0, "defDrop": 1.0, "defAtk": 1.0, "defHp": 1.0,
		"defDodge": 1.0, "defCharAtk": 1.0,
		"max":         100.0,
		"file":        file, "fileBase": filepath.Base(file),
		"loaded":      rateMulLoaded(), "loadErr": "",
		"clamped":     clamped, "hpApplied": 0, "hpRescaled": 0, "saveErr": "",
		"consistent":  true,
		"mapsLive":    len(mapsRows), "mapsTotal": len(mapsRows), "maps": mapsRows,
	}
	st.mu.RUnlock()
	gmWriteJSON(w, out)
}

// ---- #30 npc/models：ORIG 鍵形（ORIG 0xb64780 + 客端 m.e / caps）----

// gmNpcModelsOrigReply — ORIG {ok,count,models,caps}；models 行 e=entityType
// （客端 caps 以 family 分組），caps[family]={click}（FamilyCapsOf）。保留
// model/typeNo/modelTable/modelSource/count（go console 讀）。
func gmNpcModelsOrigReply() map[string]any {
	type mrow struct {
		E           string `json:"e,omitempty"`
		Model       int    `json:"model"`
		TypeNo      int    `json:"typeNo"`
		ModelTable  string `json:"modelTable,omitempty"`
		ModelSource string `json:"modelSource,omitempty"`
		Count       int    `json:"count"`
	}
	seen := map[string]*mrow{}
	models := []*mrow{}
	caps := map[string]map[string]any{}
	for _, n := range guidenpc.Catalog() {
		key := n.EntityType + "/" + strconv.Itoa(n.TypeNo) + "/" + strconv.Itoa(n.Model)
		m, ok := seen[key]
		if !ok {
			m = &mrow{E: n.EntityType, Model: n.Model, TypeNo: n.TypeNo,
				ModelTable: n.ModelTable, ModelSource: n.ModelSource}
			seen[key] = m
			models = append(models, m)
		}
		m.Count++
		if _, ok := caps[n.EntityType]; !ok {
			fc := guidenpc.FamilyCapsOf(n.EntityType)
			caps[n.EntityType] = map[string]any{"click": fc.Click, "confirm": fc.Confirm}
		}
	}
	return map[string]any{"ok": true, "count": len(models), "models": models, "caps": caps}
}
