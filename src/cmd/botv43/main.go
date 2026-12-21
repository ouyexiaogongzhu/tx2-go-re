// botv43 — m0v43 full-flow bot verification driver.
//
// login -> createRole(江南·流雲渡) -> charlist refresh -> select ->
// world entry burst -> hold >=30s with move heartbeat.
// Pure client-side driver over internal/miniclient (no server changes).
// Wire-frame ground truth comes from the gate framelog (log/gate.log).
package main

import (
	"encoding/hex"
	"encoding/json"
	"flag"
	"fmt"
	"os"
	"path/filepath"
	"net"
	"strings"
	"sync"
	"time"

	"tx2/internal/miniclient"
)

func fail(format string, args ...any) {
	fmt.Printf("FATAL "+format+"\n", args...)
	os.Exit(2)
}

func main() {
	host := flag.String("host", "127.0.0.1", "gate host")
	port := flag.Int("port", 32200, "gate login UDP port")
	acct := flag.String("account", "botv43", "account")
	pwd := flag.String("password", "probe12", "password")
	charName := flag.String("char", "江南·流雲渡", "character name")
	hold := flag.Duration("hold", 32*time.Second, "post-entry hold duration")
	replayFile := flag.String("replay", "", "golden capture to replay (capture/golden/*.json — gate-4)")
	flag.Parse()

	fmt.Printf("BOT start %s t=%s host=%s:%d account=%s char=%q hold=%s replay=%q\n",
		os.Getenv("BOT_TAG"), time.Now().Format("15:04:05.000"), *host, *port, *acct, *charName, *hold, *replayFile)

	var mu sync.Mutex
	seenChar := make(chan struct{}, 1)
	spawns := 0
	errs := []string{}
	enterAt := time.Time{}
	px, py, pz := 1158.0, 14.5, 180.0 // fallback (zone-3 monster tick area)

	s := miniclient.New(*host, *port, *acct, *pwd)
	if s == nil {
		fail("miniclient.New returned nil")
	}
	done := make(chan struct{})
	go func() {
		defer close(done)
		for ev := range s.Events() {
			a, _ := ev["a"].(string)
			mu.Lock()
			switch a {
			case "spawn":
				spawns++
			case "spawnself":
				if v, ok := ev["x"].(float64); ok {
					px = v
				}
				if v, ok := ev["y"].(float64); ok {
					py = v
				}
				if v, ok := ev["z"].(float64); ok {
					pz = v
				}
			case "charlist":
				if chars, ok := ev["chars"].([]map[string]any); ok {
					for _, c := range chars {
						if n, _ := c["name"].(string); n == *charName {
							select {
							case seenChar <- struct{}{}:
							default:
							}
						}
					}
				}
			case "error":
				errs = append(errs, fmt.Sprint(ev["id"]))
			case "enterworld":
				enterAt = time.Now()
			}
			mu.Unlock()
			fmt.Printf("EV %s a=%s %v\n", time.Now().Format("15:04:05.000"), a, ev)
		}
	}()
	go s.Run()

	// gate-4: golden replay mode — read capture/golden/*.json and fire the
	// captured business-channel (b8/bc) frames verbatim over the live
	// miniclient bootstrap, then assert the capture's expect list. Bot's
	// own self-consistent flow (create→select) can't catch dialect drift:
	// it speaks the same dialect as the server, so both can be wrong
	// together; the golden frames speak the REAL client's dialect.
	if *replayFile != "" {
		replayGolden(*host, *port, *replayFile) // exits the process
	}

	// 1. wait for charlist stage
	deadline := time.Now().Add(20 * time.Second)
	for s.Stage() != "charlist" && time.Now().Before(deadline) {
		time.Sleep(200 * time.Millisecond)
	}
	if s.Stage() != "charlist" {
		fail("no charlist stage; stage=%s", s.Stage())
	}
	fmt.Printf("BOT %s stage=charlist\n", time.Now().Format("15:04:05.000"))

	// 2. createRole over the wire
	if err := s.SendCreate(*charName, 1, 1); err != nil {
		fail("sendcreate: %v", err)
	}
	fmt.Printf("BOT %s create sent\n", time.Now().Format("15:04:05.000"))

	select {
	case <-seenChar:
		fmt.Printf("BOT %s char visible in charlist\n", time.Now().Format("15:04:05.000"))
	case <-time.After(8 * time.Second):
		fmt.Printf("BOT %s char not in list yet — resend create once (duplicate-tolerant)\n", time.Now().Format("15:04:05.000"))
		_ = s.SendCreate(*charName, 1, 1)
		select {
		case <-seenChar:
		case <-time.After(4 * time.Second):
			fmt.Printf("BOT %s WARN char still not in list — selecting anyway\n", time.Now().Format("15:04:05.000"))
		}
	}

	// 3. select character
	if err := s.SendSelect(*charName); err != nil {
		fail("sendselect: %v", err)
	}
	fmt.Printf("BOT %s select sent\n", time.Now().Format("15:04:05.000"))

	// 4. wait for world entry
	deadline = time.Now().Add(30 * time.Second)
	for s.Stage() != "world" && time.Now().Before(deadline) {
		time.Sleep(200 * time.Millisecond)
	}
	if s.Stage() != "world" {
		fail("never entered world; stage=%s", s.Stage())
	}
	mu.Lock()
	fmt.Printf("BOT %s entered world (enterAt=%s)\n", time.Now().Format("15:04:05.000"), enterAt.Format("15:04:05.000"))
	mu.Unlock()

	// 5. hold with move heartbeat
	holdEnd := time.Now().Add(*hold)
	for time.Now().Before(holdEnd) {
		mu.Lock()
		x, y, z := px, py, pz
		mu.Unlock()
		_ = s.SendMove(x+0.5, y, z, 0)
		time.Sleep(5 * time.Second)
	}

	mu.Lock()
	sp, ne := spawns, len(errs)
	mu.Unlock()
	fmt.Printf("BOT %s hold done hold=%s spawns=%d stage=%s errors=%d\n",
		time.Now().Format("15:04:05.000"), *hold, sp, s.Stage(), ne)
	fmt.Printf("SUMMARY account=%s char=%q stage=%s spawns=%d errors=%d enterAt=%s\n",
		*acct, *charName, s.Stage(), sp, ne, enterAt.Format("15:04:05.000"))
	for i, e := range errs {
		if i >= 10 {
			fmt.Printf("ERRS ... +%d more\n", ne-10)
			break
		}
		fmt.Printf("ERR %d %s\n", i, e)
	}
	s.Close()
	<-done
}

