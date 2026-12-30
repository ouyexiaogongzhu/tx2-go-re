package questdata

import (
	"slices"
	"testing"
)

// A104: behavior locks against the ORIG tw2server.exe embedded questdata
// blobs (VA 0x19668d0 henshin / 0x19668b0 fixed / 0x1966930 spawn /
// 0x19668f0 items) now staged under data/quest_*.json.
func a104Load(t *testing.T) {
	t.Helper()
	t.Setenv("TW2_ROOT", "../../..")
	Reload()
}

func TestA104HenshinBlob(t *testing.T) {
	a104Load(t)
	h, ok := HenshinOf(1541)
	if !ok || h.Henshin != 40 || h.TimeLimit != 180 {
		t.Fatalf("HenshinOf(1541) = %+v ok=%v, want h=40 tl=180", h, ok)
	}
	if got := HenshinQuestName(1080); got != "浣溪沙" {
		t.Fatalf("HenshinQuestName(1080) = %q, want 浣溪沙", got)
	}
	if got := HenshinTimeLimitOf(1542); got != 480 {
		t.Fatalf("HenshinTimeLimitOf(1542) = %d, want 480", got)
	}
	if id, ok := HenshinFromList([]int{9999, 1314}); !ok || id != 1314 {
		t.Fatalf("HenshinFromList([9999,1314]) = %d,%v, want 1314,true", id, ok)
	}
	if _, ok := HenshinOf(9999); ok {
		t.Fatal("HenshinOf(9999) ok, want false")
	}
	if got := len(HenshinAll()); got != 17 {
		t.Fatalf("len(HenshinAll()) = %d, want 17", got)
	}
}

func TestA104SpawnAndFixedDisjoint(t *testing.T) {
	a104Load(t)
	if got := SpawnMonsters(88); !slices.Equal(got, []int{3539}) {
		t.Fatalf("SpawnMonsters(88) = %v, want [3539]", got)
	}
	if got := SpawnMonsters(410); !slices.Equal(got, []int{3844, 3816}) {
		t.Fatalf("SpawnMonsters(410) = %v, want [3844 3816]", got)
	}
	if got := FixedSpawns(88); len(got) != 0 {
		t.Fatalf("FixedSpawns(88) = %v, want empty (spawn/fixed blobs disjoint)", got)
	}
	rows := FixedSpawns(1641)
	if len(rows) != 1 || rows[0].Monster != 10354 || rows[0].Space != 3 ||
		rows[0].LifeSec != 1800 || rows[0].Y != 70 {
		t.Fatalf("FixedSpawns(1641) = %+v, want 1 row monster=10354 space=3 life=1800 y=70", rows)
	}
	if got := SpawnMonsters(1641); len(got) != 0 {
		t.Fatalf("SpawnMonsters(1641) = %v, want empty", got)
	}
}

func TestA104ItemSlots(t *testing.T) {
	a104Load(t)
	// q6: blob has need+bonus only — the old staged file mislabeled the
	// bonus reward as a quest gain.
	if got := BonusItems(6); !slices.Equal(got, []ItemPair{{ID: 4881, Count: 5}}) {
		t.Fatalf("BonusItems(6) = %v, want [{4881 5}]", got)
	}
	if got := GainItems(6); len(got) != 0 {
		t.Fatalf("GainItems(6) = %v, want empty", got)
	}
	if got := GainItems(2); !slices.Equal(got, []ItemPair{{ID: 9001, Count: 1}}) {
		t.Fatalf("GainItems(2) = %v, want [{9001 1}]", got)
	}
	// q67 need rows were entirely missing from the old staged file.
	if got := NeedItems(67); !slices.Equal(got, []ItemPair{{ID: 9302, Count: 1}, {ID: 9025, Count: 1}}) {
		t.Fatalf("NeedItems(67) = %v, want [{9302 1} {9025 1}]", got)
	}
	// slot 3 "monsters" kill targets.
	if got := NeedMonsters(343); !slices.Equal(got, []int{3620, 3621, 3622, 3623}) {
		t.Fatalf("NeedMonsters(343) = %v, want [3620 3621 3622 3623]", got)
	}
	if got := NeedMonsters(322); !slices.Equal(got, []int{3868, 3971}) {
		t.Fatalf("NeedMonsters(322) = %v, want [3868 3971]", got)
	}
}

func TestA104RewardPairsGainPlusBonus(t *testing.T) {
	a104Load(t)
	// q32: gain [{9013 1}] + bonus [{4001 3}]; ORIG never returns negated
	// need rows in RewardPairs.
	want := []ItemPair{{ID: 9013, Count: 1}, {ID: 4001, Count: 3}}
	if got := RewardPairs(32); !slices.Equal(got, want) {
		t.Fatalf("RewardPairs(32) = %v, want %v", got, want)
	}
	if got := RewardPairs(6); !slices.Equal(got, []ItemPair{{ID: 4881, Count: 5}}) {
		t.Fatalf("RewardPairs(6) = %v, want [{4881 5}]", got)
	}
}

func TestA104AllIDsItemsPlusNames(t *testing.T) {
	a104Load(t)
	ids := AllIDs()
	if len(ids) < 1200 {
		t.Fatalf("len(AllIDs()) = %d, want >= 1200 (items blob has 1202)", len(ids))
	}
	if !slices.IsSorted(ids) {
		t.Fatal("AllIDs not sorted")
	}
	for _, want := range []int{1, 6, 50, 57, 127} { // 50/57/127 only in the blob, absent from the old file
		if !slices.Contains(ids, want) {
			t.Fatalf("AllIDs missing quest %d", want)
		}
	}
}

func TestA104ReloadIdempotent(t *testing.T) {
	a104Load(t)
	n := len(AllIDs())
	a104Load(t)
	if got := len(AllIDs()); got != n {
		t.Fatalf("Reload duplicated tables: %d -> %d", n, got)
	}
}
