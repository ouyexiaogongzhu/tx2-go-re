// Package blackbox：單一 session 異常事後取證的有界環形緩衝（OBS-L4）。
// 預設關閉，TW2_BLACKBOX=1 啟用；每 session 上限 TW2_BLACKBOX_SESSION_CAP
// （默認 256 筆，滿了覆寫最舊並計數）、全域上限 TW2_BLACKBOX_TOTAL_CAP
// （默認 512 筆，超過拒收並計數），快照目錄 TW2_BLACKBOX_DIR（默認
// run/blackbox）。只記事件摘要（op/dir/len/key-present/flags），寫入前
// 遮罩敏感值；不錄 raw 封包、密碼、token、會話 key 原值。
package blackbox

import (
	"encoding/json"
	"errors"
	"fmt"
	"os"
	"path/filepath"
	"regexp"
	"strconv"
	"strings"
	"sync"
	"time"
)

// GlobalSession：無 session 來源事件的歸屬環（wire-gate 鉤子在 protocol 層
// 看不到 session；其呼叫點 server_core.go 本票禁改），供與 session 快照
// 時間對照。
const GlobalSession = "_wiregate"

// ErrDisabled：黑盒關閉時 Snapshot 回傳。
var ErrDisabled = errors.New("blackbox disabled")

// Event：黑盒最小記錄單位。關聯欄位與 L1 事件契約對齊
// （request_id/action_id/trace_id，PLAN.md OBS-L4）；L1 本票不實作。
type Event struct {
	Ts       int64  `json:"ts_ms"`
	Seq      uint64 `json:"seq"` // 每 session 單調
	Op       string `json:"op"`
	Dir      string `json:"dir"` // tx | rx | ev
	Len      int    `json:"len"`
	Key      bool   `json:"key_present"`
	Flags    string `json:"flags,omitempty"`
	Note     string `json:"note,omitempty"` // 已遮罩
	ReqID    uint32 `json:"request_id,omitempty"`
	ActionID string `json:"action_id,omitempty"`
	TraceID  string `json:"trace_id,omitempty"`
}

// Stats：drop／寫入失敗等計數，可讀。
type Stats struct {
	Sessions    int   `json:"sessions"`
	Stored      int64 `json:"stored"`
	Overwritten int64 `json:"overwritten"`
	Rejected    int64 `json:"rejected"`
	ExportOK    int64 `json:"export_ok"`
	ExportFail  int64 `json:"export_fail"`
	Released    int64 `json:"released"`
}

type config struct {
	on         bool
	sessionCap int
	totalCap   int
	dir        string
}

type ring struct {
	buf   []Event
	head  int
	n     int
	cap   int
	seq   uint64
	drops int64
	last  time.Time
}

var (
	mu      sync.Mutex
	cfgOnce sync.Once
	cfgP    *config
	rings   = map[string]*ring{}
	st      Stats
	snapSeq uint64

	// idleTTL 與 session.TTL 對齊：session 端釋放點在 server_core.go
	//（本票禁改），錄入時閒置回收補 leak。
	idleTTL = 10 * time.Minute

	nowFunc = time.Now
)

func cfg() *config {
	cfgOnce.Do(func() { cfgP = loadCfg() })
	return cfgP
}

func loadCfg() *config {
	return &config{
		on:         envBool("TW2_BLACKBOX"),
		sessionCap: envInt("TW2_BLACKBOX_SESSION_CAP", 256),
		totalCap:   envInt("TW2_BLACKBOX_TOTAL_CAP", 512),
		dir:        envStr("TW2_BLACKBOX_DIR", filepath.Join("run", "blackbox")),
	}
}

// resetCfg 供測試重讀 env；僅測試序貫呼叫。
func resetCfg() {
	cfgOnce = sync.Once{}
	cfgP = nil
}

func Enabled() bool { return cfg().on }

// Record 寫入一筆事件；關閉或空 session id 即返回（關閉時零成本）。
func Record(sessID string, ev Event) {
	c := cfg()
	if !c.on || sessID == "" {
		return
	}
	now := nowFunc()
	ev.Ts = now.UnixMilli()
	ev.Note = mask(ev.Note)
	mu.Lock()
	defer mu.Unlock()
	sweepLocked(now)
	r := rings[sessID]
	// 全域上限只擋會成長的寫入；覆寫＝替換最舊不超過上限，熱 session
	// 在全域滿時仍能保留近期事實。
	if (r == nil || r.n < r.cap) && st.Stored >= int64(c.totalCap) {
		st.Rejected++
		return
	}
	if r == nil {
		r = &ring{buf: make([]Event, c.sessionCap), cap: c.sessionCap, last: now}
		rings[sessID] = r
	}
	grew := r.n < r.cap // 覆寫＝替換最舊，總量不變；只有擴環才算成長
	if !grew {
		st.Overwritten++
		r.drops++
	}
	r.seq++
	ev.Seq = r.seq
	r.buf[r.head] = ev
	r.head = (r.head + 1) % r.cap
	if grew {
		r.n++
		st.Stored++
	}
	r.last = now
}

