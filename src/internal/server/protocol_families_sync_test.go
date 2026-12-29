package server
// GP-10 drift gate (tx2/reports/golden-w4-gp10-test-design.md §2): read-only raw-JSON pins
// over protocol.json families + golden L1 (D1–D5, D7); envelope↔code pins stay in
// framewiremap_sync_test.go; the D2 deep frame recount is tools/golden_registry_gate.py.
import (
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"os"
	"regexp"
	"strings"
	"testing"
)
const gpBaseSha = "d8c16d73686a41b97b656434cdbac51528784f4ca982284ea2ca7d145aaa47ad" // golden-1222 frames.json; swapping it is a deliberate re-baseline

func gpRead(t *testing.T, rel string) (map[string]any, []byte) {
	t.Helper()
	raw, err := os.ReadFile("../../../" + rel); if err != nil { t.Fatalf("read %s: %v", rel, err) }
	var m map[string]any; if json.Unmarshal(raw, &m) != nil { t.Fatalf("parse %s: invalid JSON", rel) }
	return m, raw
}
func gpAt(t *testing.T, v any, path ...string) any {
	t.Helper()
	for _, k := range path {
		m, ok := v.(map[string]any); if !ok { t.Fatalf("gpAt %v: not an object at %q", path, k) }
		if v, ok = m[k]; !ok { t.Fatalf("gpAt %v: missing key %q", path, k) }
	}
	return v
}
func TestProtocolFamiliesShape(t *testing.T) {
	proto, _ := gpRead(t, "protocol.json"); base := gpAt(t, proto, "meta", "golden_baseline").(map[string]any)
	up, down := gpAt(t, proto, "families", "uplink").([]any), gpAt(t, proto, "families", "downlink").([]any)
	seen, n9c, n98, nID := map[string]bool{}, 0, 0, 0; var recU, logU, recD, logD float64
	upRe := regexp.MustCompile(`^[0-9a-f]{4}\|\d+$`)
	for _, el := range append(append([]any{}, up...), down...) {
		f := el.(map[string]any); key := f["key"].(string)
		if seen[key] || strings.Contains(key, "bc01") || f["status"] != "inferred" || len(f["evidence"].([]any)) == 0 { t.Errorf("protocol.json family %q: duplicate/bc01 key, status %v or empty evidence (want unique key, inferred, golden evidence)", key, f["status"]) }; seen[key] = true
		for _, ev := range f["evidence"].([]any) { if e := ev.(map[string]any); e["kind"] != "golden" || e["sha256"] != gpBaseSha { t.Errorf("protocol.json family %q: evidence %+v (want kind=golden sha256=%s)", key, e, gpBaseSha) } }
		if f["dir"] == "up" { recU, logU = recU+f["count_recorded"].(float64), logU+f["count_logical"].(float64); if !upRe.MatchString(key) { t.Errorf("protocol.json uplink key %q not ^[0-9a-f]{4}|len$", key) }; continue }
		recD, logD = recD+f["count_recorded"].(float64), logD+f["count_logical"].(float64); if strings.HasPrefix(key, "9c01|") { n9c++ } else if strings.HasPrefix(key, "9801|") { n98++ } else { nID++ }
	}
	lg := gpAt(t, base, "logical").(map[string]any); if len(up) != 36 || len(down) != 145 { t.Errorf("protocol.json families uplink/downlink = %d/%d, want 36/145 (R2 v1.1)", len(up), len(down)) }
	if recU != 31087 || logU != 21209 || recD != 40967 || logD != 22863 || base["up"] != recU || base["down"] != recD || lg["up"] != logU || lg["down"] != logD { t.Errorf("protocol.json family sums rec=%v/%v log=%v/%v vs meta.golden_baseline %v/%v %v/%v, want 31087/21209/40967/22863", recU, logU, recD, logD, base["up"], base["down"], lg["up"], lg["down"]) }
	if n9c != 120 || n98 != 2 || nID != 23 { t.Errorf("protocol.json down composition 9c01/9801/msg-id = %d/%d/%d, want 120/2/23 (v1.3 erratum 1)", n9c, n98, nID) }
}

