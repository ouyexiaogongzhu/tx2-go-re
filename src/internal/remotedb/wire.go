// remotedb exposes a *sql.DB (SQLite) over TCP so gate/game processes share
// one database owner (tw2dbmgr). Wire protocol: length-prefixed frames.
//
// Frame: u32 LE length + payload.
// Client->server payloads (recovered round-2 wire):
//
//	0x40 + stmt: query (u32-len string) + u16 argCount + args
//	  args tagged with a 1-byte type tag: 0=nil, 1=int64, 2=float64,
//	  3=string (u32-len), 4=blob (u32-len)
//	0x42 begin, 0x43 commit, default -> Sprintf error frame
//	Server->client: ALL responses prefixed 0x44 (D) then the body:
//		0x01 ok + u64 lastInsertID + u64 affected   (exec/result)
//		0x02 rows: u16 colCount + cols + u64 rowCount + row data
//		0x03 err + string
//	Counters live at server struct offsets +0xa8 (exec) / +0xb8 (query).
package remotedb

import (
	"context"
	"database/sql"
	"database/sql/driver"
	"encoding/binary"
	"errors"
	"fmt"
	"io"
	"math"
	"net"
	"os"
	"strconv"
	"strings"
	"sync"
	"sync/atomic"
	"time"

	"go.opentelemetry.io/otel/attribute"
	"go.opentelemetry.io/otel/codes"

	"tx2/internal/cluster"
	"tx2/internal/obstrace"
)

// ---------------------------------------------------------------- wire codec

// br is the frame read cursor (replaces the GoReSym placeholder).
type br struct {
	b   []byte
	off int
	err error
}

func (s *br) need(n int) {
	if s.err != nil {
		return
	}
	if len(s.b)-s.off < n {
		s.err = io.ErrUnexpectedEOF
		return
	}
}

func (s *br) raw(n int) []byte {
	s.need(n)
	if s.err != nil {
		return nil
	}
	b := s.b[s.off : s.off+n]
	s.off += n
	return b
}

func (s *br) u32() uint32 {
	b := s.raw(4)
	if b == nil {
		return 0
	}
	return binary.LittleEndian.Uint32(b)
}

func (s *br) u64() uint64 {
	b := s.raw(8)
	if b == nil {
		return 0
	}
	return binary.LittleEndian.Uint64(b)
}

func (s *br) str() string {
	n := int(s.u32())
	b := s.raw(n)
	if b == nil {
		return ""
	}
	return string(b)
}

func putU32(b []byte, v uint32) { binary.LittleEndian.PutUint32(b, v) }

// wire tags (recovered): 1-byte type tags for values.
const (
	tagNil    = 0
	tagInt    = 1
	tagFloat  = 2
	tagString = 3
	tagBlob   = 4
)

// frame tags (recovered): client->server dispatch bytes.
const (
	frameStmt  = 0x40
	frameBegin = 0x42
	frameCommit = 0x43
	frameResp  = 0x44 // D: every server response is prefixed with this byte
)

func encodeStmt(query string, args []interface{}) []byte {
	out := make([]byte, 0, len(query)+32)
	out = append(out, frameStmt)
	var l [4]byte
	binary.LittleEndian.PutUint32(l[:], uint32(len(query)))
	out = append(out, l[:]...)
	out = append(out, query...)
	var n [2]byte
	binary.LittleEndian.PutUint16(n[:], uint16(len(args)))
	out = append(out, n[:]...)
	for _, a := range args {
		out = append(out, putVal(a)...)
	}
	return out
}

func decodeStmt(payload []byte) (string, []interface{}, error) {
	r := &br{b: payload}
	if len(payload) < 5 || payload[0] != frameStmt {
		return "", nil, errors.New("remotedb: bad stmt frame")
	}
	r.off = 1
	q := r.str()
	if r.err != nil {
		return "", nil, r.err
	}
	n := int(binary.LittleEndian.Uint16(r.b[r.off:]))
	r.off += 2
	args := make([]interface{}, 0, n)
	for i := 0; i < n; i++ {
		v, used, err := getVal(r.b[r.off:])
		if err != nil {
			return "", nil, err
		}
		args = append(args, v)
		r.off += used
	}
	return q, args, nil
}

