package server

// PARITY-3 (fix/parity3, 2026-12-21): close the last 3 raw-wire dispatch
// MISSING rows (re/dispatch-parity.tsv 0xc4/0xd7/0xd8; pk-e61da359).
//
//	0xc4 -> ORIG onDisconnect 0x96a3a0      (server--__*Server.onDisconnect.c)
//	0xd7 -> ORIG friendTeleportAct 0x9f16a0, mode=0
//	0xd8 -> ORIG friendTeleportAct 0x9f16a0, mode=1
//
// Dispatch call shapes per re/decomp/tw2server/
// server.(_Server).onBaseAppPacketLocked__9502c0.c:571-573 (0xc4 -> (s,sess)
// only) and :927-939 (0xd7/0xd8 -> (s,sess,body,mode literal)).

import (
	"tx2/internal/config"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

// onDisconnectIE — ORIG bVar3==0xc4 -> onDisconnect 0x96a3a0: the client
// disconnect notice. ORIG order (decompile onDisconnect.c): log -> aoiLeave
// -> teamForget -> dropSessionLocked. MERGE-W3 reconciliation: the ported
// onDisconnect (D1 w4-d1-20261221) only persists role data (durable-save
// point) and stamps Sess.C0LogoutAt — world teardown moved to the
// c0LogoutTick grace sweep; the raw 0xc4 hard-disconnect path completes
// that teardown immediately (teamForget + freeEntry) and drops the session
// like ORIG's tail dropSessionLocked. TW2_C4_DISCONNECT=0 reverts to the
// old default-log behaviour (kill switch for harnesses that replay 0xc4).
func (s *Server) onDisconnectIE(sess *session.Session, body []byte) {
	if config.EnvInt("TW2_C4_DISCONNECT", 1) == 0 {
		slog.Printf("onDisconnectIE: disabled (TW2_C4_DISCONNECT=0) tag=%q", sessTag(sess))
		s.logUnknownIe(0xc4, len(body))
		return
	}
	s.onDisconnect(sess)
	if e := s.entryOfSession(sess); e != nil {
		// raw 0xc4 = hard disconnect: ORIG onDisconnect.c tears down
		// immediately; D1 grace sweep owns teardown for the logout path
		// only, so the 0xc4 path completes it here (teamForget +
		// freeEntry = aoiLeave + worldDelete + gridDrop).
		s.teamForget(e)
		s.freeEntry(e)
	}
	if sess != nil {
		s.dropSessionLocked(sess.Tag)
	}
}

// onFriendTeleport — ORIG bVar3==0xd7/0xd8 -> friendTeleportAct 0x9f16a0
// with mode literal 0/1 (pk-e61da359 dispatch shape,
// onBaseAppPacketLocked:927-939). Deep port (fix/friendparse) lives in
// server_friendtp.go: friendParseArg -> friendEntryOfArg -> friend-list
// scan -> dead/黄泉/天牢 gate -> friendTPItemGate(mode) -> friendTPCoolLeft
// -> loading gate -> friendTPBegin. The 0x05 client-interface ack below is
// the PARITY-3 stub's entry effect, kept until the friendTPBegin chain is
// ported (it then moves into friendTPBegin).
func (s *Server) onFriendTeleport(sess *session.Session, body []byte, mode uint8) {
	slog.Printf("onFriendTeleport: tag=%q mode=%d len=%d", sessTag(sess), mode, len(body))
	s.friendTeleportAct(sess, body, mode)
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
