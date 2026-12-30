package server

// D20 (audit/d20 branch, D19 gap table A1-A11, pk-36c8358e): dispatchIE key
// alignment with the ORIG raw wire ids (onBaseAppPacketLocked else-if chain,
// tw2106serverc-v1.1 tw2server.exe). Slice tests added per A-group commit.

import (
	"encoding/binary"
	"math"
	"net"
	"path/filepath"
	"strings"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

// d20WorldEntry parks a live in-world entry for sess (no login flow needed —
// the dispatch handlers are nil-safe but most state asserts need an entry).
func d20WorldEntry(s *Server, sess *session.Session) *aoiEntry {
	e := &aoiEntry{Key: worldKey(2, 1), Sess: sess, EID: 2, WireEID: 2,
		SpaceID: 1, Type: 4, Name: "D20Tester"}
	s.worldSet(e.Key, e)
	return e
}

// d20AvatarBody builds a 20B avatarUpdate body (f64 x, f64 y, yaw, pitch +2).
func d20AvatarBody(x, y float64) []byte {
	b := make([]byte, 20)
	binary.LittleEndian.PutUint64(b[0:8], math.Float64bits(x))
	binary.LittleEndian.PutUint64(b[8:16], math.Float64bits(y))
	b[16] = 1
	b[17] = 2
	return b
}

// d20PoseBody builds a 28B poseUpdate body (ParsePoseUpdate 0x803520:
// >=0x1c, EID u32 @0, pos f32bits @8/12/16, yaw/pitch @0x14/0x15).
func d20PoseBody(x, y float32) []byte {
	b := make([]byte, 28)
	binary.LittleEndian.PutUint32(b[0:4], 2) // eid
	binary.LittleEndian.PutUint32(b[8:12], math.Float32bits(x))
	binary.LittleEndian.PutUint32(b[12:16], math.Float32bits(y))
	return b
}

// d20CreateBody matches protocol.ParseCreateCharacter (c5 decompile-verified
// re-walk of 0x7e3ae0: data[0] IS nameLen, no leading kind byte):
// [nameLen][name][sex][face u8][rate f32][hair u8][hairColor u8][birthplace u8].
func d20CreateBody(name string) []byte {
	b := []byte{byte(len(name))}
	b = append(b, name...)
	b = append(b, 1) // sex
	b = append(b, 0) // face
	b = append(b, []byte{0, 0, 0x80, 0x3f}...) // rate 1.0f
	b = append(b, 0) // hair
	b = append(b, 0) // hairColor
	b = append(b, 1) // birthplace
	return b
}

// TestD20A1AvatarKeyIsNotSelect: ORIG bVar3==2 -> onAvatarUpdate (baseapp.go
// 1948, 0x958580). The old miniclient select alias re-sent the world-entry
// burst / spammed sendLoginFail when the real client's 20B avatar frames hit
// the select path (A1 symptom); the key is re-keyed, selects ride 0xC3.
func TestD20A1AvatarKeyIsNotSelect(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)

	s.dispatchIE(sess, &protocol.IE{ID: 0x02, Body: d20AvatarBody(5.5, 7.25), Len: 20})
	// assertion aligned 2026-12-22 (parity-audit): the old park burst re-push
	// is gone (D5-era burst removal / D12 subtract), worldSet no longer bumps
	// AvatarUpdates — one dispatch = exactly one onAvatarUpdate bump (debug
	// probe: park=0, dispatch=1, pos applied).
	if sess.AvatarUpdates != 1 {
		t.Fatalf("raw 0x02 did not reach onAvatarUpdate (AvatarUpdates=%d)", sess.AvatarUpdates)
	}
	if e.Pos[0] != 5.5 || e.Pos[1] != 7.25 {
		t.Fatalf("avatar pos not applied: %v", e.Pos)
	}
	if sess.Selected != "" {
		t.Fatalf("A1 symptom: raw 0x02 selected a character (Selected=%q)", sess.Selected)
	}
	if s.unknownIeCount[0x02] != 0 {
		t.Fatalf("raw 0x02 fell through to logUnknownIe")
	}
}

