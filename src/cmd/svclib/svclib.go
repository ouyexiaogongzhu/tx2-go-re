// Package svclib holds helpers shared by the tw2 cmd mains (tw2cluster,
// tw2ctl and the service binaries). Recovered layout: D:/tx2-go/cmd/*.
package svclib

import (
	"bufio"
	"fmt"
	"io"
	"net"
	"os"
	"os/exec"
	"os/signal"
	"path/filepath"
	"sort"
	"strconv"
	"strings"
	"sync"
	"sync/atomic"
	"syscall"
	"time"

	"tx2/internal/cluster"
	"tx2/internal/config"
	"tx2/internal/logg"
	"tx2/internal/obs"
	"tx2/internal/obstrace"
)

// Version is stamped into every binary.
const Version = "tx2-go-re 0.1.0 (task8)"

// Root resolves the package root: TW2_ROOT env, else the exe dir (or its
// parent when the exe lives in bin/).
func Root() string {
	if r := strings.TrimSpace(os.Getenv("TW2_ROOT")); r != "" {
		return r
	}
	exe, err := os.Executable()
	if err == nil {
		d := filepath.Dir(exe)
		if filepath.Base(d) == "bin" {
			d = filepath.Dir(d)
		}
		return d
	}
	wd, _ := os.Getwd()
	return wd
}

// Dir joins a path under the package root.
func Dir(sub string) string { return filepath.Join(Root(), sub) }

// EnsureDir creates and returns a directory under the package root.
func EnsureDir(sub string) string {
	d := Dir(sub)
	_ = os.MkdirAll(d, 0o755)
	return d
}

// ConfPath resolves the cluster.ini path.
func ConfPath(explicit string) string {
	if explicit != "" {
		return explicit
	}
	if p := strings.TrimSpace(os.Getenv("TW2_CLUSTER_INI")); p != "" {
		return p
	}
	return Dir("conf/cluster.ini")
}

// PortsXML resolves the ports.xml path.
func PortsXML(explicit string) string {
	if explicit != "" {
		return explicit
	}
	if p := strings.TrimSpace(os.Getenv("TW2_PORTS_XML")); p != "" {
		return p
	}
	cand := Dir("data/ports.xml")
	if _, err := os.Stat(cand); err == nil {
		return cand
	}
	return config.PortsPath()
}

// ---------------------------------------------------------------- cluster.ini

// Svc is one [section] of cluster.ini.
type Svc struct {
	Name   string
	Enable bool
	Exe    string
	Args   []string
}

// Zone is one [zoneN] section of cluster.ini (G12 per-zone spawn).
// ORIG server.ini lists 16 zones (北京/上海/廣東/...), each with its own
// login port pair starting at 32200 stepping 40; the Go cluster runs one
// gate process per zone, each binding its own port pair (zonePortsEnv).
type Zone struct {
	No     int
	Name   string
	Space  uint32
	Port   int // login port (0 → default 32200+40*(No-1))
	Base   int // baseapp port (0 → Port+1)
	Enable bool
	Exe    string
	Args   []string
}

// Conf is the parsed cluster.ini.
type Conf struct {
	Path       string
	ShutdownMS int
	Env        [][2]string
	Services   []Svc
	Zones      []Zone
}

