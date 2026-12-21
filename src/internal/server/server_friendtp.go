package server

// Friend teleport deep port (fix/friendparse, 2026-12-21): ORIG
// friendTeleportAct 0x9f16a0 chain, replacing the sig-inferred stubs left
// by PARITY-3 (pk-1b1d2939: 0xd7/0xd8 wired, body parsing/gates pending).
//
// Sources (extract/decompiled/): server--__*Server.friendTeleportAct.c,
// server--friendParseArg.c, server--__*Server.friendTPItemGate.c,
// server--friendTPCoolLeft.c, server--__*Server.friendNotice.c,
// server--__*Server.friendEntryOfArg.c, config--init.c (env wiring).
//
// String constants resolved from tw2server.exe rodata (tools/strrefs.py):
//
//	g_cd2f3f="召来" (mode!=0 op)   g_cd3605="飞去" (mode==0 op)
//	g_cd2cab="system" (friendNotice display channel)
//	g_100fdf8=20 (TP item level requirement)
//	fmt ids: g_d21e82/g_d21f10/g_d1d4cd/g_d09bcb/g_d1a142/g_d064ac/
//	g_d16288/g_cfdb59/g_d14718/g_d346ab/g_d21ec9 (teleportAct) and
//	g_cfe081/g_d2b846/g_cea0d0/g_d295da/g_d0204f/g_d38cc7 (itemGate)
//
// Env (config--init.c): TW2_FRIEND_TP (EnvNotOff, default on),
// TW2_FRIEND_TP_ITEM (EnvNotOff, default on), TW2_FRIEND_TP_NOTICE
// (EnvBool, default off), TW2_FRIEND_TP_CD (EnvInt, default 5),
// TW2_FRIEND_TP_ITEM_LEAD (EnvInt, default 4055), TW2_FRIEND_TP_ITEM_FOLLOW
// (EnvInt, default 4054).

import (
	"fmt"
	"math"
	"time"

	"tx2/internal/config"
	"tx2/internal/itemdata"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/textenc"
)

// ORIG g_cd2f3f / g_cd3605: the act/pass op label pair — mode!=0 summons
// the friend over (召来), mode==0 flies the sender over (飞去). The label
// rides friendTPItemGate and every reject log/notice line.
const (
	tpOpAct  = "召来"
	tpOpPass = "飞去"

	// ORIG g_cd2cab: friendNotice displays on the "system" chat channel.
	friendChatChan = "system"

	// ORIG g_100fdf8: TP charm level requirement (friendTPItemGate).
	tpItemLevelReq = 20

	// ORIG friendTeleportAct tail: 黄泉 0xe / 天牢 0x11 space reject.
	tpHellSpace = 0x0e
	tpJailSpace = 0x11
)

func tpOpOf(mode uint8) string {
	if mode != 0 {
		return tpOpAct
	}
	return tpOpPass
}

// decompile-verified: friendParseArg (server--friendParseArg.c) — accepts
// two body forms, GBK-decoding the name bytes:
//
//	plain [u8 nameLen][GBK name...]   nameLen == len(body)-1
//	oid   [u32 oid][u8 nameLen][GBK name...]   nameLen == len(body)-5
//
// All name bytes must be printable (>= 0x20, NUL-free); an oid-form
// nameLen of 0 fails. ok=false when neither form fits (ORIG returns the
// zero string with the ok byte cleared).
func friendParseArg(body []byte) (string, bool) {
	// plain form: header byte == remaining length, printable payload
	if len(body) >= 2 && body[0] != 0 &&
		int(body[0]) == len(body)-1 && friendArgPrintable(body[1:]) {
		return textenc.DecodeGBK(body[1:]), true
	}
	// oid form: 4-byte oid prefix + length byte + printable payload
	if len(body) >= 5 {
		nl := int(body[4])
		if nl == 0 || nl != len(body)-5 || !friendArgPrintable(body[5:]) {
			return "", false
		}
		return textenc.DecodeGBK(body[5:]), true
	}
	return "", false
}

func friendArgPrintable(b []byte) bool {
	for _, c := range b {
		if c == 0 || c < 0x20 {
			return false
		}
	}
	return true
}

// decompile-verified: friendEntryOfArg (server--__*Server.friendEntryOfArg.c)
// — resolve the target world entry by character name (worldValues scan,
// entry.Name equality). ORIG's entryByOIDLocked fast path rides an inferred
// register argument (rdi) absent from the friendTeleportAct call site, so
// the port is the name scan only.
func (s *Server) friendEntryOfArg(name string) *aoiEntry {
	if name == "" {
		return nil
	}
	for _, e := range s.worldValues() {
		if e.Name == name {
			return e
		}
	}
	return nil
}