// TestD20A2PoseKey: ORIG bVar3==3 -> onPoseUpdate (baseapp.go 1850,
// 0x9578e0); the old onCreateCharacter alias dropped every pose frame.
func TestD20A2PoseKey(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 1)
	e := d20WorldEntry(s, sess)

	s.dispatchIE(sess, &protocol.IE{ID: 0x03, Body: d20PoseBody(6.5, 8.25), Len: 28})
	if sess.PoseUpdates != 1 {
		t.Fatalf("raw 0x03 did not reach onPoseUpdate (PoseUpdates=%d)", sess.PoseUpdates)
	}
	if e.Pos[0] != 6.5 || e.Pos[1] != 8.25 {
		t.Fatalf("pose pos not applied: %v", e.Pos)
	}
	if s.unknownIeCount[0x03] != 0 {
		t.Fatalf("raw 0x03 fell through to logUnknownIe")
	}
}

// TestD20RawSelectCreateKeys: ORIG bVar3==0xc2/0xc3 (baseapp.go 3753/4220) —
// create/select keep working on their raw wire ids through dispatchIE
// (miniclient/e2e/probes raw ParseBaseAppPacket path).
func TestD20RawSelectCreateKeys(t *testing.T) {
	st, err := store.New(nil, filepath.Join(t.TempDir(), "d20.db"), "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})

	creator := session.New(&logg.Logger{}, 1)
	creator.Account = "d20acct"
	s.dispatchIE(creator, &protocol.IE{ID: 0xC2, Body: d20CreateBody("D20Char"), Len: len(d20CreateBody("D20Char"))})
	if _, err := st.FindCharacterByNameGlobal("D20Char"); err != nil {
		t.Fatalf("raw 0xC2 did not create the char: %v", err)
	}

	sel := session.New(&logg.Logger{}, 2)
	sel.Account = "d20acct"
	body := append([]byte{7}, []byte("D20Char")...) // [nameLen][name] (c5: no kind byte)
	s.dispatchIE(sel, &protocol.IE{ID: 0xC3, Body: body, Len: len(body)})
	if sel.Selected != "D20Char" {
		t.Fatalf("raw 0xC3 select failed (Selected=%q)", sel.Selected)
	}
}

// TestD20A3UseSkillFallback: ORIG 0x83 = station eid probes THEN onUseSkill
// (skilluse.go:275). Non-station bodies (a real-client cast) must reach
// onUseSkill, not logUnknownIe.
func TestD20A3UseSkillFallback(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 3)
	e := d20WorldEntry(s, sess)

	// onUseSkill body (MERGE-W1 reconcile with c1r4 decompile-verified
	// rewrite 0xb16fa0): len>=0xb, [0:4 hdr][4:6 skillID u16][6 level u8]
	// [7:11 targetEID u32]. The deadbeef hdr eid probes (stall/dak/guide)
	// all miss -> fallback to onUseSkill. Reach is observed via the
	// consumeSkillSP log line (the pre-c1r4 stub incremented the
	// SpeedAttackSent placeholder; the real ORIG chain never acks).
	logs := captureServerLogs(t)
	cast := skillBody(1000, 1, 77) // 1000 is not a station eid prefix
	s.dispatchIE(sess, &protocol.IE{ID: 0x83, Body: cast, Len: len(cast)})
	if !strings.Contains(logs.String(), "consumeSkillSP: eid=2 skill=1000") {
		t.Fatalf("raw 0x83 non-station body did not reach onUseSkill; logs=%q", logs.String())
	}
	if s.unknownIeCount[0x83] != 0 {
		t.Fatalf("0x83 cast fell through to logUnknownIe")
	}
	_ = e
}

// TestD20A4CancelSkillFallback: ORIG 0x85 = dak probe THEN onCancelSkill
// (skilluse.go:1066). Non-station bodies reach onCancelSkill.
func TestD20A4CancelSkillFallback(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 4)
	e := d20WorldEntry(s, sess)

	s.dispatchIE(sess, &protocol.IE{ID: 0x85, Body: u32le(9), Len: 4})
	if e.SpeedAttackSent == 0 {
		t.Fatalf("raw 0x85 non-station body did not reach onCancelSkill")
	}
	if s.unknownIeCount[0x85] != 0 {
		t.Fatalf("0x85 cancel fell through to logUnknownIe")
	}
}

