package server

import (
	"bytes"
	"context"
	"encoding/binary"
	"encoding/hex"
	"errors"
	"fmt"
	"math"
	"net"
	"os"
	"sort"
	"strings"
	"time"
	"tx2/internal/looks"

	"go.opentelemetry.io/otel/attribute"
	"go.opentelemetry.io/otel/codes"

	"tx2/internal/config"
	"tx2/internal/itemdata"
	"tx2/internal/obstrace"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
	"tx2/internal/textenc"
	"tx2/internal/worldclock"
)

// ---------------------------------------------------------------- login channel

func (s *Server) onLoginPacket(sess *session.Session, body []byte) {
	// OBS-L5 span: auth handshake. Attrs are ids/counts only — no account or
	// password material (obstrace filters sensitive keys regardless).
	_, span := obstrace.StartSpan(context.Background(), "session.auth")
	defer span.End()
	pk := protocol.ParseLoginRequest(body)
	if pk == nil {
		span.SetStatus(codes.Error, "parse_fail")
		slog.Printf("onLoginPacket: parse fail len=%d", len(body))
		return
	}
	obstrace.SetAttrs(span,
		attribute.Int("tx2.req_id", int(pk.RequestID)),
		attribute.Int("tx2.acks", len(pk.Acks)))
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
	// task5-D: the a4ff loginReply echoes the a1 requestId at [6:10]
	// (miniclient onLoginReply 0x875ea0 compares reply[6:10] against the
	// requestId it stored when sending a1 - mismatch = login error).
	sess.RequestID = pk.RequestID
	s.onLoginPacketLocked(sess, body)
}

func (s *Server) onLoginPacketLocked(sess *session.Session, body []byte) {
	// p2b-inbound fix ① (2026-12-24): a1 keeper gate. ORIG golden answers
	// 46 keeper a100s with exactly ONE a4ff; Go resent a4ff per keeper
	// (sendLoginStatus had no gate — sendLoginStatus also flips
	// SentLoginStatus2 on, so it doubles as the already-replied flag).
	// Once the login status went out, absorb repeat a1s silently:
	// bookkeeping (Account/RequestID/acks/LastSeen) already happened in
	// onLoginPacket before this call. Evidence:
	// docs/audit/p2b-inbound-alignment-20261224.md §3 a100 row.
	if sess.SentLoginStatus2 {
		slog.Printf("onLoginPacketLocked: keeper a1 absorbed (a4ff already sent) account=%q reqID=%d", sess.Account, sess.RequestID)
		return
	}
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
		// sfB11 (ORIG live tw2.db 2026-12-21, sfB11c probe): an a1 with an
		// empty password segment NEVER creates the account row — ORIG defers
		// auto-register to the baseAppLogin stage. The real-client a1 shape
		// zero-pads the tail (capture) yet ORIG players re-login daily, so
		// the a1 stage runs NO password verdict at all: Login is consulted
		// only when the client actually presented a digest (task9 typed-
		// password form). The empty-digest verdict (ErrNoPasswordSent /
		// provision, R193) lives at the C0/wrapped stage where ORIG calls
		// Login with the presented credential.
		if digest != "" {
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
		}
		// R193: empty password segment on a passwordless account is a
		// distinct rejection (ErrNoPasswordSent), not a silent pass.
	}
	// Task 7: GM account lock gate (data/gm_locks.json; server_gm3.go).
	if gmAccountLocked(acct) {
		sess.Rejected = true
		s.sendLoginFail(sess, "account locked")
		return
	}
	// G15: GM ban gate (data/gm_bans.json; server_gm2.go). ch16 "ban" and
	// HTTP /gm/api/ban both persist here; banned accounts are rejected at
	// login until the ban expires.
	if ban, ok := GMBanned(acct); ok {
		sess.Rejected = true
		s.sendLoginFail(sess, "account banned until "+ban.Until.Format("2006-01-02 15:04"))
		return
	}
	// ORIG: the a1 handler (onLoginPacketLocked, login.go:34+) never touches
	// PwdOK/ActCodeOK — ORIG sets both (u16 0x0101 @ sess+0xda) only in
	// onAccountLogin (0xC0, baseapp.go:3460). Setting PwdOK here would
	// neuter the sendCharacterList pwd-gate (baseapp.go:3530 reads it), so
	// the flag moves to onAccountLogin below.
	sess.Account = acct
	// Original behaviour: fresh accounts persist on first login (orig defers
	// account creation to BaseApp 0xC0; credential column, PBKDF2 over md5hex).
	sess.PwdDigest = ""
	if pk != nil {
		sess.PwdDigest = pk.PwdDigest
	}
	if s.Store != nil && pk != nil && pk.PwdDigest != "" {
		if err := s.Store.EnsureAccountCredential(acct, pk.PwdDigest); err != nil {
			slog.Printf("EnsureAccountCredential %q: %v", acct, err)
		}
	}
	slog.Printf("onLoginPacketLocked: account=%q accepted", acct)
	// task5-D: a1 -> a4ff only (golden #000). The account entity /
	// charlist / RESET / 0080(2) burst rides the auth packet instead.
	// G8: actcode gate (actCodeGate.c port) — enforce before login status.
	tail := []byte(nil)
	if pk != nil {
		tail = pk.Tail
	}
	if !s.actCodeGateCheck(sess, acct, actCodeFromLoginTail(tail)) {
		sess.Rejected = true
		bbRecordAnomaly(sess, "actcode_gate", "actcode rejected")
		s.sendLoginFail(sess, "actcode rejected")
		return
	}
	s.sendLoginStatus(sess, 0)
}

func (s *Server) onLoginPacket_fm(sess *session.Session, body []byte) {
	s.onLoginPacket(sess, body)
}

func (s *Server) onBaseAppLogin(sess *session.Session, body []byte) {
	// sfB11 (ORIG live tw2.db 2026-12-21): fresh-account auto-register fires
	// at the baseAppLogin stage — a1 alone never creates the row (sfB11c
	// probe: a1 → a4ff, row absent), while sfB11a's row appeared right after
	// the 00ff claim with password = pbkdf2-sha256$100000(md5hex(account))
	// (recomputed key matches bit-exact; credential column NULL).
	if s.Store != nil && sess.Account != "" {
		if err := s.Store.ProvisionAccountDefault(sess.Account); err != nil {
			slog.Printf("ProvisionAccountDefault %q: %v", sess.Account, err)
		}
	}
	sess.BaseSessionKey = sess.LoginSessionKey + 0x1000
	// task5-D: ORIGINAL 15B claim reply (server--__*Server.onBaseAppLogin.c
	// decompile + golden frames.hex #001):
	//   [00][ff][BE u32 9][oldSkey LE][newSkey LE][a5]
	//   newSkey = (oldSkey * 0x01010101) ^ 0x52e55202
	// oldSkey = the requestId the client echoed in its baseAppLogin packet
	// (golden: a1 reqID 0x1e7a0ad8 -> newSkey 0x29b9b0da). The client adopts
	// newSkey as the channel key for [98 01]/[9c 01] channel packets.
	oldSkey := sess.RequestID
	if len(body) >= 4 {
		// bal[0:4] carries the client requestId directly (miniclient
		// sendBaseAppLogin canon: [01 00][00 08][rid LE]...); prefer it.
		if rid := binary.LittleEndian.Uint32(body[:4]); rid != 0 {
			oldSkey = rid
		}
	}
	sess.ChannelKey = (oldSkey * 0x01010101) ^ 0x52e55202
	s.rawSend(sess, protocol.BuildBaseAppLoginReply(oldSkey))
	// ORIG live (2026-12-18 VM capture): right after the 00ff claim the map
	// pushes ONE 98-channel downlink frame [98 01][key LE][00][00 00 00].
	// go-re used to push kind=00 + kind=01; ORIG only sends kind=00.
	s.chanSeqSend(sess, chan98Frame(sess.ChannelKey, byte(sess.B801ChanCtr), 0x00))
	// task5c: baseapp 通道綁定日誌（gate↔map requestId 關聯：loginKey/baseKey
	// 同一 session 兩邊都 log，對照 old-dial tx2_session.py baseAppLogin byReq）。
	s.Log.Infof("baseapp login tag=%s loginKey=%d baseKey=%d account=%q", sess.Tag, sess.LoginSessionKey, sess.BaseSessionKey, sess.Account)
	slog.Printf("onBaseAppLogin: %q baseKey=%d", sess.Tag, sess.BaseSessionKey)
	// D17 (live tw2.exe 2026-12-21 07:30:41, gate.log acct v, reqID echo
	// 0x38ef): the 20B baseAppLogin is FIXED-FORM canon (miniclient
	// sendBaseAppLogin: [01 00][00 08][rid u32][u32 0x51010000][u32 0x51e5]
	// [u32 0x10000]) and carries NO IEs. The old tail re-parse below fed the
	// rid-echo bytes through ParseBaseAppPacket: when the echoed rid's first
	// byte happened to parse as a valid kind/flags header (rid 0xef380000,
	// 07:30) the tail split into a GHOST IE 0x01 -> premature onAccountLogin
	// -> the charlist burst went out TWICE (0082xN+0005+0081 then
	// 0082xN+0081+status=2) before the client sent its first b8 frame, and
	// the client stayed on the login dialog resending Login at 1Hz. rid
	// 0xd13b0100 (07:17 session, works) failed the flags check -> no ghost
	// IE -> client-driven charlist -> reached char select. Byte-luck, not
	// the D16 C2/C3 fix and not the 17-char count. Do NOT re-parse the
	// login packet; account entity + charlist ride the client-driven b801
	// channel (first frame -> 0006, enableEntities -> charlist).
	_ = body
}

func (s *Server) onBaseAppPacket(sess *session.Session, body []byte) {
	s.onBaseAppPacketLocked(sess, body)
}

func (s *Server) onBaseAppPacketLocked(sess *session.Session, body []byte) {
	// task5-D: ORIGINAL miniclient channel packets (channelPacket 0x874fa0):
	//   [98 01][channelKey u32 LE][kind u8][payLen u16 BE][payload][seq u32 LE]
	// The map answers every channel packet with a [9c 01][key][ieId] ack
	// (golden frames.hex #002/#004/#006: ieId echoes the client kind).
	if len(body) >= 8 && body[0] == 0x98 && body[1] == 0x01 {
		s.onChannelPacket(sess, body)
		return
	}
	// startBusiness pkt1 auth (miniclient): [00 01][channelKey LE] — the
	// original acks with [9c 01][key][ieId=00] (golden #002) and then pushes
	// the account entity 0006 (golden #003) + charlist 0082/0081 (#005/#008)
	// + RESET 0005 (#007) + loginStatus 0080 flag=2 (#009).
	if len(body) >= 6 && body[0] == 0x00 && body[1] == 0x01 {
		key := binary.LittleEndian.Uint32(body[2:6])
		if sess.ChannelKey == 0 {
			sess.ChannelKey = key
		}
		// ORIG live (2026-12-18 VM capture): startBusiness pkt1 gets NO reply
		// at all — ORIG onBaseApp (0x876780) drops [00 01...] via the
		// body[1]==1 -> return path. go-re's 9801 kind=02 reply was an
		// invention. Account entity + charlist ride the b801 reliable
		// channel instead: first b801 frame -> 9c01 ack + 0006 account
		// entity; enableEntities (IE 0x08) -> charlist burst.
		return
	}
	// 20B baseAppLogin canon (miniclient sendBaseAppLogin):
	//   [01 00][00 08][rid u32 LE][u32 0x51010000][u32 0x51e5][u32 0x10000]
	if len(body) >= 10 && body[0] == 0x01 && body[1] == 0x00 && body[2] == 0x00 && body[3] == 0x08 {
		s.onBaseAppLogin(sess, body[4:])
		return
	}
	// Real-client transport wrapper (old-dial tx2_translate.py:688-724 +
	// ORIG live VM capture 2026-12-18): the client wraps its reliable
	// channel in [b8|bc][01][sessionKey u32 LE][inner], long variant
	// [b8][01][key][01][key][inner]. ORIG parses the WHOLE frame as a
	// mercury "channel" packet (ParseBaseAppPacketWith 0x7e19a0:
	// flags-tail==1 && len>=6 -> Error="channel", RequestID=key,
	// IEs=SplitIEsWith(frame,6)) and runs onServerIE per IE.
	if len(body) > 6 && (body[0] == 0xb8 || body[0] == 0xbc) && body[1] == 0x01 {
		s.onB8Channel(sess, body)
		return
	}
	// p2b-inbound fix ② (2026-12-24): 6B one-way maintenance ping [04 01 ...]
	// (op 0x0104; golden both capture sources carry the same 6B form,
	// payload u32le 0x01000000; the ORIG corpus has no 0x104 constant and
	// draws no reply). mercury.StripTail reads data[0]=0x04 as flags and
	// bites a FAKE ack tail Acks=[1] out of the payload, which then pushed
	// sess.LastAckedClientSeq to 1 and bumped BundleSeen below — maintenance
	// traffic polluting the reliable-channel bookkeeping. Early-return with
	// zero state side effects (matched after the known shapes above so real
	// [00 01]/[01 00]/[98 01]/[b8] frames are unaffected). Evidence:
	// docs/audit/p2b-inbound-alignment-20261224.md §3 0401 row.
	if len(body) == 6 && body[0] == 0x04 && body[1] == 0x01 {
		return
	}
	pk := protocol.ParseBaseAppPacket(body)
	if pk == nil {
		// gate-2 anti-silence: an unrecognized ENVELOPE shape must not hide
		// behind unknownIe(0) — log the real first byte so every unheard-of
		// packet leaves a trace (logUnknownIe keeps the first occurrence of
		// each id loud; repeats stay rate-limited).
		if len(body) == 0 {
			return
		}
		slog.Printf("unknown base envelope rejected len=%d head=%x", len(body), body[:min16(len(body), 16)])
		s.logUnknownIe(body[0], len(body))
		return
	}
	if pk.Error != "" && len(pk.IEs) == 0 {
		slog.Printf("baseApp parse: err=%q kind=%q flags=0x%02x len=%d head=%x",
			pk.Error, pk.Kind, pk.Flags, len(body), body[:min16(len(body), 16)])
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

// mercFrame wraps body in the ORIGINAL mercury downlink frame
// [00][id u8][bodyLen BE u16][body] (VM golden frames.hex: every login-chain
// frame is mercury, zero b801 client-interface frames in 669 rich frames).
func mercFrame(id uint32, body []byte) []byte {
	out := make([]byte, 0, 4+len(body))
	out = append(out, 0x00, byte(id), byte(len(body)>>8), byte(len(body)))
	out = append(out, body...)
	return out
}

// mercLoginStatus builds the ORIGINAL [00][80] login-status frame body:
// [u32 LE status][u8 flag][u8 00] — golden #009 (flag=2) / #014 (flag=6).
// The go-re BuildLoginStatus wrapped a [status][flag][totalLen][ip] body in
// b801; the original sends the 6B body raw in mercury.
func mercLoginStatus(status uint32, flag byte) []byte {
	body := make([]byte, 6)
	body[0] = byte(status)
	body[1] = byte(status >> 8)
	body[2] = byte(status >> 16)
	body[3] = byte(status >> 24)
	body[4] = flag
	body[5] = 0
	return mercFrame(0x80, body)
}

// onChannelPacket parses an ORIGINAL miniclient channel packet and dispatches
// by kind. Wire (channelPacket decompile 0x8751eb + golden uplink echo):
//
//	[98 01][channelKey u32 LE][kind u8][payLen u16 BE][payload][seq u32 LE]
//
// Kinds in the VM golden flow: 0x00 auth (startBusiness pkt1), 0x08
// enableEntities, 0x0a avatarUpdate, 0x0b poseUpdate, 0xc3 select. Every
// kind is acked with [9c 01][key LE][ieId=kind][seq+1 LE][1 LE] (golden
// #002/#004/#006).
// chan98Frame builds the ORIG 98-channel downlink frame
// [98 01][key u32 LE][kind u8][sub u8][00 00].
// origF: auth-phase pushes (kind 00/01/02, fr005/006/008) carry sub=00;
// entity-create burst + re-entry pushes (kind 0x90/0x94/0x97/0x9b/0x9e/0xa1,
// fr679/683/686/691/694/697 = 9801...9002 0000 / ...9402 0000 / ...9702 0000)
// carry sub=02. Go used to send sub=00 for every kind — the create-burst
// 9801 frames were 1 byte off ORIG on the wire.
func chan98Frame(key uint32, kind, sub byte) []byte {
	out := make([]byte, 0, 10)
	out = append(out, 0x98, 0x01)
	out = append(out, u32le(key)...)
	out = append(out, kind, sub, 0x00, 0x00)
	return out
}

// chan9cAck builds the ORIG 9c-channel ack [9c 01][key LE][ieId][sub]
// [00 00 00][00 00 01][01] (origF frame 010 create1: ieId=03 sub=00;
// frame 531 create2: ieId=00 sub=02).
func chan9cAck(key uint32, ieId, sub byte) []byte {
	out := make([]byte, 0, 15)
	out = append(out, 0x9c, 0x01)
	out = append(out, u32le(key)...)
	out = append(out, ieId, sub, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01)
	return out
}

// chanSelectAck builds the ORIG select ack [9c 01][key LE][98][02][00 00]
// [name GBK][01] (origF frame 688, 15B for a 4-byte name).
func chanSelectAck(key uint32, nameGBK []byte) []byte {
	out := make([]byte, 0, 7+len(nameGBK))
	out = append(out, 0x9c, 0x01)
	out = append(out, u32le(key)...)
	out = append(out, 0x98, 0x02, 0x00, 0x00)
	out = append(out, nameGBK...)
	out = append(out, 0x01)
	return out
}

// chanEntFrame builds the ORIG e5/e6 entity-notification channel frame
// [9c 01][key LE][e5|e6][00][08][02][u32 LE n][u32 LE entID][name GBK][01]
// (origF frames 689/690/692/693/695/696, 26B for a 4-byte name).
func chanEntFrame(key uint32, ieId byte, n, entID uint32, nameGBK []byte) []byte {
	out := make([]byte, 0, 13+len(nameGBK))
	out = append(out, 0x9c, 0x01)
	out = append(out, u32le(key)...)
	out = append(out, ieId, 0x00, 0x08, 0x02)
	// ORIG origF e5/e6 (frames 689/690): 3 zero bytes between the 02
	// marker and the n field (26B total for a 4B name).
	out = append(out, 0x00, 0x00, 0x00)
	out = append(out, u32le(n)...)
	out = append(out, u32le(entID)...)
	out = append(out, nameGBK...)
	out = append(out, 0x01)
	return out
}

// chanEntFrame7 builds the ORIG e7 entity-count channel frame
// [9c 01][key LE][e7][00][06][02][00 00 00][u16 n][u32 entID][00 00 00][01][01]
// (origF frame 680, 24B; n is u16 here unlike e5/e6, entID = the frame own
// 0-based channel seq — fr680: ent=657=chanseq byte-exact).
func chanEntFrame7(key uint32, n uint16, entID uint32) []byte {
	out := make([]byte, 0, 18)
	out = append(out, 0x9c, 0x01)
	out = append(out, u32le(key)...)
	out = append(out, 0xe7, 0x00, 0x06, 0x02)
	out = append(out, 0x00, 0x00, 0x00)
	out = append(out, u16le(n)...)
	out = append(out, u32le(entID)...)
	out = append(out, 0x00, 0x00, 0x00, 0x01, 0x01)
	return out
}

func (s *Server) onChannelPacket(sess *session.Session, body []byte) {
	if len(body) < 8 {
		return
	}
	key := binary.LittleEndian.Uint32(body[2:6])
	kind := body[6]
	payLen := int(binary.BigEndian.Uint16(body[7:9]))
	payload := []byte{}
	seq := uint32(0)
	if 9+payLen <= len(body) {
		payload = body[9 : 9+payLen]
		if 9+payLen+4 <= len(body) {
			seq = binary.LittleEndian.Uint32(body[9+payLen : 13+payLen])
		}
	}
	if sess.ChannelKey == 0 {
		sess.ChannelKey = key
	}
	switch kind {
	case 0x00:
		// startBusiness pkt1 auth [00 01][channelKey]: ack only.
	case 0x08:
		// enableEntities: payload = [08][8B][seq]; same path as IE 0x08.
		s.onC2SSubSlot(sess, payload)
	case 0x0a:
		s.onAvatarUpdate(sess, payload)
	case 0x0b:
		s.onPoseUpdate(sess, payload)
	case 0xc3:
		// select: payload = [nameLen][GBK name] (miniclient SendSelect).
		// Golden: select triggers the world-entry burst directly with NO
		// 9c01 ack (#010 starts straight with 0006) — skip the generic
		// ack for this kind.
		if len(payload) >= 2 {
			n := int(payload[0])
			if n > len(payload)-1 {
				n = len(payload) - 1
			}
			s.selectCharacter(sess, string(payload[1:1+n]))
		} else if sess.Selected != "" {
			s.selectCharacter(sess, sess.Selected)
		}
		return
	default:
		s.logUnknownIe(kind, len(body))
	}
	// golden channel ack (9c01/00 #002 shape): payload = [u32 BE seq+1]
	// [u32 BE 1] — big-endian, no extra tail.
	ack := make([]byte, 0, 15)
	ack = append(ack, 0x9c, 0x01)
	ack = append(ack, u32le(key)...)
	ack = append(ack, kind)
	ack = append(ack, byte((seq+1)>>24), byte((seq+1)>>16), byte((seq+1)>>8), byte(seq+1))
	ack = append(ack, 0x00, 0x00, 0x00, 0x01)
	s.rawSendQuiet(sess, ack)
}

// ---------------------------------------------------------------- b801 channel
//
// ORIG live capture 2026-12-18 (VM tw2106serverc v1.0.106, exact replay of
// the real tw2.exe 2026-12-18 00:28 flow, account v / 3 chars) + ORIG
// miniclient Session.onBaseApp decompile 0x876780 / ParseBaseAppPacketWith
// 0x7e19a0. The client's reliable channel rides the [b8|bc][01][key u32 LE]
// wrapper; the trailing u32 of every frame is the client's own send-ring
// seq/retry counter. ORIG acks EVERY b801 frame with a 9c01 channel ack and
// provisions state off the IE ids:
//
//	first b801 (10B empty bundle [b8 01][key][seq=0]):
//	  9c01 ack [9c 01][key][ieId=01][00 00 00][seq LE][01]  (15B)
//	  0006 account entity [00 06 0006][eid=1 u32 LE][type=2 u16 LE]
//	19B enableEntities [b8 01][key][08][d3*8][seq=1]  (C2S msg 0x08,
//	  old-dial tx2_handle_b8.py: msg id lives at d[6], FIXED 8B body):
//	  9c01 ack ieId=02 + 9801 push [98 01][key][03][00 00 00]
//	  + charlist burst: 0082 detail rows, 0081 count, 0080 flag=2
//	10B retry [b8 01][key][seq=N]  (N=1..):
//	  9c01 ack ieId=04,05,... (channel counter continues)
//	C2 create:  9c01 ack [9c 01][key][ctr][echo 4B][01] — the echo is the
//	            frame's own tail 4B (ORIG onBaseAppPacketLocked 0x9502c0
//	            acks every packet before dispatch; real-client C2 frames
//	            are seq-terminated so the echo IS the seq, golden-1222
//	            sniff.log:1208-1209 tail=b6000000=182). The 12-18 harness
//	            replay frames are NAME-terminated (no trailing seq), so
//	            there the echo is the name tail "Char"
//	            (orig_fresh_20261218.log:52/:56). One rule, no name branch.
//	C3 select:  same ack + 0005 RESET, then world entry.
//
// Without these acks the client GBN send ring never drains: unacked seq 0
// occupies slot 0 of the 256-entry ring, the client retransmits forever
// (Vincent log: 53x), then Nub::send fails at seq 256 -> 與服務器斷開
// relogin loop (old-dial tx2_translate.py B8RR notes, 2026-11-21).

// b8AckFrame builds the ORIG 9c01 reliable-channel ack
// [9c 01][key LE][ctr u32 LE][seq u32 LE][01] (15B). D6 byte-exact vs
// orig-burst orv4 @12:07:10.836: "9c01 key 4c030000 1201000001" — the
// first u32 is the server's channel counter (0x34c=844, low byte 0x4c is
// where the old "0x4C ack" name comes from), the second is the client's
// reliable send seq (274). The old [ieId u8][00 00 00] form zeroed the
// counter's upper 3 bytes and diverged from ORIG from ctr=256 up.
func b8AckFrame(key uint32, ctr uint32, seq uint32) []byte {
	out := make([]byte, 0, 15)
	out = append(out, 0x9c, 0x01)
	out = append(out, u32le(key)...)
	out = append(out, u32le(ctr)...)
	out = append(out, u32le(seq)...)
	out = append(out, 0x01)
	return out
}

// manifestAck4C sends the manifest-burst channel ack with the full
// per-session counter (D6: byte-exact ORIG 0x4C ack form above).
func (s *Server) manifestAck4C(sess *session.Session, key uint32, seq uint32) {
	s.chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, seq))
}

// manifestBurstWalk walks [07][00 04][eid u32 LE]×N and feeds each eid to
// onEntityReportIE ([04][eid u32 LE]; low u16 = WireEID), returning the
// record count. Extracted 2026-12-25 (fix/bc01-seq-ack) so the new bc01
// envelope branch reuses the identical record walk — the b8 manifest
// branch below keeps byte-identical behavior.
func (s *Server) manifestBurstWalk(sess *session.Session, region []byte) int {
	p := 0
	n := 0
	for p+7 <= len(region) {
		if region[p] != 0x07 || region[p+1] != 0x00 || region[p+2] != 0x04 {
			break
		}
		s.onEntityReportIE(sess, region[p+3:p+7]) // [04][eid u32 LE]; low u16 = WireEID
		p += 7
		n++
	}
	return n
}

// (b8NameAckFrame removed 2026-12-25, fix/c2c3-nameack: its 12/13B
// [ieId u8][00 00 00][name tail 4B][01] form contradicted ORIG —
// onBaseAppPacketLocked 0x9502c0 has ONE unconditional 15B ack builder
// [key][ctr pre-inc u32][packet+0x14 echo][01] and no name branch. The
// 12-18 "name tail" receipts were name-terminated frames whose own tail
// WAS the name tail; C2/C3 now ride b8AckFrame like the rest of the
// family. See c2c3_nameack_golden_test.go.)

// bc01TailZeros reports whether b is all zero — the zero pad of the
// bc01 inner tail block (N RULE in onB8Channel's bc01 branch).
func bc01TailZeros(b []byte) bool {
	return bytes.Count(b, []byte{0}) == len(b)
}

// isOpaqueMovementBundle reports whether the seq-stripped inner region is
// a client movement/compound frame: the 31B/39B movement heads — ANY
// [02|03|05] head byte — and the bd 00 10 compound family. The 31B family
// is [02][X f32][Y f32][Z f32][8B][seq4]: inner[1] is a big-endian float
// prefix that varies with position, so a 02 XX pair match caught only
// 20% of golden (31B inner[:2]: 02 39 x1050 / 02 00 x526 / 02 2c x520 /
// 02 2b x138 / 02 7d x90 / 02 56 x14 + an x2-x6 tail; live sid=36145
// 08:03:45 X=1557.25 -> 02 11 slipped through to the ghost-IE split).
// ORIG never splits these uplink frames (golden-1222: 03 01 x11516 /
// 03 02 x13356 -> plain echoes only, zero IE dispatch); ghost-IE
// splitting on them mis-fires onAccountLogin/onSelectCharacter, draws
// the key=0 ghost push and drops the session (live sid=45890
// 02:10:41-43, sid=36145 08:03:48.674). Family cases pinned by
// b8_opaque_movement_test.go.
//
// 0x83 top-level head (moveop-impl 20261230, lanes ⑯+⑨): the ORIG
// mouse-mode capture carries a standalone up 0x83 len11 summon-cast
// (body `00000000b9000004000000`, fields UNKNOWN — NOT the stall/guide
// dak-bid IE, which only ever arrives as a compound record). Split
// leniently it yields IE{0x83,len=0} (every dispatchIE 0x83 guard fails
// -> logUnknownIe) plus ghost IEs from the tail bytes (0xb9 ->
// onFriendLeadBy mis-route) — the same ⑨-class defect as the float
// ghosts. No summon handler is implemented (semantics UNKNOWN, out of
// lane scope); the frame rides the opaque ack-only ledger so it can
// never mis-route.
func isOpaqueMovementBundle(ieRegion []byte) bool {
	if len(ieRegion) < 2 {
		return false
	}
	switch ieRegion[0] {
	case 0x02, 0x03, 0x05, 0x83:
		return true
	}
	return len(ieRegion) >= 3 &&
		ieRegion[0] == 0xbd && ieRegion[1] == 0x00 && ieRegion[2] == 0x10
}

// movementFramePos feeds the opaque movement family's inline coordinates
// into the same position pipeline as onAvatarUpdate. ORIG dispatch
// (onBaseAppPacketLocked 0x9502c0) sends head 0x02 → onAvatarUpdate 0x958580
// (payload after the head: 3×f32 LE, min 12B, finite-checked, written to the
// avatar pos with the dirty flag +0xb0=1, yaw byte @payload+12 when
// len≥14) and head 0x03 → onPoseUpdate 0x9578e0 (same coords, pose
// broadcast). Wire offsets verified byte-by-byte against golden-1222 +
// live captures (b8_movement_pos_test.go): 31B [02] coords @inner[1:13],
// 39B [03] @inner[9:21], [05] @inner[13:25]. Ack shape, seq counting and
// the opaque (no-IE-dispatch) routing are untouched — ORIG echoes the
// family too; the avatar state moves and the move draws the ORIG dn 0x33
// broadcast (chanBroadcastPos below).
func (s *Server) movementFramePos(sess *session.Session, region []byte) {
	var off int
	switch region[0] {
	case 0x02:
		off = 1
	case 0x03:
		off = 9
	case 0x05:
		off = 13
	default: // bd 00 10 compounds carry no inline coords
		return
	}
	if off+12 > len(region) {
		return
	}
	e := s.entryOfSession(sess)
	if e == nil {
		return
	}
	pos := [3]float64{
		float64(math.Float32frombits(binary.LittleEndian.Uint32(region[off:]))),
		float64(math.Float32frombits(binary.LittleEndian.Uint32(region[off+4:]))),
		float64(math.Float32frombits(binary.LittleEndian.Uint32(region[off+8:]))),
	}
	if !entPosFinite(pos) {
		return
	}
	before := e.Pos
	e.Pos = pos
	if region[0] == 0x02 && len(region) >= 14 { // ORIG 0x958580 payload+12 yaw byte
		e.YawB = int8(region[13])
		e.HasPoseDir = true
	}
	e.HasLastPos = true
	e.LastPosSent = pos
	sess.PlayerPos = pos
	sess.HasPlayerPos = true
	entFact("pos_updated", sess, e.Name, map[string]any{
		"before": before, "after": pos, "source": "b8_movement", "valid": true,
	})
	s.aoiBroadcastPos(e)
	// mirror the move into the aoi grid so AOI enter/leave hooks fire
	// (same as onAvatarUpdate); persistence rides the existing
	// roleSaveTick→persistRoleData→SaveCharacterPosition chain.
	if s.grid != nil {
		s.grid.gridSyncPos(e)
	}
	// ORIG movement broadcast (moveop-impl, lane ⑯): every uplink move
	// draws the dn 0x33 detailedPosition to the AoI watchers.
	s.chanBroadcastPos(e)
}

