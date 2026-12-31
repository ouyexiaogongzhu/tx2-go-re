// server_forget.go — Task 8: skill-master forget flow, ported from zword
// tw2106serverc v1.0.106 decompiles:
//
//   onSkillMasterForgetAll @0xb132a0 — body len!=4: hex-dump log path;
//     len==4: worldGet(sess) → entry; count non-zero slots of the 6×2
//     skill matrix at entry+0x340 (16B/slot = u64 id + u64 level);
//     0 skills → log + pushCombatNotice(「你沒有學會任何技能」);
//     else dedupe ids → settleForget.
//   onSkillMasterForgetOne @0xb12980 — body len!=6: hex-dump log;
//     len==6: slot=body[4] (<6), col=body[5] (<2); checkForgetOne matrix;
//     fail → log + pushCombatNotice(reason); ok → zero the slot, count
//     remaining, settleForget([id]).
//   settleForget — persist: drop ids from e.Skills / SkillData.States,
//     zero Memory slots, saveSkillData + SaveCharacterSkills, pushSkillForget.
//   pushSkillForget @0xb12000 — BuildEntityClientMethod(0x81) skills frame
//     to the owner session + log.
//
// Wire trigger: the 0xA6 dialog 「技能师傅」 family (npcDialogOptions
// case "skill") now offers per-slot 遺忘 options (flag 6) and 遺忘全部
// (flag 7); npcDialogAnswer synthesizes the zword body shapes and calls
// the handlers below.
package server

import (
	"encoding/hex"
	"fmt"

	"tx2/internal/protocol"
	"tx2/internal/textenc"
	"tx2/internal/session"
)

// forgetMatrixSlot reads the zword entry+0x340 skill matrix slot (row, col).
// Go mirrors it as SkillData.Memory[row][col] = {id, level}; a zero id means
// the slot is empty. When Memory was never populated (GM setskill only wrote
// States), fall back to the flat Skills list by row index.
func forgetMatrixSlot(e *aoiEntry, row, col int) int {
	if e == nil || row < 0 || row > 5 || col < 0 || col > 1 {
		return 0
	}
	if id := e.SkillData.Memory[row][col][0]; id != 0 {
		return id
	}
	if row < len(e.Skills) {
		return e.Skills[row]
	}
	return 0
}

// forgetMatrixSet writes a skill id+level into the matrix slot.
func forgetMatrixSet(e *aoiEntry, row, col, id, lv int) {
	if e == nil || row < 0 || row > 5 || col < 0 || col > 1 {
		return
	}
	e.SkillData.Memory[row][col][0] = id
	e.SkillData.Memory[row][col][1] = lv
}

// collectForgetIDs returns the deduped non-zero skill ids of the entry
// (matrix ∪ Skills ∪ States), in matrix order first.
func collectForgetIDs(e *aoiEntry) []int {
	if e == nil {
		return nil
	}
	seen := map[int]bool{}
	var out []int
	for r := 0; r < 6; r++ {
		for c := 0; c < 2; c++ {
			if id := e.SkillData.Memory[r][c][0]; id != 0 && !seen[id] {
				seen[id] = true
				out = append(out, id)
			}
		}
	}
	for _, id := range e.Skills {
		if id != 0 && !seen[id] {
			seen[id] = true
			out = append(out, id)
		}
	}
	for id := range e.SkillData.States {
		if id != 0 && !seen[id] {
			seen[id] = true
			out = append(out, id)
		}
	}
	return out
}

// countForgetSlots mirrors the zword non-zero-slot census over the 6×2
// matrix (plus the flat Skills fallback so GM-learned skills count too).
func countForgetSlots(e *aoiEntry) int {
	if e == nil {
		return 0
	}
	n := 0
	for r := 0; r < 6; r++ {
		for c := 0; c < 2; c++ {
			if e.SkillData.Memory[r][c][0] != 0 {
				n++
			}
		}
	}
	if n == 0 {
		n = len(e.Skills)
	}
	return n
}

