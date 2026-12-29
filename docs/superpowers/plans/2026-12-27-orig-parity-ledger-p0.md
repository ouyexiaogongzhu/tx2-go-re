# ORIG 復刻台帳（P0）Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** 建立 protocol.json 族 → 域／玩家功能 → Go handler 的單一進度台帳，把 107 個 class=unknown 的 downlink 族歸屬（有證據）並提供嚴格 parity 閘（extras=0）供每張票簽收。

**Architecture:** 純 Python stdlib 的 `tools/parity_ledger.py` 讀 protocol.json + `docs/orig-parity-domains.json` 生成 `docs/orig-parity-ledger.md`；域對照表由分類工作填入證據（aoci／decomp／golden／src）；`tools/parity_gate.py` 重置 family_parity 的解析與 golden 集合，對 live run 的 TX 族做硬閘（extras>0 或無 TX 幀皆 FAIL）。全部唯讀 protocol.json／golden，不改 Go 源碼。

**Tech Stack:** Python 3 stdlib（json/argparse/pathlib/re）、現有 `tools/family_parity.py`、`tools/golden_census.py`。

**Spec:** `docs/superpowers/specs/2026-12-27-orig-parity-restore-design.md`

## Global Constraints
- 只改 235 `/home/vincent/rea-work/tx2-go-re`；全部命令經 ssh desktop；不 push、不重啟（Manager 負責合入）。
- 不改 `protocol.json`、`golden/*`、密封標答、Go 源碼；不新增第三方依賴（只用 Python stdlib）。
- 單側觀測候選 status 固定 inferred；未實跑不得報 PASS。
- 遵守 ponytail：最小 diff、不新增選項／抽象／設定、註解只寫 why。
- 每個 task 先紅後綠、獨立 commit；已知既有紅只有 `TestCheckBoatsLoopBodyGolden`（本計劃不跑 Go 測試）。

## Review Focus
1. protocol family 的 `handler` 為空字串（145 中 142 個）→ ledger 不得 crash，該欄顯示 `—`。
2. `docs/orig-parity-domains.json` 有 protocol 已不存在的 key（過期）→ `validate` 報 `STALE_KEY <key>`，不可靜默忽略。
3. domain 標 `unknown` 但冇 evidence／reason → 報 `UNKNOWN_NO_EVIDENCE <key>`。
4. framelog 完全冇 TX downlink 幀（登入即失敗的 run）→ `parity_gate` 必須 FAIL `reason=no TX frames`，不可當 extras=0 PASS。
5. protocol.json 重複 key → `validate` 報 `DUP_KEY <key>`（Task 1 test 覆蓋）。
6. `--check` 時 domains 檔不存在 → 全部族視為 unclassified 並 exit 1，而不是拋 traceback。

---

### Task 1: 台帳生成器 `tools/parity_ledger.py`

**Files:**
- Create: `tools/parity_ledger.py`
- Create: `tools/parity_ledger_test.py`

**Interfaces:**
- Consumes: `protocol.json`（`families.uplink` / `families.downlink`，每項欄位 `key`, `dir`, `count_recorded`, `class`, `handler`, `status`）。
- Produces: `DOMAINS`, `load_families(repo) -> list[dict]`, `load_domains(path) -> dict`, `build_rows(families, domains) -> list[dict]`, `validate(rows, families, domains) -> list[str]`, `render_markdown(rows) -> str`, `main(argv=None) -> int`。Row dict 欄位：`key, dir, recorded, class, handler, status, domain, feature, evidence`。

- [ ] **Step 1: 寫失敗測試 `tools/parity_ledger_test.py`**

