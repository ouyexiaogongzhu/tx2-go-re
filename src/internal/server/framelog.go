package server

// D15 task-2 (2026-12-20): go.exe-style semantic frame logging — LOG ONLY,
// zero wire-byte changes. Template: go.exe live gate.log (183
// /tmp/goexe-map1.log, session d11x 18:27-18:28):
//
//	发 id=8 spaceData space=0x1 key=1(几何映射) path=universes/eg/jn 97B → peer
//	发 id=8 spaceData key=1(几何映射) (97B)
//	    00 08 00 61 01 00 ...   (16 bytes per line)
//
// Send choke point: Server.rawSend; recv choke point: Server.handleDatagram.
// Frame shapes per mercFrame: [00][id u8][bodyLen BE u16][body]; the 0005
// resetEntities frame is fixed-form [00][05][00] with NO length field
// (go.exe: "000500，固定长消息无长度字段"). b801 client-interface envelopes
// get a structural title only.

import (
	"encoding/binary"
	"fmt"
	"math"
	"os"
	"runtime/debug"
	"sort"
	"strings"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
)

// frameNames: mercury msg-id → semantic name (go.exe gate.log registry).
var frameNames = map[byte]string{
	0x05: "resetEntities",
	0x06: "createBasePlayer",
	0x07: "createCellPlayer",
	0x08: "spaceData",
	0x09: "spaceViewport",
	0x0A: "createEntity",
	0x0C: "enterAoI",
	0x33: "detailedPosition",
	0x80: "loginReply",
	0x81: "characterCount",
	0x82: "characterDetail",
}

// loginReplyFlagGloss: body[4] flag → go.exe annotation.
var loginReplyFlagGloss = map[byte]string{
	2: "(回列表)",
	3: "(KEY_ERROR)",
	6: "(放行进世界)",
}

func asciiRun(b []byte) string {
	out := make([]byte, 0, len(b))
	for _, c := range b {
		if c >= 0x20 && c < 0x7f {
			out = append(out, c)
		} else {
			if len(out) >= 3 {
				return string(out)
			}
			out = out[:0]
		}
	}
	if len(out) >= 3 {
		return string(out)
	}
	return ""
}

func f32at(b []byte, off int) float32 {
	if off+4 <= len(b) {
		return math.Float32frombits(binary.LittleEndian.Uint32(b[off : off+4]))
	}
	return 0
}

func nameAt(b []byte, off int) (string, bool) {
	if off < len(b) {
		nl := int(b[off])
		if nl > 0 && off+1+nl <= len(b) {
			return string(b[off+1 : off+1+nl]), true
		}
	}
	return "", false
}

// sanitizeName keeps log lines printable: non-printable bytes → '.', caps
// run-away reads. Names are GBK on the wire; only log cosmetics.
func sanitizeName(s string) string {
	out := []byte(s)
	if len(out) > 64 {
		out = out[:64]
	}
	for i, c := range out {
		if c < 0x20 || c > 0x7e {
			out[i] = '.'
		}
	}
	return string(out)
}

