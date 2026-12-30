// Reconstructed config implementations (signatures sig-inferred from symbol names,
// types.go structs, and BigWorld 14.4.1 conventions). Replaces the panic stubs
// recovered from zword sweep symbols.
package config

import (
	"encoding/xml"
	"fmt"
	"math"
	"net"
	"os"
	"path/filepath"
	"strconv"
	"strings"
	"sync"
	"time"

	"tx2/internal/itemdata"
)

// ---------------------------------------------------------------------------
// env plumbing
// ---------------------------------------------------------------------------

var (
	warnMu     sync.Mutex
	envWarning []string
)

func envWarn(key, msg string) {
	warnMu.Lock()
	defer warnMu.Unlock()
	envWarning = append(envWarning, key+": "+msg)
}

// EnvWarnings returns accumulated environment validation warnings.
func EnvWarnings() []string {
	warnMu.Lock()
	defer warnMu.Unlock()
	out := make([]string, len(envWarning))
	copy(out, envWarning)
	return out
}

func envOr(key, def string) string {
	if v := strings.TrimSpace(os.Getenv(key)); v != "" {
		return v
	}
	return def
}

func envSet(key, val string) {
	if val == "" {
		return
	}
	if err := os.Setenv(key, val); err != nil {
		envWarn(key, err.Error())
	}
}

// glob_ is the recovered package-level closure (symbol glob..func1): a
// snapshotter over the env warning log.
func glob_() func() []string {
	return func() []string { return EnvWarnings() }
}

func init() {
	// Recovered init: normalize a few well-known env aliases once at startup.
	for _, k := range []string{"TW2_LISTEN_IP", "TW2_EXTERNAL_IP"} {
		if v := os.Getenv(k); v != "" {
			os.Setenv(k, strings.TrimSpace(v))
		}
	}
}

// EnvStr reads a string env var with default. Recovered semantics: the value
// is lower-cased (binary EnvStr calls strings.ToLower on the env value).
func EnvStr(key, def string) string {
	v := os.Getenv(key)
	if strings.TrimSpace(v) == "" {
		return def
	}
	return strings.ToLower(strings.TrimSpace(v))
}

// EnvBool reads a boolean env var. Recovered semantics: true-set is exactly
// {1, on, yes, true}; anything else in the set is false; empty falls back to
// the default.
func EnvBool(key string, def bool) bool {
	v := strings.ToLower(strings.TrimSpace(os.Getenv(key)))
	switch v {
	case "":
		return def
	case "1", "on", "yes", "true":
		return true
	default:
		return false
	}
}

// EnvNotOff reports whether key is not explicitly off. false-set is exactly
// {0, off, false}; "on" is NOT off (fix-log 20261228 觀察1: TW2_ACTCODE=on
// used to fall in the off-set and silently left the gate closed);
// empty -> true; "no" -> true.
func EnvNotOff(key string) bool {
	v := strings.ToLower(strings.TrimSpace(os.Getenv(key)))
	switch v {
	case "0", "off", "false":
		return false
	default:
		return true
	}
}

func envFloatStrict(key string) (float64, bool) {
	v := strings.TrimSpace(os.Getenv(key))
	if v == "" {
		return 0, false
	}
	f, err := strconv.ParseFloat(v, 64)
	if err != nil || math.IsNaN(f) || math.IsInf(f, 0) {
		envWarn(key, "unparsable float "+strconv.Quote(v))
		return 0, false
	}
	return f, true
}

// EnvFloat reads a float env var with default.
func EnvFloat(key string, def float64) float64 {
	if f, ok := envFloatStrict(key); ok {
		return f
	}
	return def
}

// EnvFloatMin reads a float env var with default, clamped to a minimum.
func EnvFloatMin(key string, def, min float64) float64 {
	f := EnvFloat(key, def)
	if f < min {
		envWarn(key, "below minimum, clamped to "+strconv.FormatFloat(min, 'g', -1, 64))
		return min
	}
	return f
}

// EnvInt reads an int env var with default.
func EnvInt(key string, def int) int {
	v := strings.TrimSpace(os.Getenv(key))
	if v == "" {
		return def
	}
	n, err := strconv.Atoi(v)
	if err != nil {
		envWarn(key, "unparsable int "+strconv.Quote(v)+", using default")
		return def
	}
	return n
}

// EnvIntMin reads an int env var with default, clamped to a minimum.
func EnvIntMin(key string, def, min int) int {
	n := EnvInt(key, def)
	if n < min {
		envWarn(key, "below minimum, clamped to "+strconv.Itoa(min))
		return min
	}
	return n
}

// EnvIntSeqMin reads the first parseable int from a sequence of env keys
// (tried in order), clamped to min; def when none parse.
func EnvIntSeqMin(keys []string, def, min int) int {
	for _, k := range keys {
		if v := strings.TrimSpace(os.Getenv(k)); v != "" {
			if n, err := strconv.Atoi(v); err == nil {
				if n < min {
					return min
				}
				return n
			}
			envWarn(k, "unparsable int "+strconv.Quote(v))
		}
	}
	return def
}

// Num parses a leading integer out of s (decimal, 0x hex, or 0b binary).
func Num(s string) int {
	s = strings.TrimSpace(s)
	if s == "" {
		return 0
	}
	neg := false
	if s[0] == '-' {
		neg = true
		s = s[1:]
	} else if s[0] == '+' {
		s = s[1:]
	}
	n, err := strconv.ParseInt(s, 0, 64)
	if err != nil {
		return 0
	}
	if neg {
		n = -n
	}
	return int(n)
}

// ---------------------------------------------------------------------------
// paths / roots
// ---------------------------------------------------------------------------

func resolveRoot() string {
	if r := strings.TrimSpace(os.Getenv("TW2_ROOT")); r != "" {
		if abs, err := filepath.Abs(r); err == nil {
			return abs
		}
		return r
	}
	if exe, err := os.Executable(); err == nil {
		dir := filepath.Dir(exe)
		if up, ok := walkUpForData(dir); ok {
			return up
		}
		if up, ok := walkUpForModule(dir); ok {
			return up
		}
		return dir
	}
	wd, err := os.Getwd()
	if err != nil {
		return "."
	}
	if up, ok := walkUpForData(wd); ok {
		return up
	}
	if up, ok := walkUpForModule(wd); ok {
		return up
	}
	return wd
}

// walkUpForData walks up from start looking for a data directory.
// ORIG 0x51c260: 12 iterations of os.Stat(filepath.Join(dir, "data"(g_cd1502,4),
// "schema.sql"(g_cd6d6a,10))); found -> return dir; else filepath.Dir and stop
// at root. The previous "data dir" check missed the schema.sql filename.
func walkUpForData(start string) (string, bool) {
	dir := start
	for i := 0; i < 12; i++ {
		if _, err := os.Stat(filepath.Join(dir, "data", "schema.sql")); err == nil {
			return dir, true
		}
		parent := filepath.Dir(dir)
		if parent == dir {
			break
		}
		dir = parent
	}
	return "", false
}

// walkUpForModule walks up from start looking for a module marker (go.mod).
func walkUpForModule(start string) (string, bool) {
	dir := start
	for i := 0; i < 12; i++ {
		if st, err := os.Stat(filepath.Join(dir, "go.mod")); err == nil && !st.IsDir() {
			return dir, true
		}
		parent := filepath.Dir(dir)
		if parent == dir {
			break
		}
		dir = parent
	}
	return "", false
}

func walkOn() bool { return EnvBool("TW2_AOI_WALK", true) }

// ---------------------------------------------------------------- log knobs
// task5c: 原版 VM server 跑 TW2_LOG_HEX=*** TW2_LOG_ECHO=*** LOG_MAX_MB=24, LOG_KEEP=4。
// logg.New 以前自己读 env；现在统一经 config 接駁（EnvBool/EnvInt 模式同
// config_impl.go walkOn 一條），值域跟返原版：hex/echo 預設关，rotation 24MB x4。

// LogHex reports whether packet hex-dumps are enabled (TW2_LOG_HEX).
func LogHex() bool { return EnvBool("TW2_LOG_HEX", false) }

// LogEcho reports whether log lines mirror to stdout (TW2_LOG_ECHO).
func LogEcho() bool { return EnvBool("TW2_LOG_ECHO", false) }

// LogMaxMB is the per-file rotation size in MiB (TW2_LOG_MAX_MB, default 24).
func LogMaxMB() int { return EnvIntMin("TW2_LOG_MAX_MB", 24, 1) }

// LogKeep is the number of rotated generations kept (TW2_LOG_KEEP, default 4).
func LogKeep() int { return EnvIntMin("TW2_LOG_KEEP", 4, 1) }

