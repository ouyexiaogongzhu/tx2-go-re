package server

// D1 inworld black hole (inworld-triage-monsters.md §4/§5/§6): entry-time
// AoI pairs are suppressed by the PreEntryDone dispatch guard AFTER aoi
// reconcileLocked marked seen, so OnEnter never re-fires and a spawned
// monster (StormIn=false — the world-entry storm skips it, server_npc.go
// D10) inside aoiR2 never gets createEntity. T1 reproduces the hole and
// asserts the guard-open repair; T2 pins the healthy movement path.

import (
	"bytes"
	"net"
	"testing"
	"time"

	"tx2/internal/aoi"
	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
)

// d1GridInit mirrors the prod grid bootstrap (server_core.go ensureGrid +
// :2237 NewSpace: radius 150, no margin, grid hooks) — New(nil,nil) leaves
// the playerGrid maps/sp nil.
func d1GridInit(s *Server) {
	g := s.grid
	g.s = s
	g.byEID = map[uint32]*aoiEntry{}
	g.spc = map[uint32]uint32{}
	g.keep = map[uint32]*gridKeep{}
	g.ghost = map[uint32]map[uint32]bool{}
	g.ents = map[uint32]*aoi.Entity{}
	g.sp = aoi.NewSpace(1, aoi.Options{RadiusXZ: 150, MarginXZ: 0, Hooks: g})
	s.aoiR2 = 22500
}

// d1UDPCapture gives rawSend a loopback socket so the exact downlink bytes
// are observable (no sockets bound → rawSend would drop the packet). The
// tx side must be an UNconnected socket: rawSend always uses WriteToUDP
// with an explicit addr, which errors on a DialUDP-connected socket.
func d1UDPCapture(t *testing.T, s *Server, sess *session.Session) *net.UDPConn {
	t.Helper()
	ln, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.ParseIP("127.0.0.1"), Port: 0})
	if err != nil {
		t.Fatalf("udp listen: %v", err)
	}
	tx, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.ParseIP("127.0.0.1"), Port: 0})
	if err != nil {
		t.Fatalf("udp dial: %v", err)
	}
	s.baseSock = tx
	sess.BasePeer = ln.LocalAddr().(*net.UDPAddr)
	return ln
}

// d1ReadFrame reads one downlink frame with a hard deadline.
func d1ReadFrame(t *testing.T, ln *net.UDPConn) []byte {
	t.Helper()
	buf := make([]byte, 4096)
	ln.SetReadDeadline(time.Now().Add(2 * time.Second))
	n, _, err := ln.ReadFromUDP(buf)
	if err != nil {
		t.Fatalf("no frame captured: %v", err)
	}
	return buf[:n]
}

// d1Monster — spawned monster entry (Sess nil, StormIn false) like
// loadSpawnedOnce builds (server_core.go:1796).
func d1Monster(eid int, x, z float64) *aoiEntry {
	return &aoiEntry{Key: worldKey(eid, 1), EID: eid, WireEID: eid,
		SpaceID: 1, Type: 6, Name: "bee",
		Pos: [3]float64{x, 0, z}, Home: [3]float64{x, 0, z}}
}

// TestD1EntryBlackHoleRepaired — T1: monster 20m inside AoI at entry.
// Phase 1 (G2 guard): entry dispatch must stay silent. Phase 2: once
// PreEntryDone=true the re-entry reconcile must deliver exactly one
// byte-exact createEntity for the monster — before the fix this phase
// stays at 0 (the black hole).
func TestD1EntryBlackHoleRepaired(t *testing.T) {
	s := New(nil, nil)
	d1GridInit(s)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()

	p := &aoiEntry{Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2,
		SpaceID: 1, Type: 4, Name: "D1Player", Pos: [3]float64{1582, 0, -302}}
	m := d1Monster(101, 1602, -302)
	s.worldSet(p.Key, p)
	s.worldSet(m.Key, m)
	// prod boot order: monsters register before the player enters
	// (server_core.go:1808), so the pair is marked seen while the guard
	// is still closed.
	s.grid.noteCreated(m)

	before := sess.AvatarUpdates
	s.aoiEnter(p) // world entry, PreEntryDone=false: queues + drains synchronously
	s.grid.dispatch()
	if sess.AvatarUpdates != before {
		t.Fatalf("pre-entry G2 guard leaked %d frames", sess.AvatarUpdates-before)
	}

	sess.PreEntryDone = true
	s.d1ReentryReconcile(p)
	if got := sess.AvatarUpdates - before; got != 1 {
		t.Fatalf("black hole: createEntity not repaired after PreEntryDone (sent=%d, want 1)", got)
	}
	want := protocol.BuildCreateEntity(uint32(m.WireEID), uint16(m.Type),
		[3]float32{1602, 0, -302}, [3]float64{0, 0, 0}, taggedBodyOf(m), 0x06, 0, 0)
	if got := d1ReadFrame(t, ln); !bytes.Equal(got, want) {
		t.Fatalf("createEntity bytes mismatch:\n got % X\nwant % X", got, want)
	}
}

