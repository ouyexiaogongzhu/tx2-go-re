package server

import (
	"strings"
	"testing"
)

// GM console mon tab (ORIG mon-tab port, ticket obs-v3.2 §5 item 2):
// table-driven presence checks for the 10th tab and every endpoint string
// the page must call.
func TestGMConsoleMonTab(t *testing.T) {
	html := GMConsoleHTML()
	cases := []struct {
		name string
		want string
	}{
		{"tab in PAGES", `["mon","Mon 場景怪物"]`},
		{"section id", `id="pg-mon"`},
		{"scene map select", `id="mn-scene"`},
		{"canvas", `id="mn-canvas"`},
		{"mapimg usage", `/gm/mapimg/`},
		{"scenemap list api", `api("/gm/api/scenemap",{}`},
		{"scenemap space api", `"/gm/api/scenemap",{space:sp}`},
		{"npc models api", `api("/gm/api/npc/models",{})`},
		{"spawned api", `api("/gm/api/spawned",{})`},
		{"spawn api", `api("/gm/api/spawn",p`},
		{"spawn_area api", `api("/gm/api/spawn_area",p`},
		{"delete api", `"/gm/api/spawned/delete"`},
		{"persist api", `"/gm/api/spawned/persist"`},
		{"patrol api", `"/gm/api/spawned/patrol"`},
		{"rest api", `"/gm/api/spawned/rest"`},
		{"batch api", `"/gm/api/spawned/batch"`},
		{"route api", `"/gm/api/spawned/route"`},
		{"snap_y api", `"/gm/api/spawned/snap_y"`},
		{"spawn form", `id="f-spawn"`},
		{"area form", `id="f-area"`},
		{"route form", `id="f-route"`},
		{"snap form", `id="f-snap"`},
		{"batch form", `id="f-batch"`},
		{"show hook", `if(pg==="mon")monLoad();`},
	}
	for _, c := range cases {
		if !strings.Contains(html, c.want) {
			t.Errorf("consoleHTML missing %s: %q", c.name, c.want)
		}
	}
}
