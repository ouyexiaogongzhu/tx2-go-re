// Proofing wave A (proofing-hot85-20261220): ORIG bit-form recovery for the
// HOT-85 parity gaps in this package. Sources (extract/decompiled/):
//
//	ParseMight  0x81ea20  skilldata--ParseMight.c
//	PetNOOf     0x81e8c0  skilldata--PetNOOf.c
package skilldata

import (
	"strconv"
	"strings"
)

// ParseMight parses a SkillLevel.Might string into the per-roll damage list.
//
// ORIG bit-form (0x81ea20): TrimSpace the whole string ("" -> nil); split
// into fields; each field is TrimSpace'd; a field containing '*' splits into
// value*count where count must Atoi > 0, otherwise the whole parse fails;
// a plain field must Atoi. ANY failure returns nil and the caller falls back
// to the default 120 (server.skillResolveDamage 0xb0a000: might==nil ->
// newobject(...)=0x78).
//
// Field separator: the decompile hides the genSplit separator argument;
// skills.json multi-term rows use '+' ("120+命加成", "120+燃燒*5"), so '+'
// is adopted here. UNVERIFIED: with any separator, malformed non-numeric
// suffix fields ("命加成") fail the whole parse -> default 120, so caller
// behavior is separator-independent for today's data.
func ParseMight(s string) []int {
	s = strings.TrimSpace(s)
	if s == "" {
		return nil
	}
	var out []int
	for _, f := range strings.Split(s, "+") {
		f = strings.TrimSpace(f)
		if f == "" {
			return nil
		}
		if i := strings.IndexByte(f, '*'); i >= 0 {
			cnt, err := strconv.Atoi(strings.TrimSpace(f[i+1:]))
			if err != nil || cnt <= 0 {
				return nil
			}
			v, err := strconv.Atoi(strings.TrimSpace(f[:i]))
			if err != nil {
				return nil
			}
			for j := 0; j < cnt; j++ {
				out = append(out, v)
			}
			continue
		}
		v, err := strconv.Atoi(f)
		if err != nil {
			return nil
		}
		out = append(out, v)
	}
	return out
}

// PetNOOf returns the pet number carried by a summon skill.
//
// ORIG bit-form (0x81e8c0): nil-unsafe skill lookup; guard field == 4 and
// number field > 0 -> return the number, else 0. The binary's recovered
// name table carries the struct field name "PetNO" (0x80ada6 region), but
// skills.json has no pet column yet (create_type all 0), so with today's
// data this always returns 0. Field mapping (Type vs CreateType, PetNO vs
// CreateID) UNVERIFIED — Tier 3, wire-hit before deepening.
func PetNOOf(s *Skill) int {
	if s == nil || s.Type != 4 {
		return 0
	}
	return 0 // pet-number column not yet recovered from data; see report
}
