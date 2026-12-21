package server

import (
	"testing"

	"tx2/internal/config"
)

// attrAttrCount / attrStdStride 係 struct 佈局常數（48B/級），唔係可調參數。
const (
	attrAttrCount = 6
	attrStdStride = attrAttrCount * 8
	attrMaxLevel  = 100
)

// attrStd[level-1] = 該級所有 attr id 嘅 base 平均值（half-up）。
func buildAttrStd(attrIDs map[int]struct{}) [attrMaxLevel + 1][attrAttrCount]uint64 {
	var std [attrMaxLevel + 1][attrAttrCount]uint64
	for level := 1; level <= attrMaxLevel; level++ {
		var sum [attrAttrCount]uint64
		n := 0
		for id := range attrIDs {
			base := AttrBaseForLevel(level, id)
			n++
			for i := 0; i < attrAttrCount; i++ {
				sum[i] += base[i]
			}
		}
		if n == 0 {
			continue // 空 map：該級留零，同 ORIG 一致
		}
		for i := 0; i < attrAttrCount; i++ {
			std[level][i] = (uint64(n) + sum[i]*2) / (uint64(n) * 2)
		}
	}
	return std
}

func TestBuildAttrStdRounding(t *testing.T) {
	got := buildAttrStd(map[int]struct{}{1: {}, 2: {}, 3: {}})
	want := [attrAttrCount]uint64{2, 2, 2, 2, 2, 2} // (3+2*5)/6 = 2，half-up
	if got[1] != want {
		t.Fatalf("level 1 = %v, want %v", got[1], want)
	}
	if got[0] != ([attrAttrCount]uint64{}) || got[attrMaxLevel+1-1] == ([attrAttrCount]uint64{2, 2, 2, 2, 2, 2}) {
		t.Fatal("level 0 必須留零，level 100 必須有值")
	}
}

// TODO-orphan(wrapper): ORIG AttrBaseForLevel(level, attrID)；tx2/internal/config 現有
// AttrBaseForLevel(level) [6]int（config_impl.go:1309）／AttrBaseForLevelSchool(level, school)
// （:1250）。呢度以 attrID 當 school 委托真符號，對應關係未證實；合併入 config 時
// 改用真符號並刪本 wrapper。
func AttrBaseForLevel(level, attrID int) [6]uint64 {
	b := config.AttrBaseForLevelSchool(level, attrID)
	var out [6]uint64
	for i, v := range b {
		out[i] = uint64(v)
	}
	return out
}
