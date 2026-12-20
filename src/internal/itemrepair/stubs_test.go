package itemrepair

import (
	"os"
	"path/filepath"
	"testing"

	"tx2/internal/itemdata"
)

// fixture mirrors the real cdata kv fold shape of exports/item_attr.json
// (bwcks game-day1): 1001 长刀 mdur=200 rpr=165 pr=660; 4001 红花散 is a
// potion with no mdur (rpr=30) — exercises the me<=0 ORIG branches.
const fixture = `{"items":{
"1001":[{"key":"id","value":1001},{"key":"name","value":"长刀"},{"key":"mdur","value":200},{"key":"rpr","value":165},{"key":"pr","value":660}],
"4001":[{"key":"id","value":4001},{"key":"name","value":"红花散"},{"key":"rpr","value":30}]
}}`

func loadFixture(t *testing.T) {
	t.Helper()
	root := t.TempDir()
	if err := os.WriteFile(filepath.Join(root, "item_attr.json"), []byte(fixture), 0o644); err != nil {
		t.Fatal(err)
	}
	t.Setenv("TW2_ROOT", root)
	itemdata.Reload()
}

func TestMaxOfORIG(t *testing.T) {
	loadFixture(t)
	cases := []struct {
		id, cur, want int
	}{
		{1001, 150, 150}, // in-range → cur
		{1001, 200, 200}, // == max → max
		{1001, 300, 200}, // over → clamp to mdur
		{1001, 0, 200},   // ORIG: cur==0 → me
		{1001, -1, 0},    // ORIG: cur<0 → 0
		{4001, 10, 0},    // no mdur → me<=0 → 0
		{9999, 50, 0},    // unknown id → Get nil → 0
	}
	for _, c := range cases {
		if got := MaxOf(c.id, c.cur); got != c.want {
			t.Errorf("MaxOf(%d,%d)=%d want %d", c.id, c.cur, got, c.want)
		}
	}
}

func TestCalcRprORIG(t *testing.T) {
	loadFixture(t)
	cases := []struct {
		id, cur, want int
	}{
		{1001, 200, 165}, // full → rpr column exactly
		{1001, 100, 82},  // 100/200*165 = 82.5 → truncate 82
		{1001, 0, 0},     // 0/200*165 = 0
		{1001, 400, 330}, // ORIG has no clamp: 400/200*165
		{4001, 10, 30},   // ORIG: me<=0 → return scale (rpr)
		{9999, 50, 0},    // unknown id → me=0, scale=0
	}
	for _, c := range cases {
		if got := CalcRpr(c.id, c.cur); got != c.want {
			t.Errorf("CalcRpr(%d,%d)=%d want %d", c.id, c.cur, got, c.want)
		}
	}
}

func TestEndurePercentORIG(t *testing.T) {
	loadFixture(t)
	cases := []struct {
		id, cur, want int
	}{
		{1001, 200, 100}, // full
		{1001, 100, 50},  // half
		{1001, 1, 0},     // MaxOf=1 → 1*100/200 = 0 (int div)
		{1001, 0, 100},   // ORIG: cur==0 → MaxOf=me → 100
		{1001, 300, 100}, // clamp then 100
		{4001, 10, 0},    // me<=0 → 0
		{9999, 50, 0},    // unknown id → 0
	}
	for _, c := range cases {
		if got := EndurePercent(c.id, c.cur); got != c.want {
			t.Errorf("EndurePercent(%d,%d)=%d want %d", c.id, c.cur, got, c.want)
		}
	}
}

// EndureLabel/gemFactor keep their pre-port (cur,max) behavior.
func TestLegacyHelpersUnchanged(t *testing.T) {
	cases := []struct {
		cur, max int
		label    string
	}{
		{200, 200, "完好"},   // p=100 ≥ 80
		{160, 200, "完好"},   // p=80
		{100, 200, "有些損傷"}, // p=50
		{40, 200, "損傷严重"},  // p=20
		{20, 200, "搖搖欲墜"},  // p=10
		{0, 200, "報廃"},     // p=0
		{300, 200, "完好"},   // clamped p=100
		{0, 0, "報廃"},       // max<=0 guard
	}
	for _, c := range cases {
		if got := EndureLabel(c.cur, c.max); got != c.label {
			t.Errorf("EndureLabel(%d,%d)=%q want %q", c.cur, c.max, got, c.label)
		}
	}
	if got := gemFactor(100, 200); got != 2.0 { // loss=50 → 1+50/50
		t.Errorf("gemFactor(100,200)=%v want 2", got)
	}
	if got := gemFactor(0, 0); got != 1.0 {
		t.Errorf("gemFactor(0,0)=%v want 1", got)
	}
}

// schema accessors must be nil-safe (ORIG reads a nil proto as 0).
func TestItemSchemaNilSafe(t *testing.T) {
	var it *itemdata.Item
	if it.MaxEndure() != 0 || it.RprScale() != 0 {
		t.Fatal("nil Item accessors must return 0")
	}
}
