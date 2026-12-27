package server

// fix/chanwrap 紅測（2026-12-27）：下行出口必須把 b8 01 方法幀封裝成 9c01
// 通道幀。Golden 原件 capture/golden-session-1222/analysis/frames.json：
//   idx 4685 f1 30B  seq=1388 echo=96020000（bodylen 0x0c）
//   idx 4687 bd 55B  seq=1389 echo=96020000（bodylen 0x25）
//   idx 44574 b3 217B seq=12973 echo=56210000（bodylen 0xc7）
// idx 4683(0x33,1387)→4685(1388)→4687(1389) 證 seq 是跨 op 共用的
// session channel counter（sess.B801ChanCtr，pre-inc）；echo 全等最後
// 上行 b8 尾 4B（sess.B8EchoTail，2697/2710 抽樣）。ORIG chanWrap@0x978500
// pseudo：sess+0x34==0（無 key）原樣返回；輸出 [9c 01][key][pkt 內容]
// [seq][echo][01]。b8 形 [b8 01][key][msgID][BE16 len][body][a6] 的頭 6B
// 與尾 4B 被替換／捨棄。golden 下行 40,967 幀 0 個 b8 01。

import (
	"bytes"
	"encoding/binary"
	"encoding/hex"
	"testing"
	"time"

)

const (
	goldenF1 = "9c01ba853d8af1000c0200000001000000150500006c0500009602000001"
	goldenBd = "9c01ba853d8abd0025020000005d15050000000000000000000000000000000000000000000000000000000000006d0500009602000001"
	// b3 idx 44574 全 217B。
	goldenB3 = "9c01ba853d8ab300c70200000060002100962450a3acc4e3cfebb0ddc8eb2363464644373030ccabd0e9b9db236ec3c5cfc2c2f0a3bf23722363454531313232d0e8d2aad7a2d2e2b5c4cac7a3ba236ebcd3c8ebc3c5c5c9baf3a3acc4e3bdabb2bbd4d9cadcb5bdcfc9b7a8b1a3bba4a3acc3bfb4ceb1bbbbf7b0dcb6bcbbe1d2bbb6a8cbf0caa7a3acb2a2c7d2d3d0bfc9c4dccadcb5bdc6e4cbfccde6bcd2b5c4b9a5bbf7a1a3022680025d28284b015508b0ddcaa6c8ebc3c54b02550074284b025504c0ebbfaa4b03550074652ead3200005621000001"
	// live gate log 19:35:18.116 b8 直送對白幀（run/cluster-manual-obs-9da78db.log n=30726）。
	liveB3 = "b80182ad1aadb3007b052000008800000058b6bccbb5c5aed7d3d6aed1d4b2bbbfc9d0c5a3acd4bdcac7c3c0c0f6b5c4c5aed7d3d0c4b3a6d4bdcac7b4f5b6bea3acd4f5c3b4c4e3cac7cfebced2c0b4d1e9d6a4d5e2d2bbcbb5b7a8c3b4a3bfe0debac7bac7a1ada1ad021880025d28284b015508b4f2e95fc9ccb5ea4b02550074652e00000000"
)

// b8FromGolden 把 golden 9c01 幀還原成 Go builder 的 b8 形輸入：
// [b8 01][key][msgID][BE16 len][body][a6=0]。
func b8FromGolden(t *testing.T, goldenHex string) []byte {
	t.Helper()
	g, err := hex.DecodeString(goldenHex)
	if err != nil || len(g) < 18 || g[0] != 0x9c || g[1] != 0x01 {
		t.Fatalf("bad golden vector: %v", err)
	}
	bl := int(binary.BigEndian.Uint16(g[7:9]))
	if len(g) != 18+bl {
		t.Fatalf("golden len mismatch: %d != 18+%d", len(g), bl)
	}
	out := make([]byte, 0, 13+bl)
	out = append(out, 0xb8, 0x01)
	out = append(out, g[2:6]...) // key slot
	out = append(out, g[6:9+bl]...)
	out = append(out, 0, 0, 0, 0) // a6 slot（呼叫端可為 0，封裝時捨棄）
	return out
}

