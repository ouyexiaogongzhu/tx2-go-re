// server_gm3.go — G9 GM Tier-1 extensions (Plan v2 Task 7, 2026-12-17).
//
// Six subsystems on top of the Wave 1 channel-16 GM (server_gmchat.go) and
// the gm2 extras (server_gm2.go):
//
//  1. account CRUD      /gm/api/account?op=create|delete|lock|password|online|list
//  2. character ops     /gm/api/charop?op=rename|erase|changeaccount|bag|titles|reputation
//  3. teleport list     /gm/api/tele?op=add|del|list|group|name|home|go|summon|appear
//     + todo-live-teleport revival: /tmp/tx2_teleport watch → forcedPosition
//  4. modify            /gm/api/modify?name=&hp=&sp=&pp=&money=&run=&swim=&faction=&str=...
//  5. skill tier-1      /gm/api/skillt1?op=setskill|cooldown|learnall|combatstop|auras
//  6. server tools      /gm/api/announce /gm/api/gmnotify /gm/api/showarea /gm/api/lookup
//
// TrinityCore command parity per PROBLEMS.md G9 扩展 Tier-1. Wire facts:
//   - hp/sp push: BuildEntityProperty propType 0x25/0x26 u32le (heal path,
//     server_gmchat.go gmExecuteChat "heal").
//   - pp push: BuildEntityProperty 0x27 u16le (server_sync.go:660).
//   - cash push: BuildCashPropUpdate(amount, currencyID=0) (server_sync.go:515).
//   - attr push: 0xE0 BuildAvatarPropUpdate w/ BuildAttrBlockPayload (Wave 1 G16).
//   - speed push: BuildSpeedPropUpdate(eid, speed, maxSpeed, regen) u16 each
//     (server_sync.go pushSpeed).
//   - skills push: BuildSkillsUpdate(eid, count, flags, nil, 0, 0).
//   - forcedPosition: BuildForcedPosition(eid, x*100, z*100, y f32, ...) with
//     method from s.forcedPosID knob (server_space.go sendForcedPositionSelfID).
//   - notice broadcast: mailNoticeFrame 0x0c chat-shape (server_gm2.go).
//   - GM echo: BuildChatToGM 0x93 same-player only (dial2 [G4]).
package server

import (
	"database/sql"
	"encoding/json"
	"net/url"
	"fmt"
	"net/http"
	"os"
	"path/filepath"
	"strconv"
	"strings"
	"sync"
	"time"

	"tx2/internal/config"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/skilldata"
	"tx2/internal/store"
	"tx2/internal/textenc"
)

// ---------------------------------------------------------------- routes ----

// GMTier1Routes registers the Task 7 endpoints. Called from GMExtraRoutes so
// the whole GM surface rides one mux (re-entrancy handled there).
func (s *Server) GMTier1Routes(mux *http.ServeMux) {
	mux.HandleFunc("/gm/api/account", s.gmAccountHandler)
	mux.HandleFunc("/gm/api/charop", s.gmCharOpHandler)
	mux.HandleFunc("/gm/api/tele", s.gmTeleHandler)
	mux.HandleFunc("/gm/api/modify", s.gmModifyHandler)
	mux.HandleFunc("/gm/api/skillt1", s.gmSkillT1Handler)
	mux.HandleFunc("/gm/api/announce", s.gmAnnounceHandler)
	mux.HandleFunc("/gm/api/gmnotify", s.gmNotifyHandler)
	mux.HandleFunc("/gm/api/showarea", s.gmShowAreaHandler)
	mux.HandleFunc("/gm/api/lookup", s.gmLookupHandler)
	mux.HandleFunc("/gm/api/dak", s.gmDakHandler) // Task 13: six-phase dak auction
	s.gmTeleportFileWatchStart()
}

// ================================================================ 1. accounts ==

type gmAccountResult struct {
	OK    bool   `json:"ok"`
	Msg   string `json:"msg"`
	Op    string `json:"op"`
	Names []string `json:"names,omitempty"`
	Rows  []map[string]any `json:"rows,omitempty"`
}

func (s *Server) gmAccountHandler(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	op := strings.ToLower(q.Get("op"))
	name := strings.TrimSpace(q.Get("name"))
	pwd := q.Get("password")
	if op == "" {
		op = "list"
	}
	var res gmAccountResult
	switch op {
	case "create":
		if name == "" {
			res = gmAccountResult{OK: false, Msg: "missing name", Op: op}
			break
		}
		if s.Store == nil {
			res = gmAccountResult{OK: false, Msg: "no store", Op: op}
			break
		}
		if s.storeDB() == nil {
			res = gmAccountResult{OK: false, Msg: "no store db", Op: op}
			break
		}
		key := strings.ToLower(name)
		// sfB11 receipts (ORIG live tw2.db 2026-12-21): account rows carry
		// ONLY the password column (credential NULL), pbkdf2-sha256$100000
		// over the client digest md5hex(pwd). ORIG tw2gm has NO
		// /gm/api/account (live 404 receipt; absent from tw2server.exe/
		// tw2map.exe strings and tw2gate symbol table) — this endpoint is a
		// Go-side extension, so its writes must reproduce ORIG's row bytes
		// and a re-create without an explicit password must NOT touch the
		// row (pre-fix churn: 3 calls ⇒ 3 different salts, credential
		// column poisoned too).
		_, kerr := s.Store.AccountState(key)
		if kerr == nil {
			existing, _ := s.Store.AccountState(key)
			if pwd == "" {
				// sfB11 churn receipt (pre-fix): a no-pwd re-create rewrote
				// credential+password with a fresh salt on every call — the
				// pk-4b3033da churn. ORIG-faithful shape: no write at all.
				res = gmAccountResult{OK: true, Msg: "account exists " + name + " (unchanged)", Op: op, Names: []string{name}}
				break
			}
			// Explicit password: only write when it actually differs
			// (same-password re-create must leave the row byte-identical —
			// random-salt HashPassword would churn otherwise).
			if ok, verr := store.VerifyPassword(existing, store.ClientPwdDigest(pwd)); verr == nil && ok {
				res = gmAccountResult{OK: true, Msg: "account exists " + name + " (password unchanged)", Op: op, Names: []string{name}}
				break
			}
		}
		digest := pwd
		if digest == "" {
			digest = "gm-created"
		}
		if err := s.Store.ProvisionAccountPassword(key, store.ClientPwdDigest(digest)); err != nil {
			res = gmAccountResult{OK: false, Msg: "create: " + err.Error(), Op: op}
			break
		}
		slog.Printf("GM account create %q (pwd set=%v, pbkdf2 over md5hex, password column only, churn-free)", name, pwd != "")
		res = gmAccountResult{OK: true, Msg: "account created " + name + " (client logs in with the password; stored pbkdf2-sha256 over its md5 hex digest)", Op: op, Names: []string{name}}
	case "delete":
		if name == "" {
			res = gmAccountResult{OK: false, Msg: "missing name", Op: op}
			break
		}
		db := s.storeDB()
		if db == nil {
			res = gmAccountResult{OK: false, Msg: "no store", Op: op}
			break
		}
		key := strings.ToLower(name)
		if _, err := db.Exec(`DELETE FROM characters WHERE lower(account) = ?`, key); err != nil {
			res = gmAccountResult{OK: false, Msg: "delete chars: " + err.Error(), Op: op}
			break
		}
		if _, err := db.Exec(`DELETE FROM accounts WHERE account = ?`, key); err != nil {
			res = gmAccountResult{OK: false, Msg: "delete account: " + err.Error(), Op: op}
			break
		}
		// Kick anyone online under this account.
		kicked := 0
		_, kicked = s.kickCharsLocked(func(ss *session.Session) bool {
			return strings.ToLower(ss.Account) == key
		}, "gm-account-delete "+name)
		gmAccountLockRemove(key)
		slog.Printf("GM account delete %q (kicked %d online)", name, kicked)
		res = gmAccountResult{OK: true, Msg: fmt.Sprintf("account %s deleted (kicked %d)", name, kicked), Op: op, Names: []string{name}}
	case "lock":
		if name == "" {
			res = gmAccountResult{OK: false, Msg: "missing name", Op: op}
			break
		}
		key := strings.ToLower(name)
		lock := q.Get("locked") != "0"
		if lock {
			gmAccountLockSet(key, true)
			// Kick live sessions so the lock bites immediately.
			s.kickCharsLocked(func(ss *session.Session) bool {
				return strings.ToLower(ss.Account) == key
			}, "gm-account-lock "+name)
		} else {
			gmAccountLockSet(key, false)
		}
		slog.Printf("GM account lock %q locked=%v", name, lock)
		res = gmAccountResult{OK: true, Msg: fmt.Sprintf("account %s locked=%v", name, lock), Op: op, Names: []string{name}}
	case "password":
		if name == "" || pwd == "" {
			res = gmAccountResult{OK: false, Msg: "usage: op=password&name=&password=", Op: op}
			break
		}
		db := s.storeDB()
		if db == nil {
			res = gmAccountResult{OK: false, Msg: "no store", Op: op}
			break
		}
		h, err := store.HashPassword(pwd)
		if err != nil {
			res = gmAccountResult{OK: false, Msg: "hash: " + err.Error(), Op: op}
			break
		}
		key := strings.ToLower(name)
		if _, err := db.Exec(`INSERT INTO accounts(account,credential,password,createdAt) VALUES(?,?,?,?)
			ON CONFLICT(account) DO UPDATE SET password=excluded.password, credential=excluded.credential`,
			key, h, h, time.Now().UTC().Format("2006-01-02T15:04:05Z")); err != nil {
			res = gmAccountResult{OK: false, Msg: "password: " + err.Error(), Op: op}
			break
		}
		slog.Printf("GM account password set %q", name)
		res = gmAccountResult{OK: true, Msg: "password set for " + name, Op: op, Names: []string{name}}
	case "online":
		seen := map[string]int{}
		var names []string
		for _, ss := range s.sessionsSnapshot() {
			a := strings.ToLower(strings.TrimSpace(ss.Account))
			if a == "" || seen[a] > 0 {
				continue
			}
			seen[a]++
			names = append(names, ss.Account)
		}
		res = gmAccountResult{OK: true, Msg: fmt.Sprintf("%d online accounts", len(names)), Op: op, Names: names}
	case "list":
		db := s.storeDB()
		if db == nil {
			res = gmAccountResult{OK: false, Msg: "no store", Op: op}
			break
		}
		rows, err := db.Query(`SELECT account, COALESCE(createdAt,'') FROM accounts ORDER BY account`)
		if err != nil {
			res = gmAccountResult{OK: false, Msg: "list: " + err.Error(), Op: op}
			break
		}
		var out []map[string]any
		for rows.Next() {
			var a, c string
			_ = rows.Scan(&a, &c)
			out = append(out, map[string]any{"account": a, "createdAt": c, "locked": gmAccountLocked(a)})
		}
		_ = rows.Close()
		res = gmAccountResult{OK: true, Msg: fmt.Sprintf("%d accounts", len(out)), Op: op, Rows: out}
	default:
		res = gmAccountResult{OK: false, Msg: "usage: op=create|delete|lock|password|online|list", Op: op}
	}
	gmWriteJSON(w, res)
}