// chanBroadcastPos — the ORIG dn 0x33 movement broadcast. Ground truth:
// movecap digest 20261230 (lanes ⑨, pk-5d4b1fda lineage): 4,786 dn 0x33,
// ALL 44B = [9c 01][key][33][eid u32][pos f32×3][dir u32×3][seq u32]
// [echo u32][01] — exactly the BuildChanDetailedPosition shape the
// world-entry anchor + mover sweep already send live (Task E origF).
// Recipients: same-space sessions (self included — golden frames.json
// carries own-avatar 33 x20; monsters/NPCs have no session). Heading
// triple: the uplink tail's yaw semantics are UNKNOWN (digest §3,
// 推斷未定案) — pass the zeros anchor like world-entry fr022, no
// invented conversion. aoiBroadcastPos stays a no-op for its other
// callers (crash-460cb3 scope unchanged): only the movement path
// broadcasts.
func (s *Server) chanBroadcastPos(mover *aoiEntry) {
	if mover == nil || mover.Sess == nil {
		return
	}
	pos := [3]float32{float32(mover.Pos[0]), float32(mover.Pos[1]), float32(mover.Pos[2])}
	for _, o := range s.worldValues() {
		if o.Sess == nil || o.SpaceID != mover.SpaceID {
			continue
		}
		rs := o.Sess
		key := rs.ChannelKey
		if key == 0 {
			key = rs.BaseSessionKey
		}
		if key == 0 {
			continue
		}
		s.chanSeqSend(rs, protocol.BuildChanDetailedPosition(key,
			uint32(mover.WireEID), rs.B801ChanCtr, pos, [3]float32{0, 0, 0},
			rs.B8EchoTail))
	}
}

// bdEquipBundleIEs unwraps the golden-1222 uplink bd bundles:
// [bd][len u16 BE][body]…(bd twins)…[99|95|07][len u16 BE][body]
// followed by an unframed tail (movement record + channel token) that
// no consumer reads. Lane ㉞ bd16-absorbed (2026-12-30): ORIG
// SplitIEsWith (0x7e0fa0) turns EVERY canonical record into its own IE
// and onBaseAppPacketLocked (0x9502c0) dispatches 0x95 -> onUseCommonItem
// 0xb01a60 (decompile :855-856) and 0x07 -> aoiProbeOn0x07Locked
// 0x945d60 (:1039); the old 0x99-only unwrap absorbed golden
// [bd][bd][95/6] x40 + [bd][bd][07/4] x2 (movecap x1) into the opaque
// ack-only path. The walk stops at the first non-bd record; a terminal
// outside {99,95,07} (movement 03/02, emote echo 83) returns nil —
// those bd compounds stay opaque, unchanged. Byte-identical consecutive
// bd twins are collapsed once: ORIG onDoEmote 0xa7bec0 dedups identical
// (eid,emote) repeats, so dispatching both twins would double-push the
// emote property ORIG never sends.
func bdEquipBundleIEs(region []byte) []*protocol.IE {
	if len(region) < 6 || region[0] != 0xbd || region[1] != 0x00 {
		return nil
	}
	var ies []*protocol.IE
	p := 0
	for region[p] == 0xbd {
		if p+3 > len(region) {
			return nil
		}
		l := int(binary.BigEndian.Uint16(region[p+1 : p+3]))
		end := p + 3 + l
		if end > len(region) {
			return nil
		}
		body := region[p+3 : end]
		if n := len(ies); n == 0 || !bytesEqual(ies[n-1].Body, body) {
			ies = append(ies, &protocol.IE{ID: 0xbd, Len: l, Body: body, Offset: p, End: end})
		}
		p = end
	}
	if p+3 > len(region) {
		return nil
	}
	switch region[p] {
	case 0x99, 0x95, 0x07:
	default:
		return nil
	}
	l2 := int(binary.BigEndian.Uint16(region[p+1 : p+3]))
	end := p + 3 + l2
	if end > len(region) {
		return nil
	}
	ies = append(ies, &protocol.IE{ID: region[p], Len: l2, Body: region[p+3 : end], Offset: p, End: end})
	return ies
}

// bytesEqual is a tiny local compare so this file needs no bytes import.
func bytesEqual(a, b []byte) bool {
	if len(a) != len(b) {
		return false
	}
	for i := range a {
		if a[i] != b[i] {
			return false
		}
	}
	return true
}

// onB8Channel handles the real-client [b8|bc][01][key] reliable-channel
// wrapper, ORIG-faithful (see the b801 channel block comment above).
func (s *Server) onB8Channel(sess *session.Session, body []byte) {
	key := binary.LittleEndian.Uint32(body[2:6])
	if sess.ChannelKey == 0 {
		sess.ChannelKey = key
	}
	inner := body[6:]
	// long variant [b8 01][key][01][key][inner] — 15B K2 retries only
	// (old-dial _bc_k2_retry15). A 10B bundle with counter=1 carries
	// inner [01 00 00 00] and must NOT be mistaken for the long variant.
	if len(body) >= 15 && len(inner) > 5 && inner[0] == 0x01 &&
		binary.LittleEndian.Uint32(inner[1:5]) == key {
		inner = inner[5:]
	}
	if len(inner) == 0 {
		return
	}
	// BC01-SEQ FIX 2026-12-25 (world-entry 0.45s crash, live sid=45535,
	// run/framelog-c0ack.log): the 15B/23B control bc01 envelopes carry
	// the client's reliable seq at inner[0:4] — the SAME counter that
	// continues as the b801 tail
	// (b801 31B position frames seq 82..85, then bc01 15B seq=86 / 23B
	// seq=89). The old tail read produced echo=0x01000000/0x03000000, a
	// value the client never recognizes: 13/11 retries at ~64ms median
	// until the post-entry crash C0000005@0x460CB3. Envelope dictionary:
	// docs/frame-wire-map.md (index; this code is the truth).
	//
	// bc01 handling: ack with the envelope seq (position by the inner
	// tail-block N rule, see the bc01 branch below) using the same 15B b8AckFrame
	// as the whole 9c01 family (chanSeqSend pre-increments B801ChanCtr —
	// ack semantics unchanged), NO IE split, NO dispatch. The 0x07 00 04
	// manifest burst keeps its record walk (pk-95805232: bc01 1121B
	// bursts) with the head-seq echo. golden-1222 frames.json carries zero
	// bc01 both directions — the head-seq rule rests on the live
	// sid=45535 capture alone.
	if body[0] == 0xbc {
		// IN-WORLD SEQ 2026-12-26 (live sid=37539, 7038 retries; sid=57190
		// 36B x255 dup=254): echo envelopes embed the shared seq
		// mid-frame, not at the head — continuity (b801 281 → 282 → b801
		// 283; 48B 373 → b801 374 → 44B 375 → b801 376 → 377). N RULE
		// 2026-12-26 (zero-gap on live sid=35049 seq 0..549, sid=57190
		// 89..663, sid=51897 0..1661): N = inner[len-1] (1..3) sizes the
		// inner tail block — 4N zeros + the byte N; when it fits
		// (len >= 4N+5) and the pad is all zero, the seq is the u32 just
		// before it, LE(inner[len-4N-5:len-4N-1]); otherwise the control
		// head LE(inner[0:4]). N=1/2 are the old `00 x4 01`/`00 x8 02`
		// suffixes (bit-identical on those families); N=3 is the 52B
		// (inner 46B) family neither old suffix matched — 508 frames
		// dup=504, counter gap exactly seq 1405/1407.
		bcSeq := uint32(0)
		if n := len(inner); n >= 4 {
			if N := int(inner[n-1]); N >= 1 && N <= 3 && n >= 4*N+5 &&
				bc01TailZeros(inner[n-4*N-1 : n-1]) {
				bcSeq = binary.LittleEndian.Uint32(inner[n-4*N-5 : n-4*N-1])
			} else {
				bcSeq = binary.LittleEndian.Uint32(inner[:4])
			}
		}
		if len(inner) >= 3 && inner[0] == 0x07 && inner[1] == 0x00 && inner[2] == 0x04 {
			// manifest burst special path preserved (record walk via the
			// shared helper; b8 branch below keeps the same walk). The
			// bc01 manifest region layout (head- vs tail-seq) is 未證 —
			// the walk keeps the b8-style tail strip; only the echo seq
			// switches to the head form. See frame-wire-map.md 待證 row.
			region := inner
			if len(region) >= 4 {
				region = region[:len(region)-4] // strip trailing reliable seq (b8-style)
			}
			n := s.manifestBurstWalk(sess, region)
			s.manifestAck4C(sess, key, bcSeq)
			slog.Printf("entityReportBurst: bc01 records=%d bytes=%d", n, len(region))
			return
		}
		s.chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, bcSeq))
		sess.LastAckedClientSeq = int64(bcSeq)
		// once per session: in-world retry bursts reach 7038 frames
		if _, seen := s.bc01LogSeen.LoadOrStore(sessTag(sess), struct{}{}); !seen {
			slog.Printf("bc01Envelope: tag=%q len=%d seq=%d (ack-only, no IE split)",
				sessTag(sess), len(body), bcSeq)
		}
		return
	}
	// trailing reliable seq u32 (ORIG StripTail tail / old-dial counter).
	seq := uint32(0)
	if len(inner) >= 4 {
		seq = binary.LittleEndian.Uint32(inner[len(inner)-4:])
	}
	// D11: remember the client's latest inner tail — ORIG echoes it
	// verbatim in the d9/da/c9/e7 load-tier frames.
	if len(inner) >= 4 {
		copy(sess.B8EchoTail[:], inner[len(inner)-4:])
	}
	// R2 (orig-spec-uplink-ack-20261231): a seq-only bundle [b8 01][key]
	// [seq] carries no IEs — ORIG just echoes the 15B ack (pcap: reply in
	// 1-3ms; 29,750 up b801 frames, tail u32 monotonic). 0x8D/0xF9/0xFA in
	// the low byte are seq-counter artefacts, no op dispatch exists in any
	// ORIG pseudo file. Early-return so the switch can't read the seq low
	// byte as an IE id (the :989 'seq bytes as IE id' bug class).
	if len(inner) == 4 {
		ackId := sess.B801ChanCtr
		s.chanSeqSend(sess, b8AckFrame(key, ackId, seq))
		// ORIG live: the session's first b801 (the 10B empty bundle) draws
		// 9c01 ack THEN the 0006 account entity. Mirror the flag side
		// effects of the first-frame block below (first is declared there).
		if !sess.SentAccountEntity {
			sess.SentAccountEntity = true
			sess.B801First = true
			s.sendAccountEntityProvision(sess)
		}
		return
	}
	// Account cell methods ride the wrapper directly. IE framing is
	// [id][len u8][body]; re-prepend the len byte so the existing
	// [nameLen][name][rest] handlers parse the frame verbatim.
	switch inner[0] {
	case 0xC0:
		// C0-ACK FIX 2026-12-25 (live tw2.exe .183:47940 22:53:37-45, crash
		// C0000005@0x460cb3, /tmp/crash-20261225-2254.dmp): the V4 verdict
		// below is REVOKED. golden-1222 frames.json t=341.849 shows ORIG
		// acking the 48B token (tail seq=2) with the plain 15B
		// 9c01ba853d8a 02000000 02000000 01 in the same ms, BEFORE any
		// dispatch frame (0082 burst 73ms later) — onBaseAppPacketLocked
		// 0x9502c0's ack is unconditional, same builder as C2/C3. The old
		// V4 receipt ("ack-before-dispatch emitted ctr=4, diffgate #6
		// MISSING") described a bare/mis-routed ack, not an ORIG gap:
		// without the ack the client's GBN b8 pump never drains and retries
		// the token 99x (~63ms median, cluster-manual-w3.log
		// 22:53:37.717-45.217), the client wedges at login 0% and dies
		// 22.6s after its last send. See docs/fix-log-20261225-c0-token-ack.md
		// and c0_token_ack_golden_test.go.
		// V4 (frame-audit verdict): varlen 0xC0 pwd-token must NOT draw a 9c01
		// channel ack — ORIG onAccountLogin (0x954820) has no ack slot; the old
		// ack-before-dispatch path emitted ctr=4 and diffgate #6 MISSING.
		// D18 (live tw2.exe 2026-12-21 07:59:30, gate.log 48B, acct v):
		// the char-select client wraps a VARLEN 0xC0
		// [00][len BE16][token][seq u32] with token = " "+md5hex(account)
		// (md5("v") = 9e3669d19b675bd57058fd4664205d2a, verified). Routing
		// it to onBaseLoginWrapped drew only this 15B ack: no select, no
		// loginReply(6), no world entry -> client stuck at load 0% + crash
		// C0000005@0x43E12F (gate.log 07:59-08:04). D18 below: token verify
		// + select; the bare 0xC0 base.login re-check keeps the old path.
		if tok, ok := parseWrappedLoginToken(inner); ok {
			// D18r2 (ORIG decompile 2026-12-21, tw2106serverc-v1.1 tw2gate.exe
			// Ghidra 0x9469e0): ORIG routes ANY varlen 0xC0 token frame to
			// onAccountLogin (0x954820) UNCONDITIONALLY - dispatcher else-if
			// (bVar3 == 0xc0): worldHas probe (0xa85060) only gates the token
			// store side-path (0xa639a0 parse -> 0xa640a0 store at worldEntry
			// +0x408), then func_0x00954820 = onAccountLogin runs either way.
			// It is a LOGIN frame (pwd digest, ShapeOfPwdSlot 32-hex form),
			// NOT a character select - the first D18r1 select-by-index port
			// is REVOKED per source verdict (contract #10).
			s.Log.Infof("selectCharacter(0xC0-token): account=%q token=%q -> onAccountLogin (D18r2, ORIG 0x954820 parity)", sess.Account, tok)
			// C0-ACK FIX 2026-12-25: ack BEFORE dispatch like every other b8
			// frame (ORIG 0x9502c0 builds the 15B [9c01][key][ctr pre-inc]
			// [packet+0x14 echo][01] unconditionally; golden t=341.849 acks
			// the token in the same ms, before the 0082 charlist burst).
			// The old onAccountLogin+return jumped straight to dispatch —
			// no ack, client b8 pump retries forever (GBN ring never drains).
			s.chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, seq))
			s.onAccountLogin(sess, nil)
			return
		}
		s.chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, seq))
		s.onBaseLoginWrapped(sess, inner[1:])
		return
	case 0xC2, 0xC3:
		reconstructed := append([]byte{inner[1]}, inner[2:]...)
		// T10 varlen (D16, live tw2.exe 2026-12-21 07:17:46, 24B select):
		// the real client's wrapped C2/C3 carry [00][len BE16][nameLen]
		// [name][seq u32]. inner[1] is the BE-length HIGH byte (0x00), not
		// the nameLen — the old inner[1]-as-u8 slice classified a REAL
		// select as the blank poll and drew the 11B ctr-only ack forever
		// (gate.log: 230x 60ms retries, then 斷線). parseNameLen already
		// decodes the varlen form; use it for the blank check.
		name, _ := parseNameLen(reconstructed)
		// D13 (m0v41 2026-12-21): the auto-opened CreateCharDialog polls
		// C2/C3 with [nameLen=01][name=00] - a NUL name. The old
		// b8NameAckFrame 12/13B name-tail form froze the client's net
		// thread right after (m0v41: last recv 04:55:52, then silence,
		// disconnect dialog ~60s later); blank/NUL names must still not
		// run the create/select machinery, but the ACK itself is now the
		// same 15B plain-echo builder as the whole 9c01 family (D13's 11B
		// ctr-only form is also a shape ORIG never sends — the ORIG
		// builder is unconditional, m0v41's own tail c3000000 echoes back).
		// C2/C3 arbitration 2026-12-25 (fix/c2c3-nameack): ORIG
		// onBaseAppPacketLocked 0x9502c0 acks EVERY packet before dispatch
		// [9c 01][key sess+0x34][ctr sess+0x58 pre-inc][packet+0x14 echo][01]
		// and neither the 0xC2 (onCreateCharacter) nor the 0xC3
		// (selectCharacter) dispatch branch builds an ack (decomp :725-727).
		// packet+0x14 = the client frame's own last 4B: seq u32 for
		// real-client frames (golden-1222 C2 create ack tail=b6000000=182,
		// sniff.log:1208-1209), name tail for the 12-18 harness's
		// name-terminated frames ("Char", orig_fresh_20261218.log:52/:56).
		// Go's `seq` is parsed from inner[-4:] = exactly that echo field.
		s.chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, seq))
		if len(name) == 0 || isBlankWireName([]byte(name)) {
			return
		}
		if inner[0] == 0xC2 {
			s.onCreateRoleWrapped(sess, reconstructed)
		} else {
			onSelectCharWrapped(s, sess, reconstructed)
		}
		return
	}
	// ORIG manifest burst special-case: [id=07][len u16 BE=0004][eid u32
	// LE]×N (m0v21 capture: b801 1165B = ~166 records, bc01 1121B). The
	// generic SplitIEsWith below reads [id][len u8] and would mis-split
	// these into empty IE{7} + drifting garbage, so parse the record walk
	// here and feed each eid to the reconciliation handler.
	if inner[0] == 0x07 && len(inner) >= 3 && inner[1] == 0x00 && inner[2] == 0x04 {
		region := inner
		if len(region) >= 4 {
			region = region[:len(region)-4] // strip trailing reliable seq
		}
		n := s.manifestBurstWalk(sess, region)
		s.manifestAck4C(sess, key, seq) // D6: ORIG 0x4C ack, full-ctr form
		slog.Printf("entityReportBurst: records=%d bytes=%d", n, len(region))
		return
	}
	// first b801 frame of the session -> account entity provisioning
	// (ORIG live: the 10B empty bundle draws 9c01 ieId=01 + 0006; the ack
	// goes out FIRST, then the entity).
	first := !sess.SentAccountEntity
	if first {
		sess.SentAccountEntity = true
		sess.B801First = true
	}
	// IE split over the post-wrapper bytes. ORIG StripTail treats the
	// trailing u32 as the reliable-seq tail, so the IE region excludes it
	// (live capture: a ctr=1 retry [01 00 00 00] draws ONLY the 9c01 ack —
	// no IE 0x01 account-login re-push; go-re's raw split re-parsed the
	// seq bytes as IE id=0x01 and re-sent 0006+charlist on every retry).
	ieRegion := inner
	if len(inner) >= 4 {
		ieRegion = inner[:len(inner)-4]
	}
	// BD-BUNDLE FIX 2026-12-27 (golden-1222 frames.json idx 55248..55542,
	// six 68B equip uplinks; reports/obs-v3.2/equip-uplink-0xbd-evidence.md):
	// the equip datagram is a [id][len u16 BE] two-record bundle — rec1
	// 0xbd len=16 (sub-slot, body[4]=0x83 -> onDoEmote) + rec2 0x99 len=7
	// (equip exchange; ORIG onBaseAppPacketLocked 0x9502c0 routes IE 0x99
	// -> onExchangeInvEqu 0x9e2560). The opaque path below acked the whole
	// frame with no dispatch, so the 0x99 record never reached the handler.
	// Only this exact record shape unwraps; every other bd 00 10 compound
	// (bd+movement, bd+bd — live sid=57190/45890 families) stays opaque.
	if bdies := bdEquipBundleIEs(ieRegion); bdies != nil {
		sess.LastAckedClientSeq = int64(seq)
		s.chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, seq))
		for _, ie := range bdies {
			s.dispatchIE(sess, ie)
		}
		return
	}
	// OPAQUE MOVEMENT FIX 2026-12-26 (live sid=45890 02:10:41.383-43.071,
	// run/framelog-c0ack.log + cluster-manual-c0ack.log): the 39B 03 01/
	// 03 02/05 02 movement frames and the bd 00 10 compound bundles are
	// raw coordinate/path byte streams — the lenient split below read
	// their float bytes as ghost IEs (0xc3 -> onSelectCharacter, 0x01 ->
	// onAccountLogin) and drew sendLoginFail -> session drop -> the
	// client stuck resending 39B 05 02 (3,173x, framelog n=1598 dup=12
	// spurious key=0 18B pushes). golden-1222: ORIG acks ALL uplink
	// movement frames (03 01 x11516 / 03 02 x13356 / 02 00 x2620; 14,464
	// echoes, zero IE dispatch) — route the family into the same opaque
	// ack-only path as the 02 00 fallback below, before any split.
	if isOpaqueMovementBundle(ieRegion) {
		sess.LastAckedClientSeq = int64(seq)
		s.chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, seq))
		if ieRegion[0] == 0x03 {
			// LANE #49 pose-update-uplink: ORIG onBaseAppPacketLocked 0x9502c0
			// routes IE id 3 -> Server.onPoseUpdate 0x9578e0 over protocol.
			// ParsePoseUpdate 0x803520 on the IE body (id byte stripped):
			// [eid u32][lead u32][pos f32x3 @8:20][yawB pitchB @0x14/0x15]
			// [tail f32x2], nil on NaN/bound breach -> nothing applies (the
			// ack already went out; ORIG acks before dispatch). IE id 2 is
			// onAvatarUpdate 0x958580 (no-eid pos @0:12, yaw @12) — the 02/05
			// branch below is that port; ParsePoseUpdate would reject every
			// real 02 frame (<0x1c), so it stays off the 02 path.
			if pu, err := protocol.ParsePoseUpdate(ieRegion[1:]); err == nil && pu != nil {
				if e := s.entryOfSession(sess); e != nil {
					sess.PoseUpdates++
					if pu.YawB != 0 || pu.PitchB != 0 {
						e.YawB, e.PitchB, e.HasPoseDir = pu.YawB, pu.PitchB, true
					}
				}
				s.movementFramePos(sess, ieRegion)
				if _, seen := s.bc01LogSeen.LoadOrStore("pose:"+sessTag(sess), struct{}{}); !seen {
					slog.Printf("b801-pose-update: tag=%q len=%d pos=%v yawB=%d pitchB=%d",
						sessTag(sess), len(body), pu.Pos, pu.YawB, pu.PitchB)
				}
			}
			return
		}
		s.movementFramePos(sess, ieRegion)
		if _, seen := s.bc01LogSeen.LoadOrStore("mv:"+sessTag(sess), struct{}{}); !seen {
			slog.Printf("opaque-b801-movement: tag=%q len=%d (ack-only, no IE split)",
				sessTag(sess), len(body))
		}
		return
	}
	// G10 in-world bundles carry a [02 00] mercury channel header before
	// the IE stream (old-dial BUNDLE-UP shape); the pre-b801-channel code
	// split from offset 2 — keep that so the header does not dispatch as
	// an empty select IE.
	ieStart := 0
	if len(ieRegion) >= 2 && ieRegion[0] == 0x02 && ieRegion[1] == 0x00 {
		ieStart = 2
	}
	ies, consumed := protocol.SplitIEsWith(ieRegion, ieStart)
	// Q1 headerless compound fix 2026-12-26 (live sid=34342 12:24:37.342,
	// run/cluster-manual-a8626fe.log n=394 seq=387): quest-accept taps ride
	// a headerless [id][len u16 BE] compound (manifest burst record shape,
	// manifestBurstWalk above): rec1 id=0x80 len=6 = [eid u32 LE][qid u16
	// LE], rec2/rec3 id=0xbd len=16, tail a movement record. The lenient
	// [id][len u8] walk turned it into phantom IE{0x80,len=0} + overrun
	// IE{0x06,len=81} — live logs "onAcceptQuestIE: short body len=0" +
	// "unknown IE 0x06 len=81" — and the accept payload never reached
	// onAcceptQuestIE. Recover the first record only; rec2/rec3 (0xbd
	// sub-slot) keep the legacy lenient treatment.
	// GUIDE-DIALOG FIX 2026-12-26 (live 21:55:44.830, trader 王得力 tap,
	// frame b8 01 c3 0c 85 32 80 00 04 87 00 21 00): the same headerless
	// shape carries len=4 = [eid u32 LE] for plain NPC use (eid 0x00210087
	// = guide trader, place 135); the lenient walk made the live pair
	// "onAcceptQuestIE: short body len=0" + "unknown IE 0x04 len=135".
	// D1 FIX 2026-12-28 (live 01:15:33.645, run/cluster-manual-obs-07fb8da-
	// r2.log:41630-41660): the turn-in tap rides id=0x81 len=7 =
	// [u32 wireNPC][u16 qid][u16 extra] (frame 81 00 07 513d1100 1505 00 ...
	// — the lenient walk read len=0x00 and the stub logged len=0). Same
	// headerless [id][len u16 BE] record shape, same rescue.
	if ieStart == 0 && len(ieRegion) >= 3 &&
		(ieRegion[0] == 0x80 || ieRegion[0] == 0x81) && ieRegion[1] == 0x00 &&
		(ieRegion[2] == 0x06 || ieRegion[2] == 0x04 ||
			(ieRegion[0] == 0x81 && ieRegion[2] == 0x07)) {
		recLen := int(ieRegion[2])
		end := 3 + recLen
		if len(ieRegion) >= end {
			ies = []*protocol.IE{{ID: ieRegion[0], Len: recLen, Body: ieRegion[3:end], Offset: 0, End: end}}
			consumed = end
			// RESCUE-TAIL FIX 2026-12-27 (live 19:39:52.733 sid=40648,
			// cluster-manual-obs-9da78db.log:66943-66952): the 96B frame is
			// [80 0004][eid] + [c0 002a]<42B save-shortcut hotkeys> + [c1
			// 0002] + mercury tail. The old code kept only rec1 and dropped
			// the rest ("dropped tail len=79 op=0xc0"), so the 0xc0 never
			// reached onSaveShortcut. ORIG onBaseAppPacketLocked dispatches
			// EVERY IE the split yields (extract/pseudo-text/server/
			// __*Server.onBaseAppPacketLocked.c:709-723, eid routing
			// :1183-1244), so walk the tail as [id][len u16 BE] records —
			// the same shape rec1 uses — and append them for the shared
			// dispatchIE loop below (0xc0 -> onSaveShortcut, unknown ids
			// fall to logUnknownIe). A truncated/overrunning record means
			// the mercury tail bytes: log and stop, never dispatch.
			for pos := end; pos < len(ieRegion); {
				id := ieRegion[pos]
				if pos+3 > len(ieRegion) {
					slog.Printf("headerless-0x80-rescue: tail 0x%02x truncated at %d (no dispatch)", id, pos)
					break
				}
				n := int(binary.BigEndian.Uint16(ieRegion[pos+1 : pos+3]))
				if n == 0 || pos+3+n > len(ieRegion) {
					slog.Printf("headerless-0x80-rescue: tail 0x%02x len=%d overruns at %d (no dispatch)", id, n, pos)
					break
				}
				ies = append(ies, &protocol.IE{ID: id, Len: n, Body: ieRegion[pos+3 : pos+3+n], Offset: pos, End: pos + 3 + n})
				pos += 3 + n
			}
		}
	}
	// Post-fix unreachable for 02 00 heads (isOpaqueMovementBundle returns
	// them opaque above); kept for the evidence trail.
	// STRICT-SPLIT FIX 2026-12-25 (31B world-entry position frames, live
	// sid=45535): the `02 00` header marks a mercury IE stream — dispatch
	// its split ONLY when every IE is well-formed (no Overrun/Truncated)
	// and the walk consumed ieRegion exactly. The 31B frames are `02 00` +
	// float coords + tail seq — float bytes mis-split as ghost IEs (live:
	// IE 0xC0 with a length overrun -> dispatchIE case 0xc0 ->
	// onSaveShortcut -> 14B `b8 01 00000000 05 00 01 ...` key=0 push;
	// golden-1222 frames.json has ZERO down-b801 — the family is
	// server-never-sends). Such frames are opaque bundles: ack only, never
	// dispatch. Bundles WITHOUT the `02 00` header keep the legacy lenient
	// split — the enableEntities wire form is [08][fixed 8B body d3*8]
	// with no len byte (old-dial tx2_handle_b8.py; the lenient overrun
	// split is pinned by fix9c01_bookkeeping_golden_test.go), so a blanket
	// strict gate would kill it.
	strict := ieStart == 2 && consumed == len(ieRegion)
	for _, ie := range ies {
		if ie != nil && (ie.Overrun || ie.Truncated) {
			strict = false
			break
		}
	}
	if !strict {
		if ieStart == 2 {
			sess.LastAckedClientSeq = int64(seq)
			s.chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, seq))
			slog.Printf("opaque-b801-bundle: tag=%q len=%d consumed=%d/%d ies=%d (ack-only, no dispatch)",
				sessTag(sess), len(body), consumed, len(ieRegion), len(ies))
			return
		}
		// headerless bundle with a broken record: fall through to the
		// legacy loop (fix9c01 enableEntities lives here), ack below.
	}
	enableEnt := false
	for _, ie := range ies {
		if ie == nil {
			continue
		}
		switch ie.ID {
		case 0x00:
			// empty-bundle filler ([00][00] pairs): frame ack below.
		case 0x08:
			// enableEntities: charlist trigger (ORIG live).
			enableEnt = true
		default:
			// G10: in-world b801-wrapped mercury IE bundle
			// (0x82 attack uplink pk-20603134, corpse getItem, ...).
			s.dispatchIE(sess, ie)
		}
	}
	sess.BundleSeen++
	sess.LastAckedClientSeq = int64(seq)
	// frame ack (ORIG acks EVERY b801 frame; ieId = channel counter).
	ackId := sess.B801ChanCtr
	if enableEnt {
		s.chanSeqSend(sess, b8AckFrame(key, ackId, seq))
		s.chanSeqSend(sess, chan98Frame(key, byte(sess.B801ChanCtr), 0x00))
		if !sess.SentCharList {
			// ORIG live path: the GATED sendCharacterList (baseapp.go:3507,
			// v1.1 0x956d60 / zword-v1.0 0x962a00) — password accounts get
			// the PwdGateMS deferred charlist; passwordless go straight
			// through sendCharacterListNow.
			s.sendCharacterList(sess)
		}
		if first {
			s.sendAccountEntityProvision(sess)
		}
		return
	}
	s.chanSeqSend(sess, b8AckFrame(key, ackId, seq))
	if first {
		s.sendAccountEntityProvision(sess)
	}
}

// sendAccountEntityProvision sends the ORIG 0006 account entity (eid=1,
// type=2) that provisions the client's entity table before charlist /
// world entry (golden frames.hex #003; ORIG live capture 2026-12-18: the
// first b801 frame draws it right after the 9c01 ack).
func (s *Server) sendAccountEntityProvision(sess *session.Session) {
	accBody := append(u32le(1), u16le(2)...)
	s.rawSend(sess, mercFrame(0x06, accBody))
	s.mu.Lock()
	s.avatarIDsInUse[1] = true
	s.mu.Unlock()
}

