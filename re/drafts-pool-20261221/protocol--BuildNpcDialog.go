package protocol

import "testing"
import "tw2/internal/textenc"

// BuildNpcDialog 對應 tx2/internal/protocol.BuildNpcDialog：
// [4B 保留標頭][1B 名稱長度(GBK,上限255)][GBK 名稱][1B flag][2B options 長度][pickle options]
// 最後經 entClientMethod 落幀。
func BuildNpcDialog(methodID uint32, npcID uint32, name string, flag byte, options []string, tail uint64) []byte {
	gbk, err := textenc.EncodeGBK(name)
	if err != nil {
		return nil
	}
	n := len(gbk)
	if n > 0xff {
		n = 0xff
	}
	buf := make([]byte, n+1)
	buf[0] = byte(n)
	copy(buf[1:], gbk)

	// 4B 標頭：ORIG 只留空位，內容未還原
	pkt := make([]byte, 4, 16)
	pkt = append(pkt, buf...)
	pkt = append(pkt, flag)

	pickled := PyPickleNpcOptions(options)
	short, ok := packedShort(len(pickled))
	if !ok {
		short = []byte{0}
	}
	pkt = append(pkt, short...)
	pkt = append(pkt, pickled...)

	return entClientMethod(methodID, npcID, pkt, len(pkt), cap(pkt), tail)
}

func TestBuildNpcDialogLayout(t *testing.T) {
	p := BuildNpcDialog(0x11, 0x22, "abc", 0x07, []string{"x"}, 0)
	if len(p) != 4+1+3+1+2+1 {
		t.Fatalf("len=%d", len(p))
	}
	if p[4] != 3 || string(p[5:8]) != "abc" || p[8] != 0x07 {
		t.Fatalf("body=%v", p)
	}
	if int(p[9])<<8|int(p[10]) != len(p)-11 {
		t.Fatalf("optlen=%v", p[9:11])
	}
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
// PyPickleNpcOptions：draft 假設 []string 參；real protocol/pickle.go:336 為 []NpcOption —— 簽名不符。
func PyPickleNpcOptions(opts []string) []byte { return nil }

// packedShort：draft 假設 (int) ([]byte, bool)；real protocol/core.go:168 為 ([]byte) []byte —— 簽名不符。
func packedShort(n int) ([]byte, bool) { return []byte{byte(n)}, true }

// entClientMethod：draft 假設 (u32, u32, []byte, int, int, u64)；real protocol/core.go:100 為
// (msgID u32, entityID int64, methodID u32, body []byte, a4, a5, a6 u64) —— 序/型不符。
func entClientMethod(methodID uint32, npcID uint32, body []byte, bodyLen, capLen int, tail uint64) []byte {
	return body
}