// removeForgetIDs drops ids from the live skill sets and zeroes any matrix
// slot holding one.
func removeForgetIDs(e *aoiEntry, ids []int) {
	if e == nil {
		return
	}
	drop := map[int]bool{}
	for _, id := range ids {
		drop[id] = true
	}
	kept := e.Skills[:0]
	for _, id := range e.Skills {
		if !drop[id] {
			kept = append(kept, id)
		}
	}
	e.Skills = kept
	for id := range drop {
		delete(e.SkillData.States, id)
	}
	for r := 0; r < 6; r++ {
		for c := 0; c < 2; c++ {
			if drop[e.SkillData.Memory[r][c][0]] {
				forgetMatrixSet(e, r, c, 0, 0)
			}
		}
	}
}

// settleForget — zword settleForget: persist the forget (store save) and
// push the refreshed skill frame to the owner. Called by both forget
// handlers after the matrix mutation.
func (s *Server) settleForget(sess *session.Session, e *aoiEntry, ids []int) {
	if e == nil {
		return
	}
	removeForgetIDs(e, ids)
	s.saveSkillData(e)
	if s.Store != nil {
		if err := s.Store.SaveCharacterSkills(roleToCharacter(e)); err != nil {
			slog.Printf("settleForget %q: SaveCharacterSkills: %v", e.Name, err)
		}
	}
	s.pushSkillForget(e)
	slog.Printf("settleForget: char=%q eid=%d forgot=%v skills-left=%d",
		e.Name, e.EID, ids, len(e.Skills))
}

// pushSkillForget — zword pushSkillForget @0xb12000: skills frame to the
// owner session (BuildEntityClientMethod 0x81 shape via BuildSkillsUpdate)
// + log.
func (s *Server) pushSkillForget(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	ids := make([]uint32, 0, len(e.Skills))
	for _, id := range e.Skills {
		ids = append(ids, uint32(id))
	}
	s.rawSend(e.Sess, protocol.BuildSkillsUpdate(uint32(e.WireEID), uint16(len(ids)), 0, ids, 0, 0))
	slog.Printf("pushSkillForget: eid=%d n=%d ids=%v", e.EID, len(ids), ids)
}

// hexDumpBody mirrors the zword len-mismatch path: hex-encode the raw body
// and log it (the binary decodes each byte through the 0-9a-f nibble table).
func hexDumpBody(body []byte) string {
	return hex.EncodeToString(body)
}

// onSkillMasterForgetAll — port of zword onSkillMasterForgetAll @0xb132a0.
// body len==4: [u32 wireNPCID]; forget every learned skill. Other lengths:
// hex-dump log only (binary behavior).
func (s *Server) onSkillMasterForgetAll(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	if len(body) != 4 {
		slog.Printf("skillmaster forgetall: raw hex=%s len=%d space=%d name=%q",
			hexDumpBody(body), len(body), spaceOfEntry(e), entryName(e))
		return
	}
	if e == nil {
		slog.Printf("skillmaster forgetall: worldget fail name=%q", sessTag(sess))
		return
	}
	slots := countForgetSlots(e)
	ids := collectForgetIDs(e)
	if slots == 0 || len(ids) == 0 {
		slog.Printf("skillmaster forgetall: %q eid=%d has no skills", e.Name, e.EID)
		s.pushCombatNoticeText(e, "你沒有學會任何技能，無技能可遺忘。")
		return
	}
	slog.Printf("skillmaster forgetall: name=%s eid=%d slots=%d uniq=%d ids=%v",
		e.Name, e.EID, slots, len(ids), ids)
	s.settleForget(sess, e, ids)
}

// onSkillMasterForgetOne — port of zword onSkillMasterForgetOne @0xb12980.
// body len==6: [u32 wireNPCID][u8 slot][u8 col]; forget that matrix slot.
func (s *Server) onSkillMasterForgetOne(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	if len(body) != 6 {
		slog.Printf("skillmaster forgetone: raw hex=%s len=%d space=%d name=%q",
			hexDumpBody(body), len(body), spaceOfEntry(e), entryName(e))
		return
	}
	if e == nil {
		slog.Printf("skillmaster forgetone: worldget fail name=%q", sessTag(sess))
		return
	}
	slot := int(body[4])
	col := int(body[5])
	id, reason := checkForgetOne(e, slot, col)
	if id == 0 {
		slog.Printf("skillmaster forgetone: %q eid=%d slot=%d,%d fail: %s",
			e.Name, e.EID, slot, col, reason)
		if reason != "" {
			s.pushCombatNoticeText(e, reason)
		}
		return
	}
	forgetMatrixSet(e, slot, col, 0, 0)
	remain := countForgetSlots(e)
	slog.Printf("skillmaster forgetone: name=%s eid=%d slot=%d,%d skill=%d remain=%d",
		e.Name, e.EID, slot, col, id, remain)
	s.settleForget(sess, e, []int{id})
}

