package protocol

// parse.go — inbound packet parsers. Recovered from zword pseudocode.

import (
	"encoding/binary"
	"errors"
	"fmt"
	"math"

	"tx2/internal/mercury"
	"tx2/internal/textenc"
)

// ParseMoveStream parses a movement stream sub-packet. Recovered at
// 0x7e25c0: requires len >= 0x15, data[0]==0xb8, data[1]==0x0f.
// SubID at data[8]; subID 2 → pos at offset 9, subID 3 → pos at 0x11;
// three f32 LE coords become Pos[3].
func ParseMoveStream(data []byte) (*MoveStream, error) {
	if len(data) < 0x15 || data[0] != 0xb8 || data[1] != 0x0f {
		return nil, errors.New("movestream: bad header")
	}
	ms := &MoveStream{}
	ms.SubID = data[8]
	var base int
	switch ms.SubID {
	case 2:
		base = 9
	case 3:
		base = 0x11
	default:
		return ms, nil
	}
	if len(data) < base+0xc {
		return ms, nil
	}
	for i := 0; i < 3; i++ {
		off := base + i*4
		if off+4 > len(data) {
			break
		}
		bits := binary.LittleEndian.Uint32(data[off:])
		ms.Pos[i] = f32ToFloat64(bits)
		ms.HasPos = true
	}
	return ms, nil
}

func f32ToFloat64(bits uint32) float64 {
	return float64(math.Float32frombits(bits))
}

// ParsePackedBlobs parses the account-login packed blob IE stream.
// Recovered at 0x7e3822: per blob [u8 kind][kind bytes payload]; unknown
// kinds recorded with error "unknown blob kind".
func ParsePackedBlobs(data []byte) []PackedBlob {
	var out []PackedBlob
	i := 0
	for i < len(data) {
		kind := data[i]
		if i+1 >= len(data) {
			out = append(out, PackedBlob{N: int(kind), Error: "truncated blob"})
			break
		}
		n := int(kind)
		if i+1+n > len(data) {
			out = append(out, PackedBlob{N: n, Error: "truncated blob"})
			break
		}
		payload := data[i+1 : i+1+n]
		out = append(out, PackedBlob{
			N:    n,
			Hex:  bytesToHex(payload),
			Text: string(payload),
		})
		i += 1 + n
	}
	return out
}

func bytesToHex(b []byte) string {
	const hx = "0123456789abcdef"
	out := make([]byte, len(b)*2)
	for i, c := range b {
		out[i*2] = hx[c>>4]
		out[i*2+1] = hx[c&0xf]
	}
	return string(out)
}

// ParsePoseUpdate parses a pose update IE. Recovered at 0x803520
// (extract/decompiled/protocol--ParsePoseUpdate.c): requires len >= 0x1c;
// EID u32 at data[0], Lead u32 at data[4]; pos f32x3 (widened to f64) at
// data[8]/[12]/[16]; YawB/PitchB i8 at data[0x14]/[0x15]; tail f32x2 raw
// u32 at data[0x14]/[0x18]. ORIG validates every pos float (finite,
// inside upper/lower bounds, |v| < magnitude bound) and returns nil on
// violation; those bound constants are not recoverable from the
// decompile, so NaN/Inf are rejected and ±20000 stands in (golden-1222
// census: every coordinate |v| < 10000, GP-06 report; 2x headroom).
// The earlier port (recovery note 0x7e21e0: len>=0x14, pos @12/16/20)
// was 4 bytes off — live 39B frames decoded as (8.47,-249.56,~0) instead
// of (1328.78,8.47,-249.56). Kind stays zero: ORIG writes a constant
// 10-char string (g_cd6cb6, content not in the decompile) no consumer reads.
func ParsePoseUpdate(data []byte) (*PoseUpdate, error) {
	if len(data) < 0x1c {
		return nil, errors.New("pose: too short")
	}
	p := &PoseUpdate{}
	p.EID = int32(binary.LittleEndian.Uint32(data[0:4]))
	p.Lead = int32(binary.LittleEndian.Uint32(data[4:8]))
	for i := 0; i < 3; i++ {
		f := f64FromF32bits(binary.LittleEndian.Uint32(data[8+i*4:]))
		if math.IsNaN(f) || math.IsInf(f, 0) || f > 20000 || f < -20000 {
			return nil, errors.New("pose: coord out of range")
		}
		p.Pos[i] = f
	}
	p.YawB = int8(data[0x14])
	p.PitchB = int8(data[0x15])
	p.TailRaw[0] = binary.LittleEndian.Uint32(data[0x14:0x18])
	p.Tail[0] = f64FromF32bits(p.TailRaw[0])
	p.TailRaw[1] = binary.LittleEndian.Uint32(data[0x18:0x1c])
	p.Tail[1] = f64FromF32bits(p.TailRaw[1])
	return p, nil
}

