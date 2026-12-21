package protocol

import "encoding/binary"
import "testing"

// BuildFinishQuest 組 FinishQuest 客戶端方法幀：2B LE 參數 + 30B 零填充，共 32B。
// 32 = wire 幀固定長度，保持字面常數。
func BuildFinishQuest(questID uint32, param int64, a, b uint64) []byte {
	buf := make([]byte, 32)
	binary.LittleEndian.PutUint16(buf, uint16(param))
	return BuildEntityClientMethodSub(finishQuestMethodID, questID, buf)
}

func TestBuildFinishQuestFrame(t *testing.T) {
	buf := BuildFinishQuest(7, 0x0201, 0, 0)
	if len(buf) != 32 {
		t.Fatalf("len=%d", len(buf))
	}
	if buf[0] != 0x01 || buf[1] != 0x02 {
		t.Fatalf("hdr=%x", buf[:2])
	}
	for _, c := range buf[2:] {
		if c != 0 {
			t.Fatal("tail not zero")
		}
	}
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
const finishQuestMethodID uint32 = 0 // TODO-orphan：全樹無此符號（ORIG method id 未還原）

// BuildEntityClientMethodSub：draft 假設 3 參 (methodID, questID, body)；real protocol/core.go:87 為 8 參 —— 簽名不符。
func BuildEntityClientMethodSub(methodID uint32, entityID uint32, body []byte) []byte { return body }
