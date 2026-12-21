package matrix

import (
	_ "embed"
	"fmt"

	"gopkg.in/yaml.v3"
)

//go:embed scenarios.yaml
var embeddedScenarios []byte

// ScenarioFile is the top-level scenarios.yaml shape.
type ScenarioFile struct {
	Version   int        `yaml:"version"`
	Defaults  Defaults   `yaml:"defaults"`
	Scenarios []Scenario `yaml:"scenarios"`
}

// Defaults are merged into each scenario run.
type Defaults struct {
	Target     string `yaml:"target"`
	Account    string `yaml:"account"`
	Password   string `yaml:"password"`
	CharName   string `yaml:"char_name"`
	RequestID  uint32 `yaml:"request_id"`
	SessionKey uint32 `yaml:"session_key"`
}

// Scenario describes one matrix case.
type Scenario struct {
	ID     string         `yaml:"id"`
	Name   string         `yaml:"name"`
	Status string         `yaml:"status"`
	Params map[string]any `yaml:"params"`
	Steps  []Step         `yaml:"steps"`
}

// Step is one send, recv, or wait action.
type Step struct {
	Action string    `yaml:"action"`
	Send   *SendSpec `yaml:"send,omitempty"`
	Recv   *RecvSpec `yaml:"recv,omitempty"`
	Wait   *WaitSpec `yaml:"wait,omitempty"`
}

// SendSpec names a frame template to transmit.
type SendSpec struct {
	Frame  string            `yaml:"frame"`
	To     string            `yaml:"to,omitempty"` // gate (default) | base
	Vars   map[string]string `yaml:"vars,omitempty"`
	Repeat int               `yaml:"repeat,omitempty"`
}

// RecvSpec collects responses and checks predicates.
type RecvSpec struct {
	TimeoutMS  int         `yaml:"timeout_ms,omitempty"`
	CollectAll bool        `yaml:"collect_all,omitempty"`
	Expect     []Predicate `yaml:"expect"`
}

// WaitSpec pauses the runner.
type WaitSpec struct {
	MS int `yaml:"ms,omitempty"`
}

// Predicate asserts on one or more received frames.
type Predicate struct {
	Kind  string `yaml:"kind"`
	Hex   string `yaml:"hex,omitempty"`
	At    int    `yaml:"at,omitempty"`
	Eq    int    `yaml:"eq,omitempty"`
	Count int    `yaml:"count,omitempty"`
	Match string `yaml:"match,omitempty"`
}

// LoadScenarios parses the embedded scenarios.yaml (or raw bytes for tests).
func LoadScenarios(custom ...[]byte) (*ScenarioFile, error) {
	src := embeddedScenarios
	if len(custom) > 0 && custom[0] != nil {
		src = custom[0]
	}
	var f ScenarioFile
	if err := yaml.Unmarshal(src, &f); err != nil {
		return nil, err
	}
	expandBuiltinSteps(&f)
	return &f, nil
}

// ByID returns a scenario or an error.
func (f *ScenarioFile) ByID(id string) (*Scenario, error) {
	for i := range f.Scenarios {
		if f.Scenarios[i].ID == id {
			sc := f.Scenarios[i]
			return &sc, nil
		}
	}
	return nil, fmt.Errorf("scenario %q not found", id)
}

// expandBuiltinSteps attaches step sequences for implemented scenarios when
// yaml omits explicit steps (keeps the catalog readable).
func expandBuiltinSteps(f *ScenarioFile) {
	builtins := map[string][]Step{
		"auth-ok": {
			{Action: "send", Send: &SendSpec{Frame: "gate_login_a1"}},
			{Action: "recv", Recv: &RecvSpec{TimeoutMS: 2000, Expect: []Predicate{
				{Kind: "prefix_hex", Hex: "a4ff"},
				{Kind: "byte_eq", At: 10, Eq: 1},
			}}},
			{Action: "send", Send: &SendSpec{Frame: "base_account_login", To: "base"}},
			{Action: "recv", Recv: &RecvSpec{TimeoutMS: 2000, CollectAll: true, Expect: []Predicate{
				{Kind: "mercury_msg", Eq: 0x82, Count: 1},
			}}},
		},
		"select-repeat": {
			{Action: "send", Send: &SendSpec{Frame: "gate_login_a1"}},
			{Action: "recv", Recv: &RecvSpec{TimeoutMS: 2000, Expect: []Predicate{
				{Kind: "prefix_hex", Hex: "a4ff"},
				{Kind: "byte_eq", At: 10, Eq: 1},
			}}},
			{Action: "send", Send: &SendSpec{Frame: "base_account_login", To: "base"}},
			{Action: "recv", Recv: &RecvSpec{TimeoutMS: 2000, CollectAll: true, Expect: []Predicate{
				{Kind: "mercury_msg", Eq: 0x82, Count: 1},
			}}},
			{Action: "send", Send: &SendSpec{Frame: "base_select_c3", To: "base", Repeat: 5}},
			{Action: "recv", Recv: &RecvSpec{TimeoutMS: 800, CollectAll: true, Expect: []Predicate{
				{Kind: "login_status_flag", Eq: 6, Count: 1},
			}}},
		},
		"idle-session-sweep": {
			{Action: "send", Send: &SendSpec{Frame: "gate_login_a1"}},
			{Action: "recv", Recv: &RecvSpec{TimeoutMS: 2000, Expect: []Predicate{
				{Kind: "prefix_hex", Hex: "a4ff"},
				{Kind: "byte_eq", At: 10, Eq: 1},
			}}},
			{Action: "wait", Wait: &WaitSpec{MS: 500}},
			{Action: "recv", Recv: &RecvSpec{TimeoutMS: 2000, Expect: []Predicate{
				{Kind: "idle_sweep"},
			}}},
		},
	}
	for i := range f.Scenarios {
		if len(f.Scenarios[i].Steps) == 0 {
			if steps, ok := builtins[f.Scenarios[i].ID]; ok && f.Scenarios[i].Status == "implemented" {
				f.Scenarios[i].Steps = steps
			}
		}
	}
}