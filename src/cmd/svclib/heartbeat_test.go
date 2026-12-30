package svclib

import (
	"os"
	"strings"
	"testing"
	"time"

	"tx2/internal/logg"
)

// silent-log lane #17: the heartbeat must emit on the TW2_HEARTBEAT_SEC
// cadence with the fields() payload, even when the service is idle.
func TestHeartbeatEmitsOnCadence(t *testing.T) {
	t.Setenv("TW2_HEARTBEAT_SEC", "1")
	dir := t.TempDir()
	file := dir + "/hb.log"
	lg := logg.New("heartbeattest", true, file)
	defer lg.Close()
	Heartbeat(lg, "heartbeattest", func() string { return "k1=v1 k2=2" })
	deadline := time.Now().Add(5 * time.Second)
	for time.Now().Before(deadline) {
		b, err := os.ReadFile(file)
		if err == nil && strings.Contains(string(b), "heartbeat up_s=") &&
			strings.Contains(string(b), "k1=v1 k2=2") {
			return
		}
		time.Sleep(200 * time.Millisecond)
	}
	t.Fatalf("no heartbeat line within 5s (TW2_HEARTBEAT_SEC=1)")
}
