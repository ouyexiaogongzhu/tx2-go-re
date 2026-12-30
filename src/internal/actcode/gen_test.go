package actcode

import (
	"strings"
	"testing"
)

// TestNextShapeAndUniqueness: Next(n,length) returns n unique codes of the
// requested length, every char in the alphabet (Next @0x7d3600 / one @0x7d3980).
func TestNextShapeAndUniqueness(t *testing.T) {
	g := NewGenSeed("unit-test-seed")
	codes := g.Next(20, 16)
	if len(codes) != 20 {
		t.Fatalf("got %d codes, want 20", len(codes))
	}
	seen := map[string]bool{}
	for _, c := range codes {
		if len(c) != 16 {
			t.Fatalf("code %q len = %d, want 16", c, len(c))
		}
		for _, r := range c {
			if !strings.ContainsRune(alphabet, r) {
				t.Fatalf("code %q has char %q outside alphabet", c, r)
			}
		}
		if seen[c] {
			t.Fatalf("duplicate code %q in batch", c)
		}
		seen[c] = true
	}
}

// TestNextDeterministicSeeded: the same seed yields the identical sequence
// (NewGenSeed -> sha256 key -> sha256(key‖seq) block).
func TestNextDeterministicSeeded(t *testing.T) {
	a := NewGenSeed("repro-42").Next(8, 16)
	b := NewGenSeed("repro-42").Next(8, 16)
	if len(a) != len(b) {
		t.Fatalf("len mismatch %d vs %d", len(a), len(b))
	}
	for i := range a {
		if a[i] != b[i] {
			t.Fatalf("code %d differs: %q vs %q", i, a[i], b[i])
		}
	}
	// a different seed diverges
	c := NewGenSeed("repro-43").Next(8, 16)
	if c[0] == a[0] {
		t.Fatalf("different seeds produced identical first code %q", a[0])
	}
}

// TestNextLengthClamp: length is clamped into the [8,32] window the original
// validates (Next @0x7d3600 rejects/normalises out-of-range widths).
func TestNextLengthClamp(t *testing.T) {
	g := NewGen()
	for _, tc := range []struct{ in, want int }{{4, 8}, {100, 32}, {16, 16}, {8, 8}, {32, 32}} {
		codes := g.Next(3, tc.in)
		if len(codes) != 3 {
			t.Fatalf("in=%d got %d codes", tc.in, len(codes))
		}
		for _, c := range codes {
			if len(c) != tc.want {
				t.Fatalf("in=%d code %q len = %d, want %d", tc.in, c, len(c), tc.want)
			}
		}
	}
}

// TestSeqAdvances: successive one() calls consume distinct seq values (codes
// differ even with entropy held constant by the seeded deterministic block).
func TestSeqAdvances(t *testing.T) {
	g := NewGenSeed("seq-probe")
	first := g.one(16)
	second := g.one(16)
	if g.seq != 2 {
		t.Fatalf("seq = %d after two one() calls, want 2", g.seq)
	}
	if first == second {
		t.Fatalf("one() returned identical code %q twice", first)
	}
}

// TestNewGenRandIndependent: two rand-keyed gens produce different keys, so
// their deterministic-block sequences diverge.
func TestNewGenRandIndependent(t *testing.T) {
	a, b := NewGen(), NewGen()
	if a == nil || b == nil {
		t.Fatal("NewGen returned nil")
	}
	if a.key == b.key {
		t.Fatal("two NewGen() shares a key")
	}
}

// TestNormalizeLooksLikeMask: helper contract.
func TestNormalizeLooksLikeMask(t *testing.T) {
	if got := Normalize(" ab-cd ef "); got != "ABCDEF" {
		t.Fatalf("Normalize = %q", got)
	}
	if !LooksLikeCode("ABCD2345") {
		t.Fatal("LooksLikeCode(ABCD2345) = false")
	}
	if LooksLikeCode("ABCD-I/O") {
		t.Fatal("LooksLikeCode accepted I/O")
	}
	if got := Mask("23456789ABCDEFGH"); got != "2345…EFGH" {
		t.Fatalf("Mask = %q", got)
	}
	// A108 修正：ORIG actcode--Normalize.c:72-92 keeps all alnum (incl I/O/0/1);
	// old expectation (strip I/O) contradicts ORIG; updated per pseudocode.
	if got := Normalize("ABCDEFGHIJKLMNOP"); got != "ABCDEFGHIJKLMNOP" {
		t.Fatalf("Normalize kept-alnum = %q", got)
	}
}