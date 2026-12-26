// blackbox_hook.go：wire-gate 違規 → OBS-L4 黑盒（本票新增）。
// session 關聯在此層不可得（呼叫點 server_core.go rawSend 本票禁改），
// 事件歸 GlobalSession 環供時間對照；enforce 真丟幀時另出快照檔。
// 注意：違規摘要刻意不帶 HexPrefix——幀前 8 bytes 含 channel key 原值，
// 黑盒不得錄 key（OBS-L4 遮罩要求）。
package protocol

import (
	"encoding/binary"
	"fmt"
	"os"
	"strings"

	"tx2/internal/blackbox"
)

func bbWireViolation(frame []byte, viols []Violation, mode string) {
	if !blackbox.Enabled() {
		return
	}
	outer := ""
	if len(frame) >= 2 {
		outer = fmt.Sprintf("0x%04x", binary.LittleEndian.Uint16(frame[:2]))
	}
	_, inner, hasInner := outerInnerOp(frame)
	op := outer
	if hasInner {
		op += "/" + inner
	}
	key := len(frame) >= 6 && (frame[2]|frame[3]|frame[4]|frame[5]) != 0
	var b strings.Builder
	for i, v := range viols {
		if i > 0 {
			b.WriteString("; ")
		}
		b.WriteString(v.Op)
		if v.InnerOp != "" {
			b.WriteString("/" + v.InnerOp)
		}
		fmt.Fprintf(&b, " %s nearest=%s/%s dist=%d len~%d", v.Kind, v.NearestOp, v.NearestInner, v.NearestDist, v.NearestLen)
	}
	blackbox.Record(blackbox.GlobalSession, blackbox.Event{
		Op: op, Dir: "tx", Len: len(frame), Key: key,
		Flags: "wiregate mode=" + mode, Note: b.String(),
	})
	if mode == GateEnforce {
		if _, err := blackbox.Snapshot(blackbox.GlobalSession, "wire_gate_enforce"); err != nil {
			fmt.Fprintf(os.Stderr, "blackbox snapshot: %v\n", err)
		}
	}
}
