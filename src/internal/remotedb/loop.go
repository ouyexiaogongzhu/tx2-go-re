// remotedb acceptLoop/roundTrip — the two genuinely-MISSING symbols from
// the parity HOT worklist (docs/parity-report.md). Ported from:
//
//	remotedb.(*Server).acceptLoop  0x538520
//	remotedb.roundTrip             0x537a40
//
// ORIG acceptLoop: defer wg.Done; loop { conn, err := ln.Accept(); if err
// != nil { select on closed chan → return; else log + return }; if TCPConn
// → SetNoDelay(true); id := ++nextConn (s+0x78) and ++statClients (s+0xa0);
// if log on → logf Sprintf(g_7dfff8 len 0x1c, id, conn.RemoteAddr); lock
// connsMu (s+0x30); conns[id] = conn (mapassign_fast64 g_79e860); unlock;
// wg.Add(1); go func(){ defer wg.Done(); serve(conn) }() (acceptLoop.func2
// 0x538900: serve(*(v4+8),*(v4+0x10),*(v4+0x18),*(v4+0x20)) = the captured
// conn).
//
// ORIG roundTrip(c frameRW, tag byte, payload []byte): frame = [tag][payload]
// (makeslice len+1, payload appended after the tag byte); cluster.WriteFrame
// (conn iface conv g_7a30e0, frame) != 0 → false; cluster.ReadFrame
// (g_7a2f60) → (buf, err); err != nil → false; buf empty → Errorf(g_7da047
// len 0x16) → false; else return buf[0] != 0.
package remotedb

import (
	"encoding/binary"
	"errors"
	"fmt"
	"io"
	"net"

	"tx2/internal/cluster"
)

// serveConn is the per-connection frame loop ORIG acceptLoop.func2 spawns
// via serve(conn): read [u32 LE len][payload], handleFrame, write back.
// Same wire as the existing dispatch() but keyed on the acceptLoop id.
func (s *Server) serveConn(nc net.Conn, id uint64) {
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

// errEmptyFrame mirrors the ORIG Errorf(g_7da047, 0x16) empty-response
// error (22-byte message; exact ORIG text not recovered — placeholder).
var errEmptyFrame = errors.New("remotedb: empty response frame")

// acceptLoop runs the listener accept loop until the listener dies or the
// server closes (ORIG 0x538520).
func (s *Server) acceptLoop() {
	s.wg.Add(1)
	defer s.wg.Done()
	for {
		conn, err := s.ln.Accept()
		if err != nil {
			select {
			case <-s.closed:
				return
			default:
			}
			if s.log != nil {
				s.log.Info(fmt.Sprintf("remotedb: accept failed: %v", err))
			}
			return
		}
		if tc, ok := conn.(*net.TCPConn); ok {
			_ = tc.SetNoDelay(true)
		}
		s.mu.Lock()
		s.nextConn++
		id := s.nextConn
		s.mu.Unlock()
		s.statClients++
		if s.log != nil {
			s.log.Info(fmt.Sprintf("remotedb: conn #%d from %s", id, conn.RemoteAddr()))
		}
		s.connsMu.Lock()
		s.conns[id] = conn
		s.connsMu.Unlock()
		s.wg.Add(1)
		go func(c net.Conn, cid uint64) {
			defer s.wg.Done()
			s.serveConn(c, cid)
		}(conn, id)
	}
}

// roundTrip writes one tagged frame and reads the response, returning the
// response's leading status byte (ORIG 0x537a40).
func roundTrip(c net.Conn, tag byte, payload []byte) (bool, error) {
	frame := make([]byte, 0, len(payload)+1)
	frame = append(frame, tag)
	frame = append(frame, payload...)
	if err := cluster.WriteFrame(c, frame); err != nil {
		return false, err
	}
	buf, err := cluster.ReadFrame(c)
	if err != nil {
		return false, err
	}
	if len(buf) == 0 {
		return false, errEmptyFrame
	}
	return buf[0] != 0, nil
}