func (s *Server) storeDB() *sql.DB {
	if s.Store == nil {
		return nil
	}
	return s.Store.SQLDB()
}

// account lock file (the recovered accounts schema has no lock column;
// same pattern as gm_bans.json).
type gmLockFile struct {
	Locked map[string]bool `json:"locked"`
}

var (
	gmLockMu   sync.Mutex
	gmLocks    map[string]bool
	gmLocksOnce sync.Once
)

func gmLocksPath() string {
	root := config.EnvStr("TW2_ROOT", ".")
	return filepath.Join(root, "data", "gm_locks.json")
}

func gmLocksLoadLocked() {
	gmLocksOnce.Do(func() {
		gmLocks = map[string]bool{}
		b, err := os.ReadFile(gmLocksPath())
		if err != nil {
			return
		}
		var f gmLockFile
		if json.Unmarshal(b, &f) == nil {
			gmLocks = f.Locked
		}
	})
}

func gmLocksSaveLocked() {
	b, _ := json.MarshalIndent(gmLockFile{Locked: gmLocks}, "", "  ")
	_ = os.MkdirAll(filepath.Dir(gmLocksPath()), 0o755)
	_ = os.WriteFile(gmLocksPath(), b, 0o644)
}

func gmAccountLockSet(account string, locked bool) {
	gmLockMu.Lock()
	gmLocksLoadLocked()
	if gmLocks == nil {
		gmLocks = map[string]bool{}
	}
	gmLocks[account] = locked
	gmLocksSaveLocked()
	gmLockMu.Unlock()
}

func gmAccountLockRemove(account string) {
	gmLockMu.Lock()
	gmLocksLoadLocked()
	delete(gmLocks, account)
	gmLocksSaveLocked()
	gmLockMu.Unlock()
}

func gmAccountLocked(account string) bool {
	gmLockMu.Lock()
	gmLocksLoadLocked()
	v := gmLocks[strings.ToLower(account)]
	gmLockMu.Unlock()
	return v
}

// ============================================================ 2. character ops ==

type gmCharOpResult struct {
	OK   bool           `json:"ok"`
	Msg  string         `json:"msg"`
	Op   string         `json:"op"`
	Name string         `json:"name,omitempty"`
	Rows []map[string]any `json:"rows,omitempty"`
}

func (s *Server) gmCharOpHandler(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	op := strings.ToLower(q.Get("op"))
	name := strings.TrimSpace(q.Get("name"))
	if op == "" {
		op = "bag"
	}
	res := gmCharOpResult{OK: true, Op: op, Name: name}
	switch op {
	case "rename":
		newName := strings.TrimSpace(q.Get("new"))
		if name == "" || newName == "" {
			res.OK = false
			res.Msg = "usage: op=rename&name=<old>&new=<new>"
			break
		}
		db := s.storeDB()
		if db == nil {
			res.OK, res.Msg = false, "no store"
			break
		}
		hex := gbkHexOf(newName)
		r2, err := db.Exec(`UPDATE characters SET name = ?, nameHex = ? WHERE name = ?`, newName, hex, name)
		if err != nil {
			res.OK, res.Msg = false, "rename: "+err.Error()
			break
		}
		n, _ := r2.RowsAffected()
		if e := s.findEntryByName(name); e != nil {
			e.Name = newName
			e.NameHex = hex
			if e.Sess != nil {
				e.Sess.Selected = newName
			}
		}
		slog.Printf("GM char rename %q → %q (rows=%d)", name, newName, n)
		res.Msg = fmt.Sprintf("renamed %s → %s (rows=%d)", name, newName, n)
	case "erase":
		if name == "" {
			res.OK, res.Msg = false, "missing name"
			break
		}
		db := s.storeDB()
		if db == nil {
			res.OK, res.Msg = false, "no store"
			break
		}
		r2, err := db.Exec(`DELETE FROM characters WHERE name = ?`, name)
		if err != nil {
			res.OK, res.Msg = false, "erase: "+err.Error()
			break
		}
		n, _ := r2.RowsAffected()
		kicked := 0
		if e := s.findEntryByName(name); e != nil && e.Sess != nil {
			tag := e.Sess.Tag
			_, kicked = s.kickCharsLocked(func(ss *session.Session) bool { return ss.Tag == tag }, "gm-char-erase "+name)
		}
		slog.Printf("GM char erase %q (rows=%d kicked=%d)", name, n, kicked)
		res.Msg = fmt.Sprintf("erased %s (rows=%d kicked=%d)", name, n, kicked)
	case "changeaccount":
		to := strings.TrimSpace(q.Get("account"))
		if name == "" || to == "" {
			res.OK, res.Msg = false, "usage: op=changeaccount&name=&account="
			break
		}
		db := s.storeDB()
		if db == nil {
			res.OK, res.Msg = false, "no store"
			break
		}
		key := strings.ToLower(to)
		r2, err := db.Exec(`UPDATE characters SET account = ? WHERE name = ?`, key, name)
		if err != nil {
			res.OK, res.Msg = false, "changeaccount: "+err.Error()
			break
		}
		n, _ := r2.RowsAffected()
		kicked := 0
		if e := s.findEntryByName(name); e != nil && e.Sess != nil {
			tag := e.Sess.Tag
			_, kicked = s.kickCharsLocked(func(ss *session.Session) bool { return ss.Tag == tag }, "gm-changeaccount "+name)
		}
		slog.Printf("GM changeaccount %q → %q (rows=%d kicked=%d)", name, key, n, kicked)
		res.Msg = fmt.Sprintf("moved %s → account %s (rows=%d kicked=%d)", name, key, n, kicked)
	case "bag":
		rows := s.gmCharBagRows(name)
		res.Rows = rows
		res.Msg = fmt.Sprintf("%d bag rows for %s", len(rows), name)
	case "titles", "reputation":
		// TrinityCore parity stubs: the recovered TW2 schema has no
		// titles/reputation tables (characters cols per store_impl.go
		// Migrate). Report empty rather than fake rows.
		res.Rows = []map[string]any{}
		res.Msg = fmt.Sprintf("%s: no %s table in recovered schema (empty)", op, op)
	default:
		res.OK = false
		res.Msg = "usage: op=rename|erase|changeaccount|bag|titles|reputation"
	}
	gmWriteJSON(w, res)
}

func (s *Server) gmCharBagRows(name string) []map[string]any {
	var inv []store.InvSlot
	if e := s.findEntryByName(name); e != nil {
		inv = e.Inventory
	} else if s.Store != nil {
		if c, err := s.Store.FindCharacterByNameGlobal(name); err == nil && c != nil {
			inv = c.Inventory
		}
	}
	var out []map[string]any
	for _, it := range inv {
		out = append(out, map[string]any{"page": it.Page, "pos": it.Pos, "id": it.ID, "count": it.Count, "star": it.Star, "dur": it.Dur})
	}
	return out
}

// ================================================================ 3. teleport ==

type gmTelePoint struct {
	Name  string  `json:"name"`
	Group string  `json:"group,omitempty"`
	Space uint32  `json:"space"`
	X     float64 `json:"x"`
	Y     float64 `json:"y"`
	Z     float64 `json:"z"`
}

var (
	gmTeleMu   sync.Mutex
	gmTelePts  map[string]gmTelePoint
	gmTeleOnce sync.Once
)

func gmTelePath() string {
	root := config.EnvStr("TW2_ROOT", ".")
	return filepath.Join(root, "data", "gm_teleports.json")
}

func gmTeleLoadLocked() {
	gmTeleOnce.Do(func() {
		gmTelePts = map[string]gmTelePoint{}
		b, err := os.ReadFile(gmTelePath())
		if err != nil {
			return
		}
		var m map[string]gmTelePoint
		if json.Unmarshal(b, &m) == nil {
			gmTelePts = m
		}
	})
}

