package server

// c1_entprop_test.go — AoI entprop c1（lv 同步）golden：ORIG 幀形
// [9c01][key4][c1][lenBE16=0005][eid u32][lv u8][seq4][ack4][01]
//（props-deep-20261230 §2：BuildLvPropUpdate@0x8115a0 body=[u8 lv]；
// 捕獲實例 9c01d43d9423c10005c60c500002…）。此測試驗證 grid dispatch
// enter 路徑對「其他實體」補送 c1，Level==0 不發。

import (
	"bytes"
	"encoding/binary"
	"testing"
	"time"

	"tx2/internal/logg"
	"tx2/internal/session"
)

// TestC1EntpropOnAoIEnter — monster 進入玩家視野：createEntity 後必須
// 跟一幀 0xc1 body=[eid u32][lv u8]。
func TestC1EntpropOnAoIEnter(t *testing.T) {
	s := New(nil, nil)
	d1GridInit(s)
	sessP := session.New(&logg.Logger{}, 1)
	ln := d1UDPCapture(t, s, sessP)
	defer ln.Close()
	sessP.PreEntryDone = true

	p := &aoiEntry{Key: worldKey(2, 1), Sess: sessP, EID: 2, WireEID: 2,
		SpaceID: 1, Type: 4, Name: "P", Pos: [3]float64{1582, 0, -302}, Level: 10}
	m := d1Monster(101, 1602, -302)
	m.Level = 5
	s.worldSet(p.Key, p)
	s.worldSet(m.Key, m)

	s.grid.noteCreated(m)
	s.grid.noteCreated(p) // p 入格 → reconcile 觸發 OnEnter(p,m)
	s.grid.dispatch()

	// 收幀：抓 0xc1 且 body = eid=101 + lv=5。
	var c1 *bytes.Buffer
	deadline := time.Now().Add(time.Second)
	buf := make([]byte, 4096)
	for c1 == nil && time.Now().Before(deadline) {
		ln.SetReadDeadline(time.Now().Add(200 * time.Millisecond))
		n, _, err := ln.ReadFromUDP(buf)
		if err != nil {
			continue
		}
		f := buf[:n]
		if len(f) < 13 || f[0] != 0x9c || f[1] != 0x01 || f[6] != 0xc1 {
			continue
		}
		ln2 := int(f[7])<<8 | int(f[8])
		if ln2 != 5 || !bytes.Equal(f[9:13], []byte{101, 0, 0, 0}) || f[13] != 5 {
			t.Fatalf("unexpected c1 frame: %x", f)
		}
		c1 = bytes.NewBuffer(f)
	}
	if c1 == nil {
		t.Fatalf("no 0xc1 entprop frame captured after AoI enter")
	}

	// 第二隻 Level==0 monster：不得發 c1。
	m0 := d1Monster(102, 1602, -302)
	m0.Level = 0
	s.worldSet(m0.Key, m0)
	s.grid.noteCreated(m0)
	s.grid.dispatch()
	deadline = time.Now().Add(600 * time.Millisecond)
	for time.Now().Before(deadline) {
		ln.SetReadDeadline(time.Now().Add(150 * time.Millisecond))
		n, _, err := ln.ReadFromUDP(buf)
		if err != nil {
			continue
		}
		f := buf[:n]
		if len(f) >= 14 && f[0] == 0x9c && f[1] == 0x01 && f[6] == 0xc1 &&
			binary.LittleEndian.Uint32(f[9:13]) == 102 {
			t.Fatalf("lv0 monster got a c1 entprop frame: %x", f)
		}
	}
}
