package server

// lane obs2 (20261230) P1 死亡黑匣：每 peer 最後 200 幀環形 buffer，
// session-drop（timeout/closed）時 dump 去 logs/blackbox/<peer>-<unix>.txt。
// 今日 3 輪 crash 排查都要手動 grep 死亡時窗（10:56:40/11:04:18），改為
// 直接讀 dump 檔。記錄格式同幀 log：時間＋framePrefix（op/key/dup/
// dir/origin/mode flag）＋len＋16B/行 hex block。每 conn 一把鎖，map 索引
// 鎖只護 O(1) 查表——無全域熱路徑鎖；dump 失敗只 log，不影響斷線處理。

import (
	"fmt"
	"os"
	"path/filepath"
	"strings"
	"sync"
	"time"

	"tx2/internal/session"
)

const bbFrameCap = 200

// bbDumpDir：dump 目錄；package var 供測試指向 t.TempDir()。
var bbDumpDir = filepath.Join("logs", "blackbox")

type peerFrames struct {
	mu   sync.Mutex
	buf  []string
	head int
	n    int
}

func (p *peerFrames) add(rec string) {
	p.mu.Lock()
	p.buf[p.head] = rec
	p.head = (p.head + 1) % len(p.buf)
	if p.n < len(p.buf) {
		p.n++
	}
	p.mu.Unlock()
}

func (p *peerFrames) snapshot() []string {
	p.mu.Lock()
	defer p.mu.Unlock()
	out := make([]string, 0, p.n)
	for i := 0; i < p.n; i++ {
		out = append(out, p.buf[(p.head-p.n+i+len(p.buf))%len(p.buf)])
	}
	return out
}

// bbRecord 由 emitTxFrame／emitRxFrame 兩個既有幀 log choke point 呼叫；
// 幀 trace 關閉（TW2_LOG_HEX 未開且無 frame log）時這兩點不被呼叫，
// 黑匣即為空——與現行取證依賴同一幀 log（pk-90e244f5）。
func (s *Server) bbRecord(sess *session.Session, dir, origin, peer string, pkt []byte, dup int) {
	if sess == nil || len(pkt) == 0 {
		return
	}
	var b strings.Builder
	fmt.Fprintf(&b, "%s %s len=%d\n", time.Now().Format("15:04:05.000"),
		framePrefix(sess, dir, origin, s.wireMode, pkt, dup), len(pkt))
	for off := 0; off < len(pkt); off += 16 {
		end := off + 16
		if end > len(pkt) {
			end = len(pkt)
		}
		fmt.Fprintf(&b, "    % x\n", pkt[off:end])
	}
	s.bbMu.Lock()
	if s.bbRings == nil {
		s.bbRings = map[*session.Session]*peerFrames{}
	}
	r := s.bbRings[sess]
	if r == nil {
		r = &peerFrames{buf: make([]string, bbFrameCap)}
		s.bbRings[sess] = r
	}
	s.bbMu.Unlock()
	r.add(b.String())
}

// bbDump 斷線時寫出環內容並清環（防 leak）；寫檔失敗只 log。
func (s *Server) bbDump(sess *session.Session, conn, char, reason string, idleSec int) {
	s.bbMu.Lock()
	r := s.bbRings[sess]
	delete(s.bbRings, sess)
	s.bbMu.Unlock()
	if r == nil {
		return
	}
	frames := r.snapshot()
	var b strings.Builder
	fmt.Fprintf(&b, "blackbox conn=%s char=%s reason=%s idle_s=%d frames=%d\n",
		conn, char, reason, idleSec, len(frames))
	for _, f := range frames {
		b.WriteString(f)
	}
	if err := os.MkdirAll(bbDumpDir, 0o755); err != nil {
		slog.Printf("blackbox dump mkdir %s: %v", bbDumpDir, err)
		return
	}
	name := fmt.Sprintf("%s-%d.txt", strings.ReplaceAll(conn, ":", "."), time.Now().Unix())
	path := filepath.Join(bbDumpDir, name)
	if err := os.WriteFile(path, []byte(b.String()), 0o644); err != nil {
		slog.Printf("blackbox dump %s: %v", path, err)
	}
}
