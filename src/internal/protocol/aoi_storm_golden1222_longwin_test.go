package protocol

// aoi_storm_golden1222_longwin_test.go — P2b-aoistorm 長窗鎖定（2026-12-24）。
//
// 逐位址歸因結論（corpus＝capture/golden-session-1222/analysis/frames.json
// phase1+phase2 down 9c01，AOI 四型共 5,014 幀；源碼＝ORIG
// extract/decompiled/server--__*Server.onBaseAppPacketLocked.c（0x9502c0））：
//
//  1. byte6 對 AOI 四型（0x33/0xed/0x0c/0x0a）為「真固定 op」：golden 5,014 幀
//     byte6 全程恆定（0x33 單型 2,561 幀同值——u32 遞增計數器的低字節不可能
//     停在 同值）。pk-11a36d57 v2「byte6＝u32 session seq」的觀察屬 15B
//     keepalive 族（0x9502c0:346-378：makeslice(0xf)、+2=key、+6=sess+0x58
//     計數器++、+0xa=client echo u32、+0xe=01），不適用於 AOI 四型。
//     因此 aoi_storm.go 固定 append 0x33/0xed/0x0c/0x0a 於 byte6 與 ORIG
//     位形「相符」，不是缺陷；把 byte6 改成計數器反而是錯誤修法。
//
//  2. AOI seq 槽（0x33@35..39、0xed@21..25、0x0c@12..16、0x0a@n-9..n-5）＝
//     單一 session 通道 u32 計數器（0-based；golden：首 AOI 0x33 seq=208＝
//     其前 9c01+9801 通道幀數；15B 族 A 計數器同源；過圖不重置——phase2 首
//     15B A=10888=phase1 通道總數，phase2 AOI seq 續 10897..19507）。
//     Go 以 nextSeq()/sess.B801ChanCtr 同構遞增（9801 走 chanSeqSend 同耗號）。
//
// 本測試以 846 幀 golden 原位（burst seq 208..907 連續窗＋全相抽樣，>256 幀）
// 鎖定：byte6 固定 op、seq 槽＝全域通道計數器、四個 builder 逐位元組重現
// golden（layout／seq／echo 位址歸因全鎖）。任何 baked seq 常數、u8 截斷、
// 或「byte6 改遞增」的改動都會在此爆掉。

import (
	"bytes"
	"encoding/hex"
	"math"
	"sort"
	"testing"
)

func g1222dec(t *testing.T, s string) []byte {
	t.Helper()
	b, err := hex.DecodeString(s)
	if err != nil {
		t.Fatalf("bad hex: %v", err)
	}
	return b
}

func g1222le32(b []byte, off int) uint32 {
	return uint32(b[off]) | uint32(b[off+1])<<8 | uint32(b[off+2])<<16 | uint32(b[off+3])<<24
}

func g1222le16(b []byte, off int) uint16 {
	return uint16(b[off]) | uint16(b[off+1])<<8
}

func g1222f32(b []byte, off int) float32 {
	return math.Float32frombits(g1222le32(b, off))
}

// g1222seqOff 回傳各型 seq 槽在幀內的位址（歸因表）。
func g1222seqOff(t *testing.T, op byte, n int) int {
	t.Helper()
	switch op {
	case 0x33:
		if n != 44 {
			t.Fatalf("0x33 len=%d want 44", n)
		}
		return 35
	case 0xed:
		if n != 30 {
			t.Fatalf("0xed len=%d want 30", n)
		}
		return 21
	case 0x0c:
		if n != 21 {
			t.Fatalf("0x0c len=%d want 21", n)
		}
		return 12
	case 0x0a:
		if n < 24 {
			t.Fatalf("0x0a len=%d too short", n)
		}
		return n - 9
	default:
		t.Fatalf("byte6=%02x 非 AOI 四型固定 op", op)
		return 0
	}
}

func g1222echo(b []byte, op byte, n int) []byte {
	switch op {
	case 0x33:
		return b[39:43]
	case 0xed:
		return b[25:29]
	case 0x0c:
		return b[16:20]
	default: // 0x0a
		return b[n-5 : n-1]
	}
}

