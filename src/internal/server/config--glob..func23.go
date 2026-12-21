package server

import (
	"testing"

	"tx2/internal/config"
)

// envFloatOr: env override, 非正數/NaN 時退回 fallback。
// shortcut: key 同 def 未還原（原符號 g_cdca7a / 立即數 0xf），先用 TW2_ 前綴佔位；
// 還原符號表或確認实际 key 後改回，屆時可考慮收進 config 統一註冊。
func envFloatOr(key string, def, fallback float64) float64 {
	v := config.EnvFloat(key, def)
	if !(v > 0) { // !(v>0) 對應 unordered|be：NaN 都算 fallback
		return fallback
	}
	return v
}

func TestEnvFloatOr(t *testing.T) {
	t.Setenv("TW2_TEST_X", "2")
	if got := envFloatOr("TW2_TEST_X", 15, 3); got != 2 {
		t.Fatalf("positive: got %v", got)
	}
	t.Setenv("TW2_TEST_X", "-1")
	if got := envFloatOr("TW2_TEST_X", 15, 3); got != 3 {
		t.Fatalf("negative: got %v", got)
	}
	t.Setenv("TW2_TEST_X", "0")
	if got := envFloatOr("TW2_TEST_X", 15, 3); got != 3 {
		t.Fatalf("zero: got %v", got)
	}
}
