package looks

import "testing"

// Authority fixtures from tx2/exports/space_names.json (pk-3ed5c7c6).
func TestSpaceNameByNo(t *testing.T) {
	cases := []struct {
		no   int
		want string
	}{
		{1, "江南"}, {3, "燕丘"}, {5, "雷泽"}, {13, "东鲲岛"},
		{90, "荒岛"}, {200, "boss场景"},
	}
	for _, c := range cases {
		got, ok := SpaceNameByNo(c.no)
		if !ok || got != c.want {
			t.Fatalf("SpaceNameByNo(%d)=%q,%v want %q", c.no, got, ok, c.want)
		}
	}
	if _, ok := SpaceNameByNo(99); ok {
		t.Fatal("SpaceNameByNo(99) should miss")
	}
}

// EntryDict spawn rows (tx2/exports/spawn_points.json; jn y per pk-0b00c79d).
func TestBirthplacesAuthorityCoords(t *testing.T) {
	cases := []struct {
		key string
		pos [3]float64
	}{
		{"jn", [3]float64{1409, 4.4, -257}},
		{"zy", [3]float64{849, -8, 266}},
		{"bs", [3]float64{273, 100, -1535}},
	}
	for _, c := range cases {
		bp, ok := BirthplaceByKey(c.key)
		if !ok {
			t.Fatalf("BirthplaceByKey(%q) missing", c.key)
		}
		if bp.Pos != c.pos {
			t.Fatalf("%s pos=%v want %v", c.key, bp.Pos, c.pos)
		}
	}
	// spaceDict key fix: 燕丘=zb(3), 雷泽=zz(5) — old z/zb mapping must be gone.
	if bp, ok := BirthplaceByKey("zb"); !ok || bp.Name != "燕丘" {
		t.Fatalf("zb=%q,%v want 燕丘", bp.Name, ok)
	}
	if bp, ok := BirthplaceByKey("zz"); !ok || bp.Name != "雷泽" {
		t.Fatalf("zz=%q,%v want 雷泽", bp.Name, ok)
	}
}
