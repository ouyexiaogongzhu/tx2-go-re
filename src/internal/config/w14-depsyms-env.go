package config

import (
	"os"
	"strings"
)

// W14 dep-syms（feat/dep-syms）：EnvString / EnvBytes 係 R3b/W12 池稿引用面嘅缺口符號。
// ORIG 只有 EnvStr（config--EnvStr.c）；EnvString 照 master EnvInt 家族形（config_impl.go:143）
// 提供同名面。EnvBytes 為 draft-invented（ORIG 無此符號），同家族形。

// EnvString reads a string env var with default（EnvStr 別名；稿面用 EnvString 名）。
func EnvString(key, def string) string { return EnvStr(key, def) }

// EnvBytes reads a raw []byte env var with default（TrimSpace 後原樣 bytes）。
func EnvBytes(key string, def []byte) []byte {
	v := strings.TrimSpace(os.Getenv(key))
	if v == "" {
		return def
	}
	return []byte(v)
}