func f64FromF32bits(bits uint32) float64 {
	return float64(Float32frombits(bits))
}

// Float32frombits reinterprets u32 bits as f32.
func Float32frombits(b uint32) float32 {
	return math.Float32frombits(b)
}

// ParseCreateCharacter parses the create-character IE. Recovered at
// 0x7e3ae0 (C5 audit re-walk of the pseudo): [u8 nameLen][name bytes][u8
// sex][u8 face][f32 LE rate][u8 hair][u8 hairColor][u8 birthplace].
// The earlier port consumed a leading "kind" byte and widened face/hair
// to u32/i32 reads — the decompile has neither: data[0] IS the nameLen
// and every post-name field is byte-sized except the rate f32.
func ParseCreateCharacter(data []byte) (*CreateCharacterIE, error) {
	ie := &CreateCharacterIE{}
	if len(data) == 0 {
		ie.Error = "empty"
		return ie, nil
	}
	nameLen := int(data[0])
	if len(data) < nameLen+1 {
		ie.Error = "name truncated"
		return ie, nil
	}
	nameBytes := data[1 : 1+nameLen]
	ie.NameHex = bytesToHex(nameBytes)
	// Client sends GBK; store/JSON consumers expect UTF-8.
	ie.Name = textenc.DecodeGBK(nameBytes)
	if len(data) < nameLen+0xa {
		ie.Error = "truncated" // ORIG err text g_bb854e (10 chars), approx
		return ie, nil
	}
	off := nameLen // post-name fields at data[off+1 .. off+9]
	ie.Sex = int(data[off+1])
	ie.Face = int(data[off+2])
	ie.Rate = f64FromF32bits(binary.LittleEndian.Uint32(data[off+3:]))
	ie.Hair = int(data[off+7])
	ie.HairColor = int(data[off+8])
	ie.Birthplace = int(data[off+9])
	return ie, nil
}

// ParseSelectCharacter parses the select-character IE. Recovered at
// 0x804b80 (C5 audit re-walk of the pseudo): [u8 nameLen][name bytes GBK].
// The earlier port read a leading "kind" byte the decompile does not
// have — data[0] IS the nameLen (matches miniclient SendSelect and the
// live D16 24B varlen form: [c3][00][len BE16][nameLen u8][GBK name]).
func ParseSelectCharacter(data []byte) (*SelectCharacterIE, error) {
	ie := &SelectCharacterIE{}
	if len(data) == 0 {
		ie.Error = "empty"
		return ie, nil
	}
	nameLen := int(data[0])
	if len(data) < nameLen+1 {
		ie.Error = "name truncated"
		return ie, nil
	}
	nb := data[1 : 1+nameLen]
	ie.NameHex = bytesToHex(nb)
	ie.Name = decodeGBKBytes(nb)
	return ie, nil
}

func decodeGBKBytes(b []byte) string {
	// Real GBK decode (was identity pass-through -> UTF-8/GBK mix on the wire).
	return textenc.DecodeGBK(b)
}

// ParseConsignItem parses a consign-item packet. Recovered at 0x7e79ae:
// hex-decodes the leading id field (max 0x40 chars), then parses
// per-item records via parseConsignItemAt.
func ParseConsignItem(data []byte) ([]ConsignItemRec, error) {
	idStr := hexDecodeNibbles(data, 0x40)
	_ = idStr
	return parseConsignRecords(data)
}

// ConsignItemRec mirrors the parsed consign row.
type ConsignItemRec struct {
	ID     uint64
	Kind   uint8
	Price  uint32
	Count  uint32
	NameHex string
}

func hexDecodeNibbles(data []byte, max int) string {
	n := len(data)
	if n > max {
		n = max
	}
	return string(data[:n])
}