// PortsPath returns the ports XML path (env TW2_PORTS override, else
// <root>/data/ports.xml).
func PortsPath() string {
	if p := strings.TrimSpace(os.Getenv("TW2_PORTS")); p != "" {
		return p
	}
	return filepath.Join(resolveRoot(), "data", "ports.xml")
}

// AccountXMLPath returns the account XML path (env TW2_ACCOUNT_XML override,
// else <root>/data/account.xml).
func AccountXMLPath() string {
	if p := strings.TrimSpace(os.Getenv("TW2_ACCOUNT_XML")); p != "" {
		return p
	}
	return filepath.Join(resolveRoot(), "data", "account.xml")
}

// AoiRadiusXMLPath returns the AOI radius XML path (env TW2_AOI_XML override,
// else <root>/data/aoi.xml).
func AoiRadiusXMLPath() string {
	if p := strings.TrimSpace(os.Getenv("TW2_AOI_XML")); p != "" {
		return p
	}
	return filepath.Join(resolveRoot(), "data", "aoi.xml")
}

// ---------------------------------------------------------------------------
// XML loaders
// ---------------------------------------------------------------------------

// LoadPorts parses the server ports XML. Path resolution (recovered): env
// TW2_PORTS (file path) when set, else <TW2_ROOT>/ports.xml. On success the
// four port env keys are exported (TW2_LOGIN_PORT/TW2_BASEAPP_PORT/
// TW2_HTTP_PORT/TW2_GM_PORT); empty host fields default to 127.0.0.1.
func LoadPorts(path string) (*PortsFile, error) {
	if strings.TrimSpace(path) == "" {
		path = PortsPath()
	}
	b, err := os.ReadFile(path)
	if err != nil {
		return nil, fmt.Errorf("读端口表 %s：%w", path, err)
	}
	var pf PortsFile
	if err := xml.Unmarshal(b, &pf); err != nil {
		return nil, fmt.Errorf("解析端口表 %s：%w", path, err)
	}
	if pf.Public.IP == "" {
		pf.Public.IP = "127.0.0.1"
	}
	if pf.Registry.Host == "" {
		pf.Registry.Host = "127.0.0.1"
	}
	if pf.DB.Host == "" {
		pf.DB.Host = "127.0.0.1"
	}
	httpPort := pf.Ports.GM
	if pf.Ports.Update != nil && *pf.Ports.Update > 0 {
		httpPort = *pf.Ports.Update
	}
	envSet("TW2_LOGIN_PORT", strconv.Itoa(pf.Ports.Login))
	envSet("TW2_BASEAPP_PORT", strconv.Itoa(pf.Ports.BaseApp))
	envSet("TW2_HTTP_PORT", strconv.Itoa(httpPort))
	envSet("TW2_GM_PORT", strconv.Itoa(pf.Ports.GM))
	return &pf, nil
}

// LoadAccountXML parses the account XML (actcode config).
func LoadAccountXML(path string) (*AccountFile, error) {
	b, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	var af AccountFile
	if err := xml.Unmarshal(b, &af); err != nil {
		return nil, err
	}
	return &af, nil
}

// LoadAoiRadius parses the AOI radius XML.
func LoadAoiRadius(path string) (*AoiRadiusFile, error) {
	b, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	var ar AoiRadiusFile
	if err := xml.Unmarshal(b, &ar); err != nil {
		return nil, err
	}
	return &ar, nil
}

// applyAoiRadius folds an AoiRadiusFile into an AOI config.
func applyAoiRadius(cfg *AOICfgT, f *AoiRadiusFile) {
	if cfg == nil || f == nil {
		return
	}
	if f.Player != nil {
		cfg.Radius = *f.Player
	}
	if f.MaxPlayers != nil {
		cfg.MaxPlayers = *f.MaxPlayers
	}
}

// LoadSlowSpeed reads TW2_LOAD_SLOW_SPEED (recovered): a decimal int,
// default 150, capped at 0xffff.
func LoadSlowSpeed() int {
	n := EnvInt("TW2_LOAD_SLOW_SPEED", 150)
	if n < 0 {
		n = 0
	}
	if n > 0xffff {
		n = 0xffff
	}
	return n
}

// LoadSlowSpeedTable loads per-level slow-speed multipliers from a file
// (one float per line, or comma separated on a single line).
func LoadSlowSpeedTable(path string) ([]float64, error) {
	b, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	var out []float64
	for _, line := range strings.Split(string(b), "\n") {
		line = strings.TrimSpace(line)
		if line == "" || strings.HasPrefix(line, "#") {
			continue
		}
		for _, tok := range strings.FieldsFunc(line, func(r rune) bool { return r == ',' || r == ' ' }) {
			f, err := strconv.ParseFloat(tok, 64)
			if err != nil {
				return nil, err
			}
			out = append(out, f)
		}
	}
	return out, nil
}

// ---------------------------------------------------------------------------
// address resolution / validation
// ---------------------------------------------------------------------------

// RegistryAddr returns the registry host:port (env override, else ports default).
func RegistryAddr() string {
	if a := strings.TrimSpace(os.Getenv("TW2_REGISTRY_ADDR")); a != "" {
		return a
	}
	host := envOr("TW2_REGISTRY_HOST", "127.0.0.1")
	port := EnvInt("TW2_REGISTRY_PORT", 8100)
	return net.JoinHostPort(host, strconv.Itoa(port))
}

// DBAddr returns the database host:port (env override, else ports default).
func DBAddr() string {
	if a := strings.TrimSpace(os.Getenv("TW2_DB_ADDR")); a != "" {
		return a
	}
	host := envOr("TW2_DB_HOST", "127.0.0.1")
	port := EnvInt("TW2_DB_PORT", 3309)
	return net.JoinHostPort(host, strconv.Itoa(port))
}

// ValidateListenIP validates an IP for bind/listen use. Empty is allowed
// (means all interfaces); loopback and private ranges are allowed.
// ORIG 0x51de80 (complete, 69 lines): TrimSpace(value); "" -> nil;
// net.SplitHostPort (err -> use original string); host allowlist
// {"", "127.0.0.1", "0.0.0.0", "::", "[::]"} -> nil; else
// fmt.Errorf(g_d25b85, args=key,value,"127.0.0.1").
func ValidateListenIP(key, ip string) error {
	ip = strings.TrimSpace(ip)
	if ip == "" {
		return nil
	}
	host, _, err := net.SplitHostPort(ip)
	if err != nil {
		host = ip
	}
	switch host {
	case "", "127.0.0.1", "0.0.0.0", "::", "[::]":
		return nil
	}
	return fmt.Errorf("%s = %q：监听 IP 禁止修改（R657，只允许 %s 或 0.0.0.0 通配）", key, ip, "127.0.0.1")
}

// ValidateExternalIP validates the externally advertised IP. It must be a
// literal IP (no hostname) and must not be unspecified or loopback.
// ORIG 0x51dce0 (complete, 65 lines): TrimSpace(value); "" or "127.0.0.1" -> nil;
// net.SplitHostPort (err -> use original string); host "" or "127.0.0.1" -> nil;
// else fmt.Errorf(g_d3c456, args=key,value,"127.0.0.1"). The previous
// ParseIP-based "reject loopback/unspecified" logic had inverted polarity.
func ValidateExternalIP(key, ip string) error {
	ip = strings.TrimSpace(ip)
	if ip == "" || ip == "127.0.0.1" {
		return nil
	}
	host, _, err := net.SplitHostPort(ip)
	if err != nil {
		host = ip
	}
	if host == "" || host == "127.0.0.1" {
		return nil
	}
	return fmt.Errorf("%s = %q：IP 已内置为 %s，禁止修改（R657）；请删掉该配置/参数（端口仍可改）", key, ip, "127.0.0.1")
}

// ---------------------------------------------------------------------------
// byte / id list parsers
// ---------------------------------------------------------------------------

func parseByteExpr(s string) (byte, error) {
	s = strings.TrimSpace(s)
	if s == "" {
		return 0, strconv.ErrSyntax
	}
	base := 10
	switch {
	case strings.HasPrefix(s, "0x") || strings.HasPrefix(s, "0X"):
		s = s[2:]
		base = 16
	case strings.ContainsAny(s, "aAbBcCdDeEfF"):
		// bare hex token like "ff"
		base = 16
	}
	n, err := strconv.ParseUint(s, base, 8)
	if err != nil {
		return 0, err
	}
	return byte(n), nil
}

// ParseByteList parses a comma/space separated list of byte values
// (decimal or 0x hex) into a byte slice.
func ParseByteList(s string) ([]byte, error) {
	s = strings.TrimSpace(s)
	if s == "" {
		return nil, nil
	}
	var out []byte
	for _, tok := range strings.FieldsFunc(s, func(r rune) bool { return r == ',' || r == ';' || r == ' ' }) {
		b, err := parseByteExpr(tok)
		if err != nil {
			return nil, err
		}
		out = append(out, b)
	}
	return out, nil
}