func TestChanWrapGolden9c01Downlink(t *testing.T) {
	cases := []struct {
		name, golden string
		ctr          uint32
	}{
		{"f1", goldenF1, 1388},
		{"bd", goldenBd, 1389},
		{"b3", goldenB3, 12973},
	}
	for _, tc := range cases {
		t.Run(tc.name, func(t *testing.T) {
			g, _ := hex.DecodeString(tc.golden)
			bl := int(binary.BigEndian.Uint16(g[7:9]))
			s, sess, rx := c2c3AckHarness(t, "v", nil, 0x8a3d85ba, tc.ctr)
			copy(sess.B8EchoTail[:], g[13+bl:17+bl]) // echo = golden 槽原值
			s.rawSend(sess, b8FromGolden(t, tc.golden))
			buf := make([]byte, 65535)
			rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
			n, _, err := rx.ReadFromUDP(buf)
			if err != nil {
				t.Fatalf("no downlink frame: %v", err)
			}
			if got := hex.EncodeToString(buf[:n]); got != tc.golden {
				t.Fatalf("wrapped frame != golden\ngot:  %s\nwant: %s", got, tc.golden)
			}
			if sess.B801ChanCtr != tc.ctr+1 {
				t.Fatalf("B801ChanCtr=%d, want %d (pre-inc 值送出後自增)", sess.B801ChanCtr, tc.ctr+1)
			}
		})
	}
}

// 無 key session（pre-b801）的 b8 幀必須原樣通過（ORIG pseudo：sess+0x34==0
// 原樣返回；golden 登入前階段仍是 b8/00 形）。
func TestChanWrapKeylessPassthrough(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0, 7)
	b8 := b8FromGolden(t, goldenF1)
	s.rawSend(sess, b8)
	buf := make([]byte, 65535)
	rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
	n, _, err := rx.ReadFromUDP(buf)
	if err != nil {
		t.Fatalf("no frame: %v", err)
	}
	if got := hex.EncodeToString(buf[:n]); got != hex.EncodeToString(b8) {
		t.Fatalf("keyless b8 must pass through unchanged\ngot:  %s\nwant: %s", got, hex.EncodeToString(b8))
	}
}

// live 對白幀：結構期望＝[9c01][sess key][live[6:len-4]][seq][echo][01]。
func TestChanWrapLiveDialogFrame(t *testing.T) {
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0xad1aad82, 42)
	copy(sess.B8EchoTail[:], []byte{0x21, 0x56, 0x00, 0x00})
	live, err := hex.DecodeString(liveB3)
	if err != nil {
		t.Fatalf("hex: %v", err)
	}
	s.rawSend(sess, live)
	buf := make([]byte, 65535)
	rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
	n, _, err := rx.ReadFromUDP(buf)
	if err != nil {
		t.Fatalf("no frame: %v", err)
	}
	got := buf[:n]
	want := make([]byte, 0, len(live)+10)
	want = append(want, 0x9c, 0x01)
	var k [4]byte
	binary.LittleEndian.PutUint32(k[:], 0xad1aad82)
	want = append(want, k[:]...)
	want = append(want, live[6:len(live)-4]...)
	var sq [4]byte
	binary.LittleEndian.PutUint32(sq[:], 42)
	want = append(want, sq[:]...)
	want = append(want, 0x21, 0x56, 0x00, 0x00, 0x01)
	if hex.EncodeToString(got) != hex.EncodeToString(want) {
		t.Fatalf("live b3 wrap mismatch\ngot:  %x\nwant: %x", got, want)
	}
}

// chanWrapWant 依 ORIG chanWrap@0x978500 規則組出 b8 幀的期望 wire 形
//（seq/echo 明確給定；golden 逐 byte 錨定在 TestChanWrapGolden9c01Downlink）。
func chanWrapWant(b8 []byte, key, seq uint32, echo [4]byte) []byte {
	out := make([]byte, 0, len(b8)+10)
	out = append(out, 0x9c, 0x01)
	var k [4]byte
	binary.LittleEndian.PutUint32(k[:], key)
	out = append(out, k[:]...)
	out = append(out, b8[6:len(b8)-4]...)
	var sq [4]byte
	binary.LittleEndian.PutUint32(sq[:], seq)
	out = append(out, sq[:]...)
	out = append(out, echo[:]...)
	out = append(out, 0x01)
	return out
}

// chanWrapMatchCount 數 frames 中以真線形（9c01＋sess key＋b8 內容段）送達
// 的 b8 幀；seq/echo 不 pin（由 golden 測試錨定），op/len/body 逐 byte 比對。
func chanWrapMatchCount(frames [][]byte, b8 []byte, key uint32) int {
	inner := b8[6 : len(b8)-4]
	n := 0
	for _, f := range frames {
		if len(f) != 15+len(inner) || f[0] != 0x9c || f[1] != 0x01 || f[len(f)-1] != 0x01 {
			continue
		}
		if binary.LittleEndian.Uint32(f[2:6]) != key || !bytes.Equal(f[6:6+len(inner)], inner) {
			continue
		}
		n++
	}
	return n
}
