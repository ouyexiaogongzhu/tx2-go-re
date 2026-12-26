package server

// 9c01 op classification regression (2026-12-25): only the 15B rolling ack
// (byte[14]==0x01) is "0x9c01(ack)"; other 9c01 frames are classified by
// their inner op byte pkt[6] and must not print ctr/echo. The three non-ack
// hexes are verbatim from run/framelog-c0ack.log (sid=50132, 23:35:29.889,
// previously mislabelled op=0x9c01(ack) ctr=806331148 echo=2035200 etc.).

import (
	"encoding/hex"
	"strings"
	"testing"
)

func TestFrameOp9c01Table(t *testing.T) {
	cases := []struct {
		name     string
		hex      string
		wantOp   string
		badSubs  []string
		goodSubs []string
	}{
		{
			// 21B enterAoI inner frame (previously ctr=806331148 echo=2035200)
			name:     "21B-enterAoI",
			hex:      "9c01cd67d3640ca30f30000e1f0000004800000001",
			wantOp:   "0x9c01/0x0c(enterAoI)",
			badSubs:  []string{"0x9c01(ack)", "ctr=", "echo="},
			goodSubs: []string{"key=64d367cd"},
		},
		{
			// 50B createEntity inner frame (log n=63, prefix 9c 01 cd 67 d3 64 0a 00 20 02…)
			name:     "50B-createEntity",
			hex:      "9c01cd67d3640a002002002000770000e09944d7a32c4100a0e1c4000000020006c2d2d4e1b8da01001e0000004800000001",
			wantOp:   "0x9c01/0x0a(createEntity)",
			badSubs:  []string{"0x9c01(ack)", "ctr=", "echo="},
			goodSubs: []string{"key=64d367cd"},
		},
		{
			// 51B createEntity inner frame (log n=62)
			name:     "51B-createEntity",
			hex:      "9c01cd67d3640a0021a20f30001300cd4ca8c39a999d419aa102450000400300a20f0104d4c6d0f902001d0000004800000001",
			wantOp:   "0x9c01/0x0a(createEntity)",
			badSubs:  []string{"0x9c01(ack)", "ctr=", "echo="},
			goodSubs: []string{"key=64d367cd"},
		},
		{
			// real rolling ack: 15B and byte[14]==0x01
			name:    "15B-ack",
			hex:     "9c01cd67d364040000000200000001",
			wantOp:  "0x9c01(ack)",
			badSubs: []string{"0x9c01/"},
			goodSubs: []string{"ctr=4", "echo=2", "key=64d367cd"},
		},
		{
			// 15B but flag byte!=0x01 -> not an ack; classify by pkt[6]
			name:    "15B-flag0-not-ack",
			hex:     "9c01cd67d3640c0000000000000000",
			wantOp:  "0x9c01/0x0c(enterAoI)",
			badSubs: []string{"0x9c01(ack)", "ctr=", "echo="},
		},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			pkt, err := hex.DecodeString(tc.hex)
			if err != nil {
				t.Fatalf("hex: %v", err)
			}
			if got := frameOp(pkt); got != tc.wantOp {
				t.Fatalf("frameOp=%q; want %q", got, tc.wantOp)
			}
			sess := newFrameTestSession("127.0.0.1:50132")
			sess.TxN = 1
			got := framePrefix(sess, "tx", "synth", "", pkt, 0)
			t.Logf("prefix: %s", got)
			if !strings.Contains(got, "op="+tc.wantOp) {
				t.Fatalf("prefix missing op=%s; got %s", tc.wantOp, got)
			}
			for _, b := range tc.badSubs {
				if strings.Contains(got, b) {
					t.Fatalf("prefix must omit %q; got %s", b, got)
				}
			}
			for _, g := range tc.goodSubs {
				if !strings.Contains(got, g) {
					t.Fatalf("prefix missing %q; got %s", g, got)
				}
			}
		})
	}
}