func putVal(v interface{}) []byte {
	switch x := v.(type) {
	case nil:
		return []byte{tagNil}
	case int:
		return append([]byte{tagInt}, int64bytes(int64(x))...)
	case int64:
		return append([]byte{tagInt}, int64bytes(x)...)
	case float64:
		return append([]byte{tagFloat}, float64bytes(x)...)
	case string:
		out := []byte{tagString}
		var l [4]byte
		binary.LittleEndian.PutUint32(l[:], uint32(len(x)))
		out = append(out, l[:]...)
		return append(out, x...)
	case bool:
		if x {
			return append([]byte{tagInt}, int64bytes(1)...)
		}
		return append([]byte{tagInt}, int64bytes(0)...)
	case []byte:
		out := []byte{tagBlob}
		var l [4]byte
		binary.LittleEndian.PutUint32(l[:], uint32(len(x)))
		out = append(out, l[:]...)
		return append(out, x...)
	default:
		s := strconv.Quote(fmt.Sprint(x))
		out := []byte{tagString}
		var l [4]byte
		binary.LittleEndian.PutUint32(l[:], uint32(len(s)))
		out = append(out, l[:]...)
		return append(out, s...)
	}
}

func int64bytes(v int64) []byte {
	var b [8]byte
	binary.LittleEndian.PutUint64(b[:], uint64(v))
	return b[:]
}

func float64bytes(v float64) []byte {
	var b [8]byte
	binary.LittleEndian.PutUint64(b[:], math.Float64bits(v))
	return b[:]
}

func getVal(b []byte) (interface{}, int, error) {
	if len(b) < 1 {
		return nil, 0, io.ErrUnexpectedEOF
	}
	switch b[0] {
	case tagNil:
		return nil, 1, nil
	case tagInt:
		if len(b) < 9 {
			return nil, 0, io.ErrUnexpectedEOF
		}
		return int64(binary.LittleEndian.Uint64(b[1:9])), 9, nil
	case tagFloat:
		if len(b) < 9 {
			return nil, 0, io.ErrUnexpectedEOF
		}
		return math_Float64frombits(binary.LittleEndian.Uint64(b[1:9])), 9, nil
	case tagString:
		if len(b) < 5 {
			return nil, 0, io.ErrUnexpectedEOF
		}
		n := int(binary.LittleEndian.Uint32(b[1:5]))
		if len(b) < 5+n {
			return nil, 0, io.ErrUnexpectedEOF
		}
		return string(b[5 : 5+n]), 5 + n, nil
	case tagBlob:
		if len(b) < 5 {
			return nil, 0, io.ErrUnexpectedEOF
		}
		n := int(binary.LittleEndian.Uint32(b[1:5]))
		if len(b) < 5+n {
			return nil, 0, io.ErrUnexpectedEOF
		}
		return append([]byte(nil), b[5:5+n]...), 5 + n, nil
	}
	return nil, 0, fmt.Errorf("remotedb: bad value tag %d", b[0])
}

func math_Float64frombits(u uint64) float64 { return math.Float64frombits(u) }

func encodeResult(lastID, affected int64) []byte {
	out := []byte{0x01}
	out = append(out, int64bytes(lastID)...)
	return append(out, int64bytes(affected)...)
}

// respPrefix wraps a response body with the recovered 0x44 (D) prefix.
func respPrefix(body []byte) []byte {
	return append([]byte{frameResp}, body...)
}

// stripResp removes the 0x44 (D) response prefix when present.
func stripResp(payload []byte) []byte {
	if len(payload) > 0 && payload[0] == frameResp {
		return payload[1:]
	}
	return payload
}

func decodeResult(payload []byte) (int64, int64, error) {
	if len(payload) < 17 || payload[0] != 0x01 {
		return 0, 0, errors.New("remotedb: bad result frame")
	}
	lastID := int64(binary.LittleEndian.Uint64(payload[1:9]))
	affected := int64(binary.LittleEndian.Uint64(payload[9:17]))
	return lastID, affected, nil
}

