package store

// Task K pbkdf2 golden: ORIG verdict from tw2dbmgr.exe store.glob..func1
// (passwd.go:61-74) @0x732de0 / tw2server.exe @0x781220 / tw2gate.exe:
//
//	v := strings.TrimSpace(os.Getenv("TW2_PBKDF2_ITER"))
//	if v == "" || err != nil || n < 0x3E8 (1000)  → 0x186A0 (100000)
//	if n > 0x1E8480 (2000000)                     → clamp 2000000
//	else n
//
// The round-6A "c=4096" verdict was the embedded .rdata sample vector
// (pbkdf2-sha256$4096$c2FsdA$...), NOT the runtime default.

import (
	"os"
	"testing"
)

func TestPbkdf2ItersORIGDefault(t *testing.T) {
	os.Unsetenv("TW2_PBKDF2_ITER")
	if n := pbkdf2Iters(); n != 100000 {
		t.Fatalf("default iters = %d, want 100000 (ORIG 0x186A0)", n)
	}
}

func TestPbkdf2ItersORIGEnvClamp(t *testing.T) {
	cases := []struct {
		env  string
		want int
	}{
		{"", 100000},         // empty -> default
		{"  ", 100000},       // whitespace -> default
		{"abc", 100000},      // parse error -> default
		{"500", 100000},      // < 1000 (0x3E8) -> default
		{"1000", 1000},       // floor exact
		{"50000", 50000},     // in range
		{"2000000", 2000000}, // ceiling exact (0x1E8480)
		{"3000000", 2000000}, // > ceiling -> clamp
		{" 77777 ", 77777},   // trimmed
	}
	for _, c := range cases {
		os.Setenv("TW2_PBKDF2_ITER", c.env)
		if n := pbkdf2Iters(); n != c.want {
			t.Errorf("TW2_PBKDF2_ITER=%q: iters = %d, want %d", c.env, n, c.want)
		}
	}
	os.Unsetenv("TW2_PBKDF2_ITER")
}
