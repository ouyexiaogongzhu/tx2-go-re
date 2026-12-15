package protocol

// DbIDU64 converts a byte slice to a uint64, either by parsing decimal digits
// or by computing an FNV-1a hash if no digits are present.
// Reconstructed from zword pseudocode at 0x7dxxxx.
// If the input contains decimal digits (0-9), it parses them as a base-10 number.
// Otherwise, it computes an FNV-1a hash of the input.
func DbIDU64(data []byte) uint64 {
	// First, try to parse as decimal
	var result uint64 = 0
	var hasDigit bool = false
	for i := 0; i < len(data); i++ {
		digit := uint64(data[i]) - 0x30  // ASCII '0' = 0x30
		if digit <= 9 {
			result = digit + (result + result*4) * 2  // result = result*10 + digit
			hasDigit = true
		}
	}
	if hasDigit {
		return result
	}
	
	// Fallback: compute FNV-1a hash
	var hash uint64 = 0xcbf29ce484222325  // FNV offset basis
	for i := 0; i < len(data); i++ {
		hash = (hash ^ uint64(data[i])) * 0x100000001b3  // FNV prime
	}
	return hash
}

