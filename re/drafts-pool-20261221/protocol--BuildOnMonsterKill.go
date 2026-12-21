package protocol

import "encoding/binary"

// ORIG globals g_172560a (uint8, 首尾兩參數共用) / g_1725b28 (uint64)。
// shortcut: 保留 package var；若第二個 protocol variant 要唔同值先升級做 config。
var (
	onMonsterKillKind byte
	onMonsterKillArg  uint64
)

// BuildOnMonsterKill 對應 ORIG tx2/internal/protocol.BuildOnMonsterKill。
// 棧增長迴圈 (morestack) 係 Go runtime boilerplate，唔移植。
func BuildOnMonsterKill(entityID, monsterID uint32, dataPtr, dataLen uint64) []byte {
	var buf [4]byte
	binary.LittleEndian.PutUint32(buf[:], monsterID)
	return BuildEntityClientMethodSub(onMonsterKillKind, entityID, onMonsterKillArg, buf[:], dataPtr, dataLen, onMonsterKillKind)
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
// BuildEntityClientMethodSub：draft 假設 7 參 (kind, entityID, arg, body, ptr, len, kind)；real
// protocol/core.go:87 為 8 參 (msgID, entityID, subID, body, a4, a5, a6) —— 序/型不符。
func BuildEntityClientMethodSub(kind byte, entityID uint32, arg uint64, body []byte, ptr, ln uint64, kind2 byte) []byte {
	return body
}
