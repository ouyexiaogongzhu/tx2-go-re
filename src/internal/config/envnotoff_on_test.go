package config

import "testing"

// RED (fix-log 20261228 觀察1): EnvNotOff 把 "on" 歸入 false 列舉，
// TW2_ACTCODE=on 靜默唔開閘。修復後 "on" 必須係「非 off」組。
func TestEnvNotOffOnIsTrue(t *testing.T) {
	t.Setenv("TW2_ENVCHECK_PROBE", "on")
	if !EnvNotOff("TW2_ENVCHECK_PROBE") {
		t.Fatal(`EnvNotOff("on") = false, want true`)
	}
}

// 回歸保護：其余值語義不變。
func TestEnvNotOffOtherValuesUnchanged(t *testing.T) {
	cases := []struct {
		v    string
		want bool
	}{
		{"0", false},
		{"off", false},
		{"false", false},
		{"OFF", false}, // 大小寫正規化維持
		{"", true},     // 空值 -> true（現行語義）
		{"no", true},   // "no" -> true（現行語義，註解載明）
		{"1", true},
		{"true", true},
		{"yes", true},
		{"garbage", true},
	}
	for _, c := range cases {
		t.Setenv("TW2_ENVCHECK_PROBE", c.v)
		if got := EnvNotOff("TW2_ENVCHECK_PROBE"); got != c.want {
			t.Fatalf("EnvNotOff(%q) = %v, want %v", c.v, got, c.want)
		}
	}
	// unset -> true
	t.Setenv("TW2_ENVCHECK_PROBE", "")
	if EnvNotOff("TW2_ENVCHECK_PROBE") != true {
		t.Fatal("EnvNotOff(unset) != true")
	}
}
