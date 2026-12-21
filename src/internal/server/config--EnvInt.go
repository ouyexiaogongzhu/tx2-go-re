package server

import (
	"os"
	"strconv"
	"strings"
	"testing"
)

// EnvInt mirrors tx2/internal/config.EnvInt: os.Getenv -> TrimSpace -> Atoi,
// falling back to def when unset, blank, or unparsable.
func EnvInt(key string, def int) int {
	s := strings.TrimSpace(os.Getenv(key))
	if len(s) == 0 {
		return def
	}
	n, err := strconv.Atoi(s)
	if err != nil {
		return def
	}
	return n
}

func TestEnvInt(t *testing.T) {
	t.Setenv("TW2_TEST_INT", "  42 ")
	if got := EnvInt("TW2_TEST_INT", 7); got != 42 {
		t.Fatalf("got %d want 42", got)
	}
	t.Setenv("TW2_TEST_INT", "   ")
	if got := EnvInt("TW2_TEST_INT", 7); got != 7 {
		t.Fatalf("blank: got %d want 7", got)
	}
	t.Setenv("TW2_TEST_INT", "12x")
	if got := EnvInt("TW2_TEST_INT", 7); got != 7 {
		t.Fatalf("bad: got %d want 7", got)
	}
	if got := EnvInt("TW2_TEST_INT_UNSET", 7); got != 7 {
		t.Fatalf("unset: got %d want 7", got)
	}
}
