package main

import (
	"fmt"
	"strings"
)

// evalHealth renders the probe verdict (main.evalHealth). UNHEALTHY_N
// consecutive dead endpoints flip the verdict to UNHEALTHY.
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