func encodeRows(cols []string, data [][]interface{}) []byte {
	out := []byte{0x02}
	var n [2]byte
	binary.LittleEndian.PutUint16(n[:], uint16(len(cols)))
	out = append(out, n[:]...)
	for _, c := range cols {
		out = append(out, putVal(c)...)
	}
	var rc [8]byte
	binary.LittleEndian.PutUint64(rc[:], uint64(len(data)))
	out = append(out, rc[:]...)
	for _, row := range data {
		for _, v := range row {
			out = append(out, putVal(v)...)
		}
	}
	return out
}

func decodeRows(payload []byte) ([]string, [][]interface{}, error) {
	if len(payload) < 3 || payload[0] != 0x02 {
		return nil, nil, errors.New("remotedb: bad rows frame")
	}
	r := &br{b: payload[1:]}
	nc := int(binary.LittleEndian.Uint16(r.b[r.off:]))
	r.off += 2
	cols := make([]string, 0, nc)
	for i := 0; i < nc; i++ {
		v, used, err := getVal(r.b[r.off:])
		if err != nil {
			return nil, nil, err
		}
		cols = append(cols, fmt.Sprint(v))
		r.off += used
	}
	n := int(r.u64())
	data := make([][]interface{}, 0, n)
	for i := 0; i < n; i++ {
		var row []interface{}
		for j := 0; j < nc; j++ {
			v, used, err := getVal(r.b[r.off:])
			if err != nil {
				return nil, nil, err
			}
			row = append(row, v)
			r.off += used
		}
		data = append(data, row)
	}
	return cols, data, nil
}

func txKindOf(q string) byte {
	switch {
	case len(q) == 0:
		return 'Q'
	}
	return 'Q'
}

// tableOf pulls the first identifier after FROM/INTO/UPDATE from an
// upper-cased query ("" when none matches); span-attribute sugar only —
// no behavior ever parses it.
func tableOf(upperQ string) string {
	for _, kw := range []string{"FROM ", "INTO ", "UPDATE "} {
		i := strings.Index(upperQ, kw)
		if i < 0 {
			continue
		}
		rest := upperQ[i+len(kw):]
		n := 0
		for n < len(rest) && (rest[n] >= 'A' && rest[n] <= 'Z' ||
			rest[n] >= '0' && rest[n] <= '9' || rest[n] == '_') {
			n++
		}
		if n > 0 {
			return strings.ToLower(rest[:n])
		}
	}
	return ""
}

func envMS(key string, def int) int {
	v := getenvInt(key)
	if v <= 0 {
		return def
	}
	return v
}

// ------------------------------------------------------------ server side

// NewServer wraps db for remote access. log may be nil.
func NewServer(db *sql.DB, log cluster.Logger, flushMS int) *Server {
	if flushMS <= 0 {
		flushMS = 50
	}
	s := &Server{
		db:      db,
		log:     log,
		cond:    sqlNewCond(),
		conns:   map[uint64]net.Conn{},
		closed:  make(chan struct{}),
		flushCh: make(chan struct{}, 1),
		flushMS: flushMS,
		wb:      newWriteBuffer(4096),
	}
	return s
}

func sqlNewCond() *sync.Cond { return sync.NewCond(&sync.Mutex{}) }

// Listen binds addr and starts accept + flush loops.
func (s *Server) Listen(addr string) error {
	ln, err := net.Listen("tcp", addr)
	if err != nil {
		return err
	}
	s.ln = ln
	go s.acceptLoop()
	go s.flushLoop()
	return nil
}

// Addr returns the listen address.
func (s *Server) Addr() string {
	if s.ln == nil {
		return ""
	}
	return s.ln.Addr().String()
}

// Owner returns the current owner cookie (connections registered under it).
func (s *Server) Owner() uint64 {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.owner
}

