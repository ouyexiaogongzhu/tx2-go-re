package server

// replay_ch1_world_test.go — ch=1 711 幀 golden body vs live space1.json 對照
// 驗證（fix/replay-ch1 2026-12-27，僅鎖不變量、無行為修改）。分析見
// docs/fix-log-20261227-replay-ch1.md：golden ch=1 的 223 個 0x0A 幀與
// space1.json（live ORIG 世界，orig-live-20261218）223 實體一一對應——
// 名字 218/218 唯一名全中、wireeid（u20>>16）與 pos f32 逐位元組吻合
// （唯一容許差「云雾仙」fam=40 移動態 NPC）；0x0A 幀內第二組 [len][名]
// 是 NPC 職稱屬性（罗三→护甲商人、顾宝→货郎），非獨立實體。ch=1 內零
// self 身份（擷取角名/0xd3/0xd6/0xd7/0007 全在 ch=0，已由
// replaySelfIdentityRewrite 處理）→ 身份改寫在 ch=1 是 no-op。本測試鎖
// 住這個等價性，防止 golden 資產更新後悄悄破壞。

import (
	"bytes"
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"math"
	"os"
	"path/filepath"
	"testing"
)

type space1Entity struct {
	Kind    string    `json:"kind"`
	Fam     int       `json:"fam"`
	U20     uint64    `json:"u20"`
	Pos     []float64 `json:"pos"`
	NameHex string    `json:"nameHex"`
}

func loadCh1BodiesAndSpace1(t *testing.T) ([]byte, []space1Entity, int) {
	t.Helper()
	root, err := filepath.Abs("../../..")
	if err != nil {
		t.Fatal(err)
	}
	gb, err := os.ReadFile(filepath.Join(root, "data", "statics", "golden1222-entry.json"))
	if err != nil {
		t.Fatalf("golden1222-entry.json missing: %v", err)
	}
	var doc struct {
		Frames []entryReplayFrame `json:"frames"`
	}
	if err := json.Unmarshal(gb, &doc); err != nil {
		t.Fatalf("golden doc json: %v", err)
	}
	var all []byte
	n0a := 0
	for _, f := range doc.Frames {
		if f.Ch != 1 || len(f.D) == 0 {
			continue
		}
		raw, err := hex.DecodeString(f.D)
		if err != nil {
			t.Fatalf("frame hex at=%d: %v", f.At, err)
		}
		if len(raw) > 0 && raw[0] == 0x0A {
			n0a++
		}
		all = append(all, raw...)
	}
	sb, err := os.ReadFile(filepath.Join(root, "data", "statics", "space1.json"))
	if err != nil {
		t.Fatalf("space1.json missing: %v", err)
	}
	var sp struct {
		Entities []space1Entity `json:"entities"`
	}
	if err := json.Unmarshal(sb, &sp); err != nil {
		t.Fatalf("space1 json: %v", err)
	}
	return all, sp.Entities, n0a
}

// anyOccurrence reports whether some occurrence of needle in all has a
// window satisfying match. Duplicate/substring names (张得⊂张得近,
// 永宁⊂永宁镇镇民甲) must match at their own occurrence, not the first.
func anyOccurrence(all, needle []byte, match func(w []byte) bool) bool {
	for off := 0; off < len(all); {
		i := bytes.Index(all[off:], needle)
		if i < 0 {
			return false
		}
		start := off + i - 120
		if start < 0 {
			start = 0
		}
		end := off + i + len(needle) + 120
		if end > len(all) {
			end = len(all)
		}
		if match(all[start:end]) {
			return true
		}
		off += i + 1
	}
	return false
}

// TestReplayCh1CarriesNoSelfIdentity — ch=1 body 不得含擷取角身份。
func TestReplayCh1CarriesNoSelfIdentity(t *testing.T) {
	all, _, _ := loadCh1BodiesAndSpace1(t)
	capName, _ := hex.DecodeString(entryCaptureNameGBK)
	if bytes.Contains(all, capName) {
		t.Fatal("ch=1 bodies carry the capture name 顶顶顶顶地方")
	}
	// self docs are [00][d3|d6|d7|07][len u16be][eid u32]; all self identity
	// travels ch=0 (rewritten by replaySelfIdentityRewrite) — none may leak here.
	for i := 0; i+8 <= len(all); i++ {
		if all[i] != 0x00 {
			continue
		}
		if all[i+1] == 0xD3 || all[i+1] == 0xD6 || all[i+1] == 0xD7 || all[i+1] == 0x07 {
			eid := binary.LittleEndian.Uint32(all[i+4 : i+8])
			if eid == 2 {
				t.Fatalf("ch=1 bodies contain a self doc op=%02x at offset %d", all[i+1], i)
			}
		}
	}
}

// TestReplayCh1WorldEntitiesMatchLiveSpace1 — golden ch=1 與 live space1.json
// 等價：0x0A 幀數相等（223==223），每個 space1 實體的名字、wireeid
// （u20>>16）、pos f32 逐位元組出現。pos 容許 1 個不符（云雾仙 fam=40
// 移動態 NPC；ORIG golden 為 ground truth）。
func TestReplayCh1WorldEntitiesMatchLiveSpace1(t *testing.T) {
	all, entities, n0a := loadCh1BodiesAndSpace1(t)
	if n0a != len(entities) {
		t.Fatalf("golden ch=1 0x0A frames=%d != space1 entities=%d (world no longer equivalent)", n0a, len(entities))
	}
	const window = 120
	missing, eidMiss, posMiss := 0, 0, 0
	for _, e := range entities {
		nh, err := hex.DecodeString(e.NameHex)
		if err != nil || len(nh) == 0 {
			t.Fatalf("bad nameHex %q", e.NameHex)
		}
		idx := bytes.Index(all, nh)
		if idx < 0 {
			missing++
			t.Errorf("space1 entity nameHex %s not in golden ch=1 bodies", e.NameHex)
			continue
		}
		we := uint16(e.U20 >> 16)
		eidb := []byte{byte(we), byte(we >> 8)}
		if !anyOccurrence(all, nh, func(w []byte) bool {
			return bytes.Contains(w, eidb)
		}) {
			eidMiss++
		}
		var posb []byte
		for _, p := range e.Pos {
			var pb [4]byte
			binary.LittleEndian.PutUint32(pb[:], math.Float32bits(float32(p)))
			posb = append(posb, pb[:]...)
		}
		if !anyOccurrence(all, nh, func(w []byte) bool {
			for o := 0; o+4 <= len(posb); o += 4 {
				if !bytes.Contains(w, posb[o:o+4]) {
					return false
				}
			}
			return true
		}) {
			posMiss++
			t.Logf("pos mismatch (allowed <=1): nameHex=%s fam=%d", e.NameHex, e.Fam)
		}
	}
	if missing > 0 {
		t.Fatalf("missing space1 entities in golden ch=1: %d/%d", missing, len(entities))
	}
	if eidMiss > 0 {
		t.Fatalf("wireeid mismatch near name: %d/%d", eidMiss, len(entities))
	}
	if posMiss > 1 {
		t.Fatalf("pos f32 mismatch near name: %d/%d (allow 1: 云雾仙)", posMiss, len(entities))
	}
}
