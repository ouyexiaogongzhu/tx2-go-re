// wiregate-replay — wire-shape gate 形庫重放統計（lane gate-fix-wiring #12，
// 2026-12-30）。對 frames 檔逐幀過 ValidateFrameShape，輸出形庫 v1（LE16
// inner key）對 v2（真 op byte＋eid 遮罩＋0x8200 公式級）偽陽性前後對比。
//
// 用法（src/ 下）：
//
//	go run ./cmd/wiregate-replay -shapes data/wire/golden_shapes.json \
//	  -frames <repo>/capture/golden-session-1222/analysis/frames.json
//	go run ./cmd/wiregate-replay -shapes data/wire/golden_shapes.v2.json \
//	  -frames internal/protocol/testdata/gatefix_flagged_frames.json
//
// frames 檔兩種格式皆收：
//   - golden corpus：[{"hex": "...", ...}]（gen_golden_shapes.py 源格式）
//   - 重放 fixture：{"family": ["hex", ...]}（wiregate_gatefix_test.go
//     testdata，key 位元組已遮罩）
package main

import (
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"flag"
	"fmt"
	"os"
	"sort"

	"tx2/internal/protocol"
)

// family：v1 語法家族命名（outer u16le；信封幀另取 LE16@6:8）。
func family(b []byte) string {
	if len(b) < 2 {
		return "-"
	}
	outer := binary.LittleEndian.Uint16(b[:2])
	if (outer == 0x019c || outer == 0x01b8) && len(b) >= 8 {
		return fmt.Sprintf("0x%04x|0x%04x", outer, binary.LittleEndian.Uint16(b[6:8]))
	}
	return fmt.Sprintf("0x%04x|", outer)
}

func main() {
	shapes := flag.String("shapes", "data/wire/golden_shapes.json", "形庫檔")
	framesPath := flag.String("frames", "", "frames.json（corpus 或 fixture）")
	flag.Parse()
	if *framesPath == "" {
		fmt.Fprintln(os.Stderr, "缺 -frames")
		os.Exit(2)
	}
	g, err := protocol.LoadWireGateFile(*shapes)
	if err != nil {
		fmt.Fprintf(os.Stderr, "形庫載入: %v\n", err)
		os.Exit(1)
	}
	raw, err := os.ReadFile(*framesPath)
	if err != nil {
		fmt.Fprintf(os.Stderr, "frames: %v\n", err)
		os.Exit(1)
	}

	var hexes []string
	var corpus []struct {
		Hex string `json:"hex"`
	}
	if err := json.Unmarshal(raw, &corpus); err == nil && len(corpus) > 0 {
		for _, f := range corpus {
			hexes = append(hexes, f.Hex)
		}
	} else {
		var m map[string][]string
		if err := json.Unmarshal(raw, &m); err != nil {
			fmt.Fprintf(os.Stderr, "frames 格式: %v\n", err)
			os.Exit(1)
		}
		for _, list := range m {
			hexes = append(hexes, list...)
		}
	}

	total, bad, pass := 0, 0, 0
	kinds := map[string]int{}
	nfam := map[string]int{}
	ffam := map[string]int{}
	for _, h := range hexes {
		b, err := hex.DecodeString(h)
		if err != nil {
			continue
		}
		total++
		fam := family(b)
		nfam[fam]++
		if viols := g.ValidateFrameShape(b); len(viols) > 0 {
			bad++
			ffam[fam]++
			for _, v := range viols {
				kinds[v.Kind]++
			}
		} else {
			pass++
		}
	}
	fmt.Printf("shapes=%s\nframes=%d pass=%d fail=%d\n", *shapes, total, pass, bad)
	ks := make([]string, 0, len(kinds))
	for k := range kinds {
		ks = append(ks, k)
	}
	sort.Strings(ks)
	for _, k := range ks {
		fmt.Printf("kind %-16s %d\n", k, kinds[k])
	}
	fams := make([]string, 0, len(ffam))
	for f := range ffam {
		fams = append(fams, f)
	}
	sort.Slice(fams, func(i, j int) bool { return ffam[fams[i]] > ffam[fams[j]] })
	for _, f := range fams {
		fmt.Printf("family %-18s fail=%d/%d\n", f, ffam[f], nfam[f])
	}
}
