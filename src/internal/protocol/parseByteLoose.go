package protocol

import (
	"strconv"
	"strings"
)

// parseByteLoose parses a byte (0-255) from a string.
// Reconstructed from zword pseudocode at 0x7ddbe0.
// Supports optional whitespace and optional "0x"/"0X" prefix.
// Returns 0 on failure or out-of-range.
func parseByteLoose(s string) uint64 {
	trimmed := strings.TrimSpace(s)
	if len(trimmed) == 0 {
		return 0
	}

	// Check for "0x" or "0X" prefix
	hasPrefix := false
	if len(trimmed) >= 2 {
		prefix := trimmed[:2]
		if prefix == "0x" || prefix == "0X" {
			hasPrefix = true
		}
	}

	var value uint64
	var err error
	if !hasPrefix {
		// Auto-detect base (strconv.ParseUint with base=0)
		value, err = strconv.ParseUint(trimmed, 0, 64)
	} else {
		// Skip the "0x"/"0X" prefix and parse with base 16
		if len(trimmed) < 2 {
			return 0
		}
		value, err = strconv.ParseUint(trimmed[2:], 16, 64)
	}

	if err != nil {
		return 0
	}

	// Check range [1, 255] (byte range)
	if value-1 <= 0xfe {
		return value
	}
	return 0
}