func gmTeleSaveLocked() {
	b, _ := json.MarshalIndent(gmTelePts, "", "  ")
	_ = os.MkdirAll(filepath.Dir(gmTelePath()), 0o755)
	_ = os.WriteFile(gmTelePath(), b, 0o644)
}

type gmTeleResult struct {
	OK    bool           `json:"ok"`
	Msg   string         `json:"msg"`
	Op    string         `json:"op"`
	Rows  []gmTelePoint  `json:"rows,omitempty"`
	Count int            `json:"count,omitempty"`
}

func (s *Server) gmTeleHandler(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	op := strings.ToLower(q.Get("op"))
	if op == "" {
		op = "list"
	}
	res := gmTeleResult{Op: op}
	gmTeleMu.Lock()
	gmTeleLoadLocked()
	defer gmTeleMu.Unlock()
	switch op {
	case "add":
		name := strings.TrimSpace(q.Get("name"))
		if name == "" {
			res.OK, res.Msg = false, "usage: op=add&name=&space=&x=&y=&z=&group="
			break
		}
		space, _ := strconv.ParseUint(q.Get("space"), 10, 32)
		var x, y, z float64
		fmt.Sscanf(q.Get("x"), "%f", &x)
		fmt.Sscanf(q.Get("y"), "%f", &y)
		fmt.Sscanf(q.Get("z"), "%f", &z)
		gmTelePts[name] = gmTelePoint{Name: name, Group: q.Get("group"), Space: uint32(space), X: x, Y: y, Z: z}
		gmTeleSaveLocked()
		slog.Printf("GM tele add %q space=%d pos=%.1f,%.1f,%.1f group=%q", name, space, x, y, z, q.Get("group"))
		res.OK = true
		res.Msg = "teleport point " + name + " saved"
		res.Rows = []gmTelePoint{gmTelePts[name]}
	case "del":
		name := strings.TrimSpace(q.Get("name"))
		if _, ok := gmTelePts[name]; !ok {
			res.OK, res.Msg = false, "no such point "+name
			break
		}
		delete(gmTelePts, name)
		gmTeleSaveLocked()
		res.OK = true
		res.Msg = "deleted " + name
	case "list":
		group := q.Get("group")
		var out []gmTelePoint
		for _, p := range gmTelePts {
			if group != "" && p.Group != group {
				continue
			}
			out = append(out, p)
		}
		res.OK = true
		res.Rows = out
		res.Count = len(out)
		res.Msg = fmt.Sprintf("%d points", len(out))
	case "name":
		// Teleport char (online live, offline via store position) to a
		// named point. ?name=<char>&to=<point>
		charName := strings.TrimSpace(q.Get("name"))
		to := strings.TrimSpace(q.Get("to"))
		p, ok := gmTelePts[to]
		if charName == "" || !ok {
			res.OK, res.Msg = false, "usage: op=name&name=<char>&to=<point>"
			break
		}
		msg := s.gmMoveChar(charName, p.Space, p.X, p.Y, p.Z, "tele name "+to)
		res.OK = true
		res.Msg = msg
	case "home":
		// $home homebind: bind the char's home to its current position
		// ( TrinityCore .tele homebind parity ). Online: e.Home + store pos;
		// offline: store pos = point coords.
		charName := strings.TrimSpace(q.Get("name"))
		if charName == "" {
			res.OK, res.Msg = false, "usage: op=home&name=<char>"
			break
		}
		if e := s.findEntryByName(charName); e != nil {
			e.Home = e.Pos
			s.gmStoreCharPos(e)
			slog.Printf("GM homebind %q → %.1f,%.1f,%.1f space=%d", charName, e.Pos[0], e.Pos[1], e.Pos[2], e.SpaceID)
			res.OK = true
			res.Msg = fmt.Sprintf("homebound %s at %.1f,%.1f,%.1f (space %d)", charName, e.Pos[0], e.Pos[1], e.Pos[2], e.SpaceID)
			break
		}
		// Offline: homebind to a named point if given (?to=), else fail.
		if to := strings.TrimSpace(q.Get("to")); to != "" {
			if p, ok := gmTelePts[to]; ok {
				msg := s.gmMoveChar(charName, p.Space, p.X, p.Y, p.Z, "home offline")
				res.OK = true
				res.Msg = msg
				break
			}
		}
		res.OK, res.Msg = false, "char offline and no ?to= point given"
	case "go":
		// go creature <guid|name|entry> | go area <space> <x> <y> <z>
		target := strings.ToLower(q.Get("target"))
		charName := strings.TrimSpace(q.Get("name"))
		if charName == "" {
			res.OK, res.Msg = false, "usage: op=go&target=creature|area&name=<char>&..."
			break
		}
		switch target {
		case "creature", "":
			mon := s.gmFindMonster(q.Get("guid"), q.Get("creature"), q.Get("entry"))
			if mon == nil {
				res.OK, res.Msg = false, "no monster matching guid/name/entry"
				break
			}
			msg := s.gmMoveChar(charName, 0, mon.Pos[0], mon.Pos[1], mon.Pos[2], "go creature "+mon.Name)
			res.OK = true
			res.Msg = msg + fmt.Sprintf(" (eid=%d no=%d)", mon.EID, mon.MonsterNo)
		case "area":
			space, _ := strconv.ParseUint(q.Get("space"), 10, 32)
			var x, y, z float64
			fmt.Sscanf(q.Get("x"), "%f", &x)
			fmt.Sscanf(q.Get("y"), "%f", &y)
			fmt.Sscanf(q.Get("z"), "%f", &z)
			msg := s.gmMoveChar(charName, uint32(space), x, y, z, "go area")
			res.OK = true
			res.Msg = msg
		default:
			res.OK, res.Msg = false, "usage: op=go&target=creature|area"
		}
	case "summon":
		// summon <char> [toGM=<gmchar>] — move char onto the GM (default:
		// first online char w/ a session that is not the target). Offline
		// chars get the GM position persisted (applies on next login).
		charName := strings.TrimSpace(q.Get("name"))
		if charName == "" {
			res.OK, res.Msg = false, "usage: op=summon&name=<char>[&gm=<gmchar>]"
			break
		}
		gmName := strings.TrimSpace(q.Get("gm"))
		gm := s.findEntryByName(gmName)
		if gm == nil {
			for _, e := range s.worldValues() {
				if e != nil && e.Sess != nil && e.Name != "" && e.Name != charName {
					gm = e
					break
				}
			}
		}
		if gm == nil {
			res.OK, res.Msg = false, "no GM anchor online (pass &gm=<char>)"
			break
		}
		msg := s.gmMoveChar(charName, gm.SpaceID, gm.Pos[0], gm.Pos[1], gm.Pos[2], "summon → "+gm.Name)
		res.OK = true
		res.Msg = msg
	case "appear":
		// appear <char> <x> <y> <z> [space=] — char appears at coords
		// (offline-capable: store position).
		charName := strings.TrimSpace(q.Get("name"))
		if charName == "" {
			res.OK, res.Msg = false, "usage: op=appear&name=&x=&y=&z=&space="
			break
		}
		space, _ := strconv.ParseUint(q.Get("space"), 10, 32)
		var x, y, z float64
		fmt.Sscanf(q.Get("x"), "%f", &x)
		fmt.Sscanf(q.Get("y"), "%f", &y)
		fmt.Sscanf(q.Get("z"), "%f", &z)
		msg := s.gmMoveChar(charName, uint32(space), x, y, z, "appear")
		res.OK = true
		res.Msg = msg
	default:
		res.OK = false
		res.Msg = "usage: op=add|del|list|name|home|go|summon|appear"
	}
	gmWriteJSON(w, res)
}

// gmMoveChar moves a char to space/x/y/z. Online: live move (world rekey on
// space change, pos broadcast, forcedPosition push). Offline: store position
// update (applies on next world entry). Returns a human msg.
func (s *Server) gmMoveChar(name string, space uint32, x, y, z float64, why string) string {
	if e := s.findEntryByName(name); e != nil {
		spaceChanged := space > 0 && uint32(space) != e.SpaceID
		oldSpace := e.SpaceID
		if spaceChanged {
			oldKey := e.Key
			// G12: drop the old-space entities from this client first (zword space
			// change = leave old space batch + enter new space).
			if e.Sess != nil {
				var leaves []uint32
				for _, o := range s.worldValues() {
					if o == e || o.SpaceID != oldSpace {
						continue
					}
					leaves = append(leaves, uint32(o.WireEID))
				}
				if len(leaves) > 0 {
					s.rawSend(e.Sess, protocol.BuildLeaveAoIBatch(leaves, 0, 0, 0))
				}
			}
			e.SpaceID = uint32(space)
			e.Key = fmt.Sprintf("%d/%d", e.SpaceID, e.EID)
			s.worldDelete(oldKey)
			s.worldSet(e.Key, e)
		}
		e.Pos = [3]float64{x, y, z}
		e.Home = e.Pos
		if e.Sess != nil {
			e.Sess.EnterPos = e.Pos
			e.Sess.HasEnterPos = true
		}
		s.aoiBroadcastPos(e)
		s.gmPushForcedPosition(e)
		s.gmStoreCharPos(e)
		if spaceChanged {
			// G12: re-enter the new space so the client receives createEntity for
			// the new space's monsters/NPCs (aoiEnter delivers same-space entries
			// within aoiR2), and re-add the player to the interest grid at the new
			// pos/space so grid reconcile fires enter events too.
			s.aoiEnter(e)
			if s.grid != nil {
				s.grid.noteCreated(e)
			}
			slog.Printf("GM space change %q: space %d -> %d, re-entered (leave+enter+grid re-add)", name, oldSpace, e.SpaceID)
		}
		slog.Printf("GM move %q → space=%d %.1f,%.1f,%.1f (%s)", name, e.SpaceID, x, y, z, why)
		return fmt.Sprintf("moved %s → space=%d pos=%.1f,%.1f,%.1f (online)", name, e.SpaceID, x, y, z)
	}
	// Offline path.
	if s.Store == nil {
		return "char offline and no store"
	}
	c, err := s.Store.FindCharacterByNameGlobal(name)
	if err != nil || c == nil {
		return "char not found: " + name
	}
	if space > 0 {
		c.SpaceID = space
	}
	c.PosX, c.PosY, c.PosZ = x, y, z
	db := s.storeDB()
	if db == nil {
		return "char offline, no db"
	}
	if _, err := db.Exec(`UPDATE characters SET posX=?, posY=?, posZ=?, spaceID=? WHERE id=?`,
		c.PosX, c.PosY, c.PosZ, c.SpaceID, c.ID); err != nil {
		return "offline move: " + err.Error()
	}
	slog.Printf("GM move(offline) %q → space=%d %.1f,%.1f,%.1f (%s)", name, c.SpaceID, x, y, z, why)
	return fmt.Sprintf("moved %s → space=%d pos=%.1f,%.1f,%.1f (offline, applies next login)", name, c.SpaceID, x, y, z)
}