// TestD20A5SubSlotTable: ORIG 0xbd -> onC2SSubSlot 0xa7b3e0 (r122.go:253).
// Pins the decompiled secondary table through dispatchIE with entry-state
// observables; all 16 handler subs must route (no logUnknownIe) and not
// panic. G5-2 (2026-12-21): frames use the ORIG wire shape
// [4B hdr][sub][args] — ORIG reads sub at body[4] (onC2SSubSlot
// pseudocode v15 = *(uint8_t*)(v4+4), len<5 -> log), matching the
// miniclient SendRelive/SendGoToHell bodies; the old [sub][args] test
// shape was self-consistent with the wrong body[0] contract, never wire.
func TestD20A5SubSlotTable(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 5)
	e := d20WorldEntry(s, sess)

	d20sub := func(sub byte, args ...byte) {
		b := append([]byte{0xde, 0xad, 0xbe, 0xef, sub}, args...)
		s.dispatchIE(sess, &protocol.IE{ID: 0xbd, Body: b, Len: len(b)})
	}

	// ORIG len<5 -> error log, no route: a 3B frame must be dropped
	// before the sub table (no sit, no signal bump).
	d20short := []byte{0xde, 0xad, 0xbe}
	sig0 := e.Signal
	s.dispatchIE(sess, &protocol.IE{ID: 0xbd, Body: d20short, Len: len(d20short)})
	if e.Sitz || e.Signal != sig0 {
		t.Fatalf("0xbd short frame (len=3) was routed; ORIG logs len<5")
	}

	// 0x78 sit / 0x79 stand: sit toggles e.Sitz.
	d20sub(0x78)
	if !e.Sitz {
		t.Fatalf("0xbd sub 0x78 did not reach onSitDown (Sitz=false)")
	}
	// 0x80 shapeshift: e.Henshin = u32(args).
	d20sub(0x80, 42, 0, 0, 0)
	if e.Henshin != 42 {
		t.Fatalf("0xbd sub 0x80 did not reach onShapeShift (Henshin=%d)", e.Henshin)
	}
	// 0x00-0x16 teamSub: e.Signal bumps.
	sig := e.Signal
	d20sub(0x03)
	if e.Signal != sig+1 {
		t.Fatalf("0xbd sub 0x03 did not reach onTeamSub (Signal %d->%d)", sig, e.Signal)
	}
	// 0x6a-0x75 tradeSub: port reads the sub at body[0].
	sig = e.Signal
	d20sub(0x6c)
	if e.Signal != sig+1 {
		t.Fatalf("0xbd sub 0x6c did not reach onTradeSub (Signal %d->%d)", sig, e.Signal)
	}
	if s.unknownIeCount[0xbd] != 0 {
		t.Fatalf("0xbd family fell through to logUnknownIe")
	}
	// The whole decompiled sub space routes without panic; unassigned subs
	// (0x7f/0x84/0x87/>0x8b) hit the unknown-sub log, not a handler.
	for _, sub := range []byte{0x79, 0x7a, 0x7b, 0x7c, 0x7d, 0x7e, 0x81, 0x82,
		0x83, 0x85, 0x86, 0x88, 0x89, 0x8a, 0x8b, 0x7f, 0x84, 0x87, 0x90} {
		d20sub(sub)
	}
}

