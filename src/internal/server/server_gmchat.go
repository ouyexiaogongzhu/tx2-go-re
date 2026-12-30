// server_gmchat.go — G15: channel-16 in-game GM parser.
//
// Architecture (dial2 tx2_gmcmd.py port, 2026-11-21 verified semantics):
//   uplink ①: IE 0x0C chat body [u32 LE channel][u8 len][GBK text],
//             channel==16 (CHAT_CHANNEL_GM 客服) → whole line is the command
//             body. Any chat channel with "/gm " / "$" / "." prefix also
//             routes here (bot-compat layer, dial2 [G3]②).
//   uplink ②: real client cell.adminOnCell 0x88 ('$' prefix) — same
//             handle_line below (IE 0x88 not yet in the b8 dispatch; the
//             prefix path covers it once wired).
//   identity: sess.Account → whitelist (TW2_GM_ACCOUNTS) → manager group
//             level (TW2_GM_LEVEL, default OM=10). Non-whitelisted =
//             COMMON=255 → every command denied.
//   execute:  level / item / where / heal + INV/EQU/BARREL client GM-panel
//             commands.
//   echo:     chat_to_gm 0x93 (BuildChatToGM) — SAME player only, never
//             broadcast (dial2 [G4]).
//
// Permission groups (client const.o 44470ff7:18-27, tx2_perm.py):
//   GM=1 OM=10 QC=100 ARTIST=110 DESIGNER=120 MARKET=130
//   DEV_CLIENT=140 DEV_SERVER=141 HAZARD=201 COMMON=255
// Per-command minimum (tx2_perm._CMD_MIN_LEVEL):
//   tp/where/heal=GM(1); goto/item/level/kick=OM(10); ban=QC(100).
//   can(): level>=255 → deny; level==141 (DEV_SERVER) → everything.
package server

