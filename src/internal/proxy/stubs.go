// proxy implements the tw2 gate UDP client proxy: one public socket,
// per-request tunnels to backend map servers (TW2_GATE_PROXY=1).
package proxy

import (
	"net"
	"sync/atomic"
	"time"

	"tx2/internal/logg"
)

const (
	tunnelTTL  = 120 * time.Second
	sweepEvery = 10 * time.Second
	maxPacket  = 65536
)

// Listen binds the public UDP socket and starts the router.
func Listen(addr string, log *logg.Logger) (*Manager, error) {
	ua, err := net.ResolveUDPAddr("udp", addr)
	if err != nil {
		return nil, err
	}
	sock, err := net.ListenUDP("udp", ua)
	if err != nil {
		return nil, err
	}
	m := &Manager{
		log:      log,
		sock:     sock,
		byClient: map[string]*Tunnel{},
		byReq:    map[uint32]*Tunnel{},
		all:      map[*Tunnel]struct{}{},
		done:     make(chan struct{}),
	}
	go m.readClients()
	go m.sweepLoop()
	return m, nil
}

// Addr returns the bound public address.
func (s *Manager) Addr() net.Addr {
	if s.sock == nil {
		return nil
	}
	return s.sock.LocalAddr()
}

// BindClient associates a client addr with a request id once its login
// packet reveals the backend.
func (s *Manager) BindClient(client string, reqID uint32, t *Tunnel) {
	s.mu.Lock()
	s.byClient[client] = t
	if reqID != 0 {
		s.byReq[reqID] = t
	}
	s.mu.Unlock()
}

// NewTunnel dials a backend map server and registers the tunnel.
func (s *Manager) NewTunnel(mapAddr string, tag string, space uint32) (*Tunnel, error) {
	ma, err := net.ResolveUDPAddr("udp", mapAddr)
	if err != nil {
		return nil, err
	}
	conn, err := net.DialUDP("udp", nil, ma)
	if err != nil {
		return nil, err
	}
	t := &Tunnel{
		mgr:     s,
		conn:    conn,
		mapAddr: ma,
		tag:     tag,
		space:   space,
		created: time.Now().UnixNano(),
	}
	s.mu.Lock()
	s.all[t] = struct{}{}
	s.mu.Unlock()
	go t.readMap()
	go t.forward()
	atomic.AddInt64(&s.tunnelUp, 1)
	return t, nil
}

// TunnelByTag finds a live tunnel by its tag (client key).
func (s *Manager) TunnelByTag(tag string) (*Tunnel, bool) {
	s.mu.Lock()
	defer s.mu.Unlock()
	for t := range s.all {
		if t.tag == tag {
			return t, true
		}
	}
	return nil, false
}

func addrKey(a *net.UDPAddr) string {
	if a == nil {
		return ""
	}
	return a.IP.String() + ":" + itoa(a.Port)
}

func itoa(n int) string {
	if n == 0 {
		return "0"
	}
	var b [8]byte
	i := len(b)
	for n > 0 {
		i--
		b[i] = byte('0' + n%10)
		n /= 10
	}
	return string(b[i:])
}

// loginRequestID extracts the client request id from a login packet.
// behavior-inferred: request id is the leading u32 LE of the login payload.
func loginRequestID(pkt []byte) uint32 {
	if len(pkt) < 4 {
		return 0
	}
	return uint32(pkt[0]) | uint32(pkt[1])<<8 | uint32(pkt[2])<<16 | uint32(pkt[3])<<24
}

func pktBrief(pkt []byte) string {
	if len(pkt) > 24 {
		pkt = pkt[:24]
	}
	return fmtBrief(pkt)
}

func fmtBrief(b []byte) string {
	const hexd = "0123456789abcdef"
	var sb []byte
	for i, c := range b {
		if i > 0 {
			sb = append(sb, ' ')
		}
		sb = append(sb, hexd[c>>4], hexd[c&0xf])
	}
	return string(sb)
}