// TestG50x89SwitchChannelRoute — G5-1 定案 pin (2026-12-21): ORIG routes
// IE 0x89 to onSwitchChannel (PE asm: cmp r12,0x89 @0x951340 → call
// onSwitchChannel 0x96f320; the in-chain 0x89→isGuideEIDBody→
// onGuideRepair probe @0x951f00 is unreachable dead code — the deep
// chain's only entry, jne 0x95160a @0x951373, sits after the capture).
// Observable split: with a non-guide/non-dak eid body the OLD port route
// (onIE86to89 → onSetSignal) sets e.Signal = eid (u32at(body,0)); the
// corrected route (onSwitchChannel) increments e.Signal by 1.
func TestG50x89SwitchChannelRoute(t *testing.T) {
	s := New(nil, nil)
	sess := session.New(&logg.Logger{}, 5)
	e := d20WorldEntry(s, sess)

	b := make([]byte, 8) // [eid u32 LE = 0x10][args]
	binary.LittleEndian.PutUint32(b[0:4], 0x10)
	sig := e.Signal
	s.dispatchIE(sess, &protocol.IE{ID: 0x89, Body: b, Len: len(b)})
	if e.Signal != sig+1 {
		t.Fatalf("IE 0x89 did not take the onSwitchChannel route: Signal %d -> %d (want +1; onSetSignal would pin it to eid=16)", sig, e.Signal)
	}
	if s.unknownIeCount[0x89] != 0 {
		t.Fatalf("IE 0x89 fell through to logUnknownIe")
	}
}

// GP-11 (2026-12-26): ORIG cmp r12,0xc5 @0x951349 → je → same onSwitchChannel
// 0x96f320 call as 0x89; the port captured only 0x89 (dispatch-audit 提案 1).
func TestGP110xC5SwitchChannelRoute(t *testing.T) {
	s := New(nil, nil); sess := session.New(&logg.Logger{}, 6); e := d20WorldEntry(s, sess)
	sig := e.Signal
	s.dispatchIE(sess, &protocol.IE{ID: 0xc5, Body: make([]byte, 8), Len: 8})
	if e.Signal != sig+1 || s.unknownIeCount[0xc5] != 0 { t.Fatalf("IE 0xc5 did not take the onSwitchChannel route: Signal %d -> %d (want +1)", sig, e.Signal) }
}

// d20CaptureLog was dropped: the server package's slog is a fixed stderr
// logger. Chat routing is asserted via emitted frames instead (rawSend
// writes to baseSock and bumps sess.AvatarUpdates per frame).

// TestD20A6ChatRawKeys: ORIG raw chat keys 0x8c onChatIE (baseapp.go:1609),
// 0x8b/0xc6 onChatChannelIE (baseapp.go:4968), 0x8e onWorldChatIE
// (baseapp.go:5364). The port only answered the miniclient 0x0C alias —
// every real-client chat line landed in logUnknownIe. Each handler emits a
// chat-direct frame through baseSock (stub05: the 0x05 ack is gone); assert
// the frames flow and
// the keys never reach logUnknownIe.
func TestD20A6ChatRawKeys(t *testing.T) {
	s := New(nil, nil)
	cli, err := net.DialUDP("udp", nil, &net.UDPAddr{IP: net.ParseIP("127.0.0.1"), Port: 0})
	if err != nil {
		t.Fatalf("dial: %v", err)
	}
	defer cli.Close()
	srv, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.ParseIP("127.0.0.1"), Port: 0})
	if err != nil {
		t.Fatalf("listen: %v", err)
	}
	defer srv.Close()
	s.baseSock = srv

	sess := session.New(&logg.Logger{}, 6)
	sess.BasePeer = cli.LocalAddr().(*net.UDPAddr)
	d20WorldEntry(s, sess)
	// lane #23: onChatIE/onChatChannelIE/onWorldChatIE now fan out to the
	// OTHER live same-space entries (ORIG worldValuesExcluding; the sender
	// is not echoed) — park a recipient so the frames flow.
	buddy := session.New(&logg.Logger{}, 7)
	buddy.BasePeer = cli.LocalAddr().(*net.UDPAddr)
	be := &aoiEntry{Key: worldKey(3, 1), Sess: buddy, EID: 3, WireEID: 3,
		SpaceID: 1, Type: 4, Name: "D20Buddy"} // distinct key from d20WorldEntry
	s.worldSet(be.Key, be)

	for _, id := range []byte{0x8c, 0x8b, 0xc6, 0x8e, 0x0C} {
		before := buddy.AvatarUpdates
		// lane #23 (chat-team-wiring): ORIG 0x956000 parse shape —
		// [4B hdr][u8 textLen][GBK text]; the old bare {3,'a','b','c'}
		// fixture predates the decompile-verified parse (contract ⑩
		// source veto, same class as the G5-2 0xbd body[4] fix) and now
		// drops at the len<5 guard as ORIG does.
		s.dispatchIE(sess, &protocol.IE{ID: id, Body: []byte{0, 0, 0, 0, 3, 'a', 'b', 'c'}, Len: 8})
		if buddy.AvatarUpdates == before {
			t.Fatalf("IE 0x%02x emitted no chat frames (AvatarUpdates %d->%d)",
				id, before, buddy.AvatarUpdates)
		}
		if s.unknownIeCount[id] != 0 {
			t.Fatalf("IE 0x%02x fell through to logUnknownIe", id)
		}
	}
}