// ---- gate-4: golden replay mode ----
//
// Self-contained raw-UDP replayer (cf. tools/replay_golden.py): replays
// the capture's c2s frames VERBATIM — including the a1/a4ff/0401/0001
// bootstrap, so the captured transport keys are re-established on a fresh
// server session — then asserts the capture's expect list against the
// classified response sequence. miniclient is bypassed here because its
// event parser chokes on the server's b801/9801 envelopes (only "log"
// events surface), and the bot's own self-consistent dialect can't catch
// drift anyway: it speaks the same dialect as the server, so both can be
// wrong together; the golden frames speak the REAL client's dialect.

type goldenFrame struct {
	Dir string `json:"dir"`
	TMs int64  `json:"t_ms"`
	Hex string `json:"hex"`
}

type goldenDoc struct {
	Kind        string        `json:"kind"`
	Expect      []string      `json:"expect"`
	SessionFile string        `json:"session_file"`
	Frames      []goldenFrame `json:"frames"`
}

func classifyRX(d []byte) string {
	if len(d) >= 2 && d[0] == 0xa4 && d[1] == 0xff {
		return "loginack"
	}
	if len(d) >= 2 && d[0] == 0x00 && d[1] == 0xff {
		return "claim"
	}
	if len(d) >= 2 && d[0] == 0x98 && d[1] == 0x01 {
		return "ack"
	}
	if len(d) >= 2 && d[0] == 0x00 && d[1] == 0x05 {
		return "reset"
	}
	if len(d) >= 4 && d[0] == 0x00 && d[1] == 0x80 {
		if len(d) > 8 {
			return fmt.Sprintf("loginreply:flag=%d", d[8]) // flag = body[4]
		}
		return "loginreply"
	}
	if len(d) >= 2 && d[0] == 0x00 && d[1] == 0x82 {
		return "charlist"
	}
	if len(d) >= 2 && d[0] == 0x00 && d[1] == 0x81 {
		return "charcount"
	}
	if len(d) >= 2 && d[0] == 0x00 && d[1] == 0x06 {
		return "worldentry"
	}
	return "other"
}