// onBaseAppPacket_fm mirrors the Go autogenerated method-value wrapper
// (audit table B: no wire semantics).
func (s *Server) onBaseAppPacket_fm(sess *session.Session, body []byte) {
	s.onBaseAppPacketLocked(sess, body)
}

// onC2SSubSlotOp routes the ORIG onC2SSubSlot secondary sub-op table
// (0xa7b3e0, r122.go:253; decompile re/decomp/tw2server/
// server.(_Server).onC2SSubSlot__a7b3e0.c): the raw 0xbd IE body is
// [4B hdr][sub u8][args...] — ORIG reads sub at body[4]
// (pseudocode: v15 = *(uint8_t*)(v4+4)), args at body[5:], and
// len(body) < 5 is error-logged and dropped. SplitIEsWith 0x7e0fa0
// (:355-371) pins the IE slice at pure payload, so Go ie.Body == the
// buffer ORIG indexes — the miniclient 0xbd frames already carry the
// wire shape [ownEID u32][sub][args] (SendRelive/SendGoToHell).
// G5-2 fix (audit re/GATE5-RISK-AUDIT.md §2): the port previously read
// sub at body[0], so every real-client frame routed on hdr[0] and fell
// to default. Sub ids per decompile:
//
//	0x00-0x16 onTeamSub   0x6a-0x75 onTradeSub      0x78 onSitDown
//	0x79 onStandUp        0x7a onSummonKobold       0x7b onSummonMammon
//	0x7c onBackStone      0x7d onGoToHell           0x7e onInquireStone
//	0x80 onShapeShift     0x81 onConfirmRelive      0x82 onLeaveHorse
//	0x83 onDoEmote        0x85 onAbandonQuestIE     0x86 onKeepSkill
//	0x88 onSBSetMode      0x89 onSBOrderComeBack    0x8a onSBOrderAttack
//	0x8b onSBUnsummon     others -> unknown-sub error log
//
// CORRECTION (G5 fix 2026-12-21, rule ⑩ source veto): the gate-5 audit
// claimed ORIG also routes 0x7f to onInquireStone ("17 keys vs 16").
// Both decompile renditions contradict that: the JSON extract guards the
// inquire-stone arm with `(int64_t)v15 <= 0x7e` and the line rendition
// with `if (uVar2 < 0x7f)` — 0x7f falls through every arm to the
// unknown-sub log (same bucket as 0x84/0x87). The port's default-log
// already matches ORIG, so no key was added.
//
// (The legacy onC2SSubSlot above is the port's IE 0x08 enableEntities
// handler and predates the ORIG name — not the same function.)
func (s *Server) onC2SSubSlotOp(sess *session.Session, body []byte) {
	if len(body) < 5 {
		slog.Printf("onC2SSubSlotOp: short frame len=%d", len(body))
		return
	}
	sub := body[4]
	args := body[5:]
	switch {
	case sub < 0x17:
		// decompile: uVar2 < 0x17 -> onTeamSub 0xb4bfa0 (sub passed).
		// Lane #23: re-attach the sub at body[0] (same convention as
		// onTradeSub) so onTeamSub can dispatch the sub-op table — ORIG
		// passes the sub separately from body+5.
		s.onTeamSub(sess, append([]byte{sub}, args...))
	case sub < 0x6a:
		slog.Printf("onC2SSubSlotOp: unknown sub=0x%02x len=%d", sub, len(args))
	case sub < 0x76:
		// decompile: 0x69 < uVar2 < 0x76 -> onTradeSub 0xb54650; ORIG
		// passes (sub, body+5) separately, the port onTradeSub reads the
		// sub opcode at body[0], so re-attach it ahead of args.
		s.onTradeSub(sess, append([]byte{sub}, args...))
	case sub == 0x78:
		s.onSitDown(sess, args)
	case sub == 0x79:
		s.onStandUp(sess, args)
	case sub == 0x7a:
		s.onSummonKobold(sess, args)
	case sub == 0x7b:
		s.onSummonMammon(sess, args)
	case sub == 0x7c:
		s.onBackStone(sess, args)
	case sub == 0x7d:
		s.onGoToHell(sess, args)
	case sub == 0x7e:
		s.onInquireStone(sess, args)
	case sub == 0x80:
		s.onShapeShift(sess, args)
	case sub == 0x81:
		s.onConfirmRelive(sess, args)
	case sub == 0x82:
		s.onLeaveHorse(sess, args)
	case sub == 0x83:
		s.onDoEmote(sess, args)
	case sub == 0x85:
		s.onAbandonQuestIE(sess, args)
	case sub == 0x86:
		s.onKeepSkill(sess, args)
	case sub == 0x88:
		s.onSBSetMode(sess, args)
	case sub == 0x89:
		s.onSBOrderComeBack(sess, args)
	case sub == 0x8a:
		s.onSBOrderAttack(sess, args)
	case sub == 0x8b:
		s.onSBUnsummon(sess, args)
	default:
		slog.Printf("onC2SSubSlotOp: unknown sub=0x%02x len=%d", sub, len(args))
	}
}

// dispatchIE routes a baseapp IE by inner id.
func (s *Server) dispatchIE(sess *session.Session, ie *protocol.IE) {
	// OBS-L5 span: per-IE business op on the shared gate/map dispatch. Attrs
	// carry wire ids only (IE id + leading eid); every span is a root — the
	// existing session.enter_world / game.stall_op sites also start from
	// context.Background(), so no parent hierarchy changes.
	_, span := obstrace.StartSpan(context.Background(), "game.ie_op",
		attribute.Int("tx2.ie", int(ie.ID)))
	defer span.End()
	if eid := eidOfBody(ie.Body); eid >= 0 {
		obstrace.SetAttrs(span, attribute.Int("tx2.eid", int(eid)))
	}
	switch ie.ID {
	case 0x01:
		s.onAccountLogin(sess, ie.Body)
	// D20 A1/A2 raw keys (ORIG bVar3==0xc2/0xc3, baseapp.go:3753/4220):
	// create/select on their real wire ids; the b8-channel wrapped forms
	// are intercepted earlier in onB8Channel, this serves the raw
	// ParseBaseAppPacket path (miniclient/e2e/probes).
	case 0xC2:
		s.onCreateCharacter(sess, ie.Body)
	case 0xC3:
		s.onSelectCharacter(sess, ie.Body)
	case 0xc4:
		// PARITY-3 (ORIG bVar3==0xc4 -> onDisconnect 0x96a3a0, decomp
		// onBaseAppPacketLocked__9502c0.c:571-573; client disconnect
		// notice, server--__*Server.onDisconnect.c).
		s.onDisconnectIE(sess, ie.Body)
	// D20 A1 (ORIG bVar3==2 -> onAvatarUpdate 0x958580, baseapp.go:1948):
	// raw wire 0x02 is the avatar/move-stream IE. The old miniclient
	// onSelectCharacter alias mis-routed real-client 20B avatar frames into
	// the select path (ParseSelectCharacter truncation -> blank-name
	// fallback re-sent the world-entry burst / sendLoginFail spam). Real
	// selects ride the raw 0xC3 / channel kind 0xC3 below and in
	// onB8Channel/onChannelPacket, so the 0x02 key is RE-KEYED (audit §6.1:
	// 兩個 case 重 key), not dual-keyed.
	case 0x02:
		s.onAvatarUpdate(sess, ie.Body)
	// D20 A2 (ORIG bVar3==3 -> onPoseUpdate 0x9578e0, baseapp.go:1850):
	// same conflict teardown for the pose IE (was onCreateCharacter).
	case 0x03:
		s.onPoseUpdate(sess, ie.Body)
	case 0x07:
		// ORIG map-1.log orv4 @12:07:10.418Z: the client reports its entity
		// table via IE id=0x07 ([eid u16][fam u16] per record) and expects
		// ACK + "补现" re-push of ledger entities it lacks; leaving these
		// unanswered stalled the client on the loading screen (m0v20).
		s.onEntityReportIE(sess, ie.Body)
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
	case 0x80:
		// ORIG baseapp.go:427-540: station use, eid-range routed.
		s.onIE80Use(sess, ie.Body)
	case 0x81:
		// ORIG baseapp.go:541-600: cancel/turnpage/answer/bind.
		s.onIE81Cancel(sess, ie.Body)
	case 0x82:
		// ORIG baseapp.go:601-701: detail/arrive/getitem/attack.
		s.onIE82Detail(sess, ie.Body)
	case 0x83:
		// ORIG baseapp.go:725-746: dak bid / guide buy. Go G14: registered
		// stall eids (small) keep the stall buy path.
		if eidOfBody(ie.Body) >= 0 && stallShopByEid(uint32(eidOfBody(ie.Body))) != nil {
			s.onStallC2S(sess, 0x83, ie.Body)
			return
		}
		if isDakEIDBodyLen(ie.Body) {
			s.onDakBidStation(sess, ie.Body)
			return
		}
		if isGuideEIDBodyLen(ie.Body) {
			s.onGuideBuy(sess, ie.Body)
			return
		}
		// D20 A3 (ORIG skilluse.go:275): the isDak/isGuide eid probes miss ->
		// onUseSkill (0xb16fa0). The port fell to logUnknownIe here, so every
		// real-client combat cast landed on the floor (戰鬥全啞).
		s.onUseSkill(sess, ie.Body)
	case 0x84:
		// ORIG baseapp.go:749-787: dak price / guide sell. Go G14: stall sell.
		if eidOfBody(ie.Body) >= 0 && stallShopByEid(uint32(eidOfBody(ie.Body))) != nil {
			s.onStallC2S(sess, 0x84, ie.Body)
			return
		}
		if isDakEIDBodyLen(ie.Body) {
			s.onDakPriceStation(sess, ie.Body)
			return
		}
		if isGuideEIDBodyLen(ie.Body) {
			s.onGuideSell(sess, ie.Body)
			return
		}
		s.logUnknownIe(0x84, ie.Len)
	case 0x85:
		// ORIG baseapp.go:762-787: dak income draw. Go G14: stall retrieve.
		if eidOfBody(ie.Body) >= 0 && stallShopByEid(uint32(eidOfBody(ie.Body))) != nil {
			s.onStallC2S(sess, 0x85, ie.Body)
			return
		}
		if isDakEIDBodyLen(ie.Body) {
			s.onDakDrawIncome(sess, ie.Body)
			return
		}
		// D20 A4 (ORIG skilluse.go:1066): probes miss -> onCancelSkill
		// (0xb1b440). Was logUnknownIe: channelled-cast cancels dropped.
		s.onCancelSkill(sess, ie.Body)
	case 0x86, 0x87, 0x88:
		// ORIG baseapp.go:828-970: guide repair / dak spec income / corpus
		// draw / set signal, eid-range routed (same [eid u32][args] body).
		s.onIE86to89(sess, ie.ID, ie.Body)
	case 0x89:
		// G5-1 定案 (G5 fix 2026-12-21, PE disassembly of tw2server.exe
		// tw2106serverc-v1.1, onBaseAppPacketLocked 0x9502c0): ORIG
		// routes IE 0x89 to onSwitchChannel — cmp r12,0x89 @0x951340 /
		// cmp r12,0xc5 @0x951349 → je → call 0x96f320 onSwitchChannel →
		// jmp 0x95100d (iteration end). The 0x89→isGuideEIDBody→
		// onGuideRepair probe seen in the decompile (:815, asm 0x951f00)
		// is DEAD CODE: the deep probe chain's only entry is jne 0x95160a
		// @0x951373, taken strictly after the 0x89 capture, and no jump
		// targets the 0x951ef8-0x951f0d block directly. Evidence A
		// (onSwitchChannel) wins over evidence B (eid family); no
		// TW2_0X89_ROUTE env switch needed.
		s.onSwitchChannel(sess, ie.Body)
	case 0xc5:
		// ORIG cmp r12,0xc5 @0x951349 → je → same onSwitchChannel call.
		s.onSwitchChannel(sess, ie.Body)
	case 0x8b:
		// D20 A6 (ORIG bVar3==0x8b -> onChatChannelIE 0x96a820 with its
		// channel-label pair): chat-channel IE on the raw key.
		s.onChatChannelIE(sess, ie.Body)
	case 0x8c:
		// D20 A6 (ORIG bVar3==0x8c -> onChatIE 0x956000, baseapp.go:1609):
		// the real client's chat IE. Miniclient 0x0C alias kept below.
		s.onChatIE(sess, ie.Body)
	case 0x8e:
		// D20 A6 (ORIG bVar3==0x8e -> onWorldChatIE 0x96db40,
		// baseapp.go:5364): 0 caller in the port until now.
		s.onWorldChatIE(sess, ie.Body)
	case 0x09:
		// D20 A7 (ORIG bVar3==9 -> onReqEntityUpdate 0x9888c0):
		// client entity-refresh poll; fell to logUnknownIe.
		s.onReqEntityUpdate(sess, ie.Body)
	case 0x93:
		// D20 A8 (ORIG bVar3==0x93 -> onDiscardItem 0x9d64e0).
		s.onDiscardItem(sess, ie.Body)
	case 0x94:
		// D20 A8 (ORIG bVar3==0x94 -> onDiscardEquipment 0x9d7080).
		s.onDiscardEquipment(sess, ie.Body)
	case 0x95:
		// D20 A8 (ORIG bVar3==0x95 -> onUseCommonItem 0xb01a60).
		s.onUseCommonItem(sess, ie.Body)
	case 0x99:
		// D20 A8 (ORIG bVar3==0x99 -> onExchangeInvEqu 0x9e2560).
		s.onExchangeInvEqu(sess, ie.Body)
	case 0x9a:
		// D20 A8 (ORIG bVar3==0x9a -> onExchangeInv 0xa7a6e0).
		s.onExchangeInv(sess, ie.Body)
	case 0x9e:
		// D20 A9 (ORIG bVar3==0x9e -> onConsignItem 0x9ae740).
		s.onConsignItem(sess, ie.Body)
	case 0x9f:
		// D20 A9 (ORIG bVar3==0x9f -> onUnconsignItem 0x9b0a60).
		s.onUnconsignItem(sess, ie.Body)
	case 0xa0:
		// D20 A9 (ORIG bVar3==0xa0 -> onReconsignItem 0x9b2f20).
		s.onReconsignItem(sess, ie.Body)
	case 0xd9:
		// D20 A9 (ORIG bVar3==0xd9 -> onShowConsign 0x9b0720).
		s.onShowConsign(sess, ie.Body)
	case 0xda:
		// D20 A9 (ORIG bVar3==0xda -> onModifyConsign 0x9b2000).
		s.onModifyConsign(sess, ie.Body)
	case 0xdf:
		// D20 A9 (ORIG bVar3==0xdf -> onCloseConsign 0x9b4560).
		s.onCloseConsign(sess, ie.Body)
	case 0xb1:
		// D20 A10 (ORIG bVar3==0xb1 -> onFriendApply 0x9ec400 mode=1).
		s.onFriendApply(sess, ie.Body)
	case 0xb3:
		// D20 A10 (ORIG bVar3==0xb3 -> onFriendApply 0x9ec400 mode=2).
		s.onFriendApply(sess, ie.Body)
	case 0xba:
		// D20 A10 (ORIG bVar3==0xba -> onFriendApply 0x9ec400 mode=3).
		s.onFriendApply(sess, ie.Body)
	case 0xb2:
		// D20 A10 (ORIG bVar3==0xb2 -> onFriendAccept 0x9edd00 mode=1).
		s.onFriendAccept(sess, ie.Body)
	case 0xb4:
		// D20 A10 (ORIG bVar3==0xb4 -> onFriendAccept 0x9edd00 mode=2).
		s.onFriendAccept(sess, ie.Body)
	case 0xbb:
		// D20 A10 (ORIG bVar3==0xbb -> onFriendAccept 0x9edd00 mode=3).
		s.onFriendAccept(sess, ie.Body)
	case 0xb5:
		// D20 A10 (ORIG bVar3==0xb5 -> onFriendReject 0x9efd20 mode=2).
		s.onFriendReject(sess, ie.Body)
	case 0xcc:
		// D20 A10 (ORIG bVar3==0xcc -> onFriendReject 0x9efd20 mode=1).
		s.onFriendReject(sess, ie.Body)
	case 0xd0:
		// D20 A10 (ORIG bVar3==0xd0 -> onFriendReject 0x9efd20 mode=3).
		s.onFriendReject(sess, ie.Body)
	case 0xd4:
		// D20 A10 (ORIG bVar3==0xd4 -> onFriendDel 0x9f03e0).
		s.onFriendDel(sess, ie.Body)
	case 0xd7:
		// PARITY-3 (ORIG bVar3==0xd7 -> friendTeleportAct 0x9f16a0 mode=0,
		// decomp onBaseAppPacketLocked__9502c0.c:927-931;
		// server--__*Server.friendTeleportAct.c).
		s.onFriendTeleport(sess, ie.Body, 0)
	case 0xd8:
		// PARITY-3 (ORIG bVar3==0xd8 -> friendTeleportAct 0x9f16a0 mode=1,
		// decomp onBaseAppPacketLocked__9502c0.c:933-938).
		s.onFriendTeleport(sess, ie.Body, 1)
	case 0xb9:
		// D20 A10 (ORIG bVar3==0xb9 -> onFriendLeadBy 0x9f3ac0).
		s.onFriendLeadBy(sess, ie.Body)
	case 0xbc:
		// D20 A10 (ORIG bVar3==0xbc -> onTeamApply 0xb4bb40).
		s.onTeamApply(sess, ie.Body)
	case 0xc0:
		// D20 A11 (ORIG bVar3==0xc0 -> token check 0xaf7780 -> onSaveShortcut
		// 0xa7d480 -> fall-through onAccountLogin 0x9604c0). The port's
		// 0xC0 already carries the D18r2 varlen token -> onAccountLogin
		// semantics; add the shortcut save before the login continuation.
		s.onSaveShortcut(sess, ie.Body)
		s.onAccountLogin(sess, ie.Body)
	case 0xc6:
		// D20 A6 (ORIG bVar3==0xc6 -> onChatChannelIE 0x96a820).
		s.onChatChannelIE(sess, ie.Body)
	case 0xbd:
		// D20 A5 (ORIG bVar3==0xbd -> onC2SSubSlot 0xa7b3e0, r122.go:253):
		// the secondary sub-op table, wire shape [4B hdr][sub u8][args...]
		// (G5-2: sub at body[4], len<5 logged). The 16-handler
		// family (sit/stand/shapeshift/relive/emote/summons/SB×4/...) had
		// zero callers in the port — every real-client sit/emote/relive/
		// pet/trade-sub frame fell to logUnknownIe.
		s.onC2SSubSlotOp(sess, ie.Body)
	// Legacy go-re inferred dak ids (Task 13) — ORIG has no 0x26-0x2E;
	// kept as aliases so existing GM/probe traffic keeps working.
	case 0x26:
		s.onDakUse(sess, ie.Body)
	case 0x27:
		s.onDakBidStation(sess, ie.Body)
	case 0x28:
		s.onDakPriceStation(sess, ie.Body)
	case 0x2B:
		s.onDakDrawIncome(sess, ie.Body)
	case 0x2C:
		s.onDakDrawCorpus(sess, ie.Body)
	case 0x2D:
		s.onDakAnswer(sess, ie.Body)
	case 0x2E:
		s.onDakArrive(sess, ie.Body)
	default:
		s.logUnknownIe(ie.ID, ie.Len)
	}
}

// ---------------------------------------------------------------------------
// ORIG world-IE routing (tw2server.exe onBaseAppPacketLocked baseapp.go:371-970).
// Station cell methods 0x80-0x89 carry [eid u32 LE][args]; the eid high bits
// select the subsystem:
//
//	stone    0x200000-0x200FFF   (eid&0xFFFFFF)-0x200000 <= 0xFFF
//	guide    0x210000-0x210FFF   eid-0x210000 <= 0xFFF (shop/stall traders)
//	dak      0x300000-0x30FFFF   (eid&0xFFFFFF)-0x300000 <= 0xFFFF
//	boat     0x400000-0x40FFFF
//	corpse   0x500000-0x50FFFF   monster corpse loot
//	questnpc 0x100000-0x1FFFFF   (0x82 touch only)
//	quest    0x700000-0x70FFFF   quest giver npcs
//
// dak station num = (eid & 0xFFFFFF) - 0x300000.
// ---------------------------------------------------------------------------

// eidOfBody reads the leading u32 eid (ORIG stone.go:64-67: len>=4 ? LE32(body) : -1).
func eidOfBody(body []byte) int32 {
	if len(body) < 4 {
		return -1
	}
	return int32(binary.LittleEndian.Uint32(body[0:4]))
}

// isDakEIDBodyLen — ORIG dak.go:198-224 isDakEIDBody: eid>=0 and
// (eid&0xFFFFFF)-0x300000 <= 0xFFFF (station eid 0x300000-0x3FFFFF).
func isDakEIDBodyLen(body []byte) bool {
	e := eidOfBody(body)
	if e < 0 {
		return false
	}
	r := (e & 0xFFFFFF) - 0x300000
	return r >= 0 && r <= 0xFFFF
}

// isGuideEIDBodyLen — ORIG guidenpc.go:81-85: eid-0x210000 <= 0xFFF.
func isGuideEIDBodyLen(body []byte) bool {
	e := eidOfBody(body)
	if e < 0 {
		return false
	}
	r := e - 0x210000
	return r >= 0 && r <= 0xFFF
}

// isBoatEIDBodyLen — ORIG boat.go:138: (eid&0xFFFFFF)-0x400000 <= 0xFFFF.
func isBoatEIDBodyLen(body []byte) bool {
	e := eidOfBody(body)
	if e < 0 {
		return false
	}
	r := (e & 0xFFFFFF) - 0x400000
	return r >= 0 && r <= 0xFFFF
}

// isStoneEIDBodyLen — ORIG stone.go:54-55: (eid&0xFFFFFF)-0x200000 <= 0xFFF.
func isStoneEIDBodyLen(body []byte) bool {
	e := eidOfBody(body)
	if e < 0 {
		return false
	}
	r := (e & 0xFFFFFF) - 0x200000
	return r >= 0 && r <= 0xFFF
}

// isCorpseEIDBodyLen — ORIG corpseloot.go:89: (eid&0xFFFFFF)-0x500000 < 0x100000.
func isCorpseEIDBodyLen(body []byte) bool {
	e := eidOfBody(body)
	if e < 0 {
		return false
	}
	r := (e & 0xFFFFFF) - 0x500000
	return r >= 0 && r < 0x100000
}

// isQuestEIDBodyLen — ORIG baseapp.go:532: (eid&0xFFFFFF)-0x700000 < 0x10000.
func isQuestEIDBodyLen(body []byte) bool {
	e := eidOfBody(body)
	if e < 0 {
		return false
	}
	r := (e & 0xFFFFFF) - 0x700000
	return r >= 0 && r < 0x10000
}

// routeIE80 — pure ORIG 0x80 routing decision (baseapp.go:427-540).
// Returns one of: "stall", "stone", "dak", "boat", "guide", "corpse",
// "questlog", "quest". stall wins when the eid is a registered go-re shop
// (G14 extension); otherwise ORIG eid-range order applies.
func routeIE80(eid int32, stallRegistered bool) string {
	if eid < 0 {
		return "quest" // ORIG eid-range dispatch (aoiProbeOn0x07Locked 0x945d60): eid<0 fallback -> quest accept (JL offset is go-re reconstruction; dispatchIE has no named ORIG body)
	}
	if stallRegistered {
		return "stall"
	}
	r := eid & 0xFFFFFF
	switch {
	case r >= 0x200000 && r <= 0x200FFF:
		return "stone"
	case r >= 0x300000 && r <= 0x30FFFF: // ORIG dak.go:199: r-0x300000 <= 0xFFFF
		return "dak"
	case r >= 0x400000 && r <= 0x40FFFF: // ORIG boat.go:138: r-0x400000 <= 0xFFFF
		return "boat"
	case eid >= 0x210000 && eid <= 0x210FFF:
		return "guide"
	case r >= 0x500000 && r <= 0x50FFFF: // ORIG corpseloot.go:89: r-0x500000 < 0x100000
		return "corpse"
	case r >= 0x700000 && r <= 0x70FFFF: // ORIG baseapp.go:532: r-0x700000 < 0x10000
		return "questlog"
	default:
		return "quest"
	}
}

// routeIE81 — pure ORIG 0x81 routing (baseapp.go:541-600).
func routeIE81(eid int32, stallRegistered bool) string {
	if eid < 0 {
		return "quest"
	}
	if stallRegistered {
		return "stall"
	}
	r := eid & 0xFFFFFF
	switch {
	case r >= 0x200000 && r <= 0x200FFF:
		return "stone"
	case r >= 0x300000 && r <= 0x30FFFF:
		return "dak"
	case eid >= 0x210000 && eid <= 0x210FFF:
		return "guide"
	case r >= 0x500000 && r <= 0x50FFFF:
		return "corpse"
	default:
		return "quest" // ORIG baseapp.go:600 onQuestCompleteIE
	}
}

// routeIE82 — pure ORIG 0x82 routing (baseapp.go:601-701) + go-re G10/G14
// length rules. Returns: "stall", "boat", "guide", "corpse", "questnpc",
// "dak", "attack".
func routeIE82(eid int32, bodyLen int, stallRegistered bool) string {
	if eid < 0 {
		return "attack" // ORIG eid-range dispatch (aoiProbeOn0x07Locked 0x945d60, dak 0x300000 range): eid<0 -> dak/attack tail (JL offset is go-re reconstruction)
	}
	if stallRegistered && bodyLen == 6 {
		return "stall" // go-re G14: [eid][page][pos]
	}
	r := eid & 0xFFFFFF
	switch {
	case r >= 0x400000 && r <= 0x40FFFF:
		return "boat"
	case eid >= 0x210000 && eid <= 0x210FFF:
		return "guide"
	case r >= 0x500000 && r <= 0x50FFFF:
		return "corpse"
	case bodyLen == 7:
		return "corpse" // go-re G10: 7B corpse pickup, small eids
	case bodyLen == 4:
		return "questnpc" // ORIG npcface.go:389 (0x10xxxx) + go-re small eids
	case bodyLen >= 10 && r >= 0x300000 && r <= 0x30FFFF:
		return "dak"
	default:
		return "attack"
	}
}

// onIE80Use — ORIG baseapp.go:427-540 (0x80 station use).
// Go G14 extension: small eids registered in the stall shop table route to
// onStallC2S (ORIG guide range is 0x210000+; go-re traders use avatarIDAlloc
// small eids — ORIG live capture 2026-12-19 confirmed both shapes).
func (s *Server) onIE80Use(sess *session.Session, body []byte) {
	e := eidOfBody(body)
	switch routeIE80(e, e >= 0 && stallShopByEid(uint32(e)) != nil) {
	case "stall":
		s.onStallC2S(sess, 0x80, body)
	case "stone":
		s.onStoneUse(sess, body)
	case "dak":
		s.onDakUse(sess, body)
	case "boat":
		s.onBoatUse(sess, body)
	case "guide":
		s.onGuideUse(sess, body)
	case "corpse":
		s.onCorpseUse(sess, body) // ORIG: monsterGet+onCorpseUse unconditionally
	case "questlog":
		// ORIG baseapp.go:533: quest-giver use -> log only (dialog via 0x23/0x82).
		slog.Printf("onIE80Use: quest npc eid=%d use (no action, ORIG logs)", e)
	default:
		s.onAcceptQuestIE(sess, body)
	}
}

// onIE81Cancel — ORIG baseapp.go:541-600 (0x81 cancel/turnpage/answer/bind).
func (s *Server) onIE81Cancel(sess *session.Session, body []byte) {
	e := eidOfBody(body)
	switch routeIE81(e, e >= 0 && stallShopByEid(uint32(e)) != nil) {
	case "stall":
		s.onStallC2S(sess, 0x81, body)
	case "stone":
		s.onStoneBind(sess, body)
	case "dak":
		s.onDakAnswer(sess, body)
	case "guide":
		s.onGuideTurnPage(sess, body)
	case "corpse":
		s.onCorpseCancelUse(sess, body)
	default:
		s.onQuestCompleteIE(sess, body) // ORIG baseapp.go:600
	}
}

// onIE82Detail — ORIG baseapp.go:601-701 (0x82 detail/arrive/getitem/attack).
// Routing order: boat -> guide -> corpse -> questnpc(0x10xxxx, len==4) -> dak
// (len>=10, eid>=0) -> attack. Go G14: registered stall eids keep the old
// length-based stall-detail path (6B [eid][page][pos]).
func (s *Server) onIE82Detail(sess *session.Session, body []byte) {
	e := eidOfBody(body)
	switch routeIE82(e, len(body), e >= 0 && stallShopByEid(uint32(e)) != nil) {
	case "stall":
		s.onStallC2S(sess, 0x82, body)
	case "boat":
		s.onBoatArrive(sess, body)
	case "guide":
		s.onGuideDetail(sess, body)
	case "corpse":
		s.onCorpseGetItem(sess, body)
	case "questnpc":
		s.onQuestNpcTouchIE(sess, body)
	case "dak":
		s.onDakArrive(sess, body)
	default:
		s.onAttackIE(sess, body)
	}
}

// isQuestNpcEID82 — ORIG npcface.go:389 + baseapp.go:688: eid in
// 0x100000-0x1FFFFF and body len == 4 -> quest npc touch. go-re assigns
// small sequential wire eids to quest npcs (no 0x10xxxx tagging), so a
// 4-byte 0x82 frame with any valid eid counts as a quest npc touch.
func isQuestNpcEID82(body []byte) bool {
	e := eidOfBody(body)
	if e < 0 || len(body) != 4 {
		return false
	}
	if (e&0xFFFFFF) >= 0x100000 && (e&0xFFFFFF) <= 0x1FFFFF {
		return true
	}
	return e < 0x100000 // go-re small-eid quest npc
}

// onIE86to89 — ORIG baseapp.go:828-970: the flat IE-id chain covering
// 0x86/0x87/0x88 (and the 0x93-0x95/0xb1-0xbc/0xcc/0xd0/0xd4/0xd7/
// 0xd8/0xb9 family reached through the same dispatch). For 0x86-0x88 the
// body layout is identical to 0x80-0x85: [eid u32 LE @0][args]; the eid
// high bits pick the handler:
//
//	0x86: guide eid -> onGuideRepair; dak eid -> onDakDrawSpecIncome;
//	      else -> onSetSignal (ORIG baseapp.go:840-856)
//	0x87: guide eid -> onGuideRepair; dak eid -> onDakDrawCorpus;
//	      else -> onAttribUp (ORIG baseapp.go:955-970)
//	0x88: guide eid -> onGuideRepair (ORIG baseapp.go:834-836)
//
// G5-1 (2026-12-21): 0x89 left this family — PE disassembly proves ORIG
// captures 0x89 in the outer chain (cmp @0x951340 -> onSwitchChannel
// 0x96f320) before the probe chain's single entry (jne 0x95160a
// @0x951373), so the in-chain 0x89→onGuideRepair probe (asm 0x951f00)
// is unreachable dead code. dispatchIE routes 0x89 to onSwitchChannel.
func (s *Server) onIE86to89(sess *session.Session, id uint8, body []byte) {
	e := eidOfBody(body)
	isGuide := e >= 0 && isGuideEIDBodyLen(body)
	isDak := e >= 0 && isDakEIDBodyLen(body)
	switch id {
	case 0x86:
		if isGuide {
			s.onGuideRepair(sess, body)
			return
		}
		if isDak {
			s.onDakDrawSpecIncome(sess, body)
			return
		}
		s.onSetSignal(sess, body)
	case 0x87:
		if isGuide {
			s.onGuideRepair(sess, body)
			return
		}
		if isDak {
			s.onDakDrawCorpus(sess, body)
			return
		}
		s.onSetSignal(sess, body)
	case 0x88:
		if isGuide {
			s.onGuideRepair(sess, body)
			return
		}
		s.onSetSignal(sess, body)
	}
}

