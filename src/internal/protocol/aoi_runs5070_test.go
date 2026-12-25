package protocol

// aoi_runs5070_test.go — fix/aoi-runs5070：0x50/0x70 eid 族 0x0a runs 形
//（KV tagged props）golden 回歸。5 幀（3 屍體 0x50＋2 寵物 0x70）重現
// capture/golden-session-1222 ORIG wire bytes EXACTLY（state-independent）。
//
// 生成實體歸因（ORIG tw2106serverc v1.0.106 為 Go binary；extract/decompiled/）：
//   - 族 0x50＝屍體 corpse，eid=0x500000+idx：onBaseAppPacketLocked 以
//     eid-0x500000<0x100000 分派 monsterGet→onCorpseGetItem/onCorpseUse/
//     onCorpseCancelUse（golden 名：蜜蜂/李木精/醉草人＝可採集屍體）。
//   - 族 0x70＝寵物 pet（召喚獸）：startPet eid=遞增 counter+0x700000
//     （0xffff 回繞→首隻 0x700001）；petCreditEID 同族判定後 petRecordByEID。
//
// runs 生成器（反編譯逐欄位核對＋golden 對账），輸出＝ORIG 完整 tagged：
//   - 屍體＝ORIG protocol.BuildMonsterTaggedPropsFull：
//     <count=9+[k04!=0]+[k1d!=0]+[k1e!=0]> 01 <variant> 03 <u32 k03>
//     [04 <u32 k04>] 13 <u16 k13> 14 <u16 k14> 15 01 16 <u32 k16> 17 <u32 k17>
//     18 <u8len> <GBK名> 19 <u8len> <GBK稱號> [1d <u32 k1d>] [1e <u32 k1e>]
//   - 寵物＝ORIG protocol.BuildSummonedBeastTaggedProps：
//     0a 01 <variant> 03 <u32 k03> 13 <u16 k13> 14 <u16 k14> 15 01 16 <u32 k16>
//     17 00000000（恆零） 18 <u32 k18> 19 <u8len> <GBK名> 1a <u8len> <GBK主人>
//
// 組裝契約（ORIG BuildCreateEntity）：body[20..23]（Go 的 u20 u32）
// ＝[ang0 ang1 ang2 tagged[0]]、body[24]＝tagged[1]=0x01（chanRunMarker 依族
// 給 0x01）、runs 槽（body[25:]）＝tagged[2:]。屍體 count=0x0a（9+k04）、
// 寵物恆 0x0a → u20 低 byte（實為最高 byte<<24）帶 count。

import (
	"encoding/hex"
	"math"
	"testing"
)

func runsHex(t *testing.T, s string) []byte {
	t.Helper()
	b, err := hex.DecodeString(s)
	if err != nil {
		t.Fatalf("bad hex: %v", err)
	}
	return b
}

func assertRuns5070(t *testing.T, got, want []byte) {
	t.Helper()
	if len(got) != len(want) {
		t.Fatalf("len got=%d want=%d\n got  %x\n want %x", len(got), len(want), got, want)
	}
	for i := range want {
		if got[i] != want[i] {
			t.Fatalf("byte %d: got %02x want %02x\n got  %x\n want %x", i, got[i], want[i], got, want)
		}
	}
}

// TestChanAvRunMonsterTaggedFullGolden — 屍體（族 0x50）tagged，3 種 golden 屍體。
func TestChanAvRunMonsterTaggedFullGolden(t *testing.T) {
	cases := []struct {
		name                         string
		variant                      byte
		k03, k04, k1d, k1e, k16, k17 uint32
		k13, k14                     uint16
		cname, title                 string
		want                         string
	}{
		{
			// t=549.544 eid=0x00500cbf（蜜蜂屍）u6=0x5a u20=0x0a230000。
			name: "bee", variant: 0x02,
			k03: 140, k04: 120, k16: 140, k17: 120, k13: 10021, k14: 3178,
			cname: "蜜蜂", title: "",
			want: "0a0102038c0000000478000000132527146a0c1501168c00000017780000001804c3dbb7e41900",
		},
		{
			// t=663.044 eid=0x00500cc3（李木精屍）u20=0x0a580000。
			name: "plum", variant: 0x06,
			k03: 420, k04: 160, k16: 420, k17: 160, k13: 10003, k14: 3040,
			cname: "李木精", title: "",
			want: "0a010603a401000004a000000013132714e00b150116a401000017a00000001806c0eec4bebeab1900",
		},
		{
			// t=851.054 eid=0x00500cc4（醉草人屍）u20=0x0ab20000。
			name: "grass", variant: 0x07,
			k03: 490, k04: 170, k16: 490, k17: 170, k13: 10201, k14: 3002,
			cname: "醉草人", title: "",
			want: "0a010703ea01000004aa00000013d92714ba0b150116ea01000017aa0000001806d7edb2ddc8cb1900",
		},
	}
	for _, c := range cases {
		got := ChanAvRunMonsterTaggedFull(c.variant, c.k03, c.k04, c.k1d, c.k1e, c.k16, c.k17, c.k13, c.k14, c.cname, c.title)
		assertRuns5070(t, got, runsHex(t, c.want))
	}
}

