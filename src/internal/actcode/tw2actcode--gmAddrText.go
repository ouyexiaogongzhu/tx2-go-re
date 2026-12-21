package actcode

import (
	"fmt"

	"tx2/cmd/svclib"
	"tx2/internal/config"
)

const (
	// gmAddrTextFmtNoPorts — ORIG fmt 長度 0x13 (19B)，單 arg；文字未還原，只保「一 verb + 一 arg」語義。
	gmAddrTextFmtNoPorts = "gm addr: %d\n"
	// gmAddrTextFmt — ORIG fmt 長度 0x38 (56B)，單 arg。
	gmAddrTextFmt = "gm addr: %d (ports loaded; bind list from config)\n"
)

func gmAddrText(port int64) string {
	if pf, err := config.LoadPorts(svclib.PortsXML("")); err != nil || pf == nil { // master 形適配（ORIG: LoadPorts 結果 == 0 分支）
		return fmt.Sprintf(gmAddrTextFmtNoPorts, port)
	}
	return fmt.Sprintf(gmAddrTextFmt, port)
}
