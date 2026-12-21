package server

import "fmt"

// wire opcodes (protocol constants, not tunables)
const (
	opPing   byte = 0x40 // '@'
	opExec   byte = 0x42 // 'B'
	opQuery  byte = 0x43 // 'C'
	respPing byte = 0x41 // 'A'
	respExec byte = 0x44 // 'D'
	respRows byte = 0x45 // 'E'
)

func (s *Server) dispatch(c *Conn, op byte, req []byte) []byte {
	switch op {
	case opPing:
		return []byte{respPing}

	case opExec:
		stmt, derr := decodeStmt(req)
		if derr != nil {
			return append([]byte{respExec}, encodeResult(nil, derr.Error())...)
		}
		res, err := s.exec(c, stmt)
		if err != nil {
			s.execErr++
			return append([]byte{respExec}, encodeResult(nil, err.Error())...)
		}
		s.execOK++
		return append([]byte{respExec}, encodeResult(res.Rows(), res.Meta())...)

	case opQuery:
		stmt, derr := decodeStmt(req)
		if derr != nil {
			return append([]byte{respRows}, encodeRows(nil, derr.Error())...)
		}
		rows, err := s.query(c, stmt)
		if err != nil {
			s.queryErr++
			return append([]byte{respRows}, encodeRows(nil, err.Error())...)
		}
		s.queryOK++
		return append([]byte{respRows}, encodeRows(rows)...)

	default:
		return append([]byte{respExec}, encodeResult(nil, fmt.Sprintf("unknown opcode %d", op))...)
	}
}

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// 真 Server 在 tx2/internal/remotedb/types.go:12；serveConn/serve 在 loop.go:36 / wire.go:411；
// 真 decodeStmt wire.go:127 (payload)(string,[]interface{},error)、encodeResult wire.go:241 (lastID, affected int64)、
// encodeRows wire.go:269 (cols, [][]interface{})——簽名同本 draft 唔同，合併時對齊真形。
// 真包無獨立 Conn 型（loop.go serveConn 直接用 net.Conn）。
type Conn struct{}

type Server struct {
	execOK, execErr   int
	queryOK, queryErr int
}

type execRes struct{ rows, meta []interface{} }

func (r *execRes) Rows() []interface{} { return r.rows }
func (r *execRes) Meta() []interface{} { return r.meta }

func (s *Server) exec(c *Conn, stmt string) (*execRes, error) { return &execRes{}, nil }
func (s *Server) query(c *Conn, stmt string) ([]interface{}, error) {
	return nil, nil
}

func decodeStmt(req []byte) (string, error)                { return "", nil }
func encodeResult(rows, meta interface{}) []byte           { return nil }
func encodeRows(rows interface{}, errMsg ...string) []byte { return nil }
