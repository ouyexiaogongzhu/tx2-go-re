package server

import (
	"sort"
	"testing"
)

// aliasEntry mirrors the ORIG 0x30-byte table element: id at +0, alias slice at +8.
type aliasEntry struct {
	id      uint64
	aliases []uint64
}

// buildAliasIndex mirrors tx2/internal/config.init.2: index table entries by alias
// (self-index when the alias list is empty), then insertion-sort every bucket ascending.
func buildAliasIndex(entries []aliasEntry) map[uint64][]uint64 {
	m := make(map[uint64][]uint64, 10) // ORIG makemap hint 0xa; bump only if the table outgrows it
	for _, e := range entries {
		if len(e.aliases) == 0 {
			m[e.id] = append(m[e.id], e.id)
			continue
		}
		for _, a := range e.aliases {
			m[a] = append(m[a], e.id)
		}
	}
	for _, v := range m {
		sort.SliceStable(v, func(i, j int) bool { return v[i] < v[j] })
	}
	return m
}

func TestBuildAliasIndex(t *testing.T) {
	got := buildAliasIndex([]aliasEntry{
		{id: 7},
		{id: 3, aliases: []uint64{30, 31}},
		{id: 9, aliases: []uint64{31}},
	})
	if len(got) != 4 {
		t.Fatalf("len=%d want 4", len(got))
	}
	if v := got[30]; len(v) != 1 || v[0] != 3 {
		t.Fatalf("got[30]=%v want [3]", v)
	}
	if v := got[31]; len(v) != 2 || v[0] != 3 || v[1] != 9 {
		t.Fatalf("got[31]=%v want [3 9]", v)
	}
	if v := got[7]; len(v) != 1 || v[0] != 7 {
		t.Fatalf("got[7]=%v want [7]", v)
	}
}
