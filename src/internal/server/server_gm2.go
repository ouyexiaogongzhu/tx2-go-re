// server_gm2.go — G9: GM console backend extensions ported from zword
// tw2gm--gmServer.* (mux/gather/mergedChars/mergedSpawned/postOne/
// findByEID/findByName/firstLive/anyLive/writeJSON/accessLog/statusRecorder/
// targetsFromPorts/npcRowSig) + server--__*Server.gmGive/gmNpcApply/
// gmNpcRefresh/gmNpcRows/gmNpcModelsHandler + actCode GM endpoints.
//
// The original tw2gm.exe is a standalone GM proxy: it dials every live
// server's HTTP port (targetsFromPorts over the registry/ports roster),
// gathers /gm/api/* JSON from each (gather + WaitGroup), merges char and
// spawned lists (mergedChars/mergedSpawned), and forwards writes to one
// live target (postOne → firstLive/findByName). The Go reconstruction runs
// the GM inside the server process (gmMux on TW2_HTTP_ADDR); this file adds
// the missing binary endpoints: teleport, ban, mail, zones, worldclock,
// actcode list/grant, npc refresh/models, notice broadcast.
package server

import (
	"encoding/json"
	"fmt"
	"net/http"
	"os"
	"path/filepath"
	"strconv"
	"strings"
	"sync"
	"time"

	"tx2/internal/config"
	"tx2/internal/guidenpc"
	"tx2/internal/worldclock"
)

// GMExtraRoutes registers the binary-parity GM endpoints missing from
// server_core.go's gmMux (hook: mainline calls this from gmMux, or runs
// tw2gm standalone which mounts the same set). Re-entrant safe: muxes
// already registered are skipped (HandleFunc panics on duplicate patterns).
var gmExtraOnce = struct {
	sync.Mutex
	muxes map[*http.ServeMux]bool
}{muxes: map[*http.ServeMux]bool{}}

func (s *Server) GMExtraRoutes(mux *http.ServeMux) {
	gmExtraOnce.Lock()
	if gmExtraOnce.muxes[mux] {
		gmExtraOnce.Unlock()
		return
	}
	gmExtraOnce.muxes[mux] = true
	gmExtraOnce.Unlock()
	mux.HandleFunc("/gm/api/teleport", s.gmTeleportHandler)
	mux.HandleFunc("/gm/api/ban", s.gmBanHandler)
	mux.HandleFunc("/gm/api/mail", s.gmMailHandler)
	mux.HandleFunc("/gm/api/zones", s.gmZonesHandler)
	mux.HandleFunc("/gm/api/worldclock", s.gmWorldClockHandler)
	mux.HandleFunc("/gm/api/npc/refresh", s.gmNpcRefreshHandler)
	mux.HandleFunc("/gm/api/notice/broadcast", s.gmNoticeBroadcastHandler)
	mux.HandleFunc("/gm/api/selfcheck", s.gmSelfcheckHandler)
	mux.HandleFunc("/gm/api/item-attr", s.gmItemAttrHandler) // G16: equipment attr GM
	s.GMTier1Routes(mux)                                      // Task 7: account/charop/tele/modify/skillt1/announce/gmnotify/showarea/lookup
}

// gmTeleportHandler: ?name=&space=&x=&y=&z= moves an online char (the
// binary's GM teleport rides the same world-entry move path).
func (s *Server) gmTeleportHandler(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	name := q.Get("name")
	e := s.findEntryByName(name)
	if e == nil {
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "no online char " + name})
		return
	}
	if sp := q.Get("space"); sp != "" {
		space, _ := strconv.ParseUint(sp, 10, 32)
		if space > 0 && uint32(space) != e.SpaceID {
			oldKey := e.Key
			e.SpaceID = uint32(space)
			e.Key = fmt.Sprintf("%d/%d", e.SpaceID, e.EID)
			s.worldDelete(oldKey)
			s.worldSet(e.Key, e)
		}
	}
	var px, py, pz float64
	got := false
	if v := q.Get("x"); v != "" {
		fmt.Sscanf(v, "%f", &px)
		got = true
	}
	if v := q.Get("y"); v != "" {
		fmt.Sscanf(v, "%f", &py)
		got = true
	}
	if v := q.Get("z"); v != "" {
		fmt.Sscanf(v, "%f", &pz)
		got = true
	}
	if got {
		e.Pos = [3]float64{px, py, pz}
		e.Home = e.Pos
		s.aoiBroadcastPos(e)
	}
	gmWriteJSON(w, map[string]any{"ok": true, "msg": fmt.Sprintf("teleported %s -> space=%d pos=%v", name, e.SpaceID, e.Pos)})
}