// LoadConf parses cluster.ini (sections, key = value; the [env] block
// collects TW2_*/TW2 vars). Tolerates CRLF and ;/# comments.
// [zoneN] sections (G12 per-zone spawn) parse into Conf.Zones:
//
//	[zone2]
//	enable = 1
//	name = 天净沙
//	space = 2
//	port = 32240   (login; default 32200+40*(N-1))
//	base = 32241   (baseapp; default port+1)
func LoadConf(path string) (*Conf, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()
	c := &Conf{Path: path, ShutdownMS: 8000}
	section := ""
	zoneNo := 0
	sc := bufio.NewScanner(f)
	for sc.Scan() {
		line := strings.TrimSpace(sc.Text())
		if line == "" || strings.HasPrefix(line, ";") || strings.HasPrefix(line, "#") {
			continue
		}
		if strings.HasPrefix(line, "[") && strings.HasSuffix(line, "]") {
			section = strings.TrimSpace(line[1 : len(line)-1])
			zoneNo = 0
			if z, ok := parseZoneSection(section); ok {
				zoneNo = z
				c.ensureZone(zoneNo)
			}
			continue
		}
		i := strings.Index(line, "=")
		if i < 0 {
			continue
		}
		k := strings.TrimSpace(line[:i])
		v := strings.TrimSpace(line[i+1:])
		switch {
		case section == "cluster" && k == "shutdown_ms":
			c.ShutdownMS, _ = strconv.Atoi(v)
		case section == "env":
			c.Env = append(c.Env, [2]string{k, v})
		case zoneNo > 0:
			z := c.zonePtr(zoneNo)
			switch strings.ToLower(k) {
			case "enable":
				z.Enable = v == "1" || strings.EqualFold(v, "true") || strings.EqualFold(v, "on")
			case "exe":
				z.Exe = v
			case "args":
				z.Args = strings.Fields(v)
			case "name":
				z.Name = v
			case "space":
				n, _ := strconv.ParseUint(v, 10, 32)
				z.Space = uint32(n)
			case "port", "login":
				z.Port, _ = strconv.Atoi(v)
			case "base", "baseport":
				z.Base, _ = strconv.Atoi(v)
			}
		default:
			switch k {
			case "enable":
				on := v == "1" || strings.EqualFold(v, "true") || strings.EqualFold(v, "on")
				c.ensureSvc(section).Enable = on
			case "exe":
				c.ensureSvc(section).Exe = v
			case "args":
				c.ensureSvc(section).Args = strings.Fields(v)
			}
		}
	}
	if err := sc.Err(); err != nil {
		return nil, err
	}
	sort.SliceStable(c.Zones, func(i, j int) bool { return c.Zones[i].No < c.Zones[j].No })
	return c, nil
}

// parseZoneSection recognises [zoneN] / [zone.N] / [zone-N] section names.
func parseZoneSection(section string) (int, bool) {
	s := section
	for _, p := range []string{"zone", "Zone"} {
		s = strings.TrimPrefix(s, p)
	}
	s = strings.TrimLeft(s, ".-_) ")
	n, err := strconv.Atoi(s)
	if err != nil || n <= 0 || n > 64 {
		return 0, false
	}
	return n, true
}

func (c *Conf) ensureZone(no int) *Zone {
	for i := range c.Zones {
		if c.Zones[i].No == no {
			return &c.Zones[i]
		}
	}
	c.Zones = append(c.Zones, Zone{No: no, Exe: "bin/tw2gate"})
	return &c.Zones[len(c.Zones)-1]
}

func (c *Conf) zonePtr(no int) *Zone {
	for i := range c.Zones {
		if c.Zones[i].No == no {
			return &c.Zones[i]
		}
	}
	return c.ensureZone(no)
}

func (c *Conf) ensureSvc(name string) *Svc {
	for i := range c.Services {
		if c.Services[i].Name == name {
			return &c.Services[i]
		}
	}
	c.Services = append(c.Services, Svc{Name: name, Exe: "bin/tw2" + name})
	return &c.Services[len(c.Services)-1]
}

// Enabled returns the enabled services in boot order: dbmgr, gate, maps,
// game, chat, team, actcode, gm, then anything else.
func (c *Conf) Enabled() []Svc {
	byName := map[string]Svc{}
	for _, s := range c.Services {
		if s.Enable {
			byName[s.Name] = s
		}
	}
	var out []Svc
	take := func(n string) {
		if s, ok := byName[n]; ok {
			out = append(out, s)
			delete(byName, n)
		}
	}
	for _, n := range []string{"dbmgr", "gate"} {
		take(n)
	}
	// map sections (map-1, map-2, ...) come right after gate.
	for _, s := range c.Services {
		if s.Enable && strings.HasPrefix(s.Name, "map-") {
			out = append(out, s)
			delete(byName, s.Name)
		}
	}
	for _, n := range []string{"game", "chat", "team", "actcode", "gm"} {
		take(n)
	}
	for _, s := range c.Services {
		if s.Enable {
			if _, still := byName[s.Name]; still {
				out = append(out, s)
				delete(byName, s.Name)
			}
		}
	}
	return out
}

