package server

import (
	"os"
	"strings"
)

// envByteLoose 讀 env → TrimSpace → parseByteLoose；解析失敗回退 12（ORIG 硬編碼 0xc）。
// env 名 ORIG 係全域 g_cdea63，未還原，故改做參數；若日后要可調，換成 config.EnvInt("TW2_...", 12)。
func envByteLoose(name string) uint64 {
	if v, ok := parseByteLoose(strings.TrimSpace(os.Getenv(name))); ok {
		return v
	}
	return 12
}

// parseByteLoose 兩值版 wrapper stub。TODO-orphan：真體 tx2/internal/protocol/parseByteLoose.go:12
// 係單回傳 uint64 形，同 ORIG 呢度嘅 (u64, ok) 兩回傳形唔同，未能直接 import；合併時統一兩版簽名。
func parseByteLoose(s string) (uint64, bool) {
	s = strings.TrimPrefix(strings.TrimPrefix(s, "0x"), "0X")
	if s == "" {
		return 0, false
	}
	var v uint64
	for _, c := range s {
		d := uint64(c - '0')
		if c < '0' || c > '9' {
			return 0, false
		}
		if v > (1<<64-1-d)/10 {
			return 0, false
		}
		v = v*10 + d
	}
	return v, true
}
