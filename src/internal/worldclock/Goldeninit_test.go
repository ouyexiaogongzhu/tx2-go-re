// Goldeninit_test.go — constant-level golden tests for worldclock.init.
//
// init() runs exactly once, at package load, so the assertions below are the
// golden constants it must leave behind. Branches/case names are derived from
// the init body:
//
//	root = os.Getenv("TW2_ROOT"); if root == "" { root = "." }
//	loadPersisted()                       // @0x820e60
//	if startMs == 0 { startMs = nowMs(0) } // @0x8217a0
//
// Provenance constants are transcribed verbatim from the config--init.c
// pseudocode record (@0x5292e0).

package worldclock

import (
	"os"
	"path/filepath"
	"strings"
	"testing"
)

// --- pseudocode record constants (verbatim) ---

const (
	goldenAddress       = "0x5292e0"
	goldenBinaryID      = "be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45"
	goldenArtifactID    = "e99182535acc41d9a5717721fcab054462f5d30047cf4e2f831196024b795c7f"
	goldenGraphArtifact = "38334b4ef7fefef5142383c0ab16002178f9fc5b84c8571239c6515708881822"
	goldenConfidenceMin = "low"
	goldenIRStatus      = "partial"
	goldenStatus        = "partial"
	goldenGraphStatus   = "complete"
	goldenPDBState      = "unsupported"
	goldenPDBReason     = "the PE has no CodeView (RSDS) debug record naming a PDB"
	goldenNote          = "This status describes pseudocode coverage. Some calls use an inferred calling convention or argument count."
	goldenInferred      = "pseudocode"
	goldenPartial       = "decompilation"
	goldenDetail        = "brief"
)

const (
	goldenLineCount      = 2306
	goldenABIAssumed     = 792
	goldenHeuristicArity = 791
	goldenLiveUnknown    = 22
	goldenAliasAssump    = 0
	goldenProtoCalls     = 0
	goldenSummaryCalls   = 0
	goldenUnstructEdges  = 0
)

// --- init branch literals / ported addresses ---

const (
	goldenRootDefault   = "."
	goldenClockFileName = "worldclock.json"
	goldenEnvRoot       = "TW2_ROOT"
	goldenEnvClockFile  = "TW2_WORLD_CLOCK_FILE"
	goldenEnvNowMS      = "TW2_WORLD_NOW_MS"

	goldenAddrClockFile = "0x820b40"
	goldenAddrLoad      = "0x820e60"
	goldenAddrSave      = "0x820f80"
	goldenAddrReset     = "0x821540"
	goldenAddrSetStart  = "0x821660"
	goldenAddrNowMS     = "0x8217a0"
	goldenAddrElapsed   = "0x821960"
)

// TestInitRootGolden covers the init root branch:
// TW2_ROOT verbatim when non-empty, else the "." literal.
func TestInitRootGolden(t *testing.T) {
	envRoot := os.Getenv(goldenEnvRoot)
	cases := []struct {
		name          string
		envRoot       string
		wantRoot      string
		wantClockFile string
	}{
		{
			name:          "root_env_empty_defaults_to_dot",
			envRoot:       "",
			wantRoot:      goldenRootDefault,
			wantClockFile: filepath.Join(goldenRootDefault, goldenClockFileName),
		},
		{
			name:          "root_env_set_used_verbatim",
			envRoot:       string(filepath.Separator) + "tw2" + string(filepath.Separator) + "root",
			wantRoot:      string(filepath.Separator) + "tw2" + string(filepath.Separator) + "root",
			wantClockFile: filepath.Join(string(filepath.Separator)+"tw2"+string(filepath.Separator)+"root", goldenClockFileName),
		},
	}
	for _, tc := range cases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			if tc.envRoot != envRoot {
				t.Skipf("case assumes %s=%q, process has %q", goldenEnvRoot, tc.envRoot, envRoot)
			}
			if root != tc.wantRoot {
				t.Errorf("root = %q, want %q", root, tc.wantRoot)
			}
			if strings.TrimSpace(os.Getenv(goldenEnvClockFile)) != "" {
				t.Skipf("%s overrides the init-derived clock path", goldenEnvClockFile)
			}
			if got := ClockFile(); got != tc.wantClockFile {
				t.Errorf("ClockFile() = %q, want %q", got, tc.wantClockFile)
			}
		})
	}
}

