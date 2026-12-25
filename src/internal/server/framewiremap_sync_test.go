package server

// frame-wire-map.json ↔ code sync (2026-12-25, branch fix/bc01-seq-ack).
//
// docs/frame-wire-map.md/.json are an INDEX ("真相在源碼"); this test pins
// the machine-readable json to the code so the two cannot drift:
//
//   - b801.op_names      must equal framelog.go clientOpNames verbatim
//   - 9c01-op.op_names   must equal framelog.go frameNames verbatim
//   - 9c01-ack.ack_rule  must match isAck9c01 probe outcomes
//     (15B + [9c01] + trailer 01 => ack; any other shape => not ack)
//   - non-ack 9c01 classification must render json names via frameOp
//   - bc01/b801 seq_offset strings are the drift reminder; the behavioral
//     pins live in bc01_seq_ack_golden_test.go
//
// The json is located by walking up from the package dir (go test runs
// with CWD = src/internal/server; the repo root holds docs/).

import (
	"encoding/json"
	"fmt"
	"os"
	"path/filepath"
	"reflect"
	"testing"
)

type wireMapAckRule struct {
	Length  int    `json:"length"`
	Prefix  string `json:"prefix"`
	Trailer int    `json:"trailer"`
}

type wireMapEntry struct {
	Prefix     string            `json:"prefix"`
	Dir        string            `json:"dir"`
	Layout     string            `json:"layout"`
	SeqOffset  string            `json:"seq_offset"`
	AckShape   string            `json:"ack_shape"`
	AckRule    *wireMapAckRule   `json:"ack_rule"`
	OpNames    map[string]string `json:"op_names"`
	GoldenSeen string            `json:"golden_seen"`
	Evidence   string            `json:"evidence"`
}

type wireMapFile struct {
	Note      string         `json:"note"`
	Envelopes []wireMapEntry `json:"envelopes"`
}

func wireMapPath(t *testing.T) string {
	t.Helper()
	dir, err := os.Getwd()
	if err != nil {
		t.Fatalf("getwd: %v", err)
	}
	for i := 0; i < 8; i++ {
		p := filepath.Join(dir, "docs", "frame-wire-map.json")
		if _, err := os.Stat(p); err == nil {
			return p
		}
		parent := filepath.Dir(dir)
		if parent == dir {
			break
		}
		dir = parent
	}
	t.Fatal("docs/frame-wire-map.json not found above the package dir")
	return ""
}

func namedHexNames(m map[byte]string) map[string]string {
	out := make(map[string]string, len(m))
	for k, v := range m {
		out[fmt.Sprintf("0x%02x", k)] = v
	}
	return out
}

func TestFrameWireMapSyncWithCode(t *testing.T) {
	raw, err := os.ReadFile(wireMapPath(t))
	if err != nil {
		t.Fatalf("read frame-wire-map.json: %v", err)
	}
	var wm wireMapFile
	if err := json.Unmarshal(raw, &wm); err != nil {
		t.Fatalf("parse frame-wire-map.json: %v", err)
	}
	if len(wm.Envelopes) == 0 {
		t.Fatal("frame-wire-map.json: no envelopes")
	}
	byName := make(map[string]wireMapEntry, len(wm.Envelopes))
	for _, e := range wm.Envelopes {
		byName[e.Prefix] = e
	}

	// op_names must be verbatim copies of the in-code maps.
	if got, want := byName["b801"].OpNames, namedHexNames(clientOpNames); !reflect.DeepEqual(got, want) {
		t.Fatalf("b801.op_names drifted from clientOpNames:\n json=%v\n code=%v", got, want)
	}
	if got, want := byName["9c01-op"].OpNames, namedHexNames(frameNames); !reflect.DeepEqual(got, want) {
		t.Fatalf("9c01-op.op_names drifted from frameNames:\n json=%v\n code=%v", got, want)
	}

	// ack_rule must match isAck9c01 behavior.
	ar := byName["9c01-ack"].AckRule
	if ar == nil {
		t.Fatal("9c01-ack.ack_rule missing in frame-wire-map.json")
	}
	if ar.Length != 15 || ar.Prefix != "9c01" || ar.Trailer != 1 {
		t.Fatalf("ack_rule %+v must say {15, 9c01, trailer 1} (isAck9c01 shape)", ar)
	}
	good := make([]byte, 15)
	good[0], good[1], good[14] = 0x9c, 0x01, 0x01
	badTail := append([]byte{}, good...)
	badTail[14] = 0x02
	tooLong := make([]byte, 16)
	tooLong[0], tooLong[1], tooLong[14] = 0x9c, 0x01, 0x01
	if !isAck9c01(good) {
		t.Fatal("isAck9c01(15B trailer=01) = false, json ack_rule says this is the ack shape")
	}
	if isAck9c01(badTail) {
		t.Fatal("isAck9c01(15B trailer=02) = true, json ack_rule pins trailer=01 only")
	}
	if isAck9c01(tooLong) {
		t.Fatal("isAck9c01(16B) = true, json ack_rule pins len==15 only")
	}

	// non-ack 9c01 inner-op classification must render the json names.
	op := make([]byte, 16)
	op[0], op[1], op[6] = 0x9c, 0x01, 0x0a
	name := byName["9c01-op"].OpNames["0x0a"]
	if want := fmt.Sprintf("0x9c01/0x0a(%s)", name); frameOp(op) != want {
		t.Fatalf("frameOp(9c01/0x0a) = %q, want %q (json name %q)", frameOp(op), want, name)
	}
	op[6] = 0x0c
	name = byName["9c01-op"].OpNames["0x0c"]
	if want := fmt.Sprintf("0x9c01/0x0c(%s)", name); frameOp(op) != want {
		t.Fatalf("frameOp(9c01/0x0c) = %q, want %q (json name %q)", frameOp(op), want, name)
	}

	// seq-offset drift reminders (behavior pinned in bc01_seq_ack_golden_test).
	if byName["bc01"].SeqOffset != "inner[0:4]" {
		t.Fatalf("bc01.seq_offset = %q, want inner[0:4] (onB8Channel BC01-SEQ FIX)", byName["bc01"].SeqOffset)
	}
	if byName["b801"].SeqOffset != "inner[len-4:]" {
		t.Fatalf("b801.seq_offset = %q, want inner[len-4:] (onB8Channel tail seq)", byName["b801"].SeqOffset)
	}
}
