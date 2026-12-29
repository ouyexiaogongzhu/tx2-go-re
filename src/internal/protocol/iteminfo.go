package protocol

// iteminfo.go — item-info payload encoders. Recovered at 0x7f1xxx
// (EncodeItemInfoPayload / PackItemInfoValue share the tail: a
// length-prefixed name segment [u8 len][name bytes] appended after a
// fixed 0x19-byte header block, then extras).

import "encoding/binary"

// EncodeItemInfoPayload encodes the item-info payload: fixed header
// fields from the item record, then [u8 nameLen clamped 0xff][name],
// then the packed value blob. Recovered tail: makeslice(nameLen+1),
// [lenByte], memmove(name), append; total len = prior + nameLen + 1.
func EncodeItemInfoPayload(itemID uint32, star uint8, name string, value uint32, extras []byte) []byte {
	nb := []byte(name)
	if int64(len(nb)) > 0xff {
		nb = nb[:0xff]
	}
	body := make([]byte, 0, 0x1a+len(nb)+8+len(extras))
	body = append(body, le32(itemID)...)
	body = append(body, star)
	body = append(body, le32(value)...)
	body = append(body, byte(len(nb)))
	body = append(body, nb...)
	body = append(body, packedShort(extras)...)
	return body
}

// PackItemInfoValue packs the item value segment: same name-prefixed
// layout as EncodeItemInfoPayload (the binary shares the tail between
// the two; recovered at 0x7f1xxx).
func PackItemInfoValue(itemID uint32, star uint8, name string, value uint32) []byte {
	nb := []byte(name)
	if int64(len(nb)) > 0xff {
		nb = nb[:0xff]
	}
	body := make([]byte, 0, 9+len(nb))
	body = append(body, le32(itemID)...)
	body = append(body, star)
	body = append(body, le32(value)...)
	body = append(body, byte(len(nb)))
	body = append(body, nb...)
	return body
}

// InjectItemInfoExtras injects extra attribute rows into an existing
// item-info payload: [u8 extraCount clamped 0xff][extras][0x19-byte
// pad block][name segment]. Recovered at 0x7f1xxx: memmove at
// offset +0x19 of the name segment into the grown buffer.
func InjectItemInfoExtras(payload []byte, extras []byte, name string) []byte {
	eb := []byte(extras)
	if int64(len(eb)) > 0xff {
		eb = eb[:0xff]
	}
	nb := []byte(name)
	if int64(len(nb)) > 0xff {
		nb = nb[:0xff]
	}
	out := make([]byte, 0, len(payload)+len(eb)+0x1a+len(nb))
	out = append(out, payload...)
	out = append(out, byte(len(eb)))
	out = append(out, eb...)
	// 0x19-byte fixed block (attribute slot table) then name segment.
	out = append(out, make([]byte, 0x19)...)
	out = append(out, byte(len(nb)))
	out = append(out, nb...)
	return out
}

// BuildQuestsPropUpdate: [eid u32][u8 count][3x00 pad][count x u32 LE id]
// via BuildClientInterface(0xfffffff1). Field order corrected against
// golden-1222 wire frames idx 4685 (1 quest, 30B) / 4976 (0, 26B) / 46995
// (2, 34B): bodyLen = 8+4*count in all three and the eid prefixes the
// count - the decompile read (u8 count + per-quest u64, no eid) produced
// 12B bodies that matched length by luck only.
func BuildQuestsPropUpdate(entityID uint32, questIDs []uint64, a5, a6 uint64) []byte {
	body := make([]byte, 4, 8+len(questIDs)*4)
	binary.LittleEndian.PutUint32(body, entityID)
	body = append(body, byte(len(questIDs)), 0, 0, 0)
	for _, q := range questIDs {
		body = append(body, le32(uint32(q))...)
	}
	return BuildClientInterface(0xfffffff1, body, len(body), len(body), a5, a6)
}