// frameTitle renders the go.exe-style semantic title body for one mercury
// frame (pkt[0]==0x00). Returns "" for frames it cannot structure-decode.
func frameTitle(pkt []byte) string {
	if len(pkt) < 2 || pkt[0] != 0x00 {
		return ""
	}
	id := pkt[1]
	body := pkt[2:]
	if len(pkt) >= 4 {
		if n := int(binary.BigEndian.Uint16(pkt[2:4])); n+4 == len(pkt) {
			body = pkt[4:]
		} else if id != 0x05 {
			// length field mismatch and not the fixed-form 0005 → envelope
			return ""
		}
	}
	name := frameNames[id]
	if name == "" {
		// unknown id: return "" so the caller's registry/fallback path
		// renders a single "id=%02x" (avoids "发 id=ff id=ff" doubling).
		return ""
	}
	switch id {
	case 0x05: // fixed form, no length field: [00][05][keep u8]
		keep := byte(0)
		if len(pkt) > 2 {
			keep = pkt[2]
		}
		return fmt.Sprintf("resetEntities keepPlayerOnBase=%v ★（观察窗口后发进世界包）", keep != 0)
	case 0x06:
		return fmt.Sprintf("createBasePlayer eid=%d type=%d", u32at(body, 0), u32at(body, 4)&0xffff)
	case 0x07:
		sp := u32at(body, 0)
		d := fmt.Sprintf("createCellPlayer space=0x%x", sp)
		// orig155 attr layout: nameLen @191, GBK name @192 (D15 ground truth
		// d11x/m0p40 both carry it there; 191/192 are whole-frame offsets,
		// body starts at frame offset 4). log-only, best-effort.
		if n, ok := nameAt(body, 187); ok {
			d += " name=" + sanitizeName(n)
		}
		d += " ★（属性流·世界入口）"
		return d
	case 0x08:
		sp := u32at(body, 0)
		key := u32at(body, 8)
		switch key {
		case 0:
			return fmt.Sprintf("spaceData space=0x%x key=0(ToD) initialTimeOfDay=%.3f gameSecondsPerSecond=%.0f", sp, f32at(body, 14), f32at(body, 18))
		case 1:
			d := fmt.Sprintf("spaceData space=0x%x key=1(几何映射)", sp)
			if p := asciiRun(body[12:]); p != "" {
				d += " path=" + p
			}
			d += " ★（客户端 spaceLoadStatus 依据）"
			return d
		default:
			return fmt.Sprintf("spaceData space=0x%x key=%d", sp, key)
		}
	case 0x09:
		return "spaceViewport"
	case 0x0A:
		return fmt.Sprintf("createEntity eid=%d", u32at(body, 0))
	case 0x0C:
		return fmt.Sprintf("enterAoI eid=%d alias=%d ★（加载到场景）", u32at(body, 0), u32at(body, 4))
	case 0x33:
		return fmt.Sprintf("detailedPosition eid=%d pos=(%.2f,%.2f,%.2f)", u32at(body, 0), f32at(body, 4), f32at(body, 8), f32at(body, 12))
	case 0x80:
		flag := byte(0)
		if len(body) > 4 {
			flag = body[4]
		}
		g := loginReplyFlagGloss[flag]
		return fmt.Sprintf("loginReply status=%d %s", flag, g)
	case 0x81:
		if len(body) >= 6 {
			nl := int(body[6])
			last := ""
			if nl > 0 && 7+nl <= len(body) {
				last = string(body[7 : 7+nl])
			}
			return fmt.Sprintf("characterCount number=%d create=%d last=%q", body[4], body[5], last)
		}
		return "characterCount"
	case 0x82:
		if n, ok := nameAt(body, 4); ok {
			return fmt.Sprintf("characterDetail name=%s", n)
		}
		return "characterDetail"
	}
	return fmt.Sprintf("%s", name)
}

// logTxFrame emits the go.exe-style 3-part send record: semantic title line,
// "(NB)" echo line, then the 16-bytes-per-line hex block.
func logTxFrame(log *logg.Logger, peer string, pkt []byte) {
	logTxFramePfx(log, "", peer, pkt)
}

// logTxFramePfx is logTxFrame with a per-frame field prefix (frame-fields
// 2026-12-25). pfx is prepended to every text line; the hex block is shared
// verbatim. pfx=="" reproduces the pre-branch byte-identical log form.
func logTxFramePfx(log *logg.Logger, pfx, peer string, pkt []byte) {
	title := frameTitle(pkt)
	var lines []string
	if pkt[0] != 0x00 {
		// b801 client-interface envelope — structural title only.
		lines = append(lines,
			fmt.Sprintf("%s发 clientInterface(b801) %dB → %s", pfx, len(pkt), peer),
			fmt.Sprintf("%s发 clientInterface(b801) (%dB)", pfx, len(pkt)))
	} else {
		id := pkt[1]
		if title == "" {
			name := frameNames[id]
			if name == "" {
				title = fmt.Sprintf("id=%02x", id)
			} else {
				title = name
			}
		}
		lines = append(lines,
			fmt.Sprintf("%s发 id=%x %s %dB → %s", pfx, id, title, len(pkt), peer),
			fmt.Sprintf("%s发 id=%x %s (%dB)", pfx, id, title, len(pkt)))
	}
	// One WriteBlock per record: per-line Infof let concurrent frame records
	// interleave mid-record, and family_parity then forged mixed frames
	// (fake 9c01|05|63, framelog-30b456d.log:41604).
	log.WriteBlock(appendHexLines(lines, pkt))
}

// logRxFrame emits the go.exe-style receive record: 收 envelope line + raw
// hex block ("收包原文").
func logRxFrame(log *logg.Logger, which, peer string, pkt []byte) {
	logRxFramePfx(log, "", which, peer, pkt)
}

