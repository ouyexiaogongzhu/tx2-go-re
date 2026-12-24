package protocol

// P2b-inbound fix ③ (branch fix/p2b-inbound, 2026-12-24): the task9 digest
// heuristic in ParseLoginRequest read a PHANTOM credential out of the golden
// a100 zero-pad tail — 28 NULs + 4 chars ("7aee"/"e506") — and fed it into
// Store.Login / EnsureAccountCredential for known accounts
// (server_login.go:80/:129). ORIG protocol--ParseLoginRequest.c stops at the
// account hex and NEVER reads the tail.
//
// Fix semantics: a real md5-hex digest segment never contains NUL bytes —
// any run of 4+ consecutive NULs in the 32-byte candidate disqualifies it.
// Deviation evidence: docs/audit/p2b-inbound-alignment-20261224.md §3 a100
// row + docs/fix-log-20261224-p2b-inbound-fix.md.

import (
	"encoding/binary"
	"testing"
)

// p2biFixA1Frame builds a 163B a1 login request in the buildLoginRequest
// (0x875640) mirror shape: op u16le 0x00a1, Declared be16 0x0093, requestID
// u32le @4, account width 0x22 @10, GBK account @11, zero-padded tail.
func p2biFixA1Frame(reqID uint32, account string) []byte {
	b := make([]byte, 163)
	b[0] = 0xa1
	b[1] = 0x00
	b[2] = 0x00
	b[3] = 0x93
	binary.LittleEndian.PutUint32(b[4:], reqID)
	b[10] = 0x22
	copy(b[11:], account)
	return b
}

// TestP2BIFix3PhantomDigestSuppressed: the golden phantom window sits at
// data[47:79] — after the heuristic skips the account ("v") + one NUL it
// lands on 28 NULs then the @75 token region ("7AEE..."), i.e. 28 NUL +
// 4 chars. The guard must yield NO digest (PwdDigest == "").
func TestP2BIFix3PhantomDigestSuppressed(t *testing.T) {
	b := p2biFixA1Frame(0x5294, "v")
	copy(b[75:], "7AEE64C718ED8B") // per-frame ASCII token @75 (golden shape)
	lr := ParseLoginRequest(b)
	if lr == nil || lr.Error != "" {
		t.Fatalf("parse: %+v", lr)
	}
	if lr.PwdDigest != "" {
		t.Errorf("PwdDigest %q, want \"\" — a 28-NUL+4-char tail is not a credential (consecutive-NUL guard)", lr.PwdDigest)
	}
}

// TestP2BIFix3AllNulDigestSuppressed: the sfB11 all-32-NUL case (previous
// special case) stays suppressed — now via the same run-of-4 guard.
func TestP2BIFix3AllNulDigestSuppressed(t *testing.T) {
	b := p2biFixA1Frame(0x5296, "v") // data[47:79] all NUL already
	lr := ParseLoginRequest(b)
	if lr == nil || lr.Error != "" {
		t.Fatalf("parse: %+v", lr)
	}
	if lr.PwdDigest != "" {
		t.Errorf("PwdDigest %q, want \"\" (32 NULs is no digest)", lr.PwdDigest)
	}
}

// TestP2BIFix3RealDigestStillAccepted: a typed-password a1 (task9 form)
// carries 32 hex chars right after the account's single NUL separator — the
// guard must not reject a credential with no NUL run. Read position per the
// heuristic: rest = tail after account, skip one leading NUL, take 32.
func TestP2BIFix3RealDigestStillAccepted(t *testing.T) {
	b := p2biFixA1Frame(0x5295, "v")
	const md5hex = "d41d8cd98f00b204e9800998ecf8427e"
	copy(b[47:], md5hex)
	lr := ParseLoginRequest(b)
	if lr == nil || lr.Error != "" {
		t.Fatalf("parse: %+v", lr)
	}
	if lr.PwdDigest != md5hex {
		t.Errorf("PwdDigest %q, want %q — typed-password a1 must keep parsing", lr.PwdDigest, md5hex)
	}
}
