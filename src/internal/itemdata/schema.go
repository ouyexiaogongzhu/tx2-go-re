// itemdata proto schema — ORIG tw2106serverc-v1.1 offsets consumed by itemrepair.
//
// Corpus evidence (extract/decompiled, tw2106serverc-v1.1):
//   - itemrepair--MaxOf.c / --CalcRpr.c / --EndurePercent.c / --CanRepair.c /
//     --ApplySimple.c and server--equipDurCurOf.c all read proto+0x70 as the
//     durability max (clamp / zero guard).
//   - The cdata item_attr column labeled 最大耐久度 is `mdur`
//     (bwcks game-day1 item_attr: 1001 长刀 mdur=200), so
//     proto+0x70 ⇔ Item.Mdur (schema decision, stub-batch-20261220 PARKED → resolved).
//   - proto+0x30 is the repair-scale multiplier in itemrepair--CalcRpr.c
//     (cur/me*scale) and the dur-state slot in server--equipDurStateOf.c.
//     The item_attr `rpr` column is the only per-item repair scalar
//     (1001 rpr=165, 1002 rpr=477, 1003 rpr=1100), so proto+0x30 ⇔ Item.Rpr —
//     offset→column mapping INFERRED (no name evidence pinned at the offset).
package itemdata

// MaxEndure returns the proto max durability (ORIG proto+0x70, mdur column).
// Nil-safe: ORIG reads a nil Get result as 0.
func (it *Item) MaxEndure() int {
	if it == nil {
		return 0
	}
	return it.Mdur
}

// RprScale returns the repair-scale column (ORIG proto+0x30; rpr column —
// inferred mapping). Nil-safe like MaxEndure.
func (it *Item) RprScale() int {
	if it == nil {
		return 0
	}
	return it.Rpr
}
