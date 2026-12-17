// server_botdeep.go — Task 8: bot behavior deepened, ported from zword
// tw2106serverc v1.0.106 decompiles (63 bot symbols):
//
//   botStep @0x994d00        — dead→revive arm/revive; chat timer→botSay;
//                              teamStep; fight gate→botFight; walk gate→botWalk;
//                              else idle. Missing entry / left world → botDrop.
//   botFight @0x9951a0       — engage monster (spawnedGet), in-range →
//                              botFace+landHit+botTrySkill+next-attack timer;
//                              out-of-range within engage window → botMoveToward;
//                              no target → botFindMonster → engage+approach.
//   botFindMonster @0x995900 — nearest live spawned monster within radius.
//   botArmRevive @0x99d960   — ReviveAt = now + delay (g_19d7188, default 12s),
//                              engage cleared, state "reviving".
//   botRevive @0x99dc20      — DEAD→ALIVE, HP=maxHP, Pos=Home, aoiSyncPos,
//                              broadcastToViewersOfPlayer + revive sfx notice.
//   botWalk @0x995e00        — rest timer; patrol point (botPickPatrolPoint);
//                              arrival → idle + rest (botIntn(3000)+1000 ms);
//                              else step toward target, botFace, aoiSyncPos.
//   botMoveToward @0x995bc0  — step toward pos at walk speed × tick dt.
//   botFace @0x995d40        — yaw = atan2(dx, dz), HasDir.
//   botSay/botSayRaw @0x995120 — botChatLine → chat frame to self + viewers.
//   botHearChat @0x99b400    — world chat → botMatchRules → same-space,
//                              in-listen-radius, reply-ready bots →
//                              botPickLine+botFillVarsFor → delayed botSayRaw.
//   botDrop @0x996d40        — map delete + teamForget + avatarIDFree + log.
//   botTrySkill @0x99d720    — skill cooldown gate (g_19d7190, default 4.5s),
//                              rotating SkillList index → onUseSkill body.
//
// rate_mul atk (G10/pk-487945ad round2): bot melee damage goes through
// chaAtkMulDamage like the player path.
package server