// WBufStats renders write-buffer counters.
func (s *Server) WBufStats() string {
	if s.wb == nil {
		return ""
	}
	return s.wb.stats()
}

// Close stops the server.
func (s *Server) Close() {
	s.once.Do(func() {
		close(s.closed)
		if s.ln != nil {
			_ = s.ln.Close()
		}
		s.connsMu.Lock()
		for _, c := range s.conns {
			_ = c.Close()
		}
		s.conns = map[uint64]net.Conn{}
		s.connsMu.Unlock()
	})
	s.wg.Wait()
}

func (s *Server) serve() {
	for {
		nc, err := s.ln.Accept()
		if err != nil {
			select {
			case <-s.closed:
				return
			default:
				continue
			}
		}
		s.wg.Add(1)
		go func() {
			defer s.wg.Done()
			s.dispatch(nc)
		}()
	}
}

func (s *Server) dispatch(nc net.Conn) {
	s.connsMu.Lock()
	s.nextConn++
	id := s.nextConn
	s.conns[id] = nc
	s.connsMu.Unlock()
	defer func() {
		s.connsMu.Lock()
		delete(s.conns, id)
		s.connsMu.Unlock()
		_ = nc.Close()
	}()
	hdr := make([]byte, 4)
	for {
		select {
		case <-s.closed:
			return
		default:
		}
		if _, err := io.ReadFull(nc, hdr); err != nil {
			return
		}
		n := binary.LittleEndian.Uint32(hdr)
		if n == 0 || n > 64<<20 {
			return
		}
		payload := make([]byte, n)
		if _, err := io.ReadFull(nc, payload); err != nil {
			return
		}
		resp := s.handleFrame(id, payload)
		var out [4]byte
		binary.LittleEndian.PutUint32(out[:], uint32(len(resp)))
		if _, err := nc.Write(append(out[:], resp...)); err != nil {
			return
		}
	}
}

func (s *Server) handleFrame(id uint64, payload []byte) []byte {
	if len(payload) == 0 {
		return respPrefix([]byte{0x03, 4, 0, 0, 0, 'e', 'm', 'p', 't', 'y'})
	}
	switch payload[0] {
	case frameStmt:
		q, args, err := decodeStmt(payload)
		if err != nil {
			return respPrefix(errBody(err))
		}
		return respPrefix(s.exec(id, q, args))
	case frameBegin:
		return respPrefix(encodeResult(0, 0))
	case frameCommit:
		return respPrefix(encodeResult(0, 0))
	default:
		// recovered: default branch Sprintf's an unknown-frame error
		return respPrefix(errBody(fmt.Errorf("remotedb: unknown frame 0x%02x", payload[0])))
	}
}

func errBody(err error) []byte {
	msg := err.Error()
	out := []byte{0x03}
	var l [4]byte
	binary.LittleEndian.PutUint32(l[:], uint32(len(msg)))
	out = append(out, l[:]...)
	return append(out, msg...)
}

func errFrame(err error) []byte {
	return respPrefix(errBody(err))
}

