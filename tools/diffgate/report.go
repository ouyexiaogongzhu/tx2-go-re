package diffgate

import (
	"fmt"
	"strings"
)

// Compare runs align + builds a markdown report. hasDiff is true if any slot is not OK.
func Compare(orig, goFrames []Frame) (report string, hasDiff bool) {
	pairs := Align(orig, goFrames)
	var b strings.Builder

	ok, diff, miss := 0, 0, 0
	for _, p := range pairs {
		switch p.Status {
		case StatusOK:
			ok++
		case StatusDiff:
			diff++
			hasDiff = true
		case StatusMissing:
			miss++
			hasDiff = true
		}
	}

	fmt.Fprintf(&b, "# diffgate report\n\n")
	fmt.Fprintf(&b, "| metric | count |\n| --- | ---: |\n")
	fmt.Fprintf(&b, "| frames paired | %d |\n", len(pairs))
	fmt.Fprintf(&b, "| OK | %d |\n", ok)
	fmt.Fprintf(&b, "| DIFF | %d |\n", diff)
	fmt.Fprintf(&b, "| MISSING | %d |\n\n", miss)

	fmt.Fprintf(&b, "## Frames\n\n")
	for _, p := range pairs {
		writePair(&b, p)
	}
	if !hasDiff {
		fmt.Fprintf(&b, "\n**All frames OK.**\n")
	}
	return b.String(), hasDiff
}

func writePair(b *strings.Builder, p PairedFrame) {
	key := p.Key
	fmt.Fprintf(b, "### #%d — %s **%s** `%s`\n\n", p.Index, p.Status, key.Dir, key.Opcode)

	if p.Orig != nil {
		fmt.Fprintf(b, "- **orig** `%s` %s (%dB)\n", p.Orig.TS, p.Orig.Label, len(p.Orig.Bytes))
	} else {
		fmt.Fprintf(b, "- **orig** _missing_\n")
	}
	if p.Go != nil {
		fmt.Fprintf(b, "- **go** `%s` %s (%dB)\n", p.Go.TS, p.Go.Label, len(p.Go.Bytes))
	} else {
		fmt.Fprintf(b, "- **go** _missing_\n")
	}

	if p.Status == StatusDiff && (p.Orig != nil && p.Go != nil) {
		off := p.DiffOff
		if off < 0 {
			off = firstDiff(p.Orig.Bytes, p.Go.Bytes)
		}
		fmt.Fprintf(b, "\nFirst diverge at offset **%d** (0x%x):\n\n", off, off)
		fmt.Fprintf(b, "| offset | orig | go |\n| ---: | --- | --- |\n")
		lo := off - 4
		if lo < 0 {
			lo = 0
		}
		hi := off + 12
		if p.Orig != nil && hi > len(p.Orig.Bytes) {
			hi = len(p.Orig.Bytes)
		}
		if p.Go != nil && hi > len(p.Go.Bytes) {
			hi = len(p.Go.Bytes)
		}
		for i := lo; i < hi; i++ {
			ob, gb := "—", "—"
			if p.Orig != nil && i < len(p.Orig.Bytes) {
				ob = fmt.Sprintf("%02x", p.Orig.Bytes[i])
			}
			if p.Go != nil && i < len(p.Go.Bytes) {
				gb = fmt.Sprintf("%02x", p.Go.Bytes[i])
			}
			rowOff := fmt.Sprintf("%d", i)
			if i == off {
				rowOff = fmt.Sprintf("**%d**", i)
			}
			fmt.Fprintf(b, "| %s | %s | %s |\n", rowOff, ob, gb)
		}
		fmt.Fprintf(b, "\n<details><summary>full hex</summary>\n\n")
		fmt.Fprintf(b, "**orig**\n\n```\n%s\n```\n\n", hexDump(p.Orig.Bytes))
		fmt.Fprintf(b, "**go**\n\n```\n%s\n```\n\n</details>\n\n", hexDump(p.Go.Bytes))
	} else {
		b.WriteString("\n")
	}
}

func hexDump(buf []byte) string {
	if len(buf) == 0 {
		return "(empty)"
	}
	var lines []string
	for off := 0; off < len(buf); off += 16 {
		end := off + 16
		if end > len(buf) {
			end = len(buf)
		}
		var parts []string
		for _, c := range buf[off:end] {
			parts = append(parts, fmt.Sprintf("%02x", c))
		}
		lines = append(lines, strings.Join(parts, " "))
	}
	return strings.Join(lines, "\n")
}