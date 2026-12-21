package matrix_test

import (
	"net"
	"strconv"
	"testing"
	"time"

	"tx2/tools/matrix"
)

func startMock(t *testing.T, idleMS int) *matrix.MockListener {
	t.Helper()
	gate, err := net.ResolveUDPAddr("udp4", "127.0.0.1:0")
	if err != nil {
		t.Fatal(err)
	}
	base, err := net.ResolveUDPAddr("udp4", "127.0.0.1:0")
	if err != nil {
		t.Fatal(err)
	}
	m := &matrix.MockListener{GateAddr: gate, BaseAddr: base, IdleMS: idleMS}
	if err := m.Start(); err != nil {
		t.Fatal(err)
	}
	t.Cleanup(m.Close)
	time.Sleep(20 * time.Millisecond)
	return m
}

func TestScenarioAuthOK(t *testing.T) {
	m := startMock(t, 60_000)
	f, err := matrix.LoadScenarios()
	if err != nil {
		t.Fatal(err)
	}
	target := net.JoinHostPort("127.0.0.1", itoa(m.GateAddr.Port))
	r := &matrix.Runner{Target: target, File: f}
	res, err := r.RunScenario("auth-ok")
	if err != nil {
		t.Fatal(err)
	}
	if len(res.Sent) < 2 {
		t.Fatalf("sent %d frames, want >=2", len(res.Sent))
	}
	if res.Sent[0][0] != 0xa1 {
		t.Fatalf("first send not a1: %02x", res.Sent[0][0])
	}
}

func TestScenarioSelectRepeat(t *testing.T) {
	m := startMock(t, 60_000)
	f, err := matrix.LoadScenarios()
	if err != nil {
		t.Fatal(err)
	}
	target := net.JoinHostPort("127.0.0.1", itoa(m.GateAddr.Port))
	r := &matrix.Runner{Target: target, File: f}
	_, err = r.RunScenario("select-repeat")
	if err != nil {
		t.Fatal(err)
	}
}

func TestScenarioIdleSessionSweep(t *testing.T) {
	m := startMock(t, 300)
	f, err := matrix.LoadScenarios()
	if err != nil {
		t.Fatal(err)
	}
	target := net.JoinHostPort("127.0.0.1", itoa(m.GateAddr.Port))
	r := &matrix.Runner{Target: target, File: f}
	_, err = r.RunScenario("idle-session-sweep")
	if err != nil {
		t.Fatal(err)
	}
}

func TestTodoScenarioRejected(t *testing.T) {
	f, err := matrix.LoadScenarios()
	if err != nil {
		t.Fatal(err)
	}
	r := &matrix.Runner{Target: "127.0.0.1:9", File: f}
	_, err = r.RunScenario("auth-bad-pwd")
	if err == nil {
		t.Fatal("expected TODO error")
	}
}

func itoa(p int) string {
	return strconv.Itoa(p)
}