func parseDPIDs(s string) []int {
	s = strings.TrimSpace(s)
	if s == "" {
		return nil
	}
	var out []int
	for _, tok := range strings.FieldsFunc(s, func(r rune) bool { return r == ',' || r == ';' || r == ' ' }) {
		if n, err := strconv.Atoi(tok); err == nil {
			out = append(out, n)
		}
	}
	return out
}

func dpIDsFromEnv() []int { return parseDPIDs(envOr("TW2_AOI_DP_IDS", "")) }

// DPIDsParseForTest exposes parseDPIDs for tests.
func DPIDsParseForTest(s string) []int { return parseDPIDs(s) }

// chatScanIDs returns the hardcoded chat-scan entity id set (recovered from
// the binary): ids 0x3E..0xFF minus an exclusion set, capped at 0xC8 entries.
// Exclusions: {4,5,6,7,8,0xA,0xB,0xC,0x11,0x3D,0x80,0x81,0x82,0x8C,0xD3,0xD6,0xD7}
// plus the whole 0x1C..0x3C range.
func chatScanIDs() []uint8 {
	excluded := map[uint8]bool{
		0x04: true, 0x05: true, 0x06: true, 0x07: true, 0x08: true,
		0x0A: true, 0x0B: true, 0x0C: true, 0x11: true, 0x3D: true,
		0x80: true, 0x81: true, 0x82: true, 0x8C: true,
		0xD3: true, 0xD6: true, 0xD7: true,
	}
	var out []uint8
	for id := 0x3E; id <= 0xFF && len(out) < 0xC8; id++ {
		b := uint8(id)
		if id >= 0x1C && id <= 0x3C {
			continue
		}
		if excluded[b] {
			continue
		}
		out = append(out, b)
	}
	return out
}

// FPOSScanIDs returns the FPoS scan entity IDs from env.
func FPOSScanIDs() []int { return parseDPIDs(envOr("TW2_AOI_FPOS_SCAN_IDS", "")) }

// ---------------------------------------------------------------------------
// dak (auction house) time helpers
// ---------------------------------------------------------------------------

func parseDakHHMM(s string) (int, bool) {
	parts := strings.SplitN(strings.TrimSpace(s), ":", 2)
	if len(parts) != 2 {
		return 0, false
	}
	h, err1 := strconv.Atoi(parts[0])
	m, err2 := strconv.Atoi(parts[1])
	if err1 != nil || err2 != nil || h < 0 || h > 23 || m < 0 || m > 59 {
		return 0, false
	}
	return h*60 + m, true
}

func parseDakWindows(s string) []DakWindow {
	var out []DakWindow
	for _, tok := range strings.FieldsFunc(s, func(r rune) bool { return r == ',' || r == ';' }) {
		tok = strings.TrimSpace(tok)
		if tok == "" {
			continue
		}
		parts := strings.SplitN(tok, "-", 2)
		if len(parts) != 2 {
			continue
		}
		a, ok1 := parseDakHHMM(parts[0] + ":00")
		b, ok2 := parseDakHHMM(parts[1] + ":00")
		if !ok1 || !ok2 {
			// tolerate bare HH:MM pairs
			a2, okA := parseDakHHMM(parts[0])
			b2, okB := parseDakHHMM(parts[1])
			if !okA || !okB {
				continue
			}
			a, b = a2, b2
		}
		out = append(out, DakWindow{Start: a, End: b})
	}
	return out
}

// DakNow returns the current time (single injection point for tests).
// decompile-verified: config.DakNow @0x523200 — time.Now(), unless the
// TW2_DAK_NOW env (g_1981018/g_1981010, "HH:MM") is set: parseDakHHMM then
// time.Date(today, hh, mm, 0) — the GM/test clock override.
func DakNow() time.Time {
	now := time.Now()
	if s := strings.TrimSpace(EnvStr("TW2_DAK_NOW", "")); s != "" {
		if minute, ok := parseDakHHMM(s); ok {
			return time.Date(now.Year(), now.Month(), now.Day(), minute/60, minute%60, 0, 0, now.Location())
		}
	}
	return now
}

// DakDayStart returns the start of the dak day containing t; the dak day
// rolls over at hour h (default 6) rather than midnight.
func DakDayStart(t time.Time, hour int) time.Time {
	d := time.Date(t.Year(), t.Month(), t.Day(), hour, 0, 0, 0, t.Location())
	if t.Before(d) {
		d = d.AddDate(0, 0, -1)
	}
	return d
}

// DakInWindow reports whether the minute-of-day of t falls inside w
// (windows may wrap past midnight).
func DakInWindow(t time.Time, w DakWindow) bool {
	minute := t.Hour()*60 + t.Minute()
	if w.Start <= w.End {
		return minute >= w.Start && minute < w.End
	}
	return minute >= w.Start || minute < w.End
}

// Six-phase dak auction (zword config--DakPhaseWindowOf @0x523720 +
// parseDakWindows @0x522260 + server onDak* handlers): phases
// 1=OFFER 2=PRICE 3=RUN 4=CORPUS 5=INCOME 6=OUTDATE. Windows come from
// TW2_DAK_WINDOWS ("sH-eH,sH-eH,sH-eH" — parseDakWindows expects 3 pairs,
// hour granularity, 0<=start<=24, end>start); phase i maps to window i-1.
// Defaults below when the env is unset.
var dakPhaseDefaults = [7]DakWindow{
	{},
	{Start: 20 * 60, End: 21 * 60},    // 1 OFFER  20:00-21:00 list/bid open
	{Start: 21 * 60, End: 21*60 + 30}, // 2 PRICE  21:00-21:30 price setting
	{Start: 21*60 + 30, End: 22 * 60}, // 3 RUN    21:30-22:00 escort run
	{Start: 22 * 60, End: 22*60 + 30}, // 4 CORPUS 22:00-22:30 corpus draw
	{Start: 22*60 + 30, End: 23 * 60}, // 5 INCOME 22:30-23:00 income draw
	{Start: 23 * 60, End: 24 * 60},    // 6 OUTDATE 23:00-24:00 settle/expire
}

var dakWindowsEnvOnce sync.Once
var dakWindowsEnv [7]DakWindow

func dakPhaseWindows() [7]DakWindow {
	dakWindowsEnvOnce.Do(func() {
		ws := parseDakWindows(EnvStr("TW2_DAK_WINDOWS", ""))
		for i, w := range ws {
			if i >= 6 {
				break
			}
			dakWindowsEnv[i+1] = w
		}
	})
	return dakWindowsEnv
}

// DakPhaseName names a dak auction phase (zword onDakAnswer dialog options
// 1..6 map to the six stages).
func DakPhaseName(phase int) string {
	switch phase {
	case 1:
		return "OFFER"
	case 2:
		return "PRICE"
	case 3:
		return "RUN"
	case 4:
		return "CORPUS"
	case 5:
		return "INCOME"
	case 6:
		return "OUTDATE"
	default:
		return "IDLE"
	}
}

// DakPhaseWindowOf returns the window for a phase index (1..6); decompile:
// map lookup, phase>6 → zero window. Env TW2_DAK_WINDOWS overrides defaults.
func DakPhaseWindowOf(phase int) DakWindow {
	if phase < 1 || phase > 6 {
		return DakWindow{}
	}
	if w := dakPhaseWindows()[phase]; w.Start != 0 || w.End != 0 {
		return w
	}
	return dakPhaseDefaults[phase]
}

// DakCurrentPhase returns the active phase index (1..6) for t, or 0 when
// t falls outside every window (idle).
func DakCurrentPhase(t time.Time) int {
	minute := t.Hour()*60 + t.Minute()
	for p := 1; p <= 6; p++ {
		w := DakPhaseWindowOf(p)
		if w.Start == 0 && w.End == 0 {
			continue
		}
		if DakInWindow(t, w) || (w.End == 24*60 && minute >= w.Start) {
			return p
		}
	}
	return 0
}

// DakBidPhase decompile-verified: config.DakBidPhase @0x523340 —
// classifies now against a [start,end) minute window: 1 = before window
// (upcoming), 0 = inside (open), -1 = past window (closed).
func DakBidPhase(startMin, endMin int, now time.Time) int {
	minute := now.Hour()*60 + now.Minute()
	if startMin > minute {
		return 1
	}
	if endMin <= minute {
		return -1
	}
	return 0
}

// DakBidSettled decompile-verified: config.DakBidSettled @0x523b40 — the
// OFFER round for t has settled once t is past the phase-1 window end
// (settlement happens in OUTDATE).
func DakBidSettled(t time.Time) bool {
	w := DakPhaseWindowOf(1)
	return DakBidPhase(w.Start, w.End, t) == -1
}

