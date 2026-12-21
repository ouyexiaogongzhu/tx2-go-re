package server

import "testing"

import "tx2/internal/config"

import (
	"fmt"
)

// teamCheck 對應 ORIG append 落 slice 嗰個 72-byte record（label/ok/got/want/extra）。
type teamCheck struct {
	label string
	ok    bool
	got   string
	want  string
	extra string
}

// checkTeam 逐項自检 config.Team() 嘅輸出，結果 append 落 out。
// 未解閾值用 EnvFloat 接住：呢啲係 selfcheck 容差，唔係 wire 常數；
// 若 ORIG 其實係编译期常量，成組換返 const 就得。
func checkTeam(out *[]teamCheck, team Team) {
	c := cfgTeamOf(team)

	// 未解閾值（TTL/延遲/容量類）：EnvFloat 接住，若 ORIG 實為編譯期常量就換返 const。
	tTL := config.EnvFloat("TW2_SELFCHECK_TEAM_TTL", 0)
	tLat := config.EnvFloat("TW2_SELFCHECK_TEAM_LATENCY", 0)
	tCap := config.EnvFloat("TW2_SELFCHECK_TEAM_CAP", 0)

	add := func(label string, ok bool, got, want, extra string) {
		*out = append(*out, teamCheck{label: label, ok: ok, got: got, want: want, extra: extra})
	}

	// 整數項：ORIG 用 convT64 + Sprintf("%d")，ok = 值 == 常量。
	add("team_id", c.TeamID == 5, fmt.Sprintf("%d", c.TeamID), "5", "")
	add("state", c.State == 1, fmt.Sprintf("%d", c.State), "1", "")
	add("phase", c.Phase == 3, fmt.Sprintf("%d", c.Phase), "3", "")

	// 浮點項：ORIG 用 comiss unordered，即 NaN-safe 相等；got 用 %v（convT64 boxing）。
	add("ttl", c.TTL == tTL, fmt.Sprintf("%v", c.TTL), "", "")
	add("latency", c.Latency == tLat, fmt.Sprintf("%v", c.Latency), "", "")
	add("cap", c.Cap == tCap, fmt.Sprintf("%v", c.Cap), "", "")
	add("zero", c.Zero == 0, fmt.Sprintf("%v", c.Zero), "", "")

	// 全域計數項：ORIG 用 comiss cond_a（> 0）。
	add("count", gTeamCount > 0, fmt.Sprintf("%v", gTeamCount), "", "")

	// 索引項：ORIG 攞 idx*8+base 指去全域表再 Sprintf，ok 係嗰個 bool。
	add("flag_a", c.FlagA, fmt.Sprintf("%v", teamName(c.IdxA)), "", "")
	add("flag_b", c.FlagB, fmt.Sprintf("%v", teamName(c.IdxB)), "", "")

	// 常亮項：ORIG 呢兩項 ok 恆為 true。
	add("const_a", true, fmt.Sprintf("%d", c.ConstA), "", "")
	add("const_b", true, fmt.Sprintf("%d", c.ConstB), "", "")
}

func teamName(idx int) string { return "" } // placeholder：ORIG 指去未解全域表

func TestCheckTeam_Appends(t *testing.T) {
	var out []teamCheck
	checkTeam(&out, Team{})
	if len(out) != 12 {
		t.Fatalf("want 12 checks, got %d", len(out))
	}
	for _, c := range out {
		if c.label == "" {
			t.Fatal("empty label")
		}
	}
}

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// 真 config.Team() 在 tx2/internal/config/config_impl.go:1691，無參數回 TeamCfgT
// （types.go:272：On/Max/Dist/ExpOn/ExpStep/ExpFloor/ExpRatio/ExpBase/Motion/HardHi/PanelMS），
// 同本 draft 嘅 team 參數 + TeamID/State/Phase/… 欄位形唔同，未能直接 import。
type Team struct{}

type teamCfg struct {
	TeamID                  int
	State, Phase            int
	TTL, Latency, Cap, Zero float64
	FlagA, FlagB            bool
	IdxA, IdxB              int
	ConstA, ConstB          int
}

func cfgTeamOf(Team) teamCfg { return teamCfg{} }

// gTeamCount：ORIG 全域計數項，真體未還原。TODO-orphan
var gTeamCount uint64 = 1
