package store

import "tx2/internal/config"

// primitive 對應 ORIG tx2/internal/store.primitive：map 攞上限 → 截斷/拼 key → 比對三個哨兵值決定回傳。
// 未解符號用 config shortcut 接住；wire 字面常數保持原樣。

const (
	primUnresolved = "unresolved\n" // ORIG 字面：len 10
	primMissing    = "missing"      // ORIG 字面：len 7
	primBlocked    = "blocked"      // ORIG 字面：len 8
)

// primitive 回傳 (value, ok)。ok=false 對應 ORIG 三個哨兵分支（unresolved/missing/blocked）。
func (s *Store) primitive(kind, name string) (string, bool) {
	lim := s.primitiveLimit(kind) // ORIG: mapaccess1_faststr(g_197e620, name)
	if lim <= 0 {
		lim = -1 // ORIG: (int64)v > 0 ? v : -1
	}
	key := s.primitivePrefix() + name[:lim] // ORIG: concatstring3(prefix, g_1010008(1 byte), name[:lim])

	v, ok := s.storePrimitive(key) // ORIG: mapaccess2_faststr(g_197e628, key)
	if !ok {
		v = config.EnvString("TW2_PRIMITIVE_MISSING_DEFAULT", "") // shortcut: ORIG g_1017e78 未解；有實際預設值就換成字面常數
	}
	switch key {
	case primUnresolved, primMissing:
		return v, false
	case primBlocked:
		return v, false
	}
	return v, true
}

func (s *Store) primitiveLimit(kind string) int {
	// shortcut: ORIG map[string]int 無 default；map 邊界就當 0 → 上面 clamp 成 -1。
	// 升级條件：需要 per-kind 上限可調時先抽成 config map。
	return s.primitiveLimits[kind]
}

func (s *Store) primitivePrefix() string {
	// shortcut: ORIG g_1010008 係 1-byte 全局字串（分隔符），未解；確認後改字面常數。
	return config.EnvString("TW2_PRIMITIVE_PREFIX", "")
}

func (s *Store) storePrimitive(key string) (string, bool) {
	v, ok := s.primitives[key]
	return v, ok
}
