package server

// framelog record-atomicity (tools debt 2026-12-27): each frame record
// (title line + (NB) trigger line + hex block) used to be emitted as one
// Infof per line, so concurrent goroutines interleaved records and
// family_parity assembled forged frames from mixed hex lines (fake
// 9c01|05|63). The record must go out in one WriteBlock: contiguity and
// per-goroutine byte purity asserted here, mirroring family_parity's block
// parser. LOG ONLY.

import (
	"fmt"
	"os"
	"path/filepath"
	"regexp"
	"strconv"
	"strings"
	"sync"
	"testing"

	"tx2/internal/logg"
)

var (
	atomicTriggerRe = regexp.MustCompile(`INFO framelog .* \((\d+)B\)$`)
	atomicHexRe     = regexp.MustCompile(`INFO framelog\s+((?:[0-9a-f]{2} )*[0-9a-f]{2})$`)
	atomicHeaderRe  = regexp.MustCompile(`^\S+ INFO framelog `)
)

func TestFrameLogRecordAtomicConcurrent(t *testing.T) {
	dir := t.TempDir()
	log := logg.NewFrame(filepath.Join(dir, "framelog-conc.log"))

	const perG = 400
	// Tagged byte fills: any mixed buffer fails the tag check. 99B spans 7
	// hex lines — wide interleave window.
	pktA := make([]byte, 99)
	pktB := make([]byte, 64)
	for i := range pktA {
		pktA[i] = 0xa1
	}
	for i := range pktB {
		pktB[i] = 0xb2
	}

	var wg sync.WaitGroup
	wg.Add(2)
	go func(pkt []byte) {
		defer wg.Done()
		for i := 0; i < perG; i++ {
			pfx := fmt.Sprintf("sid=t1 n=%d dir=tx origin=synth mode=gate ", i)
			logTxFramePfx(log, pfx, "peerA", pkt)
		}
	}(pktA)
	go func(pkt []byte) {
		defer wg.Done()
		for i := 0; i < perG; i++ {
			pfx := fmt.Sprintf("sid=t2 n=%d dir=tx origin=synth mode=gate ", i)
			logTxFramePfx(log, pfx, "peerB", pkt)
		}
	}(pktB)
	wg.Wait()
	log.Close()

	b, err := os.ReadFile(filepath.Join(dir, "framelog-conc.log"))
	if err != nil {
		t.Fatalf("read log: %v", err)
	}
	lines := strings.Split(strings.TrimSpace(string(b)), "\n")
	if len(lines) == 0 {
		t.Fatal("empty frame log")
	}
	for _, ln := range lines {
		if !atomicHeaderRe.MatchString(ln) {
			t.Fatalf("line lost its INFO framelog header: %q", ln)
		}
	}

	fails := 0
	pending, buf, started := 0, 0, false
	var blockTag byte
	tagFail := func(buf []byte, why string) {
		fails++
		if fails <= 5 {
			t.Logf("interleaved record: %s (len=%d pending=%d)", why, len(buf), pending)
		}
	}
	for _, ln := range lines {
		if m := atomicTriggerRe.FindStringSubmatch(ln); m != nil {
			if started && buf != pending {
				tagFail(nil, "previous block never reached its NB")
			}
			pending, _ = strconv.Atoi(m[1])
			buf, started = 0, true
			continue
		}
		m := atomicHexRe.FindStringSubmatch(ln)
		if m == nil || !started {
			if started {
				tagFail(nil, "non-hex line inside a block: "+ln)
			}
			continue
		}
		for _, f := range strings.Fields(m[1]) {
			v, _ := strconv.ParseUint(f, 16, 8)
			if buf == 0 {
				blockTag = byte(v)
			} else if byte(v) != blockTag {
				tagFail(nil, "mixed frame bytes in one buffer")
			}
			buf++
		}
		if buf >= pending {
			if buf != pending {
				tagFail(nil, "block overran its declared NB")
			}
			started = false
		}
	}
	if started && buf != pending {
		tagFail(nil, "trailing block never reached its NB")
	}
	if fails > 0 {
		t.Fatalf("%d/%d frame records interleaved or forged", fails, perG*2)
	}
}
