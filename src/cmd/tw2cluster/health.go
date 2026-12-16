package main

import (
	"fmt"
	"strings"
)

// evalHealth renders the probe verdict (main.evalHealth). UNHEALTHY_N
// consecutive dead endpoints flip the verdict to UNHEALTHY; otherwise a
// single dead endpoint is DEGRADED (loadCfg clamp: unhealthyN >= 1).
func evalHealth(up, down int, downNames []string, unhealthyN int) string {
	if down == 0 {
		return fmt.Sprintf("HEALTHY (%d/%d probes up)", up, up+down)
	}
	verdict := "DEGRADED"
	if down >= unhealthyN {
		verdict = "UNHEALTHY"
	}
	return fmt.Sprintf("%s (%d up, %d down: %s)", verdict, up, down, strings.Join(downNames, ","))
}

// selfCheckTopo validates the parsed topology before commands run
// (main.selfCheckTopo; main exits 1 with "❌ %v" on failure).
func selfCheckTopo(tp *topo) error {
	if tp.registry == "" {
		return fmt.Errorf("registry 地址为空")
	}
	if tp.db == "" {
		return fmt.Errorf("db 地址为空")
	}
	if tp.login <= 0 || tp.baseapp <= 0 {
		return fmt.Errorf("login/baseapp 端口缺失 (login=%d baseapp=%d)", tp.login, tp.baseapp)
	}
	return nil
}

// topoSummary renders the one-line topology summary used in Sup.Run's
// startup log (main.topoSummary).
func topoSummary(tp *topo) string {
	return fmt.Sprintf("registry=%s db=%s login=%d baseapp=%d gm=%d maps=%d",
		tp.registry, tp.db, tp.login, tp.baseapp, tp.gm, len(tp.maps))
}
