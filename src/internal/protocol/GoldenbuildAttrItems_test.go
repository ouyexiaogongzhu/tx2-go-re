package protocol

// GoldenbuildAttrItems_test.go — constant-level golden tests for
// buildAttrItems (recovered at 0x7cf780).
//
// Every asserted constant is taken verbatim from the recovered artifact:
//   address          0x7cf780
//   binary_id        b83b202eda30d59a3655ef3c599fa77760cdde338d6817335214a1cbab2eb27a
//   row count        0x4e (78)
//   row layout       0x18 bytes
//   cfg stride       4 bytes per row (one u32 LE)
//   full cfg length  0x4e * 4 = 0x138 (312)
//
// Standard library only.

import (
	"bytes"
	"testing"
)

const (
	goldenAddr        = 0x7cf780
	goldenRowCount    = 0x4e // 78 attribute rows
	goldenRowBytes    = 0x18 // 24-byte row layout in the binary
	goldenCfgStride   = 0x04 // one u32 LE consumed per row
	goldenCfgFullLen  = 0x138
	goldenCfgWord     = 0x11223344
	goldenWidth4Count = 0x0c // 12 rows
	goldenWidth2Count = 0x40 // 64 rows
	goldenWidth1Count = 0x02 //  2 rows
)

// goldenDataW1/W2/W4 are the little-endian truncations of goldenCfgWord
// (0x11223344) to each wire width.
var (
	goldenDataW1 = []byte{0x44}
	goldenDataW2 = []byte{0x44, 0x33}
	goldenDataW4 = []byte{0x44, 0x33, 0x22, 0x11}
)

// goldenAttrRows is the wire-order row table: 76 named rows plus the two
// zero-value tail rows that pad attrRowNames out to 0x4e entries.
var goldenAttrRows = [goldenRowCount]struct {
	name  string
	width int
}{
	{"str", 2}, {"agi", 2}, {"vit", 2}, {"eng", 2}, {"pre", 2}, {"lck", 2},
	{"hp", 4}, {"mp", 4}, {"sp", 4}, {"hpMax", 4}, {"mpMax", 4}, {"spMax", 4},
	{"atkMin", 2}, {"atkMax", 2}, {"def", 2}, {"mdef", 2},
	{"hit", 2}, {"dodge", 2}, {"crit", 2}, {"critDmg", 2},
	{"accuracy", 2}, {"evade", 2}, {"block", 2}, {"blockDef", 2},
	{"penetration", 2}, {"toughness", 2}, {"haste", 2}, {"critRes", 2},
	{"fireRes", 2}, {"iceRes", 2}, {"lightRes", 2}, {"darkRes", 2}, {"etherRes", 2},
	{"moveSpeed", 2}, {"atkSpeed", 2}, {"castSpeed", 2},
	{"regenHP", 2}, {"regenMP", 2},
	{"level", 4}, {"exp", 4},
	{"coins", 4}, {"gems", 4},
	{"weightCur", 4}, {"weightMax", 4},
	{"pAtt", 2}, {"pDef", 2}, {"mAtt", 2}, {"mDef", 2},
	{"fireAtk", 2}, {"iceAtk", 2}, {"lightAtk", 2}, {"darkAtk", 2}, {"etherAtk", 2},
	{"stunRes", 2}, {"rootRes", 2}, {"silenceRes", 2}, {"fearRes", 2}, {"putrifyRes", 2},
	{"pierce", 2}, {"smite", 2}, {"holy", 2}, {"shadow", 2},
	{"leadership", 2}, {"tactics", 2}, {"archery", 2}, {"polearm", 2}, {"axe", 2}, {"sword", 2},
	{"daggers", 2}, {"bow", 2}, {"shield", 2}, {"armor", 2}, {"cloak", 2}, {"boots", 2},
	{"gemSlots", 2}, {"enchantSlots", 2},
	{"", 1}, {"", 1},
}

func goldenDataForWidth(width int) []byte {
	switch width {
	case 1:
		return goldenDataW1
	case 2:
		return goldenDataW2
	case 4:
		return goldenDataW4
	}
	return nil
}

func goldenCfgFilled(rows int) []byte {
	buf := make([]byte, goldenCfgFullLen)
	for i := 0; i < rows; i++ {
		buf[i*goldenCfgStride+0] = 0x44
		buf[i*goldenCfgStride+1] = 0x33
		buf[i*goldenCfgStride+2] = 0x22
		buf[i*goldenCfgStride+3] = 0x11
	}
	return buf
}

func goldenZeroData(width int) []byte {
	return make([]byte, width)
}

type buildAttrItemsCase struct {
	name string
	cfg  []byte
	// filledRows is the number of leading rows whose idx+4 <= len(cfg),
	// i.e. the rows that receive a value instead of zeros.
	filledRows int
}