// decompile-verified: friendNotice (server--__*Server.friendNotice.c) —
// entry/session nil (ORIG entry.field_10) → return; GBK-encode msg; push to
// the entry's session on the "system" display channel (g_cd2cab, via ORIG
// sendChatToPlayer → sendChatDisplayTo). Go wire: BuildChatByID kind 0 so
// the channel name rides the frame, chanWrap + rawSend like pushCombatNotice.
func (s *Server) friendNotice(e *aoiEntry, msg string) {
	if e == nil || e.Sess == nil {
		return
	}
	gbk, err := textenc.EncodeGBK(msg)
	if err != nil {
		gbk = []byte(msg)
	}
	pkt := protocol.BuildChatByID(0, 0, string(gbk), e.Name, friendChatChan, 0, 0)
	s.rawSend(e.Sess, s.chanWrap(pkt))
	slog.Printf("friendNotice: eid=%d msg=%q", e.EID, truncateForLog(msg, 40))
}

// decompile-verified: friendTPItemGate 0x9f6440 — level gate (20), charm
// count gate (>=1 of TW2_FRIEND_TP_ITEM_LEAD 4055 / _FOLLOW 4054 by mode),
// then the charm's self_cooldown check. Returns the item id to consume and
// ok; ok=false stops friendTeleportAct with the matching notice+log pair.
func (s *Server) friendTPItemGate(e *aoiEntry, mode uint8) (int, bool) {
	if e == nil {
		return 0, false
	}
	if !config.EnvNotOff("TW2_FRIEND_TP_ITEM") {
		return 0, false
	}
	itemID := config.EnvInt("TW2_FRIEND_TP_ITEM_FOLLOW", 4054) // g_19d7288
	if mode != 0 {
		itemID = config.EnvInt("TW2_FRIEND_TP_ITEM_LEAD", 4055) // g_19d7290
	}
	if itemID <= 0 {
		return 0, false
	}
	op := tpOpOf(mode)
	nameCN := ""
	if def, ok := itemdata.Get(itemID); ok && def != nil {
		nameCN = def.Name
	}
	notice := config.EnvBool("TW2_FRIEND_TP_NOTICE", false) // g_19d6b9f

	// level gate: 0 < level < 20 → 需要等级 20 才能使用%s。
	if e.Level > 0 && e.Level < tpItemLevelReq {
		if notice {
			s.friendNotice(e, fmt.Sprintf("需要等级 %d 才能使用%s。", tpItemLevelReq, nameCN))
		}
		slog.Printf("★[好友传送] %s（%d 级）要%s，但符咒 %d(%s) 需要 %d 级 ⇒ 拒绝",
			e.Name, e.Level, op, itemID, nameCN, tpItemLevelReq)
		return 0, false
	}
	// inventory count gate: >=1 charm in the bag → else 需要消耗1张%s。
	have := 0
	for _, sl := range e.Inventory {
		if sl.ID == itemID && sl.Count > 0 {
			have += sl.Count
		}
	}
	if have < 1 {
		if notice {
			s.friendNotice(e, fmt.Sprintf("需要消耗1张%s。", nameCN))
		}
		slog.Printf("★[好友传送] %s 要%s，但背包里没有 %d(%s)（现有 %d）⇒ 拒绝",
			e.Name, op, itemID, nameCN, have)
		return 0, false
	}
	// self cooldown gate: def missing → ORIG passes the gate as-is
	def, ok := itemdata.Get(itemID)
	if !ok || def == nil {
		return itemID, true
	}
	now := time.Now()
	if remain := itemCoolRemain(e, itemID, now); remain > 0 {
		if notice {
			s.friendNotice(e, fmt.Sprintf("%s 冷却中，请 %d 秒后再试。", nameCN, remain))
		}
		slog.Printf("★[好友传送] %s 要%s，但 %d(%s) 自带冷却还剩 %d 秒（self_cooldown=%d）⇒ 拒绝",
			e.Name, op, itemID, nameCN, remain, def.SelfCooldown)
		return 0, false
	}
	return itemID, true
}

// decompile-verified: itemCoolRemain — seconds left on an item's
// self_cooldown, measured from the entry's last-use stamp
// (e.ItemCoolUntil[itemID], unix seconds); 0 when unstamped/expired.
func itemCoolRemain(e *aoiEntry, itemID int, now time.Time) int64 {
	if e == nil || e.ItemCoolUntil == nil {
		return 0
	}
	if until := e.ItemCoolUntil[itemID]; until > now.Unix() {
		return until - now.Unix()
	}
	return 0
}

