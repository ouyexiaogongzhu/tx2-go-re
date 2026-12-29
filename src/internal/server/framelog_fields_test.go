package server

// frame-fields (2026-12-25, branch log/frame-fields) regression tests:
// per-frame field prefix parsing (golden-1222 0xC0 token 48B + 15B ack),
// resend dup counting, per-connection n, and the summary line shape.
// LOG ONLY — these exercise the prefix/accounting helpers, no wire bytes.

import (
	"encoding/hex"
	"strings"
	"testing"

	"tx2/internal/session"
)

// golden frames.json t=341.849 (capture/golden-session-1222/analysis):
// up 48B varlen pwd-token (channel key ba853d8a, tail seq=2) and the 15B
// reliable-channel ack it drew in the same ms (ctr=2 echo=2).
var (
	goldenToken48Hex = "b801ba853d8ac000232039653336363931396236373562643537303538666434363634323035643261000002000000"
	goldenAck15Hex   = "9c01ba853d8a020000000200000001"
)

func newFrameTestSession(tag string) *session.Session {
	return &session.Session{Tag: tag}
}

// TestFramePrefixGoldenTokenAndAck: op/seq/ctr/echo/key parse from the two
// golden frames; fields the frame cannot supply stay absent (never guessed).
func TestFramePrefixGoldenTokenAndAck(t *testing.T) {
	token, err := hex.DecodeString(goldenToken48Hex)
	if err != nil {
		t.Fatalf("token hex: %v", err)
	}
	ack, err := hex.DecodeString(goldenAck15Hex)
	if err != nil {
		t.Fatalf("ack hex: %v", err)
	}
	cases := []struct {
		name    string
		sess    *session.Session
		dir     string
		pkt     []byte
		origin  string
		want    []string
		absent  []string
	}{
		{
			name:  "golden-token-rx",
			sess:  func() *session.Session { s := newFrameTestSession("192.168.100.183:47940"); s.RxN = 1; return s }(),
			dir:   "rx",
			pkt:   token,
			origin: "unknown",
			want:  []string{"sid=47940", "n=1", "op=0xc0(token)", "seq=2", "key=8a3d85ba", "dir=rx origin=unknown mode=-"},
			absent: []string{
				"ctr=", "echo=", "eid=", "dup=", // ack/eid/resend fields have no source here
				"src=", // obs-l1: legacy src= label replaced by dir/origin/mode
			},
		},
		{
			name:  "golden-ack-tx",
			sess:  func() *session.Session { s := newFrameTestSession("192.168.100.183:47940"); s.TxN = 7; return s }(),
			dir:   "tx",
			pkt:   ack,
			origin: "synth",
			want:  []string{"sid=47940", "n=7", "op=0x9c01(ack)", "ctr=2", "echo=2", "key=8a3d85ba", "dir=tx origin=synth mode=-"},
			absent: []string{
				"seq=", "eid=", "dup=", "src=",
			},
		},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			got := framePrefix(tc.sess, tc.dir, tc.origin, "", tc.pkt, 0)
			t.Logf("prefix: %s", got)
			for _, w := range tc.want {
				if !strings.Contains(got, w) {
					t.Fatalf("prefix missing %q; got %s", w, got)
				}
			}
			for _, a := range tc.absent {
				if strings.Contains(got, a) {
					t.Fatalf("prefix must omit %q (field not derivable); got %s", a, got)
				}
			}
		})
	}
}

// TestFrameDupResendIncrements: the same frame received 3 times books
// dup=0 -> 1 -> 2, bumps DupTotal, and the prefix shows the resend count
// plus the per-connection n in lockstep (n=3 on the third).
func TestFrameDupResendIncrements(t *testing.T) {
	token, _ := hex.DecodeString(goldenToken48Hex)
	s := &Server{}
	sess := newFrameTestSession("192.168.100.183:47940")
	d1 := s.rxFrameAccount(sess, token)
	d2 := s.rxFrameAccount(sess, token)
	d3 := s.rxFrameAccount(sess, token)
	if d1 != 0 || d2 != 1 || d3 != 2 {
		t.Fatalf("dup counts = %d,%d,%d; want 0,1,2", d1, d2, d3)
	}
	if sess.DupTotal != 2 {
		t.Fatalf("DupTotal=%d; want 2", sess.DupTotal)
	}
	if sess.LastClientSeq != 2 {
		t.Fatalf("LastClientSeq=%d; want 2 (golden token tail seq)", sess.LastClientSeq)
	}
	got := framePrefix(sess, "rx", "unknown", "", token, d3)
	t.Logf("prefix: %s", got)
	if !strings.Contains(got, "dup=2") || !strings.Contains(got, "n=3") {
		t.Fatalf("prefix missing dup=2/n=3; got %s", got)
	}
	// a different frame must not inherit the resend count
	poll := append([]byte{0xb8, 0x01, 0xba, 0x85, 0x3d, 0x8a}, 0x2a, 0x00, 0x00, 0x00)
	if d := s.rxFrameAccount(sess, poll); d != 0 {
		t.Fatalf("distinct frame dup=%d; want 0", d)
	}
}

// TestFrameSummaryLineFields: the 5s loop / disconnect line renders every
// field, unacked = LastClientSeq - LastAckedClientSeq.
func TestFrameSummaryLineFields(t *testing.T) {
	sess := newFrameTestSession("192.168.100.183:70001")
	sess.RxN = 3
	sess.TxN = 2
	sess.DupTotal = 2
	sess.LastClientSeq = 2
	sess.LastAckedClientSeq = 1
	sess.State = 5
	got := frameSummaryLine(sess)
	t.Logf("summary: %s", got)
	for _, w := range []string{"sess=70001", "rx=3", "tx=2", "dup=2", "unacked=1", "state=5"} {
		if !strings.Contains(got, w) {
			t.Fatalf("summary missing %q; got %s", w, got)
		}
	}
	// nil session must not panic
	if frameSummaryLine(nil) == "" {
		t.Fatal("nil-session summary empty")
	}
}

// TestFramePrefixMercuryEID: createEntity carries eid=; envelope/ack fields
// stay absent; op keeps the registry name.
func TestFramePrefixMercuryEID(t *testing.T) {
	pkt, _ := hex.DecodeString("000a00040d000000") // createEntity eid=13
	sess := newFrameTestSession("10.0.0.9:5555")
	sess.TxN = 11
	got := framePrefix(sess, "tx", "synth", "", pkt, 0)
	t.Logf("prefix: %s", got)
	for _, w := range []string{"sid=5555", "n=11", "op=0x0a(createEntity)", "eid=13", "dir=tx origin=synth mode=-"} {
		if !strings.Contains(got, w) {
			t.Fatalf("prefix missing %q; got %s", w, got)
		}
	}
	for _, a := range []string{"key=", "seq=", "ctr=", "echo=", "dup="} {
		if strings.Contains(got, a) {
			t.Fatalf("prefix must omit %q; got %s", a, got)
		}
	}
}
