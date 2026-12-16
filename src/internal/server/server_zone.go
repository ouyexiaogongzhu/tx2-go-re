// server_zone.go — G12: 16-zone server.ini parsing + zone→space routing,
// ported from zword config--*.c (server.ini parse), cluster--*.c (zone/
// space routing) and tw2cluster--loadCfg.c ([zone] sections).
//
// Original deployment: server.ini lists 16 zones (北京/上海/廣東/...),
// each with its own login/baseapp port pair starting at 32200 stepping 40
// (32200, 32240, ... 32800). The Go reconstruction ran a single zone
// (space 1) on 32200/32201. This file parses the ini (tolerating both
// [zoneN] sections and zone=N key lines), maps zone→space, and exposes the
// roster for the client server-select and the cluster supervisor.
package server

import (
	"bufio"
	"fmt"
	"os"
	"path/filepath"
	"sort"
	"strconv"
	"strings"
	"sync"

	"tx2/internal/config"
)

// Zone is one server.ini zone entry.
type Zone struct {
	No        int    `json:"no"`
	Name      string `json:"name"`
	Space     uint32 `json:"space"`
	LoginPort int    `json:"loginPort"`
	BasePort  int    `json:"basePort"`
	IP        string `json:"ip"`
}

// Address returns the host:port client dials for this zone's login channel.
func (z Zone) Address() string {
	ip := z.IP
	if ip == "" {
		ip = "0.0.0.0"
	}
	return fmt.Sprintf("%s:%d", ip, z.LoginPort)
}

// BaseAddress returns the baseapp channel address.
func (z Zone) BaseAddress() string {
	ip := z.IP
	if ip == "" {
		ip = "0.0.0.0"
	}
	return fmt.Sprintf("%s:%d", ip, z.BasePort)
}

var (
	zonesOnce sync.Once
	zonesTab  []Zone
	zonesErr  error
)

// defaultZoneNames: the recovered zone roster heads (北京/上海/廣東 per
// PROBLEMS.md G12); remaining slots keep numeric names until the shipped
// server.ini is recovered.
var defaultZoneNames = []string{
	"北京", "上海", "廣東", "zone04", "zone05", "zone06", "zone07", "zone08",
	"zone09", "zone10", "zone11", "zone12", "zone13", "zone14", "zone15", "zone16",
}

// LoadZones parses server.ini (env TW2_SERVER_INI, else <root>/data/server.ini,
// else <root>/server.ini). Missing file → the 16-zone default roster
// (ports 32200+40*(n-1), base=login+1, space=n). cluster.ini [zoneN]
// sections (env TW2_CLUSTER_INI) override/extend the roster (G12 wiring:
// the cluster supervisor's zone blocks are the deployment truth).
func LoadZones() []Zone {
	zonesOnce.Do(func() {
		zonesTab, zonesErr = parseServerIni(zonesPath())
		if zonesErr != nil || len(zonesTab) == 0 {
			zonesTab = defaultZones()
		}
		if ini := strings.TrimSpace(os.Getenv("TW2_CLUSTER_INI")); ini != "" {
			if fromIni, err := parseServerIni(ini); err == nil && len(fromIni) > 0 {
				zonesTab = mergeZones(zonesTab, fromIni)
			}
		}
		sort.Slice(zonesTab, func(i, j int) bool { return zonesTab[i].No < zonesTab[j].No })
	})
	return zonesTab
}

// mergeZones overlays ini-sourced zones (matched by No) onto the base
// roster; ini-only zone numbers are appended.
func mergeZones(base, over []Zone) []Zone {
	byNo := map[int]int{}
	for i, z := range base {
		byNo[z.No] = i
	}
	out := append([]Zone(nil), base...)
	for _, z := range over {
		if z.No == 0 {
			continue
		}
		if i, ok := byNo[z.No]; ok {
			if z.Name != "" {
				out[i].Name = z.Name
			}
			if z.LoginPort != 0 {
				out[i].LoginPort = z.LoginPort
				out[i].BasePort = z.BasePort
			}
			if z.Space != 0 {
				out[i].Space = z.Space
			}
			if z.IP != "" {
				out[i].IP = z.IP
			}
			continue
		}
		byNo[z.No] = len(out)
		out = append(out, z)
	}
	return out
}

func zonesPath() string {
	if p := strings.TrimSpace(os.Getenv("TW2_SERVER_INI")); p != "" {
		return p
	}
	root := config.EnvStr("TW2_ROOT", ".")
	for _, p := range []string{
		filepath.Join(root, "data", "server.ini"),
		filepath.Join(root, "server.ini"),
		"data/server.ini",
	} {
		if _, err := os.Stat(p); err == nil {
			return p
		}
	}
	return filepath.Join(root, "data", "server.ini")
}

// defaultZones builds the 16-zone roster: login ports 32200..32800 step 40,
// baseapp = login+1, space = zone number.
func defaultZones() []Zone {
	out := make([]Zone, 0, 16)
	for i := 0; i < 16; i++ {
		no := i + 1
		name := fmt.Sprintf("zone%02d", no)
		if i < len(defaultZoneNames) {
			name = defaultZoneNames[i]
		}
		login := 32200 + 40*i
		out = append(out, Zone{No: no, Name: name, Space: uint32(no), LoginPort: login, BasePort: login + 1})
	}
	return out
}