// Export 回該 session 環的複本（舊→新）；無緩衝回 (nil, false)。
func Export(sessID string) ([]Event, bool) {
	if !cfg().on {
		return nil, false
	}
	mu.Lock()
	defer mu.Unlock()
	r, ok := rings[sessID]
	if !ok {
		return nil, false
	}
	out := make([]Event, 0, r.n)
	for i := 0; i < r.n; i++ {
		out = append(out, r.buf[(r.head-r.n+i+r.cap)%r.cap])
	}
	return out, true
}

// Snapshot 把該 session 環匯出成 JSONL 檔（鎖內只複製，序列化與 I/O 在
// 鎖外）；檔名含 session_id、UTC 時間、序號。寫入失敗回 error（呼叫端
// log，不 panic）並計數。
func Snapshot(sessID, reason string) (string, error) {
	c := cfg()
	if !c.on {
		return "", ErrDisabled
	}
	evs, ok := Export(sessID)
	if !ok {
		return "", fmt.Errorf("blackbox: session %q 無緩衝", sessID)
	}
	now := nowFunc()
	var b strings.Builder
	fmt.Fprintf(&b, "{\"session\":%q,\"reason\":%q,\"exported_at_ms\":%d,\"count\":%d}\n",
		sessID, mask(reason), now.UnixMilli(), len(evs))
	for _, ev := range evs {
		j, err := json.Marshal(ev)
		if err != nil {
			continue
		}
		b.Write(j)
		b.WriteByte('\n')
	}
	if err := os.MkdirAll(c.dir, 0o755); err != nil {
		mu.Lock()
		st.ExportFail++
		mu.Unlock()
		return "", err
	}
	mu.Lock()
	snapSeq++
	seq := snapSeq
	mu.Unlock()
	name := fmt.Sprintf("bb-%s-%s-%06d.jsonl", sanitize(sessID), now.UTC().Format("20060102T150405"), seq)
	path := filepath.Join(c.dir, name)
	if err := os.WriteFile(path, []byte(b.String()), 0o644); err != nil {
		mu.Lock()
		st.ExportFail++
		mu.Unlock()
		return "", err
	}
	mu.Lock()
	st.ExportOK++
	mu.Unlock()
	return path, nil
}

// Release 釋放（清除）session 的環；session 結束時呼叫避免 leak。
func Release(sessID string) bool {
	if !cfg().on {
		return false
	}
	mu.Lock()
	defer mu.Unlock()
	r, ok := rings[sessID]
	if !ok {
		return false
	}
	st.Stored -= int64(r.n)
	st.Released++
	delete(rings, sessID)
	return true
}

// Stats 回全域計數快照。
func GetStats() Stats {
	mu.Lock()
	defer mu.Unlock()
	st.Sessions = len(rings)
	return st
}

// sweepLocked 回收閒置超過 idleTTL 的 session 環。
func sweepLocked(now time.Time) {
	for id, r := range rings {
		if now.Sub(r.last) > idleTTL {
			st.Stored -= int64(r.n)
			st.Released++
			delete(rings, id)
		}
	}
}

var (
	sensitiveKeys = `(?i)(pwd|password|passwd|pass|token|key|skey|session_?key|digest|secret|account|acct|actcode|act_code)`
	sensitiveJSON = regexp.MustCompile(`"` + sensitiveKeys + `"\s*:\s*"[^"]*"`)
	// F2：等號／冒號形（含帶引號值）key=value / key: value / key: "value"
	sensitiveKV = regexp.MustCompile(`\b` + sensitiveKeys + `\b\s*[:=]\s*"?([^\s",;}{]+)"?`)
	// F2：空白分隔形 key value
	sensitiveBare = regexp.MustCompile(`\b` + sensitiveKeys + `\b\s+"?([^\s",;}{]+)"?`)
	longHex       = regexp.MustCompile(`[0-9a-fA-F]{8,}`)
)

// mask 寫入前遮掉已知敏感欄位值（等號／冒號／JSON／引號／空白分隔形，
// 大小寫不計）與 ≥8 位 hex run（digest／key 原值）。
func mask(s string) string {
	if s == "" {
		return s
	}
	s = sensitiveJSON.ReplaceAllString(s, `"$1":"***"`)
	s = sensitiveKV.ReplaceAllString(s, "$1=***")
	s = sensitiveBare.ReplaceAllString(s, "$1 ***")
	return longHex.ReplaceAllString(s, "***hex***")
}

// sanitize：session id 進檔名前限縮到安全字元，防路徑跳脫。
func sanitize(s string) string {
	s = strings.Map(func(r rune) rune {
		if r >= 'a' && r <= 'z' || r >= 'A' && r <= 'Z' || r >= '0' && r <= '9' ||
			r == '.' || r == '_' || r == '-' {
			return r
		}
		return '_'
	}, s)
	s = strings.TrimPrefix(s, "..")
	if len(s) > 64 {
		s = s[:64]
	}
	return s
}

func envBool(k string) bool {
	switch strings.ToLower(strings.TrimSpace(os.Getenv(k))) {
	case "1", "true", "yes", "on":
		return true
	}
	return false
}

func envInt(k string, def int) int {
	if v := os.Getenv(k); v != "" {
		if n, err := strconv.Atoi(strings.TrimSpace(v)); err == nil && n > 0 {
			return n
		}
	}
	return def
}

func envStr(k, def string) string {
	if v := os.Getenv(k); v != "" {
		return v
	}
	return def
}