// logRxFramePfx is logRxFrame with the frame-fields per-frame prefix.
func logRxFramePfx(log *logg.Logger, pfx, which, peer string, pkt []byte) {
	lines := []string{
		fmt.Sprintf("%s收 %s 包 %s len=%d", pfx, which, peer, len(pkt)),
		fmt.Sprintf("%s收包原文 (%dB)", pfx, len(pkt)),
	}
	log.WriteBlock(appendHexLines(lines, pkt))
}

func appendHexLines(lines []string, pkt []byte) []string {
	for off := 0; off < len(pkt); off += 16 {
		end := off + 16
		if end > len(pkt) {
			end = len(pkt)
		}
		lines = append(lines, fmt.Sprintf("    % x", pkt[off:end]))
	}
	return lines
}

// ---------------------------------------------------------------------
// frame-fields (2026-12-25, branch log/frame-fields): per-connection
// frame accounting, one-line field prefixes, 5s session summaries and
// the TW2_FRAMELOG=1 noise controls. LOG ONLY — nothing here changes a
// wire byte; every account() call site sits after the socket write /
// before the D15 trace, mirroring the existing choke points.
//
// Per-frame prefix (prepended to the D15 title line, before the hex
// block):
//
//	sid=<peer port suffix | tag head> n=<per-conn frame counter>
//	op=0x0a(createEntity)|0x9c01(ack)|0xc0(token)|... seq= ctr= echo=
//	key= eid= dup=<resend count, same (op,seq,len,hash)>
//	dir=tx|rx origin=replay|synth|live|unknown mode=gate|off|-
//
// obs-l1: dir, origin and mode are separate fields. origin is a parameter
// from the emit site — direction is never used to infer it, and a UDP peer
// (live client vs replay driver) is indistinguishable server-side, so RX
// stays origin=unknown until a real source signal exists. Fields the frame
// or session cannot supply are OMITTED, never guessed.

// frameLogOn: TW2_FRAMELOG=1 splits the per-frame trace into a dedicated
// frame log file and applies the tick de-noise; the default (unset)
// main-log behaviour stays byte-identical to pre-branch.
var frameLogOn = os.Getenv("TW2_FRAMELOG") == "1"

// frameTickLogEvery: monsterAI/spawned tick sample cadence. Default keeps
// the shipped 10s monsterAITick window; TW2_FRAMELOG=1 stretches both
// ticks to 60s (per-frame detail lives in the frame log instead).
func frameTickLogEvery() time.Duration {
	if frameLogOn {
		return 60 * time.Second
	}
	return 10 * time.Second
}

// lastSpawnedLog gates the spawnedTick sample under TW2_FRAMELOG=1.
var lastSpawnedLog time.Time

// lastSpawnedSpan gates the spawnedTick span cadence (span-local-sink
// 2026-12-30) — independent of TW2_FRAMELOG so the local file sink still
// sees the tick with frame logging off. Same single-goroutine tick loop as
// lastSpawnedLog, so no extra lock.
var lastSpawnedSpan time.Time

// BuildSha returns the short VCS revision baked in by go build (vcs.revision
// build setting); "unknown" outside a VCS build. Logged once at startup.
func BuildSha() string {
	if bi, ok := debug.ReadBuildInfo(); ok {
		rev := ""
		for _, kv := range bi.Settings {
			if kv.Key == "vcs.revision" {
				rev = kv.Value
			}
		}
		if len(rev) >= 7 {
			return rev[:7]
		}
		if rev != "" {
			return rev
		}
	}
	return "unknown"
}

// frameSid: stable per-connection short id — the peer port suffix when the
// session tag is addr:port (matches existing log peer ids), else the tag
// head (4 chars max), "-" when there is no session at all.
func frameSid(sess *session.Session) string {
	if sess == nil {
		return "-"
	}
	tag := sess.Tag
	if tag == "" || tag == "-" {
		return "-"
	}
	if i := strings.LastIndex(tag, ":"); i >= 0 && i+1 < len(tag) {
		return tag[i+1:]
	}
	if len(tag) > 4 {
		return tag[:4]
	}
	return tag
}

// clientOpNames: b801 inner opcodes with an in-code semantic name. Opcodes
// without a code-backed name stay plain hex (no invented labels).
// Envelope dictionary (prefix/seq-position/ack-shape index):
// docs/frame-wire-map.md — index only, THIS map is the truth.
var clientOpNames = map[byte]string{
	0xc0: "token",      // varlen pwd-token login (D18r2, onAccountLogin)
	0xc2: "createChar", // onCreateCharacter (T10/D16)
	0xc3: "selectChar", // selectCharacter (D16)
}

