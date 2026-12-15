package protocol

// BuildAvatarPropUpdate builds an avatar property update packet.
// Recovered from zword pseudocode at 0x7ef87a:
//   body = [u32 LE entityID][data...]
//   msgID = propType - 0x40   (avatar property range)
func BuildAvatarPropUpdate(entityID uint32, propType uint64, data []byte, flags uint64, a6, a7 uint64) []byte {
	msgID := uint32(propType - 0x40)
	body := make([]byte, 0, 4+len(data))
	body = append(body, le32(entityID)...)
	body = append(body, data...)
	return BuildClientInterface(msgID, body, len(body), len(body), flags, a7)
}
