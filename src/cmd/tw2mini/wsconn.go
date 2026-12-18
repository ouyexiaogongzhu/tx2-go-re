// wsConn wraps a websocket/TCP connection with a once-only Close, ported from
// tw2mini main.(*wsConn).Close @0x881e80 (tw2mini.exe, binary 4f96ff56…).
//
// Binary layout: the underlying connection interface occupies the first two
// words (itype @0x00, data @0x08), a sync.Mutex sits @0x18 and a `closed`
// byte @0x20. Close() takes the mutex; if the connection was already closed
// it releases the lock and returns, otherwise it sets the flag, releases the
// lock, then closes the underlying connection (so Close is idempotent and the
// underlying Close runs outside the lock).
package main

import (
	"net"
	"sync"
)

type wsConn struct {
	conn   net.Conn
	mu     sync.Mutex
	closed bool
}

// newWSConn wraps an established connection.
func newWSConn(c net.Conn) *wsConn { return &wsConn{conn: c} }

// Close shuts the underlying connection exactly once.
func (c *wsConn) Close() error {
	c.mu.Lock()
	if c.closed {
		c.mu.Unlock()
		return nil
	}
	c.closed = true
	c.mu.Unlock()
	return c.conn.Close()
}