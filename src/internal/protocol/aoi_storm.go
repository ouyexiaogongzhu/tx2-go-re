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
//   [u32 LE seq][u32 LE X = client uplink tail echo (B8EchoTail)][u8 01]
//
// 0xed shapeshift (30B frame / 23B payload, player world-entry, static):
//   [00][0c][u16 LE 02][u32 LE 00000000][u16 LE 0002][u32 LE 0]
//   [u16 LE 0000][u16 LE 0005][u32 LE 0][u32 LE X = client uplink
//   tail echo][u8 01]  (body[18:22] = echo, crash-43e12f fix)
//
// 0x0c attr row (21B frame / 14B payload):
//   [u32 LE tag(eid)][u8 a][u32 LE seq][u32 LE X = client uplink tail
//   echo][u8 01]
//   a = 0x0a+i for appearance-carrying NPC rows (families 0x20/0x30/0x40),
//   0x00 for monster rows (0x11/0x21). The old [u16 seq][u16 x][u16 y][00]
//   reading mis-parsed the trailer: golden-session-1222 (1,164 frames)
//   shows seq is the full u32 channel counter (210..18464, high byte 0
//   only because counters stay < 65536) and bytes[16:20] are the X echo
//   u32 (203/213/13853...), never 0x01000000. origF t10 matched the old
//   shape only because that harness client's uplink tail was literally
//   00 00 00 01 (ORIG echoes it verbatim — crash-43e12f).
//
// 0x0a avatarUpdate (variable frame; body = 24 fixed + runs + seq + tail8):
//   [00][b1 = bodylen-11][u32 LE eid][u16 LE u6][f32 x][f32 y][f32 z]
//   [u32 LE u20][00][runs...][u32 LE seq][u32 LE X = client uplink tail
//   echo][01]  (9B trailer, crash-43e12f fix)
//   runs shape A (eid families 0x11/0x21/0x30):
//     [u16 LE rid][u8 01][u8 N][blob N][u8 02][u8 00]
//   runs shape B (eid families 0x20/0x40):
//     [u8 N][blob N][u8 01][u8 00]
//   u6 = avatar class byte (ORIG: 0x61 monster 0x11xx, 0x77 NPC 0x20xx,
//   0x13 NPC 0x30xx, 0x2a 0x40xx, 0x7a NPC 0x21xx).
//   u20 = u32 LE, hi16 = per-entity variant id, lo16 = 0.

// BuildChanDetailedPosition builds the ORIG 9c01/0x33 detailedPosition frame
// (44B). eid = wire entity id; pos/heading f32 triples; seq = session channel
// frame counter (u32, no wrap in practice); echo = client uplink tail echo
// (sess.B8EchoTail) — chanWrap@0x978500 writes [seq][X=obj+0x60][01] on every
// 9c01 frame. Hardcoding 00 00 00 01 here was crash-43e12f (pk-1fae9de2).
func BuildChanDetailedPosition(key, eid, seq uint32, pos, heading [3]float32, echo [4]byte) []byte {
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
	out = append(out, echo[0], echo[1], echo[2], echo[3], 0x01)
	return out
}

// chanShapeshiftBody is the ORIG player world-entry 0xed shapeshift payload
// (origF fr023, byte-exact static): form 0x0002, stance 0x0005, rest zero.
var chanShapeshiftBody = []byte{
	0x00, 0x0c, 0x02, 0x00, 0x00, 0x00, 0x02, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x01,
}