func TestProtocolCrossFileSHA(t *testing.T) {
	proto, raw := gpRead(t, "protocol.json")
	pv, _ := gpRead(t, "golden/protocol-variants.json"); st, _ := gpRead(t, "golden/state-transitions.json"); fs := gpAt(t, pv, "families_summary").(map[string]any)
	src := func(list []any, ref string, exact bool) map[string]any { for _, s := range list { e := s.(map[string]any); r := e["ref"].(string); if r == ref || !exact && strings.HasSuffix(r, ":protocol.json") { return e } }; return map[string]any{"ref": "(absent)", "sha256": "(absent)"} }
	frames := "capture/golden-session-1222/analysis/frames.json"
	pvE, stE := src(pv["sources"].([]any), frames, true), src(st["sources"].([]any), frames, true)
	pvP := src(pv["sources"].([]any), "", false)
	if meta := gpAt(t, proto, "meta", "golden_baseline", "frames_json", "sha256"); meta != gpBaseSha || fs["frames_json_sha256"] != gpBaseSha || pvE["sha256"] != gpBaseSha || stE["sha256"] != gpBaseSha { t.Errorf("frames.json sha pins: meta=%v pv.summary=%v pv.sources=%v st.sources=%v want %s — re-pin all four or regen (GP-08.1)", meta, fs["frames_json_sha256"], pvE["sha256"], stE["sha256"], gpBaseSha) }
	if h := sha256.Sum256(raw); hex.EncodeToString(h[:]) != fs["protocol_json_sha256"] { t.Errorf("protocol.json disk sha256 %s != pv.families_summary.protocol_json_sha256 %v — editing protocol.json requires re-pinning pv (GP-08.1)", hex.EncodeToString(h[:]), fs["protocol_json_sha256"]) }
	if re := regexp.MustCompile(`^.+@[0-9a-f]{7,}:protocol\.json$`); !re.MatchString(pvP["ref"].(string)) { t.Errorf("pv protocol.json source ref %q fails repo@[0-9a-f]{7,}:protocol.json (v1.3 erratum 4)", pvP["ref"]) }
}

func TestGoldenInventoryFileSHA(t *testing.T) {
	if _, err := os.Stat("../../../capture/golden"); err != nil { t.Skipf("capture/golden absent (untracked): %v", err) }
	inv, _ := gpRead(t, "golden/golden-inventory.json"); n := 0
	for _, s := range inv["sources"].([]any) {
		e := s.(map[string]any); ref := e["ref"].(string); if !strings.HasPrefix(ref, "capture/golden/session-") { continue } // long_1222 + attr originals live outside this worktree
		n++; raw, err := os.ReadFile("../../../" + ref)
		if err != nil { t.Errorf("golden-inventory.json pin %s missing on disk: %v", ref, err); continue }
		if h := sha256.Sum256(raw); hex.EncodeToString(h[:]) != e["sha256"] { t.Errorf("golden-inventory.json pin %s: disk sha %s != pinned %v", ref, hex.EncodeToString(h[:]), e["sha256"]) }
	}
	if n != 37 { t.Errorf("golden-inventory.json capture/golden/session-*.json pins = %d, want 37", n) }
}

func TestGoldenL1Invariants(t *testing.T) {
	for _, f := range []string{"golden/behavior-cases.json", "golden/protocol-variants.json", "golden/state-transitions.json", "golden/golden-inventory.json"} { m, _ := gpRead(t, f); if v := gpAt(t, m, "rules_version"); v != "1.3" { t.Errorf("%s rules_version = %v, want 1.3", f, v) } }
	stm, _ := gpRead(t, "golden/state-transitions.json"); ivs := gpAt(t, stm, "invariants").([]any); a1 := ivs[0].(map[string]any)["measured"].(map[string]any); ids := []string{}
	for _, iv := range ivs { ids = append(ids, iv.(map[string]any)["id"].(string)) }
	if strings.Join(ids, ",") != "A1,A2,A3,A4,A5,A6" { t.Errorf("state-transitions.json invariant ids = %v, want exactly A1..A6", ids) }
	if a1["numerator_status"] != "unverified" { t.Errorf("state-transitions.json A1 numerator_status = %v (undefined window — promotion must be a deliberate file edit)", a1["numerator_status"]) }
	for k, want := range map[string]any{"03": 24876.0, "02": 2620.0, "07": 56.0, "bd": 792.0} { if d := a1["denominator"].(map[string]any)[k]; d != want { t.Errorf("state-transitions.json A1 denominator[%s] = %v, want %v", k, d, want) } }
	bcm, _ := gpRead(t, "golden/behavior-cases.json"); if n := len(bcm["sources"].([]any)); n != 38 { t.Errorf("behavior-cases.json sources = %d, want 38", n) }
	inv, _ := gpRead(t, "golden/golden-inventory.json"); if gt, ss, sf := gpAt(t, inv, "groups", "long_1222", "frames", "total"), gpAt(t, inv, "groups", "short_37", "sessions").([]any), gpAt(t, inv, "groups", "short_37", "totals", "frames"); gt != 72054.0 || len(ss) != 37 || sf != 3278.0 { t.Errorf("golden-inventory.json groups: long_1222.frames.total=%v short_37.sessions=%d short_37.totals.frames=%v, want 72054/37/3278", gt, len(ss), sf) }
}
