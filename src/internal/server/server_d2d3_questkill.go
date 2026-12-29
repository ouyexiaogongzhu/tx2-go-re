package server

import (
	"sync"

	"tx2/internal/protocol"
	"tx2/internal/questdata"
)

// D2/D3 (d2d3-persist-20261221): quest kill-credit runtime + persistence
// chain, ported from ORIG decompiled pseudocode (tx2server
// be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45):
//
//	questNeedOf          @0x9a2460
//	questKillInc         @0x9a26a0 (+func1 unlock)
//	questProgressPayload @0x9a2500
//	questKillsFor        @0x9a2a00
//	questKillsSnapshot   @0x9a2c40
//	questKillsSeed       @0x9a2f40
//	questKillsDrop       @0x9a33c0
//	creditSceneKill      @0x9aaf20
//
// ORIG keeps the counters in a package-global map[name]map[qid]map[mon]int
// under RWMutex g_19d7f50; the Go port carries the identical shape on the
// entry (aoiEntry.QuestProgress map[int]map[int]int, seeded from the stored
// characters.questProgress column at login and written back by
// persistRoleData/saveQuestsNow — D1 chain). The mutex is kept to mirror the
// ORIG guard. Wire constants (BuildQuestDataUpdate state 0 = progress update)
// stay literal per the ORIG call @0x9aaf20.

// questKillsMu mirrors ORIG RWMutex g_19d7f50 guarding the kill counters.
var questKillsMu sync.RWMutex

// questNeedOf: ORIG @0x9a2460 — needed count of `id` (monster/item key) for
// quest `qid` from the quest_items need pairs; 0 when the quest does not ask
// for it. Go reads the same rows via questdata.NeedItems (needItm[qid]).
func questNeedOf(qid, id int) int {
	if qid <= 0 || id <= 0 {
		return 0
	}
	for _, p := range questdata.NeedItems(qid) {
		if p.ID == id {
			return p.Count
		}
	}
	return 0
}

// questKillInc: ORIG @0x9a26a0 — counts[name][qid][mon]++ while below the
// quest need; uncapped when the quest does not need this monster (need<=0),
// same asymmetric rule as the binary. Returns the post-call counter.
func questKillInc(e *aoiEntry, qid, mon int) int {
	if e == nil || qid <= 0 || mon <= 0 {
		return 0
	}
	questKillsMu.Lock()
	defer questKillsMu.Unlock()
	if e.QuestProgress == nil {
		e.QuestProgress = map[int]map[int]int{}
	}
	inner := e.QuestProgress[qid]
	if inner == nil {
		inner = map[int]int{}
		e.QuestProgress[qid] = inner
	}
	cur := inner[mon]
	need := questNeedOf(qid, mon)
	if need <= 0 || cur < need {
		cur++
		inner[mon] = cur
	}
	return cur
}

// questKillsFor: ORIG @0x9a2a00 — copy of the per-quest counter map
// (empty map when absent, never nil, mirroring the binary's makemap_small).
func questKillsFor(e *aoiEntry, qid int) map[int]int {
	out := map[int]int{}
	if e == nil || qid <= 0 {
		return out
	}
	questKillsMu.RLock()
	defer questKillsMu.RUnlock()
	for mon, cnt := range e.QuestProgress[qid] {
		out[mon] = cnt
	}
	return out
}

// questKillsSnapshot: ORIG @0x9a2c40 — deep copy of the character's whole
// counter map (this is what saveQuestsNow hands to SaveCharacterQuestProgress
// in the binary; the Go save path serializes e.QuestProgress directly).
func questKillsSnapshot(e *aoiEntry) map[int]map[int]int {
	out := map[int]map[int]int{}
	if e == nil {
		return out
	}
	questKillsMu.RLock()
	defer questKillsMu.RUnlock()
	for qid, inner := range e.QuestProgress {
		cp := make(map[int]int, len(inner))
		for mon, cnt := range inner {
			cp[mon] = cnt
		}
		out[qid] = cp
	}
	return out
}

