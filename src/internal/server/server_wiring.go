// server_wiring.go — G5/G6/G7/G8/G9/G12 wiring entry point.
//
// server_core.go (Start) and server_login.go (onLoginPacketLocked /
// selectCharacter) are mainline-owned; this file exposes the single hook
// mainline calls:
//
//	Start():            s.ZwordPortWiring()
//	gmMux():            s.GMExtraRoutes(m)
//	onLoginPacketLocked: if !s.actCodeGateCheck(sess, acct, actCodeFromLoginTail(lr.Tail)) { return }
//
// ZwordPortWiring starts the authoritative world clock (G6), builds the
// actcode gate manager (G8), and lazily spawns world props (G7) on the
// first tick so ferries/dak/stalls/traders exist before players click.
package server

import (
	"net/http"
	"sync"

	"tx2/internal/config"
)

var zwordWiringOnce sync.Once

// ZwordPortWiring is the mainline hook (see file header).
func (s *Server) ZwordPortWiring() {
	zwordWiringOnce.Do(func() {
		s.startWorldClock()
		s.InitActCodeGate()
		// G7: spawn world props for every owned space up front (the binary
		// spawns ferries/dak/stalls at space boot).
		for _, sp := range s.ownSpaces {
			s.ensureWorldPropsSpawned(sp)
		}
		// G12: log the zone roster this process serves.
		zones := LoadZones()
		slog.Printf("zones: %d loaded (server.ini=%s); own spaces=%v", len(zones), zonesPath(), s.ownSpaces)
		if no := config.EnvInt("TW2_ZONE", 0); no > 0 {
			if login, base, ok := zonePortsEnv(no); ok {
				slog.Printf("zone %d: login=%s base=%s (export via TW2_LOGIN_ADDR/TW2_BASE_ADDR)", no, login, base)
			}
		}
		// G9: mount the binary-parity GM endpoints onto the live HTTP mux
		// (gmMux is mainline-owned; the once-guard makes double-mounting safe).
		if s.httpSrv != nil {
			if m, ok := s.httpSrv.Handler.(*http.ServeMux); ok {
				s.GMExtraRoutes(m)
			}
		}
	})
}

// EnsureWorldPropsForSpace is the lazy spawn hook for enter-world paths
// outside ZwordPortWiring (idempotent).
func (s *Server) EnsureWorldPropsForSpace(space uint32) {
	s.ensureWorldPropsSpawned(space)
}
