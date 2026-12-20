package server

import "testing"

// D16 (live tw2.exe 2026-12-21 07:17:46, gate.log 24B select): the b8
// wrapped real-client C3 is varlen [00][len BE16][nameLen][name][seq u32]
// — inner[1] is the BE-length HIGH byte, not the nameLen. parseNameLen
// must recover the name so a REAL select no longer falls into the blank
// poll path (11B ctr-only ack, 230x 60ms retries, 斷線).
func TestParseNameLenVarlenSelectD16(t *testing.T) {
	inner := []byte{0xc3, 0x00, 0x0b, 0x0a, 'B', '8', '6', 'A', '7', '4', '8', '7', '9', '3', 0x6e, 0x00, 0x00, 0x00}
	reconstructed := append([]byte{inner[1]}, inner[2:]...)
	name, _ := parseNameLen(reconstructed)
	if name != "B86A748793" {
		t.Fatalf("varlen select name=%q, want B86A748793", name)
	}
	// D13 blank poll (10B b8 01 key c3 00 00 00) must stay blank.
	// parseNameLen falls back to the raw tail (2 NULs) here; the blank
	// classification happens via isBlankWireName, exactly as in onB8Channel.
	blank, _ := parseNameLen([]byte{0x00, 0x00, 0x00})
	if !isBlankWireName([]byte(blank)) {
		t.Fatalf("blank poll name=%q, want blank-wire name", blank)
	}
}