// ChildEnv builds the environment for a spawned child: current env plus the
// [env] block of cluster.ini.
func (c *Conf) ChildEnv() []string {
	env := os.Environ()
	for _, kv := range c.Env {
		env = append(env, kv[0]+"="+kv[1])
	}
	return env
}

// ---------------------------------------------------------------- topo (maps)

// MapEntry is one <map> of ports.xml.
type MapEntry struct {
	Space uint32
	Name  string
	Port  int
}

// LoadMaps reads the map roster from ports.xml.
func LoadMaps(portsXML string) []MapEntry {
	pf, err := config.LoadPorts(portsXML)
	if err != nil || pf == nil {
		return nil
	}
	var out []MapEntry
	for _, m := range pf.Maps {
		out = append(out, MapEntry{Space: m.Space, Name: m.Name, Port: m.Port})
	}
	return out
}

// ---------------------------------------------------------------- spawn/pids

// ------------------------------------------------------------ stdout ring

// Per-service stdout ring fed by Spawn's pump goroutine, so crash capture can
// snapshot a dead child's last output (lane crash-capture-stat 20261230).
// shortcut: cap is a fixed 512 lines, raise outCap if tails need to be longer.
var (
	outMu   sync.Mutex
	outRing = map[string][]string{}
	outCap  = 512
)

// NoteStdout records one stdout line for name (Spawn's pump; also the test
// seam).
func NoteStdout(name, line string) {
	outMu.Lock()
	defer outMu.Unlock()
	r := append(outRing[name], line)
	if len(r) > outCap {
		r = r[len(r)-outCap:]
	}
	outRing[name] = r
}

// StdoutTail returns the last n recorded stdout lines for name (oldest
// first); n <= 0 returns nil.
func StdoutTail(name string, n int) []string {
	if n <= 0 {
		return nil
	}
	outMu.Lock()
	defer outMu.Unlock()
	r := outRing[name]
	if len(r) > n {
		r = r[len(r)-n:]
	}
	out := make([]string, len(r))
	copy(out, r)
	return out
}

// PidPath returns run/<name>.pid.
func PidPath(name string) string { return filepath.Join(EnsureDir("run"), name+".pid") }

// HaltPath is the run/halt marker (suppresses restarts during shutdown).
func HaltPath() string { return filepath.Join(EnsureDir("run"), "halt") }

// Spawn starts exe as a detached child, pipes its output to prefix (usually
// os.Stdout with a per-service tag) and writes run/<name>.pid.
func Spawn(name, exe string, args, env []string, prefix io.Writer) (*os.Process, error) {
	abs := exe
	if !filepath.IsAbs(abs) {
		abs = filepath.Join(Root(), exe)
	}
	cmd := exec.Command(abs, args...)
	cmd.Env = env
	cmd.Dir = Root()
	cmd.SysProcAttr = spawnProcAttr()
	r, w, err := os.Pipe()
	if err != nil {
		return nil, err
	}
	cmd.Stdout = w
	cmd.Stderr = w
	if err := cmd.Start(); err != nil {
		_ = r.Close()
		_ = w.Close()
		return nil, fmt.Errorf("spawn %s: %w", exe, err)
	}
	_ = w.Close()
	go func() {
		br := bufio.NewReader(r)
		tag := "[" + name + "] "
		for {
			line, err := br.ReadString('\n')
			if line != "" {
				_, _ = fmt.Fprint(prefix, tag+line)
				NoteStdout(name, line)
			}
			if err != nil {
				_ = r.Close()
				return
			}
		}
	}()
	_ = os.WriteFile(PidPath(name), []byte(strconv.Itoa(cmd.Process.Pid)+"\n"), 0o644)
	return cmd.Process, nil
}

// ProcAddr reports whether pid is alive AND still the registered pid for
// <name> (run/<name>.pid). Used by the supervisor svcState.running
// (decompile-verified round 6B: Sup.kill validates the pid slot first).
func ProcAddr(name string, pid int) bool {
	if cur, err := ReadPid(name); err == nil && cur != pid {
		return false
	}
	proc, err := os.FindProcess(pid)
	if err != nil {
		return false
	}
	return pidAlive(proc.Pid)
}