import (
	"fmt"
	"math"
	"math/rand"
	"strings"
	"time"

	"tx2/internal/config"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

// ---- tunables (zword g_19d71xx globals → env) ----

func botAtkRangeM() float64 { return config.EnvFloat("TW2_BOT_ATK_RANGE_M", 5.0) }
func botFindRadiusM() float64 {
	if r := config.EnvFloat("TW2_BOT_FIND_R_M", 0); r > 0 {
		return r
	}
	return 50.0 // g_100f2d0 stand-in: search radius when unset
}
func botWalkSpeedMS() float64 {
	if v := config.EnvFloat("TW2_BOT_WALK_SPEED", 0); v > 0 {
		return v
	}
	return 3.0 // g_100f200 stand-in
}
func botAtkIntervalMS() int64 {
	if v := int64(config.EnvInt("TW2_BOT_ATK_MS", 0)); v > 0 {
		return v * 1_000_000
	}
	return 8_000_000_000 // 0x1dcd65000 ns = 8s floor (zword)
}
func botReviveDelayMS() int64 {
	if v := int64(config.EnvInt("TW2_BOT_REVIVE_MS", 0)); v > 0 {
		return v * 1_000_000
	}
	return 12_000_000_000 // 0x2ee0 ms = 12s (zword g_19d7188 default)
}
func botPatrolRadiusM() float64 { return config.EnvFloat("TW2_BOT_PATROL_R_M", 20.0) }
func botArriveM() float64       { return config.EnvFloat("TW2_BOT_ARRIVE_M", 1.5) }
func botSkillCooldownMS() int64 {
	if v := int64(config.EnvInt("TW2_BOT_SKILL_MS", 0)); v > 0 {
		return v * 1_000_000
	}
	return 4_500_000_000 // 0x10c388d00 ns = 4.5s (zword g_19d7190)
}
func botListenR2() float64 {
	r := config.EnvFloat("TW2_BOT_LISTEN_M", 30.0)
	return r * r
}
func botChatEnabled() bool { return config.EnvBool("TW2_BOT_CHAT", true) }
func botFightEnabled() bool { return config.EnvBool("TW2_BOT_FIGHT", true) }
func botWalkEnabled() bool  { return config.EnvBool("TW2_BOT_WALK", true) }

// isBotName mirrors the zword "bot" prefix check (0x3a746f62 = "bot\0" LE).
func isBotName(name string) bool {
	return len(name) >= 3 && strings.EqualFold(name[:3], "bot")
}

// isBotEntry reports whether the world entry belongs to a live bot (the
// s.bots registry) — GM-spawned bots carry bot* names, so registry
// membership is the reliable speaker filter.
func (s *Server) isBotEntry(e *aoiEntry) bool {
	if e == nil {
		return false
	}
	s.botMu.Lock()
	defer s.botMu.Unlock()
	for _, b := range s.bots {
		if b != nil && b.Entry == e {
			return true
		}
	}
	return false
}

// botStep — port of zword botStep @0x994d00. now is passed by botTick.
func (s *Server) botStep(b *botRec, now time.Time) {
	if b == nil {
		return
	}
	e := b.Entry
	if e == nil {
		s.botDrop(b, "no world entry")
		return
	}
	if !s.worldHas(e.Key) {
		s.botDrop(b, "left world")
		return
	}
	b.Space = e.SpaceID
	// dead → revive arm / revive fire.
	if e.Dead {
		if !b.ReviveAt.IsZero() {
			if !now.Before(b.ReviveAt) {
				s.botRevive(b)
				return
			}
			b.State = "reviving"
			return
		}
		s.botArmRevive(b, now)
		return
	}
	// idle chat timer.
	if botChatEnabled() {
		if now.Before(b.NextChatAt) {
			// nothing due
		} else {
			b.NextChatAt = now.Add(botChatDelay())
			s.botSay(b)
		}
	}
	if s.botTeamStep(b) {
		return
	}
	if botFightEnabled() && s.botFight(b, now) {
		return
	}
	if botWalkEnabled() {
		s.botWalk(b, now)
		return
	}
	b.State = "idle"
}

// botFight — port of zword botFight @0x9951a0. Returns true when the bot is
// engaged (fought or approaching); false when no monster was found.
func (s *Server) botFight(b *botRec, now time.Time) bool {
	e := b.Entry
	if e == nil {
		return false
	}
	rng := botAtkRangeM()
	interval := botAtkIntervalMS()
	if b.EngageEID != 0 {
		m := s.monsterGet(b.EngageEID)
		if m == nil || m.Dead {
			b.EngageEID = 0
		} else if m.SpaceOf() != e.SpaceID {
			b.EngageEID = 0
		} else {
			dx := m.Pos[0] - e.Pos[0]
			dz := m.Pos[2] - e.Pos[2]
			dist := math.Hypot(dx, dz)
			if dist <= rng {
				s.botFace(e, m.Pos)
				if m2 := s.monsterGet(b.EngageEID); m2 != nil && !m2.Dead {
					b.State = "fight"
					dmg := chaAtkMulDamage(s.playerAttackDamageOf(e, m2))
					s.landHitMonster(e, m2, dmg)
					s.botTrySkill(b, m2, now)
				}
				b.EngageUntil = now.Add(time.Duration(interval))
				return true
			}
			if now.Before(b.EngageUntil) {
				s.botFace(e, m.Pos)
				b.State = "fight"
				s.botMoveToward(e, m.Pos)
				return true
			}
			b.EngageEID = 0 // engage window expired
		}
	}
	// no target: find the nearest monster and engage.
	m := s.botFindMonster(b)
	if m == nil {
		return false
	}
	b.EngageEID = m.EID
	b.EngageUntil = now.Add(time.Duration(interval))
	b.HasTarget = false
	s.botFace(e, m.Pos)
	b.State = "fight"
	s.botMoveToward(e, m.Pos)
	slog.Printf("botFight: bot=%s engage mon=%d(%q) lv=%d hp=%d/%d",
		b.Key, m.EID, m.Name, m.Lv, m.Hp, m.Mhp)
	return true
}

// botFindMonster — port of zword botFindMonster @0x995900: nearest live
// spawned monster of the bot's space within the find radius.
func (s *Server) botFindMonster(b *botRec) *monsterRec {
	if b == nil || b.Entry == nil {
		return nil
	}
	e := b.Entry
	radius := botFindRadiusM()
	monstersMu.RLock()
	snap := make([]*monsterRec, 0, len(monsters))
	for _, m := range monsters {
		snap = append(snap, m)
	}
	monstersMu.RUnlock()
	var best *monsterRec
	bestD := radius
	for _, m := range snap {
		if m == nil || m.Dead || !m.Spawned {
			continue
		}
		if m.SpaceOf() != e.SpaceID {
			continue
		}
		dx := m.Pos[0] - e.Pos[0]
		dz := m.Pos[2] - e.Pos[2]
		d := math.Hypot(dx, dz)
		if d < bestD {
			bestD = d
			best = m
		}
	}
	return best
}

// botArmRevive — port of zword botArmRevive @0x99d960.
func (s *Server) botArmRevive(b *botRec, now time.Time) {
	if b == nil {
		return
	}
	delay := time.Duration(botReviveDelayMS())
	b.ReviveAt = now.Add(delay)
	b.EngageEID = 0
	b.State = "reviving"
	slog.Printf("botArmRevive: bot=%s reviveAt=%s delay=%s",
		b.Key, b.ReviveAt.Format("15:04:05"), delay)
}

// botRevive — port of zword botRevive @0x99dc20: DEAD→ALIVE at full HP,
// position restored to Home, aoi sync + viewer broadcast.
func (s *Server) botRevive(b *botRec) {
	if b == nil {
		return
	}
	e := b.Entry
	if e == nil {
		return
	}
	e.Dead = false
	e.DeadAt = time.Time{}
	mhp := config.MaxHPForSchool(e.School, max1(e.Level, 1))
	e.HP = mhp
	b.ReviveAt = time.Time{}
	b.State = "idle"
	b.HasTarget = false
	b.NextChatAt = time.Time{}
	// pos := home (zword copies rec home into entry pos + aoiSyncPos).
	e.Pos = b.Home
	s.aoiSyncPos(e)
	s.broadcastToViewersOfPlayer(e, protocol.BuildChatByID(2, uint32(e.WireEID),
		fmt.Sprintf("%s 复活了", e.Name), e.Name, "", 0, 0))
	slog.Printf("botRevive: bot=%s eid=%d hp=%d/%d pos=(%.1f,%.1f,%.1f)",
		b.Key, e.EID, e.HP, mhp, e.Pos[0], e.Pos[1], e.Pos[2])
}

// botWalk — port of zword botWalk @0x995e00: rest timer → idle; patrol
// point pick; arrival → idle + rest; else step + face + aoiSyncPos.
func (s *Server) botWalk(b *botRec, now time.Time) {
	if b == nil {
		return
	}
	e := b.Entry
	if e == nil {
		return
	}
	if now.Before(b.RestUntil) {
		b.State = "idle"
		return
	}
	if !b.HasTarget {
		s.botPickPatrolPoint(b)
		b.HasTarget = true
	}
	dx := b.Target[0] - e.Pos[0]
	dz := b.Target[2] - e.Pos[2]
	dist := math.Hypot(dx, dz)
	// zword botWalk @0x995e00: dist <= g_100f070 (arrival radius) → arrived:
	// clear target, idle + rest (botIntn(3000)+1000 ms); else step toward.
	if dist <= botArriveM() {
		b.HasTarget = false
		b.State = "idle"
		rest := time.Duration((botIntn(3000) + 1000)) * time.Millisecond
		b.RestUntil = now.Add(rest)
		return
	}
	speed := botWalkSpeedMS()
	dt := monsterTickDT()
	step := speed * dt
	if step > dist {
		step = dist
	}
	e.Pos[0] += dx / dist * step
	e.Pos[2] += dz / dist * step
	s.botFace(e, b.Target)
	b.State = "walk"
	s.aoiSyncPos(e)
	if s.grid != nil {
		s.grid.gridSyncPos(e)
	}
}

// botMoveToward — port of zword botMoveToward @0x995bc0: one step toward
// pos at walk speed × tick dt, then aoiSyncPos.
func (s *Server) botMoveToward(e *aoiEntry, pos [3]float64) {
	if e == nil {
		return
	}
	dx := pos[0] - e.Pos[0]
	dz := pos[2] - e.Pos[2]
	dist := math.Hypot(dx, dz)
	if dist <= 0.05 {
		return
	}
	if dist >= 1000 {
		return // g_100ef48 stand-in: absurd distance = teleport-ish, skip
	}
	speed := botWalkSpeedMS()
	step := speed * monsterTickDT()
	if step > dist {
		step = dist
	}
	e.Pos[0] += dx / dist * step
	e.Pos[2] += dz / dist * step
	s.aoiSyncPos(e)
	if s.grid != nil {
		s.grid.gridSyncPos(e)
	}
}

// botFace — port of zword botFace @0x995d40: yaw toward pos (atan2, client
// convention 0=+z), HasDir set.
func (s *Server) botFace(e *aoiEntry, pos [3]float64) {
	if e == nil {
		return
	}
	dx := pos[0] - e.Pos[0]
	dz := pos[2] - e.Pos[2]
	if dx == 0 && dz == 0 {
		return
	}
	e.Yaw = atan2Deg(dx, dz)
	e.HasDir = true
}

// botTeamStep — zword botTeamStep: when following, step toward the
// follow position; returns true when the step consumed the tick.
func (s *Server) botTeamStep(b *botRec) bool {
	if b == nil || !b.Following || b.Entry == nil {
		return false
	}
	dx := b.FollowPos[0] - b.Entry.Pos[0]
	dz := b.FollowPos[2] - b.Entry.Pos[2]
	if math.Hypot(dx, dz) < botArriveM() {
		return false
	}
	s.botMoveToward(b.Entry, b.FollowPos)
	b.State = "follow"
	return true
}

// botSay — port of zword botSay @0x995120: pick an idle chat line and say
// it raw.
func (s *Server) botSay(b *botRec) {
	if b == nil || b.Entry == nil {
		return
	}
	line := botChatLineFor(b)
	s.botSayRaw(b, line)
}

// botSayRaw — zword botSayRaw: chat frame to the bot session + viewers.
func (s *Server) botSayRaw(b *botRec, line string) {
	if b == nil || b.Entry == nil || line == "" {
		return
	}
	e := b.Entry
	pkt := protocol.BuildChatByID(0, uint32(e.WireEID), line, e.Name, "", 0, 0)
	if e.Sess != nil {
		s.rawSend(e.Sess, pkt)
	}
	s.broadcastToViewersOfPlayer(e, pkt)
	slog.Printf("botSayRaw: bot=%s line=%q", b.Key, truncateForLog(line, 60))
}

// botSayChatLines — idle chat pool (zword botChatLinePool stand-in: the
// binary loads configured lines; without config a small native pool keeps
// the behavior visible).
var botSayChatLines = []string{
	"今天天氣唔錯",
	"邊度有怪打？",
	"先練級住",
	"有冇人組隊？",
	"呢度风景唔错",
	"jmp 好难升",
	"撳错咗技能...",
	"收工未？",
}

func botChatLineFor(b *botRec) string {
	if len(botSayChatLines) == 0 {
		return ""
	}
	return botSayChatLines[botIntn(len(botSayChatLines))]
}

// botHearChat — port of zword botHearChat @0x99b400. speaker is the chat
// origin (nil = system). Matches reply rules, filters same-space +
// listen-radius + reply-ready bots, then schedules delayed raw replies.
func (s *Server) botHearChat(speaker *aoiEntry, text string) {
	if !botChatEnabled() || !botFightEnabled() {
		return // zword: g_19d6b66 (chat) && g_19d6b64 (bots on)
	}
	if speaker == nil || strings.TrimSpace(text) == "" {
		return
	}
	// zword skips bot speakers (the "bot" name prefix check @0x99b400);
	// GM-spawned bots are identified by registry membership instead.
	if s.isBotEntry(speaker) {
		return
	}
	rules := botMatchRules(text)
	if len(rules) == 0 {
		return
	}
	now := time.Now()
	space := speaker.SpaceID
	cands := []*botRec{}
	for _, b := range s.botSnapshot() {
		if b == nil || b.Entry == nil {
			continue
		}
		if b.Entry == speaker {
			continue
		}
		if b.Entry.SpaceID != space {
			continue
		}
		if r2 := botListenR2(); r2 > 0 {
			dx := b.Entry.Pos[0] - speaker.Pos[0]
			dz := b.Entry.Pos[2] - speaker.Pos[2]
			if dx*dx+dz*dz > r2 {
				continue
			}
		}
		if !botReplyReady(b, now) {
			continue
		}
		cands = append(cands, b)
		if len(cands) >= 8 {
			break
		}
	}
	if len(cands) == 0 {
		return
	}
	// zword: <4 candidates → all reply; else 25% chance of a single replier.
	n := len(cands)
	if n >= 4 && botIntn(100) >= 25 {
		n = 1
	} else if n >= 4 {
		n = 2
	}
	if n > len(cands) {
		n = len(cands)
	}
	// shuffle-pick n (zword botIntn swap-select).
	picked := make([]*botRec, 0, n)
	rem := append([]*botRec{}, cands...)
	for i := 0; i < n && len(rem) > 0; i++ {
		j := botIntn(len(rem))
		picked = append(picked, rem[j])
		rem[j] = rem[len(rem)-1]
		rem = rem[:len(rem)-1]
	}
	for _, b := range picked {
		rule := rules[botIntn(len(rules))]
		line := botPickLine(rule)
		if line == "" {
			continue
		}
		line = botFillVarsFor(speaker, line)
		delay := time.Duration(botIntn(3300)) * time.Millisecond
		bb := b
		ll := line
		s.afterFunc(func() {
			if botReplyReady(bb, time.Now()) {
				bb.LastReplyAt = time.Now()
				s.botSayRaw(bb, ll)
			}
		})
		_ = delay
		slog.Printf("botHearChat: speaker=%q text=%q → bot=%s line=%q",
			speaker.Name, truncateForLog(text, 40), b.Key, truncateForLog(line, 60))
	}
}

// botMatchRules — port of zword botMatchRules @0x99ade0: lowercase the
// text, match against the configured rule keys (substring, case-folded);
// returns the matching rules (max 2 per zword). Without config a built-in
// keyword table keeps the behavior live.
func botMatchRules(text string) []botReplyRule {
	low := strings.ToLower(text)
	var out []botReplyRule
	for _, r := range botReplyRules {
		for _, k := range r.keys {
			if strings.Contains(low, strings.ToLower(k)) {
				out = append(out, r)
				break
			}
		}
		if len(out) >= 2 {
			break
		}
	}
	return out
}

// botReplyRules — built-in reply table (zword loads from config; stand-in).
var botReplyRules = []botReplyRule{
	{keys: []string{"組隊", "组队", "team", "one"}, lines: []string{"等陣，補給完就嚟", "我等級仲差少少"}},
	{keys: []string{"怪", "mon", "打邊", "練功"}, lines: []string{"北門嗰頭有狼，一齊去？", "邊度都得，主要係人多"}},
	{keys: []string{"你好", "hello", "hi", "早晨", "收工"}, lines: []string{"你好", "嗨，有咩事？"}},
	{keys: []string{"賣", "买", "買", "store", "shop"}, lines: []string{"我冇嘢賣，淨係得技能", "搵老張啦，佢有貨"}},
}

// botPickLine — port of zword botPickLine: random line of the rule.
func botPickLine(r botReplyRule) string {
	if len(r.lines) == 0 {
		return ""
	}
	return r.lines[botIntn(len(r.lines))]
}

// botFillVarsFor — port of zword botFillVarsFor: {name}-style placeholders
// filled from the speaker entry.
func botFillVarsFor(speaker *aoiEntry, line string) string {
	if speaker == nil {
		return line
	}
	return strings.ReplaceAll(line, "{name}", speaker.Name)
}

// botReplyReady — port of zword botReplyReady @0x99b080: per-bot reply
// cooldown (default 3s) so a chat burst doesn't machine-gun replies.
func botReplyReady(b *botRec, now time.Time) bool {
	if b == nil {
		return false
	}
	if b.LastReplyAt.IsZero() {
		return true
	}
	return now.After(b.LastReplyAt.Add(3 * time.Second))
}

// botPickPatrolPoint — port of zword botPickPatrolPoint @0x9961a0: random
// point within the patrol radius of home (zword: home ± radius via two
// botFloat draws; radius g_19d7180, unset → keep home).
func (s *Server) botPickPatrolPoint(b *botRec) {
	r := botPatrolRadiusM()
	if r <= 0 {
		b.Target = b.Home
		return
	}
	ang := botFloat() * 2 * math.Pi
rad := (botFloat() + botFloat()) * 0.5 * r
	b.Target = [3]float64{b.Home[0] + math.Cos(ang)*rad, b.Home[1], b.Home[2] + math.Sin(ang)*rad}
}

// botFloat — zword botFloat: uniform [0,1).
func botFloat() float64 { return rand.Float64() }

// botTrySkill — port of zword botTrySkill @0x99d720: when the skill
// cooldown (g_19d7190, default 4.5s) has elapsed, fire the next rotating
// skill from SkillList through the onUseSkill body shape.
func (s *Server) botTrySkill(b *botRec, m *monsterRec, now time.Time) {
	if b == nil || m == nil {
		return
	}
	if len(b.SkillList) == 0 {
		return
	}
	if now.Before(b.NextSkillAt) {
		return
	}
	b.NextSkillAt = now.Add(time.Duration(botSkillCooldownMS()))
	id := b.SkillList[b.SkillIdx%len(b.SkillList)]
	b.SkillIdx++
	if b.Entry == nil {
		return
	}
	// onUseSkill body: [u32 skillID][u16 targetEID][u8 flag=1][u32 target].
	body := append(u32le(uint32(id)), u16le(uint16(m.EID))...)
	body = append(body, 1)
	body = append(body, u32le(uint32(m.EID))...)
	slog.Printf("botTrySkill: bot=%s skill=%d mon=%d(%q)", b.Key, id, m.EID, m.Name)
	s.onUseSkillRaw(b.Entry.Sess, body)
}

// onUseSkillRaw — fire a use-skill frame for a bot session (the IE 0x0D
// handler body without the client-interface ack).
func (s *Server) onUseSkillRaw(sess *session.Session, body []byte) {
	if sess == nil {
		return
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x0D, body, len(body), len(body), 0, 0))
}