func (s *Server) exec(id uint64, q string, args []interface{}) []byte {
	atomic.AddInt64(&s.statExec, 1)
	// task9: route write statements straight to Exec — modernc sqlite Query()
	// on INSERT/UPDATE/DELETE succeeds with an empty row set, which would
	// encode a rows frame (0x02) where the client ExecContext expects a
	// result frame (0x01): "remotedb: bad result frame".
	upperQ := strings.ToUpper(strings.TrimSpace(q))
	isWrite := strings.HasPrefix(upperQ, "INSERT") || strings.HasPrefix(upperQ, "UPDATE") ||
		strings.HasPrefix(upperQ, "DELETE") || strings.HasPrefix(upperQ, "REPLACE")
	// silent-log lane #17: 關鍵路徑事件行 — first-seen per verb only
	// (bounded lines); cumulative mix rides the 60s heartbeat Stats().
	if verb, total, first := s.verbCount(upperQ); first && s.log != nil {
		s.log.Info(fmt.Sprintf("db-op verb=%s total=%d", verb, total))
	}
	// OBS-L5 span: the dbmgr query/exec entry every remotedb stmt frame
	// reaches via handleFrame. Attrs stay non-sensitive (op shape + table
	// token); SQL text and bind args never leave this process. Root span —
	// the recovered wire has no metadata slot for a traceparent
	// (docs/fix-log-20261227-obs-l5-spans.md).
	name := "db.query"
	if isWrite {
		name = "db.exec"
	}
	_, span := obstrace.StartSpan(context.Background(), name,
		attribute.String("tx2.table", tableOf(upperQ)))
	defer span.End()
	if isWrite {
		res, werr := s.db.Exec(q, args...)
		if werr != nil {
			atomic.AddInt64(&s.statErr, 1)
			span.SetStatus(codes.Error, "exec_fail")
			return errBody(werr)
		}
		lid, _ := res.LastInsertId()
		aff, _ := res.RowsAffected()
		return encodeResult(lid, aff)
	}
	rows, err := s.db.Query(q, args...)
	if err != nil {
		// maybe a write
		res, werr := s.db.Exec(q, args...)
		if werr != nil {
			atomic.AddInt64(&s.statErr, 1)
			span.SetStatus(codes.Error, "exec_fail")
			return errBody(werr)
		}
		lid, _ := res.LastInsertId()
		aff, _ := res.RowsAffected()
		return encodeResult(lid, aff)
	}
	defer rows.Close()
	cols, err := rows.Columns()
	if err != nil {
		span.SetStatus(codes.Error, "cols_fail")
		return errBody(err)
	}
	var data [][]interface{}
	for rows.Next() {
		vals := make([]interface{}, len(cols))
		for i := range vals {
			vals[i] = new(interface{})
		}
		if err := rows.Scan(vals...); err != nil {
			span.SetStatus(codes.Error, "scan_fail")
			return errBody(err)
		}
		row := make([]interface{}, len(cols))
		for i, v := range vals {
			row[i] = *(v.(*interface{}))
		}
		data = append(data, row)
	}
	atomic.AddInt64(&s.statQuery, 1)
	obstrace.SetAttrs(span, attribute.Int("tx2.rows", len(data)))
	return encodeRows(cols, data)
}

// gate serializes exec under the owner mutex (single-writer sqlite).
func (s *Server) gate() func() {
	s.mu.Lock()
	return func() { s.mu.Unlock() }
}

func (s *Server) release() { s.cond.Broadcast() }

func (s *Server) runBatch(items []wbItem) {
	for _, it := range items {
		s.exec(0, it.q, it.args)
	}
}

// ------------------------------------------------------------ write buffer

func newWriteBuffer(max int) *writeBuffer {
	return &writeBuffer{
		items: map[string]*wbItem{},
		max:   max,
	}
}

func wbKey(q string, args []interface{}) string {
	return q + "\x00" + fmt.Sprint(args)
}

func (s *writeBuffer) accept(q string, args []interface{}) {
	s.mu.Lock()
	defer s.mu.Unlock()
	k := wbKey(q, args)
	s.accepted++
	if _, dup := s.items[k]; dup {
		s.coalesced++
		return
	}
	if len(s.items) >= s.max {
		// drop oldest to bound memory (behavior-inferred)
		old := s.order[0]
		s.order = s.order[1:]
		delete(s.items, old)
	}
	s.items[k] = &wbItem{q: q, args: args}
	s.order = append(s.order, k)
}

func (s *writeBuffer) take() []wbItem {
	s.mu.Lock()
	defer s.mu.Unlock()
	if len(s.order) == 0 {
		return nil
	}
	out := make([]wbItem, 0, len(s.order))
	for _, k := range s.order {
		if it, ok := s.items[k]; ok {
			out = append(out, *it)
		}
	}
	s.items = map[string]*wbItem{}
	s.order = nil
	s.batches++
	return out
}

func (s *writeBuffer) empty() bool {
	s.mu.Lock()
	defer s.mu.Unlock()
	return len(s.order) == 0
}

