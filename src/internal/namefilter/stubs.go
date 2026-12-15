// namefilter rejects profane / reserved character names.
package namefilter

import (
	"os"
	"strings"
	"sync"
)

var (
	mu      sync.RWMutex
	extra   []string
	loaded  bool
	builtIn = []string{
		"admin", "gm", "system", "server", "tw2", "kongzhi",
		"fuck", "shit", "bitch", "nigger", "fag",
		"niaochong", "rénmín", "ceo", "kongzhiyuan",
	}
)

func loadExtra() {
	mu.Lock()
	defer mu.Unlock()
	if loaded {
		return
	}
	loaded = true
	for _, p := range []string{
		os.Getenv("TX2_NAMEFILTER"),
		"data/namefilter.txt",
		"../data/namefilter.txt",
	} {
		if p == "" {
			continue
		}
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		for _, line := range strings.Split(string(b), "\n") {
			line = strings.TrimSpace(line)
			if line != "" && !strings.HasPrefix(line, "#") {
				extra = append(extra, strings.ToLower(line))
			}
		}
		if len(extra) > 0 {
			break
		}
	}
}

// Check reports whether name is acceptable; returns the rejected reason or "".
func Check(name string) string {
	loadExtra()
	n := strings.ToLower(strings.TrimSpace(name))
	if n == "" {
		return "empty"
	}
	if len([]rune(name)) < 2 || len([]rune(name)) > 12 {
		return "length"
	}
	mu.RLock()
	defer mu.RUnlock()
	for _, w := range builtIn {
		if strings.Contains(n, w) {
			return "profane:" + w
		}
	}
	for _, w := range extra {
		if strings.Contains(n, w) {
			return "extra:" + w
		}
	}
	return ""
}
