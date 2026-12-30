package looks

// Space names from the client spaceDict (tx2/exports/space_names.json,
// pk-3ed5c7c6: primary authority = unpacked/entities/44470ff7.bin cdata const,
// cross-checked in-game). Only rows with a non-null space_no are wired;
// jm_* sub-maps and unnamed rows stay out (no space number to key on).
var spaceNames = map[int]string{
	1:   "江南",
	2:   "中原",
	3:   "燕丘",
	4:   "巴蜀",
	5:   "雷泽",
	6:   "九黎",
	7:   "北疆草原",
	8:   "流沙国",
	9:   "桂林",
	10:  "雪原",
	11:  "西昆仑",
	12:  "瑶池",
	13:  "东鲲岛",
	14:  "黄泉幽境",
	16:  "云麓仙居",
	17:  "天牢",
	31:  "锁妖塔第一层",
	43:  "锁妖塔第十三层",
	90:  "荒岛",
	91:  "密室",
	100: "测试",
	200: "boss场景",
}

// SpaceNameByNo resolves the client spaceDict Chinese name for a space number.
func SpaceNameByNo(spaceNo int) (string, bool) {
	n, ok := spaceNames[spaceNo]
	return n, ok
}
