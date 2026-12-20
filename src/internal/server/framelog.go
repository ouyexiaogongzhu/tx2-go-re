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

	"tx2/internal/logg"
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
	title := frameTitle(pkt)
	if pkt[0] != 0x00 {
		// b801 client-interface envelope — structural title only.
		log.Infof("发 clientInterface(b801) %dB → %s", len(pkt), peer)
		log.Infof("发 clientInterface(b801) (%dB)", len(pkt))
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
		log.Infof("发 id=%x %s %dB → %s", id, title, len(pkt), peer)
		log.Infof("发 id=%x %s (%dB)", id, title, len(pkt))
	}
	logHexBlock(log, pkt)
}

// logRxFrame emits the go.exe-style receive record: 收 envelope line + raw
// hex block ("收包原文").
func logRxFrame(log *logg.Logger, which, peer string, pkt []byte) {
	log.Infof("收 %s 包 %s len=%d", which, peer, len(pkt))
	log.Infof("收包原文 (%dB)", len(pkt))
	logHexBlock(log, pkt)
}

func logHexBlock(log *logg.Logger, pkt []byte) {
	for off := 0; off < len(pkt); off += 16 {
		end := off + 16
		if end > len(pkt) {
			end = len(pkt)
		}
		log.Infof("    % x", pkt[off:end])
	}
}
