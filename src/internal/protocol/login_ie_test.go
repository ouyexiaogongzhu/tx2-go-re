package protocol

import (
	"encoding/hex"
	"testing"
)

// Track S3 (v5.0 2026-12-20): login tail IE parse tests.
//
// Fixture provenance: tools/probe_orig_replay.out line 2, "[ 0.001] TX a1
// len=163" — the exact login frame tw2.exe sent 2026-12-18 00:28 (account
// "v", machine key E50622C4D7558), replayed against the ORIG gate.
//
// Expected values are pinned from three independent sources:
//   - extract/decompiled/protocol--ParseLoginRequest.c (222-line zword
//     pseudocode: header field order + which StripTail tail fields land
//     in which LoginRequest field),
//   - extract/decompiled/mercury--StripTail.c (tail IE layout: frag 8B,
//     acks n*4+count, seq u32 — all read from the END of the packet),
//   - the ORIG a4ff loginReply echoing [4:8] LE = 0xf8cb as reqID
//     (probe_orig_replay.out line 3) — wire-confirms RequestID=le32@4:8.

const a1Replay163Hex = "a1000093cbf8000000002276000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000453530363232433444373535380000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000000010483e441b288b5cc2f6ec2ab083066b52010001000000"

func mustA1Replay(t *testing.T) []byte {
	raw, err := hex.DecodeString(a1Replay163Hex)
	if err != nil {
		t.Fatalf("fixture hex: %v", err)
	}
	if len(raw) != 163 {
		t.Fatalf("fixture len = %d, want 163", len(raw))
	}
	return raw
}

// TestParseLoginRequest_IEFields asserts every login IE field by NAME,
// TYPE and WIRE ORDER against the ORIG replay frame. Order below is the
// decompile store order (protocol--ParseLoginRequest.c), i.e. the
// recovered LoginRequest struct layout (types-tw2gate.json GoReSym):
//
//	Flags u8 @0 | MsgID u8 @1 | Declared int = be16@[2:4] |
//	RequestID u32 = le32@[4:8] | HasRequestID = true |
//	NextOffset int = le16@[8:10] | [tail IE] HasSeq = tail.F2C |
//	Seq u32 = tail.F28 | AckCount int = tail.F8 | Acks []u32 |
//	AccountWidth int = u8@[10] | Account GBK string | AccountHex |
//	Tail []u8 = data[11+AccountWidth:]
func TestParseLoginRequest_IEFields(t *testing.T) {
	raw := mustA1Replay(t)
	p := ParseLoginRequest(raw)

	if p.Error != "" {
		t.Fatalf("Error = %q, want empty", p.Error)
	}
	if p.ErrCode != 0 {
		t.Fatalf("ErrCode = %d, want 0", p.ErrCode)
	}
	if p.Flags != 0xa1 {
		t.Errorf("Flags @0 = 0x%02x, want 0xa1 (mercury flags byte, seq bit set)", p.Flags)
	}
	if p.MsgID != 0x00 {
		t.Errorf("MsgID @1 = 0x%02x, want 0x00", p.MsgID)
	}
	if p.Declared != 0x0093 {
		t.Errorf("Declared = %d, want 147 (be16 @2:4, account block width)", p.Declared)
	}
	if p.RequestID != 0x0000f8cb {
		t.Errorf("RequestID = %d, want 63691 (le32 @4:8; ORIG a4ff reply echoes it)", p.RequestID)
	}
	if !p.HasRequestID {
		t.Errorf("HasRequestID = false, want true (decompile stores 1 unconditionally)")
	}
	if p.NextOffset != 0 {
		t.Errorf("NextOffset = %d, want 0 (le16 @8:10)", p.NextOffset)
	}
	// tail IE fields (from mercury StripTail descriptor)
	if !p.HasSeq {
		t.Errorf("HasSeq = false, want true (tail IE flags 0xa1 has seq bit 0x80)")
	}
	if p.Seq != 1 {
		t.Errorf("Seq = %d, want 1 (u32 LE, last 4 bytes of the 163B frame)", p.Seq)
	}
	if p.AckCount != 0 {
		t.Errorf("AckCount = %d, want 0 (no 0x04 ack bit in flags 0xa1)", p.AckCount)
	}
	if len(p.Acks) != 0 {
		t.Errorf("Acks = %v, want empty", p.Acks)
	}
	if p.AccountWidth != 34 {
		t.Errorf("AccountWidth = %d, want 34 (u8 @10, tail account-block length)", p.AccountWidth)
	}
	if p.Account != "v" {
		t.Errorf("Account = %q, want %q", p.Account, "v")
	}
	if p.AccountHex != "76" {
		t.Errorf("AccountHex = %q, want 76", p.AccountHex)
	}
	if len(p.Tail) != 163-11-34 {
		t.Errorf("Tail len = %d, want 118 (data[11+34:])", len(p.Tail))
	}
	if string(p.Tail[30:43]) != "E50622C4D7558" {
		t.Errorf("Tail machine key = %q, want E50622C4D7558", p.Tail[30:43])
	}
}