```python
import json, subprocess, sys, tempfile, os
from pathlib import Path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import parity_ledger as pl

def write(tmp, proto, doms=None):
    (Path(tmp)/"protocol.json").write_text(json.dumps(proto))
    if doms is not None:
        (Path(tmp)/"docs").mkdir(exist_ok=True)
        (Path(tmp)/"docs"/"orig-parity-domains.json").write_text(json.dumps(doms))

PROTO = {"families": {"uplink": [{"key":"0001|6","dir":"up","count_recorded":4,"class":"other:onBaseAppPacket","handler":"src/x.go:1","status":"inferred"}],
                      "downlink": [{"key":"a600","dir":"down","count_recorded":3,"class":"unknown","handler":"","status":"inferred"}]}}
DOMS = {"schema":"orig-parity-domains-v1","families":{
  "0001|6":{"domain":"world","feature":"enter","evidence":"src:src/x.go:1"},
  "a600":{"domain":"npc_quest","feature":"npc dialog","evidence":"golden:a600"}}}
with tempfile.TemporaryDirectory() as t:
    write(t, PROTO, DOMS)
    fams = pl.load_families(Path(t)); doms = pl.load_domains(Path(t)/"docs"/"orig-parity-domains.json")
    rows = pl.build_rows(fams, doms)
    assert [r["domain"] for r in rows] == ["world","npc_quest"], rows
    assert pl.validate(rows, fams, doms) == []
    # unclassified + unknown-no-evidence + stale + dup
    d2 = {"schema":"orig-parity-domains-v1","families":{"stale": {"domain":"world","feature":"x","evidence":"src:x"}}}
    rows2 = pl.build_rows(fams, d2)
    probs = pl.validate(rows2, fams, d2)
    assert "UNCLASSIFIED 0001|6" in probs and "UNCLASSIFIED a600" in probs and "STALE_KEY stale" in probs, probs
    d3 = {"schema":"orig-parity-domains-v1","families":{"0001|6":{"domain":"world","feature":"e","evidence":"src:x"},"a600":{"domain":"unknown","feature":"","evidence":""}}}
    probs3 = pl.validate(pl.build_rows(fams, d3), fams, d3)
    assert "UNKNOWN_NO_EVIDENCE a600" in probs3, probs3
    # dup key in protocol -> DUP_KEY
    proto_dup = {"families": {"uplink": [], "downlink": [PROTO["families"]["downlink"][0], PROTO["families"]["downlink"][0]]}}
    fd = pl.load_families(Path(t))  # unchanged real file
    doms_d = {"schema":"orig-parity-domains-v1","families":{"a600":{"domain":"npc_quest","feature":"d","evidence":"golden:a600"}}}
    assert "DUP_KEY a600" in pl.validate(pl.build_rows(proto_dup["families"]["downlink"], doms_d), proto_dup["families"]["downlink"], doms_d)
    # main --check: clean domains -> 0; bad domains -> 1; missing domains file -> 1 (no traceback)
    write(t, PROTO, DOMS)
    assert pl.main(["--repo", t, "--check"]) == 0
    write(t, PROTO, d2)
    assert pl.main(["--repo", t, "--check"]) == 1
    os.unlink(Path(t)/"docs"/"orig-parity-domains.json")
    assert pl.main(["--repo", t, "--check"]) == 1
# real repo pins
repo = Path(__file__).resolve().parent.parent
fams = pl.load_families(repo)
assert len([f for f in fams if f["dir"]=="up"]) == 36 and len([f for f in fams if f["dir"]=="down"]) == 145
print("parity_ledger_test OK")
```

- [ ] **Step 2: 跑測試確認 FAIL**
Run: `cd /home/vincent/rea-work/tx2-go-re && python3 tools/parity_ledger_test.py`
Expected: `ModuleNotFoundError: No module named 'parity_ledger'`（或 assertion fail）

- [ ] **Step 3: 實作 `tools/parity_ledger.py`**
- `DOMAINS = ("world","move_mount","combat_monster","npc_quest","skill_attr","item_shop","land_house","auction_social","unknown")`
- `load_families(repo)`: 回 `uplink + downlink`（保留 dir 值 `up`/`down`）。
- `load_domains(path)`: 檔不存在回 `{"families":{}}`；`schema != "orig-parity-domains-v1"` → `SystemExit("bad schema ...")`。
- `build_rows`: `d = domains.get("families",{}).get(f["key"],{})`; row 如上，預設 `domain="unclassified", feature="", evidence=""`；`handler` 為空時在 `render_markdown` 顯示 `—`。
- `validate(rows, families, domains)` 逐項產生問題字串：`DUP_KEY <key>`（families key 重複）、`UNCLASSIFIED <key>`、`BAD_DOMAIN <key> <domain>`、`UNKNOWN_NO_EVIDENCE <key>`（domain=="unknown" 且 feature 或 evidence 空）、`STALE_KEY <key>`（domains.families 有但 families 無）、`BAD_EVIDENCE <key>`（evidence 非空但不符合 `^(aoci:|decomp:|golden:|src:|run:)`）。
- `render_markdown(rows)`: 首行 `# ORIG 復刻台帳`，摘要 `total=<N> up=<n> down=<n> unclassified=<n> verified=<n> inferred=<n>`；每個 domain 一個 `## <domain>` 表（欄：key / dir / recorded / class / handler / status / feature / evidence）；域按 DOMAINS 順序，最後 unknown。
- `main(argv=None)`: argparse `--repo`（預設 `Path(__file__).resolve().parent.parent`）、`--domains`（預設 `<repo>/docs/orig-parity-domains.json`）、`--out`（預設 `<repo>/docs/orig-parity-ledger.md`）、`--check`（store_true）。`--check` 印問題到 stderr 並 return 1（有問題）／0；非 check 寫出檔案並印 `wrote <out> rows=<N> problems=<M>`，有問題仍 return 0。`if __name__ == "__main__": sys.exit(main())`。

