package config

// ORIG 土地公公 config 常數回歸（fix/kobold-orig）。
// 證據：orig-kobold-evidence.md §1.5（config--init.c @0x5292e0）：
// KoboldEnabled = EnvNotOff("TW2_KOBOLD") 預設開；KoboldCoolSec =
// EnvIntMin("TW2_KOBOLD_COOL", 2, 0)；回包 0xBD/sub20；order_cool_down 0xBD/sub46。

import "testing"

func TestKoboldConfigOrig(t *testing.T) {
	t.Setenv("TW2_KOBOLD", "")
	if !KoboldEnabled() {
		t.Fatalf("KoboldEnabled: unset env must default ON")
	}
	for _, off := range []string{"0", "off", "false"} {
		t.Setenv("TW2_KOBOLD", off)
		if KoboldEnabled() {
			t.Fatalf("KoboldEnabled: TW2_KOBOLD=%q must be OFF", off)
		}
	}
	t.Setenv("TW2_KOBOLD", "")

	t.Setenv("TW2_KOBOLD_COOL", "")
	if got := KoboldCoolSec(); got != 2 {
		t.Fatalf("KoboldCoolSec: want default 2, got %d", got)
	}
	t.Setenv("TW2_KOBOLD_COOL", "-5")
	if got := KoboldCoolSec(); got != 0 {
		t.Fatalf("KoboldCoolSec: want clamped 0, got %d", got)
	}
	t.Setenv("TW2_KOBOLD_COOL", "7")
	if got := KoboldCoolSec(); got != 7 {
		t.Fatalf("KoboldCoolSec: want 7, got %d", got)
	}
}

func TestKoboldWireConstantsOrig(t *testing.T) {
	if AvatarKoboldSummonMsgID != 0xbd || AvatarKoboldSummonSubIdx != 20 {
		t.Fatalf("kobold summon: want 0xbd/sub20, got %#x/%d", AvatarKoboldSummonMsgID, AvatarKoboldSummonSubIdx)
	}
	if AvatarOrderCoolDownMsgID != 0xbd || AvatarOrderCoolDownSubIdx != 46 {
		t.Fatalf("order cool down: want 0xbd/sub46, got %#x/%d", AvatarOrderCoolDownMsgID, AvatarOrderCoolDownSubIdx)
	}
}
