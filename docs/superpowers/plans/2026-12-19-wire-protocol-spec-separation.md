# Wire Protocol Spec Separation — Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Catch wire-protocol divergences (physique-class bugs) at test time by extracting the wire format into a declarative JSON spec and validating builder output against it — instead of discovering them via real-client crashes.

**Architecture:** A new `wireproto` package loads a per-frame JSON spec (`data/wire/*.json`: field layout + ORIG constants + named transforms), and validates generated frame bytes field-by-field. Builders stay imperative (no rewrite); a registry holds ORIG's transforms (scale clamp, hairColor) in one executable place. A regression test pins `buildCharCreateBlob` to ORIG's ground-truth physique.

**Tech Stack:** Go 1.26 (GOTOOLCHAIN=local), `encoding/json`, Python 3 (frmcmp tooling). Repo: `~/rea-work/tx2-go-re` on 235.

**Spec:** `docs/superpowers/specs/2026-12-19-wire-protocol-spec-separation.md`

## Global Constraints

- Go build: `export PATH=$PATH:/home/vincent/go/bin && GOTOOLCHAIN=local go build/test ./...` (GOPATH==GOROOT warning is benign).
- ORIG ground truth for physique (verified, do not re-derive): standard create (sex=1, face=0, scale=1.0, hair=0, hairColor=0) → physique9 = `090100000000000080` (school=9, sex=1, face=0, scale f32=0.0, hair=0, hairColor=128).
- Transforms must fail loud on unknown names — never silent pass.
- No builder logic changes in this plan (validation only).
- Commit per task; do NOT push (wait for Vincent).

## Review Focus

1. Real-client standard create (scale=1.0/hairColor=0) → physique `090100000000000080` — Task 4.
2. Unknown transform name in spec → validator error, not silent pass — Task 3.
3. CCP vehicleID const=0 (foot chars) — Task 5.
4. Buggy physique `0901000000803f0000` must be REJECTED by the validator with field-level divergences — Task 3.
5. Variable-length name node must not mask divergence — already covered by frmcmp `diff` (no new task).

---

### Task 1: wireproto spec data model + JSON loader

**Files:**
- Create: `src/internal/wireproto/spec.go`
- Test: `src/internal/wireproto/spec_test.go`

**Interfaces:**
- Produces:
  - `type FieldSpec struct { Name string; Type string; Enc string; Const *int64; Transform string }`
  - `type FrameSpec struct { Frame string; Desc string; Fields []FieldSpec; OrigSamples []string }`
  - `func LoadSpec(path string) (*FrameSpec, error)`
  - `func (s *FrameSpec) Field(name string) (FieldSpec, bool)`

- [ ] **Step 1: Write the failing test**

```go
package wireproto

import ("os"; "path/filepath"; "testing")

func TestLoadSpec(t *testing.T) {
    dir := t.TempDir()
    p := filepath.Join(dir, "physique9.json")
    os.WriteFile(p, []byte(`{"frame":"physique9","desc":"d","fields":[
        {"name":"school","type":"u8","const":9},
        {"name":"scale","type":"f32","enc":"le","transform":"physique_scale_clamp"}],
        "orig_samples":["090100000000000080"]}`), 0o644)
    s, err := LoadSpec(p)
    if err != nil { t.Fatal(err) }
    if s.Frame != "physique9" { t.Fatalf("frame=%q", s.Frame) }
    f, ok := s.Field("scale")
    if !ok || f.Transform != "physique_scale_clamp" { t.Fatalf("scale field=%+v ok=%v", f, ok) }
}
```

- [ ] **Step 2: Run test to verify it fails**

Run: `cd src && GOTOOLCHAIN=local go test ./internal/wireproto/ -run TestLoadSpec -v`
Expected: FAIL — package/function not defined.

- [ ] **Step 3: Implement `spec.go`**

Define `FieldSpec`, `FrameSpec`, `LoadSpec` (json.Unmarshal), `Field(name)`. `Const *int64` so absence is distinguishable from 0.

- [ ] **Step 4: Run test to verify it passes**

Run: `cd src && GOTOOLCHAIN=local go test ./internal/wireproto/ -run TestLoadSpec -v`
Expected: PASS.

- [ ] **Step 5: Commit**

```bash
git add src/internal/wireproto/spec.go src/internal/wireproto/spec_test.go
git commit -m "feat(wireproto): JSON wire-spec data model + loader"
```

---

### Task 2: physique9 spec data + ORIG transform registry

**Files:**
- Create: `data/wire/physique9.json`
- Create: `src/internal/wireproto/transforms.go`
- Test: `src/internal/wireproto/transforms_test.go`