- [ ] **Step 4: 跑測試確認 PASS**
Run: `cd /home/vincent/rea-work/tx2-go-re && python3 tools/parity_ledger_test.py`
Expected: `parity_ledger_test OK`

- [ ] **Step 5: Commit**
```bash
git add tools/parity_ledger.py tools/parity_ledger_test.py
git commit -m "tools: parity ledger generator for ORIG family-domain tracking"
```

---

### Task 2: 域對照表＋分類 107 個 unknown downlink 族

**Files:**
- Create: `docs/orig-parity-domains.json`
- Modify: `docs/orig-parity-ledger.md`（生成產物）

**Interfaces:**
- Consumes: Task 1 `python3 tools/parity_ledger.py` / `--check`；`protocol.json` 各族 `sample_hex`／`class`／`handler`；`golden/behavior-cases.json`、`golden/golden-inventory.json`；aoci-code MCP（183 本機 `127.0.0.1:3001/mcp`，`aoci_search scope=code`）；`re/decomp/tw2server/*.c`；`zword-rescue-scout/out/tw2{gate,server}-goresym.json`。
- Produces: `docs/orig-parity-domains.json`，schema：
`{"schema":"orig-parity-domains-v1","families":{"<key>":{"domain":"<DOMAINS 之一>","feature":"<短名詞>","evidence":"<tokens>"}}}`；181 個 key 全部要有條目；`evidence` 格式 `aoci:<id>|decomp:<file>:<line>|golden:<ref>|src:<file>:<line>|run:<run-id>` 至少一項；`domain=="unknown"` 時 `feature` 或 `evidence` 必須寫明缺什麼證據（仍要非空，否則 validate 報錯）。

- [ ] **Step 1: 生成 181 個 key 清單並跑 check 取未歸屬清單**
Run: `cd /home/vincent/rea-work/tx2-go-re && python3 tools/parity_ledger.py --check 2>&1 | head -5; python3 -c "import json;d=json.load(open('protocol.json'));print(len(d['families']['uplink']),len(d['families']['downlink']))"`
Expected: 輸出 `UNCLASSIFIED ...` 181 行（首跑）；數字 `36 145`。

- [ ] **Step 2: 先填已有明確證據的族（uplink 36 個有 class/handler 的、downlink 38 個 class 非 unknown 或 class=dispatch:*/opaque-ack）**
逐族寫 domain/feature/evidence；evidence 至少引 protocol.json 的 class/handler 行：`src:<handler>` 或 `golden:<key class=...>`。domain 依 spec 8 域；不確定者先留 `unclassified` 下批處理。

- [ ] **Step 3: 分類 107 個 class=unknown 的 downlink 族（每批 ≤40，逐批 append 寫入 domains 檔）**
每族讀 `sample_hex`、`len_variants`、`first_t`→對照 `golden/behavior-cases.json` 的 action_segments／golden-inventory；再查 aoci `aoci_search scope=code` 關鍵字（opcode hex、frame 特徵）→回 decomp／Go 源碼；證據不足但能寫清缺什麼者 `domain="unknown"`＋`feature="needs ORIG trace: <what>"`；不准編造。
Run（每批後）: `python3 tools/parity_ledger.py --check`；未清 0 前不進 Task 3。

- [ ] **Step 4: 清到 0 problems 並生成台帳**
Run: `cd /home/vincent/rea-work/tx2-go-re && python3 tools/parity_ledger.py && python3 tools/parity_ledger.py --check; echo rc=$?`
Expected: `wrote docs/orig-parity-ledger.md rows=181 problems=0`、`rc=0`；台帳摘要行含 `unclassified=0`。

