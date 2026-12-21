package server

import (
	"os"
	"testing"
)

// TW2_DEV_MODES / TW2_CONFIRM_DEV_MODES: names guessed from env-string lengths (13/21).
func envGateEnabled() bool {
	if os.Getenv("TW2_DEV_MODES") != "1" {
		return false
	}
	if os.Getenv("TW2_CONFIRM_DEV_MODES") != "YES" {
		envWarn("TW2_DEV_MODES=1 requires TW2_CONFIRM_DEV_MODES=YES")
		return false
	}
	envWarn("TW2_DEV_MODES confirmed by TW2_CONFIRM_DEV_MODES=YES")
	return true
}

func TestEnvGateEnabled(t *testing.T) {
	t.Setenv("TW2_DEV_MODES", "")
	if envGateEnabled() {
		t.Fatal("off when flag unset")
	}
	t.Setenv("TW2_DEV_MODES", "1")
	if envGateEnabled() {
		t.Fatal("off when confirm unset")
	}
	t.Setenv("TW2_CONFIRM_DEV_MODES", "NO")
	if envGateEnabled() {
		t.Fatal("off when confirm != YES")
	}
	t.Setenv("TW2_CONFIRM_DEV_MODES", "YES")
	if !envGateEnabled() {
		t.Fatal("on when flag=1 and confirm=YES")
	}
}

// TODO-orphan: 對應 tx2/internal/config config_impl.go:28 envWarn(key, msg string)
// （未導出）；draft 版簡化成單 msg 參數，合併時對齊真簽名
func envWarn(msg string) {}