**Interfaces:**
- Consumes: `FrameSpec`/`FieldSpec` (Task 1).
- Produces:
  - `type Transform func(f float32) float32` (scale-shaped) and `type ByteTransform func(b int) int`
  - `var ScaleTransforms = map[string]func(float32) float32{ "physique_scale_clamp": PhysiqueScaleClamp }`
  - `var HairColorTransforms = map[string]func(int) int{ "physique_haircolor_orig": PhysiqueHairColorOrig }`
  - `func PhysiqueScaleClamp(scale float32) float32` — 1.0 → 0.0 (ORIG clamp default); NaN → 0.0; other values pass through (documented: ORIG bounds g_100fba0/g_100f8d8 not yet readable from the packed binary).
  - `func PhysiqueHairColorOrig(hc int) int` — created-char hairColor → 128.

- [ ] **Step 1: Write `data/wire/physique9.json`** (exact content from Spec §1, incl. `orig_samples: ["090100000000000080"]`).

- [ ] **Step 2: Write the failing test**

```go
func TestPhysiqueScaleClamp(t *testing.T) {
    if got := PhysiqueScaleClamp(1.0); got != 0.0 { t.Fatalf("1.0 -> %v want 0.0", got) }
    if got := PhysiqueScaleClamp(0.5); got != 0.5 { t.Fatalf("0.5 -> %v want 0.5 (passthrough)", got) }
}
func TestPhysiqueHairColorOrig(t *testing.T) {
    if got := PhysiqueHairColorOrig(0); got != 128 { t.Fatalf("0 -> %d want 128", got) }
}
```

- [ ] **Step 3: Run test to verify it fails**

Run: `cd src && GOTOOLCHAIN=local go test ./internal/wireproto/ -run TestPhysique -v`
Expected: FAIL — undefined.

- [ ] **Step 4: Implement `transforms.go`** with the two funcs + registries. Comment each with the ORIG source (PhysiqueFromCreate@0x7eb3a0; verified OGT3/甲乙).

- [ ] **Step 5: Run test to verify it passes**

Run: `cd src && GOTOOLCHAIN=local go test ./internal/wireproto/ -run TestPhysique -v`
Expected: PASS.

- [ ] **Step 6: Commit**

```bash
git add data/wire/physique9.json src/internal/wireproto/transforms.go src/internal/wireproto/transforms_test.go
git commit -m "feat(wireproto): physique9 spec + ORIG PhysiqueFromCreate transforms"
```

---

### Task 3: physique validator (field-level, fail-loud)

**Files:**
- Create: `src/internal/wireproto/validate.go`
- Test: `src/internal/wireproto/validate_test.go`

**Interfaces:**
- Consumes: `FrameSpec` (Task 1), transform registries (Task 2).
- Produces:
  - `type Divergence struct { Field string; Expected string; Got string }`
  - `func ValidatePhysique(phys [9]byte, spec *FrameSpec) []Divergence`
  - Decodes phys per spec fields (u8/u32/f32 le), applies named transforms to the EXPECTED side, checks `const`; returns one `Divergence` per mismatched field. Unknown transform name → a `Divergence{Field:<name>, Expected:"<transform registered?>", Got:"UNREGISTERED"}` (fail loud).

- [ ] **Step 1: Write the failing test**

```go
func TestValidatePhysiqueGood(t *testing.T) {
    s, _ := LoadSpec("../../data/wire/physique9.json")
    var good [9]byte; // 09 01 00 00 00 00 00 00 80
    copy(good[:], []byte{9,1,0,0,0,0,0,0,0x80})
    if d := ValidatePhysique(good, s); len(d) != 0 { t.Fatalf("good rejected: %+v", d) }
}
func TestValidatePhysiqueBuggy(t *testing.T) {
    s, _ := LoadSpec("../../data/wire/physique9.json")
    var bad [9]byte; copy(bad[:], []byte{9,1,0,0,0,0x80,0x3f,0,0}) // scale=1.0, hairColor=0
    d := ValidatePhysique(bad, s)
    if len(d) == 0 { t.Fatal("buggy physique ACCEPTED — validator broken") }
}
func TestValidateUnknownTransformFails(t *testing.T) {
    s, _ := LoadSpec("../../data/wire/physique9.json")
    s.Fields[3].Transform = "no_such_transform"
    var good [9]byte; copy(good[:], []byte{9,1,0,0,0,0,0,0,0x80})
    if d := ValidatePhysique(good, s); len(d) == 0 { t.Fatal("unknown transform passed silently") }
}
```

- [ ] **Step 2: Run test to verify it fails**

Run: `cd src && GOTOOLCHAIN=local go test ./internal/wireproto/ -run TestValidate -v`
Expected: FAIL — undefined.

- [ ] **Step 3: Implement `validate.go`**

- [ ] **Step 4: Run tests to verify they pass**

Run: `cd src && GOTOOLCHAIN=local go test ./internal/wireproto/ -run TestValidate -v`
Expected: PASS (good accepted, buggy rejected, unknown transform rejected).

- [ ] **Step 5: Commit**

```bash
git add src/internal/wireproto/validate.go src/internal/wireproto/validate_test.go
git commit -m "feat(wireproto): field-level physique validator (fail-loud)"
```

---

### Task 4: buildCharCreateBlob regression test (THE missing gate)

