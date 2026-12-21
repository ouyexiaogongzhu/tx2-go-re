package protocol

import (
	"fmt"
	"strings"

	"tx2/internal/config"
)

// W14：ORIG protocol.(*LoginRequest).TailSegments（真缺漏，coverage-miss.tsv）。
// builders.go 舊 stub（raw copy，[]byte）由本檔真身取代（簽名改 []string，全樓無 caller）。
// tailSegFmt / tailHexFmt：ORIG 格式串常數（g_cdf323 len=16 / g_ce2b34 len=18），
// 字面無法還原，先用 EnvString 接住；tailHexFmt 對應 hex 段格式，對映未還原，先保留常數。
var (
	tailSegFmt = config.EnvString("TW2_TAIL_SEG_FMT", "[%d:%d] %s")
	tailHexFmt = config.EnvString("TW2_TAIL_HEX_FMT", "[%d:%d] %s")
)

// TailSegments 對應 ORIG：tail 逐 0 分段；非 printable [0x20,0x7e] 段轉 hex 串。
// r.tail → real LoginRequest.Tail；tailOff 加咗入 real struct（ORIG field_88）。
func (r *LoginRequest) TailSegments() []string {
	if len(r.Tail) == 0 { // ORIG: field_88 == 0 → return nil
		return nil
	}
	var out []string
	for i := 0; i < len(r.Tail); {
		if r.Tail[i] != 0 {
			j := i
			for j < len(r.Tail) && r.Tail[j] != 0 {
				j++
			}
			seg := r.Tail[i:j] // ORIG: panicSliceAcap/panicSliceB bounds check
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
