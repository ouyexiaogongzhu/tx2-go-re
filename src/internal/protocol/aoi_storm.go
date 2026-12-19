package protocol

// aoi_storm.go — ORIG 9c01 AoI channel storm builders (Task E, 2026-12-17).
//
// Ground truth: capture/t10/t10_origF.txt (ORIG tw2106serverc v1.0.106 live
// VM capture, 697 frames; 664 9c01 channel frames after CCP 0007). Decoded
// 2026-12-17 Task E:
//
// Channel envelope: [9c 01][key u32 LE][ieId u8][payload].
//
// Channel seq: every 9c01/9801 frame sent on the session channel carries a
// seq = 0-based index of that frame in the session channel stream (origF:
// 3x 9801 auth pushes + 1x 9c01 create-ack precede the storm, so the first
// storm frame seq=4). 0x0c/0x0a carry it as u8 (wraps mod 256); 0x33 as u32.
//
// 0x33 detailedPosition (44B frame / 37B payload):
//   [u32 LE eid][f32 x][f32 y][f32 z][f32 hx][f32 hy][f32 hz]
//   [u32 LE seq][u24 000000][u8 01][u8 01]
//
// 0xed shapeshift (30B frame / 23B payload, player world-entry, static):
//   [00][0c][u16 LE 02][u32 LE 00000000][u16 LE 0002][u32 LE 0]
//   [u16 LE 0000][u16 LE 0005][u32 LE 0][u8 01][u8 01]
//
// 0x0c attr row (21B frame / 14B payload):
//   [u32 LE tag(eid)][u8 a][u16 LE seq][u16 LE x][u16 LE y][u8 00][u8 01][u8 01]
//   a = 0x0a+i for appearance-carrying NPC rows (families 0x20/0x30/0x40),
//   0x00 for monster rows (0x11/0x21). x/y = 0 on entry (seq carries the
//   channel counter; the old "x generation" reading was the seq high byte).
//
// 0x0a avatarUpdate (variable frame; body = 24 fixed + runs + seq + tail8):
//   [00][b1 = bodylen-11][u32 LE eid][u16 LE u6][f32 x][f32 y][f32 z]
//   [u32 LE u20][00][runs...][u16 LE seq][00 00 00 00 00 01 01]
//   runs shape A (eid families 0x11/0x21/0x30):
//     [u16 LE rid][u8 01][u8 N][blob N][u8 02][u8 00]
//   runs shape B (eid families 0x20/0x40):
//     [u8 N][blob N][u8 01][u8 00]
//   u6 = avatar class byte (ORIG: 0x61 monster 0x11xx, 0x77 NPC 0x20xx,
//   0x13 NPC 0x30xx, 0x2a 0x40xx, 0x7a NPC 0x21xx).
//   u20 = u32 LE, hi16 = per-entity variant id, lo16 = 0.

// BuildChanDetailedPosition builds the ORIG 9c01/0x33 detailedPosition frame
// (44B). eid = wire entity id; pos/heading f32 triples; seq = session channel
// frame counter (u32, no wrap in practice).
func BuildChanDetailedPosition(key, eid, seq uint32, pos, heading [3]float32) []byte {
	out := make([]byte, 0, 44)
	out = append(out, 0x9c, 0x01)
	out = append(out, le32(key)...)
	out = append(out, 0x33)
	out = append(out, le32(eid)...)
	for i := 0; i < 3; i++ {
		out = append(out, f32bits(pos[i])...)
	}
	for i := 0; i < 3; i++ {
		out = append(out, f32bits(heading[i])...)
	}
	out = append(out, le32(seq)...)
	out = append(out, 0x00, 0x00, 0x00, 0x01, 0x01)
	return out
}

// chanShapeshiftBody is the ORIG player world-entry 0xed shapeshift payload
// (origF fr023, byte-exact static): form 0x0002, stance 0x0005, rest zero.
var chanShapeshiftBody = []byte{
	0x00, 0x0c, 0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x01, 0x01,
}