// questKillsSeed: ORIG @0x9a2f40 — seed the runtime counters from stored
// progress, each value clamped to the quest need (need>0 && cnt>need ->
// need); never lowers an existing runtime counter below its current value.
// ORIG caller: aoiEnter (pseudo aoiEnter.c:1827). The input rows are
// flattened first so aliasing (stored == e.QuestProgress) stays safe.
func questKillsSeed(e *aoiEntry, stored map[int]map[int]int) {
	if e == nil || len(stored) == 0 {
		return
	}
	type seedRow struct{ qid, mon, cnt int }
	rows := make([]seedRow, 0, len(stored))
	for qid, mons := range stored {
		for mon, cnt := range mons {
			rows = append(rows, seedRow{qid, mon, cnt})
		}
	}
	questKillsMu.Lock()
	defer questKillsMu.Unlock()
	if e.QuestProgress == nil {
		e.QuestProgress = map[int]map[int]int{}
	}
	for _, r := range rows {
		inner := e.QuestProgress[r.qid]
		if inner == nil {
			inner = map[int]int{}
			e.QuestProgress[r.qid] = inner
		}
		target := r.cnt
		if need := questNeedOf(r.qid, r.mon); need > 0 && r.cnt > need {
			target = need
		}
		if inner[r.mon] < target {
			inner[r.mon] = target
		}
	}
}

// questKillsDrop: ORIG @0x9a33c0 — drop one quest's counter (and the whole
// name row when it became empty). ORIG caller: onAbandonQuestIE
// (pseudo onAbandonQuestIE.c:232, before saveQuestsNow @:321).
func questKillsDrop(e *aoiEntry, qid int) {
	if e == nil || qid <= 0 {
		return
	}
	questKillsMu.Lock()
	defer questKillsMu.Unlock()
	delete(e.QuestProgress, qid)
}

// questProgressPayload: ORIG @0x9a2500 — wire payload for BuildQuestDataUpdate:
// map[mon]min(count, need) over the quest's need pairs, only entries with a
// positive counter; nil when the quest has no need rows.
func questProgressPayload(e *aoiEntry, qid int) map[uint64]int64 {
	if qid <= 0 {
		return nil
	}
	pairs := questdata.NeedItems(qid)
	if len(pairs) == 0 {
		return nil
	}
	kills := questKillsFor(e, qid)
	out := map[uint64]int64{}
	for _, p := range pairs {
		c := kills[p.ID]
		if c <= 0 {
			continue
		}
		if need := p.Count; need > 0 && c > need {
			c = need
		}
		out[uint64(p.ID)] = int64(c)
	}
	return out
}

// creditSceneKill: ORIG @0x9aaf20 (pseudo server--__*Server.creditSceneKill.c,
// 164L) — kill credit (戰功) loop over the killer's active quests:
// guard (entry nil / m nil / m.MonsterNo<=0) -> for each active quest:
// questNeedOf > 0 -> questKillInc -> questProgressPayload -> payload non-empty
// -> BuildQuestDataUpdate(state 0) push + Info log; empty payload -> Info log
// only. ORIG derives the entry via entryOfSession; the Go kill path holds the
// entry already, so it is taken directly (same increments, no double count —
// ORIG's spawned-branch call site and m.QuestID tail in killMonsterBy are
// mutually exclusive; the Go single-path killMonsterBy calls this once).
func (s *Server) creditSceneKill(e *aoiEntry, m *monsterRec) {
	if e == nil || m == nil || m.MonsterNo <= 0 {
		return
	}
	for _, qid := range e.Quests {
		need := questNeedOf(qid, m.MonsterNo)
		if need <= 0 {
			continue
		}
		cnt := questKillInc(e, qid, m.MonsterNo)
		payload := questProgressPayload(e, qid)
		if len(payload) > 0 {
			if e.Sess != nil {
				// a6 key slot — key0 would be gate-dropped (see questAccept).
				s.rawSend(e.Sess, protocol.BuildQuestDataUpdate(uint32(e.WireEID), uint16(qid), 0, payload, 0, uint64(e.Sess.ChannelKey)))
			}
			slog.Printf("questKill credit %q lv=%d q=%d mon=%d count=%d need=%d payload=%d",
				e.Name, e.Level, qid, m.MonsterNo, cnt, need, len(payload))
		} else {
			slog.Printf("questKill credit %q lv=%d q=%d mon=%d count=%d: empty payload",
				e.Name, e.Level, qid, m.MonsterNo, cnt)
		}
	}
}