// TestStripTail_TailIEFields asserts the tail descriptor itself: field
// names/types/order per mercury--StripTail.c struct s_7ee320 (flags u8,
// ackCount @0x08, acks slice @0x10/18/20, seq u32 @0x28, hasSeq u8 @0x2c).
func TestStripTail_TailIEFields(t *testing.T) {
	raw := mustA1Replay(t)
	h, err := StripTail(raw)
	if err != nil {
		t.Fatalf("StripTail: %v", err)
	}
	if h.F2C != 1 {
		t.Errorf("F2C (hasSeq) = %d, want 1", h.F2C)
	}
	if h.F28 != 1 {
		t.Errorf("F28 (seq u32) = %d, want 1", h.F28)
	}
	if h.F8 != 0 {
		t.Errorf("F8 (ackCount) = %d, want 0", h.F8)
	}
	if h.F18 != 0 || h.F20 != 0 {
		t.Errorf("F18/F20 (acks len/cap) = %d/%d, want 0/0", h.F18, h.F20)
	}
}

// TestStripTail_AcksOrderAndType pins the acks IE: count byte is the LAST
// byte, the n acks precede it as u32 LE, seq u32 precedes the ack block
// (decompile order: frag 8B, then acks, then seq — all from the end).
func TestStripTail_AcksOrderAndType(t *testing.T) {
	// flags 0x84 (seq+acks), body 4B, seq=7, acks [9, 8] on the wire
	// (first appended ack 9) — count byte 2 last.
	raw := []byte{
		0x84, 0xde, 0xad, 0xbe, 0xef, // flags + 4B body
		0x07, 0x00, 0x00, 0x00, // seq u32 LE = 7
		0x09, 0x00, 0x00, 0x00, // ack[0] = 9
		0x08, 0x00, 0x00, 0x00, // ack[1] = 8
		0x02, // ackCount = 2
	}
	h, err := StripTail(raw)
	if err != nil {
		t.Fatalf("StripTail: %v", err)
	}
	if h.F8 != 2 {
		t.Errorf("F8 (ackCount) = %d, want 2", h.F8)
	}
	if h.F18 != 2 || h.F20 != 2 {
		t.Errorf("F18/F20 = %d/%d, want 2/2", h.F18, h.F20)
	}
	if h.F28 != 7 {
		t.Errorf("F28 (seq) = %d, want 7", h.F28)
	}
	if h.F2C != 1 {
		t.Errorf("F2C (hasSeq) = %d, want 1", h.F2C)
	}
	if len(h.Acks) != 2 || h.Acks[0] != 9 || h.Acks[1] != 8 {
		t.Errorf("Acks = %v, want [9 8] (wire order preserved)", h.Acks)
	}
	p := ParseLoginRequest(raw)
	if p.AckCount != 2 || len(p.Acks) != 2 || p.Acks[0] != 9 || p.Acks[1] != 8 {
		t.Errorf("login IE AckCount/Acks = %d %v, want 2 [9 8]", p.AckCount, p.Acks)
	}
	if !p.HasSeq || p.Seq != 7 {
		t.Errorf("login IE HasSeq/Seq = %v/%d, want true/7", p.HasSeq, p.Seq)
	}
}

// TestStripTail_ReservedFlag mirrors the decompile: flags&0x02 is
// unsupported and must error, not panic or silently pass.
func TestStripTail_ReservedFlag(t *testing.T) {
	raw := mustA1Replay(t)
	raw[0] = 0xa3 // seq bit + reserved 0x02 bit
	if h, err := StripTail(raw); err == nil {
		t.Fatalf("StripTail flags 0xa3: err = nil, h = %+v; want reserved-flag error", h)
	}
}