// DakRunAt returns the next time hh:mm (server-local) occurs at/after t.
func DakRunAt(t time.Time, hhmm string) time.Time {
	minute, ok := parseDakHHMM(hhmm)
	if !ok {
		return t
	}
	d := time.Date(t.Year(), t.Month(), t.Day(), minute/60, minute%60, 0, 0, t.Location())
	if !d.After(t) {
		d = d.AddDate(0, 0, 1)
	}
	return d
}

// DakRoundAnchorOf returns the anchor (start) of the bidding round containing t.
// Rounds are weekly, anchored on Monday 20:00 server time.
func DakRoundAnchorOf(t time.Time) time.Time {
	weekday := int(t.Weekday())
	daysSinceMonday := (weekday + 6) % 7
	d := DakDayStart(t.AddDate(0, 0, -daysSinceMonday), 0)
	return d.Add(time.Hour * 20)
}

// DakRoundAnchorDaysAgo returns the round anchor n days before t's anchor
// (decompile: config.DakRoundAnchorDaysAgo @0x5236a0 = DakRoundAnchorOf(t)
// .AddDate(0,0,-days) — daily, not weekly; DakRunAt @0x523d80 scans
// daysAgo 0..2).
func DakRoundAnchorDaysAgo(t time.Time, days int) time.Time {
	return DakRoundAnchorOf(t).AddDate(0, 0, -days)
}

// DakLastSettledAnchorOf returns the most recent settled round anchor at/before t.
func DakLastSettledAnchorOf(t time.Time) time.Time {
	a := DakRoundAnchorOf(t)
	if !t.After(a.Add(3 * time.Hour)) {
		a = a.AddDate(0, 0, -7)
	}
	return a
}

// DakIncomeRemainDays decompile-verified: config.DakIncomeRemainDays
// @0x523f00 — 0 unless now is inside the INCOME (phase 5) window; then
// whole days from now until the OUTDATE (phase 6) window end, capped at 7.
func DakIncomeRemainDays(now time.Time) int {
	if !DakInWindow(now, DakPhaseWindowOf(5)) {
		return 0
	}
	w := DakPhaseWindowOf(6)
	end := time.Date(now.Year(), now.Month(), now.Day(), w.End/60, w.End%60, 0, 0, now.Location())
	if !end.After(now) {
		end = end.AddDate(0, 0, 1)
	}
	d := int(end.Sub(now).Hours() / 24)
	if d <= 0 {
		d = 1
	}
	if d > 7 {
		d = 7
	}
	return d
}

// DakIntervalName names an income interval index.
// ORIG 0x524180: switch 1..6, default fmt g_cdc238 (0xe=14) = "未知时段%d".
// Names read from the PE blob (string ptrs in pseudo; lens from adjacency):
//   1 0xcd9307(24) 上午时段上架成功   2 0xcd931f(24) 下午时段下江南界
//   3 0xcd9787(24) 晚上时段普攻出手   4 0xcdac54(13) 公共时段1
//   5 0xcdac61(13) 公共时段2          6 0xcdac6e(13) 公共时段3
// The previous daily/weekly/monthly names were invented.
func DakIntervalName(n int) string {
	switch n {
	case 1:
		return "上午时段上架成功"
	case 2:
		return "下午时段下江南界"
	case 3:
		return "晚上时段普攻出手"
	case 4:
		return "公共时段1"
	case 5:
		return "公共时段2"
	case 6:
		return "公共时段3"
	default:
		return fmt.Sprintf("未知时段%d", n)
	}
}

// DakDialogMaxOptionCount is the max option count for a dak dialog.
func DakDialogMaxOptionCount() int { return 8 }

// DakDialogOptionCount clamps n to the dialog option limit.
func DakDialogOptionCount(n int) int {
	if n < 0 {
		return 0
	}
	if n > DakDialogMaxOptionCount() {
		return DakDialogMaxOptionCount()
	}
	return n
}

// ---------------------------------------------------------------------------
// actcode helpers
// ---------------------------------------------------------------------------

func actCodeForceOff() bool { return !EnvNotOff("TW2_ACTCODE") }

// ORIG 0x5292e0 (orig-kobold-evidence.md §1.5): 土地公公開關與冷卻秒數。
func KoboldEnabled() bool { return EnvNotOff("TW2_KOBOLD") }
func KoboldCoolSec() int  { return EnvIntMin("TW2_KOBOLD_COOL", 2, 0) }

// ORIG config/init.c 938-939（0x5292e0）: 斂財鬼開關與冷卻秒數。binary 直讀：
// 0xcd677a="TW2_MAMMON"、0xcdcbd3="TW2_MAMMON_COOL"、EnvIntMin 預設 0x3c=60 下限 0。
func MammonEnabled() bool { return EnvNotOff("TW2_MAMMON") }
func MammonCoolSec() int  { return EnvIntMin("TW2_MAMMON_COOL", 60, 0) }

// ---------------------------------------------------------------------------
// wire / entity method ids
// ---------------------------------------------------------------------------

const (
	wireAvatarStateAdd    = 0x21
	wireItemCoolDown      = 0x4E
	wireOrderCoolDown     = 0x50
	entMethodAvatarUpdate = 0x0C
	entMethodCreateEntity = 0x0A
	entMethodSpaceData    = 0x08
)

func avatarStateAddWire() uint8 { return wireAvatarStateAdd }
func itemCoolDownWire() uint8   { return wireItemCoolDown }
func orderCoolDownWire() uint8  { return wireOrderCoolDown }

var entMethodIDs = map[string]uint8{
	"avatarUpdate":  entMethodAvatarUpdate,
	"createEntity":  entMethodCreateEntity,
	"spaceData":     entMethodSpaceData,
	"entityProperty": 0x0C,
	"spaceViewport": 0x09,
}

func entMethodID(name string) (uint8, bool) {
	id, ok := entMethodIDs[name]
	return id, ok
}

func lootMsgIDOverride() int { return EnvInt("TW2_LOOT_MSG_ID", 0) }

// LootShowItemMsgID — ORIG config.LootShowItemMsgID @0x19d6bb5 (objdump
// init @0x52f5d3-52f5eb: lootMsgIDOverride(default=config.MonsterShowItemMsgID,
// env name "TW2_LOOT_SHOW_MSGID" len 0x13 @0xce437a)). lootMsgIDOverride
// @0x527820: os.Getenv → strings.TrimSpace → strip 0x/0X prefix
// (@52786f cmpw $0x7830 / @5278ab cmpw $0x5830) → strconv.ParseUint base 16
// (@5278fa) → valid 0x80..0xBF (@52790e lea -0x80, cmp $0x3f, ja invalid),
// else default. Default = MonsterShowItemMsgID runtime value 0x8b (selfcheck
// @0xbfed77 cmpb $0x8b,0x19d6bbe). On-disk .data bytes are packed garbage —
// values come from init immediates + selfcheck asserts.
func LootShowItemMsgID() byte {
	if raw := strings.TrimSpace(os.Getenv("TW2_LOOT_SHOW_MSGID")); raw != "" {
		hex := strings.TrimPrefix(strings.TrimPrefix(raw, "0x"), "0X")
		if v, err := strconv.ParseUint(hex, 16, 32); err == nil && v >= 0x80 && v <= 0xBF {
			return byte(v)
		}
	}
	return 0x8b
}

// ---------------------------------------------------------------------------
// animation / ride / shortcut env helpers
// ---------------------------------------------------------------------------

var animAliases = map[string]string{
	"stand": "action_stand",
	"walk":  "action_walk",
	"run":   "action_run",
	"attack": "action_attack1",
	"dead":  "action_dead",
}

// ORIG 0x524ac0 (complete, 25 lines): TW2_AOI_ANIM (0xc=12) -> TrimSpace+ToLower;
// "1"/"true"/"yes"/"on" -> true; everything else (incl. unset, "no") -> false.
// The previous alias-name mapping table was invented glue.
func animAlias() bool {
	switch strings.ToLower(strings.TrimSpace(os.Getenv("TW2_AOI_ANIM"))) {
	case "1", "true", "yes", "on":
		return true
	}
	return false
}

func rideLookFromEnv() int { return EnvInt("TW2_RIDE_LOOK", 0) }
func rideShapeFromEnv() int { return EnvInt("TW2_RIDE_SHAPE", 0) }

func shortcutArgsFromEnv() []string {
	v := strings.TrimSpace(os.Getenv("TW2_SHORTCUT_ARGS"))
	if v == "" {
		return nil
	}
	return strings.Fields(v)
}