// TestChanAvRunSummonedBeastTaggedGolden — 寵物（族 0x70）tagged，2 隻 golden 召喚獸。
func TestChanAvRunSummonedBeastTaggedGolden(t *testing.T) {
	cases := []struct {
		name          string
		variant       byte
		k03, k16, k18 uint32
		k13, k14      uint16
		pname, owner  string
		want          string
	}{
		{
			// t=1018.085 eid=0x00700001（小型邪影）u6=0x78 u20=0x0a000000。
			name: "shadow", variant: 0x46,
			k03: 3200, k16: 3200, k18: 2, k13: 2321, k14: 2321,
			pname: "小型邪影", owner: "顶顶顶顶地方",
			want: "0a014603800c0000131109141109150116800c0000170000000018020000001908d0a1d0cdd0b0d3b01a0cb6a5b6a5b6a5b6a5b5d8b7bd",
		},
		{
			// t=1208.676 eid=0x00700002（中型仙鶴）u20=0x0a000000。
			name: "crane", variant: 0x46,
			k03: 3200, k16: 3200, k18: 2, k13: 2302, k14: 2302,
			pname: "中型仙鹤", owner: "顶顶顶顶地方",
			want: "0a014603800c000013fe0814fe08150116800c0000170000000018020000001908d6d0d0cdcfc9bad71a0cb6a5b6a5b6a5b6a5b5d8b7bd",
		},
	}
	for _, c := range cases {
		got := ChanAvRunSummonedBeastTagged(c.variant, c.k03, c.k16, c.k18, c.k13, c.k14, c.pname, c.owner)
		assertRuns5070(t, got, runsHex(t, c.want))
	}
}

