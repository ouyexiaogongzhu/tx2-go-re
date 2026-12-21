package server

import "os"

// shortcut: ORIG env key 係 14 bytes (g_cdb454)，未 recovered；拿到真名就換呢個 const。
const envLegacyFlagName = "TW2_LEGACYFLAG"

// shortcut: ORIG warn text 係 166 bytes (g_d565cd)，未 recovered；佔位，換返原文就得。
const envLegacyFlagMsg = "TODO: recovered 166-byte deprecation warning text"

func legacyFlagEnabled() bool {
	if os.Getenv(envLegacyFlagName) != "1" {
		return false
	}
	envWarn(envLegacyFlagName, envLegacyFlagMsg)
	return true
}

// TODO-orphan: 對應 tx2/internal/config config_impl.go:28 envWarn(key, msg string)
// （未導出，不可 import）；合併入 config 時改用真符號並刪本 stub
func envWarn(key, msg string) {}
