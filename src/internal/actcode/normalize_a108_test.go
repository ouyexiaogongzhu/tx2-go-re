package actcode

// A108 red test — ORIG actcode--Normalize.c:72-92：保留全部 [A-Za-z0-9]
// (a-z 轉大寫，其餘原樣），非 ASCII rune 丟棄).現行實作只留 32 字元
// alphabet（丟 I/O/0/1），與 ORIG 不符。

import "testing"

func TestA108NormalizeKeepsAllAlnumORIG(t *testing.T) {
	cases := []struct{ in, want string }{
		{"IO10ab", "IO10AB"},     // I/O/0/1 依 ORIG 保留
		{" ab-cd ef ", "ABCDEF"}, // 分隔符丟棄 (既有行為不變)
		{"é中x", "X"},             // 非 ASCII rune 丟棄
		{"09AZ", "09AZ"},
	}
	for _, c := range cases {
		if got := Normalize(c.in); got != c.want {
			t.Fatalf("Normalize(%q): want %q got %q", c.in, c.want, got)
		}
	}
}