// shortcutEncFromEnv reads TW2_SHORTCUT_ENC: a single char in {t,u,x} selects
// that encoding; any other non-empty value is taken raw; empty falls back to
// the default.
func shortcutEncFromEnv() string {
	v := strings.TrimSpace(os.Getenv("TW2_SHORTCUT_ENC"))
	if v == "" {
		return "gbk"
	}
	if len(v) == 1 {
		switch v[0] {
		case 't', 'u', 'x':
			return v
		}
	}
	return v
}

// ShortcutCntOverride reads TW2_SHORTCUT_CNT: comma-split, exactly 4 ints.
// Returns the parsed quad, or nil when the env is unset/malformed.
func ShortcutCntQuad() [4]int {
	var q [4]int
	v := strings.TrimSpace(os.Getenv("TW2_SHORTCUT_CNT"))
	if v == "" {
		return q
	}
	parts := strings.Split(v, ",")
	if len(parts) != 4 {
		return q
	}
	for i, p := range parts {
		n, err := strconv.Atoi(strings.TrimSpace(p))
		if err != nil {
			return [4]int{}
		}
		q[i] = n
	}
	return q
}

// ShortcutCntOverride returns the TW2_SHORTCUT_CNT count (first entry of the
// recovered quad) for callers that only need a scalar.
func ShortcutCntOverride() int { return ShortcutCntQuad()[0] }

// ShortcutDrop maps a shortcut slot index to the drop column it reads from
// env-provided layout; default identity layout.
func ShortcutDrop(slot int) int {
	if slot < 0 {
		return slot
	}
	return slot
}

// ---------------------------------------------------------------------------
// movement / position env helpers
// ---------------------------------------------------------------------------

func minMoveFromEnv() float64 { return EnvFloatMin("TW2_AOI_MIN_MOVE", 0.02, 0) }
func o2YawFromEnv() bool      { return EnvBool("TW2_AOI_02_YAW", false) }
func posMSFromEnv() int       { return EnvIntMin("TW2_POS_MS", 100, 10) }
func posModeFromEnv() string  { return EnvStr("TW2_AOI_POS_MODE", "delta") }
func turnMinFromEnv() float64 { return EnvFloatMin("TW2_AOI_TURN_MIN", 2.0, 0) }
func yawFlipFromEnv() bool    { return EnvBool("TW2_AOI_YAW_FLIP", false) }
func yawSrcFromEnv() string   { return EnvStr("TW2_AOI_YAW_SRC", "server") }

// roleSaveIntervalMS reads TW2_ROLE_SAVE_MS (recovered semantics): default
// 5000; <0 -> 0 (disabled); 1..499 -> warn + 500; >=500 -> use as-is.
func roleSaveIntervalMS() int {
	v := strings.TrimSpace(os.Getenv("TW2_ROLE_SAVE_MS"))
	if v == "" {
		return 5000
	}
	n, err := strconv.Atoi(v)
	if err != nil {
		envWarn("TW2_ROLE_SAVE_MS", "unparsable int "+strconv.Quote(v)+", using 5000")
		return 5000
	}
	switch {
	case n < 0:
		return 0
	case n >= 1 && n <= 499:
		envWarn("TW2_ROLE_SAVE_MS", "below 500ms floor, using 500")
		return 500
	default:
		return n
	}
}

// timeSyncHz reads TW2_TIME_SYNC_HZ: default 10, clamped to [1,255].
func timeSyncHz() int {
	n := EnvInt("TW2_TIME_SYNC_HZ", 10)
	if n < 1 {
		return 1
	}
	if n > 255 {
		return 255
	}
	return n
}

func parsePos3(s string) ([3]float64, bool) {
	toks := strings.FieldsFunc(s, func(r rune) bool { return r == ',' || r == ' ' })
	if len(toks) != 3 {
		return [3]float64{}, false
	}
	var out [3]float64
	for i, t := range toks {
		f, err := strconv.ParseFloat(t, 64)
		if err != nil {
			return [3]float64{}, false
		}
		out[i] = f
	}
	return out, true
}

// ---------------------------------------------------------------------------
// aggro mode
// ---------------------------------------------------------------------------

// NormalizeAggroMode canonicalizes a monster aggro mode string.
// ORIG 0x5247e0 (complete, 29 lines): TrimSpace+ToLower; "" -> default
// g_cd40db = "trigger" (7B, boundary inferred from adjacent "tx2-106");
// len==4: "hard"(0x64726168) -> default, "star"(0x72617473) -> default,
// other 4-char -> passthrough; any other non-empty length -> passthrough.
// The previous off/mark/all/pet switch was invented.
func NormalizeAggroMode(s string) string {
	v := strings.ToLower(strings.TrimSpace(s))
	if v == "" || v == "hard" || v == "star" {
		return "trigger"
	}
	return v
}

// ---------------------------------------------------------------------------
// attribute system (sig-inferred; 6 base attrs: STR CON DEX IQ VIT POW)
// ---------------------------------------------------------------------------

// ORIG 0x51cf00 (complete, 30 lines): TW2_AOI_ANCHOR_NOROUND (0x16=22)
// TrimSpace == "1" -> return the value unrounded (pseudo returns the raw
// double; converted at the Go int boundary). Non-env branch is math.Floor
// in ORIG pseudo; the +0.5 half-up bias is not visible there (Floor operand
// degraded to a global byte in pseudo) and is kept from the existing port.
func BWRoundF(f float64) int {
	if strings.TrimSpace(os.Getenv("TW2_AOI_ANCHOR_NOROUND")) == "1" {
		return int(f)
	}
	if math.IsNaN(f) || math.IsInf(f, 0) {
		return 0
	}
	return int(math.Floor(f + 0.5))
}

func AttrAddSum(add [6]int) int {
	s := 0
	for _, v := range add {
		s += v
	}
	return s
}

func AttribPointSpentByAdd(add [6]int) int { return AttrAddSum(add) }

// AttribPointForLevel returns attribute points granted by a level.
func AttribPointForLevel(level int) int {
	if level < 1 {
		return 0
	}
	return 5 + (level-1)/5
}

// AttribPointsLeft returns unspent points for a character.
func AttribPointsLeft(spent int, level int) int {
	left := AttribPointForLevel(level) - spent
	if left < 0 {
		return 0
	}
	return left
}

// AttrPointCost returns the cost of the next attribute point at level.
func AttrPointCost(level int) int {
	c := 1 + level/10
	if c < 1 {
		c = 1
	}
	return c
}

// AttrPointCostFor returns the cost of adding to attribute idx at level.
func AttrPointCostFor(idx, level int) int {
	if idx < 0 || idx > 5 {
		return AttrPointCost(level)
	}
	// IQ/VIT cost slightly more past the first few points.
	c := AttrPointCost(level)
	if idx == 3 || idx == 4 {
		c++
	}
	return c
}

// AttrProbeEnabled — R52 verdict (round-6A): enabled iff the env value is
// exactly "1" (the loose EnvBool on/yes/true acceptance is falsified).
func AttrProbeEnabled() bool { return strings.TrimSpace(os.Getenv("TW2_ATTR_PROBE")) == "1" }

// ServerTimeEnabled — R246 verdict: TW2_SERVER_TIME default ON.
func ServerTimeEnabled() bool { return EnvBool("TW2_SERVER_TIME", true) }

// PwdGateMS is the login password-gate window in ms (R195: default 400ms;
// 0 disables the gate and reverts to instant charlist).
func PwdGateMS() int { return EnvIntMin("TW2_PWD_GATE_MS", 400, 0) }

// AttrRepushMS returns the attribute-repush schedule (R209 verdict:
// default multi-point [1000,4000,10000,20000]; env "0" -> [0]; a single
// value -> [that value]).
func AttrRepushMS() []int {
	v := strings.TrimSpace(os.Getenv("TW2_ATTR_REPUSH"))
	if v == "" {
		return []int{1000, 4000, 10000, 20000}
	}
	var out []int
	for _, part := range strings.Split(v, ",") {
		part = strings.TrimSpace(part)
		if part == "" {
			continue
		}
		n, err := strconv.Atoi(part)
		if err != nil || n < 0 {
			continue
		}
		out = append(out, n)
	}
	if len(out) == 0 {
		return []int{0}
	}
	return out
}

// R96 verdict (round-6A): jump radius 5m, cooldown 5s, resend gap 1000ms.
func JumpRadiusM() float64   { return EnvFloatMin("TW2_JUMP_R", 5.0, 0) }
func JumpCDMS() int          { return EnvIntMin("TW2_JUMP_CD", 5000, 0) }
func JumpGapMS() int         { return EnvIntMin("TW2_JUMP_GAP", 1000, 0) }
func DerivedProbeEnabled() bool   { return EnvBool("TW2_DERIVED_PROBE", false) }
func AttrPropResendMs() int       { return EnvIntMin("TW2_ATTR_PROP_RESEND_MS", 250, 50) }