import (
	"encoding/hex"
	"encoding/json"
	"fmt"
	"os"
	"path/filepath"
	"strconv"
	"strings"
	"sync"
	"time"

	"tx2/internal/config"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

// ---------------------------------------------------------------- groups ----

const (
	gmGroupGM         = 1
	gmGroupOM         = 10
	gmGroupQC         = 100
	gmGroupArtist     = 110
	gmGroupDesigner   = 120
	gmGroupMarket     = 130
	gmGroupDevClient  = 140
	gmGroupDevServer  = 141
	gmGroupHazard     = 201
	gmGroupCommon     = 255
	gmChannelGM       = 16 // CHAT_CHANNEL_GM 客服
	gmItemMaxPerGrant = 99
	gmItemMaxDaily    = 500
)

// gmItemWhitelist mirrors dial2 tx2_gm_item.GM_ITEM_WHITELIST.
var gmItemWhitelist = map[int]bool{
	1001: true, 1002: true, 1101: true, 4001: true, 5001: true, 7007: true,
}

// gmCmdMinLevel mirrors tx2_perm._CMD_MIN_LEVEL (actor level >= threshold).
var gmCmdMinLevel = map[string]int{
	"tp":    gmGroupGM,
	"where": gmGroupGM,
	"heal":  gmGroupGM,
	"goto":  gmGroupOM,
	"item":  gmGroupOM,
	"level": gmGroupOM,
	"kick":  gmGroupOM,
	"ban":   gmGroupQC,
	// Client GM-panel commands (GMClientItem.o 44546e92): staff-only.
	"inv":    gmGroupGM,
	"equ":    gmGroupGM,
	"barrel": gmGroupGM,
	// Task 7 Tier-1 (server_gm3.go): TrinityCore-parity command set.
	"modify":     gmGroupOM,
	"setskill":   gmGroupOM,
	"forget":     gmGroupOM,
	"botdie":     gmGroupOM,
	"dak":        gmGroupOM, // Task 13: six-phase auction commands
	"cooldown":   gmGroupGM,
	"combatstop": gmGroupGM,
	"auras":      gmGroupGM,
	"announce":   gmGroupOM,
	"gmnotify":   gmGroupGM,
	"showarea":   gmGroupGM,
	"lookup":     gmGroupGM,
	"tele":       gmGroupGM,
	"go":         gmGroupGM,
	"summon":     gmGroupOM,
	"appear":     gmGroupOM,
	"acc":        gmGroupQC,
	"crename":    gmGroupQC,
	"cerase":     gmGroupQC,
	"chacct":     gmGroupQC,
}

// gmTier1Commands: head words accepted by gmParse that route to
// gmTier1Chat (server_gm3.go). Keys must match gmCmdMinLevel.
var gmTier1Commands = map[string]bool{
	"modify": true, "setskill": true, "cooldown": true, "combatstop": true,
	"auras": true, "announce": true, "gmnotify": true, "showarea": true,
	"lookup": true, "tele": true, "go": true, "summon": true, "appear": true,
	"acc": true, "crename": true, "cerase": true, "chacct": true,
	"forget": true, "botdie": true, "dak": true,
}

// gmCan mirrors tx2_perm.can: COMMON and above deny everything;
// DEV_SERVER gets the full set; otherwise level >= per-command minimum.
func gmCan(level int, cmd string) bool {
	if level >= gmGroupCommon {
		return false
	}
	if level == gmGroupDevServer {
		_, ok := gmCmdMinLevel[cmd]
		return ok
	}
	need, ok := gmCmdMinLevel[cmd]
	if !ok {
		return false
	}
	return level >= need
}

// gmGroupName names a manager group id for echoes.
func gmGroupName(level int) string {
	switch level {
	case gmGroupGM:
		return "GM"
	case gmGroupOM:
		return "OM"
	case gmGroupQC:
		return "QC"
	case gmGroupArtist:
		return "ARTIST"
	case gmGroupDesigner:
		return "DESIGNER"
	case gmGroupMarket:
		return "MARKET"
	case gmGroupDevClient:
		return "DEV_CLIENT"
	case gmGroupDevServer:
		return "DEV_SERVER"
	case gmGroupHazard:
		return "HAZARD"
	default:
		return "COMMON"
	}
}

// ------------------------------------------------------------ identity ----

type gmIdent struct {
	Actor string
	IsGM  bool
	Level int
}

// gmAuthorise: whitelist from TW2_GM_ACCOUNTS (comma list, case-insensitive);
// level from TW2_GM_LEVEL (default OM=10). Fail-closed like dial2.
func gmAuthorise(account string) gmIdent {
	env := strings.TrimSpace(config.EnvStr("TW2_GM_ACCOUNTS", ""))
	allow := map[string]bool{}
	for _, a := range strings.Split(env, ",") {
		a = strings.ToLower(strings.TrimSpace(a))
		if a != "" {
			allow[a] = true
		}
	}
	lvl := config.EnvInt("TW2_GM_LEVEL", gmGroupOM)
	if lvl <= 0 || lvl > gmGroupCommon {
		lvl = gmGroupOM
	}
	key := strings.ToLower(strings.TrimSpace(account))
	if key != "" && allow[key] {
		return gmIdent{Actor: account, IsGM: true, Level: lvl}
	}
	return gmIdent{Actor: account, IsGM: false, Level: gmGroupCommon}
}

// ---------------------------------------------------------------- parse ----

// gmCommandBody strips the GM prefix ("/gm " / "$" / ".") off a chat line;
// returns (body, true) when the line is a GM command, ("", false) otherwise.
// Empty prefix ("/gm" alone, "$", ".") yields an empty body = empty command.
func gmCommandBody(text string) (string, bool) {
	line := strings.TrimSpace(text)
	if line == "" {
		return "", false
	}
	low := strings.ToLower(line)
	if low == "/gm" {
		return "", true
	}
	if strings.HasPrefix(low, "/gm") && len(line) > 3 {
		nxt := line[3]
		if nxt == ' ' || nxt == '\t' {
			return strings.TrimSpace(line[3:]), true
		}
		return "", false
	}
	for _, sig := range []string{"$", "."} {
		if strings.HasPrefix(line, sig) {
			return strings.TrimSpace(line[1:]), true
		}
	}
	return "", false
}

type gmParsed struct {
	Cmd  string
	Args []string
}

// gmParse mirrors tx2_gmcmd._parse_body plus the INV/EQU/BARREL panel forms.
func gmParse(body string) (*gmParsed, string) {
	body = strings.TrimSpace(body)
	if body == "" {
		return nil, "empty"
	}
	parts := strings.Fields(body)
	head := strings.ToLower(strings.TrimLeft(parts[0], "./$"))
	rest := parts[1:]
	switch head {
	case "level":
		if len(rest) != 1 {
			return nil, "usage: level <n>"
		}
		n, err := strconv.Atoi(rest[0])
		if err != nil || n < 1 || n > 100 {
			return nil, "usage: level <1-100>"
		}
		return &gmParsed{"level", []string{strconv.Itoa(n)}}, ""
	case "item":
		if len(rest) < 1 || len(rest) > 2 {
			return nil, "usage: item <id> [count]"
		}
		iid, err := strconv.Atoi(rest[0])
		if err != nil || iid < 0 {
			return nil, "usage: item <id> [count]"
		}
		cnt := 1
		if len(rest) == 2 {
			n, err := strconv.Atoi(rest[1])
			if err != nil || n < 1 {
				return nil, "usage: item <id> [count>=1]"
			}
			cnt = n
		}
		return &gmParsed{"item", []string{strconv.Itoa(iid), strconv.Itoa(cnt)}}, ""
	case "where":
		if len(rest) != 0 {
			return nil, "usage: where"
		}
		return &gmParsed{"where", nil}, ""
	case "heal":
		if len(rest) != 0 {
			return nil, "usage: heal"
		}
		return &gmParsed{"heal", nil}, ""
	case "kick":
		if len(rest) != 1 {
			return nil, "usage: kick <name>"
		}
		return &gmParsed{"kick", rest}, ""
	case "ban":
		if len(rest) < 1 || len(rest) > 2 {
			return nil, "usage: ban <name> [minutes|permanent]"
		}
		return &gmParsed{"ban", rest}, ""
	case "tp":
		if len(rest) != 2 {
			return nil, "usage: tp <x> <z>"
		}
		return &gmParsed{"tp", rest}, ""
	case "goto":
		if len(rest) != 1 {
			return nil, "usage: goto <city>"
		}
		return &gmParsed{"goto", rest}, ""
	case "inv", "equ", "barrel":
		// Client GM panel: INV <page>,<pos>:<name|id> / EQU <pos>:<name|id>
		// / BARREL <page>,<pos>:<name|id> (GMClientItem.o 44546e92:229/237/298).
		if len(rest) != 1 {
			return nil, "usage: " + head + " <page>,<pos>:<item>"
		}
		return &gmParsed{head, rest}, ""
	default:
		// Task 7 Tier-1 commands (server_gm3.go gmTier1Chat): free-form
		// args, permission via gmCmdMinLevel, execution in gmTier1Chat.
		if gmTier1Commands[head] {
			return &gmParsed{head, rest}, ""
		}
		return nil, "unknown command: " + head
	}
}

// parseGMPanelSlot parses "page,pos:item" or "pos:item" into
// (page, pos, itemSpec). BARREL/INV take page,pos; EQU takes pos only
// (page forced 0).
func parseGMPanelSlot(head, spec string) (page, pos int, item string, err error) {
	colon := strings.LastIndex(spec, ":")
	if colon < 0 {
		return 0, 0, "", fmt.Errorf("missing ':' in %q", spec)
	}
	item = strings.TrimSpace(spec[colon+1:])
	if item == "" {
		return 0, 0, "", fmt.Errorf("empty item in %q", spec)
	}
	coordPart := spec[:colon]
	coords := strings.Split(coordPart, ",")
	if head == "equ" {
		if len(coords) != 1 {
			return 0, 0, "", fmt.Errorf("EQU takes <pos>:<item>")
		}
		pos, err = strconv.Atoi(strings.TrimSpace(coords[0]))
		if err != nil || pos < 0 {
			return 0, 0, "", fmt.Errorf("bad pos %q", coords[0])
		}
		return 0, pos, item, nil
	}
	if len(coords) != 2 {
		return 0, 0, "", fmt.Errorf("%s takes <page>,<pos>:<item>", strings.ToUpper(head))
	}
	page, err = strconv.Atoi(strings.TrimSpace(coords[0]))
	if err != nil || page < 0 {
		return 0, 0, "", fmt.Errorf("bad page %q", coords[0])
	}
	pos, err = strconv.Atoi(strings.TrimSpace(coords[1]))
	if err != nil || pos < 0 {
		return 0, 0, "", fmt.Errorf("bad pos %q", coords[1])
	}
	return page, pos, item, nil
}

// gmItemID resolves a panel item spec: numeric id, or a name looked up in
// data/item_attr.json (items[].name / .id).
func gmItemID(spec string) (int, error) {
	if n, err := strconv.Atoi(spec); err == nil {
		return n, nil
	}
	path := config.EnvStr("TW2_ITEM_ATTR", "data/item_attr.json")
	b, err := os.ReadFile(path)
	if err != nil {
		return 0, fmt.Errorf("item %q not numeric and item_attr.json unreadable", spec)
	}
	var doc struct {
		Items []struct {
			ID   int    `json:"id"`
			Name string `json:"name"`
		} `json:"items"`
	}
	if err := json.Unmarshal(b, &doc); err != nil {
		return 0, fmt.Errorf("item_attr.json parse: %v", err)
	}
	for _, it := range doc.Items {
		if it.Name == spec {
			return it.ID, nil
		}
	}
	return 0, fmt.Errorf("unknown item %q", spec)
}

// ------------------------------------------------------------ identity audit ----

type gmAuditRow struct {
	TS       int64  `json:"ts"`
	Event    string `json:"event"`
	Operator string `json:"operator"`
	Level    int    `json:"level"`
	Cmd      string `json:"cmd,omitempty"`
	OK       bool   `json:"ok"`
	Result   string `json:"result"`
	Via      string `json:"via"`
	Note     string `json:"note,omitempty"`
}

var (
	gmAuditMu    sync.Mutex
	gmAuditDaily = map[string]map[string]int{} // operator → yyyy-mm-dd → granted
)

func gmAudit(row gmAuditRow) {
	if row.TS == 0 {
		row.TS = time.Now().Unix()
	}
	b, _ := json.Marshal(row)
	path := config.EnvStr("TW2_GM_AUDIT", "data/gm_audit.jsonl")
	if dir := filepath.Dir(path); dir != "" && dir != "." {
		_ = os.MkdirAll(dir, 0o755)
	}
	f, err := os.OpenFile(path, os.O_APPEND|os.O_CREATE|os.O_WRONLY, 0o644)
	if err == nil {
		_, _ = f.Write(append(b, '\n'))
		_ = f.Close()
	}
	slog.Printf("GM audit %s", b)
}

func gmDailyBump(operator string, n int) int {
	day := time.Now().Format("2006-01-02")
	gmAuditMu.Lock()
	defer gmAuditMu.Unlock()
	m := gmAuditDaily[operator]
	if m == nil {
		m = map[string]int{}
		gmAuditDaily[operator] = m
	}
	m[day] += n
	return m[day]
}

func gmDailyUsed(operator string) int {
	day := time.Now().Format("2006-01-02")
	gmAuditMu.Lock()
	defer gmAuditMu.Unlock()
	return gmAuditDaily[operator][day]
}

// ------------------------------------------------------------ intercept ----

// maybeGMChat intercepts a chat IE body for GM commands. Body layouts tried,
// in order:
//  1. [u32 LE channel][u8 len][GBK text] — channel 16 declares GM (dial2
//     channel_hint); the whole text is the command body.
//  2. [u8 len][GBK text] — bare message; "/gm "/"$"/"." prefix routes.
//  3. raw GBK text — prefix routes.
// Returns true when the line was consumed (echo already sent).
func (s *Server) maybeGMChat(sess *session.Session, body []byte) bool {
	if len(body) == 0 {
		return false
	}
	channel := -1
	text := body
	if len(body) >= 5 {
		// candidate 1: [u32 LE channel][u8 len][text] — only an explicit
		// channel 16 (CHAT_CHANNEL_GM) counts; other u32 prefixes are
		// entityIDs on bot chatTo* bodies and must not be mistaken.
		ch := int(u32at(body, 0))
		ln := int(body[4])
		if ch == gmChannelGM && 4+1+ln <= len(body) {
			channel = ch
			text = body[5 : 5+ln]
		}
	}
	if channel < 0 && len(body) >= 1 {
		// candidate 2: u8 len + text
		ln := int(body[0])
		if 1+ln <= len(body) && ln > 0 {
			text = body[1 : 1+ln]
		}
	}
	msg := decodeGBKBytes(text)

	var cmdBody string
	isGM := false
	if channel == gmChannelGM {
		// Channel 16 (CHAT_CHANNEL_GM 客服): the whole line is the command
		// body (dial2 [G3]); a "/gm "/"$"/"." prefix is still accepted.
		t := strings.TrimSpace(msg)
		if b, ok := gmCommandBody(t); ok {
			cmdBody = b
		} else {
			cmdBody = t
		}
		isGM = cmdBody != ""
	} else {
		var ok bool
		cmdBody, ok = gmCommandBody(msg)
		isGM = ok
	}
	if !isGM {
		return false
	}
	s.onGMChat(sess, cmdBody, "chat")
	return true
}

// decodeGBKBytes best-effort GBK→string (the Go tree's encodeGBK is an
// identity stand-in; GM command text is ASCII in practice).
func decodeGBKBytes(b []byte) string {
	return strings.TrimSpace(string(b))
}

// onGMChat: identity → permission → parse → execute → 0x93 echo (same player).
func (s *Server) onGMChat(sess *session.Session, body, via string) {
	e := s.entryOfSession(sess)
	ident := gmAuthorise(sess.Account)
	line := body
	if len(line) > 120 {
		line = line[:120]
	}
	if !ident.IsGM {
		gmAudit(gmAuditRow{Event: "deny", Operator: ident.Actor, Level: ident.Level,
			OK: false, Result: "not_gm", Via: via, Note: line})
		s.gmEcho(sess, e, "permission denied")
		return
	}
	parsed, perr := gmParse(body)
	if parsed == nil {
		gmAudit(gmAuditRow{Event: "cmd", Operator: ident.Actor, Level: ident.Level,
			OK: false, Result: perr, Via: via, Note: line})
		s.gmEcho(sess, e, "bad command ("+perr+")")
		return
	}
	cmd := parsed.Cmd
	if !gmCan(ident.Level, cmd) {
		gmAudit(gmAuditRow{Event: "cmd", Operator: ident.Actor, Level: ident.Level,
			Cmd: cmd, OK: false, Result: "permission denied", Via: via, Note: line})
		s.gmEcho(sess, e, "permission denied")
		return
	}
	ok, msg := s.gmExecuteChat(sess, e, ident, cmd, parsed.Args)
	gmAudit(gmAuditRow{Event: "cmd", Operator: ident.Actor, Level: ident.Level,
		Cmd: cmd, OK: ok, Result: msg, Via: via, Note: line})
	s.gmEcho(sess, e, msg)
}

// gmEcho sends chat_to_gm 0x93 to the SAME session only (dial2 [G4]).
func (s *Server) gmEcho(sess *session.Session, e *aoiEntry, msg string) {
	eid := uint32(0)
	if e != nil {
		eid = uint32(e.WireEID)
	}
	s.rawSend(sess, protocol.BuildChatToGM(eid, msg))
	slog.Printf("GM echo 0x93 -> %q %q", sess.Account, msg)
}

// gmExecuteChat dispatches one parsed command.
func (s *Server) gmExecuteChat(sess *session.Session, e *aoiEntry, ident gmIdent, cmd string, args []string) (bool, string) {
	switch cmd {
	case "level":
		if e == nil {
			return false, "level failed (no role)"
		}
		lv, _ := strconv.Atoi(args[0])
		before := e.Level
		e.Level = lv
		if lv <= 100 {
			e.Exp = int(expCurveCum[lv])
		}
		e.AttribPoint += 5 * max1(lv-before, 0)
		if e.Sess != nil {
			// Same ORIG order as kill/quest paths (pk-81135520 §1.3).
			s.rawSend(e.Sess, protocol.BuildLvPropUpdate(uint32(e.WireEID), uint32(lv), 0, 0))
			s.rawSend(e.Sess, protocol.BuildLevelUp(uint32(e.WireEID), uint32(lv), 0, 0))
		}
		s.persistRoleData(e, "gm")
		slog.Printf("GM level %q → %d (was %d)", e.Name, lv, before)
		return true, fmt.Sprintf("level %d → %d (exp %d)", before, lv, e.Exp)

	case "item":
		if e == nil {
			return false, "item denied (no role)"
		}
		iid, _ := strconv.Atoi(args[0])
		cnt, _ := strconv.Atoi(args[1])
		if !gmItemWhitelist[iid] {
			return false, fmt.Sprintf("item %d denied (not_whitelisted)", iid)
		}
		if cnt > gmItemMaxPerGrant {
			cnt = gmItemMaxPerGrant
		}
		used := gmDailyUsed(ident.Actor)
		if used+cnt > gmItemMaxDaily {
			return false, fmt.Sprintf("item %d denied (over_daily %d+%d>%d)", iid, used, cnt, gmItemMaxDaily)
		}
		slot := store.InvSlot{Page: 0, Pos: len(e.Inventory), ID: iid, Count: cnt}
		e.Inventory = append(e.Inventory, slot)
		s.sendInvMoveAck(e.Sess, slot)
		if s.Store != nil {
			_ = s.Store.SaveCharacterInventory(roleToCharacter(e))
		}
		gmDailyBump(ident.Actor, cnt)
		slog.Printf("GM item %q got %d x%d (daily %d)", e.Name, iid, cnt, used+cnt)
		return true, fmt.Sprintf("item %d x%d → inventory (daily %d/%d)", iid, cnt, used+cnt, gmItemMaxDaily)

	case "where":
		if e == nil {
			return false, "where: no role"
		}
		return true, fmt.Sprintf("where space=%d x=%.1f y=%.1f z=%.1f eid=%d",
			e.SpaceID, e.Pos[0], e.Pos[1], e.Pos[2], e.WireEID)

	case "heal":
		if e == nil {
			return false, "heal: no role"
		}
		e.HP = config.MaxHPForSchool(e.School, max1(e.Level, 1))
		e.SP = config.MaxSPForSchool(e.School, max1(e.Level, 1))
		e.Dead = false
		if e.Sess != nil {
			s.rawSend(e.Sess, protocol.BuildEntityProperty(uint32(e.WireEID), 0x25, u32le(uint32(e.HP)), 0, 0, 0))
			s.rawSend(e.Sess, protocol.BuildEntityProperty(uint32(e.WireEID), 0x26, u32le(uint32(e.SP)), 0, 0, 0))
		}
		s.persistRoleData(e, "gm")
		slog.Printf("GM heal %q hp=%d sp=%d", e.Name, e.HP, e.SP)
		return true, fmt.Sprintf("heal → hp %d sp %d", e.HP, e.SP)

	case "kick":
		name := args[0]
		target := s.findEntryByName(name)
		if target == nil || target.Sess == nil {
			return false, "kick: " + name + " not online"
		}
		tag := target.Sess.Tag
		s.kickCharsLocked(func(ss *session.Session) bool { return ss.Tag == tag }, "gm-kick "+ident.Actor)
		return true, "kick " + name

	case "ban":
		name := args[0]
		target := s.findEntryByName(name)
		// G15: persist the ban in data/gm_bans.json (same store the HTTP
		// /gm/api/ban uses) so login enforcement survives the kick; ORIG
		// bans through the account row, the recovered store schema has no
		// ban column — the GM ban file is the Go-side equivalent.
		until := time.Now().Add(60 * time.Minute)
		if len(args) > 1 {
			if mins, err := strconv.Atoi(args[1]); err == nil && mins > 0 {
				until = time.Now().Add(time.Duration(mins) * time.Minute)
			} else if args[1] == "permanent" {
				until = time.Now().Add(100 * 365 * 24 * time.Hour)
			}
		}
		gmBansMu.Lock()
		gmBansLoadLocked()
		gmBans[strings.ToLower(name)] = gmBanRecord{Name: name, Until: until, At: time.Now()}
		gmBansSaveLocked()
		gmBansMu.Unlock()
		kicked := ""
		if target != nil && target.Sess != nil {
			tag := target.Sess.Tag
			s.kickCharsLocked(func(ss *session.Session) bool { return ss.Tag == tag }, "gm-ban "+ident.Actor)
			kicked = " (kicked online session)"
		}
		slog.Printf("GM ban %q until=%s by=%s", name, until.Format(time.RFC3339), ident.Actor)
		return true, "ban " + name + " until " + until.Format("15:04") + kicked

	case "tp":
		// park-gm-tools: dial2 keeps tp parse-live/execute-parked; the Go
		// cluster has forcedPosition (todo-live-teleport) — wire it.
		x, err1 := strconv.ParseFloat(args[0], 64)
		z, err2 := strconv.ParseFloat(args[1], 64)
		if err1 != nil || err2 != nil {
			return false, "usage: tp <x> <z>"
		}
		if e == nil {
			return false, "tp: no role"
		}
		e.Pos[0] = x
		e.Pos[2] = z
		slog.Printf("GM tp %q → %.1f,%.1f", e.Name, x, z)
		return true, fmt.Sprintf("tp → %.1f %.1f (space %d)", x, z, e.SpaceID)

	case "goto":
		return false, "parked: park-gm-tools (goto)"

	case "inv", "equ", "barrel":
		return s.gmPanelSlot(e, cmd, args[0])
	default:
		// Task 7 Tier-1 dispatch (server_gm3.go).
		if handled, ok, msg := s.gmTier1Chat(e, cmd, args); handled {
			return ok, msg
		}
		return false, "unknown command"
	}
}

// gmPanelSlot implements the client GM-panel commands: place an item into an
// inventory page/pos (INV), an equipment part (EQU), or a barrel page/pos
// (BARREL → inventory page offset 100+page, the Go store has no barrel table).
func (s *Server) gmPanelSlot(e *aoiEntry, head, spec string) (bool, string) {
	if e == nil {
		return false, head + ": no role"
	}
	page, pos, itemSpec, err := parseGMPanelSlot(head, spec)
	if err != nil {
		return false, err.Error()
	}
	iid, err := gmItemID(itemSpec)
	if err != nil {
		return false, err.Error()
	}
	switch head {
	case "inv":
		slot := store.InvSlot{Page: page, Pos: pos, ID: iid, Count: 1}
		// overwrite-or-append at the requested pos
		replaced := false
		for i := range e.Inventory {
			if e.Inventory[i].Page == page && e.Inventory[i].Pos == pos {
				e.Inventory[i] = slot
				replaced = true
				break
			}
		}
		if !replaced {
			e.Inventory = append(e.Inventory, slot)
		}
		s.sendInvMoveAck(e.Sess, slot)
		if s.Store != nil {
			_ = s.Store.SaveCharacterInventory(roleToCharacter(e))
		}
		return true, fmt.Sprintf("INV %d,%d ← item %d", page, pos, iid)
	case "equ":
		slot := store.EquipSlot{Part: pos, ID: iid, Count: 1, Dur: 326, MaxDur: 326}
		replaced := false
		for i := range e.Equipment {
			if e.Equipment[i].Part == pos {
				e.Equipment[i] = slot
				replaced = true
				break
			}
		}
		if !replaced {
			e.Equipment = append(e.Equipment, slot)
		}
		if s.Store != nil {
			_ = s.Store.SaveCharacterEquipment(roleToCharacter(e))
		}
		s.pushAspectForce(e) // appearance changed → 0xE0 attr push
		return true, fmt.Sprintf("EQU part %d ← item %d", pos, iid)
	case "barrel":
		slot := store.InvSlot{Page: 100 + page, Pos: pos, ID: iid, Count: 1}
		e.Inventory = append(e.Inventory, slot)
		s.sendInvMoveAck(e.Sess, slot)
		if s.Store != nil {
			_ = s.Store.SaveCharacterInventory(roleToCharacter(e))
		}
		return true, fmt.Sprintf("BARREL %d,%d ← item %d", page, pos, iid)
	}
	return false, "unknown panel command"
}

// hexUnused keeps the hex import when panel specs ever carry hex ids.
var _ = hex.EncodeToString