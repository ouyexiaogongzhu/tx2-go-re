package server

import (
	"encoding/hex"
	"testing"
	"time"
)

// bind2 (VM build tw2-vm.exe md5 76b31ae4, crash 0xc0000005 @0x491533,
// sid=46961): own-player binding (client 0x490b90, caller 0x483270, record
// from 0x49c780) requires record[0x21]==1. Static chain (this build):
// LoginReplyHandler::handleMessage 0x48eb90 stores the FIRST byte of the
// 0x82 characterDetail stream into record[0x21] (mov [edi+0x21],al) and
// then requires >=0x14 more bytes (cmp eax,0x14; jl "unexpected size");
// the 0x82 body starts with the entityID u32 LE — rows carry eid=1
// (pk-0a51c41a G13), so [0x21]=1 only for eid=1 rows. On reply timeout
// 0x48c0f0 sets record[0x21]=2 and the pump 0x483190 hands the record to
// bind, which skips the copy path — [esi+0x1ddc] stays 0 and the first
// own-avatar client method (0xa6 npc dialog) crashes at 0x491533.
//
// ORIG selectCharacter (extract/decompiled pseudo-code, 1985 lines) sends
// exactly five frame classes and NEVER calls protocol.BuildCharacterDetail
// (0x82): rawSendQuiet 3B 0005 (line 333), BuildCreateBasePlayer (line 949),
// BuildSpaceData (line 985), BuildCellPlayerAttrStream (line 1522),
// BuildCellPlayerHeaderV (line 1840). The corpus has only three
// BuildCharacterDetail callers — selfcheck.checkProtocolVectors,
// onCreateCharacter.func2 and sendCharacterListNow — so the 0x82 row belongs
// to the CREATE response (server_login.go create paths), not the cold C3
// select. The earlier "send 0x82 before the 0005 RESET" bind2 mitigation
// is dropped: its bind-record assumption was never verified on the live
// client. Locks: a cold C3 select emits NO 0x82 characterDetail row, and
// the immediate 0005 RESET still fires.
func TestC3ColdSelectEmitsNo82DetailRow(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "probe", []string{"ProbeChar"}, 0xb106b184, 18)
	frame, _ := hex.DecodeString("b80184b106b1c30950726f626543686172")
	s.onB8Channel(sess, frame)
	buf := make([]byte, 65535)
	deadline := time.Now().Add(700 * time.Millisecond)
	saw82, saw05 := false, false
	for {
		rx.SetReadDeadline(deadline)
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		deadline = time.Now().Add(60 * time.Millisecond)
		b := buf[:n]
		if n >= 5 && b[0] == 0x00 && b[1] == 0x82 && b[4] == 0x01 {
			saw82 = true
		}
		if n >= 3 && b[0] == 0x00 && b[1] == 0x05 {
			saw05 = true
		}
	}
	if saw82 {
		t.Fatalf("cold C3 select emitted a 0x82 characterDetail row: ORIG selectCharacter never calls BuildCharacterDetail (its only callers are selfcheck.checkProtocolVectors, onCreateCharacter.func2, sendCharacterListNow) — 0x82 belongs to the create response only")
	}
	if !saw05 {
		t.Fatalf("cold C3 select emitted no 0005 RESET (immediate select-entry RESET)")
	}
}