func (s *Server) gmStoreCharPos(e *aoiEntry) {
	if s.Store == nil || e.Sess == nil {
		return
	}
	db := s.storeDB()
	if db == nil {
		return
	}
	id := e.Sess.CharDBID
	if id == 0 {
		return
	}
	_, _ = db.Exec(`UPDATE characters SET posX=?, posY=?, posZ=?, spaceID=?, savedAt=? WHERE id=?`,
		e.Pos[0], e.Pos[1], e.Pos[2], e.SpaceID, time.Now().UTC().Format("2006-01-02T15:04:05Z"), id)
}

// gmPushForcedPosition sends the 36B forcedPosition frame (method from the
// forcedPosID knob, same as sendForcedPositionSelfID) so the client snaps
// without a full re-entry.
func (s *Server) gmPushForcedPosition(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	method := int64(s.forcedPosID)
	if method <= 0 {
		method = -1 // ciID("forcedPosition", glob.forcedPosDef=0x34)
	}
	s.rawSend(e.Sess, protocol.BuildForcedPosition(uint32(e.WireEID),
		uint32(e.Pos[0]*100), uint32(e.Pos[2]*100), float32(e.Pos[1]),
		0, 0, 0, 0, 0, sessKeyOf(e.Sess), 0, uint64(method)))
}

// gmFindMonster resolves a live monster by EID (guid), name, or MonsterNo
// (entry). Binary truth: monsters map @ server_entity.go:15.
func (s *Server) gmFindMonster(guidStr, nameStr, entryStr string) *monsterRec {
	monstersMu.RLock()
	defer monstersMu.RUnlock()
	if guidStr != "" {
		if eid, err := strconv.Atoi(guidStr); err == nil {
			if m := monsters[int32(eid)]; m != nil {
				return m
			}
		}
	}
	if entryStr != "" {
		if no, err := strconv.Atoi(entryStr); err == nil {
			for _, m := range monsters {
				if m.MonsterNo == no && !m.Dead {
					return m
				}
			}
		}
	}
	if nameStr != "" {
		for _, m := range monsters {
			if m.Name == nameStr && !m.Dead {
				return m
			}
		}
	}
	return nil
}

// ---- todo-live-teleport revival: /tmp/tx2_teleport watch → forcedPosition ----
//
// BW-CKS claim todo-live-teleport (parked 2026-11-11, revived per Plan v2
// Task 7): dial watched /tmp/tx2_teleport and wrote "x,y,z" to force a
// position. The Go cluster owns the world now, so the SERVER watches the
// file: any write applies the position to the named char (or all online
// chars when no name is given) and pushes forcedPosition.
//
// File formats accepted:
//
//	"name x,y,z"          → char x,y,z
//	"x,y,z"               → all online chars
//	{"name":..,"x":..,"y":..,"z":..,"space":..}  (JSON)
var gmTeleWatchOnce sync.Once

func (s *Server) gmTeleportFileWatchStart() {
	gmTeleWatchOnce.Do(func() {
		go s.gmTeleportFileWatch()
	})
}

func (s *Server) gmTeleportFileWatch() {
	path := config.EnvStr("TW2_TELEPORT_FILE", "/tmp/tx2_teleport")
	var lastText string
	for {
		b, err := os.ReadFile(path)
		if err == nil {
			text := strings.TrimSpace(string(b))
			if text != "" && text != lastText {
				lastText = text
				s.gmApplyTeleportFile(text)
			}
		}
		time.Sleep(400 * time.Millisecond)
	}
}

func (s *Server) gmApplyTeleportFile(text string) {
	// JSON form?
	if strings.HasPrefix(text, "{") {
		var p struct {
			Name  string  `json:"name"`
			X     float64 `json:"x"`
			Y     float64 `json:"y"`
			Z     float64 `json:"z"`
			Space uint32  `json:"space"`
		}
		if json.Unmarshal([]byte(text), &p) == nil {
			s.gmTeleportApplyOne(p.Name, p.Space, p.X, p.Y, p.Z, "teleport-file")
			return
		}
	}
	// "name x,y,z" or "x,y,z"
	fields := strings.Fields(text)
	var charName string
	coordStr := text
	if len(fields) >= 2 && !strings.Contains(fields[0], ",") {
		charName = fields[0]
		coordStr = strings.Join(fields[1:], " ")
	}
	coordStr = strings.TrimPrefix(coordStr, "=")
	parts := strings.Split(coordStr, ",")
	if len(parts) < 3 {
		slog.Printf("GM teleport-file: bad content %q", text)
		return
	}
	var x, y, z float64
	fmt.Sscanf(parts[0], "%f", &x)
	fmt.Sscanf(parts[1], "%f", &y)
	fmt.Sscanf(parts[2], "%f", &z)
	s.gmTeleportApplyOne(charName, 0, x, y, z, "teleport-file")
}

// gmNameCandidates returns the match forms of a char name: as given plus
// the GBK byte encoding (wire names ride GBK; watch files may be UTF-8).
func gmNameCandidates(name string) []string {
	out := []string{name}
	if b, err := textenc.EncodeGBK(name); err == nil && len(b) > 0 {
		s := string(b)
		if s != name {
			out = append(out, s)
		}
	}
	return out
}

func (s *Server) gmTeleportApplyOne(charName string, space uint32, x, y, z float64, why string) {
	applied := 0
	cands := gmNameCandidates(charName)
	for _, e := range s.worldValues() {
		if e == nil || e.Sess == nil {
			continue
		}
		if charName != "" {
			match := false
			for _, c := range cands {
				if e.Name == c {
					match = true
					break
				}
			}
			if !match {
				continue
			}
		}
		if space > 0 {
			e.SpaceID = space
		}
		e.Pos = [3]float64{x, y, z}
		e.Sess.EnterPos = e.Pos
		e.Sess.HasEnterPos = true
		s.aoiBroadcastPos(e)
		s.gmPushForcedPosition(e)
		applied++
	}
	slog.Printf("GM teleport-file applied to %d chars (name=%q pos=%.1f,%.1f,%.1f %s)", applied, charName, x, y, z, why)
}

// ============================================================== 4. modify ==

// gmSpeedMuls holds per-char run/swim speed multipliers (0.1–50x, TrinityCore
// .modify speed parity). The wire push is BuildSpeedPropUpdate u16 percent.
var gmSpeedMuls = struct {
	sync.Mutex
	m map[string][2]float64 // run, swim
}{m: map[string][2]float64{}}

type gmModifyResult struct {
	OK    bool   `json:"ok"`
	Msg   string `json:"msg"`
	Name  string `json:"name"`
	Online bool  `json:"online"`
}

func (s *Server) gmModifyHandler(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	name := strings.TrimSpace(q.Get("name"))
	if name == "" {
		gmWriteJSON(w, gmModifyResult{OK: false, Msg: "missing name"})
		return
	}
	gmWriteJSON(w, s.gmModify(name, q))
}