// BuildChanShapeshift builds the ORIG 9c01/0xed shapeshift frame (30B),
// sent once for the entering player right after its 0x33. The seq u32 at
// body[14:18] is the frame's own 0-based session-channel index (chanWrap
// seq): origF fr023 carries seq=5 because 5 channel frames (3x 9801 auth +
// 1x 9c01 create-ack + the player 0x33) precede it. Go used to bake the
// constant 05 00 00 00 — wrong whenever the session channel base != 0.
func BuildChanShapeshift(key uint32, seq uint32) []byte {
	body := make([]byte, len(chanShapeshiftBody))
	copy(body, chanShapeshiftBody)
	body[14] = byte(seq)
	body[15] = byte(seq >> 8)
	body[16] = byte(seq >> 16)
	body[17] = byte(seq >> 24)
	out := make([]byte, 0, 30)
	out = append(out, 0x9c, 0x01)
	out = append(out, le32(key)...)
	out = append(out, 0xed)
	out = append(out, body...)
	return out
}

// BuildChanAttrRow builds the ORIG 9c01/0x0c attr row frame (21B). tag =
// wire eid; a = attr group byte (0x0a+i appearance NPCs, 0 monsters);
// seq = channel counter u8; x = refresh generation (0 on entry).
func BuildChanAttrRow(key, tag uint32, a byte, seq uint16, x, y uint16) []byte {
	out := make([]byte, 0, 21)
	out = append(out, 0x9c, 0x01)
	out = append(out, le32(key)...)
	out = append(out, 0x0c)
	out = append(out, le32(tag)...)
	out = append(out, a)
	out = append(out, le16(seq)...)
	out = append(out, le16(x)...)
	out = append(out, le16(y)...)
	out = append(out, 0x00, 0x01, 0x01)
	return out
}

// BuildChanAvatarUpdate builds the ORIG 9c01/0x0a avatarUpdate frame
// (variable length). runs is the raw run region (shape A/B above) appended
// verbatim between the leading 00 marker and the seq byte.
func BuildChanAvatarUpdate(key, eid uint32, u6 uint16, pos [3]float32, u20 uint32, runs []byte, seq uint16) []byte {
	body := make([]byte, 0, 32+len(runs))
	body = append(body, 0x00)
	b1Idx := len(body)
	body = append(body, 0) // b1 = bodylen-11, filled below
	body = append(body, le32(eid)...)
	body = append(body, le16(u6)...)
	for i := 0; i < 3; i++ {
		body = append(body, f32bits(pos[i])...)
	}
	body = append(body, le32(u20)...)
	body = append(body, 0x00)
	body = append(body, runs...)
	body = append(body, le16(seq)...)
	body = append(body, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01, 0x01)
	body[b1Idx] = byte(len(body) - 11)
	out := make([]byte, 0, 7+len(body))
	out = append(out, 0x9c, 0x01)
	out = append(out, le32(key)...)
	out = append(out, 0x0a)
	out = append(out, body...)
	return out
}

// ChanAvRunA encodes a shape-A appearance run: [u16 LE rid][u8 01][u8 N]
// [blob N][u8 02][u8 00].
func ChanAvRunA(rid uint16, blob []byte) []byte {
	out := make([]byte, 0, 6+len(blob))
	out = append(out, le16(rid)...)
	out = append(out, 0x01, byte(len(blob)))
	out = append(out, blob...)
	out = append(out, 0x02, 0x00)
	return out
}

// ChanAvRunB encodes a shape-B appearance run: [N][blob N][01][00].
func ChanAvRunB(blob []byte) []byte {
	out := make([]byte, 0, 4+len(blob))
	out = append(out, byte(len(blob)))
	out = append(out, blob...)
	out = append(out, 0x01, 0x00)
	return out
}

// ChanAvRunC encodes a shape-C appearance run (NPC families 0x20/0x21):
// [u8 N1][blob N1][u8 01][u8 N2][blob N2][u8 02][u8 X][u8 00].
func ChanAvRunC(n1 int, blob1 []byte, n2 int, blob2 []byte, x byte) []byte {
	out := make([]byte, 0, 6+len(blob1)+len(blob2))
	out = append(out, byte(n1))
	out = append(out, blob1...)
	out = append(out, 0x01, byte(n2))
	out = append(out, blob2...)
	out = append(out, 0x02, x, 0x00)
	return out
}
