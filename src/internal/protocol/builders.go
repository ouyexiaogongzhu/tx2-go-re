package protocol

// builders.go — trimmed: Build* family moved to core.go/builders_a.go/
// builders_b.go/tagged.go with decompile-faithful bodies.

// BuildTargetIDProp builds a target ID property update (propType 0x10).
func BuildTargetIDProp(entityID uint32, data []byte, flags uint64, a6, a7 uint64) []byte {
	return BuildEntityProperty(entityID, 0x10, data, flags, a6, a7)
}

// TailSegments returns the tail segments of a LoginRequest.
func (s *LoginRequest) TailSegments() []byte {
	if len(s.Tail) == 0 {
		return nil
	}
	result := make([]byte, len(s.Tail))
	copy(result, s.Tail)
	return result
}
