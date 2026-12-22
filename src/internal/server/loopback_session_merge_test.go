package server

import (
	"net"
	"testing"
	"time"
)

// loopback-session-merge: 真機 tw2.exe 與 gate 同機（235 桌面實測
// 2026-12-22 15:27，帳 minibot 卡登入）——a1 從 127.0.0.1 進、base 包源址
// 是本機 LAN IP（同一 wildcard socket），兩個 key 兩條 session →
// baseapp login account="" → charlist 永不發 → 客戶端卡登入界面。
// 修復後：同 port + loopback↔本機位址 別名 → 合併進 login session。
func loopbackMergePeer(t *testing.T) *net.UDPAddr {
	t.Helper()
	addrs, err := net.InterfaceAddrs()
	if err != nil {
		t.Skipf("InterfaceAddrs: %v", err)
	}
	for _, ad := range addrs {
		if ipn, ok := ad.(*net.IPNet); ok && !ipn.IP.IsLoopback() && ipn.IP.To4() != nil {
			return &net.UDPAddr{IP: ipn.IP, Port: 42785}
		}
	}
	t.Skip("no non-loopback IPv4 address")
	return nil
}

func TestLoopbackSessionMergeBaseAfterLogin(t *testing.T) {
	s := New(nil, nil)
	lan := loopbackMergePeer(t)
	loop := &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: lan.Port}

	// login a1 from loopback
	a1 := []byte{0xa1, 0x00, 0x00, 0x93}
	s.handleDatagram("login", loop, a1)
	loginSess := s.sessions[loop.String()]
	if loginSess == nil {
		t.Fatalf("login session not created for %s", loop)
	}
	loginSess.Account = "minibot"
	loginSess.LastSeen = time.Now()

	// base packet from LAN alias, same socket/port
	base := []byte{0x01, 0x00, 0x00, 0x08, 0x00, 0x00, 0x00, 0x00}
	s.handleDatagram("base", lan, base)

	merged := s.sessions[lan.String()]
	if merged == nil {
		t.Fatalf("base session not registered under %s", lan)
	}
	if merged != loginSess {
		t.Fatalf("base packet created a NEW session (account split): got %+v want login session", merged)
	}
	if merged.Account != "minibot" {
		t.Fatalf("merged session lost account: %q", merged.Account)
	}
	if merged.BasePeer == nil || merged.BasePeer.String() != lan.String() {
		t.Fatalf("tunnel not bound to base peer: %v", merged.BasePeer)
	}
}

func TestLoopbackSessionMergeNoCrossPort(t *testing.T) {
	s := New(nil, nil)
	lan := loopbackMergePeer(t)
	loop := &net.UDPAddr{IP: net.IPv4(127, 0, 0, 1), Port: lan.Port}
	other := &net.UDPAddr{IP: lan.IP, Port: lan.Port + 1}

	a1 := []byte{0xa1, 0x00, 0x00, 0x93}
	s.handleDatagram("login", loop, a1)
	if sess := s.sessions[loop.String()]; sess != nil {
		sess.Account = "minibot"
		sess.LastSeen = time.Now()
	}

	base := []byte{0x01, 0x00}
	s.handleDatagram("base", other, base)

	if m := s.sessions[other.String()]; m == nil || m == s.sessions[loop.String()] {
		t.Fatalf("different-port peer must NOT merge into login session")
	}
}