// AttrMemberPktsMode reads TW2_ATTR_MEMBER_PKTS: a decimal 0..3 mode code
// (recovered: EnvInt, clamped to the 0..3 range).
func AttrMemberPktsMode() int {
	n := EnvInt("TW2_ATTR_MEMBER_PKTS", 0)
	if n < 0 {
		return 0
	}
	if n > 3 {
		return 3
	}
	return n
}

// ChatChannelSetChannels parses the chat-channel set id list from a string.
func ChatChannelSetChannels(s string) []int { return parseDPIDs(s) }

// schoolAttrBase is the ORIG g_c58640 school base-attribute map, decoded
// from config--init (tw2106serverc @0x5292e0 region): each map value is
// {field_0 u64, field_8 u32} = 6 packed u16 (LE). Schools 1-8 only; school
// 0/9 are ABSENT from the map -> ORIG AttrBaseForLevel uses the packed
// default 0xa000a000a000a = [10,10,10,10,10,10].
//
//	ORIG init hex (field_0 u64 / field_8 u32):
//	  s1 0xa000a002f003b / 0xa0028   s2 0x1e000a003b002b / 0xa0023
//	  s3 0xa000a0018002f / 0x23003b   s4 0xa000a000a002b / 0x3b002b
//	  s5 0x28002b0023001e / 0x230023   s6 0x2b003b000a000a / 0xa002b
//	  s7 0x2b002b002b000a / 0xa002b   s8 0x18002f0018002f / 0xa002f
var schoolAttrBase = map[int][6]int{
	1: {59, 47, 10, 10, 40, 10},
	2: {43, 59, 10, 30, 35, 10},
	3: {47, 24, 10, 10, 59, 35},
	4: {43, 10, 10, 10, 43, 59},
	5: {30, 35, 43, 40, 35, 35},
	6: {10, 10, 59, 43, 43, 10},
	7: {10, 43, 43, 43, 43, 10},
	8: {47, 24, 47, 24, 47, 10},
}

// defaultAttrBase is the ORIG map-miss fallback (school 0/9): [10 x6].
var defaultAttrBase = [6]int{10, 10, 10, 10, 10, 10}

// AttrBaseForLevelSchool reproduces ORIG config.AttrBaseForLevel
// (tw2106serverc @0x51eb20, extract/decompiled/config--AttrBaseForLevel.c):
//
//	L <= 10 (school-independent):
//	    a = min(3L+3, 10)
//	    v11 = 6 if L <= 3 else min(3L-3, 10)
//	    out = [a, a, v11, v11, v11, v11]
//	L > 10:
//	    base = schoolAttrBase[school] (default [10 x6] when absent)
//	    per attribute i, b = base[i]:
//	      b <= 10            -> 10
//	      b > 10 and L < 50  -> 10 + (L-10)(b-10)/40
//	                          (ORIG integer form: x=(L-10)(b-10), signed-magic
//	                           read v27=(int64)0xccc..cd*x>>64,
//	                           result=(int64)(v27+x)>>5-(x>>63)+10 == 10+x/40)
//	      b > 10 and L >= 50 -> b
func AttrBaseForLevelSchool(level, school int) [6]int {
	if level < 1 {
		level = 1
	}
	var out [6]int
	if level <= 10 {
		a := 3*level + 3
		if a > 10 {
			a = 10
		}
		v11 := 6
		if level > 3 {
			v11 = 3*level - 3
			if v11 > 10 {
				v11 = 10
			}
		}
		return [6]int{a, a, v11, v11, v11, v11}
	}
	base, ok := schoolAttrBase[school]
	if !ok {
		base = defaultAttrBase
	}
	for i := 0; i < 6; i++ {
		b := base[i]
		if b <= 10 {
			out[i] = 10
			continue
		}
		if level < 50 {
			// ORIG signed-magic idiom == 10 + x/40; the unsigned reading
			// (4x/5 then >>5) inflated lv11–49 by ≈2.25× and broke
			// monotonicity vs the lv50 base (audit C-1).
			out[i] = 10 + ((level-10)*(b-10))/40
		} else {
			out[i] = b
		}
	}
	return out
}

// BaseAttributeBuf returns the base attribute buffer for a level (school 0
// default path). Use AttrBaseForLevelSchool for school-aware attrs.
func BaseAttributeBuf(level int) [6]int { return AttrBaseForLevelSchool(level, 0) }

// AttributeSlots13 builds the ORIG e4 13×u16 attribute vector
// [b0..b5, b0, b1, b2, b2, b3, b4, b5] — slot 9 repeats b2 — from the
// levelled base attrs plus 加点 (golden1222 lv1=13×6, lv10=13×10,
// lv70 slots 6-12 = b0 b1 b2 b2 b3 b4 b5; pk-8fcefc1a).
func AttributeSlots13(base, alloc [6]int) [13]int {
	var b [6]int
	for i := range base {
		b[i] = base[i] + alloc[i]
	}
	pat := [7]int{0, 1, 2, 2, 3, 4, 5}
	var out [13]int
	for i := 0; i < 6; i++ {
		out[i] = b[i]
	}
	for i, p := range pat {
		out[6+i] = b[p]
	}
	return out
}

// AttributeBufForLevel returns the full attribute buffer (base+grow) for a
// level. The grow term is a Go-reconstruction artifact; ORIG AttrBaseFinal
// has no grow (see AttrBaseFinalSchool).
func AttributeBufForLevel(level int) [6]int { return buildAttrStd(level) }

func buildAttrStd(level int) [6]int {
	base := BaseAttributeBuf(level)
	grow := [6]float64{2.0, 1.6, 1.2, 1.4, 1.0, 1.0}
	var out [6]int
	for i := range base {
		out[i] = BWRoundF(float64(base[i]) + grow[i]*float64(level))
	}
	return out
}

func AttrBaseForLevel(level int) [6]int { return AttrBaseForLevelSchool(level, 0) }

// AttrBaseFinalSchool reproduces ORIG config.AttrBaseFinal
// (@0x51f060): out[i] = clamp(AttrBaseForLevel(level,school)[i] + add[i],
// 0, 100), stored as u16. No grow term.
func AttrBaseFinalSchool(level, school int, add [6]int) [6]int {
	base := AttrBaseForLevelSchool(level, school)
	var out [6]int
	for i := range base {
		v := base[i] + add[i]
		if v < 0 {
			v = 0
		}
		if v > 100 {
			v = 100
		}
		out[i] = v
	}
	return out
}

func AttrGrowPct(grow [6]float64, level int) [6]float64 {
	var out [6]float64
	lf := float64(level)
	for i := range grow {
		out[i] = grow[i] * lf
	}
	return out
}

func AttrBaseFinal(base [6]int, add [6]int, grow [6]float64, level int) [6]int {
	var out [6]int
	for i := range base {
		out[i] = BWRoundF(float64(base[i]+add[i]) + grow[i]*float64(level))
	}
	return out
}

func AttributeBufFinal(base [6]int, add [6]int, level int) [6]int {
	var out [6]int
	for i := range base {
		out[i] = base[i] + add[i]
	}
	_ = level
	return out
}

func ProbeAttributeBuf(level int) [6]int { return AttributeBufForLevel(level) }

// ORIG 0x51ef00: single Sprintf with fixed format g_d08f5a (0x2b=43 bytes,
// read from the PE blob): "[力+%d 体+%d 魂+%d 念+%d 敏+%d 疾+%d]" — all six
// slots always printed, no zero-skip. Label order == attr slot order.
func AttrAddText(str, con, dex, iq, vit, pow int) string {
	return fmt.Sprintf("[力+%d 体+%d 魂+%d 念+%d 敏+%d 疾+%d]", str, con, dex, iq, vit, pow)
}

func AttrAddCost(attr, cur int) int {
	// progressive cost: every 5 points in an attribute adds +1 cost
	c := 1 + cur/5
	if c < 1 {
		c = 1
	}
	_ = attr
	return c
}

// ---------------------------------------------------------------------------
// derived stats
// ---------------------------------------------------------------------------

// Derived stats — ORIG formulas, verified against golden1222 entry frames
// #596-#598 (lv1/lv10/lv70; pk-8fcefc1a,
// reports/obs-v3.2/orig-attr-derived-evidence.md). Input is the six base-attr
// slots clamped at 100; with f0(x)=115x/200, f2(x)=3x/4, f45(x)=x+5*(x/10),
// f10(x)=x+x/10 (integer floor):
//   cb (0xcb PhyMagic)   = [f0(a0) f0(a0) a1 f2(a2) f2(a2) a3]
//   cc (0xcc HitAvoidCri) = [f45(a4) f10(a5) 2*(a4/10)]
//   cd (0xcd AttDef)      = [a1 a2 0…]
// The previous pow/iq-weighted formulas were a reconstruction guess
// contradicted by golden lv1 cb=[3,3,6,4,4,6].

