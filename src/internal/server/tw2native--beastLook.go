package server

import (
	"math"
	"unicode/utf8"

	"tx2/internal/config"
)

// beastRec 對應 ORIG 棧上 3 元素、stride 16 嘅 table（+0x30/+0x34/+0x38）。
type beastRec struct {
	id   uint32
	kind uint32
	mask uint64
}

// beastTable 對應 g_aa9b00/g_aa9b28 嗰三筆 stack 初始化；ORIG 內容係 garbage-looking
// 常數，暫用零值佔位（升級：還原 rodata 後填返真實 id/kind/mask）。
var beastTable = [3]beastRec{}

// beastLook 對應 main.beastLook：name 行 rolling hash → %3 選 table 項，回傳 id。
func beastLook(name string, v int64) uint32 {
	var h int32 // ORIG: 0x83 hash 用 int32 算術
	for i := 0; i < len(name); i++ {
		var r rune
		if name[i] >= utf8.RuneSelf {
			rr, sz := utf8.DecodeRuneInString(name[i:])
			r, i = rr, i+sz-1
		} else {
			r = rune(name[i])
		}
		h = int32(r) + h*0x83
	}
	idx := int(h % 3) // ORIG: magic-mul div-by-3 + panicIndex(idx, _, 3)
	b := beastTable[idx]

	// g_aa94e0：float 乘數，未解 → config shortcut（限制：只可調 scale；若係協議常數就改返 literal）
	scale := config.EnvFloat("TW2_BEAST_LOOK_SCALE", 1.0)
	_ = math.Min(float64(v)*scale, float64(b.kind)) // ORIG: math_archMin(idx*16, kind, v)，結果未被使用

	return b.id
}