func (s *Server) gmModify(name string, q mapValues) gmModifyResult {
	res := gmModifyResult{OK: true, Name: name}
	intOpt := func(k string) (int, bool) {
		if v := q.Get(k); v != "" {
			n, err := strconv.Atoi(v)
			return n, err == nil
		}
		return 0, false
	}
	flotOpt := func(k string) (float64, bool) {
		if v := q.Get(k); v != "" {
			f, err := strconv.ParseFloat(v, 64)
			return f, err == nil
		}
		return 0, false
	}

	e := s.findEntryByName(name)
	if e != nil {
		res.Online = true
		var done []string
		if hp, ok := intOpt("hp"); ok {
			e.HP = hp
			if e.Sess != nil {
				s.rawSend(e.Sess, protocol.BuildEntityProperty(uint32(e.WireEID), 0x25, u32le(uint32(max1(hp, 0))), 0, 0, 0))
			}
			done = append(done, fmt.Sprintf("hp=%d", hp))
		}
		if sp, ok := intOpt("sp"); ok {
			e.SP = sp
			if e.Sess != nil {
				s.rawSend(e.Sess, protocol.BuildEntityProperty(uint32(e.WireEID), 0x26, u32le(uint32(max1(sp, 0))), 0, 0, 0))
			}
			done = append(done, fmt.Sprintf("sp=%d", sp))
		}
		if pp, ok := intOpt("pp"); ok {
			e.PP = pp
			if e.Sess != nil {
				s.rawSend(e.Sess, protocol.BuildEntityProperty(uint32(e.WireEID), 0x27, u16le(uint16(max1(pp, 0))), 0, 0, 0))
			}
			s.gmSaveCharCol(e, "pp", pp)
			done = append(done, fmt.Sprintf("pp=%d", pp))
		}
		if money, ok := intOpt("money"); ok {
			e.Cash = money // cash 0x58 wire: BuildCashPropUpdate
			if e.Sess != nil {
				s.rawSend(e.Sess, protocol.BuildCashPropUpdate(uint32(max1(money, 0)), 0, 0, 0))
			}
			s.gmSaveCharCol(e, "cash", money)
			done = append(done, fmt.Sprintf("money=%d", money))
		}
		if run, ok := flotOpt("run"); ok {
			run = clampSpeedMul(run)
			gmSpeedMuls.Lock()
			cur := gmSpeedMuls.m[name]
			gmSpeedMuls.m[name] = [2]float64{run, cur[1]}
			gmSpeedMuls.Unlock()
			s.gmPushSpeed(e)
			done = append(done, fmt.Sprintf("run=%.2fx", run))
		}
		if swim, ok := flotOpt("swim"); ok {
			swim = clampSpeedMul(swim)
			gmSpeedMuls.Lock()
			cur := gmSpeedMuls.m[name]
			gmSpeedMuls.m[name] = [2]float64{cur[0], swim}
			gmSpeedMuls.Unlock()
			s.gmPushSpeed(e)
			done = append(done, fmt.Sprintf("swim=%.2fx", swim))
		}
		if fac, ok := intOpt("faction"); ok {
			// TW2 has no faction table; School is the closest recovered
			// camp/class id (store characters.school).
			e.School = fac
			s.gmSaveCharCol(e, "school", fac)
			s.pushAspectForce(e) // 0xE0 attr re-push (Wave 1 G16 path)
			done = append(done, fmt.Sprintf("faction(school)=%d", fac))
		}
		if attrs, ok := gmModifyAttrs(q); ok {
			e.AttribAdd = attrs
			s.gmSaveCharAttrib(e)
			pkt := s.buildAvatarPropUpdate0E0(e)
			s.rawSend(e.Sess, pkt)
			s.broadcastToViewersOfPlayer(e, pkt)
			done = append(done, fmt.Sprintf("attr=str%d con%d dex%d iq%d vit%d pow%d",
				attrs[0], attrs[1], attrs[2], attrs[3], attrs[4], attrs[5]))
		}
		if len(done) == 0 {
			res.Msg = "nothing set (pass hp/sp/pp/money/run/swim/faction/str/con/dex/iq/vit/pow)"
			return res
		}
		s.persistRoleData(e, "gm")
		res.Msg = "modify " + name + ": " + strings.Join(done, " ")
		slog.Printf("GM modify %q online: %s", name, res.Msg)
		return res
	}

	// Offline path — store columns only.
	msg := s.gmModifyOffline(name, q, intOpt, flotOpt)
	if strings.HasPrefix(msg, "char not found") || strings.HasPrefix(msg, "char offline") || strings.HasPrefix(msg, "no db") {
		res.OK = false
	}
	res.Msg = msg
	slog.Printf("GM modify %q offline: %s", name, msg)
	return res
}

type mapValues = url.Values

func clampSpeedMul(f float64) float64 {
	if f < 0.1 {
		return 0.1
	}
	if f > 50 {
		return 50
	}
	return f
}

// gmPushSpeed pushes the run/swim multiplier as BuildSpeedPropUpdate
// (u16 percent each, same shape as pushSpeed server_sync.go:758).
func (s *Server) gmPushSpeed(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	gmSpeedMuls.Lock()
	rs := gmSpeedMuls.m[e.Name]
	gmSpeedMuls.Unlock()
	run, swim := rs[0], rs[1]
	if run <= 0 {
		run = 1
	}
	if swim <= 0 {
		swim = run
	}
	s.rawSend(e.Sess, protocol.BuildSpeedPropUpdate(uint32(e.WireEID),
		uint16(min1(int(run*100), 65535)), uint16(min1(int(swim*100), 65535)), 100, 0, 0))
}

func min1(a, b int) int {
	if a < b {
		return a
	}
	return b
}

func gmModifyAttrs(q mapValues) ([6]int, bool) {
	keys := [6]string{"str", "con", "dex", "iq", "vit", "pow"}
	var out [6]int
	any := false
	for i, k := range keys {
		if v := q.Get(k); v != "" {
			if n, err := strconv.Atoi(v); err == nil {
				out[i] = n
				any = true
			}
		}
	}
	return out, any
}

func (s *Server) gmSaveCharCol(e *aoiEntry, col string, val int) {
	db := s.storeDB()
	if db == nil || e.Sess == nil || e.Sess.CharDBID == 0 {
		return
	}
	_, _ = db.Exec(`UPDATE characters SET `+col+` = ? WHERE id = ?`, val, e.Sess.CharDBID)
}

func (s *Server) gmSaveCharAttrib(e *aoiEntry) {
	if s.Store == nil {
		return
	}
	c := roleToCharacter(e)
	_ = s.Store.SaveCharacterAttrib(c)
}

func (s *Server) gmModifyOffline(name string, q mapValues, intOpt func(string) (int, bool), flotOpt func(string) (float64, bool)) string {
	if s.Store == nil {
		return "char offline and no store"
	}
	c, err := s.Store.FindCharacterByNameGlobal(name)
	if err != nil || c == nil {
		return "char not found: " + name
	}
	db := s.storeDB()
	if db == nil {
		return "no db"
	}
	var done []string
	setCol := func(col string, v any) {
		_, err := db.Exec(`UPDATE characters SET `+col+` = ? WHERE id = ?`, v, c.ID)
		if err == nil {
			done = append(done, fmt.Sprintf("%s=%v", col, v))
		}
	}
	if hp, ok := intOpt("hp"); ok {
		c.HP = hp
		setCol("hp", hp)
	}
	if sp, ok := intOpt("sp"); ok {
		c.SP = sp
		setCol("sp", sp)
	}
	if pp, ok := intOpt("pp"); ok {
		c.PP = pp
		setCol("pp", pp)
	}
	if money, ok := intOpt("money"); ok {
		c.Cash = money
		setCol("cash", money)
	}
	if fac, ok := intOpt("faction"); ok {
		c.School = fac
		setCol("school", fac)
	}
	if run, ok := flotOpt("run"); ok {
		gmSpeedMuls.Lock()
		gmSpeedMuls.m[name] = [2]float64{clampSpeedMul(run), gmSpeedMuls.m[name][1]}
		gmSpeedMuls.Unlock()
		done = append(done, fmt.Sprintf("run=%.2fx(mem)", run))
	}
	if swim, ok := flotOpt("swim"); ok {
		gmSpeedMuls.Lock()
		cur := gmSpeedMuls.m[name]
		gmSpeedMuls.m[name] = [2]float64{cur[0], clampSpeedMul(swim)}
		gmSpeedMuls.Unlock()
		done = append(done, fmt.Sprintf("swim=%.2fx(mem)", swim))
	}
	if attrs, ok := gmModifyAttrs(q); ok {
		c.AttribAdd = attrs
		if err := s.Store.SaveCharacterAttrib(c); err == nil {
			done = append(done, "attr set")
		}
	}
	if len(done) == 0 {
		return "nothing set"
	}
	return "offline modify " + name + ": " + strings.Join(done, " ")
}

// =============================================================== 5. skill ====

type gmSkillT1Result struct {
	OK    bool             `json:"ok"`
	Msg   string           `json:"msg"`
	Op    string           `json:"op"`
	Name  string           `json:"name,omitempty"`
	Rows  []map[string]any `json:"rows,omitempty"`
}

