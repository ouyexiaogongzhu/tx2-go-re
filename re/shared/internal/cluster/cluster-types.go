// Package cluster — 共享型別＋線材 helper（fix/shared-types 2026-12-21）。
//
// 來源：W2 REVIEW COLLISION D 組裁決（pk-0151854f；ORIG 頂層 pseudocode 為準）。
// 本檔係 branch 內新共享檔，唔掂 master/src；合併時整檔搬入 src/internal/cluster/。
//
// 命名統一表（cluster）：
//
//	TeamPeer          — 唯一定義＝本檔（兩稿都無定義，缺件補齊）
//	writeTeamPeer     — 唯一定義＝本檔；2-arg ORIG 原形 @0x4daa00
//	writeTeamSnapshot — 唯一定義＝本檔 @0x4dbc80
//
// 注意：master src/internal/cluster/impl.go:987 已有 writeTeamPeer(p TeamPeer) []byte
// （1-arg 返回 slice）——同名異形；合併時以本檔 ORIG 2-arg 為準，master 版收編改名。
package cluster

// TeamPeer — 欄位序由 writeTeamPeer @0x4daa00 逐項 append 序反推：
// u16be len(0xffff clamp)＋payload → u64be stamp → 10×u32be counters → 3×u64be ids。
// 欄位名屬推斷（偏移序有偽代碼依據）。
type TeamPeer struct {
	Payload  []byte
	Stamp    uint64
	Counters [10]uint32
	IDs      [3]uint64
}

func appendU16be(b *[]byte, v uint16) {
	*b = append(*b, byte(v>>8), byte(v))
}

func appendU32be(b *[]byte, v uint32) {
	*b = append(*b, byte(v>>24), byte(v>>16), byte(v>>8), byte(v))
}

func appendU64be(b *[]byte, v uint64) {
	*b = append(*b, byte(v>>56), byte(v>>48), byte(v>>40), byte(v>>32),
		byte(v>>24), byte(v>>16), byte(v>>8), byte(v))
}

// writeTeamPeer — ORIG @0x4daa00 原形 2-arg（buf *[]byte 指標＋peer struct 指標）。
// 線材序（偽代碼 append 序逐項對上）：u16be len（0xffff clamp）＋payload＋
// u64be stamp＋10×u32be＋3×u64be；rotate_left16/bswap 與偽代碼一致。
// COLLISION-D：5-arg 攤平稿 (buf,payload,stamp,counters,ids) 無標注，作廢。
func writeTeamPeer(b *[]byte, p *TeamPeer) {
	n := len(p.Payload)
	if n > 0xffff {
		n = 0xffff
	}
	appendU16be(b, uint16(n))
	*b = append(*b, p.Payload[:n]...)
	appendU64be(b, p.Stamp)
	for i := 0; i < 10; i++ {
		appendU32be(b, p.Counters[i])
	}
	for i := 0; i < 3; i++ {
		appendU64be(b, p.IDs[i])
	}
}

// writeTeamSnapshot — ORIG @0x4dbc80：
// u32be teamID → u16be len(0xffff clamp)＋name → u32be leaderID →
// u16be len(0xffff clamp)＋leaderAddr → u16be peerCount → 逐個 writeTeamPeer(b,&peers[i])
// （2-arg 呼叫形同 ORIG；review WARN 已驗 head 逐項）。
func writeTeamSnapshot(b *[]byte, teamID uint32, name []byte, leaderID uint32, leaderAddr []byte, peers []TeamPeer) {
	appendU32be(b, teamID)
	n := len(name)
	if n > 0xffff {
		n = 0xffff
	}
	appendU16be(b, uint16(n))
	*b = append(*b, name[:n]...)
	appendU32be(b, leaderID)
	m := len(leaderAddr)
	if m > 0xffff {
		m = 0xffff
	}
	appendU16be(b, uint16(m))
	*b = append(*b, leaderAddr[:m]...)
	// peerCount u16be：偽代碼 loop 前最後一個 u16 store（sub_462470 前後 inferred，
	// 呼叫形以 writeTeamSnapshot 稿 WARN 已驗形狀為準，有標注）。
	appendU16be(b, uint16(len(peers)))
	for i := range peers {
		writeTeamPeer(b, &peers[i])
	}
}
