package server

// A120 merchant-195b 否證鎖 2026-12-30（branch feat/merchant-195b-a120，
// base 74033cb7）。
//
// 隊列 claim「merchant 195B 複合幀切成 9 條 ghost IE（id 步長 8）→ NPC
// 交互首擊錯位」逐項否證（證據：235 tx2/logs/tw2cluster-20261230.log，
// 部署版 53008242 產生）：
//   - 全日 clientInterface(b801) 直方圖 0 條 195B 幀；golden shapes 0xb3
//     lengths 15/71/217 無 195 —— 「195B 幀」實物不存在。
//   - 實物係 9 條 len=195 ghost unknown-IE log（10:59:48.360-.983＋
//     49.047，sid=56565），源頭係 31B 04 頭移動幀（下 hex 逐 byte）：legacy
//     lenient split（SplitIEsWith＝ORIG 0x7e1192 同款 [id][len u8] walk）
//     將 x 座標 f32 LE `71 6f c3 44`（≈1566.94）byte1 讀成 IE id
//     （0x6f→0x67→0x5f→… 玩家行前每步 -8 ＝ queue 見到嘅「id 步長 8」）、
//     byte2（指數 0xc3，x∈[1024,2048) 恆定）讀成 len=195（0xc3）。
//   - ORIG onBaseAppPacketLocked（extract/pseudo-text/server/
//     __*Server.onBaseAppPacketLocked.c :706-1274）IE 路由鏈無 0x04 case，
//     0x6f ghost 亦無 → 靜默丟棄＋ack；ORIG 套座標只經 IE 2/3 或
//     b8 0f ParseMoveStream 路徑（pseudo :1282-1295；stub 表 0x1401900+
//     id*8 只喺嗰條 fail log 出現——「id 步長 8」另一誤解源頭）。
//   - Go dispatchIE 對 0x04/0x6f → logUnknownIe（log-only、rate-limited、
//     無狀態寫入）＝ ORIG net 行為 → parity，唔落修正碼。「NPC 交互首擊
//     錯位」無實錄：3/3 對白（10:59:50.006 / 13:31:10.633 / 13:42:07.162）
//     first tap onGuideUse → npc dialog ~80ms 內開出。
//
// 本測試鎖兩件事：該幀 wire 上只出 1 條 15B 9c01 ack（無 ghost dispatch
// push、無 charlist）；split 解剖（IE{0x04,len=4}＋IE{0x6f,len=195,
// Overrun}，head 04 唔入 opaque movement family）＝ ORIG 同款——防日後
// 誤加 strict gate / opaque 擴族偏離 ORIG 的 split-then-drop 行為。
import (
	"encoding/binary"
	"encoding/hex"
	"testing"
	"time"

	"tx2/internal/protocol"
)

// live31-04-sid56565 — tw2cluster-20261230.log 10:59:48.360.210 收包原文
// (31B)，verbatim：b8 01 + key ed63d661 + `04 04 00 00 00` + x=716fc344
// y=185462bf z=0e9382c3 + dc0000 + c3 + seq 02030000。
const merchant195BLiveFrame = "b801ed63d6610404000000716fc344185462bf0e9382c3dc0000c302030000"

func TestMerchant195BGhostIEAckOnlyParity(t *testing.T) {
	frame, err := hex.DecodeString(merchant195BLiveFrame)
	if err != nil {
		t.Fatalf("hex: %v", err)
	}
	ieRegion := frame[6 : len(frame)-4] // strip b8 01 + key(4) + seq tail(4)

	// head 04 stays on the legacy split path (ORIG splits it too) — the
	// opaque movement family must not swallow it.
	if isOpaqueMovementBundle(ieRegion) {
		t.Fatalf("head-04 31B frame must not join the opaque ack-only family (ORIG splits it)")
	}
	ies, consumed := protocol.SplitIEsWith(ieRegion, 0)
	if consumed != len(ieRegion) || len(ies) != 2 {
		t.Fatalf("split: want 2 IEs consuming %dB, got %d IEs consumed=%d", len(ieRegion), len(ies), consumed)
	}
	rec, ghost := ies[0], ies[1]
	if rec.ID != 0x04 || rec.Len != 4 {
		t.Fatalf("rec1: want IE{0x04,len=4}, got IE{0x%02x,len=%d}", rec.ID, rec.Len)
	}
	// ghost id = x 座標 float byte1（0x6f）、len = 指數 byte（0xc3=195）。
	if ghost.ID != 0x6f || ghost.Len != 195 || !ghost.Overrun {
		t.Fatalf("ghost: want IE{0x6f,len=195,Overrun}, got IE{0x%02x,len=%d,Overrun=%v}", ghost.ID, ghost.Len, ghost.Overrun)
	}

	key := binary.LittleEndian.Uint32(frame[2:6])
	wantSeq := binary.LittleEndian.Uint32(frame[len(frame)-4:])
	const seededCtr = 7
	s, sess, rx := c2c3AckHarness(t, "v", nil, key, seededCtr)
	// live sid=56565 呢批幀係 session 中段（10:59:48，登入後數分鐘），
	// first-b801 的 0006 account provision 已發過——seed 掉，令斷言只對
	// 本幀自己的 wire 輸出（ack）。
	sess.SentAccountEntity = true
	s.onB8Channel(sess, frame)

	var got []string
	buf := make([]byte, 65535)
	rx.SetReadDeadline(time.Now().Add(300 * time.Millisecond))
	for {
		n, _, err := rx.ReadFromUDP(buf)
		if err != nil {
			break
		}
		got = append(got, hex.EncodeToString(buf[:n]))
		rx.SetReadDeadline(time.Now().Add(60 * time.Millisecond))
	}
	if len(got) != 1 {
		t.Fatalf("want exactly 1 wire frame (the ack), got %d: %v", len(got), got)
	}
	b, _ := hex.DecodeString(got[0])
	if len(b) != 15 || b[0] != 0x9c || b[1] != 0x01 {
		t.Fatalf("ack must be the 15B 9c01 form, got %dB %x", len(b), b)
	}
	if binary.LittleEndian.Uint32(b[10:14]) != wantSeq {
		t.Fatalf("ack echo %d, want the frame's own tail seq %d", binary.LittleEndian.Uint32(b[10:14]), wantSeq)
	}
	if sess.SentCharList {
		t.Fatalf("ghost dispatch leaked into the charlist path")
	}
}
