package server

import (
	"math"
	"time"

	"tx2/internal/config"
)

// W14 dep-syms：ORIG server.Bot（botFallbackHome/botStepY 真缺漏依賴，W13 被依賴擊落）。
// master Server 無 bot 欄位（未還原），先以套件級 registry 頂住；還原後搬入 Server。

// Bot：ORIG bot 實體面（欄位照兩稿讀取面：座標 x/y、space、homeTeam、createdAt）。
type Bot struct {
	x, y      float64
	space     uint32 // terrainWDFYAt(space, x, z) 面
	homeTeam  uint32
	createdAt time.Time
}

// g_bots：bot registry（ORIG bot 迭代面；master worldValues() []*aoiEntry 形唔同）。
var g_bots []*Bot

// botValues：ORIG bot 迭代面（botFallbackHome 用）。
func (s *Server) botValues() []*Bot { return g_bots }

// botFallbackHome（pool 稿，posX/posY→x/y 統一）：揀同 team 最舊嘅 bot，返佢座標＋offset。
// ORIG g_19d6bed/g_19d6cac/g_100f200 全域未還原，用 env 接住，確認後改回 Server 欄位。
func (s *Server) botFallbackHome(selfID uint64, team uint32) (float64, float64) {
	perBot := config.EnvInt("TW2_BOT_HOME_USE_PER_BOT", 0) != 0
	defTeam := uint32(config.EnvInt("TW2_BOT_HOME_DEFAULT_TEAM", 0))
	off := config.EnvFloat("TW2_BOT_HOME_OFFSET", 0)

	var best *Bot
	for _, b := range s.botValues() {
		if b == nil {
			continue
		}
		h := uint32(0)
		if selfID != 0 && perBot {
			h = b.homeTeam
		} else if selfID != 0 {
			h = defTeam
		}
		if team != h {
			continue
		}
		if best == nil || b.createdAt.Before(best.createdAt) {
			best = b
		}
	}
	if best == nil {
		return 0, 0
	}
	return best.x + off, best.y + off
}

// botStepY（pool 稿，master terrainWDFYAt(space,x,z) 現形改寫）：Y 貼地形高度；
// 超出世界 Y 範圍或差距不足閾值就唔郁。ORIG h==0 當 no-hit（server_grid.go:792 同款）。
func (s *Server) botStepY(b *Bot) {
	if b == nil {
		return
	}
	h := terrainWDFYAt(b.space, b.x, b.y)
	if h == 0 {
		return
	}
	// TW2_BOT_Y_MIN/MAX/SNAP_EPS：ORIG g_100fba0/g_100f8d8/g_100efa8 未還原，env 頂住；
	// 還原後改返 const。
	minY := config.EnvFloat("TW2_BOT_Y_MIN", 0)
	maxY := config.EnvFloat("TW2_BOT_Y_MAX", 0)
	if h < minY || h > maxY {
		return
	}
	if math.Abs(h-b.y) <= config.EnvFloat("TW2_BOT_Y_SNAP_EPS", 0) {
		return
	}
	b.y = h
}