// b8Inner unwraps the b801/bc01 client-interface payload, mirroring the
// onB8Channel long-variant probe ([b8 01][key][01][key][inner]). Log-only
// copy of that structural rule.
func b8Inner(pkt []byte) []byte {
	if len(pkt) < 7 || (pkt[0] != 0xb8 && pkt[0] != 0xbc) || pkt[1] != 0x01 {
		return nil
	}
	key := binary.LittleEndian.Uint32(pkt[2:6])
	inner := pkt[6:]
	if len(pkt) >= 15 && len(inner) > 5 && inner[0] == 0x01 &&
		binary.LittleEndian.Uint32(inner[1:5]) == key {
		inner = inner[5:]
	}
	return inner
}

// isAck9c01: the rolling reliable-channel ack is exactly 15 bytes,
// [9c 01][key u32][ctr u32][echo u32][flag=01]. A 9c01 frame of any other
// shape carries a nested mercury op at pkt[6] (e.g. 0x0a createEntity,
// 0x0c enterAoI) — treating every len>=15 9c01 as an ack mislabels those
// and prints body bytes as bogus ctr/echo. Envelope/ack dictionary:
// docs/frame-wire-map.md (index only; THIS predicate is the truth).
func isAck9c01(pkt []byte) bool {
	return len(pkt) == 15 && pkt[0] == 0x9c && pkt[1] == 0x01 && pkt[14] == 0x01
}

// frameOp decodes the prefix op tag: "0x0a(createEntity)" style when a
// registry name exists, plain hex otherwise. Non-ack 9c01 frames are
// classified by their inner op byte (pkt[6]); the envelope prefix stays in
// the tag so they never collide with top-level mercury frames.
func frameOp(pkt []byte) string {
	switch {
	case isAck9c01(pkt):
		return "0x9c01(ack)"
	case len(pkt) >= 7 && pkt[0] == 0x9c && pkt[1] == 0x01:
		inner := pkt[6]
		if name := frameNames[inner]; name != "" {
			return fmt.Sprintf("0x9c01/0x%02x(%s)", inner, name)
		}
		return fmt.Sprintf("0x9c01/0x%02x", inner)
	case len(pkt) >= 2 && pkt[0] == 0x98 && pkt[1] == 0x01:
		return "0x9801(auth)"
	case len(pkt) >= 2 && pkt[0] == 0x00:
		if name := frameNames[pkt[1]]; name != "" {
			return fmt.Sprintf("0x%02x(%s)", pkt[1], name)
		}
		return fmt.Sprintf("0x%02x", pkt[1])
	case len(pkt) >= 7 && (pkt[0] == 0xb8 || pkt[0] == 0xbc) && pkt[1] == 0x01:
		inner := b8Inner(pkt)
		if len(inner) >= 1 {
			if name := clientOpNames[inner[0]]; name != "" {
				return fmt.Sprintf("0x%02x(%s)", inner[0], name)
			}
			return fmt.Sprintf("0x%02x", inner[0])
		}
	case len(pkt) >= 1:
		return fmt.Sprintf("0x%02x", pkt[0])
	}
	return "-"
}

// frameEID: entity id carried by the createEntity/enterAoI/detailedPosition
// bodies (u32 LE at body[0]); ok=false when the frame has none.
func frameEID(pkt []byte) (uint32, bool) {
	if len(pkt) < 5 || pkt[0] != 0x00 {
		return 0, false
	}
	id := pkt[1]
	if id != 0x0A && id != 0x0C && id != 0x33 {
		return 0, false
	}
	body := pkt[2:]
	if len(pkt) >= 4 {
		if n := int(binary.BigEndian.Uint16(pkt[2:4])); n+4 == len(pkt) {
			body = pkt[4:]
		} else if id != 0x05 {
			return 0, false
		}
	}
	if len(body) < 4 {
		return 0, false
	}
	return binary.LittleEndian.Uint32(body[:4]), true
}

// frameDupKey: fnv1a-64 over the direction tag + whole frame — length and
// op/seq are inside the bytes, so equal keys mean equal (op,seq,len,hash).
// The direction tag keeps a mirrored rx/tx pair from cross-counting.
func frameDupKey(dirTx bool, pkt []byte) uint64 {
	const (
		fnvOff  = 14695981039346656037
		fnvPrim = 1099511628211
	)
	h := uint64(fnvOff)
	if dirTx {
		h ^= 0x7478 // "tx"
	} else {
		h ^= 0x7278 // "rx"
	}
	h *= fnvPrim
	for _, c := range pkt {
		h ^= uint64(c)
		h *= fnvPrim
	}
	return h
}

