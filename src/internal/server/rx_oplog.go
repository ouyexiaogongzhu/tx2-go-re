// lane #92 rx-hex-log (2026-12-30): op 級收包觀測日誌 — B88 真機窗口取證
// 前置基建。#78 只證下行 0x000c 是發明幀；客端 uplink 真實 op（NPC click）
// 仍 UNKNOWN：收包路徑原本只有 HexEnabled()/TW2_FRAMELOG 條件式 hex
// （handleDatagram 的 emitRxFrame），無常開的 op 級日誌。
// 本檔純觀測：不改任何 dispatch 行為，只在 handleDatagram 收包點記
//
//	rx op=0x%02x len=%d peer=%s hex=<前 32B>
//
// 並對「同 op 同 len 連續重複」去重：run 內只記首筆；run 結束（key 變化）
// 補一行 `rx op=0x%02x len=%d count=N`。級別與 wire-gate 同（s.Log.Infof）。
package server

import (
	"fmt"
	"net"
)

// 每包最多記前 32B hex，避免移動包風暴洗爆 log。
const rxHexLogMax = 32

// logRxOp records one received client datagram at op level with
// consecutive-duplicate suppression. key = (lead byte, len): 連續同鍵只計數，
// 鍵變化時先沖刷上一個 run 的 count 行再記本包。
func (s *Server) logRxOp(peer *net.UDPAddr, pkt []byte) {
	if len(pkt) == 0 {
		return
	}
	op := pkt[0]
	hex := pkt
	if len(hex) > rxHexLogMax {
		hex = hex[:rxHexLogMax]
	}
	s.rxLogMu.Lock()
	defer s.rxLogMu.Unlock()
	key := fmt.Sprintf("%02x/%d", op, len(pkt))
	if s.rxLogKey == key {
		s.rxLogCount++
		return
	}
	if s.rxLogKey != "" && s.rxLogCount > 1 {
		s.Log.Infof("rx op=0x%02x len=%d count=%d", s.rxLogOp, s.rxLogLn, s.rxLogCount)
	}
	s.rxLogKey, s.rxLogOp, s.rxLogLn, s.rxLogCount = key, op, len(pkt), 1
	s.Log.Infof("rx op=0x%02x len=%d peer=%s hex=%x", op, len(pkt), peer, hex)
}