func expectTokenMet(observed []string, token string) bool {
	switch token {
	case "charlist":
		return containsS(observed, "charlist")
	case "charcount":
		return containsS(observed, "charcount")
	case "loginreply:flag=6":
		return containsS(observed, "loginreply:flag=6")
	case "reset":
		return containsS(observed, "reset")
	}
	for _, o := range observed {
		if strings.Contains(o, token) {
			return true
		}
	}
	return false
}

func containsS(list []string, v string) bool {
	for _, x := range list {
		if x == v {
			return true
		}
	}
	return false
}

// replayGolden exits the process: 0 = PASS, 1 = FAIL, 2 = setup error.
func replayGolden(host string, port int, file string) {
	b, err := os.ReadFile(file)
	if err != nil {
		fail("replay read: %v", err)
	}
	var d goldenDoc
	if err := json.Unmarshal(b, &d); err != nil {
		fail("replay json %s: %v", file, err)
	}
	expect := d.Expect
	if d.Kind == "frame" && d.SessionFile != "" {
		sf := d.SessionFile
		if !strings.Contains(sf, "/") {
			sf = filepath.Join(filepath.Dir(file), sf)
		}
		sb, err := os.ReadFile(sf)
		if err != nil {
			fail("replay session read %s: %v", sf, err)
		}
		var sd goldenDoc
		if err := json.Unmarshal(sb, &sd); err != nil {
			fail("replay session json: %v", err)
		}
		d.Frames = sd.Frames
	}
	if len(d.Frames) == 0 {
		fail("replay: no frames in %s", file)
	}

	raddr := &net.UDPAddr{IP: net.ParseIP(host), Port: port + 1} // base channel
	conn, err := net.DialUDP("udp", nil, raddr)
	if err != nil {
		fail("replay dial: %v", err)
	}
	defer conn.Close()
	laddr := conn.LocalAddr().(*net.UDPAddr)
	fmt.Printf("BOT %s replay socket local=%s target=%s:%d\n",
		time.Now().Format("15:04:05.000"), laddr, host, port+1)

	// RX drain: everything arriving during the replay is classified.
	observed := []string{}
	rxDone := make(chan struct{})
	go func() {
		buf := make([]byte, 65536)
		for {
			conn.SetReadDeadline(time.Now().Add(3 * time.Second))
			n, _, err := conn.ReadFromUDP(buf)
			if err != nil {
				close(rxDone)
				return
			}
			cls := classifyRX(buf[:n])
			fmt.Printf("GOLDEN rx %s len=%d % x\n", cls, n, buf[:minInt(n, 16)])
			observed = append(observed, cls)
		}
	}()

	prev := int64(0)
	n := 0
	for _, f := range d.Frames {
		if f.Dir != "c2s" || f.Hex == "" {
			prev = f.TMs
			continue
		}
		gap := f.TMs - prev
		prev = f.TMs
		if gap > 500 {
			gap = 500
		}
		if gap > 0 {
			time.Sleep(time.Duration(gap) * time.Millisecond)
		}
		pkt, err := hex.DecodeString(f.Hex)
		if err != nil {
			fail("replay hex: %v", err)
		}
		if _, err := conn.Write(pkt); err != nil {
			fail("replay send: %v", err)
		}
		n++
		p := f.Hex
		if len(p) > 24 {
			p = p[:24]
		}
		fmt.Printf("GOLDEN tx t=%d len=%d %s\n", f.TMs, len(pkt), p)
	}
	fmt.Printf("BOT %s replay sent %d c2s frames — draining\n", time.Now().Format("15:04:05.000"), n)

	deadline := time.Now().Add(8 * time.Second)
	for time.Now().Before(deadline) {
		all := true
		for _, tk := range expect {
			if !expectTokenMet(observed, tk) {
				all = false
				break
			}
		}
		if all {
			break
		}
		time.Sleep(200 * time.Millisecond)
	}
	var missing []string
	for _, tk := range expect {
		if !expectTokenMet(observed, tk) {
			missing = append(missing, tk)
		}
	}
	if len(missing) > 0 {
		fmt.Printf("GOLDEN REPLAY FAIL %s: missing %v observed=%v\n", file, missing, observed)
		os.Exit(1)
	}
	fmt.Printf("GOLDEN REPLAY PASS %s: expect %v met\n", file, expect)
	os.Exit(0)
}

func minInt(a, b int) int {
	if a < b {
		return a
	}
	return b
}
