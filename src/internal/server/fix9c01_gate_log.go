package server

import (
	"fmt"
	"os"
	"strings"
)

// writeSyntheticGateLog emits diffgate-compatible gate.log lines from raw wire packets.
func writeSyntheticGateLog(path string, pkts [][]byte) error {
	var b strings.Builder
	ts := "2026-12-21T18:33:00.000"
	peer := "127.0.0.1:0"
	for _, pkt := range pkts {
		n := len(pkt)
		if n >= 2 && pkt[0] == 0x98 && pkt[1] == 0x01 {
			fmt.Fprintf(&b, "%s INFO gate 发 clientInterface(b801) %dB → %s\n", ts, n, peer)
			fmt.Fprintf(&b, "%s INFO gate 发 clientInterface(b801) (%dB)\n", ts, n)
		} else if n >= 2 && pkt[0] == 0x9c && pkt[1] == 0x01 {
			fmt.Fprintf(&b, "%s INFO gate 发 clientInterface(b801) %dB → %s\n", ts, n, peer)
			fmt.Fprintf(&b, "%s INFO gate 发 clientInterface(b801) (%dB)\n", ts, n)
		} else if n >= 2 && pkt[0] == 0x00 {
			id := pkt[1]
			title := frameTitle(pkt)
			if title == "" {
				title = "mercury"
			}
			fmt.Fprintf(&b, "%s INFO gate 发 id=%x %s %dB → %s\n", ts, id, title, n, peer)
			fmt.Fprintf(&b, "%s INFO gate 发 id=%x %s (%dB)\n", ts, id, title, n)
		} else {
			fmt.Fprintf(&b, "%s INFO gate 发 wire %dB → %s\n", ts, n, peer)
			fmt.Fprintf(&b, "%s INFO gate 发 wire (%dB)\n", ts, n)
		}
		for off := 0; off < n; off += 16 {
			end := off + 16
			if end > n {
				end = n
			}
			fmt.Fprintf(&b, "%s INFO gate     % x\n", ts, pkt[off:end])
		}
	}
	return os.WriteFile(path, []byte(b.String()), 0o644)
}