// isDakEIDBodyAt — isDakEIDBodyLen reading the eid at body[off:].
func isDakEIDBodyAt(body []byte, off int) bool {
	if off+4 > len(body) {
		return false
	}
	e := int32(binary.LittleEndian.Uint32(body[off : off+4]))
	if e < 0 {
		return false
	}
	r := (e & 0xFFFFFF) - 0x300000
	return r >= 0 && r <= 0xFFFF
}

// isGuideEIDBodyAt — isGuideEIDBodyLen reading the eid at body[off:].
func isGuideEIDBodyAt(body []byte, off int) bool {
	if off+4 > len(body) {
		return false
	}
	e := int32(binary.LittleEndian.Uint32(body[off : off+4]))
	if e < 0 {
		return false
	}
	r := e - 0x210000
	return r >= 0 && r <= 0xFFF
}

// leaveStaleAccountEntry drops the previous session's world entry + session
// for the same account (ORIG onAccountLogin.c:1055-1059 relogin path calls
// aoiLeave then dropSession). aoiLeave persists the role incl. position
// (persistRoleData @aoiLeave.c:290), so the crashed client's last position
// reaches the store before the new login reads it - roleSaveTick cannot do
// this (fingerprint has no pos/SpaceID), which is the relogin-respawn bug.
func (s *Server) leaveStaleAccountEntry(sess *session.Session) {
	if sess == nil || sess.Account == "" {
		return
	}
	for _, old := range s.worldValues() {
		if old.Sess == nil || old.Sess == sess || old.Sess.Account != sess.Account {
			continue
		}
		// D4 FIX 2026-12-28: the stale entry must leave the world map —
		// exactly-once teardown (freeEntry = aoiLeave broadcast+persist +
		// worldDelete + gridDrop). aoiLeave alone kept the entry live in
		// s.world, so a relogin inside the C0 grace window showed a second
		// same-name entity until the 1.2s sweep (obs-07fb8da-r2 同名 id=11).
		// ORIG aoiLeave.c:110 deletes the world entry inside aoiLeave; Go's
		// teardown point is freeEntry.
		s.freeEntry(old)
		s.dropSessionLocked(old.Sess.Tag, "closed")
	}
}

// onAccountLogin: pk-e60ec2d5 — loginReply needs eid=1 (Account entity) +
// A4 ordered envelope + independent RESET_ENTITIES(0x05, FIXED 1B keepBase=0)
// after SELECT REPLY.
func (s *Server) onAccountLogin(sess *session.Session, body []byte) {
	// OBS-L5 (span-local-sink): account-login entry — completes the
	// account_login → select → enter_world span chain next to
	// selectCharacterImpl below. Account/session identity never enters
	// attrs (freeze R1 denylist).
	_, span := obstrace.StartSpan(context.Background(), "session.account_login")
	defer span.End()
	if s.Store == nil {
		s.sendLoginFail(sess, "no store")
		return
	}
	// ORIG onAccountLogin.c:1055-1059: the same account's stale session is
	// left (aoiLeave -> persist incl. position) and dropped before the
	// charlist answer.
	s.leaveStaleAccountEntry(sess)
	// CRASH-460CB3 (live tw2.exe C0000005@0x460cb3 2026-12-21 12:59:54,
	// gate.log peer .183:38248): the account entity goes out ONCE per
	// session, and the charlist burst must NOT carry 0005 / duplicates.
	// The client's b8 pump re-sends the same 48B varlen C0 (reliable
	// resend ctr increments: 02 00 00 00 -> 03 00 00 00 in the crash log),
	// so the old unconditional burst re-emitted 0006 + 0082 + 0005 + 0081
	// per resend. ORIG live captures (capture/orig-live-20261218/
	// orig_fresh_20261218.log + orig_replay.log) show the charlist as
	// 0082xN -> 0081/0080 with NO 0005 at charlist stage — 000500 only
	// after the C3 select (both captures agree; sendCharacterListNow's
	// own comment already removed its trailing 0005 as "a Go invention").
	// Wrong-stage RESET = the pk-635211cc crash family (0x499c66 /
	// 0x45f983); here the indirect dispatch lands mid-instruction at
	// 0x460cb3 inside the STL vector realloc helper at 0x460930 (UAF
	// shape, cf. pk-20738b8a). ORIG baseapp.go:3478 pushes the charlist
	// through the GATED sendCharacterList only (0x101 = already-sent).
	// task5-D: ORIGINAL mercury account entity (golden #003):
	// [00][06][BE16 0006][eid u32 LE=1][u16 LE type=2] — the 6B body
	// carries eid + entity type only (b801 BuildCreateEntity 21B was a
	// go-re invention).
	if !sess.SentAccountEntity {
		sess.SentAccountEntity = true
		accBody := append(u32le(1), u16le(2)...)
		s.rawSend(sess, mercFrame(0x06, accBody))
		// golden #003 account eid=1 / #010 player eid=6: reserve eid 1 so
		// avatarIDAlloc hands the player a distinct wire eid.
		s.mu.Lock()
		s.avatarIDsInUse[1] = true
		s.mu.Unlock()
	}
	sess.Selected = ""
	// ORIG baseapp.go:3460 (v1.1): the 0xC0 success path stores u16 0x0101
	// at sess+0xda = ActCodeOK=1 + PwdOK=1 (the a1 handler never touches
	// them). baseapp.go:3468-3472: a pending pwd-gate is cleared here with
	// an elapsed log. baseapp.go:3478-3479: the charlist goes out through
	// the GATED sendCharacterList unless it already went out (0x101).
	sess.ActCodeOK = true
	sess.PwdOK = true
	if sess.PwdGateDeferred {
		elapsed := time.Since(time.UnixMilli(sess.PwdGateAtMs))
		sess.PwdGateDeferred = false
		s.Log.Info(fmt.Sprintf("★R195 門檻解除：會話 %s（帳號 %q）扣住 %dms 後 0xC0 到達 → 立即經 sendCharacterList 發角色列表", sess.Tag, sess.Account, elapsed.Milliseconds()))
	}
	if !sess.SentCharList {
		s.sendCharacterList(sess)
	}
	slog.Printf("onAccountLogin: account entity sent for %q", sess.Account)
}

func (s *Server) advertiseIP() string {
	if v := strings.TrimSpace(config.EnvStr("TW2_EXTERNAL_IP", "")); v != "" && v != "0.0.0.0" {
		return v
	}
	return "127.0.0.1"
}

func (s *Server) sendLoginStatus(sess *session.Session, status uint32) {
	ip := s.advertiseIP()
	port := uint32(0)
	if s.baseSock != nil {
		if ua, ok := s.baseSock.LocalAddr().(*net.UDPAddr); ok {
			if !ua.IP.IsUnspecified() {
				ip = ua.IP.String()
			}
			port = uint32(ua.Port)
		}
	}
	// task5-D: ORIGINAL 40B a4ff envelope (golden frames.hex #000).
	// nameLen is forced to 1 -> the 20B fixed IP:port block even for
	// multi-char accounts: the VM golden capture logged in as "e2euser"
	// (7 chars) and still got [10]=01 + the fixed block. The real client
	// (miniclient onLoginReply) requires len>=0x17 && [0]==0xa4 &&
	// [1]==0xff and rejects the old 19B [00][00][be16] frame outright.
	// sessionKey = the gate-allocated channel key (golden shows the
	// 0x51e55101 session magic; BuildLoginReply falls back to it when 0).
	pkt := protocol.BuildLoginReply(sess.RequestID, status, ip, port, sess.LoginSessionKey, 1, sess.Account)
	s.rawSend(sess, pkt)
	sess.SentLoginStatus2 = status == 0
	// task5-D: golden order — a1 gets ONLY the a4ff reply (#000). RESET
	// 0005 (#007), account entity 0006 (#003), charlist 0082/0081
	// (#005/#008) and loginStatus 0080 flag=2 (#009) all ride the AUTH
	// burst (startBusiness pkt1 [00 01]), after the 00ff claim reply.
	// The old a1-time RESET+account+charlist burst was go-re ordering.
}

func (s *Server) sendLoginFail(sess *session.Session, reason string) {
	sess.Rejected = true
	// ORIG sendLoginFail (zword 0xa2da40): EncodeGBK(reason) -> BuildLoginReply
	// -> a4ff frame written to the LOGIN socket (sess+0x1b8). The client's
	// onLoginReply (miniclient 0x875ea0) only accepts a4ff ([0]==0xa4 &&
	// [1]==0xff && len>=0x17); nameLen!=1 selects the name branch
	// ([lenByte][GBK reason]) and the client surfaces it as a login failure.
	// go-re sent BuildLoginStatus (mercury [00][80]) instead -- the client's
	// login-socket parser rejected it outright (not a4ff). Note ORIG
	// sendLoginStatus (0x963d60) is the DIFFERENT function that calls
	// BuildLoginStatus (mercury 0080) for the charlist flag=2/6 status;
	// that one Go matches via mercLoginStatus.
	name := reason
	// ORIG sendLoginFail passes a status code (not nameLen) as header[10]:
	// config--init.c: g_19d7330 = config_EnvInt(<str @0xce846e>, 21, 0xfe)
	// where the 21-char .rdata string is "TW2_LOGIN_FAIL_STATUS" — i.e. the
	// a4ff reject frame carries EnvInt("TW2_LOGIN_FAIL_STATUS", 254). The
	// client (miniclient onLoginReply 0x875ea0) treats [0xa]!=1 as an error
	// and renders its login-fail string table entry [0xa]; the old
	// nameLen value (12 for "bad password") made tw2.exe show its
	// table[12] message 「服務器未開放」 instead of a login error.
	failStatus := uint32(config.EnvInt("TW2_LOGIN_FAIL_STATUS", 254))
	s.rawSend(sess, protocol.BuildLoginReply(sess.RequestID, failStatus, s.advertiseIP(), 0, sess.LoginSessionKey, len(name), name))
	// task5c: 原版拒絕日誌 — reason + session key 方便 gate↔map 對帳。
	s.Log.Errorf("login rejected tag=%s loginKey=%d reason=%s", sess.Tag, sess.LoginSessionKey, reason)
	slog.Printf("sendLoginFail %q: %s", sess.Tag, reason)
}

// ---------------------------------------------------------------- charlist

// onRequestCharList ports ORIG baseapp.go:2927-2952 (v1.1 0x953de0): the
// CharListDedup guard drops a repeat id=8 request while the charlist is
// already out (0x101) or the pwd-gate is pending (0xdc), then the GATED
// sendCharacterList decides (baseapp.go:2952).
func (s *Server) onRequestCharList(sess *session.Session, body []byte) {
	if sess.SentCharList || sess.PwdGateDeferred {
		s.Log.Info(fmt.Sprintf("★R345 角色列表去重：會話 %s（帳號 %q）id=8 **重覆到達** → 整組（0x82/0x81/status=2）不再重发（客戶端 addNew 是追加語義，重发 = 列表裡多一條重複角色）", sess.Tag, sess.Account))
		return
	}
	s.sendCharacterList(sess)
}

// sendCharacterList is the ORIG password-gate (baseapp.go:3507-3550,
// v1.1 0x956d60; zword-v1.0 0x962a00). Two conditions defer the charlist:
//
//   - actcodePending: actcode on AND this session never satisfied it
//     (ORIG: !actCodeForceOff && actCodeOn(g_19d6bff, account.xml attr)
//     && !sess.ActCodeOK@0xda; Go collapses the two ORIG knobs to
//     EnvNotOff("TW2_ACTCODE"), the mapping actCodeGateCheck/InitActCodeGate
//     already use).
//   - hasPwd: the account carries a credential AND PwdOK@0xdb is still 0
//     AND TW2_PWD_GATE_MS > 0 (default 400). ORIG reads PwdOK here; ORIG
//     only sets it in onAccountLogin (0xC0), which is why a password
//     account's pre-0xC0 charlist trigger defers. Go moved the a1-time
//     PwdOK=true to onAccountLogin to keep this read meaningful.
//
// Deferred path: PwdGateDeferred=1 (0xdc) + PwdGateAtMs=UnixMilli (0xe0),
// log, then gatePwdAfter(PwdGateMS) arms the fallback timer. Passwordless
// accounts go straight to sendCharacterListNow (baseapp.go:3549).
func (s *Server) sendCharacterList(sess *session.Session) {
	actcodePending := config.EnvNotOff("TW2_ACTCODE") && !sess.ActCodeOK
	hasPwd := false
	if !actcodePending && !sess.PwdOK && config.PwdGateMS() > 0 {
		hasPwd = s.accountHasPassword(sess.Account)
	}
	if !actcodePending && !hasPwd {
		s.sendCharacterListNow(sess)
		return
	}
	sess.PwdGateDeferred = true
	sess.PwdGateAtMs = time.Now().UnixMilli()
	marker := "R195 口令門檻"
	if actcodePending {
		if hasPwd {
			marker = "R446 激活碼門檻 + R195 口令門檻"
		} else {
			marker = "R446 激活碼門檻"
		}
	}
	s.Log.Info(fmt.Sprintf("★%s：會話 %s（帳號 %q）**整組扣住**（0x82 角色詳情 + 0x81 角色數 + status=2）—— 等 0xC0 定局；兜底 %dms", marker, sess.Tag, sess.Account, config.PwdGateMS()))
	s.gatePwdAfter(sess, int64(config.PwdGateMS()))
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
	// T10 dual-run (ORIG origF frames 013-016): 0082 rows, then 0081
	// count, then 0080 flag=2, then 0005 RESET last.
	// G1 (ORIG sendCharacterListNow 0x962d20): a ZERO-char account draws
	// NO 0082 row and no createBasePlayer/empty-detail synthesis; the 0081
	// count rides a +15ms afterFunc, followed by the a4ff status=2; the
	// charListSettled guard dedups a repeat push.
	if len(chars) == 0 {
		if sess.SentCharList {
			slog.Printf("sendCharacterListNow: zero-char already settled for %q", sess.Account)
			return
		}
		sess.SentCharList = true
		s.wg.Add(1)
		time.AfterFunc(15*time.Millisecond, func() {
			defer s.wg.Done()
			s.sendCharCountRow(sess)
			s.rawSend(sess, mercLoginStatus(1, 2))
			slog.Printf("sendCharacterListNow: zero-char 0081+status2 (+15ms) for %q", sess.Account)
		})
		slog.Printf("sendCharacterListNow: zero-char %q — no 0082, 0081+status2 deferred 15ms", sess.Account)
		return
	}
	s.sendCharDetailRows(sess)
	s.sendCharCountRow(sess)
	s.rawSend(sess, mercLoginStatus(1, 2))
	// ORIG live burst (2026-12-18 VM capture): 0082xN -> 0081 -> 0080(flag=2),
	// NO 0005 — ORIG sends 000500 RESET only on C3 select (cold-select path
	// below already does). The old trailing 0005 here was a Go invention.
	sess.SentCharList = true
	slog.Printf("sendCharacterListNow: %d chars for %q", len(chars), sess.Account)
}

// sendCharDetailRows emits the golden 0082 detail frames (one per char).
// Body per protocol--BuildCharacterDetail.c decompile: total = nameLen +
// 0x1f(31): [charID u32 LE][nameLen u8][name raw GBK][face u8]
// [look 15B][extra 9B][final u8]. Golden extra9 = 00 01 01 00 80 3f 00
// 00 00; final = 01.
// sendCharDetailRows emits the 0082 characterDetail rows.
//
// Client def (unpacked/entities/_packed_xml/3f2feccf.bwpack.xml Account
// ClientMethods): characterDetail(KEY_NAME name, LEVEL lv, APPEARANCE_INFO
// 15B, PHYSIQUE_INFO 9B). Entity-method body = [entityID u32] + args.
//
// G13 root cause (probe_charlist.py 2026-12-17, cluster 32800): the first
// u32 was the DB row ID (3,4,5,...) — the client dispatches entity method
// 0x82 by entityID and the only entity alive at charlist time is the
// Account (eid=1, created by the 0006 frame). Rows for entity 3/4/... were
// dropped → zero cards → empty-name charlist → client sent C3 with
// "\x00\x00" NULL padding. dial2 client-verified (GUI screenshot,
// gui-charlist-golden-20261122): every row carries eid=1 and all cards
// render.
//
// Wire per row (zword BuildCharacterDetail @0x7dfee0 + dial2 byte shape):
//
//	[entityID u32=1][nameLen u8][name GBK][lv u8][aspect 15B][physique 9B][final u8=01]
//
// aspect = APPEARANCE_INFO 5×u16 parts + 5×u8 stars (first 15B of the
// stored 25B look blob); physique = PHYSIQUE_INFO school,sex,face,scale f32,
// hair,hairColor (stored 9B; defaults school=9 ROOKIE sex=1 scale=1.0 when
// absent — school 0 = SCHOOL_DEFAULT renders an empty school label).
const charlistAccountEID = 1

func (s *Server) sendCharDetailRows(sess *session.Session) {
	chars, err := s.Store.ListCharacters(sess.Account)
	if err != nil {
		return
	}
	for _, c := range chars {
		s.rawSend(sess, mercFrame(0x82, charlistDetailRow(c)))
	}
}

// charlistDetailRow builds one 0082 characterDetail row body — byte-exact
// port of ORIG server.sendCharacterListNow (zword 0x962d20) +
// protocol.BuildCharacterDetail (zword 0x7dfee0), verified against the ORIG
// live capture 2026-12-18 (VM, acct v, chars T10/T11/X1):
//
//	[entityID u32=1][nameLen u8][name GBK][lv u8][aspect 15B][physique 9B][final u8]
//
// aspect = ORIG AspectFromEquipWith (real symbol, called from sendCharacterListNow
// 0x962d20; no standalone decompiled body — the old 0x946a92 cite landed inside
// aoiProbeOn0x07Locked which never calls it): derived from the
// character's EQUIPMENT (not the stored appearance blob — tbl_Avatar.aspect
// is zeros ship-side; ORIG live X1 look=2205/2206/2207/0/1092 came from its
// equip). physique = ORIG PhysiqueWithSchoolHex: stored physique with byte0
// forced to the character school. final = birthBP (ORIG live: all three acct
// v chars birthBP=1 -> final=01 while birthplace=3/2/2 — the old
// Birthplace-as-final was wrong).
func charlistDetailRow(c *store.Character) []byte {
	aspect := aspectFromEquipCharlist(c.Equipment)
	physique := charlistPhysiqueBytes(c)
	lv := c.Level
	if lv < 1 {
		lv = 1
	}
	if lv > 255 {
		lv = 255
	}
	// Name rides the raw GBK wire bytes (NameHex); c.Name is UTF-8 since
	// the GBK-decode fix.
	nb := protocol.NameBytes(c.NameHex, len(c.NameHex), c.Name, len(c.Name))
	detail := make([]byte, 0, 4+1+len(nb)+1+15+9+1)
	detail = append(detail, u32le(charlistAccountEID)...)
	detail = append(detail, byte(len(nb))) // KEY_NAME nameLen u8
	detail = append(detail, nb...)
	detail = append(detail, byte(lv)) // LEVEL u8
	detail = append(detail, aspect[:]...)
	detail = append(detail, physique[:]...)
	return charlistDetailRowFinal(c, byte(c.BirthBP&0xff))
}

// charlistDetailRowFinal is charlistDetailRow with the trailing final byte
// given explicitly. ORIG live create-resp rows (capture/orig-live-20261218
// x3: CBCS/OXRJ/ABCD, all ending ...80 3f) put 0x3f on the freshly-created
// char, while the charlist push rows end birthBP (acct v x3 = 01) - the two
// paths differ; ORIG func2 also sends ONLY the new char's row.
func charlistDetailRowFinal(c *store.Character, final byte) []byte {
	aspect := aspectFromEquipCharlist(c.Equipment)
	physique := charlistPhysiqueBytes(c)
	lv := c.Level
	if lv < 1 {
		lv = 1
	}
	if lv > 255 {
		lv = 255
	}
	// Name rides the raw GBK wire bytes (NameHex); c.Name is UTF-8 since
	// the GBK-decode fix.
	nb := protocol.NameBytes(c.NameHex, len(c.NameHex), c.Name, len(c.Name))
	detail := make([]byte, 0, 4+1+len(nb)+1+15+9+1)
	detail = append(detail, u32le(charlistAccountEID)...)
	detail = append(detail, byte(len(nb))) // KEY_NAME nameLen u8
	detail = append(detail, nb...)
	detail = append(detail, byte(lv)) // LEVEL u8
	detail = append(detail, aspect[:]...)
	detail = append(detail, physique[:]...)
	if charlistFinalByte() {
		detail = append(detail, final)
	}
	return detail
}

// aspectFromEquipCharlist ports ORIG server.AspectFromEquipWith: 15B
// APPEARANCE_INFO from equipment. Equip sorted by item ID DESC (stable sort;
// AspectFromEquipWith has no standalone decompiled body — it is called from
// sendCharacterListNow 0x962d20); itemdata type 1 = weapon -> display list; type 2 =
// armor: stype 2 -> u16@0, stype 4 -> u16@4, stype 5/6 -> u16@6, everything
// else -> u16@2. After the loop weapons[0] -> u16@8; a second weapon lands at
// u16@6 only when that slot is still empty. Bytes 10-14 (stars) stay zero —
// AspectFromEquipWith never writes them.
func aspectFromEquipCharlist(equips []store.EquipSlot) [15]byte {
	var aspect [15]byte
	slots := append([]store.EquipSlot(nil), equips...)
	sort.SliceStable(slots, func(i, j int) bool { return slots[i].ID > slots[j].ID })
	var weapons []int
	for _, e := range slots {
		it, ok := itemdata.Get(e.ID)
		if !ok {
			continue
		}
		id := int64(e.ID)
		switch it.Type {
		case 1:
			weapons = append(weapons, displayWeaponIDCharlist(e.ID))
		case 2:
			switch it.Stype {
			case 2:
				aspect[0], aspect[1] = byte(id), byte(id>>8)
			case 4:
				aspect[4], aspect[5] = byte(id), byte(id>>8)
			case 5, 6:
				aspect[6], aspect[7] = byte(id), byte(id>>8)
			default:
				aspect[2], aspect[3] = byte(id), byte(id>>8)
			}
		}
	}
	if len(weapons) > 0 && weapons[0] >= 0 {
		aspect[8], aspect[9] = byte(weapons[0]), byte(weapons[0]>>8)
	}
	if len(weapons) > 1 && aspect[6]|aspect[7] == 0 && weapons[1] >= 0 {
		aspect[6], aspect[7] = byte(weapons[1]), byte(weapons[1]>>8)
	}
	return aspect
}

// entryAspect15B is the world-entry d6 aspect source, byte-equal to the
// charlist detail card: the stored appearance blob when it carries a
// non-zero 15B APPEARANCE_INFO, else the equipment-derived aspect
// (aspectFromEquipCharlist — ship-side stored blobs are zeros).
func entryAspect15B(appearanceHex string, equips []store.EquipSlot) [15]byte {
	aspect := aspectFromEquipCharlist(equips)
	if b, err := hexBytes(appearanceHex); err == nil && len(b) >= 15 {
		var stored [15]byte
		copy(stored[:], b[:15])
		if stored != ([15]byte{}) {
			return stored
		}
	}
	return aspect
}

// displayWeaponIDCharlist ports ORIG server.displayWeaponID (zword 0x946b20):
// weapon alias lookup; kind "quiver" swaps when TW2_WEAPON_ALIAS is not off
// (default on), kind "nosset" (zword byte-exact 6e 6f 73 73 65 74) swaps when
// TW2_WEAPON_ALIAS_ALL is on. No weapon_alias.json deployed either side ->
// identity in practice.
func displayWeaponIDCharlist(id int) int {
	a, ok := itemdata.WeaponAliasOf(id)
	if !ok {
		return id
	}
	if a.Kind == "quiver" && config.EnvNotOff("TW2_WEAPON_ALIAS") {
		return a.To
	}
	if a.Kind == "nosset" && config.EnvBool("TW2_WEAPON_ALIAS_ALL", false) {
		return a.To
	}
	return id
}

// charlistPhysiqueBytes ports ORIG store.PhysiqueWithSchoolHex (zword
// 0x786e60): stored physique hex with byte0 forced to the character school;
// empty/invalid storage falls back to the dial2 default (school ROOKIE,
// male, scale 1.0).
func charlistPhysiqueBytes(c *store.Character) [9]byte {
	// D15: fallback = go.exe fresh-char physique (d11x): school 9, scale 1.0
	// verbatim @5:9, hair/hairColor 0.
	out := [9]byte{9, 1, 0, 0, 0, 0x00, 0x00, 0x80, 0x3f}
	if b, err := hexBytes(strings.TrimSpace(c.Physique)); err == nil && len(b) > 0 {
		copy(out[:min(9, len(b))], b)
		out[0] = byte(c.School)
	}
	return out
}

// charlistFinalByte reports whether the 0082 characterDetail rows carry the
// trailing zword final byte (TW2_CHARLIST_FINAL env; default on).
func charlistFinalByte() bool {
	return os.Getenv("TW2_CHARLIST_FINAL") != "0"
}

