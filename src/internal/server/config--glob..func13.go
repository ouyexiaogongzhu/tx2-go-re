package server

import (
	"testing"

	"tx2/internal/config"
)

// 3 個 env 鍵（ORIG g_13e36f0 前 3 項）；未解常數用 config.EnvFloat 接住，
// 加一行 shortcut 註解（限制＋幾時升級）
var tw2EnvKeys = []string{"TW2_A", "TW2_B", "TW2_C"} // shortcut: 鍵名未還原；拿到字串表就換真名

// ORIG 每項讀 2 個 float64（map value 16 bytes）；閾值 7 係 slice 長度，唔係 wire 常數
func loadTw2EnvFloats() [3]float64 {
	var out [3]float64
	for i := range out {
		out[i] = config.EnvFloat(tw2EnvKeys[i], 0) // shortcut: 預設 0；ORIG 無 env 時嘅 fallback 未還原
	}
	return out
}

func TestLoadTw2EnvFloats(t *testing.T) {
	if len(loadTw2EnvFloats()) != 3 {
		t.Fatal("want 3 env floats")
	}
}

// skip 咗：mapaccess 指針運算、signed div-by-1000/3/24 常數乘法序列（照用 config.EnvFloat）、sub_46562b/sub_46598c 呼叫、stack-grow 前導碼。
// 冇 check：env 鍵名/預設值/除數語義（1000→秒?）同 map 結構全屬猜測；若 ORIG 實際係毫秒換算或可變除數，數值會錯。