- [ ] **Step 5: Commit**
```bash
git add docs/orig-parity-domains.json docs/orig-parity-ledger.md
git commit -m "docs: ORIG parity domain map and generated ledger (P0)"
```

---

### Task 3: 嚴格 parity 閘 `tools/parity_gate.py`＋工作流文件

**Files:**
- Create: `tools/parity_gate.py`
- Create: `tools/parity_gate_test.py`
- Modify: `docs/obs-daily.md`（工作流段落尾加 3 行）

**Interfaces:**
- Consumes: `tools/family_parity.py` 的 `find_log(repo, run)`／`parse_down(lines)`；`protocol.json` `families.downlink[*].key`。
- Produces: `gate(keys: set[str], golden: set[str]) -> list[str]`（sorted extras）；`main(argv=None) -> int`（`--run RUNID` 必填、`--log PATH` 可選；PASS 印 `PARITY GATE: PASS run=<id> extras=0` return 0；FAIL 印 `PARITY GATE: FAIL run=<id> extras=<N> keys=[...]` return 1；無 TX 幀印 `PARITY GATE: FAIL run=<id> reason=no TX frames` return 1）。

- [ ] **Step 1: 寫失敗測試 `tools/parity_gate_test.py`**

```python
import os, sys, tempfile
from pathlib import Path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import parity_gate as pg

assert pg.gate({"a600","9c01|ack"}, {"9c01|ack"}) == ["a600"]
assert pg.gate(set(), {"9c01|ack"}) == []
LOG = """2026-12-26T22:24:17.001 INFO framelog sid=1 n=2 op=0xa6 dir=tx origin=synth mode=gate发 clientInterface(b801) (7B)
2026-12-26T22:24:17.001 INFO framelog     a6 00 8c 02 00 00 00
"""
EMPTY = "2026-12-26T22:24:17.002 INFO framelog sid=1 n=3 op=0x03 dir=rx origin=unknown mode=gate收包原文 (4B)\n2026-12-26T22:24:17.002 INFO framelog     b8 01 c3 0c\n"
with tempfile.TemporaryDirectory() as t:
    p = Path(t)/"f.log"; p.write_text(LOG)
    assert pg.main(["--run","x","--log",str(p)]) == 1
    p.write_text(EMPTY)
    assert pg.main(["--run","x","--log",str(p)]) == 1
print("parity_gate_test OK")
```

- [ ] **Step 2: 跑測試確認 FAIL**
Run: `cd /home/vincent/rea-work/tx2-go-re && python3 tools/parity_gate_test.py`
Expected: `ModuleNotFoundError: No module named 'parity_gate'`

- [ ] **Step 3: 實作 `tools/parity_gate.py`**（import `family_parity` 的 `find_log`、`parse_down`；`REPO = Path(__file__).resolve().parent.parent`；golden set 讀 `protocol.json`；`--log` 缺省用 `find_log(REPO, args.run)`；`fams, skipped = parse_down(open(log))`；`keys=set(fams)`；`not keys` → no TX frames FAIL；否則 `extras=gate(keys, golden)`；印 skipped 行如有 `unknown: <skipped> block(s) skipped`）。`sys.exit(main())`。

- [ ] **Step 4: 跑測試＋真 run 驗證**
Run: `cd /home/vincent/rea-work/tx2-go-re && python3 tools/parity_gate_test.py && python3 tools/parity_gate.py --run obs-6bb39c6c; echo rc=$?; python3 tools/parity_gate.py --run 30b456d; echo rc=$?`
Expected: `parity_gate_test OK`；obs-6bb39c6c `PARITY GATE: PASS ... extras=0` rc=0；30b456d `PARITY GATE: FAIL ... extras=3` rc=1。

- [ ] **Step 5: 更新 `docs/obs-daily.md`**
在工作流六步段尾加 3 行（不改其他節）：`族／域台帳：python3 tools/parity_ledger.py --check（每個 commit 後必 0 problems）`；`run 簽收閘：python3 tools/parity_gate.py --run <run-id>（extras=0 PASS；無 TX 幀 FAIL）`；`新 opcode／未知族先填入 docs/orig-parity-domains.json（附證據）再開票`。

- [ ] **Step 6: Commit**
```bash
git add tools/parity_gate.py tools/parity_gate_test.py docs/obs-daily.md
git commit -m "tools: strict parity gate (extras=0) + obs-daily workflow wiring"
```
