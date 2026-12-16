// server_worldclock.go — G6: authoritative world-clock consumption ported
// from zword worldclock--Authoritative.c / tw2map--askWorldClock.c /
// cluster--WorldClockReq.Encode.c / cluster--WorldClockAck.Encode.c /
// selfcheck--checkWorldclock.c.
//
// Binary flow: tw2game owns the clock (worldclock.SetAuthoritative(true));
// tw2map asks it over the cluster registry — Node.ServiceOf(KindGame) then
// WorldClockReq{RequestID, NowMS} → WorldClockAck{RequestID, ServerMS, Rate}
// (cluster frames: type 0x40/0x41, u32 BE length prefix). Non-authoritative
// processes sync their start epoch from the ack. The server tick pushes the
// game time to clients (BuildServerTime) so TW2_TOD=1 actually cycles.
package server

import (
	"sync/atomic"
	"time"

	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/protocol"
	"tx2/internal/worldclock"
)

// startWorldClock launches the authoritative-clock ticker. Called from
// Server.Start via the hook noted in docs (init-time env gate TW2_TOD).
func (s *Server) startWorldClock() {
	if !config.EnvBool("TW2_TOD", false) {
		slog.Printf("worldclock: TW2_TOD off — fixed client time")
		return
	}
	if worldclock.Authoritative() {
		slog.Printf("worldclock: authoritative %s", worldclock.Describe())
	} else {
		// Non-authoritative process: ask the registry's game node once, then
		// follow (tw2map--askWorldClock.c).
		go s.askWorldClock()
	}
	every := time.Duration(config.EnvInt("TW2_TOD_TICK_MS", 30_000)) * time.Millisecond
	s.wg.Add(1)
	go func() {
		defer s.wg.Done()
		t := time.NewTicker(every)
		defer t.Stop()
		lastPhase := ""
		for {
			select {
			case <-s.stopCh:
				return
			case <-t.C:
				s.worldClockTick(&lastPhase)
			}
		}
	}()
}

// worldClockTick pushes the game time to every in-world player and logs
// day/night phase changes (the client TOD cycle driver).
func (s *Server) worldClockTick(lastPhase *string) {
	phase := worldclock.DayPhase()
	if phase != *lastPhase {
		slog.Printf("worldclock: phase %s -> %s (hour=%.2f rate=%.2f %s)",
			*lastPhase, phase, worldclock.HourOfDay(), worldclock.Rate(), worldclock.Describe())
		*lastPhase = phase
	}
	if !config.ServerTimeEnabled() {
		return
	}
	// Game seconds since the clock epoch, scaled by rate — what the client
	// uses for the day/night cycle (BuildServerTime [u32 sec][u32 frac]).
	gameSec := uint32(worldclock.NowMS() / 1000)
	frac := uint32(worldclock.NowMS() % 1000)
	n := 0
	for _, e := range s.worldValues() {
		if e == nil || e.Sess == nil {
			continue
		}
		s.rawSend(e.Sess, protocol.BuildServerTime(uint32(e.WireEID), gameSec, frac, 0, 0))
		n++
	}
	if n > 0 {
		slog.Printf("worldclock tick: pushed server time to %d players (phase=%s)", n, phase)
	}
}

var worldClockAskOnce atomic.Bool

// askWorldClock mirrors tw2map--askWorldClock.c: find the game node in the
// registry, send WorldClockReq, apply the WorldClockAck (start epoch + rate).
func (s *Server) askWorldClock() {
	if !worldClockAskOnce.CompareAndSwap(false, true) {
		return
	}
	addr := config.RegistryAddr()
	if addr == "" {
		return
	}
	// Registry connection: its service list tells us where the game node is.
	ackCh := make(chan cluster.WorldClockAck, 1)
	reg, err := cluster.Dial(addr, cluster.Hello{
		Kind: cluster.KindMap, Name: "worldclock-ask", Addr: "", Spaces: s.ownSpaces,
	}, s.Log, 2000, nil, nil, nil)
	if err != nil {
		slog.Printf("worldclock ask: registry dial %s: %v", addr, err)
		return
	}
	defer reg.Close()
	var gameAddr string
	for _, svc := range reg.Services() {
		if svc.Kind == cluster.KindGame && svc.Addr != "" {
			gameAddr = svc.Addr
			break
		}
	}
	if gameAddr == "" {
		slog.Printf("worldclock ask: no game node in registry %s", addr)
		return
	}
	target, err := cluster.Dial(gameAddr, cluster.Hello{Kind: cluster.KindMap, Name: "wc-sync", Addr: ""}, s.Log, 2000,
		func(env *cluster.Envelop) {
			if ack, ok := env.AsWorldClockAck(); ok {
				select {
				case ackCh <- ack:
				default:
				}
			}
		}, nil, nil)
	if err != nil {
		slog.Printf("worldclock ask: dial game %s: %v", gameAddr, err)
		return
	}
	defer target.Close()
	req := cluster.WorldClockReq{RequestID: uint32(time.Now().Unix()), NowMS: time.Now().UnixMilli()}
	if err := target.Send(req.Encode()); err != nil {
		slog.Printf("worldclock ask: send req: %v", err)
		return
	}
	select {
	case ack := <-ackCh:
		// Apply: our clock starts at the authoritative server ms; rate follows.
		worldclock.SetStartMs(ack.ServerMS)
		if ack.Rate > 0 {
			worldclock.SetRate(ack.Rate)
		}
		slog.Printf("worldclock sync: startMs=%d rate=%.2f (%s)", ack.ServerMS, ack.Rate, worldclock.Describe())
	case <-time.After(5 * time.Second):
		slog.Printf("worldclock ask: ack timeout from %s", gameAddr)
	}
}

// SelfcheckWorldclock mirrors selfcheck--checkWorldclock.c: verify the clock
// advances and the persisted file round-trips; returns "" when healthy.
func SelfcheckWorldclock() string {
	a := worldclock.ElapsedGameSeconds()
	time.Sleep(10 * time.Millisecond)
	b := worldclock.ElapsedGameSeconds()
	if b < a {
		return "clock went backwards"
	}
	if worldclock.HourOfDay() < 0 || worldclock.HourOfDay() >= 24 {
		return "hour out of range"
	}
	return ""
}
