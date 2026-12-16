// leveldata handles the experience/level curve.
package leveldata

// decompile-verified: leveldata--Threshold.c / ApplyExp.c / Normalize.c / ToLocal.c
// read cumulative tables g_13f5380 (Threshold) and g_13f56c0 (per-level delta)
// out of tw2server.exe .data @ file off 0xff2f80 / 0xff32c0; level cap is 100 (0x64), not 99.

var thresholdTable = [...]int64{
	0, 0, 40, 160, 390, 830, 1561, 2655,
	4195, 6271, 8982, 12432, 17324, 23487, 31112, 40403,
	51583, 64890, 80582, 98938, 120256, 144858, 179245, 219549,
	266419, 320546, 382672, 453588, 534135, 625208, 727760, 842797,
	996259, 1172421, 1373375, 1601340, 1858660, 2147812, 2471408, 2832199,
	3233083, 3677103, 4254697, 4912884, 5658210, 6497551, 7438126, 8487500,
	9653597, 10944708, 12369498, 13937019, 15944046, 18225287, 20800725, 23691228,
	26918568, 30505434, 34475463, 38853247, 43664362, 48935385, 55606393, 63179807,
	71715175, 81274366, 91921618, 103723583, 116749366, 131070577, 146761368, 163898483,
	185377692, 209733864, 237139894, 267774705, 301823341, 339477074, 380933499, 426396640,
	476077046, 530191894, 594789750, 667929997, 750082446, 841731660, 943377172, 1055533707,
	1178731401, 1313516014, 1460449160, 1620108514, 1802348158, 2008336675, 2239276504, 2496404404,
	2780991909, 3094345788, 3437808501, 3812758661, 4220611491,}

var deltaTable = [...]int64{
	0, 40, 120, 230, 440, 731, 1094, 1540,
	2076, 2711, 3450, 4892, 6163, 7625, 9291, 11179,
	13307, 15692, 18356, 21318, 24602, 34387, 40304, 46869,
	54127, 62126, 70916, 80547, 91074, 102551, 115038, 153462,
	176161, 200955, 227965, 257320, 289152, 323596, 360792, 400884,
	444020, 577594, 658187, 745326, 839341, 940574, 1049374, 1166097,
	1291111, 1424791, 1567521, 2007027, 2281240, 2575438, 2890504, 3227339,
	3586867, 3970028, 4377784, 4811116, 5271023, 6671008, 7573415, 8535368,
	9559191, 10647252, 11801964, 13025784, 14321211, 15690791, 17137114, 21479209,
	24356172, 27406031, 30634811, 34048636, 37653733, 41456425, 45463141, 49680406,
	54114848, 64597855, 73140247, 82152449, 91649214, 101645512, 112156535, 123197693,
	134784614, 146933145, 159659355, 182239644, 205988516, 230939829, 257127900, 284587505,
	313353878, 343462713, 374950160, 407852830, 0,}


// Threshold returns cumulative EXP needed to reach level lv (lv >= 1).
func Threshold(lv int) int64 {
	if lv <= 1 {
		return 0
	}
	if lv > 100 {
		lv = 100
	}
	return thresholdTable[lv]
}

// ApplyExp adds gained exp to cur and returns (newExp, levelsGained),
// clamping at the level cap (binary cap = 100).
func ApplyExp(cur int64, gain int64, capLv int) (int64, int) {
	if capLv <= 0 {
		capLv = 100
	}
	cur += gain
	if cur < 0 {
		cur = 0
	}
	lv := 1
	for lv < capLv && thresholdTable[lv+1] <= cur {
		lv++
	}
	return cur, lv - 1
}

// Normalize maps a raw level into [1, cap].
func Normalize(lv, capLv int) int {
	if capLv <= 0 {
		capLv = 100
	}
	if lv < 1 {
		lv = 1
	}
	if lv > capLv {
		lv = capLv
	}
	return lv
}

// ToLocal converts a global cumulative exp into the exp local to the current
// level band. decompile-verified: ToLocal.c returns cur-Threshold(lv) clamped
// to >= 0, capped at deltaTable[lv]-1 when that delta is positive.
func ToLocal(cur int64, lv int) int64 {
	if lv >= 100 {
		return 0
	}
	base := Threshold(lv)
	rem := cur - base
	if rem < 0 {
		rem = 0
	}
	d := int64(0)
	if lv >= 1 {
		d = deltaTable[lv]
	}
	if d <= 0 || d > rem {
		return rem
	}
	return d - 1
}