// ProcAlive reports whether the pid in run/<name>.pid is alive.
func ProcAlive(name string) bool {
	pid, err := ReadPid(name)
	if err != nil {
		return false
	}
	p, err := os.FindProcess(pid)
	if err != nil {
		return false
	}
	return pidAlive(p.Pid)
}

// ReadPid reads run/<name>.pid.
func ReadPid(name string) (int, error) {
	b, err := os.ReadFile(PidPath(name))
	if err != nil {
		return 0, err
	}
	return strconv.Atoi(strings.TrimSpace(string(b)))
}

// RemovePid deletes run/<name>.pid.
func RemovePid(name string) { _ = os.Remove(PidPath(name)) }

// PidsByName returns every pid whose process name (comm) matches name
// exactly (pgrep -x). Used by tw2cluster halt to reap orphan children whose
// run/<name>.pid went stale or missing (fix-log 2026-12-28 觀察3: r5-era
// tw2chat/tw2team outlived `tw2cluster stop` because halt only trusted pid
// files).
func PidsByName(name string) []int {
	out, err := exec.Command("pgrep", "-x", name).Output()
	if err != nil {
		return nil // pgrep exit 1 = no match
	}
	var pids []int
	for _, f := range strings.Fields(string(out)) {
		if pid, err := strconv.Atoi(f); err == nil && pid > 0 {
			pids = append(pids, pid)
		}
	}
	return pids
}

// PidExe resolves /proc/<pid>/exe to the binary path. ok=false for dead,
// zombie (the exe link is already gone) or pid==self. A " (deleted)" suffix
// is trimmed so a binary overwritten on disk still matches by path.
func PidExe(pid int) (string, bool) {
	if pid <= 0 || pid == os.Getpid() {
		return "", false
	}
	dst, err := os.Readlink("/proc/" + strconv.Itoa(pid) + "/exe")
	if err != nil {
		return "", false
	}
	return strings.TrimSuffix(dst, " (deleted)"), true
}

// IsExe reports whether pid is a live (non-zombie) process running exactly
// exePath. Bounds stop sweeps to this conf's own children (#28: the old
// machine-wide pgrep -x killed same-named services of other confs; a stale
// pid file reused by an unrelated pid also matched).
func IsExe(pid int, exePath string) bool {
	dst, ok := PidExe(pid)
	return ok && dst == exePath
}

// SignalPid sends sig to an explicit pid, refusing to signal ourselves or
// non-positive pids (pgrep output may include garbage on a busy host).
func SignalPid(pid int, sig syscall.Signal) error {
	if pid <= 0 || pid == os.Getpid() {
		return fmt.Errorf("refusing to signal pid %d", pid)
	}
	p, err := os.FindProcess(pid)
	if err != nil {
		return err
	}
	return p.Signal(sig)
}

// Signal sends sig to the pid in run/<name>.pid.
func Signal(name string, sig syscall.Signal) error {
	pid, err := ReadPid(name)
	if err != nil {
		return err
	}
	p, err := os.FindProcess(pid)
	if err != nil {
		return err
	}
	return p.Signal(sig)
}

// ---------------------------------------------------------------- logging

// NewLogger builds a rotating logg.Logger for a service; file lives under
// log/ below the root unless it is absolute.
func NewLogger(svc string, file string) *logg.Logger {
	if file == "" {
		file = filepath.Join(EnsureDir("log"), svc+".log")
	}
	return logg.New(svc, true, file)
}

// EmitManifest prints the obs-l1 startup manifest line for a service.
// storeBackend: "remotedb" | "sqlite" | "none"; schemaContent is digested,
// never printed verbatim.
func EmitManifest(lg *logg.Logger, svc, storeBackend, schemaContent string) {
	obs.Emit(lg, obs.Input{
		Service:       svc,
		StoreBackend:  storeBackend,
		SchemaContent: schemaContent,
		ConfFiles:     []string{ConfPath(""), PortsXML("")},
		DBFile:        DBFile(),
		WireDir:       filepath.Join(Root(), "data", "wire"),
	})
}

// ---------------------------------------------------------------- cluster enroll