func derivedAttrClamp(attr [6]int) [6]int {
	var a [6]int
	for i, v := range attr {
		if v > 100 {
			v = 100
		}
		a[i] = v
	}
	return a
}

func DerivedOfAttr(attr [6]int, idx int) int {
	a := derivedAttrClamp(attr)
	cb := [6]int{115 * a[0] / 200, 115 * a[0] / 200, a[1], 3 * a[2] / 4, 3 * a[2] / 4, a[3]}
	if idx < 0 || idx >= len(cb) {
		return 0
	}
	return cb[idx]
}

func DerivedStatsForAttr(attr [6]int) DerivedStats {
	var d DerivedStats
	a := derivedAttrClamp(attr)
	for i := range d.PhyMagic {
		d.PhyMagic[i] = DerivedOfAttr(attr, i)
	}
	d.HitAvoidCri = [3]int{a[4] + 5*(a[4]/10), a[5] + a[5]/10, 2 * (a[4] / 10)}
	d.AttDef = [8]int{a[1], a[2]}
	for i := range d.Heavy {
		d.Heavy[i] = BWRoundF(float64(a[0]) * (1 + float64(i)*0.1))
	}
	for i := range d.Resolve {
		d.Resolve[i] = BWRoundF(float64(a[1])*1.2 + float64(a[3])*0.3)
	}
	return d
}

func DerivedStatsForAttrWithEquip(attr [6]int, equip [6]int) DerivedStats {
	var summed [6]int
	for i := range attr {
		summed[i] = attr[i] + equip[i]
	}
	return DerivedStatsForAttr(summed)
}

// DerivedStatsForAttrWithEquipCombat adds the equipped items' combat fields
// straight into the derived slots (ORIG server.equipCombatOf →
// DerivedStatsForAttrWithEquip, reports/obs-v3.2/orig-equip-derived-evidence.md
// §1.2, pk-0fefd80c, golden 5-equipment-state 12-delta check §2): pmin/pmax/
// pdef/mmin/mmax/mdef → cb0..5, hit/avoid/cri → cc0..2, each a raw integer
// add, multi-piece summed; cd never sees equipment (§2.2); unknown item ids
// contribute 0. The unresolved cc1 Δ+7 (§3.2) is NOT compensated here.
func DerivedStatsForAttrWithEquipCombat(attr [6]int, equipIDs []int) DerivedStats {
	d := DerivedStatsForAttr(attr)
	for _, id := range equipIDs {
		c, ok := itemdata.CombatOf(id)
		if !ok {
			continue
		}
		d.PhyMagic[0] += c.PhyAtkMin
		d.PhyMagic[1] += c.PhyAtkMax
		d.PhyMagic[2] += c.PhyDef
		d.PhyMagic[3] += c.MagAtkMin
		d.PhyMagic[4] += c.MagAtkMax
		d.PhyMagic[5] += c.MagDef
		d.HitAvoidCri[0] += c.Hit
		d.HitAvoidCri[1] += c.Avoid
		d.HitAvoidCri[2] += c.Cri
	}
	return d
}

func DerivedStatsForLevel(level int) DerivedStats {
	return DerivedStatsForAttr(buildAttrStd(level))
}

func DerivedStatsForLevelOrProbe(level int) (DerivedStats, bool) {
	if DerivedProbeEnabled() {
		return DerivedStatsForLevel(level), true
	}
	return DerivedStatsForLevel(level), false
}

func DerivedStatsFinal(attr [6]int, level int) DerivedStats {
	d := DerivedStatsForAttr(attr)
	lf := 1 + float64(level)*0.02
	for i := range d.PhyMagic {
		d.PhyMagic[i] = BWRoundF(float64(d.PhyMagic[i]) * lf)
	}
	for i := range d.HitAvoidCri {
		d.HitAvoidCri[i] = BWRoundF(float64(d.HitAvoidCri[i]) * lf)
	}
	for i := range d.AttDef {
		d.AttDef[i] = BWRoundF(float64(d.AttDef[i]) * lf)
	}
	for i := range d.Heavy {
		d.Heavy[i] = BWRoundF(float64(d.Heavy[i]) * lf)
	}
	for i := range d.Resolve {
		d.Resolve[i] = BWRoundF(float64(d.Resolve[i]) * lf)
	}
	return d
}

func DerivedStatsFinalOrProbe(attr [6]int, level int) (DerivedStats, bool) {
	if DerivedProbeEnabled() {
		return DerivedStatsFinal(attr, level), true
	}
	return DerivedStatsFinal(attr, level), false
}

func DerivedStatsWithEquip(attr [6]int, equip [6]int, level int) DerivedStats {
	var summed [6]int
	for i := range attr {
		summed[i] = attr[i] + equip[i]
	}
	return DerivedStatsFinal(summed, level)
}

// ---------------------------------------------------------------------------
// HP / SP / speed
// ---------------------------------------------------------------------------

// hpSchools — ORIG g_197e280, 8 entries read from tw2server.exe
// (be8c7450…8c45) .rdata f64 constants (orig-attr-curve-evidence.md §1.2,
// pk-c58081b5). Schools 0/9 ABSENT — ORIG map miss falls to the §1.4
// simple form; no made-up defaults.
var hpSchools = map[int]hpSchoolParams{
	1: {BaseHP60: 2767.30, CBlood: 5.0},
	2: {BaseHP60: 2531.53, CBlood: 4.5},
	3: {BaseHP60: 2700.92, CBlood: 4.3},
	4: {BaseHP60: 2917.48, CBlood: 4.3},
	5: {BaseHP60: 2463.78, CBlood: 3.7},
	6: {BaseHP60: 2253.69, CBlood: 3.5},
	7: {BaseHP60: 2343.92, CBlood: 3.7},
	8: {BaseHP60: 2962.24, CBlood: 4.0},
}

func HPBaseHP60Min() float64 { return 0.9 }
func HPBaseHP60Max() float64 { return 1.15 }
func HPCBloodMin() float64   { return 0.9 }
func HPCBloodMax() float64   { return 1.3 }

func hpMinMax(school int) (float64, float64) {
	p, ok := hpSchools[school]
	if !ok {
		return HPBaseHP60Min(), HPCBloodMax()
	}
	return p.BaseHP60, p.CBlood
}

// HPSchoolLevelBase — ORIG config.HPSchoolLevelBase @0x527500
// (orig-attr-curve-evidence.md §1.3): interp = 173 − f8·10; lv ≤ 10 →
// interp; lv > 10 → interp + (f0 − interp)·(lv−10)/50 (lv60 → f0 exactly).
// School miss → 9·max(lv,1)+83.
func HPSchoolLevelBase(school, level int) float64 {
	p, ok := hpSchools[school]
	if !ok {
		if level < 1 {
			level = 1
		}
		return float64(9*level + 83)
	}
	interp := 173.0 - p.CBlood*10.0
	if level <= 10 {
		return interp
	}
	return interp + (p.BaseHP60-interp)*float64(level-10)/50.0
}

// MaxHPFor — ORIG config.MaxHPFor @0x527640 (orig-attr-curve-evidence.md
// §1.4). lv ≤ 10 or school not in hpSchools → integer simple form
// ((5·(attr/10)+100)·(9·lv+83)/100, attr/10 integer division); else float
// path with (attr/10)·0.05 + 1 factor, truncating, floor 1.
func MaxHPFor(level, school, attr int) int {
	p, ok := hpSchools[school]
	if level <= 10 || !ok {
		return ((5*(attr/10) + 100) * (9*level + 83)) / 100
	}
	v := (float64(attr/10)*0.05 + 1.0) * (float64(attr)*p.CBlood + HPSchoolLevelBase(school, level))
	if v <= 1.0 {
		return 1
	}
	return int(v)
}

// MaxHPForSchool — ORIG config.MaxHPForSchool @0x520b20
// (orig-attr-curve-evidence.md §1.5): attr[1] of AttrBaseForLevel
// (struct offset +2 u16) → MaxHPFor.
func MaxHPForSchool(school, level int) int {
	return MaxHPFor(level, school, AttrBaseForLevelSchool(level, school)[1])
}

func MaxHPForSchoolAdd(school, level, add int) int {
	// Not evidence-locked by the attr-curve report (and currently
	// caller-free); kept in shape, only adapted to the float ORIG base.
	hp := int(HPSchoolLevelBase(school, level))
	_, cblood := hpMinMax(school)
	return hp + BWRoundF(float64(add)*20*cblood)
}

