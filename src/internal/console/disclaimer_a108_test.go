package console

// A108 red tests — ORIG 行為斷言（console/disclaimerEnabled.c、disclaimerInterval.c 偽碼）。
// 環境名實證：tw2game.exe strings → "TW2_DISCLAIMER"(14B)、"TW2_DISCLAIMER_MS"(17B)。

import (
	"testing"
	"time"
)

func TestA108DisclaimerEnabledEnv(t *testing.T) {
	cases := []struct {
		val  string
		want bool
	}{
		{"", true},     // ORIG: 空值 fall-through → true
		{"0", false},   // ORIG: len1 '0' → false
		{"no", false},  // ORIG: len2 "no" → false
		{"off", false}, // ORIG: len3 "off" → false
		{"false", false},
		{"OFF", true}, // ORIG 無 ToLower，大小寫敏感
		{"1", true},
		{"whatever", true},
	}
	for _, c := range cases {
		t.Setenv("TW2_DISCLAIMER", c.val)
		if got := disclaimerEnabled(); got != c.want {
			t.Fatalf("TW2_DISCLAIMER=%q: want %v got %v", c.val, c.want, got)
		}
	}
}

func TestA108DisclaimerIntervalEnv(t *testing.T) {
	cases := []struct {
		val  string
		want time.Duration
	}{
		{"", 10000 * time.Millisecond},      // ORIG: 空 → 預設 10000ms
		{"30000", 30000 * time.Millisecond}, // ORIG: Atoi 成功原值
		{"abc", 10000 * time.Millisecond},   // ORIG: Atoi 失敗 → 預設
		{"500", 1000 * time.Millisecond},    // ORIG: clamp 下限 1000ms
		{"-5", 1000 * time.Millisecond},     // ORIG: clamp 下限
	}
	for _, c := range cases {
		t.Setenv("TW2_DISCLAIMER_MS", c.val)
		if got := disclaimerInterval(); got != c.want {
			t.Fatalf("TW2_DISCLAIMER_MS=%q: want %v got %v", c.val, c.want, got)
		}
	}
}