**Files:**
- Create: `src/internal/server/charcreate_physique_golden_test.go`

**Interfaces:**
- Consumes: `buildCharCreateBlob` (existing, server_login.go), `ValidatePhysique` + physique9 spec (Task 3).
- Produces: `TestBuildCharCreateBlobPhysiqueMatchesOrig`, `TestBuildCharCreateBlobValidates`.

- [ ] **Step 1: Write the failing-then-passing test**

```go
func TestBuildCharCreateBlobPhysiqueMatchesOrig(t *testing.T) {
    _, physHex := buildCharCreateBlob(1, 0, 1.0, 0, 0) // real-client standard create
    if physHex != "090100000000000080" {
        t.Fatalf("physique=%s want 090100000000000080 (ORIG ground truth)", physHex)
    }
}
func TestBuildCharCreateBlobValidates(t *testing.T) {
    _, physHex := buildCharCreateBlob(1, 0, 1.0, 0, 0)
    b, _ := hex.DecodeString(physHex)
    s, err := wireproto.LoadSpec("../../data/wire/physique9.json")
    if err != nil { t.Fatal(err) }
    var p [9]byte; copy(p[:], b)
    if d := wireproto.ValidatePhysique(p, s); len(d) != 0 { t.Fatalf("divergences: %+v", d) }
}
```

- [ ] **Step 2: Run the test**

Run: `cd src && GOTOOLCHAIN=local go test ./internal/server/ -run TestBuildCharCreateBlob -v`
Expected: PASS on post-fa00a4a code. **Verify the gate works:** temporarily revert buildCharCreateBlob to verbatim (`phys[3:7]=Float32bits(scale)`, `phys[8]=byte(hairColor)`), re-run → must FAIL with `physique=0901000000803f0000`. Restore the fix, re-run → PASS.

- [ ] **Step 3: Commit**

```bash
git add src/internal/server/charcreate_physique_golden_test.go
git commit -m "test(server): regression gate for buildCharCreateBlob physique (catches C0000005@0x849BB3 class)"
```

---

### Task 5: CCP world-entry frame spec (const + physique ref)

**Files:**
- Create: `data/wire/ccp_world_entry.json`
- Test: `src/internal/wireproto/ccp_spec_test.go`

**Interfaces:**
- Consumes: `LoadSpec` (Task 1).
- Produces: `ccp_world_entry.json` declaring the 0007 body fields: `spaceID u32`, `vehicleID u32 const=0`, `6×f32 pos`, then a `physique` reference to the physique9 transform, `orig_samples` = the verified ORIG OGT3 CCP body hex.

- [ ] **Step 1: Write the spec file** with fields above; `vehicleID` carries `"const":0`; include `orig_samples` from `/tmp/orig_ccp.txt` (ORIG OGT3 617B body, name node `4f475433`).

- [ ] **Step 2: Write the test** — load the spec, assert `vehicleID` field has `Const==0` and the physique field's transform resolves in the registry.

- [ ] **Step 3: Run test**

Run: `cd src && GOTOOLCHAIN=local go test ./internal/wireproto/ -run TestCCPSpec -v`
Expected: PASS.

- [ ] **Step 4: Commit**

```bash
git add data/wire/ccp_world_entry.json src/internal/wireproto/ccp_spec_test.go
git commit -m "feat(wireproto): CCP world-entry frame spec (vehicleID const=0, physique ref)"
```

---

### Task 6: frmcmp `validate` mode (tooling)

**Files:**
- Modify: `tools/frmcmp.py`

**Interfaces:**
- Consumes: `data/wire/*.json` specs.
- Produces: `frmcmp.py validate <hex-or-frame> <spec.json>` — parses the frame per spec, prints field-level PASS/DIVERGE lines.

- [ ] **Step 1: Add a `validate` branch to `main()`** — minimal JSON-spec reader (no deps), decode fields per `type`/`enc`, check `const`, print `field=... OK/DIVERGE(expected=...,got=...)`.

- [ ] **Step 2: Test on known-good + known-bad**

Run: `python3 tools/frmcmp.py validate 090100000000000080 data/wire/physique9.json` → all OK.
Run: `python3 tools/frmcmp.py validate 0901000000803f0000 data/wire/physique9.json` → DIVERGE on scale + hairColor.

- [ ] **Step 3: Commit**

```bash
git add tools/frmcmp.py
git commit -m "tools(frmcmp): validate mode — field-level check against data/wire specs"
```

---

## Self-review notes

- Spec coverage: §1 spec format→Task 1; §2 transforms→Task 2; §3 validator→Task 3; §4 regression test→Task 4; CCP const→Task 5; §5 tooling→Task 6. All spec sections have a task.
- Type consistency: `FrameSpec`/`FieldSpec`/`LoadSpec`/`ValidatePhysique`/`Divergence` names consistent across Tasks 1→3→5.
- The regression gate (Task 4) is the load-bearing deliverable — it is the test whose absence let the crash ship.