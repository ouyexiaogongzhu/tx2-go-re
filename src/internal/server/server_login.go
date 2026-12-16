package server

import (
	"errors"
	"fmt"
	"net"
	"time"

	"tx2/internal/config"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

// ---------------------------------------------------------------- login channel

func (s *Server) onLoginPacket(sess *session.Session, body []byte) {
	pk := protocol.ParseLoginRequest(body)
	if pk == nil {
		slog.Printf("onLoginPacket: parse fail len=%d", len(body))
		return
	}
	if pk.Account != "" {
		sess.Account = pk.Account
	}
	// task5c: 原版 gate.log 會話日誌 — requestID 用嚟 gate↔map 關聯
	// （login frame requestID@4，old-dial tx2_session.py baseAppLogin byReq 綁定）。
	s.Log.Infof("login reqID=%d account=%q acks=%d peer=%s", pk.RequestID, pk.Account, pk.AckCount, sess.Tag)
	slog.Printf("onLoginPacket: account=%q reqID=%d acks=%d", pk.Account, pk.RequestID, pk.AckCount)
	if len(pk.Acks) > 0 {
		sess.LastAckedClientSeq = int64(pk.Acks[len(pk.Acks)-1])
	}
	s.onLoginPacketLocked(sess, body)
}

func (s *Server) onLoginPacketLocked(sess *session.Session, body []byte) {
	pk := protocol.ParseLoginRequest(body)
	acct := sess.Account
	if pk != nil && pk.Account != "" {
		acct = pk.Account
	}
	if acct == "" {
		s.sendLoginFail(sess, "missing account")
		return
	}
	// Password validation: when the store knows the account, verify the
	// client digest; fresh accounts pass through (actcode gate handles codes).
	if s.Store != nil {
		// R193: the account key swallows the 32200 plaintext and ignores
		// the password segment; an empty segment stays empty so Login
		// yields ErrNoPasswordSent for passwordless-but-known accounts.
		digest := ""
		if pk != nil && pk.PwdDigest != "" {
			digest = pk.PwdDigest
		}
		ok, err := s.Store.Login(acct, digest)
		switch {
		case errors.Is(err, store.ErrNoPasswordSent):
			sess.Rejected = true
			s.sendLoginFail(sess, "no password sent")
			return
		case errors.Is(err, store.ErrWrongPassword):
			sess.Rejected = true
			s.sendLoginFail(sess, "bad password")
			return
		case err == nil && !ok:
			// digest mismatch only rejects when a real password is set
			if s.accountHasPassword(acct) {
				sess.Rejected = true
				s.sendLoginFail(sess, "bad password")
				return
			}
		}
		// R193: empty password segment on a passwordless account is a
		// distinct rejection (ErrNoPasswordSent), not a silent pass.
	}
	sess.PwdOK = true
	sess.Account = acct
	slog.Printf("onLoginPacketLocked: account=%q accepted", acct)
	s.sendLoginStatus(sess, 0)
	s.onAccountLogin(sess, body)
}

func (s *Server) onLoginPacket_fm(sess *session.Session, body []byte) {
	s.onLoginPacket(sess, body)
}

func (s *Server) onBaseAppLogin(sess *session.Session, body []byte) {
	sess.BaseSessionKey = sess.LoginSessionKey + 0x1000
	// task5c: baseapp 通道綁定日誌（gate↔map requestId 關聯：loginKey/baseKey
	// 同一 session 兩邊都 log，對照 old-dial tx2_session.py baseAppLogin byReq）。
	s.Log.Infof("baseapp login tag=%s loginKey=%d baseKey=%d account=%q", sess.Tag, sess.LoginSessionKey, sess.BaseSessionKey, sess.Account)
	slog.Printf("onBaseAppLogin: %q baseKey=%d", sess.Tag, sess.BaseSessionKey)
	s.onBaseAppPacketLocked(sess, body)
}

func (s *Server) onBaseAppPacket(sess *session.Session, body []byte) {
	s.onBaseAppPacketLocked(sess, body)
}

func (s *Server) onBaseAppPacketLocked(sess *session.Session, body []byte) {
	pk := protocol.ParseBaseAppPacket(body)
	if pk == nil {
		s.logUnknownIe(0, len(body))
		return
	}
	if pk.HasSeq {
		sess.LastAckedClientSeq = int64(pk.Seq)
	}
	sess.BundleSeen++
	if len(pk.Acks) > 0 {
		sess.LastAckedClientSeq = int64(pk.Acks[len(pk.Acks)-1])
	}
	for _, ie := range pk.IEs {
		if ie == nil {
			continue
		}
		s.dispatchIE(sess, ie)
	}
	// reliable-channel ack of client seq (pk-fdd15921: first seq=0 must be acked)
	if pk.HasSeq {
		s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
	}
}

func (s *Server) onBaseAppPacket_fm(sess *session.Session, body []byte) {
	s.onBaseAppPacketLocked(sess, body)
}

// dispatchIE routes a baseapp IE by inner id.
func (s *Server) dispatchIE(sess *session.Session, ie *protocol.IE) {
	switch ie.ID {
	case 0x01:
		s.onAccountLogin(sess, ie.Body)
	case 0x02:
		s.onSelectCharacter(sess, ie.Body)
	case 0x03:
		s.onCreateCharacter(sess, ie.Body)
	case 0x08:
		s.onC2SSubSlot(sess, ie.Body)
	case 0x0A:
		s.onAvatarUpdate(sess, ie.Body)
	case 0x0B:
		s.onPoseUpdate(sess, ie.Body)
	case 0x0C:
		s.onChatIE(sess, ie.Body)
	case 0x0D:
		s.onUseSkill(sess, ie.Body)
	case 0x0E:
		s.onUseCommonItem(sess, ie.Body)
	case 0x10:
		s.onSetSignal(sess, ie.Body)
	case 0x11:
		s.onDoEmote(sess, ie.Body)
	case 0x12:
		s.onSitDown(sess, ie.Body)
	case 0x14:
		s.onShapeShift(sess, ie.Body)
	case 0x15:
		s.onStoneBind(sess, ie.Body)
	case 0x16:
		s.onStoneUse(sess, ie.Body)
	case 0x23:
		s.onQuestNpcTouchIE(sess, ie.Body)
	case 0x25:
		s.onAcceptQuestIE(sess, ie.Body)
	case 0x82:
		// attack uplink inside b8 bundle (pk-20603134): u32 cellEID(=0) + u32 OBJECT_ID
		s.onAttackIE(sess, ie.Body)
	default:
		s.logUnknownIe(ie.ID, ie.Len)
	}
}

// onAccountLogin: pk-e60ec2d5 — loginReply needs eid=1 (Account entity) +
// A4 ordered envelope + independent RESET_ENTITIES(0x05, FIXED 1B keepBase=0)
// after SELECT REPLY.
func (s *Server) onAccountLogin(sess *session.Session, body []byte) {
	if s.Store == nil {
		s.sendLoginFail(sess, "no store")
		return
	}
	sess.SentAccountEntity = true
	acc := protocol.BuildCreateEntity(1, 0, [3]float32{0, 0, 0}, [3]float64{0, 0, 0}, nil, 0x06, 0, 0)
	s.rawSend(sess, acc)
	sess.Selected = ""
	// task9: charlist rides the account-login reply (dial2 parity: the client
	// gets its character page right after loginReply, not only after create).
	s.sendCharacterListNow(sess)
	slog.Printf("onAccountLogin: account entity sent for %q", sess.Account)
}

func (s *Server) sendLoginStatus(sess *session.Session, status uint32) {
	ip := "127.0.0.1"
	port := uint32(0)
	if s.baseSock != nil {
		if ua, ok := s.baseSock.LocalAddr().(*net.UDPAddr); ok {
			ip = ua.IP.String()
			port = uint32(ua.Port)
		}
	}
	pkt := protocol.BuildLoginReply(status, ip, port, len(sess.Account), sess.Account)
	s.rawSend(sess, pkt)
	sess.SentLoginStatus2 = status == 0
	// RESET_ENTITIES 0x05 fixed 1B keepBase=0 (pk-e60ec2d5)
	s.sendClientInterfaceFixed(sess, 0x05, []byte{0})
}

func (s *Server) sendLoginFail(sess *session.Session, reason string) {
	sess.Rejected = true
	s.rawSend(sess, protocol.BuildLoginStatus(1, 0, "127.0.0.1", 0, 0))
	// task5c: 原版拒絕日誌 — reason + session key 方便 gate↔map 對帳。
	s.Log.Errorf("login rejected tag=%s loginKey=%d reason=%s", sess.Tag, sess.LoginSessionKey, reason)
	slog.Printf("sendLoginFail %q: %s", sess.Tag, reason)
}

// ---------------------------------------------------------------- charlist

func (s *Server) onRequestCharList(sess *session.Session, body []byte) {
	s.sendCharacterListNow(sess)
}

func (s *Server) sendCharacterList(sess *session.Session) {
	s.sendCharacterListNow(sess)
}

func (s *Server) sendCharacterListNow(sess *session.Session) {
	if s.Store == nil || sess.Account == "" {
		slog.Printf("sendCharacterListNow: no account for %s", sess.Tag)
		return
	}
	chars, err := s.Store.ListCharacters(sess.Account)
	if err != nil {
		s.sendLoginFail(sess, "charlist: "+err.Error())
		return
	}
	// charlist frame: count header + per-char detail + trailing byte (pk-d2b991c9)
	var out []byte
	sex, race, classIdx := uint8(0), uint8(0), uint8(0)
	name := ""
	if len(chars) > 0 {
		name = chars[0].Name
	}
	out = append(out, protocol.BuildCharacterCount(uint32(len(chars)), sex, race, classIdx, name, 0, 0)...)
	for i, c := range chars {
		var look [25]byte
		if b, err := hexBytes(c.Appearance); err == nil && len(b) >= 25 {
			copy(look[:], b[:25])
		}
		var extra [10]byte
		copy(extra[:2], u16le(uint16(c.Slot+i)))
		face := uint8(0)
		if c.Birthplace >= 0 && c.Birthplace < 256 {
			face = uint8(c.Birthplace)
		}
		out = append(out, protocol.BuildCharacterDetail(int64ToU32(c.ID), sex, c.Name, face, look,
			uint16(c.SpaceID), extra, 0, 0, 0)...)
	}
	out = append(out, 0x00) // trailing byte, pk-d2b991c9 charlist 尾byte
	s.rawSend(sess, protocol.BuildClientInterface(0x07, out, len(out), len(out), 0, 0))
	sess.SentCharList = true
	slog.Printf("sendCharacterListNow: %d chars for %q (%d bytes)", len(chars), sess.Account, len(out))
}

func (s *Server) onCreateCharacter(sess *session.Session, body []byte) {
	ie, err := protocol.ParseCreateCharacter(body)
	if err != nil || ie == nil {
		slog.Printf("onCreateCharacter: parse err %v", err)
		return
	}
	if ie.Error != "" {
		slog.Printf("onCreateCharacter: client error %q", ie.Error)
		return
	}
	if s.Store == nil {
		return
	}
	c := &store.Character{
		Account: sess.Account, Name: ie.Name, NameHex: ie.NameHex,
		Level: 1, Appearance: ie.NameHex, Birthplace: ie.Birthplace,
		CreatedAt: time.Now().Format(time.RFC3339),
		SpaceID: 1,
	}
	// task9: pick the next free slot — Slot defaulted to 0, so a second
	// create on the same account hit UNIQUE(account, slot).
	if sqlDB := s.Store.SQLDB(); sqlDB != nil {
		var nextSlot int
		_ = sqlDB.QueryRow(`SELECT COALESCE(MAX(slot)+1, 0) FROM characters WHERE account = ?`, sess.Account).Scan(&nextSlot)
		c.Slot = nextSlot
	}
	if err := s.Store.AddCharacter(c); err != nil {
		slog.Printf("onCreateCharacter: add %q: %v", ie.Name, err)
		return
	}
	sess.Selected = ie.Name
	slog.Printf("onCreateCharacter: created %q", ie.Name)
	s.sendCharacterListNow(sess)
}

func (s *Server) onSelectCharacter(sess *session.Session, body []byte) {
	ie, err := protocol.ParseSelectCharacter(body)
	if err != nil || ie == nil {
		slog.Printf("onSelectCharacter: parse err %v", err)
		return
	}
	name := ie.Name
	if name == "" {
		name = sess.Selected
	}
	s.selectCharacter(sess, name)
}

func (s *Server) selectCharacter(sess *session.Session, name string) {
	if s.Store == nil || name == "" {
		s.sendLoginFail(sess, "select: bad name")
		return
	}
	c, err := s.Store.FindCharacterByNameGlobal(name)
	if err != nil || c == nil {
		s.sendLoginFail(sess, "select: no char "+name)
		return
	}
	if c.Account != "" && c.Account != sess.Account {
		s.sendLoginFail(sess, "select: not your char")
		return
	}
	sess.Selected = c.Name
	sess.CharDBID = c.ID
	sess.AvatarDbid = c.AvatarDbid
	eid := s.avatarIDAlloc()
	e := &aoiEntry{
		Key: worldKey(eid, c.SpaceID), Sess: sess, EID: eid, WireEID: eid,
		Name: c.Name, NameHex: gbkHexOf(c.Name),
		AppearanceHex: c.Appearance, PhysiqueHex: c.Physique,
		SpaceID: c.SpaceID, Pos: [3]float64{c.PosX, c.PosY, c.PosZ},
		Home:       [3]float64{c.PosX, c.PosY, c.PosZ},
		BirthplaceIdx: c.Birthplace, BirthBP: c.BirthBP,
		RoleLoaded: true, Cash: c.Cash, PP: c.PP, HP: c.HP, SP: c.SP,
		Level: c.Level, Exp: c.Exp, School: c.School,
		Inventory: c.Inventory, Equipment: c.Equipment, Skills: c.Skills,
		SkillData: c.SkillData, Shortcut: c.Shortcut, Friends: c.Friends,
		VehicleID: int32(c.VehicleID), AttribPoint: c.AttribPoint,
		AttribAdd: c.AttribAdd, AttribSpent: c.AttribSpent,
		StoneRebind: c.StoneRebind, StoneBackAt: c.StoneBackAt,
		Quests: c.Quests, QuestFlags: c.QuestFlags,
		EnteredAt: time.Now(), Dead: c.Dead,
	}
	if e.HP <= 0 {
		e.HP = config.MaxHPForSchool(c.School, max1(c.Level, 1))
	}
	for _, sl := range c.Souls.List {
		e.Souls = append(e.Souls, protocol.SoulVal{
			Index: sl.Slot, Prototype: sl.Prototype, Power: sl.Power,
			MaxSsLv: sl.MaxSsLv, SsCost: sl.SsCost, TTL: sl.TTL,
		})
	}
	e.LoadInited = true
	e.LoadMax = config.MaxLoadFinal(10, c.Level)
	e.LoadCur = e.LoadMax
	s.worldSet(e.Key, e)
	s.gridAfterTeleportLocked(e)
	sess.AvatarID = eid
	sess.InWorldAt = time.Now()
	slog.Printf("select %q eid=%d space=%d", c.Name, eid, c.SpaceID)
	// world entry bundle (pk-9aade2be): synthesize coherent frame set
	s.autoEnterAfterCreate(e)
}

// autoEnterAfterCreate synthesizes the four world-entry frame classes the
// client expects (pk-9aade2be): 0x08 spaceData, pre-CCP self-enter
// (createBasePlayer 0x06 → 0x0C enterAoI → createCellPlayer 0x07 + tail 00,
// pk-354228ba), client attribute stream on the 0x40 channel (pk-ea5246f7),
// 0x09 spaceViewport 13B, then the 42B EW2CCP (pk-5567ee94).
func (s *Server) autoEnterAfterCreate(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	sess := e.Sess
	entries := [16]uint32{}
	// 0x08 spaceData: binary selectCharacter (tw2server 0x965500+, line ~985)
	// sends exactly ONE BuildSpaceData(space, path) — the 78B key=0 second
	// frame was a go-re invention; the 22B shape the task mentions is
	// BuildSpaceDataTod, emitted by sendWorldTimeForSpace (round-2 evidence).
	s.rawSend(sess, protocol.BuildSpaceData(e.SpaceID, 1, 512, 512, 8, entries, "universes/eg/jl", 0, 0))
	// world-time Tod frame (binary sendWorldTimeForSpace: BuildSpaceDataTod
	// (space,0,0,0,0,0) = 22B via CI(8), raw-sent after spaceData)
	s.sendWorldTimeForSpace(sess, e.SpaceID)
	// pre-CCP self-enter
	base := protocol.BuildCreateBasePlayer(uint32(e.WireEID), uint16(e.School), 0, 0)
	s.rawSend(sess, protocol.BuildEntityClientMethod(0x06, uint32(e.WireEID), base, 0, 0, 0))
	enterAoi := protocol.BuildEnterAoI(uint32(e.WireEID), 0, 0, 0)
	s.rawSend(sess, protocol.BuildEntityClientMethod(0x0C, uint32(e.WireEID), enterAoi, 0, 0, 0))
	// createCellPlayer 0x07: binary selectCharacter line ~1840 sends
	// BuildCellPlayerHeaderV(space, 0, vals, attrPayload) DIRECTLY via
	// rawSend — no entity-method eid wrapper, no u32 length prefix, and the
	// payload IS the cell-player attr stream (binary BuildCellPlayerAttrStream
	// output), tail byte included in the stream itself.
	attrPayload := protocol.BuildCellPlayerAttrStream(nil, nil, nil)
	cell := protocol.BuildCellPlayerHeaderV(e.SpaceID, 0,
		[6]float32{float32(e.Pos[0]), float32(e.Pos[1]), float32(e.Pos[2]), 0, 0, 0}, attrPayload, 0, 0)
	s.rawSend(sess, cell)
	// client attribute stream
	s.sendAvatarAttributes(e)
	// 0x09 spaceViewport fixed 13B
	s.rawSend(sess, protocol.BuildClientInterfaceFixed(0x09, viewportPkt13(e), 13, 0, 0, 0))
	// EW2CCP: binary emits NO 0x0E frame in selectCharacter (round-2 sweep:
	// zero BuildClientInterface(0xe) sites). The 42B vs 45B dispute is moot
	// server-side; keep the go-re frame for client parity (pk-5567ee94) but
	// size it to the real body: 4+4+1+36 = 45B.
	body := make([]byte, 0, 45)
	body = append(body, u32le(e.SpaceID)...)
	body = append(body, u32le(uint32(e.WireEID))...)
	body = append(body, 0x6f)
	body = append(body, ew2ccpProps()...)
	s.rawSend(sess, protocol.BuildClientInterface(0x0E, body, len(body), 0, 0, 0))
	sess.PreEntryDone = true
	s.afterEnterForcedPosition(e)
	slog.Printf("autoEnter: eid=%d space=%d pos=%s", e.EID, e.SpaceID, posStr(e.Pos))
}

// sendAvatarAttributes pushes the client attribute stream. lv/aspect/physique
// only ride the messageID&0x40 channel (pk-ea5246f7).
func (s *Server) sendAvatarAttributes(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	eid := uint32(e.WireEID)
	ch := uint64(0x40)
	if e.Level > 0 {
		// task9: BuildEntityProperty nil-drops propType>0x3f (158|0x40=222);
		// the 0x40 channel family rides BuildAvatarPropUpdate (msgID=propType-0x40)
		// like exp/cash/speed/lv already do.
		s.rawSend(e.Sess, protocol.BuildAvatarPropUpdate(eid, 158|ch, u32le(uint32(e.Level)), 0, 0, 0))
	}
	attrCfg := []byte{}
	if b, err := hexBytes(e.PhysiqueHex); err == nil && len(b) > 0 {
		attrCfg = b
	}
	stream := protocol.BuildCellPlayerAttrStream(attrCfg, nil, nil)
	s.rawSend(e.Sess, protocol.BuildAvatarPropUpdate(eid, 160|ch, stream, 0, 0, 0))
	// shapeshift: dataID45=(0,0) explicit; empty block would stick client at <Default> (pk-5567ee94)
	s.rawSend(e.Sess, protocol.BuildShapeshiftProperty(eid, 45, 0, 0, 0))
	s.rawSend(e.Sess, protocol.BuildRoleNameProperty(eid, e.Name, 0, 0))
	s.rawSend(e.Sess, protocol.BuildExpPropUpdate(eid, uint32(e.Exp), 0, 0))
	s.rawSend(e.Sess, protocol.BuildCashPropUpdate(uint32(e.Cash), 0, 0, 0))
	s.rawSend(e.Sess, protocol.BuildSpeedPropUpdate(eid, 100, 100, 100, 0, 0))
	s.rawSend(e.Sess, protocol.BuildLvPropUpdate(eid, uint32(e.Level), 0, 0))
	sess := e.Sess
	sess.SentAttrs = true
	sess.SentAvatar = true
}

// ew2ccpProps: pk-5567ee94 _ccp_props = [1,45] + 02 00... (shapeshift dataID45=(0,0))
func ew2ccpProps() []byte {
	b := []byte{0x01, 45, 0x02}
	for i := 0; i < 33; i++ {
		b = append(b, 0x00)
	}
	return b
}

func viewportPkt13(e *aoiEntry) []byte {
	b := make([]byte, 0, 13)
	b = append(b, u32le(e.SpaceID)...)
	b = append(b, f32le(float32(e.Pos[0]))...)
	b = append(b, f32le(float32(e.Pos[1]))...)
	b = append(b, f32le(float32(e.Pos[2]))...)
	return b
}

// sendWorldTimeForSpace mirrors binary sendWorldTimeForSpace (tw2server
// 0x965fc0): BuildSpaceDataTod(space,0,0,0,0,0) = 22B frame via CI(8),
// raw-sent to the selecting session right after spaceData.
func (s *Server) sendWorldTimeForSpace(sess *session.Session, space uint32) {
	if sess == nil {
		return
	}
	s.rawSend(sess, protocol.BuildSpaceDataTod(space, 0, 0, 0, 0, 0, 0, 0))
}

func (s *Server) onSession(key string, sess *session.Session) {
	s.InjectSession(key, sess)
	if s.onCharOnline != nil {
		s.onCharOnline(key, nil, sess.Account)
	}
}

// onC2SSubSlot: C2S enableEntities=b8 inner id 0x08 (19B) per pk-fdd15921.
func (s *Server) onC2SSubSlot(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	if e == nil {
		return
	}
	sess.ReqEntityUpdates++
	if len(body) >= 19 {
		slog.Printf("onC2SSubSlot: enableEntities seq=%d", u32at(body, 0))
		s.rawSendQuiet(sess, protocol.BuildUpdateEntity(uint32(e.WireEID), nil, 0, 0x13, 0, 0))
	}
}

func (s *Server) onReqEntityUpdate(sess *session.Session, body []byte) {
	sess.ReqEntityUpdates++
	e := s.entryOfSession(sess)
	if e == nil {
		return
	}
	s.rawSend(sess, protocol.BuildCreateEntity(uint32(e.WireEID), uint16(e.Type),
		[3]float32{float32(e.Pos[0]), float32(e.Pos[1]), float32(e.Pos[2])},
		[3]float64{e.Yaw, e.Pitch, 0}, nil, 0x06, 0, 0))
}

// ---------------------------------------------------------------- entity sync in

// onAvatarUpdate tolerates both length families: Implicit=16B
// (pos12+dir3+refNum1), Explicit=21B (+vehicleID4+flags1) per 14.4.1
// direct read; claim #926 measured 20/28 — all four accepted
// (pk-bc6143b4 / pk-f7f75a3c).
func (s *Server) onAvatarUpdate(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	if e == nil {
		return
	}
	sess.AvatarUpdates++
	var pos [3]float64
	var yawB, pitchB int8
	off := 0
	switch len(body) {
	case 16, 20, 21, 28:
		pos[0] = f64at(body, off)
		off += 8
		pos[1] = f64at(body, off)
		off += 8
		if len(body) >= off+2 {
			yawB = int8(body[off])
			pitchB = int8(body[off+1])
		}
	default:
		s.logUnknownIe(0x2A, len(body))
		return
	}
	e.Pos = pos
	e.YawB = yawB
	e.PitchB = pitchB
	e.HasPoseDir = true
	e.HasLastPos = true
	e.LastPosSent = pos
	sess.PlayerPos = pos
	sess.HasPlayerPos = true
	s.avupMu.Lock()
	s.avup[e.Key] = pos
	s.avupMu.Unlock()
}

func (s *Server) onPoseUpdate(sess *session.Session, body []byte) {
	pu, err := protocol.ParsePoseUpdate(body)
	if err != nil || pu == nil {
		return
	}
	e := s.entryOfSession(sess)
	if e == nil {
		return
	}
	sess.PoseUpdates++
	e.Pos = pu.Pos
	e.HasLastPos = true
	e.LastPosSent = pu.Pos
	if pu.YawB != 0 || pu.PitchB != 0 {
		e.YawB = pu.YawB
		e.PitchB = pu.PitchB
		e.HasPoseDir = true
	}
	sess.PlayerPos = e.Pos
	sess.HasPlayerPos = true
	if sess.FirstPoseAt.IsZero() {
		sess.FirstPoseAt = time.Now()
	}
	s.broadcastToViewersOfPlayer(e, protocol.BuildUpdateEntity(uint32(e.WireEID),
		posPayload(e.Pos, e.YawB, e.PitchB), 0, 0x12, 0, 0))
}

func posPayload(pos [3]float64, yawB, pitchB int8) []byte {
	b := make([]byte, 0, 20)
	b = append(b, f64le(pos[0])...)
	b = append(b, f64le(pos[1])...)
	b = append(b, f64le(pos[2])...)
	b = append(b, byte(yawB), byte(pitchB), 0, 0)
	return b
}

func (s *Server) onAccountDisconnect(sess *session.Session, body []byte) {
	s.onDisconnect(sess)
	_ = body
}

var _ = fmt.Sprintf