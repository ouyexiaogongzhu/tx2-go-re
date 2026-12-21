package protocol

import (
	"fmt"
	"strings"
	"tw2/internal/config"
)

// tailSegFmt / tailHexFmt: ORIG 格式串常數（g_cdf323 len=16 / g_ce2b34 len=18），
// 字面無法還原，先用 EnvString 接住；改咗要同步 wire parser 先升级。
var (
	tailSegFmt = config.EnvString("TW2_TAIL_SEG_FMT", "[%d:%d] %s")
	tailHexFmt = config.EnvString("TW2_TAIL_HEX_FMT", "[%d:%d] %s")
)

func (r *LoginRequest) TailSegments() []string {
	if len(r.tail) == 0 { // ORIG: field_88 == 0 → return nil
		return nil
	}
	var out []string
	for i := 0; i < len(r.tail); {
		if r.tail[i] != 0 {
			j := i
			for j < len(r.tail) && r.tail[j] != 0 {
				j++
			}
			seg := r.tail[i:j] // ORIG: panicSliceAcap/panicSliceB bounds check
			s := string(seg)
			for _, b := range seg {
				if int(b)-0x20 > 0x5e { // 非 printable [0x20,0x7e]
					parts := make([]string, 0, len(seg))
					for _, hb := range seg {
						parts = append(parts, fmt.Sprintf("%02x", hb))
					}
					s = strings.Join(parts, " ")
					break
				}
			}
			out = append(out, fmt.Sprintf(tailSegFmt, r.tailOff+i, len(seg), s))
			i = j
			continue
		}
		i++
	}
	return out
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
// LoginRequest：merge 時刪除本 shim。real protocol/types.go:96 已有 LoginRequest（欄位 Tail []uint8 導出、無 tailOff）；
// 併入時方法內 r.tail → r.Tail，tailOff 要在 real struct 加欄位或由 caller 傳入。
type LoginRequest struct {
	tail    []byte
	tailOff int
}