// readClients loops the public socket, routing packets to tunnels.
func (s *Manager) readClients() {
	buf := make([]byte, maxPacket)
	for {
		n, addr, err := s.sock.ReadFromUDP(buf)
		if err != nil {
			select {
			case <-s.done:
				return
			default:
				continue
			}
		}
		atomic.AddInt64(&s.pktsIn, 1)
		pkt := append([]byte(nil), buf[:n]...)
		s.route(pkt, addr)
	}
}

// route dispatches one client packet: first sighting creates a tunnel to the
// backend announced by the gateway, later packets follow it.
func (s *Manager) route(pkt []byte, addr *net.UDPAddr) {
	key := addrKey(addr)
	s.mu.Lock()
	t, ok := s.byClient[key]
	s.mu.Unlock()
	if ok && !t.isClosed() {
		t.deliver(pkt, addr)
		return
	}
	// behavior-inferred: unbound first packet — the gate already resolved the
	// backend; without binding info we drop and count as orphan.
	atomic.AddInt64(&s.orphan, 1)
}

// sweepLoop retires idle tunnels.
func (s *Manager) sweepLoop() {
	t := time.NewTicker(sweepEvery)
	defer t.Stop()
	for {
		select {
		case <-s.done:
			return
		case <-t.C:
			now := time.Now().UnixNano()
			s.mu.Lock()
			var dead []*Tunnel
			for x := range s.all {
				if now-atomic.LoadInt64(&x.lastAt) > int64(tunnelTTL) {
					dead = append(dead, x)
				}
			}
			for _, x := range dead {
				delete(s.all, x)
				delete(s.byClient, addrKey(x.client))
			}
			s.mu.Unlock()
			for _, x := range dead {
				x.close()
			}
		}
	}
}

// Close shuts the manager and all tunnels.
func (s *Manager) Close() {
	if !atomic.CompareAndSwapUint32(&s.closed, 0, 1) {
		return
	}
	close(s.done)
	s.mu.Lock()
	all := make([]*Tunnel, 0, len(s.all))
	for t := range s.all {
		all = append(all, t)
	}
	s.all = map[*Tunnel]struct{}{}
	s.mu.Unlock()
	for _, t := range all {
		t.close()
	}
	if s.sock != nil {
		_ = s.sock.Close()
	}
}

// Client returns the tunnel's bound client address.
func (s *Tunnel) Client() *net.UDPAddr {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.client
}

func (s *Tunnel) isClosed() bool { return atomic.LoadUint32(&s.closed) != 0 }

func (s *Tunnel) close() {
	if !atomic.CompareAndSwapUint32(&s.closed, 0, 1) {
		return
	}
	if s.conn != nil {
		_ = s.conn.Close()
	}
}

// deliver hands a client packet to the tunnel and records liveness.
func (s *Tunnel) deliver(pkt []byte, from *net.UDPAddr) {
	s.mu.Lock()
	s.client = from
	s.lastAt = time.Now().UnixNano()
	s.mu.Unlock()
	_, err := s.conn.Write(pkt)
	if err == nil {
		atomic.AddInt64(&s.mgr.tunnelDn, 1)
	}
}

// readMap loops the backend socket forwarding replies to the client.
func (s *Tunnel) readMap() {
	buf := make([]byte, maxPacket)
	for {
		n, _, err := s.conn.ReadFromUDP(buf)
		if err != nil {
			return
		}
		s.mu.Lock()
		client := s.client
		s.lastAt = time.Now().UnixNano()
		s.heard += int64(n)
		s.mu.Unlock()
		if client == nil {
			continue
		}
		_, werr := s.mgr.sock.WriteToUDP(buf[:n], client)
		if werr == nil {
			atomic.AddInt64(&s.mgr.pktsOut, 1)
		}
	}
}

// forward pumps queued client packets to the map backend.
func (s *Tunnel) forward() {
	// behavior-inferred: delivery is synchronous in deliver(); forward exists
	// for batched flushes — nothing to do here.
}