// BuildChanShapeshift builds the ORIG 9c01/0xed shapeshift frame (30B),
// sent once for the entering player right after its 0x33. The seq u32 at
// body[14:18] is the frame's own 0-based session-channel index (chanWrap
// seq): origF fr023 carries seq=5 because 5 channel frames (3x 9801 auth +
// 1x 9c01 create-ack + the player 0x33) precede it. Go used to bake the
// constant 05 00 00 00 — wrong whenever the session channel base != 0.
// body[18:22] (trailer X) is the client uplink tail echo (sess.B8EchoTail),
// NOT the baked 00 00 00 01 — crash-43e12f (pk-1fae9de2).
func BuildChanShapeshift(key uint32, seq uint32, echo [4]byte) []byte {
	body := make([]byte, len(chanShapeshiftBody))
	copy(body, chanShapeshiftBody)
	body[14] = byte(seq)
	body[15] = byte(seq >> 8)
	body[16] = byte(seq >> 16)
	body[17] = byte(seq >> 24)
	copy(body[18:22], echo[:])
	out := make([]byte, 0, 30)
	out = append(out, 0x9c, 0x01)
	out = append(out, le32(key)...)
	out = append(out, 0xed)
	out = append(out, body...)
	return out
}

// BuildChanAttrRow builds the ORIG 9c01/0x0c attr row frame (21B). tag =
// wire eid; a = attr group byte (0x0a+i appearance NPCs, 0 monsters);
// seq = full u32 channel counter; echo = client uplink tail echo
// (sess.B8EchoTail) — golden-session-1222 layout [tag][a][seq u32][X u32][01]
// verified frame-by-frame (crash-43e12f; old [u16 seq][x][y] reading baked
// 0x01000000 into the X slot).
func BuildChanAttrRow(key, tag uint32, a byte, seq uint32, echo [4]byte) []byte {
	out := make([]byte, 0, 21)
	out = append(out, 0x9c, 0x01)
	out = append(out, le32(key)...)
	out = append(out, 0x0c)
	out = append(out, le32(tag)...)
	out = append(out, a)
	out = append(out, le32(seq)...)
	out = append(out, echo[0], echo[1], echo[2], echo[3], 0x01)
	return out
}

// BuildChanAvatarUpdate builds the ORIG 9c01/0x0a avatarUpdate frame
// (variable length). runs is the raw run region (shape A/B above) appended
// verbatim between the leading 00 marker and the seq byte.
//
// P2b-aoistorm (2026-12-24, golden-session-1222 長窗 5,014 AOI 幀重diff):
// body[24]（runs 前一槽）並非恆 0x00——ORIG 依 eid 族給 marker：族 0x50
// (u6=0x5a) 與 0x70 (u6=0x78) 帶 0x01（20/582 幀：18×0x50＋2×0x70），
// 其餘族（0x11/0x20/0x21/0x30/0x40/0x90）帶 0x00。Go 原硬編碼 0x00，
// 長窗對賬在該 20 幀各爆 1 byte（seq=4775 等首揭）。marker 現由 eid 推導
// （chanRunMarker），既有呼叫端與測試（全為 0x00 族）行為不變。
func BuildChanAvatarUpdate(key, eid uint32, u6 uint16, pos [3]float32, u20 uint32, runs []byte, seq uint32, echo [4]byte) []byte {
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
	body = append(body, chanRunMarker(eid)) // runs 前綴 marker：0x01 僅族 0x50/0x70（golden-1222 歸因）
	body = append(body, runs...)
	body = append(body, le32(seq)...)
	body = append(body, echo[0], echo[1], echo[2], echo[3], 0x01)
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

// chanRunMarker returns the ORIG pre-runs marker byte of the 0x0a
// avatarUpdate body slot right before the run region: 0x01 for eid
// families 0x50 (u6=0x5a) and 0x70 (u6=0x78), 0x00 for every other
// family. 归因：capture/golden-session-1222/analysis/frames.json 5,014
// AOI 帧（phase1+phase2 down 9c01）——(family,u6,marker) 分布
// 0x50/0x5a/01×18、0x70/0x78/01×2、其餘全 00（0x11×303、0x20×29、
// 0x21×207、0x30×19、0x40×3、0x90×1）。byte6（op）與 seq 槽歸因見
// aoi_storm_golden1222_longwin_test.go 頭註。
func chanRunMarker(eid uint32) byte {
	switch eid >> 16 {
	case 0x50, 0x70:
		return 0x01
	}
	return 0x00
}
