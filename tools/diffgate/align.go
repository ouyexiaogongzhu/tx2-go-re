package diffgate

// FrameKey identifies alignment position in the stream.
type FrameKey struct {
	Dir    Dir
	Opcode string // first two bytes as hex
}

func frameKey(f Frame) FrameKey {
	return FrameKey{Dir: f.Dir, Opcode: f.opcodeKey()}
}

// PairedFrame is one aligned comparison slot.
type PairedFrame struct {
	Status   FrameStatus
	Index    int
	Orig     *Frame
	Go       *Frame
	Key      FrameKey
	DiffOff  int // first byte offset that differs (-1 if N/A)
}

type FrameStatus string

const (
	StatusOK      FrameStatus = "OK"
	StatusDiff    FrameStatus = "DIFF"
	StatusMissing FrameStatus = "MISSING"
)

// Align pairs frames from orig and go logs by (dir, opcode) sequence, allowing
// extra consecutive duplicates on either side (repeat-count pairing within key runs).
func Align(orig, goFrames []Frame) []PairedFrame {
	var out []PairedFrame
	i, j := 0, 0
	idx := 0
	for i < len(orig) || j < len(goFrames) {
		if i >= len(orig) {
			out = append(out, PairedFrame{
				Status: StatusMissing, Index: idx, Go: &goFrames[j], Key: frameKey(goFrames[j]),
			})
			idx++
			j++
			continue
		}
		if j >= len(goFrames) {
			out = append(out, PairedFrame{
				Status: StatusMissing, Index: idx, Orig: &orig[i], Key: frameKey(orig[i]),
			})
			idx++
			i++
			continue
		}

		ko, kg := frameKey(orig[i]), frameKey(goFrames[j])
		if ko == kg {
			st, off := compareBytes(orig[i].Bytes, goFrames[j].Bytes)
			out = append(out, PairedFrame{
				Status: st, Index: idx, Orig: &orig[i], Go: &goFrames[j], Key: ko, DiffOff: off,
			})
			idx++
			i++
			j++
			continue
		}

		// Duplicate / skew: advance the side whose current key matches the other's next key.
		if i+1 < len(orig) && frameKey(orig[i+1]) == kg {
			out = append(out, PairedFrame{
				Status: StatusMissing, Index: idx, Orig: &orig[i], Key: ko,
			})
			idx++
			i++
			continue
		}
		if j+1 < len(goFrames) && ko == frameKey(goFrames[j+1]) {
			out = append(out, PairedFrame{
				Status: StatusMissing, Index: idx, Go: &goFrames[j], Key: kg,
			})
			idx++
			j++
			continue
		}

		// Keys diverged: pair for diff report, then advance both.
		st, off := compareBytes(orig[i].Bytes, goFrames[j].Bytes)
		if ko != kg {
			st = StatusDiff
			off = firstDiff(orig[i].Bytes, goFrames[j].Bytes)
		}
		out = append(out, PairedFrame{
			Status: st, Index: idx, Orig: &orig[i], Go: &goFrames[j], Key: ko, DiffOff: off,
		})
		idx++
		i++
		j++
	}
	return out
}

func compareBytes(a, b []byte) (FrameStatus, int) {
	if len(a) != len(b) {
		return StatusDiff, firstDiff(a, b)
	}
	for i := range a {
		if a[i] != b[i] {
			return StatusDiff, i
		}
	}
	return StatusOK, -1
}

func firstDiff(a, b []byte) int {
	n := len(a)
	if len(b) < n {
		n = len(b)
	}
	for i := 0; i < n; i++ {
		if a[i] != b[i] {
			return i
		}
	}
	if len(a) != len(b) {
		return n
	}
	return -1
}