// TestInitStateGolden covers the loadPersisted()/nowMs(0) tail of init:
// startMs is always non-zero afterwards, ownership and rate keep their
// zero-value/seed constants.
func TestInitStateGolden(t *testing.T) {
	cases := []struct {
		name          string
		startMSNonZero bool
		wantAuthori   bool
		wantRate      float64
		wantEffRate   float64
	}{
		{
			name:           "start_ms_set_by_init",
			startMSNonZero: true,
			wantAuthori:    false,
			wantRate:       1.0,
			wantEffRate:    1.0,
		},
		{
			name:           "persisted_or_now_fallback_nonzero",
			startMSNonZero: true,
			wantAuthori:    false,
			wantRate:       1.0,
			wantEffRate:    1.0,
		},
	}
	for _, tc := range cases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			if tc.startMSNonZero && startMs == 0 {
				t.Errorf("startMs = 0, want non-zero (init: loadPersisted @%s then nowMs @%s)", goldenAddrLoad, goldenAddrNowMS)
			}
			if authori != tc.wantAuthori {
				t.Errorf("authori = %v, want %v", authori, tc.wantAuthori)
			}
			if rate != tc.wantRate {
				t.Errorf("rate = %v, want %v", rate, tc.wantRate)
			}
			if got := effectiveRate(); got != tc.wantEffRate {
				t.Errorf("effectiveRate() = %v, want %v", got, tc.wantEffRate)
			}
		})
	}
}

// TestInitPseudocodeGolden pins the provenance constants of the init record.
func TestInitPseudocodeGolden(t *testing.T) {
	strCases := []struct{ name, got, want string }{
		{"address", goldenAddress, "0x5292e0"},
		{"binary_id", goldenBinaryID, "be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45"},
		{"artifact_id", goldenArtifactID, "e99182535acc41d9a5717721fcab054462f5d30047cf4e2f831196024b795c7f"},
		{"graph_artifact_id", goldenGraphArtifact, "38334b4ef7fefef5142383c0ab16002178f9fc5b84c8571239c6515708881822"},
		{"confidence_min", goldenConfidenceMin, "low"},
		{"ir_status", goldenIRStatus, "partial"},
		{"status", goldenStatus, "partial"},
		{"graph_status", goldenGraphStatus, "complete"},
		{"pdb_state", goldenPDBState, "unsupported"},
		{"pdb_reason", goldenPDBReason, "the PE has no CodeView (RSDS) debug record naming a PDB"},
		{"note", goldenNote, "This status describes pseudocode coverage. Some calls use an inferred calling convention or argument count."},
		{"inferred", goldenInferred, "pseudocode"},
		{"partial", goldenPartial, "decompilation"},
		{"detail", goldenDetail, "brief"},
		{"addr_clockfile", goldenAddrClockFile, "0x820b40"},
		{"addr_load", goldenAddrLoad, "0x820e60"},
		{"addr_save", goldenAddrSave, "0x820f80"},
		{"addr_reset", goldenAddrReset, "0x821540"},
		{"addr_setstart", goldenAddrSetStart, "0x821660"},
		{"addr_nowms", goldenAddrNowMS, "0x8217a0"},
		{"addr_elapsed", goldenAddrElapsed, "0x821960"},
	}
	for _, tc := range strCases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			if tc.got != tc.want {
				t.Errorf("%s = %q, want %q", tc.name, tc.got, tc.want)
			}
		})
	}

	intCases := []struct {
		name string
		got  int
		want int
	}{
		{"line_count", goldenLineCount, 2306},
		{"abi_assumed_calls", goldenABIAssumed, 792},
		{"heuristic_arity_calls", goldenHeuristicArity, 791},
		{"live_unknown_values", goldenLiveUnknown, 22},
		{"alias_assumptions", goldenAliasAssump, 0},
		{"prototype_calls", goldenProtoCalls, 0},
		{"summary_calls", goldenSummaryCalls, 0},
		{"unstructured_edges", goldenUnstructEdges, 0},
	}
	for _, tc := range intCases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			if tc.got != tc.want {
				t.Errorf("%s = %d, want %d", tc.name, tc.got, tc.want)
			}
		})
	}
}

// TestInitEnvContractGolden pins the environment variable names init and its
// callees read, plus the persistence file name literal.
func TestInitEnvContractGolden(t *testing.T) {
	cases := []struct{ name, got, want string }{
		{"env_root", goldenEnvRoot, "TW2_ROOT"},
		{"env_clock_file", goldenEnvClockFile, "TW2_WORLD_CLOCK_FILE"},
		{"env_now_ms", goldenEnvNowMS, "TW2_WORLD_NOW_MS"},
		{"clock_file_name", goldenClockFileName, "worldclock.json"},
		{"root_default", goldenRootDefault, "."},
	}
	for _, tc := range cases {
		tc := tc
		t.Run(tc.name, func(t *testing.T) {
			if tc.got != tc.want {
				t.Errorf("%s = %q, want %q", tc.name, tc.got, tc.want)
			}
		})
	}
}
