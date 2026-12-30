package config

// ORIG 斂財鬼 config 常數回歸（fix/mammon-orig）。
// 證據：config/init.c 936-939（0x5292e0）：g_19d6b49=0xBD、g_19d7060=0x15=sub21、
// g_19d6bb8=EnvNotOff("TW2_MAMMON")（0xcd677a binary 直讀 "TW2_MAMMON"）、
// g_19d7358=EnvIntMin("TW2_MAMMON_COOL", 0x3c, 0)（0xcdcbd3 直讀
// "TW2_MAMMON_COOL"，預設 60s 下限 0）。order_cool_down 沿用 0xBD/sub46
// （AvatarOrderCoolDown*），mammon 鍵 4（orig-kobold-evidence.md R241）。

import "testing"

func TestMammonConfigOrig(t *testing.T) {
	if !MammonEnabled() {
		t.Fatalf("MammonEnabled: unset env must default ON")
	}
	for _, off := range []string{"0", "off"} {
		t.Setenv("TW2_MAMMON", off)
		if MammonEnabled() {
			t.Fatalf("MammonEnabled: TW2_MAMMON=%q must be OFF", off)
		}
	}
	t.Setenv("TW2_MAMMON", "")
	if got := MammonCoolSec(); got != 60 {
		t.Fatalf("MammonCoolSec: want default 60, got %d", got)
	}
	t.Setenv("TW2_MAMMON_COOL", "0")
	if got := MammonCoolSec(); got != 0 {
		t.Fatalf("MammonCoolSec: want clamped 0, got %d", got)
	}
	t.Setenv("TW2_MAMMON_COOL", "7")
	if got := MammonCoolSec(); got != 7 {
		t.Fatalf("MammonCoolSec: want 7, got %d", got)
	}
}

func TestMammonWireConstantsOrig(t *testing.T) {
	if AvatarMammonSummonMsgID != 0xbd || AvatarMammonSummonSubIdx != 21 {
		t.Fatalf("mammon summon: want 0xbd/sub21, got %#x/%d", AvatarMammonSummonMsgID, AvatarMammonSummonSubIdx)
	}
	if AvatarOrderCoolDownMsgID != 0xbd || AvatarOrderCoolDownSubIdx != 46 {
		t.Fatalf("order cool down: want 0xbd/sub46, got %#x/%d", AvatarOrderCoolDownMsgID, AvatarOrderCoolDownSubIdx)
	}
}
