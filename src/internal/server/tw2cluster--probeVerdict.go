package server

import (
	"fmt"

	"tx2/internal/config"
)

// ORIG format 字串未還原（rodata len 0x70 / 0x31），先用語義佔位；還原後換返原文。
const (
	probeVerdictFmtLong  = "probe verdict: rate=%.6f floor=%d remaining=%d"
	probeVerdictFmtShort = "probe verdict: count=%d limit=%d"
)

// shortcut: g_59c758 係 float64 除數，未還原；只當可調 scale，若還原成 wire 常數要改返 literal。
var probeVerdictScale = config.EnvFloat("TW2_PROBE_VERDICT_SCALE", 1000)

func probeVerdict(count, floor, limit, remaining, sample int64, enabled bool) (string, bool) {
	if limit <= 0 {
		if remaining <= 0 || !enabled {
			return "", false
		}
		if floor < limit {
			return "", false
		}
		return fmt.Sprintf(probeVerdictFmtLong, float64(sample)/probeVerdictScale, floor, remaining), true
	}
	if count < limit {
		if remaining <= 0 || !enabled {
			return "", false
		}
		if floor < limit {
			return "", false
		}
		return fmt.Sprintf(probeVerdictFmtLong, float64(sample)/probeVerdictScale, floor, remaining), true
	}
	return fmt.Sprintf(probeVerdictFmtShort, count, limit), true
}
