package diffgate

import (
	"strings"
	"testing"
)

const sampleSend = `2026-12-21T11:21:40.385 INFO gate 发 clientInterface(b801) 26B → 127.0.0.1:37311
2026-12-21T11:21:40.385 INFO gate 发 clientInterface(b801) (26B)
2026-12-21T11:21:40.385 INFO gate     9c 01 84 b1 06 b1 e5 00 08 02 00 00 00 71 01 00
2026-12-21T11:21:40.385 INFO gate     00 37 06 00 00 43 68 61 72 01
`

const sampleRecv = `2026-12-21T11:23:47.157 INFO gate 收 Login 包 127.0.0.1:38060 len=163
2026-12-21T11:23:47.157 INFO gate 收包原文 (163B)
2026-12-21T11:23:47.157 INFO gate     a1 00 00 93 39 30 00 00 00 00 26 70 72 6f 62 65
2026-12-21T11:23:47.157 INFO gate     61 00 00 00
`

func TestParseLog_send(t *testing.T) {
	frames, err := ParseLog(strings.NewReader(sampleSend))
	if err != nil {
		t.Fatal(err)
	}
	if len(frames) != 1 {
		t.Fatalf("got %d frames, want 1", len(frames))
	}
	f := frames[0]
	if f.Dir != DirSend {
		t.Fatalf("dir %q", f.Dir)
	}
	if len(f.Bytes) != 26 {
		t.Fatalf("len %d", len(f.Bytes))
	}
	if f.Bytes[0] != 0x9c || f.Bytes[1] != 0x01 {
		t.Fatalf("opcode %02x%02x", f.Bytes[0], f.Bytes[1])
	}
}

func TestParseLog_recv(t *testing.T) {
	frames, err := ParseLog(strings.NewReader(sampleRecv))
	if err != nil {
		t.Fatal(err)
	}
	if len(frames) != 1 {
		t.Fatalf("got %d frames, want 1", len(frames))
	}
	if frames[0].Dir != DirRecv {
		t.Fatalf("dir %q", frames[0].Dir)
	}
	if frames[0].Label != "Login 包" {
		t.Fatalf("label %q", frames[0].Label)
	}
}

func TestParseLog_missingFrameBetweenHeaders(t *testing.T) {
	// Only first of two sends has hex; second send is truncated — tolerate.
	log := sampleSend + `2026-12-21T11:21:41.851 INFO gate 发 clientInterface(b801) 10B → 127.0.0.1:33045
2026-12-21T11:21:41.852 INFO gate 发 clientInterface(b801) (10B)
`
	frames, err := ParseLog(strings.NewReader(log))
	if err != nil {
		t.Fatal(err)
	}
	if len(frames) != 1 {
		t.Fatalf("got %d frames, want 1 (drop header-only tail)", len(frames))
	}
}

func TestParseLog_outOfOrderNoise(t *testing.T) {
	log := `2026-12-21T11:21:40.377 INFO gate 建立會話 tag=x
2026-12-21T11:21:40.385 INFO gate     9c 01 84 b1
2026-12-21T11:21:40.385 INFO gate 发 clientInterface(b801) (26B)
2026-12-21T11:21:40.385 INFO gate     06 b1 e5 00 08 02 00 00 00 71 01 00
`
	frames, err := ParseLog(strings.NewReader(log))
	if err != nil {
		t.Fatal(err)
	}
	// Orphan hex before header is skipped; frame from header+second hex block only.
	if len(frames) != 1 {
		t.Fatalf("got %d frames", len(frames))
	}
	if len(frames[0].Bytes) != 12 {
		t.Fatalf("len %d", len(frames[0].Bytes))
	}
}