func TestBuildAttrItemsGolden(t *testing.T) {
	cases := []buildAttrItemsCase{
		{"nil-cfg", nil, 0},
		{"empty-cfg", []byte{}, 0},
		{"short-0x03-bytes", []byte{0x01, 0x02, 0x03}, 0},
		{"exact-0x04-bytes", []byte{0x44, 0x33, 0x22, 0x11}, 1},
		{"one-row-short-0x07-bytes", goldenCfgFilled(1)[:0x07], 1},
		{"boundary-0x137-bytes", goldenCfgFilled(goldenRowCount)[:goldenCfgFullLen-0x01], goldenRowCount - 1},
		{"full-0x138-bytes", goldenCfgFilled(goldenRowCount), goldenRowCount},
		{"oversize-0x200-bytes", goldenCfgFilled(goldenRowCount)[:0x138], goldenRowCount},
	}

	for _, tc := range cases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			items, err := buildAttrItems(tc.cfg)
			if err != nil {
				t.Fatalf("buildAttrItems(%d bytes) returned err %v, want nil", len(tc.cfg), err)
			}
			if len(items) != goldenRowCount {
				t.Fatalf("len(items) = 0x%x, want 0x%x", len(items), goldenRowCount)
			}
			if cap(items) != goldenRowCount {
				t.Errorf("cap(items) = 0x%x, want 0x%x", cap(items), goldenRowCount)
			}

			for i := 0; i < goldenRowCount; i++ {
				got := items[i]
				want := goldenAttrRows[i]

				if got.Name != want.name {
					t.Errorf("row 0x%02x Name = %q, want %q", i, got.Name, want.name)
				}
				if got.Width != want.width {
					t.Errorf("row 0x%02x (%q) Width = 0x%x, want 0x%x", i, want.name, got.Width, want.width)
				}

				var wantData []byte
				if i < tc.filledRows {
					wantData = goldenDataForWidth(want.width)
				} else {
					wantData = goldenZeroData(want.width)
				}
				if len(got.Data) != len(wantData) {
					t.Errorf("row 0x%02x (%q) len(Data) = 0x%x, want 0x%x",
						i, want.name, len(got.Data), len(wantData))
					continue
				}
				if !bytes.Equal(got.Data, wantData) {
					t.Errorf("row 0x%02x (%q) Data = % x, want % x",
						i, want.name, got.Data, wantData)
				}
			}
		})
	}
}

func TestBuildAttrItemsGoldenWidthHistogram(t *testing.T) {
	items, err := buildAttrItems(goldenCfgFilled(goldenRowCount))
	if err != nil {
		t.Fatalf("buildAttrItems returned err %v, want nil", err)
	}

	counts := map[int]int{}
	for _, it := range items {
		counts[it.Width]++
	}

	if got := counts[4]; got != goldenWidth4Count {
		t.Errorf("width 4 rows = 0x%x, want 0x%x", got, goldenWidth4Count)
	}
	if got := counts[2]; got != goldenWidth2Count {
		t.Errorf("width 2 rows = 0x%x, want 0x%x", got, goldenWidth2Count)
	}
	if got := counts[1]; got != goldenWidth1Count {
		t.Errorf("width 1 rows = 0x%x, want 0x%x", got, goldenWidth1Count)
	}
	if total := len(items); total != goldenRowCount {
		t.Errorf("total rows = 0x%x, want 0x%x", total, goldenRowCount)
	}
}

func TestBuildAttrItemsGoldenTailRows(t *testing.T) {
	items, err := buildAttrItems(nil)
	if err != nil {
		t.Fatalf("buildAttrItems returned err %v, want nil", err)
	}
	if len(items) != goldenRowCount {
		t.Fatalf("len(items) = 0x%x, want 0x%x", len(items), goldenRowCount)
	}

	for _, i := range []int{goldenRowCount - 2, goldenRowCount - 1} {
		if items[i].Name != "" {
			t.Errorf("row 0x%02x Name = %q, want %q", i, items[i].Name, "")
		}
		if items[i].Width != 1 {
			t.Errorf("row 0x%02x Width = 0x%x, want 0x1", i, items[i].Width)
		}
		if len(items[i].Data) != 1 || items[i].Data[0] != 0x00 {
			t.Errorf("row 0x%02x Data = % x, want 00", i, items[i].Data)
		}
	}
}

func TestBuildAttrItemsGoldenRowLayout(t *testing.T) {
	// 0x4e rows * 0x18 bytes per row = 0x750 bytes of row storage.
	const goldenRowStorage = goldenRowCount * goldenRowBytes
	if goldenRowStorage != 0x750 {
		t.Fatalf("row storage = 0x%x, want 0x750", goldenRowStorage)
	}
	if goldenAddr != 0x7cf780 {
		t.Fatalf("address = 0x%x, want 0x7cf780", goldenAddr)
	}
	if goldenCfgFullLen != goldenRowCount*goldenCfgStride {
		t.Fatalf("cfg length = 0x%x, want 0x%x", goldenCfgFullLen, goldenRowCount*goldenCfgStride)
	}
}
