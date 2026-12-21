package matrix

import (
	"fmt"
	"net"
	"strconv"
	"strings"
	"time"
)

// Runner executes one scenario against a UDP target.
type Runner struct {
	Target string
	File   *ScenarioFile
}

// RunResult captures sent/recv traces for tests.
type RunResult struct {
	Scenario string
	Sent     [][]byte
	Recv     [][]byte
}

// RunScenario executes by id.
func (r *Runner) RunScenario(id string) (*RunResult, error) {
	sc, err := r.File.ByID(id)
	if err != nil {
		return nil, err
	}
	if sc.Status == "todo" {
		return nil, fmt.Errorf("scenario %q is TODO", id)
	}
	if len(sc.Steps) == 0 {
		return nil, fmt.Errorf("scenario %q has no steps", id)
	}
	target := r.Target
	if target == "" {
		target = r.File.Defaults.Target
	}
	gateHost, gatePort, err := splitHostPort(target, 32200)
	if err != nil {
		return nil, err
	}
	basePort := gatePort + 1

	conn, err := net.ListenUDP("udp4", &net.UDPAddr{IP: net.IPv4zero, Port: 0})
	if err != nil {
		return nil, err
	}
	defer conn.Close()

	def := r.File.Defaults
	fr := &Framer{
		Account:    def.Account,
		Password:   def.Password,
		RequestID:  def.RequestID,
		SessionKey: def.SessionKey,
		CharName:   def.CharName,
	}
	gateAddr := &net.UDPAddr{IP: net.ParseIP(gateHost), Port: gatePort}
	baseAddr := &net.UDPAddr{IP: net.ParseIP(gateHost), Port: basePort}

	res := &RunResult{Scenario: id}
	interSendMS := intParam(sc.Params, "inter_send_ms", 50)
	repeat := intParam(sc.Params, "repeat_count", 1)

	for _, step := range sc.Steps {
		switch step.Action {
		case "send":
			if step.Send == nil {
				return nil, fmt.Errorf("send step missing send spec")
			}
			n := step.Send.Repeat
			if n == 0 {
				n = 1
			}
			if sc.ID == "select-repeat" && step.Send.Frame == "base_select_c3" {
				n = repeat
			}
			for i := 0; i < n; i++ {
				pkt, dest, err := r.buildSend(fr, step.Send, gateAddr, baseAddr, def.SessionKey)
				if err != nil {
					return nil, err
				}
				if _, err := conn.WriteToUDP(pkt, dest); err != nil {
					return nil, err
				}
				res.Sent = append(res.Sent, pkt)
				if i+1 < n {
					time.Sleep(time.Duration(interSendMS) * time.Millisecond)
				}
			}
		case "recv":
			if step.Recv == nil {
				return nil, fmt.Errorf("recv step missing recv spec")
			}
			timeout := time.Duration(step.Recv.TimeoutMS) * time.Millisecond
			if timeout == 0 {
				timeout = 1500 * time.Millisecond
			}
			var got [][]byte
			if step.Recv.CollectAll {
				got = drainAll(conn, timeout)
			} else {
				f, err := readOne(conn, timeout)
				if err != nil {
					return nil, err
				}
				got = [][]byte{f}
			}
			res.Recv = append(res.Recv, got...)
			if err := CheckPredicates(step.Recv.Expect, got); err != nil {
				return res, fmt.Errorf("recv expect: %w", err)
			}
		case "wait":
			ms := 0
			if step.Wait != nil {
				ms = step.Wait.MS
			}
			if sc.ID == "idle-session-sweep" && ms == 0 {
				ms = intParam(sc.Params, "wait_after_login_ms", 500)
			}
			time.Sleep(time.Duration(ms) * time.Millisecond)
		default:
			return nil, fmt.Errorf("unknown action %q", step.Action)
		}
	}
	return res, nil
}

func (r *Runner) buildSend(fr *Framer, spec *SendSpec, gate, base *net.UDPAddr, sessionKey uint32) ([]byte, *net.UDPAddr, error) {
	dest := gate
	if strings.EqualFold(spec.To, "base") {
		dest = base
	}
	_ = sessionKey
	switch spec.Frame {
	case "gate_login_a1":
		return fr.GateLoginA1(), dest, nil
	case "base_account_login":
		key := fr.SessionKey
		if key == 0 {
			key = 0x51e55101
		}
		return fr.BaseAccountLogin(key), dest, nil
	case "base_select_c3":
		key := fr.SessionKey
		if key == 0 {
			key = 0x51e55101
		}
		return fr.BaseSelectC3(key), dest, nil
	default:
		return nil, nil, fmt.Errorf("unknown frame %q", spec.Frame)
	}
}

func splitHostPort(addr string, defaultPort int) (string, int, error) {
	if !strings.Contains(addr, ":") {
		return addr, defaultPort, nil
	}
	host, portStr, err := net.SplitHostPort(addr)
	if err != nil {
		return "", 0, err
	}
	port, err := strconv.Atoi(portStr)
	if err != nil {
		return "", 0, err
	}
	return host, port, nil
}

func readOne(conn *net.UDPConn, timeout time.Duration) ([]byte, error) {
	_ = conn.SetReadDeadline(time.Now().Add(timeout))
	buf := make([]byte, 4096)
	n, _, err := conn.ReadFromUDP(buf)
	if err != nil {
		return nil, err
	}
	return append([]byte(nil), buf[:n]...), nil
}

func drainAll(conn *net.UDPConn, window time.Duration) [][]byte {
	deadline := time.Now().Add(window)
	var out [][]byte
	for {
		remain := time.Until(deadline)
		if remain <= 0 {
			break
		}
		_ = conn.SetReadDeadline(time.Now().Add(remain))
		buf := make([]byte, 4096)
		n, _, err := conn.ReadFromUDP(buf)
		if err != nil {
			break
		}
		out = append(out, append([]byte(nil), buf[:n]...))
	}
	return out
}

func intParam(m map[string]any, key string, def int) int {
	if m == nil {
		return def
	}
	v, ok := m[key]
	if !ok {
		return def
	}
	switch t := v.(type) {
	case int:
		return t
	case int64:
		return int(t)
	case float64:
		return int(t)
	default:
		return def
	}
}