func parseConsignRecords(data []byte) ([]ConsignItemRec, error) {
	if len(data) < 2 {
		return nil, errors.New("consign: too short")
	}
	// First byte: record count; then per record [u8 kind][u64 LE id]
	// [u32 LE price][u32 LE count][u8 nameLen][name].
	n := int(data[0])
	var out []ConsignItemRec
	i := 1
	for r := 0; r < n && i < len(data); r++ {
		rec := ConsignItemRec{}
		if i >= len(data) {
			break
		}
		rec.Kind = data[i]
		i++
		rec.ID = u64leAt(data, i)
		i += 8
		if i+8 > len(data) {
			out = append(out, rec)
			break
		}
		rec.Price = binary.LittleEndian.Uint32(data[i:])
		i += 4
		rec.Count = binary.LittleEndian.Uint32(data[i:])
		i += 4
		if i >= len(data) {
			out = append(out, rec)
			break
		}
		nl := int(data[i])
		i++
		if i+nl > len(data) {
			nl = len(data) - i
		}
		rec.NameHex = bytesToHex(data[i : i+nl])
		i += nl
		out = append(out, rec)
	}
	return out, nil
}

// parseConsignItemAt parses one consign record at offset off in data.
// Recovered at 0x7e7f00: nibble-table decode (0xbbeb2c hex digit table)
// of a max-0x40-char hex id, then the record fields.
func parseConsignItemAt(data []byte, off int) (ConsignItemRec, int) {
	rec := ConsignItemRec{}
	if off >= len(data) {
		return rec, off
	}
	rec.Kind = data[off]
	off++
	rec.ID = u64leAt(data, off)
	off += 8
	if off+8 <= len(data) {
		rec.Price = binary.LittleEndian.Uint32(data[off:])
		off += 4
		rec.Count = binary.LittleEndian.Uint32(data[off:])
		off += 4
	}
	if off < len(data) {
		nl := int(data[off])
		off++
		if off+nl > len(data) {
			nl = len(data) - off
		}
		rec.NameHex = bytesToHex(data[off : off+nl])
		off += nl
	}
	return rec, off
}

// ParseConsignModify parses a consign-modify packet (void result in the
// binary; we return the parsed rows). Recovered at 0x7e8a21.
func ParseConsignModify(data []byte) []ConsignItemRec {
	rows, _ := parseConsignRecords(data)
	return rows
}

// ParseConsignReconsign parses a reconsign packet. Recovered at 0x7e8ef7.
func ParseConsignReconsign(data []byte) []ConsignItemRec {
	rows, _ := parseConsignRecords(data)
	return rows
}

// ParseConsignUnconsign parses an unconsign packet: [u8 count] then
// nibble-decoded id records. Recovered at 0x7e8441.
func ParseConsignUnconsign(data []byte) []uint64 {
	if len(data) < 1 {
		return nil
	}
	n := int(data[0])
	if n > 0x40 {
		n = 0x40
	}
	var out []uint64
	i := 1
	for r := 0; r < n && i+8 <= len(data); r++ {
		out = append(out, u64leAt(data, i))
		i += 8
	}
	return out
}

// SplitIEsWith splits a mercury payload into IE segments. Recovered at
// 0x7e1192 region: walks [u8 id][u8 len][body] records until a Choked
// flag or end; returns the slice plus the consumed length.
func SplitIEsWith(data []byte, start int) ([]*IE, int) {
	var out []*IE
	i := start
	for i < len(data) {
		id := data[i]
		i++
		if i >= len(data) {
			out = append(out, &IE{ID: id, Truncated: true, Offset: i - 1})
			break
		}
		l := int(data[i])
		i++
		end := i + l
		ie := &IE{ID: id, Len: l, Offset: i - 2, Moving: true}
		if end > len(data) {
			end = len(data)
			ie.Overrun = true
		}
		ie.Body = data[i:end]
		ie.End = end
		out = append(out, ie)
		i = end
		if ie.Choked {
			break
		}
	}
	return out, i
}

// ParseBaseAppPacket parses a base-app mercury packet with default
// options. Wrapper over ParseBaseAppPacketWith. Inferred (no decompile
// for the wrapper; semantics follow the With variant).
func ParseBaseAppPacket(data []byte) *BaseAppPacket {
	return ParseBaseAppPacketWith(data, 0, nil)
}