func (s *Server) gmSkillT1Handler(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	op := strings.ToLower(q.Get("op"))
	if op == "" {
		op = "auras"
	}
	name := strings.TrimSpace(q.Get("name"))
	res := gmSkillT1Result{Op: op, Name: name}
	e := s.findEntryByName(name)
	switch op {
	case "setskill":
		id, _ := strconv.Atoi(q.Get("id"))
		if id <= 0 {
			res.OK, res.Msg = false, "usage: op=setskill&name=&id=&level=|max"
			break
		}
		lvlStr := strings.ToLower(q.Get("level"))
		lv := 0
		if lvlStr == "max" || lvlStr == "" {
			if sk, ok := skilldata.Get(id); ok && len(sk.Levels) > 0 {
				lv = len(sk.Levels)
			} else {
				lv = 1
			}
		} else {
			lv, _ = strconv.Atoi(lvlStr)
		}
		if lv < 1 {
			lv = 1
		}
		if e == nil {
			// Offline: persist into the store skill columns.
			res.OK, res.Msg = s.gmSetSkillOffline(name, id, lv)
			break
		}
		found := false
		for _, sid := range e.Skills {
			if sid == id {
				found = true
				break
			}
		}
		if !found {
			e.Skills = append(e.Skills, id)
		}
		if e.SkillData.States == nil {
			e.SkillData.States = map[int]store.SkillState{}
		}
		e.SkillData.States[id] = store.SkillState{Level: lv}
		if e.Sess != nil {
			s.rawSend(e.Sess, protocol.BuildSkillsUpdate(uint32(e.WireEID), uint16(len(e.Skills)), 0, nil, 0, 0))
		}
		s.saveSkills(e)
		s.saveSkillData(e)
		slog.Printf("GM setskill %q id=%d lv=%d (skills=%d)", name, id, lv, len(e.Skills))
		res.OK = true
		res.Msg = fmt.Sprintf("skill %d → level %d for %s (total %d)", id, lv, name, len(e.Skills))
	case "cooldown":
		// Clear all cooldown state (TrinityCore .cooldown clear).
		if e == nil {
			res.OK, res.Msg = false, "char not online (cooldowns are runtime state)"
			break
		}
		e.ItemCoolUntil = map[int]int64{}
		e.CommonCoolUntil = map[[2]int]int64{}
		e.ProgressUntil = 0
		slog.Printf("GM cooldown clear %q", name)
		res.OK = true
		res.Msg = "cooldowns cleared for " + name
	case "learnall":
		all := skilldata.All()
		if e == nil {
			res.OK, res.Msg = false, "char not online"
			break
		}
		have := map[int]bool{}
		for _, sid := range e.Skills {
			have[sid] = true
		}
		added := 0
		if e.SkillData.States == nil {
			e.SkillData.States = map[int]store.SkillState{}
		}
		for _, sk := range all {
			lv := len(sk.Levels)
			if lv < 1 {
				lv = 1
			}
			if !have[sk.ID] {
				e.Skills = append(e.Skills, sk.ID)
				added++
			}
			e.SkillData.States[sk.ID] = store.SkillState{Level: lv}
		}
		if e.Sess != nil {
			s.rawSend(e.Sess, protocol.BuildSkillsUpdate(uint32(e.WireEID), uint16(len(e.Skills)), 0, nil, 0, 0))
		}
		s.saveSkills(e)
		s.saveSkillData(e)
		slog.Printf("GM learnall %q +%d (total %d)", name, added, len(e.Skills))
		res.OK = true
		res.Msg = fmt.Sprintf("learned all: +%d new, %d total skills for %s", added, len(e.Skills), name)
	case "combatstop":
		if e == nil {
			res.OK, res.Msg = false, "char not online"
			break
		}
		e.CombatOn = false
		e.CombatTarget = 0
		slog.Printf("GM combatstop %q", name)
		res.OK = true
		res.Msg = "combat stopped for " + name
	case "auras":
		// state/buff listing: monster souls (state channel) + skill states
		// + combat/dead flags (TrinityCore .aura list parity).
		var rows []map[string]any
		if e == nil {
			// offline: souls from store
			if s.Store != nil {
				if c, err := s.Store.FindCharacterByNameGlobal(name); err == nil && c != nil {
					for _, sl := range c.Souls.List {
						rows = append(rows, map[string]any{"kind": "soul", "slot": sl.Slot, "proto": sl.Prototype, "power": sl.Power, "ttl": sl.TTL})
					}
				}
			}
			res.Rows = rows
			res.OK = true
			res.Msg = fmt.Sprintf("%d aura rows (offline) for %s", len(rows), name)
			break
		}
		for _, sv := range e.Souls {
			rows = append(rows, map[string]any{"kind": "soul", "slot": sv.Index, "proto": sv.Prototype, "power": sv.Power, "ttl": sv.TTL})
		}
		for id, st := range e.SkillData.States {
			rows = append(rows, map[string]any{"kind": "skillstate", "id": id, "level": st.Level})
		}
		rows = append(rows, map[string]any{"kind": "flag", "combat": e.CombatOn, "dead": e.Dead, "henshin": e.Henshin})
		res.Rows = rows
		res.OK = true
		res.Msg = fmt.Sprintf("%d aura rows for %s", len(rows), name)
	default:
		res.OK = false
		res.Msg = "usage: op=setskill|cooldown|learnall|combatstop|auras"
	}
	gmWriteJSON(w, res)
}

func (s *Server) gmSetSkillOffline(name string, id, lv int) (bool, string) {
	if s.Store == nil {
		return false, "char offline and no store"
	}
	c, err := s.Store.FindCharacterByNameGlobal(name)
	if err != nil || c == nil {
		return false, "char not found: " + name
	}
	found := false
	for _, sid := range c.Skills {
		if sid == id {
			found = true
			break
		}
	}
	if !found {
		c.Skills = append(c.Skills, id)
	}
	if c.SkillData.States == nil {
		c.SkillData.States = map[int]store.SkillState{}
	}
	c.SkillData.States[id] = store.SkillState{Level: lv}
	if err := s.Store.SaveCharacterSkills(c); err != nil {
		return false, "save skills: " + err.Error()
	}
	if err := s.Store.SaveCharacterSkillData(c); err != nil {
		slog.Printf("GM setskill offline %q skilldata save: %v", name, err)
	}
	return true, fmt.Sprintf("offline: skill %d → level %d for %s (total %d)", id, lv, name, len(c.Skills))
}

// ============================================================== 6. server ====

func (s *Server) gmAnnounceHandler(w http.ResponseWriter, r *http.Request) {
	msg := r.URL.Query().Get("msg")
	if msg == "" {
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "missing msg"})
		return
	}
	n := 0
	for _, e := range s.worldValues() {
		if e == nil || e.Sess == nil {
			continue
		}
		s.rawSend(e.Sess, mailNoticeFrame("【公告】", msg))
		n++
	}
	slog.Printf("GM announce → %d chars: %q", n, msg)
	gmWriteJSON(w, map[string]any{"ok": true, "msg": fmt.Sprintf("announce sent to %d chars", n), "sent": n})
}

// gmNotifyHandler: notify every ONLINE GM (channel-16 whitelist) with a
// 0x93 chat_to_gm frame — TrinityCore .announce gm-side parity.
func (s *Server) gmNotifyHandler(w http.ResponseWriter, r *http.Request) {
	msg := r.URL.Query().Get("msg")
	if msg == "" {
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "missing msg"})
		return
	}
	n := 0
	var who []string
	for _, ss := range s.sessionsSnapshot() {
		ident := gmAuthorise(ss.Account)
		if !ident.IsGM {
			continue
		}
		eid := uint32(0)
		if e := s.entryOfSession(ss); e != nil {
			eid = uint32(e.WireEID)
		}
		s.rawSend(ss, protocol.BuildChatToGM(eid, "[GM通知] "+msg))
		who = append(who, ss.Account)
		n++
	}
	slog.Printf("GM notify → %d GMs: %q", n, msg)
	gmWriteJSON(w, map[string]any{"ok": true, "msg": fmt.Sprintf("gmnotify sent to %d GMs", n), "sent": n, "who": who})
}

// gmShowAreaHandler: reveal the map — resend BuildSpaceData for the char's
// space (same frame the fpos scan uses, server_space.go) + detailedPosition.
func (s *Server) gmShowAreaHandler(w http.ResponseWriter, r *http.Request) {
	name := r.URL.Query().Get("name")
	e := s.findEntryByName(name)
	if e == nil || e.Sess == nil {
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "char not online: " + name})
		return
	}
	geoPath := config.EnvStr("TW2_GEO_PATH", "universes/eg/zy")
	var entries [16]uint32
	s.rawSend(e.Sess, protocol.BuildSpaceData(e.SpaceID, 0, 0, 0, 0, entries, geoPath, 0, 0))
	s.aoiBroadcastPos(e)
	slog.Printf("GM showarea %q space=%d geo=%s", name, e.SpaceID, geoPath)
	gmWriteJSON(w, map[string]any{"ok": true, "msg": fmt.Sprintf("showarea space=%d sent to %s", e.SpaceID, name), "space": e.SpaceID})
}

// gmLookupHandler: lookup area/tele/char by query — TrinityCore .lookup
// parity over the GM named-teleport list + zone roster + online chars.
func (s *Server) gmLookupHandler(w http.ResponseWriter, r *http.Request) {
	qs := strings.ToLower(strings.TrimSpace(r.URL.Query().Get("q")))
	kind := strings.ToLower(r.URL.Query().Get("kind")) // tele|zone|char|"" = all
	out := map[string]any{"ok": true, "q": qs}
	if kind == "" || kind == "tele" {
		gmTeleMu.Lock()
		gmTeleLoadLocked()
		var rows []gmTelePoint
		for _, p := range gmTelePts {
			if qs == "" || strings.Contains(strings.ToLower(p.Name), qs) || strings.Contains(strings.ToLower(p.Group), qs) {
				rows = append(rows, p)
			}
		}
		gmTeleMu.Unlock()
		out["teles"] = rows
		out["teleCount"] = len(rows)
	}
	if kind == "" || kind == "zone" {
		var rows []map[string]any
		for _, z := range LoadZones() {
			if qs == "" || strings.Contains(strings.ToLower(z.Name), qs) {
				rows = append(rows, map[string]any{"no": z.No, "name": z.Name, "space": z.Space, "addr": z.Address()})
			}
		}
		out["zones"] = rows
	}
	if kind == "" || kind == "char" {
		var rows []map[string]any
		for _, e := range s.worldValues() {
			if e == nil || e.Sess == nil || e.Name == "" {
				continue
			}
			if qs == "" || strings.Contains(strings.ToLower(e.Name), qs) {
				rows = append(rows, map[string]any{"name": e.Name, "space": e.SpaceID, "x": e.Pos[0], "y": e.Pos[1], "z": e.Pos[2], "lv": e.Level})
			}
		}
		out["chars"] = rows
	}
	gmWriteJSON(w, out)
}

