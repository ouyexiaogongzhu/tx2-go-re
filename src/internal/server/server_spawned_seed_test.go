package server

// T3 (D2 seeded-ledger) — reports/inworld-triage-monsters.md §5/§6:
// loadSpawnedOnce must seed the spawnedLive ledger (spawnedEnsureCombatRec),
// and a viewer within AoI radius (150m, aoiR2=22500) must receive the
// enter+create push on the next spawnedTick. Live symptom (2026-12-26 boot):
// "loadSpawned: 3253 monsters spawned" but "spawnedTick world=… live=0
// taken=0 pushed=0 swept=0" — the boot path never reached
// spawnedEnsureCombatRec, so the ledger stayed empty and nothing ever pushed.
//
// The seen-book bind below mirrors ORIG's push-time binder (the Go port
// has no production caller for spawnedSeenBookBindIfAbsent — spawnedTick
// gates the push on a non-empty seen snapshot, server_c2r2.go spawnedTick).

import (
	"encoding/json"
	"fmt"
	"net"
	"os"
	"path/filepath"
	"strings"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
	"tx2/internal/store"
)

func TestSpawnedSeedLedgerPushT3(t *testing.T) {
	// fixture dir must be lowercase: config.EnvStr lowercases the env value.
	dir, err := os.MkdirTemp("", "tw2spawned-")
	if err != nil {
		t.Fatalf("tmpdir: %v", err)
	}
	t.Cleanup(func() { os.RemoveAll(dir) })
	t.Setenv("TW2_SPAWNED_DIR", dir)
	fixture := map[string]any{
		"version": 6, "space": 1, "count": 1,
		"monsters": []map[string]any{{
			"space": 1, "x": 100.0, "y": 0.0, "z": 100.0,
			"anchorX": 100.0, "anchorZ": 100.0, "patrol": 0.0,
			"monsterNo": 10109, "name": "綠草精T3", "lv": 4, "prototype": 3001,
			"createdAt": "2026-12-26T00:00:00Z", "creator": "T3",
		}},
	}
	raw, _ := json.Marshal(fixture)
	if err := os.WriteFile(filepath.Join(dir, "spawned_1.json"), raw, 0o644); err != nil {
		t.Fatalf("fixture: %v", err)
	}

	logs := captureServerLogs(t)
	st, err := store.New(nil, filepath.Join(t.TempDir(), "seed.db"), "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	t.Cleanup(func() { st.Close() })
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
	sess.Account = "seedviewer"
	sess.LoginPeer = rx.LocalAddr().(*net.UDPAddr)
	// viewer at (0,0,0) space 1 — dist2 to the fixture spawn (100,0,100)
	// is 20000 <= aoiR2 22500 (150m). Keyless session: the enter/create
	// downlink is key0-shaped and the rawSend KEY0 GATE only arms on
	// keyed sessions.
	e := d20WorldEntry(s, sess)
	_ = e
	s.aoiR2 = 22500.0 // loadAoiRadius default

	s.loadSpawnedOnce()

	var m *monsterRec
	spawnedLiveMu.Lock()
	for _, rec := range spawnedLive {
		if rec != nil && rec.Name == "綠草精T3" {
			m = rec
		}
	}
	spawnedLiveMu.Unlock()

	// lane #52: the tick's push-time binder (spawnedSeenBookBindIfAbsent)
	// now has its production caller — no manual seed needed.
	s.spawnedTick()

	if m == nil {
		t.Fatalf("spawnedLive empty after loadSpawnedOnce (D2 seed missing); logs=%q", logs.String())
	}

	var got int
	buf := make([]byte, 65535)
	rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
	for {
		if _, _, err := rx.ReadFromUDP(buf); err != nil {
			break
		}
		got++
		rx.SetReadDeadline(time.Now().Add(60 * time.Millisecond))
	}
	if got < 2 {
		t.Fatalf("viewer got %d frames, want >=2 (enter+create); logs=%q", got, logs.String())
	}
	ls := logs.String()
	// spawnedPushTo's viewers= counts candidates (incl. the monster's own
	// world entry, Sess==nil, filtered in the send loop); the tick counter
	// pushed=1 is the precise green signal against the live live=0/pushed=0.
	if !strings.Contains(ls, "spawnedPushTo eid=") || !strings.Contains(ls, "pushed=1") {
		t.Fatalf("no spawnedPushTo/pushed=1; logs=%q", ls)
	}

	// bound tick: fresh==false -> no re-push, no extra frames.
	key := fmt.Sprintf("%d:%d", m.SpaceOf(), m.EID)
	n1 := countFrames(rx, buf)
	s.spawnedTick()
	if got := countFrames(rx, buf); got != n1 {
		t.Fatalf("bound tick re-pushed: frames %d -> %d", n1, got)
	}
	// viewer leaves AoI: zero delivery rolls the binding back (ORIG :324),
	// so a later approach re-binds; no frames on the out-of-range tick.
	e.Pos = [3]float64{100000, 0, 100000}
	s.spawnedTick()
	if snap := spawnedSeenBookSnapshotOf(key); len(snap) != 0 {
		t.Fatalf("zero-delivery binding must roll back, snap=%v", snap)
	}
	if got := countFrames(rx, buf); got != n1 {
		t.Fatalf("out-of-range tick sent frames: %d -> %d", n1, got)
	}
}

func countFrames(rx *net.UDPConn, buf []byte) int {
	n := 0
	rx.SetReadDeadline(time.Now().Add(60 * time.Millisecond))
	for {
		if _, _, err := rx.ReadFromUDP(buf); err != nil {
			break
		}
		n++
		rx.SetReadDeadline(time.Now().Add(20 * time.Millisecond))
	}
	return n
}
