package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"

	"tx2/cmd/svclib"
	"tx2/internal/config"
)

// cfg is the decompile-verified cluster configuration (main.loadCfg).
// The binary's loadCfg reads NO ini file for its own knobs: everything comes
// from TW2_CLUSTER_* env vars with the defaults and clamps below
// (extract/decompiled/tw2cluster--loadCfg.c):
//
//	TW2_CLUSTER_TICK_MS          default 2000   clamp >= 500
//	TW2_CLUSTER_GRACE_MS         default 25000  clamp >= 1
//	TW2_CLUSTER_UNHEALTHY_N      default 3      clamp >= 1
//	TW2_CLUSTER_BACKOFF_MS       default 2000   clamp >= 500
//	TW2_CLUSTER_BACKOFF_MAX_MS   default 30000  clamp >= BACKOFF_MS
//	TW2_CLUSTER_WINDOW_S         default 300    clamp >= 0
//	TW2_CLUSTER_MAX_RESTARTS     default 8      clamp >= 1
//	TW2_CLUSTER_FATAL_RETRY_MS   default 60000  clamp >= 0
//	TW2_CLUSTER_START_GAP_MS     default 400    clamp >= 0
//	TW2_CLUSTER_STAT_MS          default 60000  clamp >= 0
//	TW2_CLUSTER_AUTOSTART        default 1      (bool)
//	TW2_CLUSTER_PROBE_TIMEOUT_MS default 1500   clamp >= 200
//	TW2_CLUSTER_PROBE_FAIL_N     default 2      clamp >= 0
//	TW2_CLUSTER_BEAT_STALE_MS    default 6000   clamp >= 0
//	TW2_CLUSTER_CRASH_TAIL_LINES default 200   clamp >= 1 (crash capture tail)
//	TW2_CLUSTER_CRASH_DIR        default ~/rea-work/tx2/crash
type cfg struct {
	tickMS         int
	graceMS        int
	unhealthyN     int
	backoffMS      int
	backoffMaxMS   int
	windowS        int
	maxRestarts    int
	fatalRetryMS   int
	startGapMS     int
	statMS         int
	autostart      bool
	probeTimeoutMS int
	probeFailN     int
	beatStaleMS    int
	crashTailLines int
	crashDir       string
}

func envIntClamp(key string, def, min int) int {
	v := strings.TrimSpace(os.Getenv(key))
	if v == "" {
		return def
	}
	n, err := strconv.Atoi(v)
	if err != nil {
		return def
	}
	if n < min {
		return min
	}
	return n
}

func envBool(key string, def bool) bool {
	v := strings.TrimSpace(os.Getenv(key))
	if v == "" {
		return def
	}
	return v == "1" || strings.EqualFold(v, "true") || strings.EqualFold(v, "on")
}

// loadCfg reads the cluster configuration (main.loadCfg, env-driven).
func loadCfg() *cfg {
	c := &cfg{
		tickMS:         envIntClamp("TW2_CLUSTER_TICK_MS", 2000, 500),
		graceMS:        envIntClamp("TW2_CLUSTER_GRACE_MS", 25000, 1),
		unhealthyN:     envIntClamp("TW2_CLUSTER_UNHEALTHY_N", 3, 1),
		backoffMS:      envIntClamp("TW2_CLUSTER_BACKOFF_MS", 2000, 500),
		backoffMaxMS:   envIntClamp("TW2_CLUSTER_BACKOFF_MAX_MS", 30000, 500),
		windowS:        envIntClamp("TW2_CLUSTER_WINDOW_S", 300, 0),
		maxRestarts:    envIntClamp("TW2_CLUSTER_MAX_RESTARTS", 8, 1),
		fatalRetryMS:   envIntClamp("TW2_CLUSTER_FATAL_RETRY_MS", 60000, 0),
		startGapMS:     envIntClamp("TW2_CLUSTER_START_GAP_MS", 400, 0),
		statMS:         envIntClamp("TW2_CLUSTER_STAT_MS", 60000, 0),
		autostart:      envBool("TW2_CLUSTER_AUTOSTART", true),
		probeTimeoutMS: envIntClamp("TW2_CLUSTER_PROBE_TIMEOUT_MS", 1500, 200),
		probeFailN:     envIntClamp("TW2_CLUSTER_PROBE_FAIL_N", 2, 0),
		beatStaleMS:    envIntClamp("TW2_CLUSTER_BEAT_STALE_MS", 6000, 0),

		crashTailLines: envIntClamp("TW2_CLUSTER_CRASH_TAIL_LINES", 200, 1),
		crashDir:       strings.TrimSpace(os.Getenv("TW2_CLUSTER_CRASH_DIR")),
	}
	if c.backoffMaxMS < c.backoffMS {
		c.backoffMaxMS = c.backoffMS
	}
	return c
}

// loadCfgIni additionally parses cluster.ini for the Go-side roster/env blocks
// (svclib.LoadConf). The shipped binary does not read an ini for its knobs;
// this is kept so conf-test/cluster.ini [env]/[service] sections still work.
func loadCfgIni(path string) *svclib.Conf {
	p := svclib.ConfPath(path)
	c, err := svclib.LoadConf(p)
	if err != nil {
		return &svclib.Conf{Path: p, ShutdownMS: 8000}
	}
	return c
}

// topo is the parsed process topology (main.loadTopo/parseTopo).
type topo struct {
	maps     []svclib.MapEntry
	registry string
	db       string
	login    int
	baseapp  int
	gm       int
	publicIP string
	root     string
}

func (t *topo) defaults() {
	t.registry = config.RegistryAddr()
	t.db = config.DBAddr()
	t.login = 32200
	t.baseapp = 32201
	t.gm = 8081
}

var tpErr error

// loadTopo reads data/ports.xml for the map roster and endpoints.
// On failure main prints "❌ 拓扑失败：%v" and exits 1 (main.c); the Go
// port falls back to defaults like the binary's parseTopo tolerance path.
func loadTopo(portsXML string) *topo {
	t := &topo{}
	t.root = svclib.Root()
	p := portsXML
	if p == "" {
		p = svclib.PortsXML("")
	}
	pf, err := config.LoadPorts(p)
	if err != nil {
		tpErr = err
		t.defaults()
		t.maps = svclib.LoadMaps(p)
		return t
	}
	t.publicIP = pf.Public.IP
	t.registry = joinHostPort(pf.Registry.Host, pf.Registry.Port, config.RegistryAddr())
	t.db = joinHostPort(pf.DB.Host, pf.DB.Port, config.DBAddr())
	t.login = pf.Ports.Login
	t.baseapp = pf.Ports.BaseApp
	t.gm = pf.Ports.GM
	t.maps = svclib.LoadMaps(p)
	return t
}

func joinHostPort(host string, port int, def string) string {
	if port <= 0 {
		return def
	}
	h := strings.TrimSpace(host)
	if h == "" {
		h = "127.0.0.1"
	}
	return fmt.Sprintf("%s:%d", h, port)
}
