package cluster

import (
	"bytes"
	"net"
	"testing"
)

// C5-r2 slice: Probe is fire-and-forget per ORIG 0x506280 — sends
// type 0x33 with body target/ID/seq (3x u32 BE), returns the seq, and
// does NOT block reading an ack (the old 3s loop would have consumed the
// follow-up frame written here).
func TestProbeFireAndForgetC5R2(t *testing.T) {
	client, server := net.Pipe()
	defer client.Close()
	defer server.Close()
	n := &Node{conn: client}
	n.id = 5
	type res struct {
		seq uint32
		err error
	}
	ch := make(chan res, 1)
	go func() {
		seq, err := n.Probe(7)
		ch <- res{seq, err}
	}()
	var hdr [4]byte
	if _, err := server.Read(hdr[:]); err != nil {
		t.Fatal(err)
	}
	body := make([]byte, 13)
	if _, err := server.Read(body); err != nil {
		t.Fatal(err)
	}
	r := <-ch
	if r.err != nil {
		t.Fatal(r.err)
	}
	if r.seq != 1 {
		t.Fatalf("seq=%d want 1", r.seq)
	}
	if body[0] != TypeProbe {
		t.Fatalf("type=%x want 0x33", body[0])
	}
	want := []byte{0, 0, 0, 7, 0, 0, 0, 5, 0, 0, 0, 1}
	if !bytes.Equal(body[1:], want) {
		t.Fatalf("body=%v want %v", body[1:], want)
	}
}

// C5-r2 slice: Beat is the ORIG 0x5789c0 last-beat tracker — returns the
// previous global value, stores the new one. First call on zero global
// returns 0.
func TestBeatTrackerC5R2(t *testing.T) {
	lastBeatNano = 0
	if got := Beat(); got != 0 {
		t.Fatalf("first=%d want previous(0)", got)
	}
	if got := Beat(); got <= 0 {
		t.Fatalf("second=%d want previous unixnano", got)
	}
}
