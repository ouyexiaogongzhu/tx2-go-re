package server

// B8 pk-b6fb6cf2: defensive TW2_C3_DEDUPE for rapid duplicate 0xC3 selects.

import (
	"encoding/hex"
	"net"
	"path/filepath"
	"strings"

	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/store"
)

func c3DedupeTestHarness(t *testing.T) (*Server, *session.Session, *net.UDPConn) {
	t.Helper()
	st, err := store.New(nil, filepath.Join(t.TempDir(), "c3dedupe.db"), "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	t.Cleanup(func() { st.Close() })
	name := "C3DedupeChar"
	c := &store.Character{Account: "dedupe", Name: name, NameHex: hex.EncodeToString([]byte(name)), Level: 1, ID: 42}
	if err := st.AddCharacter(c); err != nil {
		t.Fatalf("AddCharacter: %v", err)
	}

	rx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("rx bind: %v", err)
	}
	t.Cleanup(func() { rx.Close() })
	tx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: 0})
	if err != nil {
		t.Fatalf("tx bind: %v", err)
	}
	t.Cleanup(func() { tx.Close() })

	s := New(st, &logg.Logger{})
	s.loginSock = tx
	sess := session.New(&logg.Logger{}, 1)
	sess.Account = "dedupe"
	sess.LoginPeer = rx.LocalAddr().(*net.UDPAddr)
	sess.ChannelKey = 0x12345678
	return s, sess, rx
}

func c3SelectBody(name string) []byte {
	return append([]byte{byte(len(name))}, name...)
}

func c3DrainLoginReply80(t *testing.T, rx *net.UDPConn) int {
	t.Helper()
	return crashCount(crashDrainMercury(t, rx), 0x80)
}

func c3FireSelect(s *Server, sess *session.Session, name string) {
	onSelectCharWrapped(s, sess, c3SelectBody(name))
}

// TestC3DedupeFlagOffFiveSelects: TW2_C3_DEDUPE off — the flag only gates
// the burst-suppress fast path; the D14/D16 same-char guard (sess.Selected +
// C3AcceptedID, pk-91a23862 family) still folds five same-char selects into
// exactly ONE entry. Assertion aligned 2026-12-22 (parity-audit): flag6 no
// longer replies at select — it rides the paced bundle end (+222ms, D12r1
// golden-1222 anchor), so the drain polls the paced window.
func TestC3DedupeFlagOffFiveSelects(t *testing.T) {
	t.Setenv("TW2_C3_DEDUPE", "0")
	t.Setenv("TW2_C3_DEDUPE_MS", "500")
	logs := captureServerLogs(t)

	s, sess, rx := c3DedupeTestHarness(t)
	for i := 0; i < 5; i++ {
		c3FireSelect(s, sess, "C3DedupeChar")
	}
	// cold path: paced flag6 = resetAt(0)+222ms after the select (B9 marks
	// the immediate 0005; bundle rides resetAt+208/+222).
	n := 0
	for deadline := time.Now().Add(3 * time.Second); time.Now().Before(deadline); {
		n = c3DrainLoginReply80(t, rx)
		if n >= 1 {
			break
		}
		time.Sleep(50 * time.Millisecond)
	}
	if n != 1 {
		t.Fatalf("TW2_C3_DEDUPE off: want exactly 1 loginReply(80) (D14/D16 same-char guard), got %d", n)
	}
	if strings.Count(logs.String(), "TW2_C3_DEDUPE suppressed") != 0 {
		t.Fatalf("TW2_C3_DEDUPE off must not log suppression")
	}
}

// TestC3DedupeFlagOnSuppressesBurst: ON — 1 loginReply + 4 dedupe slog lines.
func TestC3DedupeFlagOnSuppressesBurst(t *testing.T) {
	t.Setenv("TW2_C3_DEDUPE", "1")
	t.Setenv("TW2_C3_DEDUPE_MS", "500")
	logs := captureServerLogs(t)

	s, sess, rx := c3DedupeTestHarness(t)
	for i := 0; i < 5; i++ {
		c3FireSelect(s, sess, "C3DedupeChar")
	}
	// flag6 rides the paced bundle end (+222ms, D12r1 golden-1222 anchor)
	// — poll the paced window instead of draining at once (parity-audit
	// 2026-12-22).
	n := 0
	for deadline := time.Now().Add(3 * time.Second); time.Now().Before(deadline); {
		n = c3DrainLoginReply80(t, rx)
		if n >= 1 {
			break
		}
		time.Sleep(50 * time.Millisecond)
	}
	if n != 1 {
		t.Fatalf("TW2_C3_DEDUPE on: want 1 loginReply(80), got %d", n)
	}
	if got := strings.Count(logs.String(), "TW2_C3_DEDUPE suppressed"); got != 4 {
		t.Fatalf("TW2_C3_DEDUPE on: want 4 suppress logs, got %d; logs=%q", got, logs.String())
	}
}

// TestC3DedupeWindowExpiry: after the window, a repeat C3 is accepted again.
func TestC3DedupeWindowExpiry(t *testing.T) {
	t.Setenv("TW2_C3_DEDUPE", "1")
	t.Setenv("TW2_C3_DEDUPE_MS", "100")
	logs := captureServerLogs(t)

	s, sess, rx := c3DedupeTestHarness(t)
	c3FireSelect(s, sess, "C3DedupeChar")
	c3FireSelect(s, sess, "C3DedupeChar")
	if strings.Count(logs.String(), "TW2_C3_DEDUPE suppressed") != 1 {
		t.Fatalf("pre-wait: want 1 suppress log, got logs=%q", logs.String())
	}

	time.Sleep(150 * time.Millisecond)
	// Clear D8 / pre-entry guard so the post-window select can cold-enter again.
	s.worldMu.Lock()
	for k, e := range s.world {
		if e.Sess == sess {
			delete(s.world, k)
		}
	}
	s.worldMu.Unlock()
	sess.PreEntryDone = false
	sess.AvatarID = 0
	sess.Selected = ""
	// D16: C3AcceptedID is wipe-proof for the session lifetime — a same-char
	// repeat is silence regardless of the dedupe window. Clear it here so
	// this test isolates the TW2_C3_DEDUPE_MS window specifically
	// (parity-audit 2026-12-22).
	sess.C3AcceptedID = 0

	prev := c3DrainLoginReply80(t, rx)
	c3FireSelect(s, sess, "C3DedupeChar")
	// paced flag6 (+222ms bundle end) — poll the paced window
	m := 0
	for deadline := time.Now().Add(3 * time.Second); time.Now().Before(deadline); {
		m = c3DrainLoginReply80(t, rx)
		if m >= 1 {
			break
		}
		time.Sleep(50 * time.Millisecond)
	}
	if m != 1 {
		t.Fatalf("post-window: want 1 new loginReply(80), got %d (had %d before)", m, prev)
	}
	if strings.Count(logs.String(), "TW2_C3_DEDUPE suppressed") != 1 {
		t.Fatalf("post-window select must not add suppress log; logs=%q", logs.String())
	}
}
