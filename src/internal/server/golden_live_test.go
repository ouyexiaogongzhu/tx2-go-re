package server

// Gate-3 golden live-frame tests (W3 2026-12-21, anti-onion track A):
// pin the REAL captured tw2.exe frames extracted from the framelog by
// tools/golden_capture.py into capture/golden/*.json.
//
//   D18  48B varlen 0xC0 login token — live tw2.exe 2026-12-21T07:59:30,
//        peer 192.168.100.183:48419 (account v, D18r2 session). ORIG
//        0x9469e0 routes varlen 0xC0 → onAccountLogin (0x954820).
//   D16  varlen 0xC3 selectCharacter — live tw2.exe 2026-12-19T20:48:58,
//        peer 192.168.100.183:48956 (account v, name ProbeChar).
//
// These are byte-exact live frames (unlike the derived fixtures in
// d18_c0_login_select_test.go): if the b801 parse path ever mutates the
// varlen shape it handled before (D16/D17/D18 onion root cause), these
// tests go red. tools/replay_golden.py additionally replays the full
// captured session against a live cluster and asserts the response frame
// sequence (run on 235: python3 tools/replay_golden.py capture/golden/…).

import (
	"encoding/hex"
	"encoding/json"
	"os"
	"path/filepath"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/store"
)

type goldenFrameDoc struct {
	Name     string   `json:"name"`
	Kind     string   `json:"kind"`
	Hex      string   `json:"hex"`
	Account  string   `json:"account"`
	Peer     string   `json:"peer"`
	Captured string   `json:"captured"`
	Expect   []string `json:"expect"`
}

func loadGoldenFrame(t *testing.T, file string) goldenFrameDoc {
	t.Helper()
	root, err := filepath.Abs("../../..")
	if err != nil {
		t.Fatal(err)
	}
	b, err := os.ReadFile(filepath.Join(root, "capture", "golden", file))
	if err != nil {
		t.Fatalf("golden capture missing (run tools/golden_capture.py): %v", err)
	}
	var d goldenFrameDoc
	if err := json.Unmarshal(b, &d); err != nil {
		t.Fatalf("golden json: %v", err)
	}
	if d.Kind != "frame" || d.Hex == "" {
		t.Fatalf("%s: not a frame doc (kind=%q hex=%d bytes)", file, d.Kind, len(d.Hex)/2)
	}
	return d
}

func goldenTestStore(t *testing.T, account string, names []string) *store.Store {
	t.Helper()
	st, err := store.New(nil, filepath.Join(t.TempDir(), "golden.db"), "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	t.Cleanup(func() { st.Close() })
	for _, n := range names {
		c := &store.Character{Account: account, Name: n, NameHex: hex.EncodeToString([]byte(n)), Level: 1}
		if err := st.AddCharacter(c); err != nil {
			t.Fatalf("AddCharacter %q: %v", n, err)
		}
	}
	return st
}

// TestD18GoldenLiveTokenFrame feeds the byte-exact 48B varlen 0xC0 token
// frame the real client sent at 2026-12-21T07:59:30 (D18r2) through the
// b801 channel path: it must run the onAccountLogin machine (charlist),
// never a select.
func TestD18GoldenLiveTokenFrame(t *testing.T) {
	doc := loadGoldenFrame(t, "d18-c0-login-v.json")
	frame, err := hex.DecodeString(doc.Hex)
	if err != nil {
		t.Fatal(err)
	}
	if len(frame) != 48 || frame[0] != 0xb8 || frame[1] != 0x01 || frame[6] != 0xc0 {
		t.Fatalf("golden d18 frame shape changed: len=%d b8=%v c0=%v", len(frame), frame[0] == 0xb8, frame[6] == 0xc0)
	}
	if doc.Account != "v" || doc.Peer != "192.168.100.183:48419" {
		t.Fatalf("golden d18 provenance drifted: account=%q peer=%q", doc.Account, doc.Peer)
	}
	st := goldenTestStore(t, doc.Account, []string{"G2P678625", "ProbeChar"})
	s := New(st, &logg.Logger{})
	sess := session.New(&logg.Logger{}, 1)
	sess.Account = doc.Account
	s.onB8Channel(sess, frame)
	if !sess.ActCodeOK || !sess.PwdOK {
		t.Fatalf("live 48B C0 token did not run onAccountLogin (ActCodeOK=%v PwdOK=%v)", sess.ActCodeOK, sess.PwdOK)
	}
	if !sess.SentCharList {
		t.Fatalf("live 48B C0 token did not push the charlist")
	}
	if sess.Selected != "" {
		t.Fatalf("live 48B C0 token must NOT select (Selected=%q)", sess.Selected)
	}
}

// TestD16GoldenLiveVarlenSelectFrame feeds the byte-exact varlen 0xC3
// select frame from the live 2026-12-19T20:48:58 session: it must select
// the named character for the session account.
func TestD16GoldenLiveVarlenSelectFrame(t *testing.T) {
	doc := loadGoldenFrame(t, "d16-c3-select-v.json")
	frame, err := hex.DecodeString(doc.Hex)
	if err != nil {
		t.Fatal(err)
	}
	if len(frame) < 9 || frame[0] != 0xb8 || frame[1] != 0x01 || frame[6] != 0xc3 {
		t.Fatalf("golden d16 frame shape changed: len=%d", len(frame))
	}
	nl := int(frame[7])
	if nl == 0 || 8+nl > len(frame) {
		t.Fatalf("golden d16 varlen u8 length bad: nl=%d frame=%d", nl, len(frame))
	}
	name := string(frame[8 : 8+nl])
	if doc.Account != "v" {
		t.Fatalf("golden d16 provenance drifted: account=%q", doc.Account)
	}
	st := goldenTestStore(t, doc.Account, []string{name})
	s := New(st, &logg.Logger{})
	sess := session.New(&logg.Logger{}, 1)
	sess.Account = doc.Account
	s.onB8Channel(sess, frame)
	if sess.Selected != name {
		t.Fatalf("live varlen C3 did not select %q (Selected=%q)", name, sess.Selected)
	}
}
