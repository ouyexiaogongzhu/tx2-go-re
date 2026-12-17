// BuildChatToGM — chat_to_gm (Avatar ClientMethod 0x93, MESSAGE only, no
// KEY_NAME per 9c05fc29.bwpack.xml:931 / tx2_chat_wire [W4]). Echo goes to
// the SAME player only (never broadcast) so GM command results do not leak.
// Frame: entity client method 0x93, body [u32 LE eid][u8 len][GBK text].
package protocol

func BuildChatToGM(entityID uint32, text string) []byte {
	tb := []byte(text)
	if len(tb) > 0xff {
		tb = tb[:0xff]
	}
	body := make([]byte, 0, len(tb)+1)
	body = append(body, byte(len(tb)))
	body = append(body, tb...)
	return BuildEntityClientMethod(0x93, entityID, body, 0, 0, 0)
}

// BuildAttrBlockPayload — the 0xE0 avatar attr-channel payload (wire msgID
// 0xA0 via BuildAvatarPropUpdate). Positional layout (no count/index, per
// tx2-ccp-props-are-positional-20261122):
//
//	[u32 LE lv][aspect 15B: 5xu16 part ids + 5xu8 stars][physique 9B]
//	[6xu32 LE str con dex iq vit pow]
//
// aspect/physique are raw APPEARANCE_INFO/PHYSIQUE_INFO blobs (pad/truncate
// to 15B/9B). attrs order = STR CON DEX IQ VIT POW (config.AttrAddText).
func BuildAttrBlockPayload(lv uint32, aspect, physique []byte, attrs [6]uint32) []byte {
	out := make([]byte, 0, 4+15+9+24)
	out = append(out, le32(lv)...)
	a := make([]byte, 15)
	copy(a, aspect)
	out = append(out, a...)
	p := make([]byte, 9)
	copy(p, physique)
	out = append(out, p...)
	for i := 0; i < 6; i++ {
		out = append(out, le32(attrs[i])...)
	}
	return out
}