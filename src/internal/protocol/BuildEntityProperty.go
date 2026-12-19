package protocol

// BuildEntityProperty builds an entity property packet.
// Recovered from zword pseudocode at 0x801480:
//   body = [u32 LE entityID][data...]
//   msgID = (propType & 0x3f) | 0xc0   (base methods)
// propType must be <= 0x3f (binary panics otherwise).
func BuildEntityProperty(entityID uint32, propType uint64, data []byte, flags uint64, a6, a7 uint64) []byte {
	if propType > 0x3f {
		return nil
	}
	msgID := uint32(propType&0x3f) | 0xc0
	body := make([]byte, 0, 4+len(data))
	body = append(body, le32(entityID)...)
	body = append(body, data...)
	return BuildClientInterface(msgID, body, len(body), len(body), flags, a7)
}
