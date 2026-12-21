package diffgate

import "fmt"

// Dir is wire direction from the gate's point of view.
type Dir string

const (
	DirSend Dir = "send" // 发 server→client
	DirRecv Dir = "recv" // 收 client→server
)

// Frame is one logged wire frame (direction + timestamp + payload).
type Frame struct {
	TS    string
	Dir   Dir
	Label string
	Size  int
	Bytes []byte
}

// Opcode is the first two payload bytes (big-endian style hex key).
func (f Frame) Opcode() [2]byte {
	var op [2]byte
	if len(f.Bytes) >= 1 {
		op[0] = f.Bytes[0]
	}
	if len(f.Bytes) >= 2 {
		op[1] = f.Bytes[1]
	}
	return op
}

func (f Frame) opcodeKey() string {
	op := f.Opcode()
	return fmt.Sprintf("%02x%02x", op[0], op[1])
}