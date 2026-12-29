package server

// entry_ccp_0008_test.go — docHasHead replay 路徑 0008 live 環境值紅測試
// (fix/replay-0008)：doc #3 spaceData(93B)/#4 Tod(22B) 原樣回放 golden 擕取的
// spaceID=1 與定格 worldTime=22236.39（空間環境不跟 live 走）。本測試鎖
// replay0008LiveEnvRewrite 的行為：spaceID = live e.SpaceID、Tod worldTime =
// live 時鐘（與 !docHasHead 同源 s.worldTimeSeconds()）；空間 1 時除
// worldTime 外逐位元同形（path/w/h/tod 常數保留 doc 原樣）。資產幀直接取自
// data/statics/golden1222-entry.json（與 entry_ccp_name_test.go 同一
// 「只鎖 replay 輸入」模式）。

import (
	"bytes"
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"math"
	"os"
	"path/filepath"
	"testing"
	"time"

	"tx2/internal/logg"
)

// entryDoc0008Frames returns the asset's ch=0 0008 spaceData (93B body) and
// Tod (22B body) frames, in doc order (spaceData #3 then Tod #4).
func entryDoc0008Frames(t *testing.T) (sd, tod []byte) {
	t.Helper()
	root, err := filepath.Abs("../../..")
	if err != nil {
		t.Fatal(err)
	}
	b, err := os.ReadFile(filepath.Join(root, "data", "statics", "golden1222-entry.json"))
	if err != nil {
		t.Fatalf("golden1222-entry.json missing: %v", err)
	}
	var doc struct {
		Frames []entryReplayFrame `json:"frames"`
	}
	if err := json.Unmarshal(b, &doc); err != nil {
		t.Fatalf("json: %v", err)
	}
	for _, f := range doc.Frames {
		if f.Ch != 0 || len(f.D) < 8 || f.D[:4] != "0008" {
			continue
		}
		raw, err := hex.DecodeString(f.D)
		if err != nil {
			t.Fatalf("0008 hex: %v", err)
		}
		switch len(raw) - 4 {
		case 93:
			sd = raw
		case 22:
			tod = raw
		}
	}
	if sd == nil || tod == nil {
		t.Fatalf("asset 0008 frames missing: sd=%v tod=%v", sd != nil, tod != nil)
	}
	return sd, tod
}

func TestReplay0008SpaceDataUsesLiveSpaceID(t *testing.T) {
	doc, _ := entryDoc0008Frames(t)
	s := &Server{Log: logg.New("replay-0008-test", false, "")}

	// space 1: byte-identical rebuild (path/w/h/tod constants stay doc-verbatim)
	e := &aoiEntry{SpaceID: 1}
	out := replay0008LiveEnvRewrite(doc, e, s)
	if out == nil {
		t.Fatal("replay0008LiveEnvRewrite returned nil for the asset spaceData — golden spaceID=1 would replay verbatim")
	}
	if n := len(out) - 4; n != 93 {
		t.Fatalf("body len=%d want 93 (golden shape)", n)
	}
	if got := binary.LittleEndian.Uint32(out[4:8]); got != 1 {
		t.Fatalf("spaceID=%d want 1", got)
	}
	if !bytes.Equal(out, doc) {
		t.Fatalf("space-1 rebuild drifted from doc:\n got % x\nwant % x", out, doc)
	}

	// space 2: both 0008 bodies follow the live spaceID, path preserved
	e2 := &aoiEntry{SpaceID: 2}
	out2 := replay0008LiveEnvRewrite(doc, e2, s)
	if out2 == nil {
		t.Fatal("spaceID=2 rewrite returned nil — golden spaceID=1 would replay verbatim")
	}
	if got := binary.LittleEndian.Uint32(out2[4:8]); got != 2 {
		t.Fatalf("spaceID=%d want 2 (live e.SpaceID)", got)
	}
	if !bytes.Equal(out2[82:97], doc[82:97]) {
		t.Fatalf("map path changed: got %q want %q", out2[82:97], doc[82:97])
	}
}

func TestReplay0008TodWorldTimeLive(t *testing.T) {
	_, todDoc := entryDoc0008Frames(t)
	const frozenBits = 0x46adb8c9 // doc f32 worldTime 22236.39 (golden freeze)
	if got := binary.LittleEndian.Uint32(todDoc[18:22]); got != frozenBits {
		t.Fatalf("asset Tod f32a bits=%x want %x (frozen 22236.39)", got, frozenBits)
	}

	s := &Server{Log: logg.New("replay-0008-test", false, "")}
	s.bootAt = time.Now().Add(-100 * time.Second)
	out := replay0008LiveEnvRewrite(todDoc, &aoiEntry{SpaceID: 1}, s)
	if out == nil {
		t.Fatal("replay0008LiveEnvRewrite returned nil for the asset Tod — frozen worldTime would replay verbatim")
	}
	if n := len(out) - 4; n != 22 {
		t.Fatalf("body len=%d want 22 (golden shape)", n)
	}
	if got := binary.LittleEndian.Uint32(out[4:8]); got != 1 {
		t.Fatalf("spaceID=%d want 1", got)
	}
	live := math.Float32frombits(binary.LittleEndian.Uint32(out[18:22]))
	if live < 95 || live > 105 {
		t.Fatalf("Tod worldTime=%v want ~100 (live s.worldTimeSeconds, not frozen 22236.39)", live)
	}
	if got := binary.LittleEndian.Uint32(out[22:26]); got != 0x41000000 {
		t.Fatalf("Tod f32b bits=%x want 41000000 (f32 8.0 unchanged)", got)
	}
	// space 1: every byte except the live worldTime stays doc-verbatim
	if !bytes.Equal(out[:18], todDoc[:18]) || !bytes.Equal(out[22:], todDoc[22:]) {
		t.Fatal("Tod rebuild modified bytes outside f32 worldTime")
	}

	// live clock source: bootAt 200s ago ticks ~2x higher than the 100s run
	s2 := &Server{Log: s.Log}
	s2.bootAt = time.Now().Add(-200 * time.Second)
	out2 := replay0008LiveEnvRewrite(todDoc, &aoiEntry{SpaceID: 1}, s2)
	if out2 == nil {
		t.Fatal("second Tod rewrite returned nil")
	}
	wt1 := math.Float32frombits(binary.LittleEndian.Uint32(out[18:22]))
	wt2 := math.Float32frombits(binary.LittleEndian.Uint32(out2[18:22]))
	if wt2-wt1 < 50 {
		t.Fatalf("worldTime not following live clock: wt1=%v wt2=%v (want ~100 vs ~200)", wt1, wt2)
	}
}
