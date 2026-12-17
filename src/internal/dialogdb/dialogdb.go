// Package dialogdb loads index/dialog.sqlite (BW-CKS dialog-data-pipeline
// verified: npc 1677 = 任務909/師門306/閒人462, dialog 2392 rows / 100,853
// chars, quest_npc 10788 links covering 5187 quests). Builder:
// tx2/tools/dialog/build_dialog_sqlite.py from cdata_rows.
//
// Join key: the client-facing NPC place id (npcdata Spawn.PlaceID, e.g.
// 老夫子=317) maps to dialog.sqlite npc.id 'quest:<placeID>' /
// 'school:<placeID>' — the cdata quest_npc_data id space. Dialog text is
// the ground truth for the 0xA6 npc_dialog text channel; quest_npc links
// ground the 0x51 option list.
package dialogdb

import (
	"database/sql"
	"os"
	"path/filepath"
	"sync"

	_ "modernc.org/sqlite"
)

var (
	mu     sync.RWMutex
	db     *sql.DB
	loaded bool
	// caches
	greetByID  = map[int]string{}  // placeID → 招呼語/任務對白
	nameByID   = map[int]string{}  // placeID → cdata npc name
	questByID  = map[int][]QuestLink{} // placeID → quest links (接/交)
	stats      = map[string]int{}
)

// QuestLink is one quest attached to an NPC (role 接任務/交任務).
type QuestLink struct {
	QuestID   string
	RawQuest  int
	Src       string // quest | school
	Role      string // 接任務 | 交任務
	QuestName string
}

func candidates() []string {
	root := os.Getenv("TW2_ROOT")
	var out []string
	if root != "" {
		out = append(out,
			filepath.Join(root, "dialog.sqlite"),
			filepath.Join(root, "data", "dialog.sqlite"),
			filepath.Join(root, "index", "dialog.sqlite"))
	}
	out = append(out,
		"data/dialog.sqlite",
		"../data/dialog.sqlite",
		"index/dialog.sqlite",
		"../index/dialog.sqlite",
		"/home/vincent/rea-work/tx2/index/dialog.sqlite",
	)
	return out
}

// Load opens dialog.sqlite once (lazy, first miss tolerated → empty DB).
func Load() {
	mu.Lock()
	defer mu.Unlock()
	if loaded {
		return
	}
	loaded = true
	for _, p := range candidates() {
		if _, err := os.Stat(p); err != nil {
			continue
		}
		d, err := sql.Open("sqlite", "file:"+p+"?mode=ro")
		if err != nil {
			continue
		}
		if err := d.Ping(); err != nil {
			d.Close()
			continue
		}
		db = d
		loadTables()
		return
	}
}

func loadTables() {
	if db == nil {
		return
	}
	// npc rows: id 'quest:N'/'school:N'/'dawdler:N', name.
	rows, err := db.Query("select id, name from npc")
	if err == nil {
		for rows.Next() {
			var id, name sql.NullString
			if rows.Scan(&id, &name) != nil {
				continue
			}
			pid := parseNpcID(id.String)
			if pid > 0 {
				nameByID[pid] = name.String
			}
		}
		rows.Close()
	}
	// dialog rows: npc_id + text (任務/閒談/對白).
	rows, err = db.Query("select npc_id, text from dialog where text is not null and text != ''")
	if err == nil {
		for rows.Next() {
			var npcID, text string
			if rows.Scan(&npcID, &text) != nil {
				continue
			}
			pid := parseNpcID(npcID)
			if pid <= 0 {
				continue
			}
			// quest/school rows win over dawdler; first row wins per npc.
			if _, ok := greetByID[pid]; !ok {
				greetByID[pid] = text
			}
		}
		rows.Close()
	}
	// quest_npc links.
	rows, err = db.Query("select quest_id, raw_quest_id, src, npc_id, role, quest_name from quest_npc")
	if err == nil {
		for rows.Next() {
			var qid, src, npcID, role, qname string
			var rawQ int
			if rows.Scan(&qid, &rawQ, &src, &npcID, &role, &qname) != nil {
				continue
			}
			pid := parseNpcID(npcID)
			if pid <= 0 {
				continue
			}
			questByID[pid] = append(questByID[pid], QuestLink{
				QuestID: qid, RawQuest: rawQ, Src: src, Role: role, QuestName: qname,
			})
		}
		rows.Close()
	}
	for _, t := range []struct {
		name string
		q    string
	}{
		{"npc_total", "select count(*) from npc"},
		{"dialog_rows", "select count(*) from dialog"},
		{"quest_npc_links", "select count(*) from quest_npc"},
	} {
		var n int
		if db.QueryRow(t.q).Scan(&n) == nil {
			stats[t.name] = n
		}
	}
}

// parseNpcID extracts the numeric raw id from 'quest:317'/'school:47'.
func parseNpcID(id string) int {
	colon := -1
	for i := 0; i < len(id); i++ {
		if id[i] == ':' {
			colon = i
			break
		}
	}
	if colon <= 0 {
		return 0
	}
	n := 0
	for _, c := range id[colon+1:] {
		if c < '0' || c > '9' {
			return 0
		}
		n = n*10 + int(c-'0')
	}
	return n
}

// Greeting returns the grounded dialog text for a place id ('' when the
// cdata has none — caller falls back to its default).
func Greeting(placeID int) string {
	Load()
	mu.RLock()
	defer mu.RUnlock()
	return greetByID[placeID]
}

// Name returns the cdata npc name for a place id.
func Name(placeID int) string {
	Load()
	mu.RLock()
	defer mu.RUnlock()
	return nameByID[placeID]
}

// Quests returns the quest links for a place id.
func Quests(placeID int) []QuestLink {
	Load()
	mu.RLock()
	defer mu.RUnlock()
	return append([]QuestLink(nil), questByID[placeID]...)
}

// Stats returns grounding counts (npc_total/dialog_rows/quest_npc_links).
func Stats() map[string]int {
	Load()
	mu.RLock()
	defer mu.RUnlock()
	out := make(map[string]int, len(stats))
	for k, v := range stats {
		out[k] = v
	}
	return out
}