// TestChanAvatarUpdateRuns5070FullFrameGolden — 組裝全幀重現 ORIG wire bytes
//（tagged[0] 進 u20 最高 byte、marker=tagged[1]、runs=tagged[2:] 的完整契約）。
func TestChanAvatarUpdateRuns5070FullFrameGolden(t *testing.T) {
	const key = 0x8a3d85ba
	cases := []struct {
		name  string
		eid   uint32
		u6    uint16
		pos   [3]float32
		ang   uint32 // body[20..22] 三個方向角 byte（低位 24 bit）
		tagged []byte
		seq   uint32
		echo  [4]byte
		want  string
	}{
		{
			name: "corpse-bee", eid: 0x00500cbf, u6: 0x5a,
			pos: [3]float32{math.Float32frombits(0x44976155), math.Float32frombits(0x4197566B), math.Float32frombits(0xC39918DB)},
			ang: 0x230000,
			tagged: ChanAvRunMonsterTaggedFull(0x02, 140, 120, 0, 0, 140, 120, 10021, 3178, "蜜蜂", ""),
			seq: 4775, echo: [4]byte{0x3d, 0x0b, 0x00, 0x00},
			want: "9c01ba853d8a0a003cbf0c50005a00556197446b569741db1899c30000230a0102038c0000000478000000132527146a0c1501168c00000017780000001804c3dbb7e41900a71200003d0b000001",
		},
		{
			name: "corpse-plum", eid: 0x00500cc3, u6: 0x5a,
			pos: [3]float32{math.Float32frombits(0x44432551), math.Float32frombits(0x41939AF4), math.Float32frombits(0xC2EA1AC7)},
			ang: 0x580000,
			tagged: ChanAvRunMonsterTaggedFull(0x06, 420, 160, 0, 0, 420, 160, 10003, 3040, "李木精", ""),
			seq: 7685, echo: [4]byte{0x1e, 0x12, 0x00, 0x00},
			want: "9c01ba853d8a0a003ec30c50005a0051254344f49a9341c71aeac20000580a010603a401000004a000000013132714e00b150116a401000017a00000001806c0eec4bebeab1900051e00001e12000001",
		},
		{
			name: "corpse-grass", eid: 0x00500cc4, u6: 0x5a,
			pos: [3]float32{math.Float32frombits(0x446DE85C), math.Float32frombits(0x41CDA7BB), math.Float32frombits(0xC436CB92)},
			ang: 0xb20000,
			tagged: ChanAvRunMonsterTaggedFull(0x07, 490, 170, 0, 0, 490, 170, 10201, 3002, "醉草人", ""),
			seq: 10470, echo: [4]byte{0x9b, 0x1c, 0x00, 0x00},
			want: "9c01ba853d8a0a003ec40c50005a005ce86d44bba7cd4192cb36c40000b20a010703ea01000004aa00000013d92714ba0b150116ea01000017aa0000001806d7edb2ddc8cb1900e62800009b1c000001",
		},
		{
			name: "pet-shadow", eid: 0x00700001, u6: 0x78,
			pos: [3]float32{math.Float32frombits(0x4430DD9E), math.Float32frombits(0x430AF1D9), math.Float32frombits(0x45119C8A)},
			ang: 0,
			tagged: ChanAvRunSummonedBeastTagged(0x46, 3200, 3200, 2, 2321, 2321, "小型邪影", "顶顶顶顶地方"),
			seq: 14602, echo: [4]byte{0xaa, 0x26, 0x00, 0x00},
			want: "9c01ba853d8a0a004c0100700078009edd3044d9f10a438a9c11450000000a014603800c0000131109141109150116800c0000170000000018020000001908d0a1d0cdd0b0d3b01a0cb6a5b6a5b6a5b6a5b5d8b7bd0a390000aa26000001",
		},
		{
			name: "pet-crane", eid: 0x00700002, u6: 0x78,
			pos: [3]float32{math.Float32frombits(0x44348504), math.Float32frombits(0x43080000), math.Float32frombits(0x45107E1C)},
			ang: 0,
			tagged: ChanAvRunSummonedBeastTagged(0x46, 3200, 3200, 2, 2302, 2302, "中型仙鹤", "顶顶顶顶地方"),
			seq: 18465, echo: [4]byte{0x4c, 0x32, 0x00, 0x00},
			want: "9c01ba853d8a0a004c02007000780004853444000008431c7e10450000000a014603800c000013fe0814fe08150116800c0000170000000018020000001908d6d0d0cdcfc9bad71a0cb6a5b6a5b6a5b6a5b5d8b7bd214800004c32000001",
		},
	}
	for _, c := range cases {
		u20 := uint32(c.tagged[0])<<24 | c.ang // body[20..23] = [ang0 ang1 ang2 count]
		got := BuildChanAvatarUpdate(key, c.eid, c.u6, c.pos, u20, c.tagged[2:], c.seq, c.echo)
		assertRuns5070(t, got, runsHex(t, c.want))
	}
}

// TestChanAvRunMonsterTaggedFullOptionalKeys — ORIG 反編譯的選項鍵語意：
// k04==0 → 略過該鍵且 count 回落 9；非零 k1d/k1e → 尾綴 u32 鍵且 count 遞增；
// 非空稱號 → 19 帶長度前綴字串。（golden 20 幀僅覆蓋 k04!=0／稱號空／無 1d1e
// 的組合；本測試按 protocol--BuildMonsterTaggedPropsFull.c 的分支結構固定行為。）
func TestChanAvRunMonsterTaggedFullOptionalKeys(t *testing.T) {
	// 無 k04：count=9、無 04 鍵。
	got := ChanAvRunMonsterTaggedFull(0x02, 140, 0, 0, 0, 140, 120, 10021, 3178, "蜜蜂", "")
	want := "090102038c000000132527146a0c1501168c00000017780000001804c3dbb7e41900"
	assertRuns5070(t, got, runsHex(t, want))

	// 非空稱號：19 帶 GBK 長度前綴。
	got = ChanAvRunMonsterTaggedFull(0x02, 140, 120, 0, 0, 140, 120, 10021, 3178, "蜜蜂", "abc")
	want = "0a0102038c0000000478000000132527146a0c1501168c00000017780000001804c3dbb7e41903616263"
	assertRuns5070(t, got, runsHex(t, want))

	// k1d/k1e 選項鍵（ORIG 尾綴 u32；0＝略過）：count=12=0x0c。
	got = ChanAvRunMonsterTaggedFull(0x02, 140, 120, 5, 6, 140, 120, 10021, 3178, "蜜蜂", "")
	want = "0c0102038c0000000478000000132527146a0c1501168c00000017780000001804c3dbb7e419001d050000001e06000000"
	assertRuns5070(t, got, runsHex(t, want))
}