// checkForgetOne — zword checkForgetOne: validate the matrix slot and
// return the skill id it holds (0 + reason on failure).
func checkForgetOne(e *aoiEntry, slot, col int) (int, string) {
	if slot < 0 || slot > 5 {
		return 0, fmt.Sprintf("技能欄 #%d 不存在（0-5）", slot)
	}
	if col < 0 || col > 1 {
		return 0, fmt.Sprintf("欄位 %d 不存在（0-1）", col)
	}
	id := forgetMatrixSlot(e, slot, col)
	if id == 0 {
		return 0, fmt.Sprintf("技能欄 #%d,%d 是空的", slot, col)
	}
	return id, ""
}

// pushCombatNoticeText — combat notice with real text (the zword forget
// paths push 「你沒有學會任何技能」-style GBK notices via pushCombatNotice
// with an inline string constant).
// combatNoticeFrame builds the s2c system-text 0x9a frame. ORIG funnels ALL
// system text (combat notice + vendor/ledger feedback) through entity-method
// msgID slot 0xf = 0x9a, kind=1, no name/channel tail
// (orig-spec-0x9a-20261231 §4: pcap 142/142 len ≡ 5+textLen, eid = receiver
// wireEID). BuildStallLedger already emits exactly that shape.
func combatNoticeFrame(e *aoiEntry, text string) ([]byte, bool) {
	gbk, err := textenc.EncodeGBK(text)
	if err != nil || len(gbk) > 255 {
		return nil, false
	}
	return protocol.BuildStallLedger(uint32(e.WireEID), gbk), true
}

func (s *Server) pushCombatNoticeText(e *aoiEntry, text string) {
	if e == nil || e.Sess == nil {
		return
	}
	if pkt, ok := combatNoticeFrame(e, text); ok {
		s.rawSend(e.Sess, pkt)
	} else {
		s.rawSend(e.Sess, protocol.BuildChatByID(2, uint32(e.WireEID), text, e.Name, "", 0, 0))
	}
	s.pushCombatNotice(e, text)
	slog.Printf("pushCombatNoticeText: eid=%d text=%q", e.EID, truncateForLog(text, 40))
}

// forgetDialogOptions builds the 技能师傅 dialog forget options: one per
// filled matrix slot (Value = slot*2+col, Flag 6) plus 遺忘全部 (Value 0,
// Flag 7). Wired into npcDialogOptions case "skill".
func (s *Server) forgetDialogOptions(e *aoiEntry) []protocol.NpcOption {
	var opts []protocol.NpcOption
	for r := 0; r < 6; r++ {
		for c := 0; c < 2; c++ {
			id := forgetMatrixSlot(e, r, c)
			if id == 0 {
				continue
			}
			lv := e.SkillData.Memory[r][c][1]
			opts = append(opts, protocol.NpcOption{
				Value: r*2 + c,
				Text:  fmt.Sprintf("遺忘技能 #%d (Lv%d)", id, lv),
				Flag:  6,
			})
		}
	}
	if len(opts) > 0 {
		opts = append(opts, protocol.NpcOption{Value: 0, Text: "遺忘全部技能", Flag: 7})
	}
	return opts
}

// dialogForgetAnswer routes a flag-6/7 dialog answer into the forget
// handlers with the zword body shapes.
func (s *Server) dialogForgetAnswer(sess *session.Session, e *aoiEntry, placeID, optValue, flag int) {
	npc := u32le(uint32(placeID))
	switch flag {
	case 7:
		s.onSkillMasterForgetAll(sess, npc)
	case 6:
		slot := optValue / 2
		col := optValue % 2
		body := append(append([]byte{}, npc...), byte(slot), byte(col))
		s.onSkillMasterForgetOne(sess, body)
	default:
		slog.Printf("dialog forget: unknown flag=%d value=%d", flag, optValue)
	}
}