// gmBanHandler: ?name=&minutes=60|permanent — ban via the store accounts
// table (credential column prefix marker; the binary bans through the
// account row). Kick now, mark the account.
func (s *Server) gmBanHandler(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	name := q.Get("name")
	if name == "" {
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "missing name"})
		return
	}
	minutes := 60
	if v := q.Get("minutes"); v != "" {
		minutes, _ = strconv.Atoi(v)
	}
	until := time.Now().Add(time.Duration(minutes) * time.Minute)
	if q.Get("minutes") == "permanent" {
		until = time.Now().Add(100 * 365 * 24 * time.Hour)
	}
	// Persist the ban in the GM ban file (data/gm_bans.json) — the store
	// accounts table has no ban column in the recovered schema.
	// G15: key lowercased so GMBanned's lowercase lookup matches (ch16 ban
	// stores the same way).
	ban := gmBanRecord{Name: name, Until: until, At: time.Now()}
	gmBansMu.Lock()
	gmBansLoadLocked()
	gmBans[strings.ToLower(name)] = ban
	gmBansSaveLocked()
	gmBansMu.Unlock()
	// Kick the live session.
	if e := s.findEntryByName(name); e != nil && e.Sess != nil {
		s.onDisconnect(e.Sess)
		s.dropSessionLocked(e.Sess.Tag, "closed")
	}
	gmWriteJSON(w, map[string]any{"ok": true, "msg": fmt.Sprintf("banned %s until %s", name, until.Format(time.RFC3339)), "ban": ban})
}

type gmBanRecord struct {
	Name  string    `json:"name"`
	At    time.Time `json:"at"`
	Until time.Time `json:"until"`
}

var (
	gmBansMu  sync.Mutex
	gmBans    = map[string]gmBanRecord{}
	gmBansOnce sync.Once
)

func gmBansPath() string {
	root := config.EnvStr("TW2_ROOT", ".")
	return filepath.Join(root, "data", "gm_bans.json")
}

func gmBansLoadLocked() {
	gmBansOnce.Do(func() {
		b, err := os.ReadFile(gmBansPath())
		if err != nil {
			return
		}
		var m map[string]gmBanRecord
		if json.Unmarshal(b, &m) == nil {
			for k, v := range m {
				gmBans[k] = v
			}
		}
	})
}

func gmBansSaveLocked() {
	b, err := json.MarshalIndent(gmBans, "", "  ")
	if err != nil {
		return
	}
	_ = os.MkdirAll(filepath.Dir(gmBansPath()), 0o755)
	_ = os.WriteFile(gmBansPath(), b, 0o644)
}

// GMBanned reports whether an account/char name is currently banned.
func GMBanned(name string) (gmBanRecord, bool) {
	gmBansMu.Lock()
	gmBansLoadLocked()
	b, ok := gmBans[strings.ToLower(name)]
	gmBansMu.Unlock()
	if !ok || time.Now().After(b.Until) {
		return gmBanRecord{}, false
	}
	return b, true
}

// gmMailHandler: ?to=&subject=&body= — mail via the consign table's mail
// channel (the binary's GM mail drops a system item into the char's
// inventory on next login; offline chars queue in data/gm_mail.json).
func (s *Server) gmMailHandler(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	to := q.Get("to")
	if to == "" {
		gmWriteJSON(w, map[string]any{"ok": false, "msg": "missing to"})
		return
	}
	subject := q.Get("subject")
	body := q.Get("body")
	if body == "" {
		body = subject
	}
	delivered := false
	if e := s.findEntryByName(to); e != nil {
		// Online: drop the mail body as a chat notice + cash grant when the
		// subject carries $amount.
		amount := 0
		fmt.Sscanf(subject, "$%d", &amount)
		if amount > 0 {
			e.Cash += amount
		}
		s.rawSend(e.Sess, mailNoticeFrame(subject, body))
		delivered = true
	} else {
		gmMailQueueAppend(to, subject, body)
	}
	gmWriteJSON(w, map[string]any{"ok": true, "msg": fmt.Sprintf("mail to %s %s", to, map[bool]string{true: "delivered", false: "queued"}[delivered]), "delivered": delivered})
}

