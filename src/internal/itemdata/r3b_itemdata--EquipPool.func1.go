package itemdata

type EquipItem struct {
	Lv int64 // ORIG: *(item + 0x50)
}

// EquipPoolMatch 對應 ORIG EquipPool.func1：
// (i & ^0xff) | (pool[i].Lv >= minLv)，i 行 unsigned 界線檢查。
func EquipPoolMatch(pool []*EquipItem, i int, minLv int64) uint64 {
	if i < 0 || i >= len(pool) {
		panic("index out of range")
	}
	var hit uint64
	if pool[i].Lv >= minLv {
		hit = 1
	}
	return uint64(i)&^uint64(0xff) | hit
}
