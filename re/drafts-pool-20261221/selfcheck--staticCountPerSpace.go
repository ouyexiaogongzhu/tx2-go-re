package server

import (
	"tx2/internal/boatdata"
	"tx2/internal/dakdata"
	"tx2/internal/guidenpc"
	"tx2/internal/npcdata"
	"tx2/internal/stonedata"
)

// staticCountPerSpace 對應 ORIG selfcheck.staticCountPerSpace；真彙總版在
// tx2/internal/selfcheck/helpers.go:132（npcdata/guidenpc 兩源）。
// 本 draft 另外加 dakdata/stonedata/boatdata 三源。TODO-orphan：
// 真簽名（各 data 包 stubs.go）回單值——npcdata.Spaces() map[uint32][]int、
// guidenpc.Spaces() []int、dakdata/stonedata.Spaces() []uint32、boatdata.Npcs() []Npc；
// boatdata.Npc 無 SpaceID 欄位，用 ServerCSN（server space no）對位。
func staticCountPerSpace() map[uint32]uint64 {
	counts := make(map[uint32]uint64)

	for spaceID, v := range npcdata.Spaces() { // map[uint32][]int
		counts[spaceID] += uint64(len(v))
	}
	for _, sp := range guidenpc.Spaces() { // []int
		counts[uint32(sp)]++
	}
	for _, sp := range dakdata.Spaces() { // []uint32
		counts[sp]++
	}
	for _, sp := range stonedata.Spaces() { // []uint32
		counts[sp]++
	}
	for _, b := range boatdata.Npcs() { // []Npc（Npc.ServerCSN）
		counts[b.ServerCSN]++
	}
	return counts
}
