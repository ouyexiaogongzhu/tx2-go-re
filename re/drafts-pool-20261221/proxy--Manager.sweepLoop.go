package server

import "testing"

import (
	"errors"
	"net"
	"sync"

	"tx2/internal/config"
)

import "time"

// sweepInterval / sweepIdleTimeout / sweepMaxIdle: ORIG 硬編碼 30s/60s/180s，非 wire 常數，先接 env
// shortcut：只有 sweep 週期需要調；若日後要按 tunnel 類型分級再拆成 struct config
func sweepInterval() time.Duration {
	return time.Duration(config.EnvInt("TW2_SWEEP_INTERVAL_SEC", 30)) * time.Second
}
func sweepIdleTimeout() time.Duration {
	return time.Duration(config.EnvInt("TW2_SWEEP_IDLE_TIMEOUT_SEC", 60)) * time.Second
}
func sweepMaxIdle() time.Duration {
	return time.Duration(config.EnvInt("TW2_SWEEP_MAX_IDLE_SEC", 180)) * time.Second
}

func (m *Manager) sweepLoop() {
	ticker := time.NewTicker(sweepInterval())
	defer ticker.Stop()

	var deadline int64 // 上輪 sweep 起點（ns），首次為 0
	var expired []*Tunnel

	for {
		select {
		case <-m.done:
			return
		case <-ticker.C:
			now := time.Now().UnixNano()
			if deadline == 0 {
				deadline = now
			}
			m.mu.Lock()
			expired = expired[:0]
			for t := range m.tunnels {
				idle := now - t.lastActive
				if t.Client() == nil && idle <= int64(sweepMaxIdle()) { // draft 語義修正：idle 係 ns int64，Duration 要轉
					continue
				}
				if idle > int64(sweepIdleTimeout()) { // 同上
					expired = append(expired, t)
				}
			}
			m.mu.Unlock()

			for _, t := range expired {
				t.close(errTunnelSwept)
			}
		}
	}
}

func TestSweepLoopKeepsLiveTunnels(t *testing.T) {
	m := &Manager{done: make(chan struct{}), tunnels: map[*Tunnel]struct{}{}}
	now := time.Now().UnixNano()
	live := &Tunnel{lastActive: now}
	idle := &Tunnel{lastActive: now - int64(sweepIdleTimeout()) - 1}
	dead := &Tunnel{lastActive: now - int64(sweepMaxIdle()) - 1}
	m.tunnels[live] = struct{}{}
	m.tunnels[idle] = struct{}{}
	m.tunnels[dead] = struct{}{}

	expired := sweepExpired(m.tunnels, now)
	if len(expired) != 1 || expired[0] != dead {
		t.Fatalf("expired=%v want [%v]", expired, dead)
	}
}

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// 真 Manager/Tunnel 在 tx2/internal/proxy/types.go（Manager.all/byClient/byReq、Tunnel.lastAt/heard），
// 真 sweepLoop 在 tx2/internal/proxy/impl.go:185（pkg 級 sweepEvery=10s）。
// 本 draft 用 tunnels/lastActive/Client()/close() 形，同真欄位唔同，合併時以 proxy 真型重寫。
type Manager struct {
	done    chan struct{}
	tunnels map[*Tunnel]struct{}
	mu      sync.Mutex
}

type Tunnel struct {
	lastActive int64
	client     *net.UDPAddr
}

func (t *Tunnel) Client() *net.UDPAddr { return t.client }
func (t *Tunnel) close(reason error)   { _ = reason }

var errTunnelSwept = errors.New("tunnel swept") // TODO-orphan：ORIG 哨兵常數未還原

// sweepExpired 抽出 sweepLoop 內聯過濾邏輯（test 需要）；閾值語義同 sweepLoop 一致。
func sweepExpired(tunnels map[*Tunnel]struct{}, now int64) []*Tunnel {
	var out []*Tunnel
	for t := range tunnels {
		idle := now - t.lastActive
		if t.Client() == nil && idle <= int64(sweepMaxIdle()) {
			continue
		}
		if idle > int64(sweepIdleTimeout()) {
			out = append(out, t)
		}
	}
	return out
}
