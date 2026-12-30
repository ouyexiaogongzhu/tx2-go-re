package protocol

// mail_down_golden_20261230_test.go — lane #51 mail-down-relay (2026-12-30).
//
// VERDICT: 9c op 0x99/0x9a are NOT mail downlink. The old-dial bitform
// (tx2_mail_wire.py S2C_MAIL=0x99 chat_to_mail(KEY_NAME,MESSAGE) /
// S2C_POST=0x9a chat_to_post) is invalidated by wire evidence:
//   - golden-session-1222 corpus: all 38 (0x99) + 98 (0x9a) frames parse as
//     [eid u32 LE][u8 len][GBK single string] — never the two-string form;
//   - ORIG mini client (tw2mini.exe, extract/pseudo-text/miniclient
//     Session.onServerIE/onChatIE): op 0x99 dispatches to onChatIE with
//     channel 「系統」 (g_8f572c), body [eid u32][str][optional speaker str];
//     op 0x9a has no handler (falls to the hex-dump default).
// Wire coverage already exists at base 0b6c7423 and is NOT rewritten here:
//   0x99 -> BuildChan99GbkNotice (builders_c.go, byte-exact tests in
//   builders_corpus_golden_test.go, 6 cases); 0x9a -> BuildStallLedger
//   (build_stall.go, shape test stall_ledger_d8_test.go vs shop-replay).
// This file adds the missing golden-session-1222 replay assertions for 0x9a
// (98 frames, corpus coverage gap: shop-replay covered only 25 frames).
// No mail builder is added on purpose — the mail classification is falsified
// and the def chat_to_mail/post/letter wire op ids remain
// NOT_ENOUGH_EVIDENCE (no two-string frame sample in any corpus).

import (
	"bytes"
	"encoding/binary"
	"testing"
)

// checkVarlenKeyed composes keyed 9c01 frame = [9c01][key][varlen][seq][echo][01]
// (chanWrapB801 replica for varlen_msg builders, cf. checkChanGolden) and
// requires byte-exact equality with the golden frame.
func checkVarlenKeyed(t *testing.T, name, golden string, varlen []byte) {
	t.Helper()
	g := hexBytes(golden)
	if len(g) < 19 || g[0] != 0x9c || g[1] != 0x01 || g[len(g)-1] != 0x01 {
		t.Fatalf("%s: not a keyed 9c01 data frame: len=%d", name, len(g))
	}
	if g[6] != varlen[0] {
		t.Fatalf("%s: mid=0x%02x want 0x%02x", name, varlen[0], g[6])
	}
	if int(binary.BigEndian.Uint16(varlen[1:3])) != int(binary.BigEndian.Uint16(g[7:9])) {
		t.Fatalf("%s: bodyLen %d want %d", name, binary.BigEndian.Uint16(varlen[1:3]), binary.BigEndian.Uint16(g[7:9]))
	}
	got := make([]byte, 0, len(g))
	got = append(got, 0x9c, 0x01)
	got = append(got, g[2:6]...)               // session key
	got = append(got, varlen...)               // [mid][BE16][body]
	got = append(got, g[len(g)-9:len(g)-1]...) // seq + echo
	got = append(got, 0x01)
	if !bytes.Equal(got, g) {
		t.Fatalf("%s: parity mismatch\n got %x\nwant %x", name, got, g)
	}
}

// TestMailDown9aGolden — 0x9a [9c01][key][9a][BE16][eid u32][u8 len][GBK][seq][echo][01]
// replayed byte-exact through BuildStallLedger; one case per golden-session
// frame-length class (corpus 98 frames / 49 unique).
func TestMailDown9aGolden(t *testing.T) {
	cases := []struct {
		name   string
		golden string
		call   func() []byte
	}{
		{
			name:   "op0x9a/52B/0",
			golden: "9c01ba853d8a9a0022020000001dc2f2cfc220c4beb9ad20a1c131a3acbba8b7d12032d2f83530cdada1a33b0900002e06000001",
			call: func() []byte {
				return BuildStallLedger(2, hexBytes("c2f2cfc220c4beb9ad20a1c131a3acbba8b7d12032d2f83530cdada1a3"))
			},
		},
		{
			name:   "op0x9a/51B/1",
			golden: "9c01ba853d8a9a0021020000001c2357bbf7d6d0c1cbc3dbb7e4a3acd4ecb3c9c1cb3134b5e3c9cbbaa6c20e0000fa09000001",
			call: func() []byte {
				return BuildStallLedger(2, hexBytes("2357bbf7d6d0c1cbc3dbb7e4a3acd4ecb3c9c1cb3134b5e3c9cbbaa6"))
			},
		},
		{
			name:   "op0x9a/58B/2",
			golden: "9c01ba853d8a9a002802000000232363464633333333c3dbb7e4bbf7d6d0c1cbc4e3a3acd4ecb3c9c1cb31b5e3c9cbbaa64b0f00001b0a000001",
			call: func() []byte {
				return BuildStallLedger(2, hexBytes("2363464633333333c3dbb7e4bbf7d6d0c1cbc4e3a3acd4ecb3c9c1cb31b5e3c9cbbaa6"))
			},
		},
		{
			name:   "op0x9a/37B/3",
			golden: "9c01ba853d8a9a0013020000000e2357c4e3bbf7b0dcc1cbc3dbb7e4c3100000940a000001",
			call:   func() []byte { return BuildStallLedger(2, hexBytes("2357c4e3bbf7b0dcc1cbc3dbb7e4")) },
		},
		{
			name:   "op0x9a/102B/4",
			golden: "9c01ba853d8a9a0054020000004f2359b5c8bcb6d2d120313020c8b4c9d0ceb4b0ddc8ebc3c5c5c9a3a8c7ebb5bdc3c5c5c9a1b8c8ebc3c5caa6b8b5a1b9b4a6b0ddcaa6a3a9236ea3acb1beb4ceb4f2b9d6beadd1e9203120ceb4bbf1c6100000940a000001",
			call: func() []byte {
				return BuildStallLedger(2, hexBytes("2359b5c8bcb6d2d120313020c8b4c9d0ceb4b0ddc8ebc3c5c5c9a3a8c7ebb5bdc3c5c5c9a1b8c8ebc3c5caa6b8b5a1b9b4a6b0ddcaa6a3a9236ea3acb1beb4ceb4f2b9d6beadd1e9203120ceb4bbf1"))
			},
		},
		{
			name:   "op0x9a/43B/5",
			golden: "9c01ba853d8a9a001902000000142363303044443030c4e3bbf1b5c3c1cbb7e4d5eb82110000df0a000001",
			call:   func() []byte { return BuildStallLedger(2, hexBytes("2363303044443030c4e3bbf1b5c3c1cbb7e4d5eb")) },
		},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			checkVarlenKeyed(t, tc.name, tc.golden, tc.call())
		})
	}
}
