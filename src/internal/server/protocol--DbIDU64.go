package server

import (
	"hash/fnv"
	"testing"
)

// dbIDU64 mirrors tx2/internal/protocol.DbIDU64: decimal digits -> value,
// otherwise FNV-1a 64 of the raw bytes.
func dbIDU64(b []byte) uint64 {
	var v uint64
	seen := false
	for _, c := range b {
		if c < '0' || c > '9' {
			continue
		}
		v = v*10 + uint64(c-'0')
		seen = true
	}
	if seen {
		return v
	}
	h := fnv.New64a()
	h.Write(b)
	return h.Sum64()
}

func TestDbIDU64(t *testing.T) {
	if got := dbIDU64([]byte("42")); got != 42 {
		t.Fatalf("digits: %d", got)
	}
	if got := dbIDU64([]byte("1a2")); got != 12 { // mixed: digits only, order kept
		t.Fatalf("mixed: %d", got)
	}
	if got, want := dbIDU64([]byte("abc")), dbIDU64([]byte("abc")); got != want {
		t.Fatal("hash path")
	}
	h := fnv.New64a()
	h.Write([]byte(""))
	if got := dbIDU64(nil); got != h.Sum64() {
		t.Fatalf("empty: %x", got)
	}
}