// ==================================================== channel-16 glue ====

// gmTier1Chat dispatches the Task 7 channel-16 commands (called from
// gmExecuteChat). Returns (handled, ok, msg).
func (s *Server) gmTier1Chat(e *aoiEntry, cmd string, args []string) (bool, bool, string) {
	switch cmd {
	case "modify":
		if len(args) < 2 || e == nil {
			return true, false, "usage: modify <hp|sp|pp|money|run|swim|faction|str|con|dex|iq|vit|pow> <value> [more k v...]"
		}
		q := mapValues{}
		q["name"] = []string{e.Name}
		for i := 0; i+1 < len(args); i += 2 {
			q[strings.ToLower(args[i])] = []string{args[i+1]}
		}
		res := s.gmModify(e.Name, q)
		return true, res.OK, res.Msg
	case "setskill":
		if len(args) < 1 || e == nil {
			return true, false, "usage: setskill <id> [level|max]"
		}
		id, err := strconv.Atoi(args[0])
		if err != nil {
			return true, false, "setskill: bad id"
		}
		lv := 0
		if len(args) >= 2 && strings.ToLower(args[1]) != "max" {
			lv, _ = strconv.Atoi(args[1])
		}
		if lv <= 0 {
			if sk, ok := skilldata.Get(id); ok && len(sk.Levels) > 0 {
				lv = len(sk.Levels)
			} else {
				lv = 1
			}
		}
		found := false
		for _, sid := range e.Skills {
			if sid == id {
				found = true
				break
			}
		}
		if !found {
			e.Skills = append(e.Skills, id)
		}
		if e.SkillData.States == nil {
			e.SkillData.States = map[int]store.SkillState{}
		}
		e.SkillData.States[id] = store.SkillState{Level: lv}
		s.rawSend(e.Sess, protocol.BuildSkillsUpdate(uint32(e.WireEID), uint16(len(e.Skills)), 0, nil, 0, 0))
		s.saveSkills(e)
		s.saveSkillData(e)
		return true, true, fmt.Sprintf("skill %d → lv %d (total %d)", id, lv, len(e.Skills))
	case "forget":
		// Task 8: ch16 forget — "forget all" or "forget <slot>,<col>"
		// routes through the zword-ported onSkillMasterForget{All,One}.
		if e == nil {
			return true, false, "forget: no role"
		}
		if len(args) == 0 {
			return true, false, "usage: forget all | forget <slot>,<col>"
		}
		if strings.ToLower(args[0]) == "all" {
			s.onSkillMasterForgetAll(e.Sess, u32le(0))
			return true, true, fmt.Sprintf("forged all; skills left=%d", len(e.Skills))
		}
		var slot, col int
		if _, err := fmt.Sscanf(args[0], "%d,%d", &slot, &col); err != nil {
			return true, false, "usage: forget <slot>,<col> (e.g. forget 0,0)"
		}
		body := append(u32le(0), byte(slot), byte(col))
		s.onSkillMasterForgetOne(e.Sess, body)
		return true, true, fmt.Sprintf("forget %d,%d done; skills left=%d", slot, col, len(e.Skills))
	case "dak":
		// Task 13: ch16 dak auction commands (list/open/bid/price/income/
		// settle/forceday/force-phase) → server_dak.go dakChat.
		ok, msg := s.dakChat(e, args)
		return true, ok, msg
	case "botdie":
		// Task 8 probe aid: kill a bot's world entry so botStep arms and
		// fires the zword revive path (botArmRevive@0x99d960 -> botRevive@0x99dc20).
		if len(args) < 1 {
			return true, false, "usage: botdie <botname>"
		}
		s.botMu.Lock()
		b := s.bots[args[0]]
		s.botMu.Unlock()
		if b == nil || b.Entry == nil {
			return true, false, "botdie: no such bot " + args[0]
		}
		b.Entry.Dead = true
		b.Entry.DeadAt = time.Now()
		b.ReviveAt = time.Time{}
		slog.Printf("botdie: GM killed bot=%s eid=%d", b.Key, b.Entry.EID)
		return true, true, "bot " + args[0] + " died; revive arms in 12s"
	case "cooldown":
		if e == nil {
			return true, false, "cooldown: no role"
		}
		e.ItemCoolUntil = map[int]int64{}
		e.CommonCoolUntil = map[[2]int]int64{}
		e.ProgressUntil = 0
		return true, true, "cooldowns cleared"
	case "combatstop":
		if e == nil {
			return true, false, "combatstop: no role"
		}
		e.CombatOn = false
		e.CombatTarget = 0
		return true, true, "combat stopped"
	case "auras":
		if e == nil {
			return true, false, "auras: no role"
		}
		var parts []string
		for _, sv := range e.Souls {
			parts = append(parts, fmt.Sprintf("soul#%d proto=%d pw=%d", sv.Index, sv.Prototype, sv.Power))
		}
		for id, st := range e.SkillData.States {
			parts = append(parts, fmt.Sprintf("state %d lv%d", id, st.Level))
		}
		parts = append(parts, fmt.Sprintf("combat=%v dead=%v", e.CombatOn, e.Dead))
		if len(parts) == 0 {
			parts = append(parts, "(none)")
		}
		return true, true, "auras: " + strings.Join(parts, "; ")
	case "announce":
		msg := strings.Join(args, " ")
		if msg == "" {
			return true, false, "usage: announce <msg>"
		}
		n := 0
		for _, oe := range s.worldValues() {
			if oe == nil || oe.Sess == nil {
				continue
			}
			s.rawSend(oe.Sess, mailNoticeFrame("【公告】", msg))
			n++
		}
		return true, true, fmt.Sprintf("announce → %d chars", n)
	case "gmnotify":
		msg := strings.Join(args, " ")
		if msg == "" {
			return true, false, "usage: gmnotify <msg>"
		}
		n := 0
		for _, ss := range s.sessionsSnapshot() {
			if !gmAuthorise(ss.Account).IsGM {
				continue
			}
			eid := uint32(0)
			if oe := s.entryOfSession(ss); oe != nil {
				eid = uint32(oe.WireEID)
			}
			s.rawSend(ss, protocol.BuildChatToGM(eid, "[GM通知] "+msg))
			n++
		}
		return true, true, fmt.Sprintf("gmnotify → %d GMs", n)
	case "showarea":
		if e == nil || e.Sess == nil {
			return true, false, "showarea: no role"
		}
		geoPath := config.EnvStr("TW2_GEO_PATH", "universes/eg/zy")
		var entries [16]uint32
		s.rawSend(e.Sess, protocol.BuildSpaceData(e.SpaceID, 0, 0, 0, 0, entries, geoPath, 0, 0))
		s.aoiBroadcastPos(e)
		return true, true, fmt.Sprintf("showarea space=%d", e.SpaceID)
	case "lookup":
		qs := strings.ToLower(strings.Join(args, " "))
		var parts []string
		gmTeleMu.Lock()
		gmTeleLoadLocked()
		for _, p := range gmTelePts {
			if qs == "" || strings.Contains(strings.ToLower(p.Name), qs) {
				parts = append(parts, fmt.Sprintf("tele %s(sp %d %.0f,%.0f,%.0f)", p.Name, p.Space, p.X, p.Y, p.Z))
			}
		}
		gmTeleMu.Unlock()
		for _, oe := range s.worldValues() {
			if oe == nil || oe.Sess == nil || oe.Name == "" {
				continue
			}
			if qs == "" || strings.Contains(strings.ToLower(oe.Name), qs) {
				parts = append(parts, fmt.Sprintf("char %s(sp %d %.0f,%.0f,%.0f lv%d)", oe.Name, oe.SpaceID, oe.Pos[0], oe.Pos[1], oe.Pos[2], oe.Level))
			}
		}
		if len(parts) == 0 {
			parts = append(parts, "(no matches)")
		}
		return true, true, "lookup: " + strings.Join(parts, "; ")
	case "tele":
		h, m := s.gmTeleChat(e, args)
		return true, h, m
	case "go":
		h, m := s.gmGoChat(e, args)
		return true, h, m
	case "summon":
		if len(args) < 1 {
			return true, false, "usage: summon <char>"
		}
		target := args[0]
		anchor := e
		if anchor == nil {
			return true, false, "summon: no role (anchor)"
		}
		msg := s.gmMoveChar(target, anchor.SpaceID, anchor.Pos[0], anchor.Pos[1], anchor.Pos[2], "chat summon")
		return true, true, msg
	case "appear":
		if len(args) < 4 || e == nil {
			return true, false, "usage: appear <char> <x> <y> <z>"
		}
		var x, y, z float64
		fmt.Sscanf(args[1], "%f", &x)
		fmt.Sscanf(args[2], "%f", &y)
		fmt.Sscanf(args[3], "%f", &z)
		msg := s.gmMoveChar(args[0], e.SpaceID, x, y, z, "chat appear")
		return true, true, msg
	case "acc":
		h, m := s.gmAccChat(args)
		return true, h, m
	case "crename", "cerase", "chacct":
		h, m := s.gmCharOpChat(cmd, args)
		return true, h, m
	}
	return false, false, ""
}

