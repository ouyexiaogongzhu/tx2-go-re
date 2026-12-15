package main

import (
	"fmt"
	"os"
	"strings"

	"tx2/cmd/svclib"
	"tx2/internal/config"
)

// loadCfg reads cluster.ini (main.loadCfg).
func loadCfg(path string) (*svclib.Conf, error) {
	p := svclib.ConfPath(path)
	c, err := svclib.LoadConf(p)
	if err != nil {
		return nil, fmt.Errorf("load %s: %w", p, err)
	}
	return c, nil
}

// topo is the parsed process topology (main.loadTopo/parseTopo).
type topo struct {
	maps    []svclib.MapEntry
	registry string
	db       string
	login    int
	baseapp  int
	gm       int
	publicIP string
}

// loadTopo reads data/ports.xml for the map roster and endpoints.
func loadTopo(portsXML string) *topo {
	t := &topo{}
	p := svclib.PortsXML(portsXML)
	pf, err := config.LoadPorts(p)
	if err != nil {
		fmt.Fprintf(os.Stderr, "[tw2cluster] ports.xml %s: %v (using defaults)\n", p, err)
		t.registry = config.RegistryAddr()
		t.db = config.DBAddr()
		t.login = 32200
		t.baseapp = 32201
		t.gm = 8081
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
