package protocol

import (
	"math"
)

// AngleToInt8 converts a float64 angle (in radians) to an int8 byte (0-255 range).
// Reconstructed from zword pseudocode at 0x7ded00.
// Formula: (angle / 2π) * 256, then truncate to int and wrap to int8.
// Constants extracted from binary:
//   g_da1470 (divisor)    = 6.283185307179586 = 2π
//   g_da15d8 (multiplier) = 256.0
func AngleToInt8(angleBits uint64) uint64 {
	// Reinterpret the uint64 bits as a float64
	angle := math.Float64frombits(angleBits)
	
	// Convert: (angle / 2π) * 256
	result := (angle / (2 * math.Pi)) * 256.0
	
	// Truncate to int32 (signed)
	i32 := int32(result)
	
	// Wrap to int8 range: interpret low byte as signed int8
	// This is equivalent to: if result > 127, it wraps to negative; if < -128, wraps to positive
	return uint64(uint8(i32))
}

