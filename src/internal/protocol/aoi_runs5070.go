package protocol

// aoi_runs5070.go — fix/aoi-runs5070：0x50/0x70 eid 族 0x0a avatarUpdate 的
// runs 形（KV tagged props）生成器。歸因與 golden 對账見
// aoi_runs5070_test.go 頭註、docs/fix-log-20261225-aoi-runs5070.md。
//
// ORIG 對應（tw2106serverc v1.0.106 為 Go binary，extract/decompiled/）：
//   - 屍體（族 0x50，eid=0x500000+idx）＝protocol.BuildMonsterTaggedPropsFull
//   - 寵物（族 0x70，eid=counter+0x700000，startPet 生成）＝
//     protocol.BuildSummonedBeastTaggedProps
//
// 輸出為 ORIG 完整 tagged：tagged[0]=count、tagged[1]=0x01、tagged[2:]=KV。
// 組進 BuildChanAvatarUpdate 時：u20 = tagged[0]<<24 | [ang0 ang1 ang2]
// （ORIG 在 pos 後寫 3 個方向角 byte 再接 tagged）、runs 槽＝tagged[2:]、
// body[24] marker 由 chanRunMarker(eid) 給 0x01＝tagged[1]。

import (
	"tx2/internal/textenc"
)

// gbkCapped encodes s as GBK for the wire, truncating to 255 bytes: the ORIG
// pet builder caps the GBK slice at 0xff explicitly, the corpse builder
// truncates implicitly through its u8 length store.
func gbkCapped(s string) []byte {
	b, err := textenc.EncodeGBK(s)
	if err != nil {
		b = []byte(s) // best effort: raw UTF-8 bytes rather than dropping
	}
	if len(b) > 0xff {
		b = b[:0xff]
	}
	return b
}

// ChanAvRunMonsterTaggedFull encodes the corpse (eid family 0x50, u6=0x5a)
// KV tagged block — ORIG tx2/internal/protocol.BuildMonsterTaggedPropsFull
// (extract/decompiled/protocol--BuildMonsterTaggedPropsFull.c, 逐欄位核對).
//
// Wire:
//
//	<count> 01 <variant> 03 <u32 k03> [04 <u32 k04>] 13 <u16 k13> 14 <u16 k14>
//	15 01 16 <u32 k16> 17 <u32 k17> 18 <u8len> <GBK cname> 19 <u8len> <GBK title>
//	[1d <u32 k1d>] [1e <u32 k1e>]
//
// count = 9 + (k04!=0) + (k1d!=0) + (k1e!=0)；ORIG 以「值非零」當存在旗標，
// 故 k04/k1d/k1e 為 0 時該鍵整組省略。golden：蜜蜂/李木精/醉草人屍（variant
// 02/06/07，count=0x0a，title 空，無 1d/1e）。
func ChanAvRunMonsterTaggedFull(variant byte, k03, k04, k1d, k1e, k16, k17 uint32, k13, k14 uint16, cname, title string) []byte {
	nameB := gbkCapped(cname)
	titleB := gbkCapped(title)
	count := 9
	if k04 != 0 {
		count++
	}
	if k1d != 0 {
		count++
	}
	if k1e != 0 {
		count++
	}
	out := make([]byte, 0, 31+len(nameB)+len(titleB))
	out = append(out, byte(count), 0x01, variant, 0x03)
	out = append(out, le32(k03)...)
	if k04 != 0 {
		out = append(out, 0x04)
		out = append(out, le32(k04)...)
	}
	out = append(out, 0x13)
	out = append(out, le16(k13)...)
	out = append(out, 0x14)
	out = append(out, le16(k14)...)
	out = append(out, 0x15, 0x01, 0x16)
	out = append(out, le32(k16)...)
	out = append(out, 0x17)
	out = append(out, le32(k17)...)
	out = append(out, 0x18, byte(len(nameB)))
	out = append(out, nameB...)
	out = append(out, 0x19, byte(len(titleB)))
	out = append(out, titleB...)
	if k1d != 0 {
		out = append(out, 0x1d)
		out = append(out, le32(k1d)...)
	}
	if k1e != 0 {
		out = append(out, 0x1e)
		out = append(out, le32(k1e)...)
	}
	return out
}

// ChanAvRunSummonedBeastTagged encodes the summoned-beast / pet (eid family
// 0x70, u6=0x78) KV tagged block — ORIG
// tx2/internal/protocol.BuildSummonedBeastTaggedProps
// (extract/decompiled/protocol--BuildSummonedBeastTaggedProps.c).
//
// Wire（count 恆 0x0a；key17 恆零——ORIG 硬編碼寫 0）：
//
//	0a 01 <variant> 03 <u32 k03> 13 <u16 k13> 14 <u16 k14> 15 01 16 <u32 k16>
//	17 00000000 18 <u32 k18> 19 <u8len> <GBK pname> 1a <u8len> <GBK owner>
//
// k18 語意未定（golden 兩隻皆 2；ORIG 由呼叫端傳入 u32）。golden：小型邪影/
// 中型仙鹤（variant 0x46），1a 帶主人名「顶顶顶顶地方」。
func ChanAvRunSummonedBeastTagged(variant byte, k03, k16, k18 uint32, k13, k14 uint16, pname, owner string) []byte {
	nameB := gbkCapped(pname)
	ownerB := gbkCapped(owner)
	out := make([]byte, 0, 31+len(nameB)+len(ownerB))
	out = append(out, 0x0a, 0x01, variant, 0x03)
	out = append(out, le32(k03)...)
	out = append(out, 0x13)
	out = append(out, le16(k13)...)
	out = append(out, 0x14)
	out = append(out, le16(k14)...)
	out = append(out, 0x15, 0x01, 0x16)
	out = append(out, le32(k16)...)
	out = append(out, 0x17, 0x00, 0x00, 0x00, 0x00)
	out = append(out, 0x18)
	out = append(out, le32(k18)...)
	out = append(out, 0x19, byte(len(nameB)))
	out = append(out, nameB...)
	out = append(out, 0x1a, byte(len(ownerB)))
	out = append(out, ownerB...)
	return out
}