// parseServerIni accepts:
//
//	[zone1] / [zone.北京] / [1]
//	name = 北京
//	space = 1
//	port = 32200        (login)
//	base = 32201        (optional; port+1 when absent)
//	ip = 1.2.3.4        (optional)
//
// and the flat form zone=北京,32200 / zone1.北京=32200.
func parseServerIni(path string) ([]Zone, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()
	var zones []Zone
	section := ""
	cur := Zone{}
	flush := func() {
		if cur.No != 0 || cur.Name != "" || cur.LoginPort != 0 {
			if cur.LoginPort == 0 {
				cur.LoginPort = 32200 + 40*max(cur.No-1, 0)
			}
			if cur.BasePort == 0 {
				cur.BasePort = cur.LoginPort + 1
			}
			if cur.Space == 0 {
				cur.Space = uint32(max(cur.No, 1))
			}
			zones = append(zones, cur)
		}
		cur = Zone{}
	}
	sc := bufio.NewScanner(f)
	for sc.Scan() {
		line := strings.TrimSpace(sc.Text())
		if line == "" || strings.HasPrefix(line, ";") || strings.HasPrefix(line, "#") {
			continue
		}
		if strings.HasPrefix(line, "[") && strings.HasSuffix(line, "]") {
			flush()
			section = strings.TrimSpace(line[1 : len(line)-1])
			// [zone3] / [3] / [zone.北京]
			sec := strings.TrimPrefix(section, "zone")
			sec = strings.TrimPrefix(sec, ".")
			if n, err := strconv.Atoi(sec); err == nil {
				cur.No = n
			} else if sec != "" && sec != section {
				cur.Name = sec
			}
			continue
		}
		i := strings.Index(line, "=")
		if i < 0 {
			continue
		}
		k := strings.ToLower(strings.TrimSpace(line[:i]))
		v := strings.TrimSpace(line[i+1:])
		// flat zone form: zoneN.name=port or zone=name,port
		if strings.HasPrefix(k, "zone") {
			numStr := strings.TrimPrefix(k, "zone")
			if dot := strings.Index(numStr, "."); dot >= 0 {
				numStr = numStr[:dot]
			}
			if n, err := strconv.Atoi(numStr); err == nil && n > 0 {
				flush()
				cur = Zone{No: n}
				if port, err := strconv.Atoi(v); err == nil {
					cur.LoginPort = port
					cur.BasePort = port + 1
				} else if comma := strings.Index(v, ","); comma > 0 {
					cur.Name = strings.TrimSpace(v[:comma])
					cur.LoginPort, _ = strconv.Atoi(strings.TrimSpace(v[comma+1:]))
					cur.BasePort = cur.LoginPort + 1
				}
				continue
			}
		}
		switch k {
		case "name":
			cur.Name = v
		case "space":
			if v64, err := strconv.ParseUint(v, 10, 32); err == nil {
				cur.Space = uint32(v64)
			}
		case "port", "login", "loginport":
			cur.LoginPort, _ = strconv.Atoi(v)
		case "base", "baseport":
			cur.BasePort, _ = strconv.Atoi(v)
		case "ip", "host", "addr":
			cur.IP = strings.TrimPrefix(v, "//")
			if h, _, err := netSplitHostPort(v); err == nil {
				cur.IP = h
			}
		}
	}
	flush()
	if zonesErrLog(len(zones)) {
		slog.Printf("server.ini %s: parsed %d zones", path, len(zones))
	}
	return zones, nil
}

func netSplitHostPort(v string) (string, string, error) {
	v = strings.TrimPrefix(v, "//")
	if i := strings.LastIndex(v, ":"); i > 0 {
		return v[:i], v[i+1:], nil
	}
	return v, "", nil
}

func zonesErrLog(n int) bool { return n > 0 }

// ZoneForSpace routes a server space to its zone (0 when unmapped).
func ZoneForSpace(space uint32) Zone {
	for _, z := range LoadZones() {
		if z.Space == space {
			return z
		}
	}
	return Zone{}
}

// ZoneByNo returns the zone with the given number.
func ZoneByNo(no int) (Zone, bool) {
	for _, z := range LoadZones() {
		if z.No == no {
			return z, true
		}
	}
	return Zone{}, false
}

// ZoneForLoginPort finds the zone owning a client login port (gate side:
// which zone does an incoming connection belong to).
func ZoneForLoginPort(port int) (Zone, bool) {
	for _, z := range LoadZones() {
		if z.LoginPort == port {
			return z, true
		}
	}
	return Zone{}, false
}

// ZonesJSON renders the roster for the GM server-select endpoint.
func ZonesJSON() []map[string]any {
	zs := LoadZones()
	out := make([]map[string]any, 0, len(zs))
	for _, z := range zs {
		out = append(out, map[string]any{
			"no": z.No, "name": z.Name, "space": z.Space,
			"loginPort": z.LoginPort, "basePort": z.BasePort,
			"login": z.Address(), "base": z.BaseAddress(),
		})
	}
	return out
}

// zonePortsEnv exports TW2_LOGIN_ADDR/TW2_BASE_ADDR for a zone when the
// process is dedicated to it (env TW2_ZONE=n): multi-zone clusters run one
// gate per zone, each binding its own port pair.
func zonePortsEnv(zoneNo int) (string, string, bool) {
	z, ok := ZoneByNo(zoneNo)
	if !ok {
		return "", "", false
	}
	ip := z.IP
	if ip == "" {
		ip = "0.0.0.0"
	}
	return fmt.Sprintf("%s:%d", ip, z.LoginPort), fmt.Sprintf("%s:%d", ip, z.BasePort), true
}
