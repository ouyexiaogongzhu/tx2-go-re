package diffgate

import (
	"bufio"
	"fmt"
	"io"
	"regexp"
	"strconv"
	"strings"
)

// gateLine splits a standard log line into timestamp and gate message.
// One space after "gate" so hex continuation indent is preserved in the message.
var gateLine = regexp.MustCompile(`^(\d{4}-\d{2}-\d{2}T[\d:.]+)\s+\S+\s+gate (.*)$`)

var (
	reSendB801Arrow = regexp.MustCompile(`^发 clientInterface\(b801\) (\d+)B → `)
	reSendB801Paren = regexp.MustCompile(`^发 clientInterface\(b801\) \((\d+)B\)$`)
	reSendIDArrow   = regexp.MustCompile(`^发 id=([0-9a-fA-F]+) (.+) (\d+)B → `)
	reSendIDParen   = regexp.MustCompile(`^发 id=([0-9a-fA-F]+) (.+) \((\d+)B\)$`)
	reRecvEnvelope  = regexp.MustCompile(`^收 (.+ 包) \S+ len=(\d+)$`)
	reRecvRaw       = regexp.MustCompile(`^收包原文 \((\d+)B\)$`)
)

type pendingHeader struct {
	ts    string
	dir   Dir
	label string
	size  int
}

// ParseLog reads a gate.log-style file and returns frames in file order.
// One hex block yields one frame; duplicate title lines before hex are collapsed.
func ParseLog(r io.Reader) ([]Frame, error) {
	sc := bufio.NewScanner(r)
	// Allow long hex captures.
	const maxLine = 1024 * 1024
	buf := make([]byte, 0, 64*1024)
	sc.Buffer(buf, maxLine)

	var out []Frame
	var pending *pendingHeader
	var hexAcc []byte

	flush := func() error {
		if pending == nil {
			if len(hexAcc) > 0 {
				return fmt.Errorf("hex block without frame header (%d bytes)", len(hexAcc))
			}
			return nil
		}
		if len(hexAcc) == 0 {
			pending = nil
			return nil
		}
		f := Frame{
			TS:    pending.ts,
			Dir:   pending.dir,
			Label: pending.label,
			Size:  pending.size,
			Bytes: append([]byte(nil), hexAcc...),
		}
		if f.Size == 0 {
			f.Size = len(f.Bytes)
		}
		if pending.size > 0 && pending.size != len(f.Bytes) {
			// Tolerate size mismatch: trust assembled hex length.
			f.Size = len(f.Bytes)
		}
		out = append(out, f)
		pending = nil
		hexAcc = hexAcc[:0]
		return nil
	}

	for sc.Scan() {
		line := sc.Text()
		m := gateLine.FindStringSubmatch(line)
		if m == nil {
			continue
		}
		ts, msg := m[1], m[2]

		if bytes, ok := parseHexContinuation(msg); ok {
			if pending == nil {
				// Orphan hex: skip (tolerate missing header / interleaved noise).
				continue
			}
			hexAcc = append(hexAcc, bytes...)
			continue
		}

		if hdr, ok := parseFrameHeader(ts, msg); ok {
			if len(hexAcc) > 0 {
				if err := flush(); err != nil {
					return nil, err
				}
			}
			if pending != nil && hdr.dir == pending.dir {
				mergePendingHeader(pending, hdr)
			} else {
				pending = hdr
			}
			continue
		}

		if pending != nil && len(hexAcc) > 0 {
			if err := flush(); err != nil {
				return nil, err
			}
		}
	}
	if err := sc.Err(); err != nil {
		return nil, err
	}
	if err := flush(); err != nil {
		return nil, err
	}
	if pending != nil && len(hexAcc) == 0 {
		// Header without payload — drop (tolerate truncated tail).
	}
	return out, nil
}

func parseFrameHeader(ts, msg string) (*pendingHeader, bool) {
	if m := reSendB801Arrow.FindStringSubmatch(msg); m != nil {
		n, _ := strconv.Atoi(m[1])
		return &pendingHeader{ts: ts, dir: DirSend, label: "clientInterface(b801)", size: n}, true
	}
	if m := reSendB801Paren.FindStringSubmatch(msg); m != nil {
		n, _ := strconv.Atoi(m[1])
		return &pendingHeader{ts: ts, dir: DirSend, label: "clientInterface(b801)", size: n}, true
	}
	if m := reSendIDArrow.FindStringSubmatch(msg); m != nil {
		n, _ := strconv.Atoi(m[3])
		lbl := fmt.Sprintf("id=%s %s", m[1], strings.TrimSpace(m[2]))
		return &pendingHeader{ts: ts, dir: DirSend, label: lbl, size: n}, true
	}
	if m := reSendIDParen.FindStringSubmatch(msg); m != nil {
		n, _ := strconv.Atoi(m[3])
		lbl := fmt.Sprintf("id=%s %s", m[1], strings.TrimSpace(m[2]))
		return &pendingHeader{ts: ts, dir: DirSend, label: lbl, size: n}, true
	}
	if m := reRecvEnvelope.FindStringSubmatch(msg); m != nil {
		n, _ := strconv.Atoi(m[2])
		return &pendingHeader{ts: ts, dir: DirRecv, label: m[1], size: n}, true
	}
	if m := reRecvRaw.FindStringSubmatch(msg); m != nil {
		n, _ := strconv.Atoi(m[1])
		return &pendingHeader{ts: ts, dir: DirRecv, label: "收包原文", size: n}, true
	}
	return nil, false
}

func mergePendingHeader(dst, src *pendingHeader) {
	if src.label == "收包原文" && dst.dir == DirRecv {
		if src.size > 0 {
			dst.size = src.size
		}
		return
	}
	if dst.dir == DirSend && src.dir == DirSend {
		if src.size > 0 {
			dst.size = src.size
		}
		if strings.Contains(src.label, "clientInterface") || strings.HasPrefix(src.label, "id=") {
			dst.label = src.label
		}
		return
	}
	*dst = *src
}

func parseHexContinuation(msg string) ([]byte, bool) {
	if !strings.HasPrefix(msg, "    ") {
		return nil, false
	}
	fields := strings.Fields(msg)
	if len(fields) == 0 {
		return nil, false
	}
	out := make([]byte, 0, len(fields))
	for _, f := range fields {
		if len(f) != 2 {
			return nil, false
		}
		b, err := strconv.ParseUint(f, 16, 8)
		if err != nil {
			return nil, false
		}
		out = append(out, byte(b))
	}
	return out, true
}