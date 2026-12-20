// botv43 — m0v43 full-flow bot verification driver.
//
// login -> createRole(江南·流雲渡) -> charlist refresh -> select ->
// world entry burst -> hold >=30s with move heartbeat.
// Pure client-side driver over internal/miniclient (no server changes).
// Wire-frame ground truth comes from the gate framelog (log/gate.log).
package main

import (
	"flag"
	"fmt"
	"os"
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
	flag.Parse()

	fmt.Printf("BOT start %s t=%s host=%s:%d account=%s char=%q hold=%s\n",
		os.Getenv("BOT_TAG"), time.Now().Format("15:04:05.000"), *host, *port, *acct, *charName, *hold)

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