// MaxHPForAttrib — ORIG @0x520ac0 (orig-attr-curve-evidence.md §5):
// attr doubles as the level argument; integer simple form.
func MaxHPForAttrib(attr int) int {
	lv := attr
	if lv < 1 {
		lv = 1
	}
	return ((5*(attr/10) + 100) * (9*lv + 83)) / 100
}

// MaxSPForSchool — ORIG config.MaxSPForSchool @0x520ba0
// (orig-attr-curve-evidence.md §2): attr[3] of AttrBaseForLevel (struct
// offset +6 u16); integer form, no school table, no float.
func MaxSPForSchool(school, level int) int {
	attr := AttrBaseForLevelSchool(level, school)[3]
	if level < 1 {
		level = 1
	}
	return ((5*(attr/10) + 100) * (28*level + 212)) / 100
}

func MaxSPForSchoolAdd(school, level, add int) int {
	sp := MaxSPForSchool(school, level)
	return sp + add*2
}

// MaxLoadFinal — ORIG config.DerivedOfAttr @0x51f980 −0x58 slot
// (orig-attr-curve-evidence.md §3): pure str·20; str arrives clamped
// 0..100 from AttrBaseFinal. No independent level/school term.
func MaxLoadFinal(str int, level int) int {
	if str < 0 {
		str = 0
	}
	return str * 20
}

func SkillQiXingReviveHPPct(level int) int {
	pct := 20 + level/2
	if pct > 80 {
		pct = 80
	}
	return pct
}

// IsReservedEID reports whether an entity id is reserved (system range).
func IsReservedEID(id int64) bool {
	return id <= 0 || id < 0x100000 || id >= 0x7fffffff00000000
}

func HitPctMerged(baseHit, dex, level int) int {
	return BWRoundF(float64(baseHit) + float64(dex)*0.8 + float64(level)*0.5)
}

func MissPerMilleOfBase(base int) int {
	if base <= 0 {
		return 1000
	}
	m := 1000 - base/2
	if m < 50 {
		m = 50
	}
	return m
}

func MissPerMilleOfDodge(dodge int) int {
	m := 1000 - dodge*3
	if m < 50 {
		m = 50
	}
	if m > 1000 {
		m = 1000
	}
	return m
}

func ReduceDamage(def, atk int) int {
	if def <= 0 {
		return atk
	}
	red := atk * 100 / (100 + def*2)
	if red < 1 {
		red = 1
	}
	return red
}

// ORIG 0x5212e0 (complete pseudo, 22 lines): TW2_MOVE_SPEED (0xe=14) -> TrimSpace;
// empty -> 0x14a=330; Atoi err or >0xffff -> 330; else the parsed value.
// The previous "agi-scaled formula" was invented glue (no ORIG basis).
func MoveSpeed() int {
	if v := strings.TrimSpace(os.Getenv("TW2_MOVE_SPEED")); v != "" {
		if n, err := strconv.Atoi(v); err == nil && n > 0 && n <= 0xffff {
			return n
		}
	}
	return 330
}

// AttackSpeed mirrors config.AttackSpeed @0x5213e0 (complete 22-line pseudo):
// read env TW2_ATK_SPEED (13-char name verified in the PE string blob),
// TrimSpace; empty -> 48; Atoi; parse error or value > 0xffff -> 48; else the
// env value. ORIG takes no agi argument and has NO speed formula — the old
// Go 1+agi*0.004 cap 3.0 body was un-ORIG glue (audit-status-c5:211
// FLAGGED: env override missing).
func AttackSpeed() int {
	v := strings.TrimSpace(os.Getenv("TW2_ATK_SPEED"))
	if v == "" {
		return 48
	}
	n, err := strconv.Atoi(v)
	if err != nil || n > 0xffff {
		return 48
	}
	return n
}

// ORIG 0x521360 (complete pseudo): TW2_RIDE_SPEED (0xe=14) -> TrimSpace;
// empty -> 0x1ef=495; Atoi err or >0xffff -> 495; else the parsed value.
// The previous "base*1.6 cap 15" formula was invented glue.
func RideMoveSpeed() int {
	if v := strings.TrimSpace(os.Getenv("TW2_RIDE_SPEED")); v != "" {
		if n, err := strconv.Atoi(v); err == nil && n > 0 && n <= 0xffff {
			return n
		}
	}
	return 495
}

func RideAttrTripleLoaded() bool { return EnvBool("TW2_RIDE_ATTR_LOADED", true) }

func SpeedAttackForDogPct(pct int) float64 { return 1 + float64(pct)/100 }
func SpeedMoveForDogPct(pct int) float64   { return 1 + float64(pct)/100 }

func ResolveAttackState(state int) int {
	// normalize attack state bits: 0=idle 1=windup 2=strike 3=recover
	if state < 0 || state > 3 {
		return 0
	}
	return state
}

// ---------------------------------------------------------------------------
// school / weapon / team
// ---------------------------------------------------------------------------

var schoolNames = [6]string{"Shaolin", "Wudang", "Emei", "Beggar", "Gaibang", "Tangmen"}

func SchoolNameOf(school int) string {
	if school < 0 || school >= len(schoolNames) {
		return "Unknown"
	}
	return schoolNames[school]
}

// ORIG 0x51c8c0 (complete, 14 lines): returns EnvBool("TW2_WEAPON_ALIAS_ALL").
// ORIG EnvBool default bool is invisible (arguments inferred); false chosen.
// The previous hardcoded alias list was invented.
func WeaponAliasAll() bool {
	return EnvBool("TW2_WEAPON_ALIAS_ALL", false)
}

// ORIG 0x51c880 (complete, 14 lines): returns EnvNotOff("TW2_WEAPON_ALIAS").
// The previous hardcoded ["arrow","bolt"] list was invented.
func WeaponAliasQuiver() bool {
	return EnvNotOff("TW2_WEAPON_ALIAS")
}

// Team reads the team configuration from env into a TeamCfgT (recovered
// key set: TW2_TEAM_ON/MAX/DIST/EXP/EXP_STEP/EXP_FLOOR/EXP_RATIO/EXP_BASE/
// MOTION/HARD_HI/PANEL_MS).
func Team() TeamCfgT {
	return TeamCfgT{
		On:       EnvNotOff("TW2_TEAM_ON"),
		Max:      EnvIntMin("TW2_TEAM_MAX", 5, 1),
		Dist:     EnvFloatMin("TW2_TEAM_DIST", 30, 1),
		ExpOn:    EnvNotOff("TW2_TEAM_EXP"),
		ExpStep:  EnvFloatMin("TW2_TEAM_EXP_STEP", 0, 0),
		ExpFloor: EnvIntMin("TW2_TEAM_EXP_FLOOR", 1, 0),
		ExpRatio: EnvFloatMin("TW2_TEAM_EXP_RATIO", 0, 0),
		ExpBase:  EnvStr("TW2_TEAM_EXP_BASE", "member"),
		Motion:   EnvBool("TW2_TEAM_MOTION", true),
		HardHi:   EnvIntMin("TW2_TEAM_HARD_HI", 3, 0),
		PanelMS:  EnvIntMin("TW2_TEAM_PANEL_MS", 2000, 0),
	}
}

// TeamExpBaseIsMember reports whether team exp is based on membership.
func (t TeamCfgT) TeamExpBaseIsMember() bool {
	return strings.EqualFold(strings.TrimSpace(t.ExpBase), "member")
}

// PinTeam returns the pinned (party-leader) member name for a team roster,
// or "" when nothing is pinned.
func PinTeam(members []string) string {
	for _, m := range members {
		if strings.HasPrefix(m, "*") {
			return strings.TrimPrefix(m, "*")
		}
	}
	return ""
}

// AoiMaxPlayersSummary renders the AOI max-players setting for logs.
func AoiMaxPlayersSummary(cfg AOICfgT) string {
	if !cfg.Enabled {
		return "aoi=off"
	}
	return "aoi=maxPlayers:" + strconv.Itoa(cfg.MaxPlayers)
}

// AoiRadiusSummary renders the AOI radius settings for logs.
func AoiRadiusSummary(cfg AOICfgT) string {
	return "aoi=radius:" + strconv.FormatFloat(cfg.Radius, 'g', -1, 64)
}

// NpcAoiSummary renders the NPC AOI subset for logs.
func NpcAoiSummary(cfg AOICfgT) string {
	if cfg.NpcAoiOff() {
		return "npcAoi=off"
	}
	return "npcAoi=on"
}

// NpcAoiOff is a helper predicate (sig-inferred).
func (c AOICfgT) NpcAoiOff() bool { return !c.GridOn }

// PetSummary renders the pet AOI subset for logs.
func PetSummary(cfg AOICfgT) string {
	if cfg.ChatRelay {
		return "pet=relay"
	}
	return "pet=local"
}