func mailNoticeFrame(subject, body string) []byte {
	text := subject + "\n" + body
	bodyB := make([]byte, 0, len(text)+8)
	bodyB = append(bodyB, byte(len(text)))
	bodyB = append(bodyB, text...)
	// client-interface 0x0c chat-shape frame: [u8 len][text]
	return append([]byte{0x0c}, bodyB...)
}

type gmMailItem struct {
	To      string `json:"to"`
	Subject string `json:"subject"`
	Body    string `json:"body"`
	At      string `json:"at"`
}

func gmMailPath() string {
	root := config.EnvStr("TW2_ROOT", ".")
	return filepath.Join(root, "data", "gm_mail.json")
}

func gmMailQueueAppend(to, subject, body string) {
	var items []gmMailItem
	if b, err := os.ReadFile(gmMailPath()); err == nil {
		_ = json.Unmarshal(b, &items)
	}
	items = append(items, gmMailItem{To: to, Subject: subject, Body: body, At: time.Now().Format(time.RFC3339)})
	b, _ := json.MarshalIndent(items, "", "  ")
	_ = os.MkdirAll(filepath.Dir(gmMailPath()), 0o755)
	_ = os.WriteFile(gmMailPath(), b, 0o644)
}

// GMQueueMails returns queued offline mails (login path delivers them).
func GMQueueMails() []gmMailItem {
	b, err := os.ReadFile(gmMailPath())
	if err != nil {
		return nil
	}
	var items []gmMailItem
	_ = json.Unmarshal(b, &items)
	return items
}

// gmZonesHandler: the 16-zone server.ini roster (G12) for the client
// server-select parity view.
func (s *Server) gmZonesHandler(w http.ResponseWriter, r *http.Request) {
	gmWriteJSON(w, map[string]any{"ok": true, "zones": ZonesJSON(), "count": len(LoadZones())})
}

// gmWorldClockHandler: clock state + phase + manual set (?setMs=&rate=&reset=1).
func (s *Server) gmWorldClockHandler(w http.ResponseWriter, r *http.Request) {
	q := r.URL.Query()
	if q.Get("reset") == "1" {
		worldclock.Reset()
	}
	if v := q.Get("setMs"); v != "" {
		if ms, err := strconv.ParseInt(v, 10, 64); err == nil {
			worldclock.SetStartMs(ms)
		}
	}
	if v := q.Get("rate"); v != "" {
		if f, err := strconv.ParseFloat(v, 64); err == nil {
			worldclock.SetRate(f)
		}
	}
	gmWriteJSON(w, map[string]any{
		"ok": true, "describe": worldclock.Describe(), "logLine": worldclock.LogLine(),
		"authoritative": worldclock.Authoritative(), "hourOfDay": worldclock.HourOfDay(),
		"phase": worldclock.DayPhase(), "isNight": worldclock.IsNight(),
		"rate": worldclock.Rate(), "startMs": worldclock.StartMs(),
		"elapsedGameSeconds": worldclock.ElapsedGameSeconds(),
	})
}

// gmNpcRefreshHandler: reload the npc override file + repush (gmNpcRefresh.c).
func (s *Server) gmNpcRefreshHandler(w http.ResponseWriter, r *http.Request) {
	guidenpc.LoadOverrides()
	res := s.gmNpcApply("")
	gmWriteJSON(w, map[string]any{"ok": res.OK, "msg": res.Msg, "refresh": res.Refresh, "npcs": len(s.gmNpcRows())})
}

// gmNoticeBroadcastHandler: broadcast a notice line to every online char
// (the binary's GM notice rides the chat broadcast channel).
func (s *Server) gmNoticeBroadcastHandler(w http.ResponseWriter, r *http.Request) {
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
	gmWriteJSON(w, map[string]any{"ok": true, "msg": fmt.Sprintf("notice sent to %d", n), "sent": n})
}

// gmSelfcheckHandler: worldclock + npc catalog + zone roster selfcheck
// (selfcheck--checkWorldclock.c parity).
func (s *Server) gmSelfcheckHandler(w http.ResponseWriter, r *http.Request) {
	out := map[string]any{"ok": true}
	if msg := SelfcheckWorldclock(); msg != "" {
		out["worldclock"] = msg
		out["ok"] = false
	}
	out["npcCatalog"] = guidenpcRowsCount()
	out["zones"] = len(LoadZones())
	out["world"] = s.worldLen()
	gmWriteJSON(w, out)
}

func guidenpcRowsCount() int {
	return guidenpc.Rows()
}