// Enroll connects to the registry and keeps the hello handshake alive in the
// background. Returns a stop func. Enrollment failure is logged, not fatal
// (the registry may still be booting).
func Enroll(lg *logg.Logger, kind cluster.Kind, name string, spaces []uint32, pingMS int) func() {
	addr := config.RegistryAddr()
	stop := make(chan struct{})
	var stopOnce sync.Once
	go func() {
		node, err := cluster.DialRetry(addr, cluster.Hello{Kind: kind, Name: name, Addr: "", Spaces: spaces}, lg, pingMS,
			nil, nil, nil, stop)
		if err != nil {
			lg.Errorf("enroll %s: dial %s: %v", name, addr, err)
			return
		}
		lg.Infof("enrolled in registry %s as %s(%s)", addr, name, cluster.Kind_String(kind))
		_ = node
	}()
	return func() {
		stopOnce.Do(func() { close(stop) })
	}
}

// ---------------------------------------------------------------- wait/signal

// WaitSignal blocks until SIGINT/SIGTERM then calls fn and returns.
func WaitSignal(fn func()) {
	ch := make(chan os.Signal, 1)
	signal.Notify(ch, syscall.SIGINT, syscall.SIGTERM)
	<-ch
	if fn != nil {
		fn()
	}
	// OBS-L5: bounded trace flush on exit; no-op unless tracing is enabled
	// and must never stall the shutdown path.
	obstrace.Shutdown()
}

// SleepMS pauses for ms milliseconds.
func SleepMS(ms int) {
	if ms <= 0 {
		return
	}
	time.Sleep(time.Duration(ms) * time.Millisecond)
}

// EnvInt reads an int env var with a default (config.EnvInt wrapper).
func EnvInt(key string, def int) int { return config.EnvInt(key, def) }

// EnvStr reads a string env var with a default.
func EnvStr(key, def string) string { return config.EnvStr(key, def) }

// DBFile resolves the SQLite database path (TW2_DB_FILE env or <root>/data/tw2.db).
func DBFile() string {
	if p := strings.TrimSpace(os.Getenv("TW2_DB_FILE")); p != "" {
		return p
	}
	return Dir("data/tw2.db")
}

// SchemaFile resolves the schema SQL path (TW2_SCHEMA env or <root>/data/schema.sql).
// Returns "" when absent (store.Migrate then only ensures built-in tables).
func SchemaFile() string {
	if p := strings.TrimSpace(os.Getenv("TW2_SCHEMA")); p != "" {
		return p
	}
	cand := Dir("data/schema.sql")
	if _, err := os.Stat(cand); err == nil {
		return cand
	}
	return ""
}

// ServeTCP binds addr and accepts connections in the background, logging each
// peer. Used by the thin services (chat/team/actcode/game/gm) so every process
// has an observable listening port. Returns the bound address.
// tcpConns counts ServeTCP accepts process-wide (silent-log lane #17
// heartbeat field; these thin services run one listener per process).
var tcpConns int64

// TCPConns returns the ServeTCP accept count since boot.
func TCPConns() int64 { return atomic.LoadInt64(&tcpConns) }

// Heartbeat starts a 60s low-frequency liveness ticker (silent-log lane
// #17): 靜默＝盲區，心跳先證活 — reports even when idle. fields() renders
// the current activity counters; the ticker lives for the process lifetime
// (daemons exit via WaitSignal, so no stop handle is needed).
func Heartbeat(lg *logg.Logger, name string, fields func() string) {
	sec := config.EnvInt("TW2_HEARTBEAT_SEC", 60)
	if sec <= 0 {
		sec = 60
	}
	start := time.Now()
	go func() {
		t := time.NewTicker(time.Duration(sec) * time.Second)
		defer t.Stop()
		for range t.C {
			lg.Infof("heartbeat up_s=%d %s", int(time.Since(start).Seconds()), fields())
		}
	}()
}

func ServeTCP(lg *logg.Logger, name, addr string) string {
	ln, err := net.Listen("tcp", addr)
	if err != nil {
		lg.Errorf("%s listen %s: %v", name, addr, err)
		return ""
	}
	go func() {
		for {
			nc, err := ln.Accept()
			if err != nil {
				return
			}
			atomic.AddInt64(&tcpConns, 1)
			lg.Infof("%s console conn from %s", name, nc.RemoteAddr())
			_ = nc.Close()
		}
	}()
	return ln.Addr().String()
}
