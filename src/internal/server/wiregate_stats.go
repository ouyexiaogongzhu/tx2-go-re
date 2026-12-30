package server

// lane obs2 (20261230) P2 wire-gate 家族計數器：今日 1,041 條 flag 行要
// 手動 grep＋count（44B b801 12,128 條全靠 awk）。改為 flag 當下按
// (outer op|inner op) 計數，新家族首現即出 WARN 行，每 60s 喺主 log 出
// 一行累計聚合。只喺違規路徑（冷路徑）加鎖，發幀熱路徑零成本。

import (
	"fmt"
	"sort"
	"strings"
	"time"

	"tx2/internal/protocol"
)

// wgCountFamily books one flagged frame; a family's first sighting logs a
// WARN line immediately (once — the map entry makes it one-shot).
func (s *Server) wgCountFamily(viols []protocol.Violation) {
	if len(viols) == 0 {
		return
	}
	fam := viols[0].Op
	if viols[0].InnerOp != "" {
		fam += "|" + viols[0].InnerOp
	}
	newFam := false
	s.wgMu.Lock()
	if s.wgFam == nil {
		s.wgFam = map[string]int64{}
	}
	if _, ok := s.wgFam[fam]; !ok {
		newFam = true
	}
	s.wgFam[fam]++
	s.wgMu.Unlock()
	if newFam {
		s.Log.Warnf("wire-gate new-family %s first-seen", fam)
	}
}

// wgStatsLine renders the cumulative aggregate line (sorted, count>0 only).
func (s *Server) wgStatsLine() string {
	s.wgMu.Lock()
	fams := make([]string, 0, len(s.wgFam))
	for k, n := range s.wgFam {
		if n > 0 {
			fams = append(fams, fmt.Sprintf("%s=%d", k, n))
		}
	}
	s.wgMu.Unlock()
	if len(fams) == 0 {
		return ""
	}
	sort.Strings(fams)
	return "wire-gate stats: " + strings.Join(fams, " ")
}

// WireGateStatsLoop emits one aggregate line per interval on the main log
// (same lifecycle shape as FrameSummaryLoop).
func (s *Server) WireGateStatsLoop(interval time.Duration) {
	for {
		select {
		case <-s.stopCh:
			return
		case <-time.After(interval):
		}
		if line := s.wgStatsLine(); line != "" {
			s.Log.Infof("%s", line)
		}
	}
}