// frameDupBook books a frame into the session resend map and returns how
// many times this exact frame was already seen (0 = first sight). The map
// is bounded: past 8192 distinct keys it stops recording (log-only safety
// valve against pathological streams).
func frameDupBook(sess *session.Session, dirTx bool, pkt []byte) int {
	if sess == nil || len(pkt) == 0 {
		return 0
	}
	if sess.FrameDup == nil {
		sess.FrameDup = map[uint64]int{}
	}
	if len(sess.FrameDup) > 8192 {
		return 0
	}
	key := frameDupKey(dirTx, pkt)
	n := sess.FrameDup[key]
	sess.FrameDup[key] = n + 1
	if n > 0 {
		sess.DupTotal++
	}
	return n
}

// txFrameAccount books the TX per-connection counters (always on, so the
// 5s summary stays correct even with the per-frame trace off) and returns
// the resend count for the prefix.
func (s *Server) txFrameAccount(sess *session.Session, pkt []byte) int {
	if sess == nil || len(pkt) == 0 {
		return 0
	}
	sess.TxN++
	return frameDupBook(sess, true, pkt)
}

// rxFrameAccount books the RX counters; on b801 envelopes it also records
// the client's latest inner tail seq so the summary can render unacked=.
func (s *Server) rxFrameAccount(sess *session.Session, pkt []byte) int {
	if sess == nil || len(pkt) == 0 {
		return 0
	}
	sess.RxN++
	if inner := b8Inner(pkt); len(inner) >= 4 {
		sess.LastClientSeq = int64(binary.LittleEndian.Uint32(inner[len(inner)-4:]))
	}
	return frameDupBook(sess, false, pkt)
}

// framePrefix renders the one-line per-frame field prefix. dir/origin/mode
// are separate fields (obs-l1): origin is passed in from the emit site, not
// inferred from dir.
func framePrefix(sess *session.Session, dir, origin, mode string, pkt []byte, dup int) string {
	var b strings.Builder
	fmt.Fprintf(&b, "sid=%s ", frameSid(sess))
	// OBS-L5 (T10 Step 5): obs-layer session epoch, LOG ONLY — zero wire
	// change. Absent (byte-identical prefix) until the tracker issues one;
	// action_id/attempt_id have no server-side producer yet (capture-side,
	// W2/W3) and are recorded as a coverage gap, not faked.
	if sess != nil && sess.ObsEpoch != 0 {
		fmt.Fprintf(&b, "epoch=%d ", sess.ObsEpoch)
	}
	n := uint64(0)
	if sess != nil {
		if dir == "tx" {
			n = sess.TxN
		} else {
			n = sess.RxN
		}
	}
	fmt.Fprintf(&b, "n=%d ", n)
	fmt.Fprintf(&b, "op=%s ", frameOp(pkt))
	switch {
	case isAck9c01(pkt):
		fmt.Fprintf(&b, "ctr=%d echo=%d key=%08x ",
			binary.LittleEndian.Uint32(pkt[6:10]),
			binary.LittleEndian.Uint32(pkt[10:14]),
			binary.LittleEndian.Uint32(pkt[2:6]))
	case len(pkt) >= 6 && pkt[0] == 0x9c && pkt[1] == 0x01:
		// Non-ack 9c01: no ctr/echo (body bytes, not counters); only the
		// channel key is structural at pkt[2:6].
		fmt.Fprintf(&b, "key=%08x ", binary.LittleEndian.Uint32(pkt[2:6]))
	default:
		if inner := b8Inner(pkt); inner != nil {
			fmt.Fprintf(&b, "key=%08x ", binary.LittleEndian.Uint32(pkt[2:6]))
			if len(inner) >= 4 {
				fmt.Fprintf(&b, "seq=%d ",
					binary.LittleEndian.Uint32(inner[len(inner)-4:]))
			}
		}
	}
	if eid, ok := frameEID(pkt); ok {
		fmt.Fprintf(&b, "eid=%d ", eid)
	}
	if dup > 0 {
		fmt.Fprintf(&b, "dup=%d ", dup)
	}
	if mode == "" {
		mode = "-"
	}
	fmt.Fprintf(&b, "dir=%s origin=%s mode=%s", dir, origin, mode)
	return b.String()
}