func TestGolden1222LongWindowAOIStormWire(t *testing.T) {
	if len(golden1222Corpus) < 600 {
		t.Fatalf("corpus %d 幀 < 600 長窗門檻", len(golden1222Corpus))
	}

	opCount := map[byte]int{}
	seenSeq := make(map[uint32]struct{}, len(golden1222Corpus))
	var burst []uint32
	for _, gf := range golden1222Corpus {
		b := g1222dec(t, gf.hex)
		op := b[6]
		switch op {
		case 0x33, 0xed, 0x0c, 0x0a:
		default:
			t.Fatalf("seq=%d: byte6=%02x 非 AOI 四型固定 op", gf.seq, op)
		}
		// 長度族檢查（layout 鎖）
		switch op {
		case 0x33:
			if len(b) != 44 {
				t.Fatalf("seq=%d: 0x33 len=%d", gf.seq, len(b))
			}
		case 0xed:
			if len(b) != 30 {
				t.Fatalf("seq=%d: 0xed len=%d", gf.seq, len(b))
			}
		case 0x0c:
			if len(b) != 21 {
				t.Fatalf("seq=%d: 0x0c len=%d", gf.seq, len(b))
			}
		}
		// seq 槽位址歸因：golden 自帶的槽值必須等於 corpus 記錄的全域通道號
		so := g1222seqOff(t, op, len(b))
		if got := g1222le32(b, so); got != gf.seq {
			t.Fatalf("seq 槽 @%d: got %d want %d（op=%02x）", so, got, gf.seq, op)
		}
		// 幀尾 [..][01]
		if b[len(b)-1] != 0x01 {
			t.Fatalf("seq=%d: 幀尾=%02x want 01", gf.seq, b[len(b)-1])
		}
		opCount[op]++
		seenSeq[gf.seq] = struct{}{}
		if gf.seq >= 208 && gf.seq < 908 {
			burst = append(burst, gf.seq)
		}
	}

	// 反面證據鎖定：若 byte6 是遞增計數器低字節，單一值在 846 幀中
	// 期望值僅 ~3.3 次（846/256）；golden 0x33 有 367 幀同值——固定 op 實證。
	if opCount[0x33] < 300 {
		t.Fatalf("0x33 只出現 %d 次（<300）——byte6 固定 op 前提動搖", opCount[0x33])
	}

	// burst 前綴 seq 208..430 為 AOI-only 連續段（交錯的非 AOI 通道幀自 431 起）。
	sort.Slice(burst, func(i, j int) bool { return burst[i] < burst[j] })
	want := uint32(208)
	for _, s := range burst {
		if s == want {
			want++
		}
	}
	if want-1 < 430 {
		t.Fatalf("burst 連續前綴只到 %d，want ≥430（計數器非單一遞增）", want-1)
	}

	// 逐幀重建：四個 builder 以 golden 自身解析欄位＋全域通道號重現原位。
	for _, gf := range golden1222Corpus {
		b := g1222dec(t, gf.hex)
		key := g1222le32(b, 2)
		op := b[6]
		var echo [4]byte
		copy(echo[:], g1222echo(b, op, len(b)))
		var got []byte
		switch op {
		case 0x33:
			var pos, head [3]float32
			pos[0], pos[1], pos[2] = g1222f32(b, 11), g1222f32(b, 15), g1222f32(b, 19)
			head[0], head[1], head[2] = g1222f32(b, 23), g1222f32(b, 27), g1222f32(b, 31)
			got = BuildChanDetailedPosition(key, g1222le32(b, 7), gf.seq, pos, head, echo)
		case 0xed:
			got = BuildChanShapeshift(key, gf.seq, echo)
		case 0x0c:
			got = BuildChanAttrRow(key, g1222le32(b, 7), b[11], gf.seq, echo)
		case 0x0a:
			body := b[7:]
			if b1 := int(body[1]); len(body) != b1+11 {
				t.Fatalf("seq=%d: b1=%d bodylen=%d 不符", gf.seq, b1, len(body))
			}
			var pos [3]float32
			pos[0], pos[1], pos[2] = g1222f32(body, 8), g1222f32(body, 12), g1222f32(body, 16)
			runs := body[25 : len(body)-9]
			got = BuildChanAvatarUpdate(key, g1222le32(body, 2), g1222le16(body, 6),
				pos, g1222le32(body, 20), runs, gf.seq, echo)
		}
		if !bytes.Equal(got, b) {
			t.Fatalf("seq=%d op=%02x 重建不一致\n got  %x\n want %x", gf.seq, op, got, b)
		}
	}

	// marker 規則鎖（P2b 修點）：golden body[24] 必須等於 chanRunMarker(eid)
	// （0x01 僅 eid 族 0x50/0x70）；且 corpus 至少含 1 幀 marker=01，
	// 保護歸因覆蓋不被抽樣稀釋。
	markerOnes := 0
	for _, gf := range golden1222Corpus {
		b := g1222dec(t, gf.hex)
		if b[6] != 0x0a {
			continue
		}
		eid := g1222le32(b, 9)
		if mk := b[31]; mk != chanRunMarker(eid) {
			t.Fatalf("marker 規則: seq=%d eid=%08x golden=%02x rule=%02x",
				gf.seq, eid, mk, chanRunMarker(eid))
		}
		if b[31] == 0x01 {
			markerOnes++
		}
	}
	if markerOnes == 0 {
		t.Fatalf("corpus 無 marker=01 幀——0x50/0x70 族歸因失去覆蓋")
	}

	t.Logf("golden1222 長窗鎖定 OK：corpus=%d 幀（0x33=%d 0x0c=%d 0x0a=%d 0xed=%d），burst=%d，marker01=%d",
		len(golden1222Corpus), opCount[0x33], opCount[0x0c], opCount[0x0a], opCount[0xed], len(burst), markerOnes)
}