func (s *Server) gmTeleChat(e *aoiEntry, args []string) (bool, string) {
	if len(args) < 1 {
		return false, "usage: tele add|del|list|go <char> <point>|<x> <y> <z>|creature <n>"
	}
	sub := strings.ToLower(args[0])
	gmTeleMu.Lock()
	gmTeleLoadLocked()
	defer gmTeleMu.Unlock()
	switch sub {
	case "list":
		var parts []string
		for _, p := range gmTelePts {
			parts = append(parts, fmt.Sprintf("%s(sp %d %.0f,%.0f,%.0f)", p.Name, p.Space, p.X, p.Y, p.Z))
		}
		if len(parts) == 0 {
			parts = append(parts, "(none)")
		}
		return true, "tele points: " + strings.Join(parts, "; ")
	case "add":
		if len(args) < 5 || e == nil {
			return false, "usage: tele add <name> <x> <y> <z> [space]"
		}
		var x, y, z float64
		fmt.Sscanf(args[2], "%f", &x)
		fmt.Sscanf(args[3], "%f", &y)
		fmt.Sscanf(args[4], "%f", &z)
		space := e.SpaceID
		if len(args) >= 6 {
			space64, _ := strconv.ParseUint(args[5], 10, 32)
			space = uint32(space64)
		}
		gmTelePts[args[1]] = gmTelePoint{Name: args[1], Space: space, X: x, Y: y, Z: z}
		gmTeleSaveLocked()
		return true, fmt.Sprintf("tele point %s saved (sp %d %.0f,%.0f,%.0f)", args[1], space, x, y, z)
	case "del":
		if len(args) < 2 {
			return false, "usage: tele del <name>"
		}
		if _, ok := gmTelePts[args[1]]; !ok {
			return false, "no such point " + args[1]
		}
		delete(gmTelePts, args[1])
		gmTeleSaveLocked()
		return true, "deleted " + args[1]
	case "go":
		// tele go <char> <point> | tele go <char> <x> <y> [z]
		if len(args) < 3 {
			return false, "usage: tele go <char> <point|x> <y> [z]"
		}
		charName := args[1]
		if p, ok := gmTelePts[args[2]]; ok {
			return true, s.gmMoveChar(charName, p.Space, p.X, p.Y, p.Z, "chat tele go")
		}
		var x, y, z float64
		fmt.Sscanf(args[2], "%f", &x)
		fmt.Sscanf(args[3], "%f", &y)
		if len(args) >= 5 {
			fmt.Sscanf(args[4], "%f", &z)
		}
		space := uint32(0)
		if e != nil {
			space = e.SpaceID
		}
		return true, s.gmMoveChar(charName, space, x, y, z, "chat tele go coords")
	case "home":
		if e == nil {
			return false, "home: no role"
		}
		e.Home = e.Pos
		s.gmStoreCharPos(e)
		return true, fmt.Sprintf("homebound at %.1f,%.1f,%.1f (space %d)", e.Pos[0], e.Pos[1], e.Pos[2], e.SpaceID)
	}
	return false, "usage: tele add|del|list|go|home"
}

func (s *Server) gmGoChat(e *aoiEntry, args []string) (bool, string) {
	if len(args) < 2 {
		return false, "usage: go <char> creature <guid|name|entry> | go <char> area <space> <x> <y> <z>"
	}
	charName := args[0]
	what := strings.ToLower(args[1])
	switch what {
	case "creature":
		if len(args) < 3 {
			return false, "usage: go <char> creature <guid|name|entry>"
		}
		mon := s.gmFindMonster(args[2], args[2], args[2])
		if mon == nil {
			return false, "no monster " + args[2]
		}
		return true, s.gmMoveChar(charName, 0, mon.Pos[0], mon.Pos[1], mon.Pos[2], "chat go creature")
	case "area":
		if len(args) < 6 {
			return false, "usage: go <char> area <space> <x> <y> <z>"
		}
		space, _ := strconv.ParseUint(args[2], 10, 32)
		var x, y, z float64
		fmt.Sscanf(args[3], "%f", &x)
		fmt.Sscanf(args[4], "%f", &y)
		fmt.Sscanf(args[5], "%f", &z)
		return true, s.gmMoveChar(charName, uint32(space), x, y, z, "chat go area")
	}
	return false, "usage: go <char> creature|area ..."
}

func (s *Server) gmAccChat(args []string) (bool, string) {
	if len(args) < 1 {
		return false, "usage: acc create|del|lock|unlock|pw <name> [password]"
	}
	sub := strings.ToLower(args[0])
	switch sub {
	case "create":
		if len(args) < 2 {
			return false, "usage: acc create <name> [password]"
		}
		pwd := "gm-created"
		if len(args) >= 3 {
			pwd = args[2]
		}
		if s.Store == nil {
			return false, "no store"
		}
		db := s.storeDB()
		if db == nil {
			return false, "no store db"
		}
		h, err := store.HashPassword(pwd)
		if err != nil {
			return false, "hash: " + err.Error()
		}
		key := strings.ToLower(args[1])
		if _, err := db.Exec(`INSERT INTO accounts(account,credential,password,createdAt) VALUES(?,?,?,?)
			ON CONFLICT(account) DO UPDATE SET credential=excluded.credential, password=excluded.password`,
			key, h, h, time.Now().UTC().Format("2006-01-02T15:04:05Z")); err != nil {
			return false, "create: " + err.Error()
		}
		return true, "account created " + args[1]
	case "del", "delete":
		if len(args) < 2 {
			return false, "usage: acc del <name>"
		}
		db := s.storeDB()
		if db == nil {
			return false, "no store"
		}
		key := strings.ToLower(args[1])
		_, _ = db.Exec(`DELETE FROM characters WHERE lower(account) = ?`, key)
		if _, err := db.Exec(`DELETE FROM accounts WHERE account = ?`, key); err != nil {
			return false, err.Error()
		}
		s.kickCharsLocked(func(ss *session.Session) bool { return strings.ToLower(ss.Account) == key }, "gm acc del")
		gmAccountLockRemove(key)
		return true, "account deleted " + args[1]
	case "lock":
		if len(args) < 2 {
			return false, "usage: acc lock <name>"
		}
		gmAccountLockSet(strings.ToLower(args[1]), true)
		s.kickCharsLocked(func(ss *session.Session) bool { return strings.ToLower(ss.Account) == strings.ToLower(args[1]) }, "gm acc lock")
		return true, "locked " + args[1]
	case "unlock":
		if len(args) < 2 {
			return false, "usage: acc unlock <name>"
		}
		gmAccountLockSet(strings.ToLower(args[1]), false)
		return true, "unlocked " + args[1]
	case "pw", "password":
		if len(args) < 3 {
			return false, "usage: acc pw <name> <password>"
		}
		db := s.storeDB()
		if db == nil {
			return false, "no store"
		}
		h, err := store.HashPassword(args[2])
		if err != nil {
			return false, err.Error()
		}
		key := strings.ToLower(args[1])
		if _, err := db.Exec(`INSERT INTO accounts(account,credential,password,createdAt) VALUES(?,?,?,?)
			ON CONFLICT(account) DO UPDATE SET password=excluded.password, credential=excluded.credential`,
			key, h, h, time.Now().UTC().Format("2006-01-02T15:04:05Z")); err != nil {
			return false, err.Error()
		}
		return true, "password set for " + args[1]
	}
	return false, "usage: acc create|del|lock|unlock|pw"
}

func (s *Server) gmCharOpChat(cmd string, args []string) (bool, string) {
	switch cmd {
	case "crename":
		if len(args) < 2 {
			return false, "usage: crename <old> <new>"
		}
		db := s.storeDB()
		if db == nil {
			return false, "no store"
		}
		hex := gbkHexOf(args[1])
		if _, err := db.Exec(`UPDATE characters SET name = ?, nameHex = ? WHERE name = ?`, args[1], hex, args[0]); err != nil {
			return false, err.Error()
		}
		if e := s.findEntryByName(args[0]); e != nil {
			e.Name = args[1]
			e.NameHex = hex
			if e.Sess != nil {
				e.Sess.Selected = args[1]
			}
		}
		return true, fmt.Sprintf("renamed %s → %s", args[0], args[1])
	case "cerase":
		if len(args) < 1 {
			return false, "usage: cerase <name>"
		}
		db := s.storeDB()
		if db == nil {
			return false, "no store"
		}
		r2, err := db.Exec(`DELETE FROM characters WHERE name = ?`, args[0])
		if err != nil {
			return false, err.Error()
		}
		n, _ := r2.RowsAffected()
		if e := s.findEntryByName(args[0]); e != nil && e.Sess != nil {
			tag := e.Sess.Tag
			s.kickCharsLocked(func(ss *session.Session) bool { return ss.Tag == tag }, "gm cerase")
		}
		return true, fmt.Sprintf("erased %s (rows=%d)", args[0], n)
	case "chacct":
		if len(args) < 2 {
			return false, "usage: chacct <name> <account>"
		}
		db := s.storeDB()
		if db == nil {
			return false, "no store"
		}
		key := strings.ToLower(args[1])
		if _, err := db.Exec(`UPDATE characters SET account = ? WHERE name = ?`, key, args[0]); err != nil {
			return false, err.Error()
		}
		if e := s.findEntryByName(args[0]); e != nil && e.Sess != nil {
			tag := e.Sess.Tag
			s.kickCharsLocked(func(ss *session.Session) bool { return ss.Tag == tag }, "gm chacct")
		}
		return true, fmt.Sprintf("moved %s → %s", args[0], key)
	}
	return false, "unknown charop"
}
