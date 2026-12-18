package main

import (
	"net"
	"sync"
	"testing"
)

// closeCountConn records how many times Close was called on the underlying conn.
type closeCountConn struct {
	net.Conn
	mu    sync.Mutex
	close int
}

func (c *closeCountConn) Close() error {
	c.mu.Lock()
	c.close++
	c.mu.Unlock()
	if c.Conn != nil {
		return c.Conn.Close()
	}
	return nil
}

func (c *closeCountConn) closes() int {
	c.mu.Lock()
	defer c.mu.Unlock()
	return c.close
}

// TestWSConnCloseOnce pins main.(*wsConn).Close @0x881e80 (tw2mini.exe):
// the first Close closes the underlying conn exactly once; subsequent Closes
// are no-ops returning nil (mutex-guarded `closed` flag).
func TestWSConnCloseOnce(t *testing.T) {
	a, b := net.Pipe()
	defer b.Close()
	under := &closeCountConn{Conn: a}
	c := newWSConn(under)

	if err := c.Close(); err != nil {
		t.Fatalf("first Close: %v", err)
	}
	if got := under.closes(); got != 1 {
		t.Fatalf("underlying Close calls = %d, want 1", got)
	}
	// second + third Close: no-op, nil error, underlying not touched again.
	for i := 0; i < 2; i++ {
		if err := c.Close(); err != nil {
			t.Fatalf("repeat Close %d: %v", i, err)
		}
	}
	if got := under.closes(); got != 1 {
		t.Fatalf("underlying Close calls after repeats = %d, want 1", got)
	}
	if !c.closed {
		t.Fatal("closed flag not set")
	}
}

// TestWSConnCloseConcurrent: hammering Close from many goroutines still closes
// the underlying conn exactly once (the mutex+flag guard).
func TestWSConnCloseConcurrent(t *testing.T) {
	a, b := net.Pipe()
	defer b.Close()
	under := &closeCountConn{Conn: a}
	c := newWSConn(under)

	var wg sync.WaitGroup
	for i := 0; i < 32; i++ {
		wg.Add(1)
		go func() { defer wg.Done(); _ = c.Close() }()
	}
	wg.Wait()
	if got := under.closes(); got != 1 {
		t.Fatalf("underlying Close calls = %d, want 1", got)
	}
}