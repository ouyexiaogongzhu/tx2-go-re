package matrix

import (
	"encoding/hex"
	"fmt"
	"strings"
)

// CheckPredicates evaluates expects against collected recv buffers.
func CheckPredicates(expect []Predicate, frames [][]byte) error {
	for _, p := range expect {
		if err := checkOne(p, frames); err != nil {
			return err
		}
	}
	return nil
}

func checkOne(p Predicate, frames [][]byte) error {
	switch p.Kind {
	case "prefix_hex":
		want, err := hex.DecodeString(strings.ReplaceAll(p.Hex, " ", ""))
		if err != nil {
			return fmt.Errorf("predicate %q: bad hex: %w", p.Kind, err)
		}
		for _, f := range frames {
			if len(f) >= len(want) && bytesHasPrefix(f, want) {
				return nil
			}
		}
		return fmt.Errorf("predicate prefix_hex %q: no matching frame", p.Hex)
	case "byte_eq":
		for _, f := range frames {
			if p.At >= 0 && p.At < len(f) && int(f[p.At]) == p.Eq {
				return nil
			}
		}
		return fmt.Errorf("predicate byte_eq at=%d eq=%d: not found", p.At, p.Eq)
	case "mercury_msg":
		n := 0
		for _, f := range frames {
			if mercuryMsgID(f) == byte(p.Eq) {
				n++
			}
		}
		want := p.Count
		if want == 0 {
			want = 1
		}
		if n != want {
			return fmt.Errorf("predicate mercury_msg 0x%02x: count %d want %d", p.Eq, n, want)
		}
		return nil
	case "login_status_flag":
		n := 0
		for _, f := range frames {
			if flag, ok := loginStatusFlag(f); ok && int(flag) == p.Eq {
				n++
			}
		}
		want := p.Count
		if want == 0 {
			want = 1
		}
		if n != want {
			return fmt.Errorf("predicate login_status_flag %d: count %d want %d", p.Eq, n, want)
		}
		return nil
	case "idle_sweep":
		for _, f := range frames {
			if isIdleSweep(f) {
				return nil
			}
		}
		return fmt.Errorf("predicate idle_sweep: no sweep frame")
	default:
		return fmt.Errorf("unknown predicate kind %q", p.Kind)
	}
}

func bytesHasPrefix(b, prefix []byte) bool {
	if len(b) < len(prefix) {
		return false
	}
	for i := range prefix {
		if b[i] != prefix[i] {
			return false
		}
	}
	return true
}

// mercuryMsgID reads the msg byte from a b801 or 00xx mercury frame.
func mercuryMsgID(pkt []byte) byte {
	if len(pkt) >= 7 && pkt[0] == 0xb8 && pkt[1] == 0x01 {
		return pkt[6]
	}
	if len(pkt) >= 2 && pkt[0] == 0x00 {
		return pkt[1]
	}
	if len(pkt) >= 2 && pkt[0] == 0xa4 && pkt[1] == 0xff {
		return 0xa4
	}
	return 0
}

// loginStatusFlag parses BuildLoginStatus (0080) flag byte.
func loginStatusFlag(pkt []byte) (byte, bool) {
	if len(pkt) < 12 || pkt[0] != 0xb8 || pkt[1] != 0x01 || pkt[6] != 0x80 {
		return 0, false
	}
	bodyLen := int(pkt[7])<<8 | int(pkt[8])
	if len(pkt) < 9+bodyLen {
		return 0, false
	}
	body := pkt[9 : 9+bodyLen]
	if len(body) < 6 {
		return 0, false
	}
	return body[4], true
}

// isIdleSweep recognizes mock sweep notifications (a4ff fail status 253).
func isIdleSweep(pkt []byte) bool {
	if len(pkt) < 11 || pkt[0] != 0xa4 || pkt[1] != 0xff {
		return false
	}
	return int(pkt[10]) == 253
}