func (s *writeBuffer) pending() int {
	s.mu.Lock()
	defer s.mu.Unlock()
	return len(s.order)
}

func (s *writeBuffer) restore(items []wbItem) {
	s.mu.Lock()
	defer s.mu.Unlock()
	for _, it := range items {
		k := wbKey(it.q, it.args)
		if _, dup := s.items[k]; dup {
			continue
		}
		s.items[k] = &it
		s.order = append(s.order, k)
	}
}

func (s *writeBuffer) stats() string {
	s.mu.Lock()
	defer s.mu.Unlock()
	return fmt.Sprintf("pending=%d accepted=%d coalesced=%d batches=%d written=%d lastErr=%s",
		len(s.order), s.accepted, s.coalesced, s.batches, s.written, s.lastErr)
}

func (s *writeBuffer) markWritten(n int) {
	s.mu.Lock()
	s.written += int64(n)
	s.mu.Unlock()
}

func (s *Server) flushLoop() {
	t := time.NewTicker(time.Duration(s.flushMS) * time.Millisecond)
	defer t.Stop()
	for {
		select {
		case <-s.closed:
			return
		case <-t.C:
			s.flushWrites()
		case <-s.flushCh:
			s.flushWrites()
		}
	}
}

func (s *Server) flushWrites() {
	items := s.wb.take()
	if len(items) == 0 {
		return
	}
	unlock := s.gate()
	s.runBatch(items)
	unlock()
	s.wb.markWritten(len(items))
}

func (s *Server) flushBefore(q string) {
	if !s.wb.empty() {
		s.flushWrites()
	}
}

// ------------------------------------------------------------ client side

// Dialable connects to a remotedb server and returns a *sql.DB using the
// transparent driver.
var driverOnce sync.Once

func Dialable(addr string) (*sql.DB, error) {
	driverOnce.Do(func() {
		sql.Register("tw2remote", &tDriver{})
	})
	remoteAddr = addr
	db, err := sql.Open("tw2remote", "tcp://"+addr)
	if err != nil {
		return nil, err
	}
	db.SetMaxOpenConns(4)
	if err := db.Ping(); err != nil {
		return nil, err
	}
	return db, nil
}

var remoteAddr string

// ------------------------------------------------------------ driver impl

func (s *tDriver) Open(dsn string) (driver.Conn, error) {
	addr := dsn
	if i := strings.Index(dsn, "://"); i >= 0 {
		addr = dsn[i+3:]
	}
	if addr == "" {
		addr = remoteAddr
	}
	if addr == "" {
		addr = "127.0.0.1:32220"
	}
	nc, err := net.DialTimeout("tcp", addr, 5*time.Second)
	if err != nil {
		return nil, err
	}
	return &tConn{nc: nc, timeout: 10 * time.Second}, nil
}

func (c *tConn) rt(payload []byte) ([]byte, error) {
	_ = c.nc.SetDeadline(time.Now().Add(c.timeout))
	var h [4]byte
	binary.LittleEndian.PutUint32(h[:], uint32(len(payload)))
	if _, err := c.nc.Write(append(h[:], payload...)); err != nil {
		return nil, err
	}
	if _, err := io.ReadFull(c.nc, h[:]); err != nil {
		return nil, err
	}
	n := binary.LittleEndian.Uint32(h[:])
	if n == 0 || n > 64<<20 {
		return nil, fmt.Errorf("remotedb: bad frame length %d", n)
	}
	buf := make([]byte, n)
	if _, err := io.ReadFull(c.nc, buf); err != nil {
		return nil, err
	}
	return buf, nil
}

func (c *tConn) Ping(ctx context.Context) error {
	_, err := c.rt(encodeStmt("SELECT 1", nil))
	return err
}

func (c *tConn) Close() error { return c.nc.Close() }

func (c *tConn) Begin() (driver.Tx, error) {
	if _, err := c.rt([]byte{frameBegin}); err != nil {
		return nil, err
	}
	c.inTx = true
	return &tTx{c: c}, nil
}