// sendCharCountRow emits the 0081 characterCount frame.
//
// Client def (3f2feccf.bwpack.xml): characterCount(UINT8 number, UINT8
// create, KEY_NAME last) — entity-method body = [entityID u32] + args.
// dial2 client-verified byte shape (gui-charlist-golden-20261122):
//
//	[entityID u32=1][number u8][create u8=3][nameLen u8][last name GBK]
//
// G13 part 2: Go used to send [count u32][sex][race][class][name RAW no len
// prefix] — the client read entityID=count, number=sex(1), create=race(5),
// nameLen=class(8) and a garbage `last` → wrong card count + empty auto-
// select name. create=3 = CC_CAN_CREATE (ship-proven dial2 pair).
func (s *Server) sendCharCountRow(sess *session.Session) {
	chars, err := s.Store.ListCharacters(sess.Account)
	if err != nil {
		return
	}
	number := len(chars)
	if number > 255 {
		number = 255
	}
	name := ""
	nameHex := ""
	if len(chars) > 0 {
		name = chars[len(chars)-1].Name // dial2: last row's name
		nameHex = chars[len(chars)-1].NameHex
	}
	nb := protocol.NameBytes(nameHex, len(nameHex), name, len(name))
	countBody := make([]byte, 0, 4+2+1+len(nb))
	countBody = append(countBody, u32le(charlistAccountEID)...)
	// T10 dual-run (ORIG v1.0.106 origF 0081 frame 014, 1 char): create=5.
	// ORIG live capture 2026-12-18 (VM, 3 chars T10/T11/X1): create=3.
	// Both fit create = 6 - charCount (free slots left; dial2 ship-proven
	// CC_CAN_CREATE=3 for its single-char push). ORIG is wire ground truth.
	createByte := 6 - len(chars)
	if createByte < 0 {
		createByte = 0
	}
	if createByte > 255 {
		createByte = 255
	}
	countBody = append(countBody, byte(number), byte(createByte))
	countBody = append(countBody, byte(len(nb)))
	countBody = append(countBody, nb...)
	s.rawSend(sess, mercFrame(0x81, countBody))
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
	// Real APPEARANCE_INFO 15B + PHYSIQUE_INFO 9B (dial2 tx2_appearance.py);
	// the old code stored the NAME hex as the appearance blob -> garbage face.
	lookHex, physHex := buildCharCreateBlob(ie.Sex, ie.Face&0xff, float32(ie.Rate), ie.Hair&0xff, ie.HairColor&0xff, 9)
	c := &store.Character{
		Account: sess.Account, Name: ie.Name, NameHex: ie.NameHex,
		Level: 1, Appearance: lookHex, Physique: physHex,
		School: 9, Birthplace: ie.Birthplace, BirthBP: ie.Birthplace,
		CreatedAt: time.Now().Format(time.RFC3339),
		SpaceID:   1,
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

// c3DedupeSuppress gates duplicate selectCharacter for the same char id on one
// session inside TW2_C3_DEDUPE_MS (default 500ms). TW2_C3_DEDUPE defaults off
// (pk-b6fb6cf2: 5× C3 / 0.3s duplicate loginReply+world-entry burst).
func (s *Server) c3DedupeSuppress(sess *session.Session, charID int64) bool {
	if !config.EnvBool("TW2_C3_DEDUPE", false) {
		return false
	}
	windowMS := config.EnvInt("TW2_C3_DEDUPE_MS", 500)
	if windowMS <= 0 {
		return false
	}
	window := time.Duration(windowMS) * time.Millisecond
	tag := sessTag(sess)
	now := time.Now()
	s.c3DedupeMu.Lock()
	defer s.c3DedupeMu.Unlock()
	if s.c3Dedupe == nil {
		s.c3Dedupe = map[string]c3DedupeSlot{}
	}
	slot, ok := s.c3Dedupe[tag]
	if ok && slot.charID == charID && now.Sub(slot.at) < window {
		slot.suppressed++
		s.c3Dedupe[tag] = slot
		slog.Printf("selectCharacter: TW2_C3_DEDUPE suppressed duplicate c3 charID=%d count=%d windowMs=%d (pk-b6fb6cf2)", charID, slot.suppressed, windowMS)
		return true
	}
	s.c3Dedupe[tag] = c3DedupeSlot{charID: charID, at: now}
	return false
}

func (s *Server) selectCharacter(sess *session.Session, name string) {
	s.selectCharacterImpl(sess, name, true)
}

// selectCharacterFromC3Wrap skips the dedupe gate (onSelectCharWrapped already
// recorded / suppressed before loginReply).
func (s *Server) selectCharacterFromC3Wrap(sess *session.Session, name string) {
	s.selectCharacterImpl(sess, name, false)
}

func (s *Server) selectCharacterImpl(sess *session.Session, name string, tryDedupe bool) {
	// OBS-L5 span: enter-world flow (load → seed → AoI → entry bundle).
	// Char name/account deliberately absent from attrs (sensitive).
	_, span := obstrace.StartSpan(context.Background(), "session.enter_world",
		attribute.Bool("tx2.dedupe", tryDedupe))
	defer span.End()
	// OBS-L2 pilot-B: entry requested (records-only; each later reject
	// records its own decision with a reason).
	entFact("entry_requested", sess, name, map[string]any{"try_dedupe": tryDedupe})
	if s.Store == nil || name == "" {
		span.SetStatus(codes.Error, "blank_name")
		// D3 (ORIG live 2026-12-20): ORIG draws no error frame for a blank
		// select — the 0080 loginFail re-armed the client's empty-name loop
		// (M0 pk-0f5d8b3f). Log only, no reply.
		slog.Printf("selectCharacter: blank name from %q dropped (no reply, ORIG-parity)", sess.Account)
		entFact("entry_decision", sess, name, map[string]any{"decision": "deny", "reason": "blank_name"})
		return
	}
	c, err := s.Store.FindCharacterByNameGlobal(name)
	if err != nil || c == nil {
		span.SetStatus(codes.Error, "no_char")
		s.sendLoginFail(sess, "select: no char "+name)
		entFact("entry_decision", sess, name, map[string]any{"decision": "deny", "reason": "no_char"})
		return
	}
	// G15: char-name ban gate (ch16 "ban <char>" / HTTP ban by char name).
	if ban, ok := GMBanned(name); ok {
		span.SetStatus(codes.Error, "banned")
		sess.Rejected = true
		s.sendLoginFail(sess, "char banned until "+ban.Until.Format("2006-01-02 15:04"))
		entFact("entry_decision", sess, name, map[string]any{"decision": "deny", "reason": "banned"})
		return
	}
	// names are global but accounts are not: when several chars share the name,
	// prefer the session account's own one (store lowercases account names).
	if c.Account == "" || !strings.EqualFold(c.Account, sess.Account) {
		if own, err2 := s.Store.ListCharacters(sess.Account); err2 == nil {
			for _, oc := range own {
				if oc.Name == name {
					c = oc
					break
				}
			}
		}
	}
	// ownership check is case-insensitive: the store normalizes account names
	// (lowercase) while sess.Account keeps the wire casing.
	if c.Account != "" && !strings.EqualFold(c.Account, sess.Account) {
		s.sendLoginFail(sess, "select: not your char")
		entFact("entry_decision", sess, name, map[string]any{"decision": "deny", "reason": "not_your_char"})
		return
	}
	// D8 (m0v30 2026-12-20): the real client polls EMPTY 0xC3 selects
	// (10B, no payload) while world entry is underway; onSelectCharacter
	// falls back to sess.Selected so every poll replayed the full
	// loginReply(6)+world-entry burst (~40+/session, gate.log 23:15).
	// Each replay carries 0080 flag=6 which resets the client loading
	// state - bar hit ~100% at create+5s then bounced to ~25% and froze.
	// ORIG never sees an empty C3 and answers a real select with the 15B
	// 9c01/0x98 ack (origF fr688), never a burst replay. Guard: while this
	// session entry entity is live, a repeat select for the SAME char is
	// a poll - no replay.
	if tryDedupe && s.c3DedupeSuppress(sess, c.ID) {
		entFact("entry_poll_no_replay", sess, c.Name, map[string]any{"reason": "c3_dedupe"})
		return
	}
	if cur := s.sessionEntity(sess); cur != nil && cur.Name == c.Name {
		slog.Printf("selectCharacter: repeat select %q while entry entity live - poll, no replay (D8)", c.Name)
		entFact("entry_poll_no_replay", sess, c.Name, map[string]any{"reason": "entity_live_poll"})
		return
	}
	sess.Selected = c.Name
	sess.CharDBID = c.ID
	sess.AvatarDbid = c.AvatarDbid
	// T10 dual-run (ORIG origF): the player wire eid is a small per-server
	// sequence (account entity=1, first player=2), NOT the avatarIDAlloc
	// scan — monsters squat the low ids (2..408) in avatarIDsInUse and the
	// scan handed the player eid=409 vs ORIG's 2.
	s.mu.Lock()
	s.playerEidSeq++
	if s.playerEidSeq < 2 {
		s.playerEidSeq = 2
	}
	eid := s.playerEidSeq
	s.mu.Unlock()
	e := &aoiEntry{
		Key: worldKey(eid, c.SpaceID), Sess: sess, EID: eid, WireEID: eid,
		Name: c.Name, NameHex: gbkHexOf(c.Name),
		AppearanceHex: c.Appearance, PhysiqueHex: c.Physique,
		SpaceID: c.SpaceID, Pos: [3]float64{c.PosX, c.PosY, c.PosZ},
		Home:          [3]float64{c.PosX, c.PosY, c.PosZ},
		BirthplaceIdx: c.Birthplace, BirthBP: c.BirthBP,
		RoleLoaded: true, Cash: c.Cash, PP: c.PP, HP: c.HP, SP: c.SP,
		Level: c.Level, Exp: c.Exp, School: c.School,
		Inventory: c.Inventory, Equipment: c.Equipment, Skills: c.Skills,
		SkillData: c.SkillData, Shortcut: c.Shortcut, Friends: c.Friends,
		VehicleID: int32(c.VehicleID), AttribPoint: c.AttribPoint,
		AttribAdd: c.AttribAdd, AttribSpent: c.AttribSpent,
		StoneRebind: c.StoneRebind, StoneBackAt: c.StoneBackAt,
		Quests: c.Quests, QuestFlags: c.QuestFlags,
		QuestProgress: c.QuestProgress,
		EnteredAt:     time.Now(), Dead: c.Dead,
	}
	if e.HP <= 0 {
		e.HP = config.MaxHPForSchool(c.School, max1(c.Level, 1))
	}
	// T10 dual-run (ORIG origF): CCP vitals carry MaxSP too (lv1 school9:
	// mp=240). ORIG recomputes both from school+level at world entry.
	if e.SP <= 0 {
		e.SP = config.MaxSPForSchool(c.School, max1(c.Level, 1))
	}
	for _, sl := range c.Souls.List {
		e.Souls = append(e.Souls, protocol.SoulVal{
			Index: sl.Slot, Prototype: sl.Prototype, Power: sl.Power,
			MaxSsLv: sl.MaxSsLv, SsCost: sl.SsCost, TTL: sl.TTL,
		})
	}
	e.LoadInited = true
	// ORIG MaxLoadFinal = AttrBaseFinal[0]·20 (orig-attr-curve-evidence.md
	// §3): first arg is str, not (school, level).
	e.LoadMax = config.MaxLoadFinal(config.AttrBaseFinalSchool(c.Level, c.School, c.AttribAdd)[0], c.Level)
	e.LoadCur = e.LoadMax
	if len(e.Inventory) == 0 && len(e.Equipment) == 0 {
		// Starter template grounded on the VM original char (account 123 / T1
		// lv70, tw2106serverc data/tw2.db characters row): real item/skill IDs,
		// real equipment parts + durability. Persisted to the JSON columns.
		e.Inventory = []store.InvSlot{
			{Page: 0, Pos: 0, ID: 4995, Count: 1},
		}
		e.Equipment = []store.EquipSlot{
			{Part: 1, ID: 2197, Count: 1},
			{Part: 3, ID: 2198, Count: 1},
			{Part: 0, ID: 2196, Count: 1},
			{Part: 5, ID: 1089, Count: 1, Dur: 326, WearMilli: 100},
		}
		e.Skills = []int{202, 210, 215, 217, 214, 207, 206, 205, 204, 203, 201, 200, 211, 209, 208, 216, 213, 212}
		c.Inventory = e.Inventory
		c.Equipment = e.Equipment
		c.Skills = e.Skills
		if err := s.Store.SaveCharacterInventory(c); err != nil {
			slog.Printf("seed: inventory save failed: %v", err)
		}
		if err := s.Store.SaveCharacterEquipment(c); err != nil {
			slog.Printf("seed: equipment save failed: %v", err)
		}
		if err := s.Store.SaveCharacterSkills(c); err != nil {
			slog.Printf("seed: skills save failed: %v", err)
		}
	}
	e.Type = 4 // player wire type (golden #010 createBasePlayer type=4)
	if e.SpaceID == 0 && len(s.ownSpaces) > 0 {
		e.SpaceID = s.ownSpaces[0] // wire createRole leaves SpaceID 0; this map process owns ownSpaces[0]
	}
	if e.Pos == [3]float64{} {
		// G4: original drops new characters at the birthplace row selected by
		// client space number (looks--BirthplaceByClientSpaceNo @0x7eb4a0:
		// linear scan of the birthplace map, match ClientSpaceNo, return its
		// Pos). spaceSpawnPos (first NPC row) is the fallback when the space
		// has no birthplace row.
		if bp, ok := looks.BirthplaceByClientSpaceNo(int(e.SpaceID)); ok {
			e.Pos = bp.Pos
			if e.BirthplaceIdx == 0 {
				e.BirthplaceIdx = 1
			}
		} else if ap, ok := spaceSpawnPos(e.SpaceID); ok {
			e.Pos = ap
		}
	}
	s.worldSet(e.Key, e)
	s.gridAfterTeleportLocked(e)
	s.ensureNPCsSpawned(e.SpaceID)
	s.aoiEnter(e)
	// ORIG aoiEnter.func9 @0x977400 rides the inventory flush on the entry
	// path (bb burst +0.0s after up 08, lane ⑧); without it the entry
	// window lacks the props family and the client stops acking.
	s.flushInventoryPend(e)
	// OBS-L2 pilot-B: own entity registered (R-ENT-02/07 evidence). valid
	// flags positions the store handed us with zero boundary checking.
	entFact("entity_registered", sess, e.Name, map[string]any{
		"eid": eid, "space_id": e.SpaceID, "pos": e.Pos, "valid": entPosFinite(e.Pos),
	})
	sess.AvatarID = eid
	sess.InWorldAt = time.Now()
	obstrace.SetAttrs(span,
		attribute.Int("tx2.eid", eid),
		attribute.Int("tx2.space_id", int(e.SpaceID)))
	slog.Printf("select %q eid=%d space=%d", c.Name, eid, c.SpaceID)
	// bind2 (0x491533 crash, VM 76b31ae4): ORIG sends a 0x82 characterDetail
	// row on CREATE completion only (golden-1222 create: frames.json #1205 C2
	// -> #1218 row; NOT on a C3 select — orig_fresh_20261218.log:55-58,
	// golden-1222 sniff.log +361.338; the cold select keeps C3DetailRowSent
	// set so this branch stays on the create path). The client
	// LoginReplyHandler (0x48eb90)
	// stores the row first byte - entityID u32 LE, must be 1 - into the
	// bind record at [0x21]; on timeout it writes 2 (0x48c0f0) and bind
	// 0x490b90 skips the copy path, leaving [esi+0x1ddc] null so the first
	// own-avatar client method (0xa6 npc dialog) crashes at 0x491533.
	if sess.C3DetailRowSent {
		// H3: onSelectCharWrapped already sent this row BEFORE the immediate
		// 0005 RESET (cold C3 select path); do not duplicate it.
		sess.C3DetailRowSent = false
	} else {
		s.rawSend(sess, mercFrame(0x82, charlistDetailRowFinal(c, byte(c.Birthplace))))
	}
	// world entry bundle (pk-9aade2be): synthesize coherent frame set
	s.autoEnterAfterCreate(e)
	// quest-book entry push moved INTO autoEnterAfterCreate's paced schedule
	// (relogin-state-restore 2026-12-30): at end-of-select the f1/f2 landed
	// BEFORE the 0005 RESET + entry head (isolated probe1: f1 @#9, f2 @#10,
	// RESET @#11) and the client's journal state was wiped — completed-chain
	// quests re-offered (tw2cluster-20261230.log: T002 re-did 1301 at
	// 13:39:54 after its 13:39:24 relogin). ORIG pushes after portalTeleport
	// (AdoptMigratedSession :415 -> portalTeleport.func3.c:56-77), i.e.
	// post-entry; the empty-journal fix (400b1ac2) is preserved, only its
	// timing moved behind the RESET.
}

// autoEnterAfterCreate synthesizes the four world-entry frame classes the
// client expects (pk-9aade2be): 0x08 spaceData, pre-CCP self-enter
// (createBasePlayer 0x06 → 0x0C enterAoI → createCellPlayer 0x07 + tail 00,
// pk-354228ba), client attribute stream on the 0x40 channel (pk-ea5246f7),
// 0x09 spaceViewport 13B, then the 42B EW2CCP (pk-5567ee94).
// sessionEntity returns the live world-entry entity of this session, if any.
func (s *Server) sessionEntity(sess *session.Session) *aoiEntry {
	for _, o := range s.worldValues() {
		if o.Sess == sess {
			return o
		}
	}
	return nil
}

// replaySelfIdentityRewrite masks the entry doc's captured self-identity
// accounts (wire shape [00][op][len u16be][eid u32le][payload]; capture char
// 「顶顶顶顶地方」: d7 sex=02, d6 aspect 15×00, d3 captured name) with the live
// player's identity, re-pointing the account eid to the live wire eid (the
// second login's eid drift, obs F5). Fires for ops 0xd3/0xd6/0xd7 and the
// self-stat frames 0006/c1/e3/c3/c4/e5/e6/e4 (doc #2/#589-#595) whose
// account eid is the capture player's (2) and for 0007 (via
// replayCCPNameRewrite); every other replay account stays
// byte-verbatim — including cb/cc/cd: their live-value derivation is now
// ORIG-verified (DerivedStatsForAttr, pk-8fcefc1a), but the replay rewrite
// path doesn't rebuild them (fix-log-20261227-replay-ch0 未定清單 已了結
// formula 部分). Payload semantics = charlist card
// (entryAspect15B /
// PhysiqueWithSchoolHex byte0 forced to the live school / NameBytes GBK).
// replayCCPNameRewrite swaps the docHasHead replay's 0007 createCellPlayer
// captured name (顶顶顶顶地方) for the live player's (obs-30f87b4 sid=33712:
// the client model kept the capture char's name because the golden frame
// replays verbatim). mercFrame shape [00][07][len u16be][body]: body = 32B
// header + attr blob, then [namelen u8][name GBK][421B pickle tail]. Only
// the name slice moves (envelope len adjusted); the tail-width + capture-
// name gates keep every other 0007 shape byte-verbatim — except the tail's
// physique9 @17 (capture sex=02), spliced in place from the same live
// source as the d7 account so the two frames cannot disagree on sex
// (replay-ch0 2026-12-27). fix/replay-0007: the doc's 155B attr blob and
// tail numeric sections (load @32..33, str×13 @73..98, cur hp/sp @99..106)
// are the capture char's (lv1 school9 92/240) — the whole orig155 body is
// rebuilt from the live char with the synth path's builder
// (protocol.buildCCPOrig155); TestReplay0007BuilderParityForGoldenChar
// proves the golden-value build reproduces the doc byte-for-byte, so the
// aligned shape (32B header + 155B blob + namelen/name + 421B tail) is
// preserved and only the numeric fields follow the live char.
func replayCCPNameRewrite(doc []byte, e *aoiEntry) []byte {
	const nameAt = 191 // doc[191]=namelen u8, doc[192:]=name (asset frame #1311)
	const tailLen = 421
	if e == nil || len(doc) < nameAt+1+tailLen || doc[0] != 0x00 || doc[1] != 0x07 {
		return nil
	}
	if int(doc[2])<<8|int(doc[3]) != len(doc)-4 {
		return nil
	}
	nl := int(doc[nameAt])
	if nl <= 0 || nameAt+1+nl+tailLen != len(doc) {
		return nil
	}
	capName, _ := hex.DecodeString("b6a5b6a5b6a5b6a5b5d8b7bd")
	if !bytes.Equal(doc[nameAt+1:nameAt+1+nl], capName) {
		return nil
	}
	nb := protocol.NameBytes(e.NameHex, len(e.NameHex), e.Name, len(e.Name))
	if len(nb) == 0 || bytes.Equal(nb, capName) {
		return nil
	}
	// fix/replay-0007: rebuild the whole orig155 body from the live char via
	// the synth path's builder (protocol.buildCCPOrig155) — the golden-value
	// build reproduces the doc byte-for-byte (entry_ccp_blob_test.go parity
	// test), so the header space rides the doc while blob lv/vitals/str/
	// skills and tail load/str-run/cur-hp/sp/physique9 follow the live char.
	// relogin-state-restore (2026-12-30): the header POS rode the doc too
	// (capture birthplace 1576.75,1,-302), so a relogged char's 0007
	// createCellPlayer anchored it at spawn even though the D3 rewrite
	// re-points the own 0x33s to e.Pos — the client honors the 0007 header
	// (isolated probe1 frame #17 pos=doc while frame #19 0x33 pos=live;
	// tw2cluster-20261230.log chars back at 出生點 with walked DB pos).
	// ORIG createCellPlayer carries the cell's real pos and the synth path
	// already does ([6]float32{e.Pos...}, server_login.go ccpCh): x/y/z go
	// live; pitch/yaw/roll stay capture (cosmetic orientation).
	var pos [6]float32
	for i := range pos {
		pos[i] = math.Float32frombits(binary.LittleEndian.Uint32(doc[12+4*i:]))
	}
	for i := 0; i < 3; i++ {
		pos[i] = float32(e.Pos[i])
	}
	attrs := config.AttrBaseForLevelSchool(e.Level, e.School)
	ch := protocol.CCPChar{
		SpaceID:   binary.LittleEndian.Uint32(doc[4:8]),
		VehicleID: binary.LittleEndian.Uint32(doc[8:12]),
		Pos:       pos,
		Level:     uint32(e.Level),
		School:    e.School,
		HP:        uint32(e.HP),
		SP:        uint32(e.SP),
		Attrs: [8]uint32{uint32(attrs[0]), uint32(attrs[1]), uint32(attrs[2]),
			uint32(attrs[3]), uint32(attrs[4]), uint32(attrs[5]),
			uint32(e.LoadCur), uint32(e.LoadMax)},
		Name:      string(nb),
		Physique9: livePhysique9(e),
		TailProg:  tailProgWithExp(e.Exp),
	}
	body := protocol.BuildCellPlayerFrame(protocol.CCPOrig155, ch)
	out := make([]byte, 4+len(body))
	out[0], out[1] = 0x00, 0x07
	out[2] = byte((len(out) - 4) >> 8)
	out[3] = byte(len(out) - 4)
	copy(out[4:], body)
	return out
}

// livePhysique9 is the single physique source shared by the d7 account and
// the 0007 tail physique9 (stored PhysiqueHex, byte0 forced to the live
// school; empty storage falls back to the D15 go.exe default 9B).
func livePhysique9(e *aoiEntry) [9]byte {
	phys := [9]byte{9, 1, 0, 0, 0, 0x00, 0x00, 0x80, 0x3f}
	if b, err := hexBytes(strings.TrimSpace(e.PhysiqueHex)); err == nil && len(b) > 0 {
		copy(phys[:min(9, len(b))], b)
	}
	phys[0] = byte(e.School)
	return phys
}

// tailProgWithExp builds the 0007 tail @107..137 31B progress blob with the
// cumulative exp patched in (lane #37 tailprog-exp-fix, pk-90e244f5 #35):
// @109..112 = LE32 cumulative exp (ORIG 3/3 capture exact-hit formula — raw
// cumulative value, no ToLocal transform; u32 covers lv100 threshold
// 4,220,611,491 < 2^32). @107..108/@113..120 stay 0 (semantics UNKNOWN per
// #35 — extract has no full tail builder, status=partial). @121..124 and
// @134..137 = u32 2, the builder's zero-TailProg fallback constants
// (lv1/lv70 MATCH). exp=0 reproduces the fallback shape byte-for-byte, so
// exp-less fixtures keep golden parity.
func tailProgWithExp(exp int) [31]byte {
	var tp [31]byte
	binary.LittleEndian.PutUint32(tp[2:6], uint32(exp)) // @109..112
	binary.LittleEndian.PutUint32(tp[14:18], 2)         // @121..124
	binary.LittleEndian.PutUint32(tp[27:31], 2)         // @134..137
	return tp
}

// spaceMapPaths — 0008 spaceData map path per live spaceID. Only space 1 is
// known (ORIG capture "universes/eg/jn"); an unmapped live space keeps the
// doc's captured path (replay0008LiveEnvRewrite warns) rather than a guess.
var spaceMapPaths = map[uint32]string{1: "universes/eg/jn"}

// buildSpaceDataBody builds the 0008 spaceData body (93B, golden #011 shape):
// [spaceID u32][u32 0][u32 0][u32 1] + 3×([u32 0x3f80][16B zeros]) +
// [u16 0x3f80] + path. Shared by the synth entry burst and the docHasHead
// replay rewrite (fix/replay-0008) so both paths stay byte-identical.
func buildSpaceDataBody(spaceID uint32, path string) []byte {
	body := make([]byte, 0, 93)
	body = append(body, u32le(spaceID)...)
	body = append(body, u32le(0)...)
	body = append(body, u32le(0)...)
	body = append(body, u32le(1)...)
	for k := 0; k < 3; k++ {
		body = append(body, u32le(0x3f80)...)
		body = append(body, make([]byte, 16)...)
	}
	body = append(body, u16le(0x3f80)...)
	body = append(body, []byte(path)...)
	return body
}

// buildTodBody builds the 0008 Tod body (22B, golden #012 shape):
// [spaceID][flags=0][x=0][y=0][z=0 u16][f32 worldTime][f32 8.0].
func buildTodBody(spaceID uint32, worldTime float64) []byte {
	body := make([]byte, 0, 22)
	body = append(body, u32le(spaceID)...)
	body = append(body, u32le(0)...)
	body = append(body, u16le(0)...)
	body = append(body, u16le(0)...)
	body = append(body, u16le(0)...)
	body = append(body, f32le(float32(worldTime))...)
	body = append(body, 0x00, 0x00, 0x00, 0x41) // f32 8.0 per golden
	return body
}

// replay0008LiveEnvRewrite rebuilds the docHasHead replay's ch=0 0008
// spaceData (93B) and Tod (22B) frames from the live session (fix/replay-0008):
// the doc carries the capture's spaceID=1 and a frozen worldTime=22236.39,
// which glued the client to the golden environment. Rebuilds reuse the synth
// builders (spaceID = live e.SpaceID, Tod worldTime = s.worldTimeSeconds());
// with live space 1 both bodies stay byte-identical to the doc except the Tod
// worldTime. Only the capture's space-1 frames are rewritten — a live space
// outside spaceMapPaths keeps the doc's map path with a warning.
func replay0008LiveEnvRewrite(doc []byte, e *aoiEntry, s *Server) []byte {
	if e == nil || s == nil || len(doc) < 8 || doc[0] != 0x00 || doc[1] != 0x08 {
		return nil
	}
	if n := int(doc[2])<<8 | int(doc[3]); len(doc) != 4+n {
		return nil
	}
	if binary.LittleEndian.Uint32(doc[4:8]) != 1 { // only golden capture space frames
		return nil
	}
	switch len(doc) - 4 {
	case 93: // spaceData: live spaceID; unmapped spaces keep the doc map path
		path, ok := spaceMapPaths[e.SpaceID]
		if !ok {
			path = string(doc[82:97])
			if s.Log != nil {
				s.Log.Infof("replay0008: WARN live spaceID=%d not in spaceMapPaths — keeping doc map path %q", e.SpaceID, path)
			}
		}
		return mercFrame(0x08, buildSpaceDataBody(e.SpaceID, path))
	case 22: // Tod: live spaceID + live world clock (same source as the synth path)
		return mercFrame(0x08, buildTodBody(e.SpaceID, s.worldTimeSeconds()))
	}
	return nil
}

func replaySelfIdentityRewrite(doc []byte, e *aoiEntry) []byte {
	if e == nil || len(doc) < 8 || doc[0] != 0x00 {
		return nil
	}
	if doc[1] == 0x07 { // mercFrame shape (no eid): the capture player's CCP
		return replayCCPNameRewrite(doc, e)
	}
	switch doc[1] {
	case 0xd3, 0xd6, 0xd7, 0x06, 0xc1, 0xe3, 0xc3, 0xc4, 0xe5, 0xe6, 0xe4:
	default:
		return nil
	}
	n := int(doc[2])<<8 | int(doc[3])
	if len(doc) != 4+n || n < 4 ||
		binary.LittleEndian.Uint32(doc[4:8]) != 2 { // 2 = capture player eid (doc #586-#588)
		return nil
	}
	var payload []byte
	switch doc[1] {
	case 0xd6:
		a := entryAspect15B(e.AppearanceHex, e.Equipment)
		payload = a[:]
	case 0xd7:
		phys := livePhysique9(e)
		payload = phys[:]
	case 0xd3:
		nb := protocol.NameBytes(e.NameHex, len(e.NameHex), e.Name, len(e.Name))
		payload = append([]byte{byte(len(nb))}, nb...)
	default:
		// goldenPayload gates the frame shape: an unexpected length returns
		// nil and the frame replays byte-verbatim.
		if payload = replaySelfStatsPayload(doc[1], doc[8:], e); payload == nil {
			return nil
		}
	}
	out := make([]byte, 0, 8+len(payload))
	out = append(out, 0x00, doc[1], byte((len(payload)+4)>>8), byte(len(payload)+4))
	out = append(out, u32le(uint32(e.WireEID))...)
	return append(out, payload...)
}

// replaySelfStatsPayload rebuilds the capture player's stat frames (doc
// #2/#589-#595: 0006/c1/e3/c3/c4/e5/e6/e4) with this session's live values;
// payload formulas mirror the sendOrigWorldAttrPush attrBlock builders
// (mhp=MaxHPForSchool, e4=BaseAttributeBuf+加点 per the ORIG 13-slot vector,
// hp/sp=store fields) — the only ops whose live derivation reproduces the
// ORIG golden bytes at lv1 (mhp=92 msp=240 base 6×13). cb/cc/cd derivation
// is now ORIG-verified (DerivedStatsForAttr, pk-8fcefc1a), but the replay
// rewrite path doesn't rebuild them, so those frames stay byte-verbatim.
func replaySelfStatsPayload(op byte, golden []byte, e *aoiEntry) []byte {
	lv := e.Level
	if lv < 1 {
		lv = 1
	}
	switch op {
	case 0x06: // createBasePlayer [eid u32le][type u16le]; type stays golden
		if len(golden) != 2 {
			return nil
		}
		return golden
	case 0xc1, 0xe3: // lv u8 / isAlive u8
		if len(golden) != 1 {
			return nil
		}
		if op == 0xc1 {
			return []byte{byte(lv)}
		}
		if e.Dead {
			return []byte{0}
		}
		return []byte{1}
	case 0xc3, 0xc4, 0xe5, 0xe6: // u32 mhp / msp / hp / sp
		if len(golden) != 4 {
			return nil
		}
		var v uint32
		switch op {
		case 0xc3:
			v = uint32(config.MaxHPForSchool(e.School, lv))
		case 0xc4:
			v = uint32(config.MaxSPForSchool(e.School, lv))
		case 0xe5:
			v = uint32(e.HP)
		case 0xe6:
			v = uint32(e.SP)
		}
		return u32le(v)
	case 0xe4: // 13×u16 ORIG vector, slots 0-5 + unspent 加点
		if len(golden) != 26 {
			return nil
		}
		out := make([]byte, 0, 26)
		for _, v := range config.AttributeSlots13(config.AttrBaseForLevelSchool(lv, e.School), e.AttribAdd) {
			out = append(out, u16le(uint16(v))...)
		}
		return out
	}
	return nil
}

func (s *Server) autoEnterAfterCreate(e *aoiEntry) {
	if e == nil || e.Sess == nil {
		return
	}
	sess := e.Sess
	// task5-D: ORIGINAL mercury world-entry burst (golden #009-#014 order):
	//   0080 loginStatus flag=2 | 0006 createBasePlayer | 0008 spaceData 93B
	//   | 0008 Tod 22B | 0007 CCP | 0080 loginStatus flag=6 | 9c01 AoI.
	// No b801 frames, no 0x09 spaceViewport, no 0x0E EW2CCP, no 0x34
	// forcedPosition in the original default flow (VM cluster.ini env knobs
	// off — recorded as env-dependent, not wire divergence).

	// task5-D golden select-burst order (#010-#014):
	//   0006 createBasePlayer | 0008 spaceData | 0008 Tod | 0007 CCP |
	//   0080 loginStatus flag=6. (0080 flag=2 rode the auth burst.)

	// D11 (2026-12-21, CF gate entry-timing-cs-replies count=0): ORIG live
	// probe (probe_d11.py vs tw2106serverc, 223-entity storm, 51s capture)
	// shows the world-entry frames are PACED, not burst. Offsets from the
	// create-ack: 0005-equivalent RESET +1.17s (Go: 0005 rides the charlist
	// phase; autoEnter starts at the create-ack) | 0006+0008(93B) +1.38s |
	// 0008 Tod +2.51s | 0007 CCP +2.72s | 0080 flag6 +2.74s | 0x33 own
	// +2.74s | 0xed +2.89s | 223 (0x0c+0x0a) pairs +3.12..4.6s | one
	// interleaved 0x33 mover sweep +3.3..6.5s then SILENCE | e5/e6 pairs
	// every 5s from +6.5s | 9801 every 5s from +1.1s | d9/da/c9 once
	// +19.0s | e7 once +31.5s. ORIG sends NO 0009/000d (live probe AND the
	// real-client shop capture both lack them; the D7/D8 client-handler
	// leads were zword-derived extrapolation) and NO t+10/t+20s attr
	// repeats. The old single-shot burst fired 0006..storm inside 0.15s and
	// ticked 0x33 at 10Hz for 60s (2509 ticks vs ORIG 206) — m0v35/36 hold.
	// All frames are PREBUILT here (keeps the B801ChanCtr order identical
	// to D10) and sent by one paced goroutine below.
	entryAt := time.Now()
	type pacedStep struct {
		at time.Duration
		fn func()
	}
	var steps []pacedStep
	var bundleFrames []string // pilot-B: labels of synth frames, for the entry_bundle_sent fact
	emit := func(atMs int, fs ...[]byte) {
		steps = append(steps, pacedStep{time.Duration(atMs) * time.Millisecond,
			func() {
				for _, f := range fs {
					s.rawSend(sess, f)
				}
			}})
	}
	emitFn := func(atMs int, fn func()) {
		steps = append(steps, pacedStep{time.Duration(atMs) * time.Millisecond, fn})
	}

	// 0006 createBasePlayer FIRST (golden #010): [00][06][BE16 0006]
	// [eid u32 LE][u16 LE type=4]. Golden type=4 for the player entity
	// (account entity #003 used type=2). D11 pace: ORIG +1.38s.
	baseBody := append(u32le(uint32(e.WireEID)), u16le(4)...)
	// B9 (audit/b9-2122, re/b9-out/report.md §4): the D11 +1.17s 0005 is
	// anchored at the CREATE-ACK (comment 3501-3503) and belongs to the
	// create-first-entry path only. A cold C3 select already fired the
	// immediate 0005 RESET in onSelectCharWrapped (ORIG parity: 0005 only
	// on C3 select, comment 1618-1619); replaying it here produced the
	// double-0005 divergence (gate.log 57430 vs 57624). Judgment-path fix
	// only: cold entries skip this paced duplicate, create keeps D11.
	// golden-1222 audit (2026-12-22): release pacing re-anchor. Golden real
	// client (frames.json phase1, C3 @t=361.34): 0005 +0.19s, 0006/0008
	// +0.40s, 0007/0080 flag6 +0.414s — the whole bundle ends +0.41s after
	// the select. The pre-audit code appended the +1170ms log step FIRST in
	// the unsorted steps list, so the sequential release goroutine slept
	// until +1.17s before sending 0006..flag6 — measured 放行 +1.21s
	// (gate.log :60120, C3 @18:46:30.392 → flag6 @31.599), which re-triggers
	// the client's dup-C3 retry pump. Two fixes: (a) steps are stable-sorted
	// by .at before release; (b) the create-path 0005 stays at +1170ms and
	// the bundle rides resetAt+golden gaps (208/222ms after the RESET),
	// preserving ORIG 0005→0006 order on BOTH paths (golden gaps frames.json
	// 361.532→361.740→361.754).
	resetAt := 938 // golden-1222 frames.json: C2 create @360.522 -> 0005 RESET @361.532 = +1010ms (byte-parity 2026-12-24; the old +1170 was the D11 synthetic-probe epoch)
	if sess.ColdEntryResetSent {
		sess.ColdEntryResetSent = false
		resetAt = 0 // cold C3 select: immediate RESET already sent at select (B9)
		s.Log.Infof("B9: cold C3 select — skipping paced 0005 duplicate (immediate RESET already sent at select)")
	} else {
		bundleFrames = append(bundleFrames, "0005_reset")
		emit(resetAt, protocol.BuildClientInterfaceFixed(0x05, []byte{0}, 1, 1, 0, 0)) // 0005 RESET, golden-1222 crel 947 = goroutine-rel resetAt (frames.json C2+1010)
	}

	// replayOnly head short-circuit: when the entryReplay doc already
	// carries the entry bundle head (its bare 0080 flag=6 marks a head9-era
	// asset), the synthesized head below would double-send
	// 0006/0008×2/0007/0080 flag=6/33/ed on the same slots — a second
	// flag=6 re-triggers the client loading reset and ORIG sends the
	// bundle once (入場只 1 次). Headless docs (old assets) keep the synth.
	docHasHead := false
	for _, rf := range entryReplayFrames() {
		if rf.Ch == 0 && strings.HasPrefix(rf.D, "00800006") {
			docHasHead = true
			break
		}
	}

	emitFn(resetAt+208, func() {
		s.Log.Infof("★ 世界入口包序列（go.exe 對齊）：resetEntities(0005) → 200ms 觀察窗口 → createBasePlayer(0006) / spaceData(0008) / createCellPlayer(0007+屬性流) / loginReply(0080 放行)；AOI [ENTER] 交由九宮格下一拍按幾何推送")
	})
	if !docHasHead {
		bundleFrames = append(bundleFrames, "0006")
		emit(resetAt+208, mercFrame(0x06, baseBody))
	}

	// 0008 spaceData 93B (golden #011): [spaceID u32][flags u32=0]
	// [w u16=0][h u16=0][tod u16=1][entries 16×u32: f32 1.0 at idx 0,4,8,12]
	// [path "universes/eg/jn" raw]. The go-re frame used flags=1, w=h=512,
	// tod=8, zero entries and path /jl — all wrong vs golden.
	entries := [16]uint32{}
	entries[0] = 0x3f800000 // f32 1.0 bits, golden #011
	entries[4] = 0x3f800000
	entries[8] = 0x3f800000
	entries[12] = 0x3f800000
	// task5-D golden #011 spaceData body (93B) byte-exact:
	// [spaceID u32][u32 0][u32 0][u32 1]
	// then 3x ([u32 0x00003f80][16B zeros]) then [u16 0x3f80]
	// then path "universes/eg/jn" raw (15B). 16+60+2+15 = 93.
	sdBody := buildSpaceDataBody(e.SpaceID, "universes/eg/jn")

	// 0008 Tod 22B (golden #012): [spaceID][flags=0][x=0][y=0][z=0 u16]
	// [f32 worldTime][f32 8.0]. Golden f32a=28401.119 (world clock ms era),
	// f32b=8.0. Go-re sent zeros; use the same shape with clock-derived tod.
	todBody := buildTodBody(e.SpaceID, s.worldTimeSeconds())

	// golden-1222 frames.json @361.740 walk order: 0008-Tod (24B) precedes
	// 0008-spaceData (95B) inside the same bundle — swap done 2026-12-24.
	if !docHasHead {
		bundleFrames = append(bundleFrames, "0008", "0008_tod")
		emit(resetAt+208, mercFrame(0x08, sdBody))  // golden-1222 raw order idx1305-1309: 0006→0008-spaceData(95B)→0008-Tod(24B), all @C2+1218
		emit(resetAt+208, mercFrame(0x08, todBody)) // 0008-Tod same-ms AFTER spaceData (raw capture order; sniffer intra-ms jitter caused the earlier reverse walk)
	}

	// 0007 createCellPlayer — G1 3-format (TW2_CCP_MODE env, default
	// plain32 = dial2 client-verified shape per claim gui-enters-world-
	// 20261122). plain32: 32B [spaceID][vehicleID=0][6×f32], no attr.
	// orig155: golden #013 byte-parity (155B compact attr + name + 421B
	// pickle tail). zword739: 78-row attr stream + golden tail constants.
	// Task G: ORIG attr base is school-aware (config.AttrBaseForLevelSchool
	// == tw2106serverc config.AttrBaseForLevel @0x51eb20 + g_c58640 school
	// map). The old AttributeBufForLevel(level) had no school concept.
	ccpAttrs := config.AttrBaseForLevelSchool(e.Level, e.School)
	var phys9 [9]byte
	if b, err := hex.DecodeString(e.PhysiqueHex); err == nil && len(b) >= 9 {
		copy(phys9[:], b[:9])
	}
	ccpCh := protocol.CCPChar{
		SpaceID:   e.SpaceID,
		VehicleID: 0, // field2 = vehicleID; MUST be 0 for foot chars
		Pos:       [6]float32{float32(e.Pos[0]), float32(e.Pos[1]), float32(e.Pos[2]), 0, 0, 0},
		Level:     uint32(e.Level),
		School:    e.School,
		HP:        uint32(e.HP),
		SP:        uint32(e.SP),
		Attrs: [8]uint32{uint32(ccpAttrs[0]), uint32(ccpAttrs[1]), uint32(ccpAttrs[2]),
			uint32(ccpAttrs[3]), uint32(ccpAttrs[4]), uint32(ccpAttrs[5]),
			uint32(e.LoadCur), uint32(e.LoadMax)},
		Physique9: phys9,
		Name:      e.Name,
		TailProg:  tailProgWithExp(e.Exp),
	}
	ccpMode := protocol.CCPModeFromEnv(os.Getenv)
	cellBody := protocol.BuildCellPlayerFrame(ccpMode, ccpCh)
	s.Log.Infof("CCP 0007 mode=%d bodyLen=%d field2=%d", ccpMode, len(cellBody),
		binary.LittleEndian.Uint32(cellBody[4:8]))
	if !docHasHead {
		bundleFrames = append(bundleFrames, "0007")
		emit(resetAt+222, mercFrame(0x07, cellBody)) // golden-1222: 0005→0007 gap 222ms (frames.json 361.532→361.754)
	}

	// 0080 loginStatus flag=6 (golden #014). golden-1222 real client:
	// bundle-end +222ms after 0005 (frames.json 361.754) → 放行 +0.41s
	// after C3 — kills the dup-C3 retry pump (deviation #1).
	if !docHasHead {
		bundleFrames = append(bundleFrames, "0080_flag6")
		emit(resetAt+222, mercLoginStatus(1, 6)) // SINGLE flag6, golden bundle-end +222ms
	}

	// D11 REMOVED 0009 spaceViewport + 0x0D enterAoIThruViewport (D7/D8).
	// ORIG ground truth: neither frame appears in the 51s live probe nor
	// in the real-client shop world-entry capture (both sessions full
	// create->select->world entry) — rule: no S>C frame ORIG does not
	// send. The D7/D8 need-hypotheses (client handler 0x48dbe0 viewport
	// key, pk-9aade2be/pk-f75c33e5) were zword/dial-derived extrapolation;
	// the ORIG client demonstrably enters its 3D scene without them, so
	// the viewport binding must complete through another ORIG-sent frame.

	// 9c01 AoI channel storm — ORIG origF ground truth (Task E, 2026-12-17):
	// after CCP 0007 + 0080 flag=6 the original streams, on the session
	// channel (seq = 0-based channel frame index; 3x 9801 auth + 1x 9c01
	// create-ack precede the storm, so the player 0x33 carries seq=4):
	//   fr022 9c01/0x33 player detailedPosition (eid=2, heading 0)
	//   fr023 9c01/0xed player shapeshift (static body)
	//   then per visible NPC, batched: 0x0c attr rows then 0x0a avatarUpdates
	//   (families: 0x11 monster u6=0x61 run A16; 0x20/0x21 NPC u6=0x77/0x7a
	//   runs B8/C; 0x30/0x40 special u6=0x13/0x2a), and a later 0x33 pass
	//   for movers (monsters + 0x21 NPCs).
	chKey := sess.ChannelKey
	if chKey == 0 {
		chKey = sess.BaseSessionKey
	}
	nextSeq := func() uint32 {
		v := sess.B801ChanCtr
		sess.B801ChanCtr++
		return v
	}
	// Player self frames (origF fr022-023). D11 pace: ORIG +2.74s / +2.89s.
	// replayOnly: the doc replays its own 9c 33/ed (@1161/@1311); building
	// these would double-send them AND burn 2 channel seq slots ahead of
	// the doc replay.
	if !docHasHead {
		// D3 (2026-12-28, golden census): the own-avatar 0x33 is ORIG's
		// entry position anchor (golden frames.json: own 33 x20, ZERO 0x34
		// forcedPosition in the whole session). With a head doc the replay
		// delivers it — see the ch=1 rewrite below.
		selfPos := protocol.BuildChanDetailedPosition(chKey, uint32(e.WireEID), nextSeq(),
			[3]float32{float32(e.Pos[0]), float32(e.Pos[1]), float32(e.Pos[2])},
			[3]float32{0, 0, 0}, sess.B8EchoTail)
		selfEd := protocol.BuildChanShapeshift(chKey, nextSeq(), sess.B8EchoTail) // 0xed consumes a channel slot; seq = its own channel index (origF fr023 seq=5)
		// golden-1222 audit (2026-12-22): first 3302 @C2-rel 1233, 0xed
		// @1383 — createOK-rel 1170/1320; atMs epoch = createOK-rel − 9.
		emit(1161, selfPos)
		emit(1311, selfEd)
		bundleFrames = append(bundleFrames, "9c33", "9ed")
	}

	// Visible NPCs + spawned monsters: same space, within AoI radius, no
	// session. entity-visibility-aoi (2026-12-30): replayOnly entries storm
	// monsters only — the golden doc replays the captured NPC set and the
	// ledger allocates different weids than the capture, so storming the
	// StormIn NPC rows again would double every town NPC on screen. Legacy
	// (no doc) keeps the full NPC storm.
	replayOnly := entryReplayFrames() != nil
	var npcs []stormNPC
	for _, o := range s.worldValues() {
		if o == e || o.Sess != nil || o.SpaceID != e.SpaceID {
			continue
		}
		mon := s.monsterGet(int32(o.EID))
		if mon == nil {
			if replayOnly {
				continue // doc replays the captured NPC population
			}
			if !o.StormIn {
				continue // D10: duplicate/derived ledger rows (dialog/boat clones) never in ORIG storm
			}
		} else if dist2(e.Pos, o.Pos) > s.aoiR2 {
			// D10 kept for far mobs: combat GM mobs (all ≥800m out) reach
			// the client via the move/enter AoI path; storming them
			// re-created the m0v24-26 loader freeze (372+65 rows ≈ 488,
			// near-full stall). entity-visibility-aoi: in-AoI spawned
			// monsters DO ride the storm now — the blanket monster skip
			// left them with only bare 0x06 createEntity frames
			// (dispatch/d1ReentryReconcile), which the client never renders
			// (ORIG first-entry visibility is ONLY the 9c01 0x0c/0x0a
			// pairs, pk-cca99fa1; spawnedTick push is dead — no production
			// seen-book binder).
			continue
		}
		// D10: fam/u6 come from the ORIG capture when the row carries one;
		// unenriched NPC rows keep the legacy fam 0x21 / u6 0x7a form;
		// monsters are ORIG fam 0x11 u6=0x61 run A16.
		fam, u6 := uint32(0x21), uint16(0x7a)
		if mon != nil {
			fam, u6 = uint32(0x11), uint16(0x61)
		} else if o.StormFam != 0 {
			fam, u6 = o.StormFam, o.StormU6
		}
		npcs = append(npcs, stormNPC{o: o, fam: fam, u6: u6, d2: dist2(e.Pos, o.Pos)})
	}
	// entity-visibility-aoi: the doc already carries the captured storm —
	// skip those weids so replayOnly never double-sends a pair.
	if docEids := docStormEids(entryReplayFrames()); len(docEids) > 0 {
		kept := npcs[:0]
		for _, np := range npcs {
			if !docEids[uint32(np.o.WireEID)|np.fam<<16] {
				kept = append(kept, np)
			}
		}
		npcs = kept
	}
	npcs = capStormMonsters(npcs)
	// Deterministic order: family (monsters 0x21/0x20/0x11 priority like
	// ORIG's batch mix), then wire eid.
	sort.Slice(npcs, func(i, j int) bool {
		if npcs[i].fam != npcs[j].fam {
			return npcs[i].fam > npcs[j].fam
		}
		return npcs[i].o.WireEID < npcs[j].o.WireEID
	})

	// golden-1222 audit (2026-12-22): ORIG 0x0A frames are variable-length
	// (frames.json phase1 storm lens 48/50/51/53/55/57/59/61/62/63/64/65/67)
	// — the run blobs carry the real GBK name with its true length, never a
	// fixed-width pattern pad. The pre-audit fallback zero-filled to the
	// cap (byte(0xd3+i)), which collapsed every StormRuns-miss row to the
	// uniform 61B shape (gate.log :60120: 142 frames all 61B) — deviation
	// #3 length half. Emit only the real bytes (capped at the ORIG fallback
	// width, never invented).
	stormBlob := func(o *aoiEntry, n int) []byte {
		src := []byte(o.Name)
		if b, err := hexBytes(o.AppearanceHex); err == nil && len(b) > 0 {
			src = b
		}
		if len(src) > n {
			src = src[:n]
		}
		return src
	}

	// 0x0c attr rows + 0x0a avatarUpdates, batched 4 entities at a time
	// (ORIG batches 2-4; 0x0c block then 0x0a block per batch).
	// D11: prebuild; the paced goroutine streams each (attr, avatar) pair
	// +3.12s..+4.6s (ORIG live: 223 pairs over 1.48s, ~6.6ms/pair).
	// golden-1222 entry-segment verbatim replay (byte parity round 2,
	// 2026-12-24): space1.json enrichment cannot reproduce ORIG's eid
	// allocation sequence, alias numbering, spawn order or the float-exact
	// statics positions, so the whole deterministic segment (C2-rel
	// (1390,3863] = createOK-rel (1327,3800]) replays the ORIG capture
	// frame-for-frame from data/statics/golden1222-entry.json (ORIG binary
	// ground truth, capture/golden-session-1222/analysis/frames.json).
	// atMs = golden createOK-rel − 9. ch=1 bodies are rebuilt with this
	// session's key/seq/echo (envelope-normalized bytes preserved); ch=0
	// bare reliable-layer frames replay the ORIG datagram verbatim.
	b8echo := sess.B8EchoTail
	for _, rf := range entryReplayFrames() {
		data, derr := hexDecodeString(rf.D)
		if derr != nil {
			continue
		}
		if rf.Ch == 1 {
			// D3 FIX 2026-12-28: the head doc's player 0x33 detailedPosition
			// is ORIG's entry position anchor (golden frames.json census:
			// own 33 x20, zero 0x34). Replayed verbatim it carried the
			// capture eid=2 + capture birthplace pos, so a relogged char
			// (obs-07fb8da-r2 selects eid=3/eid=4) got no anchor for its own
			// avatar and the client respawned at the jn birthplace default
			// while e.Pos held the walked position. Re-point eid+pos to the
			// live entry, same rule as the [00] self frames; mover 33s
			// (fam-prefixed eids) replay verbatim.
			if len(data) >= 17 && data[0] == 0x33 &&
				binary.LittleEndian.Uint32(data[1:5]) == 2 {
				data = append([]byte(nil), data...)
				binary.LittleEndian.PutUint32(data[1:5], uint32(e.WireEID))
				for i := 0; i < 3; i++ {
					binary.LittleEndian.PutUint32(data[5+4*i:9+4*i],
						math.Float32bits(float32(e.Pos[i])))
				}
			}
			b := []byte{0x9c, 0x01}
			b = append(b, u32le(chKey)...)
			b = append(b, data...)
			b = append(b, u32le(nextSeq())...)
			b = append(b, b8echo[:]...)
			b = append(b, 0x01)
			emit(rf.At, b)
		} else {
			// aspect-live (2026-12-26, obs-v3.2 §5 方案 A): the doc's captured
			// self-identity accounts replay as the LIVE player's identity
			// (hardcoded zeros/sex=2/capture name switched the client model);
			// every other account stays byte-verbatim.
			if m := replaySelfIdentityRewrite(data, e); m != nil {
				data = m
			}
			// fix/replay-0008: the doc's 0008 spaceData/Tod carry the capture's
			// spaceID=1 + frozen worldTime — rebuild from the live session.
			if m := replay0008LiveEnvRewrite(data, e, s); m != nil {
				data = m
			}
			emitFn(rf.At, func() { s.rawSend(sess, data) })
		}
	}
	// entity-visibility-aoi (2026-12-30): the synthesized storm now runs in
	// BOTH modes. replayOnly: the doc replays the captured 223-entity set
	// (deduped above) while live in-AoI monsters stream at +3.80s — after
	// the doc's last storm pair (≤+3.791s) so doc bytes stay ahead on the
	// wire. Legacy (no doc): unchanged +0.645s..+2.156s audit schedule.
	stormAt, moverAt := 645, 1448
	if entryReplayFrames() != nil {
		stormAt, moverAt = 3800, 4300
	}
	{
		var attrFrames, avFrames [][]byte
		specialCtr := 0
		for b := 0; b < len(npcs); b += 4 {
			end := b + 4
			if end > len(npcs) {
				end = len(npcs)
			}
			batch := npcs[b:end]
			for _, np := range batch {
				o := np.o
				weid := uint32(o.WireEID) | np.fam<<16
				aByte := byte(0)
				if np.fam == 0x20 || np.fam == 0x30 || np.fam == 0x40 {
					aByte = byte(0x0a + specialCtr)
					specialCtr++
				}
				attrFrames = append(attrFrames, protocol.BuildChanAttrRow(chKey, weid, aByte, nextSeq(), sess.B8EchoTail))
			}
			for _, np := range batch {
				o := np.o
				weid := uint32(o.WireEID) | np.fam<<16
				// ORIG parity (live capture world-entry-orig-vs-go-20261222: ORIG
				// 156/156 0x0A frames carry u20 hi16 = 0x0200 constant, tail-blob
				// second group always [02][00]). The weid%0x1c0 formula was a Go
				// invention; nonzero index bytes make the client look up an empty
				// table -> assert write-NULL C0000005 @0x7F1558 (pk-b04ea584,
				// pk-2c48f861). StormU20 stays as the per-entity override.
				variant := uint32(0x0200) << 16
				if o.StormU20 != 0 {
					variant = o.StormU20
				}
				var runs []byte
				switch np.fam {
				case 0x11:
					m := s.monsterGet(int32(o.EID))
					rid := uint16(o.WireEID)
					if m != nil && m.MonsterNo > 0 {
						rid = uint16(m.MonsterNo)
					}
					if o.StormRid != 0 {
						// D10: ORIG monster-table rid (汤贵 601, 河神碑 608, ...).
						rid = o.StormRid
					}
					runs = protocol.ChanAvRunA(rid, stormBlob(o, 4))
				case 0x20:
					runs = protocol.ChanAvRunB(stormBlob(o, 6))
				case 0x30:
					runs = protocol.ChanAvRunA(uint16(o.WireEID), stormBlob(o, 4))
				case 0x40:
					// ORIG fr28 fam 0x40 = shape B [06][blob6][01][00] (aoi_storm.go
					// header: shape B is for families 0x20/0x40). Go used shape A here.
					runs = protocol.ChanAvRunB(stormBlob(o, 6))
				default: // 0x21 NPC: shape C [N1][bl roleName][01][N2][bl petName][02][X][00]
					// ORIG tag2 u16 = npcdata spawn-table typeNo (golden map-1
					// 0x7a frames 90/90 match, e.g. 庄秋娘@流云渡 typeNo=3); statics
					// StormRuns replays it verbatim. Fallback X=0 = the ORIG
					// monster-storm value (156/156 [02][00], pk-2c48f861) — never
					// invent nonzero bytes (pk-b04ea584 client 0x4c1e10).
					look := stormBlob(o, 6)
					phys := stormBlob(o, 8)
					// audit #3: variable-length blobs — lengths follow the real bytes
					runs = protocol.ChanAvRunC(len(look), look, len(phys), phys, 0)
				}
				if len(o.StormRuns) > 0 {
					// D10: ORIG 0x0a run region replayed verbatim — real GBK
					// name/title/look blobs (replaces stormBlob d3 padding).
					runs = o.StormRuns
				}
				avFrames = append(avFrames, protocol.BuildChanAvatarUpdate(chKey, weid, np.u6,
					[3]float32{float32(o.Pos[0]), float32(o.Pos[1]), float32(o.Pos[2])},
					variant, runs, nextSeq(), sess.B8EchoTail))
			}
		}
		// golden-1222 audit (2026-12-22): ORIG storm = 223 pairs over
		// +0.645s..+2.156s after C3 (frames.json first 0x0A 361.985, last
		// 363.496) — the pre-audit +3120ms(+1480ms) schedule streamed the same
		// pairs ~2.5s late (measured Go storm 3.129..4.597, gate.log :60120) —
		// deviation #3 timing half.
		for i := range attrFrames {
			atMs := stormAt
			if i > 0 {
				atMs += i * 1511 / len(attrFrames)
			}
			emit(atMs, attrFrames[i], avFrames[i])
		}

		// D11: one interleaved 0x33 mover sweep, +3.3s..+6.5s (ORIG live: 206
		// ticks, spread across and past the storm, then SILENT — no steady
		// tick stream). The D9-era 10Hz/60s player+mover ticker (2509 ticks
		// vs ORIG 206) is gone. Movers = monsters + 0x21 NPCs; static
		// 0x20/0x30/0x40 specials stay position-less.
		var moverFrames [][]byte
		for _, np := range npcs {
			if np.fam != 0x11 && np.fam != 0x21 {
				continue
			}
			o := np.o
			weid := uint32(o.WireEID) | np.fam<<16
			moverFrames = append(moverFrames, protocol.BuildChanDetailedPosition(chKey, weid, nextSeq(),
				[3]float32{float32(o.Pos[0]), float32(o.Pos[1]), float32(o.Pos[2])},
				[3]float32{0, 0, float32(o.Yaw)}, sess.B8EchoTail))
		}
		// golden-1222 audit (2026-12-22): ORIG mover sweep rides +0.645s..+1.70s
		// (frames.json 3302 movers interleaved with the storm), not +3.3..+6.5s.
		for i := range moverFrames {
			atMs := moverAt
			if i > 0 {
				atMs += i * 1000 / len(moverFrames)
			}
			emit(atMs, moverFrames[i])
		}
	}

	slog.Printf("aoiStorm: eid=%d space=%d npcs=%d chanSeq=%d replay=%v",
		e.EID, e.SpaceID, len(npcs), sess.B801ChanCtr, replayOnly)

	// golden-1222 audit (2026-12-22): maintenance re-anchor + ctr order.
	// ORIG real client (frames.json phase1, rel C3=361.34): 9801 keepalive
	// +3.136/+8.134/+13.135 (5s cadence), e5/e6 26B pairs +3.21/+3.37/
	// +6.37/+8.21/..., d9/da/c9 load tier +6.122, e7 +13.204. The
	// pre-audit schedule (9801 @1060/6050/11050/17050, pair @6550, d9
	// @19000, e7 @31540) came from the probe_d11 synthetic epoch and is
	// 1.5-2.5x late everywhere. Emit order = new time order so the single
	// per-session channel counter (B801ChanCtr, ORIG 0x876780 contiguous)
	// stays monotonic on the wire once steps are sorted.
	name4 := []byte(e.Name)
	if len(name4) > 4 {
		name4 = name4[len(name4)-4:]
	}
	// golden entry-replay active: the doc covers the whole maintenance
	// timeline verbatim — explicit emits below are legacy-only.
	// (replayOnly is declared at the storm-candidate block above.)
	if replayOnly {
		s.replayQuiet.Store(int32(e.EID), time.Now().Add(26*time.Second))
	}
	// golden-1222 maintenance schedule (byte parity round 2, frames.json):
	// 9801 @C2-rel 3954/8952/13953/21275; e5 n=[1,1,1,2,2,3,4,4,5], e6=2n at
	// C2-rel 4029/4186/7189/9030/13177/14022/21339/23182/24033; 11B da load
	// rows at 4186/7189/13178/23182; atMs = C2rel − 72 (epoch: C3 −818ms,
	// createOK −63, goroutine −9). Wire order inside a timestamp follows the
	// capture (da→e5→e6 at 4186/7189/23182; e5→e6→da at 13177/13178).
	if !replayOnly {
		e56 := func(atMs int, n5 uint32) {
			emit(atMs, chanEntFrame(chKey, 0xe5, n5, sess.B801ChanCtr, name4))
			sess.B801ChanCtr++
			emit(atMs, chanEntFrame(chKey, 0xe6, n5*2, sess.B801ChanCtr, name4))
			sess.B801ChanCtr++
		}
		da11 := func(atMs int) {
			// 11B da shape (golden @4186): da 00 08 [02 00 00 00][78 00 00 00]
			emit(atMs, chanEntLoad(chKey, 0xda, []byte{0x02, 0x00, 0x00, 0x00, 0x78, 0x00, 0x00, 0x00}, nextSeq(), sess.B8EchoTail))
		}
		e56(3957, 1)
		da11(4114)
		e56(4114, 1)
		da11(7117)
		e56(7117, 1)
		e56(8958, 2)
		e56(13105, 2)
		da11(13106)
		e56(13950, 3)

		// d9/da/c9 load tier (byte-exact from the live capture):
		//   d9 [00 06][02 00 00 00][00 00]  da [00 06][02 00 00 00][78 00]
		//   c9 [00 0e][02 00 00 00][03 00 00 00][4a 01 30 00 00 00]
		// entID = own channel counter; echo = client's latest b801 inner tail
		// (sess.B8EchoTail — ORIG echoes it verbatim).
		d9Echo := sess.B8EchoTail
		// d9/da9/c9 load tier @C2-rel 6940 (golden); shapes unchanged (byte-exact).
		emit(6868,
			chanEntLoad(chKey, 0xd9, []byte{0x02, 0x00, 0x00, 0x00, 0x00, 0x00}, nextSeq(), d9Echo),
			chanEntLoad(chKey, 0xda, []byte{0x02, 0x00, 0x00, 0x00, 0x78, 0x00}, nextSeq(), d9Echo),
			chanEntLoad(chKey, 0xc9, []byte{0x02, 0x00, 0x00, 0x00, 0x03, 0x00, 0x00, 0x00, 0x4a, 0x01, 0x30, 0x00, 0x00, 0x00}, nextSeq(), d9Echo))
		emit(8880, chan98Frame(chKey, byte(sess.B801ChanCtr), 0x02))
		sess.B801ChanCtr++
		emitFn(13950, func() {
			// e7 entity-count (golden @14022: e7 00 06 [02 00 00 00][01 00])
			s.chanSeqSend(sess, chanEntFrame7(chKey, 1, sess.B801ChanCtr))
		})
		emit(21203, chan98Frame(chKey, byte(sess.B801ChanCtr), 0x02))
		sess.B801ChanCtr++
		e56(21267, 4)
		da11(23110)
		e56(23110, 4)
		e56(23961, 5)
	}
	if replayOnly {
		// 9801 keepalives stay synthesized (body echoes the client b801
		// counter — session state, not replayable verbatim); golden offsets
		// C2-rel 3954/8952/13953/21275 → goroutine-rel −72 (round 5).
		for _, k98at := range []int{3882, 8880, 13881, 21203} {
			emit(k98at, chan98Frame(chKey, byte(sess.B801ChanCtr), 0x02)) // k98 replayOnly offsets
			sess.B801ChanCtr++
		}
	}

	// relogin-state-restore (2026-12-30): ORIG AdoptMigratedSession runs
	// aoiEnter (:314) then portalTeleport (:415) and portalTeleport.func3
	// pushes the quest journal AFTER the entry head — Go ran it pre-RESET
	// (probe1 f1/f2 @#9/#10, 0005 RESET @#11) and the client journal reset.
	// 2200ms = the func3 window on the golden anchors (storm 645..2156,
	// own 33s 1161/1772/2369). The paced goroutine's world-membership and
	// dead-client guards apply to these steps like every other one.
	emitFn(2200, func() { s.pushQuestBookEntry(e) })
	// exp/cash: the D6 attr block that carried them was D12-subtracted
	// (ORIG live probe: zero attr blocks post-entry — its char had exp=0,
	// consistent with the push-when->0 rule), so a relogin left the client
	// exp bar at 0 while the DB held exp=80/140 (user report 2026-12-29,
	// tw2cluster-20261230.log). Same cumulative-exp/cash builders
	// questComplete uses mid-game (client-proven display; a5 key slot —
	// key0 would be gate-dropped).
	emitFn(2300, func() {
		if e.Sess == nil {
			return
		}
		if e.Exp > 0 {
			s.rawSend(sess, protocol.BuildExpPropUpdate(uint32(e.WireEID), uint32(e.Exp), uint64(sess.ChannelKey), 0))
		}
		if e.Cash > 0 {
			s.rawSend(sess, protocol.BuildCashPropUpdate(uint32(e.Cash), 0, uint64(sess.ChannelKey), 0))
		}
	})

	sess.PreEntryDone = true
	entFact("pre_entry_done", sess, e.Name, map[string]any{"value": true})
	// D1 inworld black hole: entry-time AoI pairs were dropped by the
	// PreEntryDone guard after aoi marked seen — repair the missed spawned
	// monsters now that the guard is open (inworld-triage-monsters.md §4).
	s.d1ReentryReconcile(e)
	slog.Printf("autoEnter: eid=%d space=%d pos=%s", e.EID, e.SpaceID, posStr(e.Pos))
	// OBS-L2 pilot-B: the planned paced bundle (R-ENT-02 evidence). When the
	// entryReplay doc already carries the head, the synth frames above are
	// suppressed — recorded here with its reason instead of silently.
	if docHasHead {
		entFact("entry_bundle_sent", sess, e.Name, map[string]any{
			"eid": e.EID, "frames": bundleFrames, "suppressed": true,
			"head_from_replay": true, "reason": "entry_replay_doc_has_head",
		})
	} else {
		entFact("entry_bundle_sent", sess, e.Name, map[string]any{
			"eid": e.EID, "frames": bundleFrames, "suppressed": false,
		})
	}

	// D11 paced delivery: all entry frames above are prebuilt; this single
	// goroutine releases them on the ORIG live schedule. After the last
	// step it keeps the ORIG maintenance cadence (9801 + e5/e6 name-echo
	// pair every 5s) until the session leaves the world.
	// golden-1222 audit (2026-12-22): steps are stable-sorted by offset —
	// the pre-audit list had the +1170ms log step first, so the sequential
	// release slept +1.17s before the +208ms bundle (deviation #1 root
	// cause). Dead-client guard: once the client stops uplinking for
	// sessDead() (TW2_DEAD_CLIENT_SEC, default 30s; golden max uplink
	// silence 4.14s) the schedule is abandoned — a crashed client must not
	// keep receiving the bundle (deviation #2).
	sort.SliceStable(steps, func(i, j int) bool { return steps[i].at < steps[j].at })
	s.wg.Add(1)
	go func(space uint32) {
		defer s.wg.Done()
		// entryOfSession does a full world-map scan — hoisted out of the
		// per-step loop (round 8): per-step scans contended with the 100ms
		// map tick and cost ~2.2ms/step send backlog. Teardown
		// (c0LogoutTick→freeEntry) removes the entry from the world map
		// WITHOUT nil-ing Sess, so the ee/ee.Sess guards alone never fire;
		// each step rechecks world membership by identity — an O(1) map
		// lookup, no round-8 scan regression (replay-pacer 2026-12-26).
		ee := s.entryOfSession(sess)
		for _, st := range steps {
			wait := entryAt.Add(st.at).Sub(time.Now())
			if wait > 0 {
				select {
				case <-s.stopCh:
					return
				case <-time.After(wait):
				}
			}
			if ee == nil || ee.Sess == nil || ee.SpaceID != space || s.worldGet(ee.Key) != ee {
				return
			}
			if s.sessDead(sess) {
				s.Log.Infof("entry pace aborted: dead client %s (no uplink >30s)", sess.Tag)
				return
			}
			st.fn()
		}
	}(e.SpaceID)

	// golden-1222 audit (2026-12-22) maintenance tickers: e5/e6 26B pairs
	// 5s cadence (golden long-run: +13.20/+20.5/…/+28.2/+33.2 — ticker
	// anchored +8.21s so the first fire lands +13.21s); 9801 keepalive 5s
	// cadence (golden +3.14/+8.13/+13.14 then 5s: 524.5/529.5/534.5 in the
	// same session) — the pre-audit 10s ticker from +27.05s is gone. Both
	// stop on the dead-client guard (deviation #2: gate.log session :60120
	// kept ticking 26B@5s/10B@10s/25B@2.5s from 18:46 to 18:59 after the
	// client died).
	s.wg.Add(1)
	go func(space uint32) {
		defer s.wg.Done()
		tickAnchor := 8210 // legacy epoch: first e5/e6 pair fire +13.21s
		if replayOnly {
			tickAnchor = 26500 // golden replay doc already covers +25s
		}
		wait := entryAt.Add(time.Duration(tickAnchor) * time.Millisecond).Sub(time.Now())
		if wait > 0 {
			select {
			case <-s.stopCh:
				return
			case <-time.After(wait):
			}
		}
		t5 := time.NewTicker(5 * time.Second)
		defer t5.Stop()
		en := uint32(2)
		for {
			select {
			case <-s.stopCh:
				return
			case <-t5.C:
			}
			ee := s.entryOfSession(sess)
			if ee == nil || ee.Sess == nil || ee.SpaceID != space {
				return
			}
			if s.sessDead(sess) {
				return // dead client: stop the e5/e6 pair leak (audit #2)
			}
			en++
			s.chanSeqSend(sess, chanEntFrame(chKey, 0xe5, en, sess.B801ChanCtr, name4))
			s.chanSeqSend(sess, chanEntFrame(chKey, 0xe6, 2*en, sess.B801ChanCtr, name4))
		}
	}(e.SpaceID)
	s.wg.Add(1)
	go func(space uint32) {
		defer s.wg.Done()
		k98Anchor := 18135
		if replayOnly {
			k98Anchor = 26500 // golden replay doc already covers +25s
		}
		wait := entryAt.Add(time.Duration(k98Anchor) * time.Millisecond).Sub(time.Now())
		if wait > 0 {
			select {
			case <-s.stopCh:
				return
			case <-time.After(wait):
			}
		}
		t9801 := time.NewTicker(5 * time.Second)
		defer t9801.Stop()
		for {
			select {
			case <-s.stopCh:
				return
			case <-t9801.C:
			}
			ee := s.entryOfSession(sess)
			if ee == nil || ee.Sess == nil || ee.SpaceID != space {
				return
			}
			if s.sessDead(sess) {
				return // dead client: stop the 9801 keepalive leak (audit #2)
			}
			s.chanSeqSend(sess, chan98Frame(chKey, byte(sess.B801ChanCtr), 0x02))
		}
	}(e.SpaceID)

	// R210/R246 multi-point re-push, D6 ORIG-parity form (orig-burst orv4
	// burst @12:07:10.417Z, eid=orvc4): after the manifest the client's
	// loading gate waits for the ORIG post-manifest push — exactly one 0x4C
	// 15B ack (done in onB8Channel), then at t+1s 0x8C server_time + own
	// attr block c3/c4/e5/e6/e4/cb/cc/da/e9/c7, at t+4s the R642 load pair
	// d9/da + c9 speed tier + attr block + 0x8C, and t+10s/t+20s 0x8C + attr
	// block again. The old sendAvatarAttributes (158/160|0x40 stream +
	// shapeshift/name/exp/cash/speed/lv) shared no kind with that set and
	// left the client stalled near-full loading (m0v20-23); the D5-era
	// 39×2 補現 flood that replaced it killed the client network thread.
	// All sends stop when the session leaves the world or the server shuts
	// down. D11: the t+10s/t+20s repeats are DROPPED — never in the ORIG
	// live capture (51s: zero attr blocks, zero real 0x8C). D12 (2026-12-21,
	// CF gate subtract-unorig-frames count=0): the t+1s/t+4s tiers are
	// REMOVED too — m0v38 gate log shows the only real 0x8C server_time
	// frames (30B 9c01..8c 000c) landing at +1.04s/+4.04s while the ORIG
	// live probe (probe_d11.py, 51s) sent ZERO 0x8C and ZERO attr blocks
	// after entry; the orv4 t+1s/t+4s schedule came from the older burst
	// capture, not the live one. sendOrigWorldAttrPush is kept below as
	// byte-shape reference but is now UNUSED (log-only). The ORIG attr
	// byte-shape reference but is now UNUSED (log-only). The ORIG attr timeline lives entirely in the paced goroutine
	// above: e5/e6 26B pairs +3.21s then 5s cadence, d9/da/c9 once +6.12s,
	// e7 once +13.2s, 9801 +3.14s then 5s cadence (golden-1222 anchors).
	slog.Printf("entryRepush: eid=%d D12 subtracted (ORIG sends no 0x8C/attr block post-entry)", e.EID)
}

// chanSeqSend sends a 9c01/9801 channel frame and advances the single
// per-session channel counter B801ChanCtr (ORIG onBaseApp 0x876780: one
// contiguous counter, origF ctr 0x00->673 no gap). The frame is built with
// the CURRENT counter value (pre-increment); chanSeqSend increments after
// sending so the next frame gets the next value.
func (s *Server) chanSeqSend(sess *session.Session, frame []byte) {
	sess.B801ChanCtr++
	s.rawSend(sess, frame)
}

// chanEntLoad builds the ORIG load-tier channel frame (D11, byte-exact
// from the 2026-12-21 live probe): [9c 01][key LE][ieId][BE16 len]
// [body][entID u32 LE][echo 4B][01] (the [00 06] after ieId IS the
// BE16 length, same convention as chanEntFrame's [00 08]). Shapes: d9 body=[02 00 00 00 00 00],
// da body=[02 00 00 00 78 00], c9 body=[02 00 00 00 03 00 00 00
// 4a 01 30 00 00 00]. entID = own channel counter; echo = the client's
// latest b801 inner tail (sess.B8EchoTail) which ORIG echoes verbatim.
func chanEntLoad(key uint32, ieId byte, body []byte, entID uint32, echo [4]byte) []byte {
	out := make([]byte, 0, 12+len(body))
	out = append(out, 0x9c, 0x01)
	out = append(out, u32le(key)...)
	out = append(out, ieId, byte(len(body)>>8), byte(len(body)))
	out = append(out, body...)
	out = append(out, u32le(entID)...)
	out = append(out, echo[:]...)
	out = append(out, 0x01)
	return out
}

// chanFrame builds an ORIGINAL [9c 01] channel frame:
// [9c 01][channelKey u32 LE][ieId u8][payload] — payload is ieId-specific
// with NO universal tail (golden #015 9c01/33 ends with [u32 3][u32 3]
// [u8 1] inside the payload itself).
func chanFrame(key uint32, ieId byte, payload []byte) []byte {
	out := make([]byte, 0, 7+len(payload))
	out = append(out, 0x9c, 0x01)
	out = append(out, u32le(key)...)
	out = append(out, ieId)
	out = append(out, payload...)
	return out
}

// worldTimeSeconds returns the server world clock in seconds since boot —
// the golden Tod f32 (28401.119) is the original server's uptime-era clock.
func (s *Server) worldTimeSeconds() float64 {
	return time.Since(s.bootAt).Seconds()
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
	// G1 (decompile-verified @0x7fba20 + selectCharacter input struct):
	// vals1 = 3×u32 {lv, hp, sp}; vals2 = 8×u32 {str, con, dex, iq, vit,
	// pow, loadCur, loadMax}. The six base attrs come from the level attr
	// buffer (config.AttributeBufForLevel: base+grow, 力体魂念敏疾 order).
	attrs := config.AttributeBufForLevel(e.Level)
	vals1 := []uint32{uint32(e.Level), uint32(e.HP), uint32(e.SP)}
	vals2 := []uint32{
		uint32(attrs[0]), uint32(attrs[1]), uint32(attrs[2]),
		uint32(attrs[3]), uint32(attrs[4]), uint32(attrs[5]),
		uint32(e.LoadCur), uint32(e.LoadMax),
	}
	stream := protocol.BuildCellPlayerAttrStream(attrCfg, vals1, vals2)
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

// chanMethodFrame builds one ORIG reliable-channel entity-method frame
// (orig-burst orv4 @12:07:11.438, mhp frame): [9c01][key u32LE][msgID u8]
// [len u16BE][body][ctr u32LE][clientSeq u32LE][01]. body already carries
// the [eid u32LE] head; len covers body. ctr = current channel counter
// (chanSeqSend increments after the send); clientSeq echoes the client's
// last reliable send seq (ORIG echoed 282, its send-ring counter).
func (s *Server) chanMethodFrame(sess *session.Session, msgID byte, body []byte) []byte {
	key := sess.ChannelKey
	if key == 0 {
		key = sess.BaseSessionKey
	}
	seq := uint32(0)
	if sess.LastAckedClientSeq > 0 {
		seq = uint32(sess.LastAckedClientSeq)
	}
	out := make([]byte, 0, 15+len(body))
	out = append(out, 0x9c, 0x01)
	out = append(out, u32le(key)...)
	out = append(out, msgID, byte(len(body)>>8), byte(len(body)))
	out = append(out, body...)
	out = append(out, u32le(sess.B801ChanCtr)...)
	out = append(out, u32le(seq)...)
	out = append(out, 0x01)
	return out
}

// atkRangeOfEquip — ORIG weaponAtkRangeOf @0x9a77c0 (orig-attr-curve-
// evidence.md §4): scan the weapon slot (type 5) first, first item with
// range > 0 wins, then all equip slots; none ⇒ 0 (naked). atkRangeOf's
// env-default branch (field_180 ≠ 0 && weapon-type ≠ "weapon", g_19d7538)
// has no evidence-defined default — normal path only, per ticket.
func atkRangeOfEquip(equip []store.EquipSlot) float64 {
	for _, sl := range equip {
		if sl.Part != 5 {
			continue
		}
		if it, ok := itemdata.Get(sl.ID); ok && it.Rng > 0 {
			return float64(it.Rng)
		}
	}
	for _, sl := range equip {
		if it, ok := itemdata.Get(sl.ID); ok && it.Rng > 0 {
			return float64(it.Rng)
		}
	}
	return 0
}

// sendOrigWorldAttrPush is the D6 post-manifest own-attr timeline, kinds and
// order byte-matched to orig-burst orv4 (map-1.log 12:07:11.429-14.434):
//
//	t=1s:   0x8C server_time, then c3 mhp / c4 msp / e5 hp / e6 sp (u32),
//	        e4 attrib (13×u16), cb phy_magic ([n u32][n×u16]), cc
//	        hit_avoid_cri ([n u32][n×u16]), da maxLoad (u32), e9
//	        attrib_point (u16), c7 atk_range (f32);
//	t=4s:   R642 load pair d9 currLoad / da maxLoad (u16) + c9 speed tier
//	        ([3 u32][330,48,0 u16]) then the same attr block, 0x8C last;
//	t=10/20s: 0x8C first, attr block.
//
// Values come from Go config/store exactly as ORIG derives them from its
// own (lv1 probe: mhp=92 msp=240 base attrs [6×6] match ORIG byte-for-byte).
func (s *Server) sendOrigWorldAttrPush(e *aoiEntry, delay time.Duration) {
	if e == nil || e.Sess == nil {
		return
	}
	sess := e.Sess
	eid := u32le(uint32(e.WireEID))
	lv := e.Level
	if lv < 1 {
		lv = 1
	}
	// ORIG maxLoad cheap form = AttrBaseFinal[0]·20 (evidence §3);
	// equipment attr add not modelled here (golden windows are naked).
	strFinal := config.AttrBaseFinalSchool(lv, e.School, e.AttribAdd)[0]
	mk := func(msgID byte, payload []byte) {
		body := append(append([]byte{}, eid...), payload...)
		s.chanSeqSend(sess, s.chanMethodFrame(sess, msgID, body))
	}
	serverTime := func() {
		mk(0x8c, append(u32le(uint32(s.bootUnix())), u32le(uint32(time.Now().Unix()))...))
	}
	attrBlock := func() {
		// ORIG entry-wave own rows (orig-burst orv4 12:07:10.410-.417 bare
		// channel rows, this order): c1 lv / d3 roleName / d6 aspect / d7
		// physique / e3 isAlive / cd attdef. m0v24 showed the loader stalls
		// without them (model assembly waits on name/aspect/physique), so
		// the D6 t=1s block now carries the full ORIG set.
		mk(0xc1, []byte{byte(lv)})
		nb := protocol.NameBytes(e.NameHex, len(e.NameHex), e.Name, len(e.Name))
		mk(0xd3, append([]byte{byte(len(nb))}, nb...))
		// d6 aspect: 15B APPEARANCE_INFO — same source as the charlist card:
		// stored appearance blob when non-zero 15B, else equipment-derived
		// aspectFromEquipCharlist; hardcoded zeros switched an equipped char
		// to the default model after entry (acct v id=11/12, 2026-12-26).
		d6 := entryAspect15B(e.AppearanceHex, e.Equipment)
		mk(0xd6, d6[:])
		// d7 physique: stored 9B with byte0 = school (ORIG
		// PhysiqueWithSchoolHex); fallback literal = school + 02 01 00 00
		// 80 3f 00 02 (golden t=931.978 school=5 05 02 01 00 00 80 3f 00
		// 02, attr-family-reconcile.md:37; map-2.log:468 entry template
		// 09 02 01 0000803f 00 02 school=9 — both agree on the tail 8B).
		phys := [9]byte{byte(e.School), 2, 1, 0x00, 0x00, 0x80, 0x3f, 0, 2}
		if b, err := hexBytes(strings.TrimSpace(e.PhysiqueHex)); err == nil && len(b) > 0 {
			copy(phys[:min(9, len(b))], b)
			phys[0] = byte(e.School)
		}
		mk(0xd7, phys[:])
		alive := byte(1)
		if e.Dead {
			alive = 0
		}
		mk(0xe3, []byte{alive})
		mk(0xc3, u32le(uint32(config.MaxHPForSchool(e.School, lv))))
		mk(0xc4, u32le(uint32(config.MaxSPForSchool(e.School, lv))))
		mk(0xe5, u32le(uint32(e.HP)))
		mk(0xe6, u32le(uint32(e.SP)))
		// e4 attrib: 13×u16 ORIG vector [b0..b5, b0, b1, b2, b2, b3, b4, b5]
		// — slot 9 repeats b2 (golden1222 lv1=13×6, lv10=13×10, lv70 school5;
		// pk-8fcefc1a) — b_i = school base_i + unspent 加点.
		base := config.AttrBaseForLevelSchool(lv, e.School)
		attrib := make([]byte, 0, 26)
		for _, v := range config.AttributeSlots13(base, e.AttribAdd) {
			attrib = append(attrib, u16le(uint16(v))...)
		}
		mk(0xe4, attrib)
		b := base
		for i := range b {
			b[i] += e.AttribAdd[i]
		}
		// Equipment combat terms ride the ORIG equip→slot mapping (§1.2
		// orig-equip-derived-evidence.md, pk-0fefd80c): raw integer adds into
		// cb0..5/cc0..2; cd untouched. e.Equipment is the live entity's held
		// values; unknown ids contribute 0.
		equipIDs := make([]int, 0, len(e.Equipment))
		for _, slot := range e.Equipment {
			equipIDs = append(equipIDs, slot.ID)
		}
		d := config.DerivedStatsForAttrWithEquipCombat(b, equipIDs)
		pmk := u32le(uint32(len(d.PhyMagic)))
		for _, v := range d.PhyMagic {
			pmk = append(pmk, u16le(uint16(v))...)
		}
		mk(0xcb, pmk)
		hac := u32le(uint32(len(d.HitAvoidCri)))
		for _, v := range d.HitAvoidCri {
			hac = append(hac, u16le(uint16(v))...)
		}
		mk(0xcc, hac)
		// cd attdef (ORIG orv4 12:07:10.417): [count u32=8][a1,a2,6×0]
		ad := append(u32le(8), u16le(uint16(d.AttDef[0]))...)
		ad = append(ad, u16le(uint16(d.AttDef[1]))...)
		for i := 0; i < 6; i++ {
			ad = append(ad, 0x00, 0x00)
		}
		mk(0xcd, ad)
		maxLoad := e.LoadMax
		if maxLoad <= 0 {
			maxLoad = config.MaxLoadFinal(strFinal, lv)
		}
		mk(0xda, u32le(uint32(maxLoad)))
		mk(0xe9, u16le(uint16(e.AttribPoint)))
		// c7 atk_range: ORIG atkRangeOf → weaponAtkRangeOf — weapon item's
		// "range" field (1104 弓=30, 1066 劍=3); naked ⇒ 0.0
		// (ORIG orv4 12:07:11.440; evidence §4)
		mk(0xc7, f32le(float32(atkRangeOfEquip(e.Equipment))))
		// exp/cash rows: the ORIG-matched block carries lv(c1)/name(d3)/
		// vitals but no exp/cash, and the old sendAvatarAttributes that
		// pushed them is dead code -- after relogin the client exp display
		// stayed 0 while the server had exp=40 loaded (user report
		// 2026-12-29). Same builders questComplete uses mid-game
		// (client-proven), keyed like the quest path; pushed at every
		// stage so the loading gate cannot miss them.
		if e.Exp > 0 {
			s.rawSend(sess, protocol.BuildExpPropUpdate(uint32(e.WireEID), uint32(e.Exp), uint64(sess.ChannelKey), 0))
		}
		if e.Cash > 0 {
			s.rawSend(sess, protocol.BuildCashPropUpdate(uint32(e.Cash), 0, uint64(sess.ChannelKey), 0))
		}
	}
	switch delay {
	case 1000 * time.Millisecond:
		serverTime()
		attrBlock()
	case 4000 * time.Millisecond:
		// ORIG 12:07:14.183 R642 进世界补发 (u16 forms) + speed tier
		maxLoad2 := e.LoadMax
		if maxLoad2 <= 0 {
			maxLoad2 = config.MaxLoadFinal(strFinal, lv)
		}
		mk(0xd9, u16le(uint16(e.LoadCur)))
		mk(0xda, u16le(uint16(maxLoad2)))
		speed := append(u32le(3), u16le(330)...)
		speed = append(speed, u16le(48)...)
		speed = append(speed, u16le(0)...)
		mk(0xc9, speed)
		attrBlock()
		serverTime()
	default:
		serverTime()
		attrBlock()
	}
	sess.SentAttrs = true
	sess.SentAvatar = true
}

// onEntityReportIE: ORIG id=0x07 entity-table report (对账). Body is
// [eid u16 LE][fam u16 LE] (map-1.log orv4: "0700 04 a4 00 21 00", IE 19
// 条 per burst). ORIG ACKs the frame, compares against its entity ledger
// and re-pushes ("补现") the entities the client has not reported (orv4:
// "补现 64、剔除 0"); leaving the reports unanswered stalls the client on
// the loading screen (m0v20 evidence).
func (s *Server) onEntityReportIE(sess *session.Session, body []byte) {
	if len(body) < 4 {
		return
	}
	eid := binary.LittleEndian.Uint16(body[0:2])
	if sess.EntityReportSeen == nil {
		sess.EntityReportSeen = map[uint32]bool{}
	}
	sess.EntityReportSeen[uint32(eid)] = true
	if sess.EntityReportTimer != nil {
		sess.EntityReportTimer.Stop()
	}
	sess.EntityReportTimer = time.AfterFunc(300*time.Millisecond, func() {
		s.reconcileEntityReport(sess)
	})
}

// reconcileEntityReport re-pushes ("补现") the per-entity channel intro
// (0x0C attr row + 0x0A avatar update) for space entities the client has
// not reported, mirroring ORIG's "★NPC [VIS] 对账：补现 N、剔除 0".
func (s *Server) reconcileEntityReport(sess *session.Session) {
	if sess == nil || !sess.PreEntryDone {
		return
	}
	e := s.entryOfSession(sess)
	if e == nil || e.Sess == nil {
		return
	}
	seen := sess.EntityReportSeen
	if len(seen) == 0 {
		return
	}
	// D6: 補現退 log-only. The 39×2 intro re-push flood (one 0x0C+0x0A pair
	// per un-reported entity per 300ms debounce) killed the client's network
	// thread mid-loading (D5); ORIG orv4 answers the manifest with the single
	// 0x4C ack + the own-attr block only, so Go now just counts and logs.
	missing := 0
	for _, o := range s.worldValues() {
		if o == e || o.Sess != nil || o.SpaceID != e.SpaceID {
			continue
		}
		if seen[uint32(o.WireEID)] {
			continue
		}
		missing++
	}
	sess.EntityReportSeen = map[uint32]bool{}
	slog.Printf("entityReport: 对账 reported=%d 补现=%d(log-only, D6) 剔除=0", len(seen), missing)
}

// sendEntityChannelIntro sends one entity's 0x0C attr row + 0x0A avatar
// update — the same per-entity shapes the autoEnter AoI storm batches use
// (families: 0x11 monster run A16; 0x20/0x21 NPC runs B8/C; 0x30/0x40
// special runs A/B).
func (s *Server) sendEntityChannelIntro(sess *session.Session, o *aoiEntry, chKey uint32, nextSeq func() uint32, specialCtr *int) {
	fam, u6 := uint32(0x21), uint16(0x7a)
	if s.monsterGet(int32(o.EID)) != nil {
		fam, u6 = 0x11, 0x61
	} else if o.AppearanceHex != "" {
		fam, u6 = 0x20, 0x77
	}
	weid := uint32(o.WireEID) | fam<<16
	aByte := byte(0)
	if fam == 0x20 || fam == 0x30 || fam == 0x40 {
		aByte = byte(0x0a + *specialCtr)
		*specialCtr++
	}
	s.rawSend(sess, protocol.BuildChanAttrRow(chKey, weid, aByte, nextSeq(), sess.B8EchoTail))
	// u20 hi16 = per-entity variant: statics replays ORIG values (0x0366/
	// 0x036A ... golden map-1 446/446), t10 ORIG storm used the 0x0200
	// constant (origF fr28/fr31). The 0x0200+(WireEID%0x1c0) formula was a
	// Go invention; nonzero index bytes crash the client (empty table
	// 0x4c1e10, C0000005 @0x7F1558, pk-b04ea584). StormU20 = per-entity
	// override.
	variant := uint32(0x0200) << 16
	if o.StormU20 != 0 {
		variant = o.StormU20
	}
	// audit #3 (golden-1222): same variable-length rule as the storm builder
	// — real bytes only, never pattern-pad (never invent nonzero bytes,
	// pk-b04ea584).
	stormBlob := func(n int) []byte {
		src := []byte(o.Name)
		if b, err := hexBytes(o.AppearanceHex); err == nil && len(b) > 0 {
			src = b
		}
		if len(src) > n {
			src = src[:n]
		}
		return src
	}
	var runs []byte
	switch fam {
	case 0x11:
		m := s.monsterGet(int32(o.EID))
		rid := uint16(o.WireEID)
		if m != nil && m.MonsterNo > 0 {
			rid = uint16(m.MonsterNo)
		}
		runs = protocol.ChanAvRunA(rid, stormBlob(4))
	case 0x20:
		runs = protocol.ChanAvRunB(stormBlob(6))
	case 0x30:
		runs = protocol.ChanAvRunA(uint16(o.WireEID), stormBlob(4))
	case 0x40:
		runs = protocol.ChanAvRunB(stormBlob(6))
	default: // 0x21 NPC: shape C — X = spawn typeNo via StormRuns; fallback 0
		look := stormBlob(6)
		phys := stormBlob(8)
		runs = protocol.ChanAvRunC(len(look), look, len(phys), phys, 0)
	}
	s.rawSend(sess, protocol.BuildChanAvatarUpdate(chKey, weid, u6,
		[3]float32{float32(o.Pos[0]), float32(o.Pos[1]), float32(o.Pos[2])},
		variant, runs, nextSeq(), sess.B8EchoTail))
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
// 0x965880 decomp): before the TOD spaceData it sends
//
//	CI(2, [1B mode], 1,1) — worldclock mode knob (ORIG g_19d8308), then
//	CI(4, [u32 gameSec], 4,4) — game time (ORIG g_19d8338 or rate*elapsed;
//	skipped with a log when 0),
//
// then BuildSpaceDataTod (0x800bc0)(space,0,0,0,0,0) = 22B frame via CI(8),
// raw-sent to the selecting session right after spaceData.
// ORIG gates the pair on two knobs (g_19d8300/g_19d8320; both off → log and
// return) — mapped here to TW2_TOD and TW2_SERVER_TIME. The golden capture
// has ids 2/4 zero times because that session ran with the knobs off; the
// frames themselves are decomp-verified ORIG behavior, not Go inventions.
func (s *Server) sendWorldTimeForSpace(sess *session.Session, space uint32) {
	if sess == nil {
		return
	}
	todOn := config.EnvBool("TW2_TOD", false)
	if !todOn && !config.ServerTimeEnabled() {
		slog.Printf("worldclock: both knobs off — skip CI(2)/CI(4) for space %d", space)
	} else {
		mode := byte(0)
		if todOn {
			mode = 1
		}
		s.rawSend(sess, protocol.BuildClientInterfaceFixed(2, []byte{mode}, 1, 1, 0, 0))
		gameSec := uint32(worldclock.NowMS() / 1000)
		if gameSec == 0 {
			slog.Printf("worldclock: game time 0 — skip CI(4) for space %d", space)
		} else {
			var tb [4]byte
			binary.LittleEndian.PutUint32(tb[:], gameSec)
			s.rawSend(sess, protocol.BuildClientInterfaceFixed(4, tb[:], 4, 4, 0, 0))
		}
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
	// move-stream sub-packet: position update -> broadcast to watchers
	if ms, err := protocol.ParseMoveStream(body); err == nil && ms.HasPos {
		before := e.Pos
		e.Pos = ms.Pos
		entFact("pos_updated", sess, e.Name, map[string]any{
			"before": before, "after": ms.Pos, "source": "c2s_subslot", "valid": entPosFinite(ms.Pos),
		})
		e.HasLastPos = true
		e.LastPosSent = ms.Pos
		s.aoiBroadcastPos(e)
	}
	// consign listing: parse + park per account
	if recs, err := protocol.ParseConsignItem(body); err == nil && len(recs) > 0 {
		s.consignMu.Lock()
		s.consigns[sess.Account] = append(s.consigns[sess.Account], recs...)
		s.consignMu.Unlock()
		r := recs[0]
		slog.Printf("consign: acct=%q n=%d id=%d kind=%d price=%d count=%d", sess.Account, len(recs), r.ID, r.Kind, r.Price, r.Count)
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
	before := e.Pos
	e.Pos = pos
	// OBS-L2 pilot-B: client-reported position accepted with no boundary/
	// chunk validation — valid flags finite-ness only (R-ENT-01/07 evidence).
	entFact("pos_updated", sess, e.Name, map[string]any{
		"before": before, "after": pos, "source": "avatar_update", "valid": entPosFinite(pos),
	})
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
	// broadcast DetailedPosition to self + watchers in the same space
	// (was self-only: neighbours never saw the movement).
	s.aoiBroadcastPos(e)
	// G2: mirror the move into the aoi.Space interest grid (Space.Move
	// @0x7d74c0 → reconcileLocked → OnEnter/OnLeave hooks → dispatch()).
	// Without this the grid never sees player movement and the hook-driven
	// path only fires on world entry.
	if s.grid != nil {
		s.grid.gridSyncPos(e)
	}
}

// aoiBroadcastPos: NO-OP since fix/crash-460cb3-detailedpos. ORIG aoiSyncPos
// (tw2server 0x97c100 decomp) sends DetailedPosition only as the
// avupBuild==nil fallback, and the ORIG golden capture (72,054 frames,
// capture/golden-session-1222/analysis/frames.json, scanned programmatically)
// contains this frame class 0 times (id 0x00: 0, id 0x33: 0). The previous
// body — BuildDetailedPosition(a5=0) → [0x00][0x00]+40B frame on every move —
// was the C0000005@0x460CB3 crash root (pk-df05c962: client lenBE16 parse
// dislocation → 0x46xxxx entity-vector realloc flush). Position propagation
// rides the existing aoiEnter/createEntity path until avup is ported.
func (s *Server) aoiBroadcastPos(e *aoiEntry) {
	_ = e
}

// taggedBodyOf builds the createEntity payload for an aoiEntry: player entries
// (Type==4 or named) get the tagged avatar TLV body [tag0 level][tag1 look||physique];
// others get nil (stone/boat/dak builders land when those entity classes spawn).
func taggedBodyOf(e *aoiEntry) []byte {
	if e == nil {
		return nil
	}
	if e.Type != 4 && e.Name == "" {
		return nil
	}
	var look, phys []byte
	if b, err := hexBytes(e.AppearanceHex); err == nil {
		look = b
	}
	if b, err := hexBytes(e.PhysiqueHex); err == nil {
		phys = b
	}
	props := append(look, phys...)
	body := protocol.BuildTaggedAvatarBody(uint16(e.Level), props)
	// summoned beasts (souls) + bound stones ride as extra TLV blocks
	if len(e.Souls) > 0 {
		sv := protocol.BuildMonsterSoulsValue(e.Souls, "go-re")
		body = append(body, protocol.BuildSummonedBeastTaggedProps(uint32(e.WireEID), uint32(len(e.Souls)), nil, sv, nil, nil, 0, 0)...)
	}
	if e.StoneRebind != nil && e.StoneRebind.Num > 0 {
		body = append(body, protocol.BuildStoneBound(uint32(e.WireEID), uint32(e.StoneRebind.Num), 0, 0)...)
	}
	return body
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
	// G2: mirror the pose move into the interest grid (hook-driven AoI).
	if s.grid != nil {
		s.grid.gridSyncPos(e)
	}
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

// ---------------------------------------------------------------- b8-wrapped Account cell methods
// Wire shapes from the old dial (tx2_session.py handle_baselogin/reply_create/
// handle_selectrole + tx2_wire.py build_login_reply_enter), verified against
// real client captures (bot-run 2026-11-21 VinWarrior session).

var (
	gbkCreateOK    = []byte{0xBD, 0xC7, 0xC9, 0xAB, 0xB4, 0xB4, 0xBD, 0xA8, 0xB3, 0xC9, 0xB9, 0xA6} // 角色创建成功 (ORIG v1.0.106 simplified, 12B GBK)
	gbkNameInvalid = []byte{0xC3, 0xFB, 0xD7, 0xD6, 0xB2, 0xBB, 0xBA, 0xCF, 0xB7, 0xA8}             // mingzi buhefa
	gbkNoChar      = []byte{0xBD, 0xC7, 0xC9, 0xAB, 0xB2, 0xBB, 0xB4, 0xE6, 0xD4, 0xDA}             // juese bucuozai
)

func packedInt(n int) []byte {
	var out []byte
	for {
		b := byte(n & 0x7f)
		n >>= 7
		if n != 0 {
			b |= 0x80
		}
		out = append(out, b)
		if n == 0 {
			return out
		}
	}
}

// loginReplyFrame: [0x80][len BE16][eid u32 LE][status u8][packed_int(len msg)][msg]
// (tx2_wire.py:552; LOGIN_REPLY_ID=0x80, REPLY_ENTER=6, REPLY_CREATE_AND_SELECT=2, REPLY_NAME_INVALID=3).
func loginReplyFrame(eid uint32, status byte, msg []byte) []byte {
	body := u32le(eid)
	body = append(body, status)
	body = append(body, packedInt(len(msg))...)
	body = append(body, msg...)
	// T10 dual-run (ORIG v1.0.106 origF frame 012/532): the create/select
	// loginReply rides the mercury [00][80][BE16 len][body] envelope — the
	// bare [80][BE16][body] frame was a go-re invention.
	return mercFrame(0x80, body)
}

// mercCreateFail builds the ORIG create-failure 0080 body (ORIG
// onCreateCharacter.func1 0x965200: BuildLoginStatus(1, code, GBK msg)):
// [u32 1][flag][u8 totalLen][GBK msg], msg = GBK("角色创建失败："+name).
// flag 1 = generic fail (success is 2; 3 is the REPLY_KEY_ERROR poison).
func mercCreateFail(name string) []byte {
	msg, _ := textenc.EncodeGBK("角色创建失败：" + name)
	body := make([]byte, 0, 6+len(msg))
	body = append(body, u32le(1)...)
	body = append(body, 1) // fail flag (success=2)
	body = append(body, byte(6+len(msg)))
	body = append(body, msg...)
	return mercFrame(0x80, body)
}

func parseNameLen(b []byte) (string, []byte) {
	if len(b) < 1 {
		return "", b
	}
	// T10 dual-run: the real client wraps Account methods in varlen form
	// (tx2_wire.py parse_creatrole/parse_selectrole; ORIG v1.0.106 parses
	// it identically — origF frame 009/687):
	//   C2: [len BE16][nl][name GBK][tail]
	//   C3: [00 flag][len BE16][nl][name GBK]
	// Without skipping the BE16 prefix the high length byte 0x00 was read
	// as nameLen=0 and the fallback swallowed the whole payload as a
	// 21-byte garbage name.
	if len(b) >= 3 && b[0] == 0x00 {
		if vl := int(binary.BigEndian.Uint16(b[0:2])); vl >= 1 && vl <= len(b)-2 {
			b = b[2 : 2+vl]
		} else if b[1] == 0x00 {
			if vl := int(binary.BigEndian.Uint16(b[1:3])); vl >= 1 && vl <= len(b)-3 {
				b = b[3 : 3+vl]
			}
		}
	}
	n := int(b[0])
	if n < 1 || 1+n > len(b) {
		n = len(b) - 1
	}
	if n < 0 {
		n = 0
	}
	return string(b[1 : 1+n]), b[1+n:]
}

// onBaseLoginWrapped: 0xC0 base.login (md5,ekey,key) game-layer re-check; re-ensure idempotent.
func (s *Server) onBaseLoginWrapped(sess *session.Session, body []byte) {
	md5 := sess.PwdDigest
	if s.Store != nil && sess.Account != "" && md5 != "" {
		if err := s.Store.EnsureAccountCredential(sess.Account, md5); err != nil {
			slog.Printf("base.login ensure %q: %v", sess.Account, err)
		}
	}
	slog.Printf("base.login wrapped: account=%q md5len=%d bodylen=%d", sess.Account, len(md5), len(body))
}

// parseWrappedLoginToken (D18r2): detect the varlen 0xC0 token frame
// inner = [C0][len BE16][token][seq u32]. Same family as the D16 varlen
// C2/C3 (inner[1:3] is the BE16 length, the trailing u32 sits OUTSIDE
// it = the reliable seq, NOT a char index - ORIG never reads it as one).
// The bare 0xC0 base.login re-check (md5,ekey,key) has no [lenBE16]
// prefix and returns ok=false. Wire form: live 48B gate.log
// 2026-12-21 07:59:30; routing semantics: ORIG decompile (tw2gate.exe
// 0x9469e0 dispatcher -> 0x954820 onAccountLogin, see case 0xC0).
func parseWrappedLoginToken(inner []byte) (string, bool) {
	if len(inner) < 6 || inner[1] != 0x00 || inner[2] == 0x00 {
		return "", false
	}
	tokLen := int(binary.BigEndian.Uint16(inner[1:3]))
	if tokLen <= 0 || 3+tokLen > len(inner) {
		return "", false
	}
	// the live 48B frame carries [20][md5 32B][00 00] with the BE16 len
	// covering all 35B - strip the trailing NUL pad AND the leading blank
	// before use: ORIG stores the credential over the bare md5hex body
	// (sfB11a recipe MATCH md5hex(acct), " md5hex" does NOT match), so the
	// leading space is a client frame marker, not part of the digest.
	tok := strings.TrimRight(string(inner[3:3+tokLen]), "\x00")
	tok = strings.TrimPrefix(tok, " ")
	return tok, true
}

// onWrappedLoginSelect (D18r1) is REVOKED: the token-verify+char-index
// select was an inference, contradicted by ORIG decompile (tw2gate.exe
// 0x9469e0 dispatcher + 0x954820 onAccountLogin, 2026-12-21): 0xC0 is a
// login token frame -> onAccountLogin -> BuildLoginStatus/sendCharacterList;
// the client then issues the real select (0xC3). See case 0xC0 above.
// onCreateRoleWrapped: 0xC2 createRole [nameLen][GBK name][rest 9B] -> loginReply(2, created).
// rest layout (dial2 tx2_create_wire.py, CreateCharDialog 779e03c4.py:1694):
//
//	[0] sex (1男/2女) [1] face [2:6] scale f32 LE [6] hair [7] hairColor [8] birthplace
//
// No school picker exists in the create UI => school is always SCHOOL_ROOKIE=9.
func (s *Server) onCreateRoleWrapped(sess *session.Session, body []byte) {
	// D4-DEBUG: raw C2 body hex to pin the create-name wire layout.
	slog.Printf("createRole DEBUG body=%d hex=% x", len(body), body[:min(len(body), 48)])
	nameRaw, rest := parseNameLen(body)
	// m0v12 real client (tcpdump 2026-12-20 18:04:10): create-confirm sends
	// [c2][00][00 00 00] — nameLen=0 plus 3 NUL pad bytes. parseNameLen's
	// tail fallback turned those NULs into a 3-byte "\x00\x00\x00" name,
	// which slipped past the =="" guard, CREATED an empty-name char and
	// drew 0080(2)+0082 rows — the poison loop's fuel (m0v12: 134 slots in
	// 15s, then blank C3 matched an empty char and crash-followed). ORIG
	// truth (capture/orig-zerochar-d3z1): a blank-name C2 draws ONLY the
	// 9c01 ack — no 0080, no char, no charlist re-push.
	if nameRaw == "" || isBlankWireName([]byte(nameRaw)) {
		// D3 zero-char (ORIG live 2026-12-20, capture/orig-zerochar-d3z1):
		// an empty-name createRole draws ONLY the 9c01 ack — ORIG sends no
		// 0080 loginReply, creates nothing, and does not re-push the
		// charlist. loginReply(3) drives the client's REPLY_KEY_ERROR branch
		// (clears _proxyKey, pk-b0629fbb) and re-arms its auto-create loop
		// (M0 pk-0f5d8b3f: 982 empty C2 -> C0000005). ORIG-parity: silence.
		slog.Printf("createRole: account=%q EMPTY name dropped (no reply, ORIG-parity)", sess.Account)
		return
	}
	// D9r2: post-entry createRole polls draw SILENCE. The real client
	// repeats the create frame every ~60ms while loading; every 0080 reply
	// re-arms its auto-create FSM (D3/m0v12 evidence: "REPLY re-arms the
	// loop") and the 60ms fail + light-switch burst kept the loader at
	// "正在进入游戏服务器" forever (m0v33 hold). ORIG t10 has no such
	// exchange after fr010.
	if sess.PreEntryDone && sess.AvatarID != 0 {
		slog.Printf("createRole: account=%q post-entry create-poll dropped (silence, D9r2)", sess.Account)
		return
	}
	// Store the name as proper UTF-8 (decoded from the client's GBK bytes);
	// NameHex keeps the raw wire GBK bytes for the 0082/0081/prop channels.
	nameU := textenc.DecodeGBK([]byte(nameRaw))
	chars, _ := s.Store.ListCharacters(sess.Account)
	for _, ch := range chars {
		if ch.Name == nameU {
			// D4-G (m0v17 19:13:21-22): the client retries createRole until an
			// acceptable reply arrives; without a collision check "m0p11" was
			// created on slots 1,2,3,... ORIG rejects via onCreateCharacter.func1
			// 0x965200 BuildLoginStatus(1, code, GBK msg) — same reply the store
			// error path already sends.
			slog.Printf("createRole: account=%q name=%q DUPLICATE rejected", sess.Account, nameU)
			s.rawSend(sess, mercCreateFail(nameU))
			return
		}
	}
	slot := len(chars) + 1
	sex, face, hair, hairColor, birthplace := 1, 0, 0, 0, 1
	scale := float32(1.0)
	// D15 (go.exe ground truth 2026-12-20, /tmp/goexe-map1.log d11x): the real
	// client's C2 tail after the name is [sex][face][hair][hairColor][scale
	// f32 LE]... and go.exe stores PHYSIQUE = [school] + tail[0:8] VERBATIM:
	// d11x C2 tail 01 00 00 00 00 00 80 3f ... -> tw2.db characters.physique
	// = 09010000000000803f -> world-entry 0007 体格 verbatim (client PLAYS on
	// those bytes). No clamp, no reorder.
	physRaw := []byte(nil)
	if len(rest) >= 9 {
		if rest[0] == 1 || rest[0] == 2 {
			sex = int(rest[0])
		}
		face = int(rest[1])
		scale = math.Float32frombits(binary.LittleEndian.Uint32(rest[4:8]))
		hair = int(rest[2])
		hairColor = int(rest[3])
		// T10 dual-run: ORIG v1.0.106 stores the raw tail byte 8 and echoes
		// it verbatim as the 0082 final byte (origF sent final=0x3f from a
		// probe tail byte 0x3f). No 1..3 clamp — wire parity first.
		birthplace = int(rest[8])
		physRaw = make([]byte, 9)
		physRaw[0] = 9 // SCHOOL_ROOKIE, same as go.exe (体格原始[0]=9)
		copy(physRaw[1:], rest[:8])
	}
	lookHex, physHex := "", ""
	if physRaw != nil {
		// Appearance stays the all-zero 15B fresh-char blob (unchanged).
		lookHex = hex.EncodeToString(make([]byte, 15))
		physHex = hex.EncodeToString(physRaw)
	} else {
		lookHex, physHex = buildCharCreateBlob(sex, face, scale, hair, hairColor, 9)
	}
	c := &store.Character{
		Account:    sess.Account,
		Slot:       slot,
		Name:       nameU,
		NameHex:    hex.EncodeToString([]byte(nameRaw)),
		Level:      1,
		Appearance: lookHex,
		Physique:   physHex,
		School:     9, // SCHOOL_ROOKIE — no school selector in CreateCharDialog
		Birthplace: birthplace,
		BirthBP:    birthplace,
	}
	if err := s.Store.AddCharacter(c); err != nil {
		slog.Printf("createRole %q slot=%d: %v", nameU, slot, err)
		// G1 ③: ORIG create failure (onCreateCharacter.func1 0x965200)
		// replies BuildLoginStatus(1, code, GBK("角色创建失败："+name)) —
		// the [u32 1][flag][totalLen][msg] 0080 body, NOT the loginReply(3)
		// frame whose status=3 drives the client REPLY_KEY_ERROR branch
		// (pk-b0629fbb).
		s.rawSend(sess, mercCreateFail(nameU))
		return
	}
	sess.Selected = nameU
	s.Log.Infof("createRole: account=%q name=%q slot=%d id=%d look=%s phys=%s", sess.Account, nameU, slot, c.ID, lookHex, physHex)
	// D8 (m0v31 2026-12-20): ORIG origF fr010 answers create1 with the
	// 15B 9c01/03 channel ack [9c01][key][03][seq u32][00 00 01 01]
	// BEFORE the 0006/burst. Go never sent it; without it the client
	// create transaction never closes and it retries C2-with-name
	// forever (m0v31: ~15/s DUPLICATE-rejected loop).
	ck := sess.ChannelKey
	if ck == 0 {
		ck = sess.BaseSessionKey
	}
	if ck != 0 {
		// D9: the create-ack payload u32 is 0 in BOTH ORIG captures
		// (t10 origF fr010, shop F0013) regardless of session age — a result
		// field (0=OK), not the channel counter. Go wrote B801ChanCtr
		// (m0v32: 328), an error-code-looking value that can keep the
		// client's create transaction open (post-entry c2-with-name poll).
		s.chanSeqSend(sess, chanFrame(ck, 0x03, append(u32le(0), 0x00, 0x00, 0x01, 0x01)))
		slog.Printf("createAck 9c01/03 seq=0 account=%q", sess.Account)
	}
	_ = nameRaw
	if slot == 1 {
		// T10 dual-run (ORIG v1.0.106 origF frames 010-021): FIRST create
		// runs the full auth+charlist+world-entry burst:
		//   0006 account entity | 0080 createOK |
		//   0082 charDetail | 0081 charCount | 0080 flag=2 | 0005 RESET |
		//   0006 player | 0008 spaceData | 0008 Tod | 0007 CCP | 0080 flag=6 | AoI
		// (the 9c01 name ack rides onB8Channel — ORIG live capture
		// 2026-12-18 shows exactly ONE 9c01 ack per create.)
		if !sess.SentAccountEntity {
			sess.SentAccountEntity = true
			accBody := append(u32le(1), u16le(2)...)
			s.rawSend(sess, mercFrame(0x06, accBody))
			s.mu.Lock()
			s.avatarIDsInUse[1] = true
			s.mu.Unlock()
		}
		s.rawSend(sess, loginReplyFrame(1, 2, gbkCreateOK))
		// ORIG func2: create-resp carries ONLY the new char's 0082 row,
		// tail=0x3f (capture/orig-live-20261218 x3), not the whole list.
		// golden-1222: final byte = client create-tail byte 8 (rest[8]=01
		// -> 0082 final 01); probe tails carried 0x3f -> final 0x3f.
		s.rawSend(sess, mercFrame(0x82, charlistDetailRowFinal(c, byte(c.Birthplace))))
		sess.C3DetailRowSent = true // selectCharacterImpl (auto-enter) must not re-push this row (obs-9da78db double 0x82)
		s.sendCharCountRow(sess)
		s.rawSend(sess, mercLoginStatus(1, 2))
		// D11: the 0005 RESET moved into autoEnterAfterCreate's paced
		// schedule — ORIG live sends it +1.17s after the create-ack, not
		// with the charlist burst.
		// world entry: the char is immediately playable (ORIG auto-enter).
		s.selectCharacter(sess, nameU)
		return
	}
	// T10 dual-run (ORIG frame 531/532): later creates are light —
	// 0080 createOK + the charlist window; no world-entry re-push (the
	// player is already in-world from the first create).
	// D2 49b86a (2026-12-20): the ORIG create-resp window always carries
	// 0080 createOK -> 0082 charDetail -> 0081 count (orig_shop_world_entry.log
	// F0014-F0016), independent of slot. The slot>1 path skipped the 0082/0081
	// pair entirely (probe_49b86a C2 2/2 missing). Re-push via the existing
	// sendCharDetailRows/sendCharCountRow golden pattern (pk-0a51c41a G13:
	// rows carry entityID=1). In-world create-polls never reach here (D9r2
	// guard returns above), so per golden-1222 the session then AUTO-ENTERS
	// the new char: account "v" created its 5th char @C2=360.522 and ORIG
	// ran the full world entry @361.532 (0005 RESET, frames.json) —
	// slot>1 differs from slot==1 only in the leading account-entity frame.
	s.rawSend(sess, loginReplyFrame(1, 2, gbkCreateOK))
	// ORIG func2: create-resp carries ONLY the new char's 0082 row (tail 3f).
	s.rawSend(sess, mercFrame(0x82, charlistDetailRowFinal(c, byte(c.Birthplace))))
	s.sendCharCountRow(sess)
	// golden-1222: 0080 flag=2 @C2-rel 133 rides the charlist refresh burst
	s.rawSend(sess, mercLoginStatus(1, 2))
	s.selectCharacter(sess, nameU) // golden-1222 auto-enter (frames.json 360.522->361.532)
}

// buildCharCreateBlob builds the APPEARANCE_INFO 15B + PHYSIQUE_INFO 9B pair
// for a synthesized char (protocol.ParseCreateCharacter path — the real-client
// 0xC2 wrapped path stores go.exe-verbatim bytes, see onCreateRoleWrapped).
//
//	APPEARANCE_INFO = 5×u16 part ids (head, body, feet, handl, handr) + 5×u8 stars.
//	  Part ids index the client equip_data table (keys start at 2048); seeded with
//	  the same starter gear selectCharacter hands out (2196 head / 2197 body /
//	  2198 feet / 1089 right-hand weapon), stars 0.
//	PHYSIQUE_INFO 9B — golden-1222 world-entry byte order (frames.json
//	t=361.754 625B 0007 bytes 221..230 = 09 02 01 00 00 80 3f 00 02;
//	docs/fix-log-20261227-d7.md:10):
//	  [school][sex][face][scale f32 LE @3:7][hair][hairColor]. scale stored
//	  VERBATIM (1.0 = 0000803f) — no clamp (the C0000005 @0x849BB3 crash
//	  blamed on 0000803f was from an ORIG-era frame set). The d11x go.exe
//	  stored value 09010000000000803f is go.exe's VERBATIM copy of the
//	  client create tail ([sex][face][hair][hairColor][scale]) — NOT the
//	  shape the client consumes at world entry: chars stored in that order
//	  put the scale at 0007-tail bytes 227..230 instead of golden 225..228
//	  (char13/15 vs golden 625B diff, bytes 226..229) and stalled at 0%.
func buildCharCreateBlob(sex, face int, scale float32, hair, hairColor int, school int) (string, string) {
	// T10 dual-run (ORIG v1.0.106 origF 0082 frame 013): a freshly created
	// char carries an ALL-ZERO 15B APPEARANCE_INFO — no starter-gear part
	// ids. The 2196/2197/2198/1089 seeding was a go-re invention; the
	// original only hands out gear through the world-entry path.
	look := make([]byte, 15)
	// PHYSIQUE_INFO 9B, golden-1222 world-entry byte order (golden 625B 0007
	// bytes 221..230 = 09 02 01 00 00 80 3f 00 02): [school][sex][face]
	// [scale f32 LE @3:7][hair][hairColor]. The d11x go.exe stored value
	// 09010000000000803f is go.exe's verbatim copy of the client create
	// tail, not the world-entry shape the client consumes — byte-parity
	// target is the golden form (char11 ok vs char13/15 0% stall, tail diff
	// limited to bytes 226..229).
	phys := make([]byte, 9)
	phys[0] = byte(school & 0xff)
	phys[1] = byte(sex & 0xff)
	phys[2] = byte(face & 0xff)
	binary.LittleEndian.PutUint32(phys[3:7], math.Float32bits(scale))
	phys[7] = byte(hair & 0xff)
	phys[8] = byte(hairColor & 0xff)
	return hex.EncodeToString(look), hex.EncodeToString(phys)
}

// clampCreateScale REMOVED (D15): go.exe ground truth (d11x full world entry)
// stores the client scale verbatim — 1.0 stays 0000803f. The old 1.0→0.0
// mapping produced physique 090100000000000080, whose world-entry 0007 tail
// is the only 2-byte delta vs go.exe (D15 clean diff, tail[24]/[25]).

// isBlankWireName: zero-length or all-0x00 wire name — the poisoned
// client's selectCharacter("\x00") shape (M0 pk-0f5d8b3f).
func isBlankWireName(nameB []byte) bool {
	for _, b := range nameB {
		if b != 0 {
			return false
		}
	}
	return true
}

// onSelectCharWrapped: 0xC3 selectCharacter [nameLen][GBK name] -> loginReply(6) -> realEnter().
func onSelectCharWrapped(s *Server, sess *session.Session, body []byte) {
	nameB, _ := parseNameLen(body)
	// Wire name is raw GBK; stored names are UTF-8 since the GBK-decode fix.
	nameU := textenc.DecodeGBK([]byte(nameB))
	chars, _ := s.Store.ListCharacters(sess.Account)
	var found *store.Character
	for i := range chars {
		if chars[i].Name == nameU || chars[i].Name == nameB || chars[i].NameHex == hex.EncodeToString([]byte(nameB)) {
			found = chars[i]
			break
		}
	}
	if found == nil && len(chars) == 1 {
		// real tw2.exe client sends C3 with empty/zero name when its charlist
		// UI did not render the 0082 rows; with exactly one char, take it.
		found = chars[0]
		slog.Printf("selectCharacter: account=%q empty-name fallback -> %q", sess.Account, found.Name)
	}
	if found == nil {
		if isBlankWireName([]byte(nameB)) {
			// D3 zero-char (ORIG live 2026-12-20, capture/orig-zerochar-d3z1):
			// selectCharacter("\x00") draws only the 9c01 ack, NO 0080
			// loginReply (reply(3) = REPLY_KEY_ERROR branch, poisons the
			// client and re-arms the empty-name loop — pk-b0629fbb /
			// pk-0f5d8b3f). ORIG-parity: silence.
			slog.Printf("selectCharacter: account=%q BLANK name dropped (no reply, ORIG-parity)", sess.Account)
			return
		}
		s.rawSend(sess, loginReplyFrame(1, 3, gbkNoChar))
		slog.Printf("selectCharacter: account=%q name=%q NOT FOUND (%d chars)", sess.Account, nameB, len(chars))
		return
	}
	if s.c3DedupeSuppress(sess, found.ID) {
		return
	}
	if found.Name == sess.Selected || found.ID == sess.C3AcceptedID {
		// D16 (session :38998, 2026-12-22): D14 keyed on sess.Selected, but the
		// client's reliable b8 pump RESENDS the 48B varlen C0 during loading
		// (resend ctr increments 02->03) and every resend routes to
		// onAccountLogin, which wipes sess.Selected (ORIG 0xC0 charlist-stage
		// parity) every ~60ms. Result: C3 #1 sets Selected, the next C0
		// keepalive clears it, repeats sail past D14; once the entry bundle
		// completes (PreEntryDone=true) a late repeat lands in the T10 switch
		// branch and fires 3x(e5,e6,9801) trios -> e5 handler
		// vector<int>::insert corruption -> C0000005 @0x460CB3 (session
		// :38998, trios @19:02:43.505, client dead by 19:02:45.016). D16 keys
		// the guard on the accepted char DB id, which no path clears during a
		// session; same-char repeats stay silent across the whole entry.
		// D14 (session :60120, 2026-12-22): the same-char repeat guard must
		// hold on the COLD path too, not just the in-world T10 branch.
		// With PreEntryDone=false the 6 repeat C3s (0.53s apart, loading
		// retries) each re-ran the full cold entry - every repeat re-sent
		// the 0005 RESET mid-loading, churning the client loading FSM so
		// progress never passed ~30% and the client gave up (disconnect).
		// ORIG/golden-1222 parity: one C3 per entry; same-char repeats are
		// silence. A real re-select sends a DIFFERENT name and still passes.
		slog.Printf("selectCharacter(0xC3): account=%q name=%q same-char repeat -> silence (D14)", sess.Account, nameB)
		return
	}
	s.Log.Infof("selectCharacter(0xC3): account=%q name=%q id=%d level=%d -> loginReply(6) + world entry", sess.Account, nameB, found.ID, found.Level)
	chKey := sess.ChannelKey
	if chKey == 0 {
		chKey = sess.BaseSessionKey
	}
	nameGBK := []byte(nameB)
	if sess.PreEntryDone && sess.AvatarID != 0 {
		// D9r2: blank-name selects and repeats of the ALREADY-SELECTED char
		// are the client's 60ms keep-alive; ORIG draws silence (D3 zero-char
		// parity — replies re-arm the client FSM). The light switch fires
		// once per real UI action (origF fr688); replaying 9c01/98 +
		// 3×(e5,e6,9801) every 60ms held the loader (m0v33).
		if isBlankWireName([]byte(nameB)) || found.Name == sess.Selected {
			return
		}
		// T10 dual-run (ORIG origF frames 688-697): select while ALREADY
		// in-world (created chars auto-enter) is a light character switch:
		//   9c01/98 ack [02][0000][name][01]
		//   then 3× (e5 entity frame, e6 entity frame, 9801 kind ack):
		//     e5: [e5][00][08][02][u32 n=3+i][u32 entID=base+3i][name][01]
		//     e6: [e6][00][08][02][u32 n=6+2i][u32 entID=base+3i+1][name][01]
		//     9801: [98 01][key][kind=0x9b+3i][02][00 00]
		// No 0080 loginReply(6), no 0006/0008/0007 re-entry.
		s.chanSeqSend(sess, chanSelectAck(chKey, nameGBK))
		// ORIG origF fr689-697: e5/e6 entID = the frame OWN 0-based channel
		// counter (ent==chanseq byte-exact: fr689 665, fr696 672). 9801 kind
		// = counter mod 256 (fr691 ctr=667 kind=0x9b, fr694 ctr=670 kind=0x9e,
		// fr697 ctr=673 kind=0xa1). chanSeqSend increments B801ChanCtr after
		// each frame, so the frame about to be sent carries the current counter.
		for i := 0; i < 3; i++ {
			s.chanSeqSend(sess, chanEntFrame(chKey, 0xe5, uint32(3+i), sess.B801ChanCtr, nameGBK))
			s.chanSeqSend(sess, chanEntFrame(chKey, 0xe6, uint32(6+2*i), sess.B801ChanCtr, nameGBK))
			s.chanSeqSend(sess, chan98Frame(chKey, byte(sess.B801ChanCtr), 0x02))
		}
		// swap the live world entry to the newly selected char in place
		// (ORIG keeps the same world entity; the client re-reads look from
		// the e5/e6 pushes).
		s.worldMu.Lock()
		for _, e := range s.world {
			if e.Sess == sess {
				e.Name = found.Name
				e.NameHex = found.NameHex
				e.AppearanceHex = found.Appearance
				e.PhysiqueHex = found.Physique
				e.Level = found.Level
				e.School = found.School
			}
		}
		s.worldMu.Unlock()
		sess.Selected = found.Name
		sess.C3AcceptedID = found.ID
		return
	}
	// Cold select (relogin with existing chars, never created this session):
	// ORIG golden-1222 (real client, same-map select, t=361.532): C3 ack ->
	// bare 0005 RESET only; NO 0080 flag6 at select. flag6 rides the bundle
	// END (0007+flag6 at +222ms). The old immediate flag6 here plus the
	// paced bundle-end flag6 = double 0080 flag6 -> client loading FSM reset
	// mid-entry -> 0x460CB3 crash 0.34s after the 2nd flag6 (session 35459,
	// 06.648 + 09.394). D12r1 (2026-12-22).
	// CHARDUP (phantom dup, session :56565 2026-12-30): ORIG sends NO 0x82 on
	// a C3 select — orig_fresh_20261218.log:55-58 (C3 "ProbeChar" -> 9c01 ack
	// + bare 000500 only) and golden-1222 sniff.log (the create-completion
	// 0x82 at +360.655 is the session's LAST 0x82; the C3 at +361.338 draws
	// ack only). The old bind2/H3 select-time row appended a second same-name
	// card to the client's already-built charlist -> phantom duplicate at
	// world entry (DB has no dup row). Bind record [0x21] is satisfied by the
	// charlist-phase eid=1 rows (G13); the 0x491533 crash root cause was the
	// leaveAoI 6B short form (Lane 86, 53008242), not a missing select row.
	// Keep C3DetailRowSent=true so selectCharacterImpl skips its row too.
	sess.C3DetailRowSent = true
	s.sendClientInterfaceFixed(sess, 0x05, []byte{0})
	// B9 (audit/b9-2122): mark the immediate 0005 as already sent so
	// autoEnterAfterCreate skips its create-ack-paced (+1.17s) duplicate.
	sess.ColdEntryResetSent = true
	// D13 (0x460CB3 crash session :53496, 2026-12-22): set Selected NOW.
	// The cold path previously left Selected empty until the paced entry
	// finished, so the client ~0.56s repeat C3s (loading-state retries;
	// real client sends ONE C3 in golden-1222) sailed past the
	// found.Name == sess.Selected keepalive guard into the T10 switch
	// branch -> 4x 3(e5 n=3+i 31B, e6 n=6+2i, 9801) trios DURING loading
	// -> client e5 handler builds its entry vector from the inflated
	// count -> vector<int>::insert corruption -> C0000005 @0x460CB3.
	// ORIG parity: same-char repeats are keepalive = silence; a real
	// re-select while in world sends a DIFFERENT name and still passes.
	sess.Selected = found.Name
	sess.C3AcceptedID = found.ID
	s.selectCharacterFromC3Wrap(sess, found.Name)
}

func min16(a, b int) int {
	if a < b {
		return a
	}
	return b
}