// decompile-verified: friendTPCoolLeft 0x9f5220 — TW2_FRIEND_TP_CD (ORIG
// default 5s, g_19d72b0) cooldown against the entry's last TP-act stamp
// (ORIG entry+0x520 time.Time → Go aoiEntry.TPActAt); 0 when disabled,
// unstamped or elapsed.
func friendTPCoolLeft(e *aoiEntry, now time.Time) int64 {
	if e == nil {
		return 0
	}
	cd := int64(config.EnvInt("TW2_FRIEND_TP_CD", 5))
	if cd <= 0 || e.TPActAt.IsZero() {
		return 0
	}
	until := e.TPActAt.Add(time.Duration(cd) * time.Second)
	if !now.Before(until) {
		return 0
	}
	return int64(math.Ceil(until.Sub(now).Seconds()))
}

// decompile-verified: friendTeleportAct 0x9f16a0 — dispatch shape
// (onBaseAppPacketLocked:927-939): 0xd7 → mode 0 (飞去), 0xd8 → mode 1
// (召来). Flow: self worldGet → friendParseArg(body) → friendEntryOfArg →
// TW2_FRIEND_TP master → empty-name ignore → friend-list scan →
// dead/黄泉/天牢 reject → friendTPItemGate(mode) → friendTPCoolLeft →
// loading (ProgressUntil) reject → friendTPBegin. The friendTPBegin chain
// (teleport itself, charm take/refund, consent) is a separate ledger entry
// and remains the Signal-bump stub.
func (s *Server) friendTeleportAct(sess *session.Session, body []byte, mode uint8) {
	e := s.entryOfSession(sess)
	if e == nil {
		return
	}
	if s.worldGet(e.Key) == nil {
		return
	}
	op := tpOpOf(mode)
	target, ok := friendParseArg(body)
	if !ok {
		slog.Printf("★[好友传送] %s 的 %s 体解析不出来（%dB：% X）⇒ 忽略", e.Name, op, len(body), body)
		return
	}
	fe := s.friendEntryOfArg(target)
	name := target
	if name == "" && fe != nil {
		name = fe.Name // ORIG literal mirror (degenerate parse fallback)
	}
	if !config.EnvNotOff("TW2_FRIEND_TP") {
		slog.Printf("★[好友传送] %s 请求%s %q，但 TW2_FRIEND_TP=0 ⇒ 不动位置", e.Name, op, name)
		return
	}
	if name == "" {
		slog.Printf("★[好友传送] %s 的 %s 体里没有名字（% X）⇒ 忽略", e.Name, op, body)
		return
	}
	notice := config.EnvBool("TW2_FRIEND_TP_NOTICE", false) // g_19d6b9f
	if !friendInList(e, name) {
		if notice {
			// ORIG g_d09bcb
			s.friendNotice(e, fmt.Sprintf("%s 不在你的好友列表里，无法%s。", name, op))
		}
		slog.Printf("★[好友传送] %s 要%s %q，但账本里没有 ⇒ 拒绝", e.Name, op, name)
		return
	}
	hell, jail := e.SpaceID == tpHellSpace, e.SpaceID == tpJailSpace
	if e.Dead || hell || jail {
		if notice {
			// ORIG g_d14718
			s.friendNotice(e, "死亡状态或身处黄泉、天牢时无法传送。")
		}
		// ORIG g_d346ab
		slog.Printf("★[好友传送] %s 要%s %q，但自己 dead=%v space=%d（黄泉%v 天牢%v）⇒ 拒绝",
			e.Name, op, name, e.Dead, e.SpaceID, hell, jail)
		return
	}
	if _, gateOK := s.friendTPItemGate(e, mode); !gateOK {
		return
	}
	now := time.Now()
	if left := friendTPCoolLeft(e, now); left > 0 {
		if notice {
			// ORIG g_d064ac
			s.friendNotice(e, fmt.Sprintf("传送太频繁，请 %d 秒后再试。", left))
		}
		// ORIG g_d16288
		slog.Printf("★[好友传送] %s 冷却中（还剩 %ds）⇒ 拒绝", e.Name, left)
		return
	}
	if e.ProgressUntil > now.Unix() {
		if notice {
			// ORIG g_cfdb59
			s.friendNotice(e, "正在加载中，无法传送。")
		}
		// ORIG g_d21ec9
		slog.Printf("★[好友传送] %s 要%s %q，但正在加载（until=%d）⇒ 拒绝",
			e.Name, op, name, e.ProgressUntil)
		return
	}
	s.friendTPBegin(e)
}

// friendInList — ORIG friendTeleportAct's friend-list scan: the resolved
// name must match a row in the sender's saved friends ledger
// (e.Friends.List, store.FriendRow.Name).
func friendInList(e *aoiEntry, name string) bool {
	for i := range e.Friends.List {
		if e.Friends.List[i].Name == name {
			return true
		}
	}
	return false
}