// TestD20A7A11RawKeyFamily: the remaining ORIG raw keys, wired per the
// 9502c0 else-if chain. Stub handlers (item/consign/friend/team) all do
// entry.Signal++ (stub05: no 0x05 ack) — assert Signal moves and
// logUnknownIe stays silent; 0x09 is pinned via sess.ReqEntityUpdates; 0xc0 via onSaveShortcut
// (Signal) + login continuation without panic.
func TestD20A7A11RawKeyFamily(t *testing.T) {
	st, err := store.New(nil, filepath.Join(t.TempDir(), "d20a.db"), "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	s := New(st, &logg.Logger{})
	sess := session.New(&logg.Logger{}, 7)
	e := d20WorldEntry(s, sess)

	// A7: entity-refresh poll -> onReqEntityUpdate (0x9888c0).
	before := sess.ReqEntityUpdates
	s.dispatchIE(sess, &protocol.IE{ID: 0x09, Body: []byte{2, 0, 0}, Len: 3})
	if sess.ReqEntityUpdates != before+1 {
		t.Fatalf("raw 0x09 did not reach onReqEntityUpdate (ReqEntityUpdates %d->%d)",
			before, sess.ReqEntityUpdates)
	}

	// A8/A9/A10 stub family: Signal must move on each key.
	keys := []byte{
		0x93, 0x94, 0x95, 0x99, 0x9a,             // item/exchange
		0x9e, 0x9f, 0xa0, 0xd9, 0xda, 0xdf,       // consign
		0xb1, 0xb3, 0xba, 0xb2, 0xb4, 0xbb,       // friend apply/accept
		0xb5, 0xcc, 0xd0, 0xd4, 0xb9, 0xbc,       // friend reject/del/lead, team
	}
	for _, id := range keys {
		sig := e.Signal
		// 0x99 is decompile-derived with a parse gate (parseExchangeInvEqu
		// rejects len 4..6; ORIG 无法解析不动手, evidence golden-1222). Feed its
		// accepted 3B form so this family keeps pinning dispatch reachability
		// (Signal++); parse shapes are pinned by equip_exchange_body_test.go.
		// fix-log 20261229 §2.
		body := u32le(1)
		if id == 0x99 {
			body = []byte{0, 0, 0}
		}
		s.dispatchIE(sess, &protocol.IE{ID: id, Body: body, Len: len(body)})
		if e.Signal != sig+1 {
			t.Fatalf("IE 0x%02x did not reach its handler (Signal %d->%d)",
				id, sig, e.Signal)
		}
		if s.unknownIeCount[id] != 0 {
			t.Fatalf("IE 0x%02x fell through to logUnknownIe", id)
		}
	}

	// A11: 0xc0 -> onSaveShortcut then onAccountLogin continuation
	// (ORIG 0xa7d480 -> 0x9604c0 chain). Body: varlen token form.
	sig := e.Signal
	s.dispatchIE(sess, &protocol.IE{ID: 0xc0,
		Body: append([]byte{4}, []byte("d200")...), Len: 5})
	if e.Signal != sig+1 {
		t.Fatalf("raw 0xc0 did not reach onSaveShortcut (Signal %d->%d)",
			sig, e.Signal)
	}
	if s.unknownIeCount[0xc0] != 0 {
		t.Fatalf("raw 0xc0 fell through to logUnknownIe")
	}
}