// emitTxFrame routes the TX trace: TW2_FRAMELOG=1 → dedicated frame log
// (prefixed, main log stays clean); else the legacy D15 main-log form.
// origin=synth is site-structural: every TX frame here is constructed by
// server logic (obs-l1: a replay-TX path would pass "replay" explicitly).
func (s *Server) emitTxFrame(sess *session.Session, dst string, pkt []byte, dup int) {
	s.bbRecord(sess, "tx", "synth", dst, pkt, dup) // lane obs2 P1 黑匣
	if s.frameLog != nil {
		logTxFramePfx(s.frameLog, framePrefix(sess, "tx", "synth", s.wireMode, pkt, dup), dst, pkt)
		return
	}
	logTxFrame(s.Log, dst, pkt)
}

// emitRxFrame routes the RX trace the same way. origin=unknown (obs-l1): a
// UDP peer may be a live client or a replay driver — direction alone must
// not label the source.
func (s *Server) emitRxFrame(sess *session.Session, whichCN, peer string, pkt []byte, dup int) {
	s.bbRecord(sess, "rx", "unknown", peer, pkt, dup) // lane obs2 P1 黑匣
	if s.frameLog != nil {
		logRxFramePfx(s.frameLog, framePrefix(sess, "rx", "unknown", s.wireMode, pkt, dup), whichCN, peer, pkt)
		return
	}
	logRxFrame(s.Log, whichCN, peer, pkt)
}

// ---------------------------------------------------------------------
// obs-l1: boot-time high-frequency event aggregation. Startup bursts
// (registerMonster et al) book into per-event cells; Start() closes the
// boot window and flushes one line per event (count, first/last ts).
// Anomalies bypass aggregation and log per-line as they happen.

// bootCell: one aggregated boot event.
type bootCell struct {
	n     int
	first time.Time
	last  time.Time
}

// bootEvent books one high-frequency boot occurrence.
func (s *Server) bootEvent(name string) {
	s.muBoot.Lock()
	defer s.muBoot.Unlock()
	if s.bootAgg == nil {
		s.bootAgg = map[string]*bootCell{}
	}
	c := s.bootAgg[name]
	if c == nil {
		c = &bootCell{first: time.Now()}
		s.bootAgg[name] = c
	}
	c.n++
	c.last = time.Now()
}

// flushBootAgg emits one line per aggregated event. Called once at the end
// of Start(); pre-boot per-line detail is intentionally dropped (it was the
// 98.96% noise), anomalies were logged per-line when they happened.
func (s *Server) flushBootAgg() {
	s.muBoot.Lock()
	defer s.muBoot.Unlock()
	names := make([]string, 0, len(s.bootAgg))
	for k := range s.bootAgg {
		names = append(names, k)
	}
	sort.Strings(names)
	for _, k := range names {
		c := s.bootAgg[k]
		slog.Printf("bootAgg event=%s count=%d first=%s last=%s service=%s maps=%v",
			k, c.n, c.first.Format("15:04:05.000"), c.last.Format("15:04:05.000"),
			s.Log.Prefix(), s.ownSpaces)
	}
	s.bootAgg = map[string]*bootCell{}
}

// frameSummaryLine renders the per-session summary line (5s loop and the
// disconnect line share the format). unacked = client's latest b8 tail seq
// minus our last acked client seq — the exact wedge signature of the
// 2026-12-25 C0-token crash (docs/fix-log-20261225-c0-token-ack.md).
func frameSummaryLine(sess *session.Session) string {
	if sess == nil {
		return "sess=- rx=0 tx=0 dup=0 unacked=0 state=-"
	}
	unacked := sess.LastClientSeq - sess.LastAckedClientSeq
	if unacked < 0 {
		unacked = 0
	}
	return fmt.Sprintf("sess=%s rx=%d tx=%d dup=%d unacked=%d state=%v",
		frameSid(sess), sess.RxN, sess.TxN, sess.DupTotal, unacked, sess.State)
}

// FrameSummaryLoop logs one line per live session every interval, ordered
// by session tag (sessionsSnapshot), on the MAIN log — low frequency by
// design, so it stays on regardless of TW2_FRAMELOG. LOG ONLY.
func (s *Server) FrameSummaryLoop(interval time.Duration) {
	for {
		select {
		case <-s.stopCh:
			return
		case <-time.After(interval):
		}
		for _, ss := range s.sessionsSnapshot() {
			s.Log.Infof("frameSummary %s", frameSummaryLine(ss))
		}
	}
}
