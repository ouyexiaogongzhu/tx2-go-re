package server

// entry_ccp_name_test.go — docHasHead replay 路徑 0007 身份紅測試（obs-30f87b4
// sid=33712：docHasHead 時入口 burst 的 0007 全由 golden1222-entry.json 回放，
// 內含擷取角「顶顶顶顶地方」的名字，客戶端模型顯示錯誤角色名）。本測試鎖
// replaySelfIdentityRewrite 對 0007 的行為，資產幀直接取自
// data/statics/golden1222-entry.json（與 head9 測試同一「只鎖 replay 輸入」模式）。

import (
	"bytes"
	"encoding/hex"
	"encoding/json"
	"os"
	"path/filepath"
	"testing"
)

const (
	entryCaptureNameGBK = "b6a5b6a5b6a5b6a5b5d8b7bd" // 顶顶顶顶地方
	entryLiveName       = "江南·流雲渡"            // DB characters id=11
	entryLiveNameGBK    = "bdadc4cfa1a4c1f7eb85b6c9"
)

// entryDoc0007Frame returns the asset's ch=0 0007 createCellPlayer frame.
func entryDoc0007Frame(t *testing.T) []byte {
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
		if f.Ch == 0 && len(f.D) >= 8 && f.D[:4] == "0007" {
			raw, err := hex.DecodeString(f.D)
			if err != nil {
				t.Fatalf("0007 hex: %v", err)
			}
			return raw
		}
	}
	t.Fatal("no ch=0 0007 frame in golden1222-entry.json")
	return nil
}

func TestEntryReplay0007CarriesLiveName(t *testing.T) {
	doc := entryDoc0007Frame(t)
	e := &aoiEntry{Name: entryLiveName, NameHex: entryLiveNameGBK, WireEID: 5}
	out := replaySelfIdentityRewrite(doc, e)
	if out == nil {
		t.Fatal("replaySelfIdentityRewrite returned nil for the asset 0007 — golden capture name would replay verbatim")
	}
	capName, _ := hex.DecodeString(entryCaptureNameGBK)
	liveName, _ := hex.DecodeString(entryLiveNameGBK)
	if bytes.Contains(out, capName) {
		t.Fatal("rewritten 0007 still carries the capture name 顶顶顶顶地方")
	}
	const nameAt = 191 // [00][07][len u16be][32B header+attr]→doc[190]=namelen u8
	nl := int(out[nameAt])
	if nl != len(liveName) {
		t.Fatalf("namelen=%d want %d (江南·流雲渡 GBK)", nl, len(liveName))
	}
	if !bytes.Equal(out[nameAt+1:nameAt+1+nl], liveName) {
		t.Fatalf("name bytes=% x want % x", out[nameAt+1:nameAt+1+nl], liveName)
	}
	// head: envelope + vehicle/space + orientation unchanged; header pos
	// x/y/z now follows the live e.Pos (relogin-state-restore 2026-12-30,
	// live-value assertion in entry_ccp_blob_test.go); the 155B attr blob
	// follows the live char (fix/replay-0007, locked by entry_ccp_blob_test.go)
	if !bytes.Equal(out[:12], doc[:12]) || !bytes.Equal(out[24:36], doc[24:36]) {
		t.Fatal("envelope+32B header was modified outside the live pos")
	}
	nl0 := int(doc[nameAt])
	tailOld := doc[nameAt+1+nl0:]
	tailNew := out[nameAt+1+nl:]
	// tail: bytes before physique9 and the load/str-run section (@26..99)
	// keep the golden shape; cur hp/sp @99..106 follow the live char (locked
	// by entry_ccp_blob_test.go)
	if !bytes.Equal(tailNew[:17], tailOld[:17]) || !bytes.Equal(tailNew[26:99], tailOld[26:99]) {
		t.Fatal("pickle tail fixed shape was modified outside physique9 + live numerics")
	}
	n := int(out[2])<<8 | int(out[3])
	if n != len(out)-4 {
		t.Fatalf("envelope len=%d want %d", n, len(out)-4)
	}
}

func TestEntryReplay0007WithoutLiveNameStaysVerbatim(t *testing.T) {
	doc := entryDoc0007Frame(t)
	if got := replaySelfIdentityRewrite(doc, &aoiEntry{}); got != nil {
		t.Fatal("empty live identity must leave the 0007 byte-verbatim (nil)")
	}
}