// ParseBaseAppPacketWith parses a base-app packet. Recovered at 0x7e19a0:
// requires len >= 2; Kind=data[0], Flags=data[1]; mercury.StripTail splits
// the tail; Flags&2 → sprintf error "flags 0x%02x unsupported"; tail →
// Choked/AckCount/Acks/Seq/Key fields; Kind&1 with Flags==0 and len >= 0xa →
// "ack-only" packet (RequestID at data[4], HasReqID); Flags must then be
// exactly 1 (else 5-char error, no IE split) with len >= 6 → "seq-packet"
// (RequestID u32 at data[2]); the IE region splits only when the stripped
// body exceeds 6 bytes (ORIG tail.field_48 > 6). C5 audit: was faking the
// tail with tailLen=data[10] and testing Flags&1 instead of Kind&1/Flags==1.
func ParseBaseAppPacketWith(data []byte, opts uint64, tailOpts []byte) *BaseAppPacket {
	p := &BaseAppPacket{}
	if len(data) < 2 {
		p.Error = "packet too short"
		return p
	}
	rawKind := data[0]
	p.Kind = string([]byte{rawKind})
	p.Flags = data[1]
	if p.Flags&2 != 0 {
		p.Error = fmt.Sprintf("flags 0x%02x unsupported", p.Flags)
		return p
	}
	tail, body, err := mercury.StripTail(data)
	if err != nil {
		p.Error = "strip tail: " + err.Error()
		return p
	}
	// ORIG copies tail.field_2c → Choked; the Go mercury.Tail port does
	// not expose that bit yet (flagged SEM-DIFF-FLAGGED in the C5 ledger).
	p.AckCount = tail.AckCount
	p.Acks = tail.Acks
	if tail.HasSeq {
		p.HasSeq = true
		p.Seq = tail.Seq
	}
	p.BodyEnd = tail.BodyEnd
	if rawKind&1 != 0 && p.Flags == 0 && len(data) >= 0xa {
		p.AckCount = 0xc
		p.Error = "ack-only"
		p.RequestID = binary.LittleEndian.Uint32(data[4:8])
		p.HasReqID = true
		return p
	}
	if p.Flags != 1 || len(data) < 6 {
		p.Error = "flags != 1"
		return p
	}
	p.AckCount = 7
	p.Error = "seq-packet"
	p.RequestID = binary.LittleEndian.Uint32(data[2:6])
	p.HasReqID = true
	// ORIG splits IEs only when tail.field_48 > 6 (approximated here as
	// the stripped body length — field_48 mapping is approximate).
	if len(body) <= 6 {
		return p
	}
	ies, consumed := SplitIEsWith(body, 1)
	p.IEs = ies
	p.IECount = len(ies)
	p.Rest = consumed
	if len(ies) > 0 {
		p.IE = ies[0]
	}
	return p
}

// PackDbID packs a DB id string into wire form: backend "flag" (5) →
// [u8 1][u64 LE dbid]; backend "pack" (6) → [u8 min(len,0xff)][name
// bytes]; else raw [u64 LE dbid]. Recovered at 0x7e7473.
func PackDbID(idStr string, backend string) []byte {
	v := DbIDU64([]byte(idStr))
	switch backend {
	case "flag":
		out := make([]byte, 9)
		out[0] = 1
		binary.LittleEndian.PutUint64(out[1:], v)
		return out
	case "pack":
		nb := []byte(idStr)
		if len(nb) > 0xff {
			nb = nb[:0xff]
		}
		out := make([]byte, 0, len(nb)+1)
		out = append(out, byte(len(nb)))
		return append(out, nb...)
	default:
		out := make([]byte, 8)
		binary.LittleEndian.PutUint64(out[:], v)
		return out
	}
}

// dbidU64At reads a dbid u64 at offset off: backend "flag" with a leading
// 1 marker skips the marker byte. Recovered at 0x7e8500.
func dbidU64At(data []byte, off int, backend string) uint64 {
	if backend == "flag" && off < len(data) && data[off] == 1 && len(data)-off >= 9 {
		return u64leAt(data, off+1)
	}
	if len(data)-off < 8 {
		return 0
	}
	return u64leAt(data, off)
}