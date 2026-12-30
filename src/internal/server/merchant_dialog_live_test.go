package server

// merchant-frame-split（2026-12-30）：Lane 88「195B 複合幀被 lenient 切成
// 9 條 ghost IE（id 步長 8）」假設的否證測試。今日 10:59:50 王得力（商人）
// 首擊實錄（tw2cluster-20261230.log）只有一幀 131B 0xb3 對白，無 195B 幀；
// 本測試用 protocol.BuildNpcDialog（ORIG 0x80b4e0 形，選項字面=server_dialog.go
// shop 分支的繁體「打開商店」，GBK=E95F 重碼區）重組該幀並要求與
// wire 實錄逐 byte 相等——即「單幀 b3 內嵌 pickle 選項」是 golden 同款
// （golden idx 44574 217B 同樣單幀內嵌 打开商店/离开 選項），組包無差異。
// 若日後有人把對白拆成多包或改 pickle 形，此測試會 RED。

import (
	"encoding/hex"
	"testing"
	"time"

	"tx2/internal/protocol"
)

// live 131B 幀實錄（gate log 2026-12-30 10:59:50.006 发 clientInterface(b801) 131B）。
const liveMerchantB3 = "9c01ed63d661b3007104200000600021004eb5a9cfa6bbf6b8a3a3acc0cfb7f2d5e6cac7cfebb6bcb2bbb8d2cfeba1a3c8f4b2bbcac7c8d4c8bbd0c4cfb5c9e7f0a2a3acd5e6b2bbc8e7c7c4d2fed3ebcac0a3acb2c9bed5b6abc0e9cfc2a1a3021880025d28284b015508b4f2e95fc9ccb5ea4b02550074652e7e0800001b03000001"

func TestMerchantDialogLiveWireParity(t *testing.T) {
	g, err := hex.DecodeString(liveMerchantB3)
	if err != nil || len(g) != 131 {
		t.Fatalf("bad live vector: len=%d err=%v", len(g), err)
	}
	bl := int(g[7])<<8 | int(g[8])
	if bl != 0x0071 || len(g) != 18+bl {
		t.Fatalf("live bodylen=%#x, want 0x0071 (131=18+113)", bl)
	}
	// 幀頭會話槽：key=ed63d661、seq ctr=0x87e、echo=1b030000（log 同刻上行包尾）。
	s, sess, rx := c2c3AckHarness(t, "v", nil, 0x61d663ed, 0x87e)
	copy(sess.B8EchoTail[:], g[13+bl:17+bl])

	pkt := protocol.BuildNpcDialog(
		0x2004,     // eid（log eid=8196）
		0x00210060, // param 1222 [96][33]
		"旦夕祸福，老夫真是想都不敢想。若不是仍然心系社稷，真不如悄隐与世，采菊东篱下。",
		2, // flag（golden b3 觀察值）
		[]protocol.NpcOption{{Value: 1, Text: "打開商店", Flag: 2, Confirm: ""}},
		0, uint64(sess.ChannelKey),
	)
	s.rawSend(sess, pkt)

	buf := make([]byte, 65535)
	rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
	n, _, err := rx.ReadFromUDP(buf)
	if err != nil {
		t.Fatalf("no downlink frame: %v", err)
	}
	if got := hex.EncodeToString(buf[:n]); got != liveMerchantB3 {
		t.Fatalf("merchant b3 wire != live log\n got: %s\nwant: %s", got, liveMerchantB3)
	}
	if sess.B801ChanCtr != 0x87e+1 {
		t.Fatalf("B801ChanCtr=%d, want %#x (pre-inc)", sess.B801ChanCtr, 0x87e+1)
	}
}