// TestD1HealthyPathMovementDelivers — T2: entry with the monster 200m out
// stays silent; gridSyncPos moving the player to 100m delivers exactly one
// createEntity with the monster's WireEID (guard already open — the
// movement AoI path is healthy and must stay so).
func TestD1HealthyPathMovementDelivers(t *testing.T) {
	s := New(nil, nil)
	d1GridInit(s)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()
	sess.PreEntryDone = true

	p := &aoiEntry{Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2,
		SpaceID: 1, Type: 4, Name: "D1Player", Pos: [3]float64{1582, 0, -302}}
	m := d1Monster(101, 1582, -502) // 200m — outside the 150m AoI
	s.worldSet(p.Key, p)
	s.worldSet(m.Key, m)
	s.grid.noteCreated(m)

	before := sess.AvatarUpdates
	s.aoiEnter(p)
	s.grid.dispatch()
	if sess.AvatarUpdates != before {
		t.Fatalf("out-of-range entry leaked %d frames", sess.AvatarUpdates-before)
	}

	p.Pos = [3]float64{1582, 0, -402} // 100m — inside
	s.grid.gridSyncPos(p)
	s.grid.dispatch()
	if got := sess.AvatarUpdates - before; got != 1 {
		t.Fatalf("movement path sent=%d, want 1", got)
	}
	want := protocol.BuildCreateEntity(uint32(m.WireEID), uint16(m.Type),
		[3]float32{1582, 0, -502}, [3]float64{0, 0, 0}, taggedBodyOf(m), 0x06, 0, 0)
	if got := d1ReadFrame(t, ln); !bytes.Equal(got, want) {
		t.Fatalf("createEntity bytes mismatch:\n got % X\nwant % X", got, want)
	}
}

// TestD1ReconcileSecondCallNoOp — F1 (inworld-fix-audit.md §4): the first
// reconcile repairs the black hole (exactly 1 createEntity); a second call
// must be a no-op. Before the once-per-session guard the second call
// re-sent the same createEntity: Unsee clears seen unconditionally and
// dispatch delivery stamps no direct[] dedup key (only gridNotePair does).
func TestD1ReconcileSecondCallNoOp(t *testing.T) {
	s := New(nil, nil)
	d1GridInit(s)
	sess := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sess)
	defer ln.Close()

	p := &aoiEntry{Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2,
		SpaceID: 1, Type: 4, Name: "D1Player", Pos: [3]float64{1582, 0, -302}}
	m := d1Monster(101, 1602, -302)
	s.worldSet(p.Key, p)
	s.worldSet(m.Key, m)
	s.grid.noteCreated(m)
	// prod entry order: the pair is marked seen while the G2 guard is still
	// closed (frames suppressed) — the state reconcile must repair.
	s.aoiEnter(p)
	s.grid.dispatch()

	before := sess.AvatarUpdates
	sess.PreEntryDone = true
	s.d1ReentryReconcile(p)
	if got := sess.AvatarUpdates - before; got != 1 {
		t.Fatalf("first reconcile sent=%d, want 1", got)
	}
	_ = d1ReadFrame(t, ln) // drain the repair createEntity

	s.d1ReentryReconcile(p)
	if got := sess.AvatarUpdates - before; got != 1 {
		t.Fatalf("second reconcile re-sent %d frame(s), want 0 (F1 duplication)", got-1)
	}
}