func (c *tConn) BeginTx(ctx context.Context, opts driver.TxOptions) (driver.Tx, error) {
	return c.Begin()
}

func (c *tConn) Prepare(query string) (driver.Stmt, error) {
	return &tStmt{c: c, q: query}, nil
}

func (c *tConn) ExecContext(ctx context.Context, query string, args []driver.NamedValue) (driver.Result, error) {
	conv := make([]interface{}, len(args))
	for i, a := range args {
		conv[i] = a.Value
	}
	resp, err := c.rt(encodeStmt(query, conv))
	if err != nil {
		return nil, err
	}
	resp = stripResp(resp)
	if len(resp) > 0 && resp[0] == 0x03 {
		return nil, decodeErrFrame(resp)
	}
	lid, aff, err := decodeResult(resp)
	if err != nil {
		return nil, err
	}
	return &tResult{lastID: lid, affected: aff}, nil
}

func (c *tConn) QueryContext(ctx context.Context, query string, args []driver.NamedValue) (driver.Rows, error) {
	conv := make([]interface{}, len(args))
	for i, a := range args {
		conv[i] = a.Value
	}
	resp, err := c.rt(encodeStmt(query, conv))
	if err != nil {
		return nil, err
	}
	resp = stripResp(resp)
	if len(resp) > 0 && resp[0] == 0x03 {
		return nil, decodeErrFrame(resp)
	}
	cols, data, err := decodeRows(resp)
	if err != nil {
		return nil, err
	}
	return &tRows{cols: cols, data: data}, nil
}

func decodeErrFrame(payload []byte) error {
	if len(payload) < 5 {
		return errors.New("remotedb: remote error")
	}
	n := int(binary.LittleEndian.Uint32(payload[1:5]))
	if 5+n > len(payload) {
		n = len(payload) - 5
	}
	return errors.New("remotedb: " + string(payload[5:5+n]))
}

func (s *tResult) LastInsertId() (int64, error) { return s.lastID, nil }
func (s *tResult) RowsAffected() (int64, error) { return s.affected, nil }

func tResult_LastInsertId(r *tResult) (int64, error) { return r.LastInsertId() }
func tResult_RowsAffected(r *tResult) (int64, error) { return r.RowsAffected() }

func (s *tRows) Columns() []string { return s.cols }
func (s *tRows) Close() error      { s.i = len(s.data); return nil }
func (s *tRows) Next(dest []driver.Value) error {
	if s.i >= len(s.data) {
		return io.EOF
	}
	row := s.data[s.i]
	s.i++
	for j := range dest {
		if j < len(row) {
			dest[j] = row[j]
		}
	}
	return nil
}

func (s *tStmt) Close() error  { return nil }
func (s *tStmt) NumInput() int { return -1 }

func (s *tStmt) Exec(args []driver.Value) (driver.Result, error) {
	return s.c.ExecContext(context.Background(), s.q, convNamed(args))
}

func (s *tStmt) Query(args []driver.Value) (driver.Rows, error) {
	return s.c.QueryContext(context.Background(), s.q, convNamed(args))
}

func convNamed(args []driver.Value) []driver.NamedValue {
	out := make([]driver.NamedValue, len(args))
	for i, a := range args {
		out[i] = driver.NamedValue{Value: a}
	}
	return out
}

func (s *tTx) Commit() error   { s.c.inTx = false; _, err := s.c.rt([]byte{frameCommit}); return err }
func (s *tTx) Rollback() error { s.c.inTx = false; _, err := s.c.rt([]byte{frameCommit}); return err }

func (s *wbResult) LastInsertId() (int64, error) { return 0, nil }
func (s *wbResult) RowsAffected() (int64, error) { return 0, nil }

func wbResult_LastInsertId(r *wbResult) (int64, error) { return r.LastInsertId() }
func wbResult_RowsAffected(r *wbResult) (int64, error) { return r.RowsAffected() }

func getenvInt(key string) int {
	v := os.Getenv(key)
	if v == "" {
		return 0
	}
	n, err := strconv.Atoi(v)
	if err != nil {
		return 0
	}
	return n
}
