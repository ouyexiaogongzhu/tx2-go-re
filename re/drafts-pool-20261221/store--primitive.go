package server

import "strings"

// primitive 對應 0x77e3e0：store 內部 primitive 查詢 + 結果字串分類。
// 兩個 map 用同一 key 查；miss 路徑用 nil sentinel，hit 路徑用 map 入面嘅 value。
func (s *Store) primitive(a, b, key string, c, d string) string {
	n := s.primitiveCount[key] // map g_197e620：int64 計數
	v, ok := s.primitiveState[key]
	if !ok {
		v = nil // g_1017e78：miss sentinel
	}
	// v33/v49：count>0 直接用，否則 -1（原樣保留，唔改 clamp 語義）
	l := n
	if l <= 0 {
		l = -1
	}
	// concatstring3(c, d, "|", a, b[:l])；g_1010008 = 1 byte 分隔符
	composed := c + d + "|" + a + b[:l]
	if v == nil {
		composed = strings.TrimSuffix(composed, "|") // g_cd124e len=4
	}
	if composed == "" {
		composed = "nil" // g_cd219d len=5
	}
	switch composed {
	case "unresolved", "missing":
		return composed
	case "blobtype":
		if v == nil {
			return composed
		}
		if other, ok := v.(string); ok && other == "UNRESOLVED" {
			return composed
		}
	}
	return composed
}

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// 真 Store 在 tx2/internal/store/types.go:257（log/db/dbFile/schemaSQL）。
// primitiveCount（ORIG map g_197e620 計數）／primitiveState（miss sentinel g_1017e78）真欄位未還原。
type Store struct {
	primitiveCount map[string]int64
	primitiveState map[string]interface{}
}
