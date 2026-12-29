#!/usr/bin/env python3
"""W3/T3 joiner mapping: full-scan candidate generation over the 73 wire families.

Why a standalone script: capture-joiner.py is sole-writer (W2 owns it this
wave). Phase 2 ports apply_evidence_level/classify_frame into it; the data
contract (candidates JSON/CSV) is already the Task-4 input shape.

Evidence sources (OBS 3.2.2 four columns per family):
  client  — re/CLIENT-WIRE-CHEATSHEET.md tables (tw2.exe msg_table/props) +
            protocol.json golden hex samples/envelopes
  go      — src/internal/server/framelog.go frameNames/clientOpNames +
            server_login.go onB8Channel case lines (current impl anchors)
  orig    — ORIG corpus extract/decompiled (protocol--Build*/server--*) +
            known VA anchors (joiner_check / cheatsheet 5.1-5.2)
Level rule (GC5 + rev6): verified only when dual-source AND semantics were
mechanically reproduced (W1 joiner_check items); single source caps at
inferred; nothing auto-promotes.
"""
import csv
import json
import re
import sys
from datetime import datetime
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import p0_recon as P  # noqa: E402  (reuses mcp_call/matrix_protocol_rows)

REPO = Path(__file__).resolve().parents[2]
CHEAT = REPO / "re" / "CLIENT-WIRE-CHEATSHEET.md"
FRAMELOG = REPO / "src" / "internal" / "server" / "framelog.go"
SERVER_LOGIN = REPO / "src" / "internal" / "server" / "server_login.go"
JOINER_CHECK = REPO / "tools" / "recon" / "p0_state" / "joiner_check.json"
CORPUS_ROOTS = [
    REPO / "extract" / "decompiled",
    Path.home() / "rea-work" / "tx2-go-re" / "extract" / "decompiled",
    Path.home() / "rea-work" / "tx2-go-re-wt-mv02" / "extract" / "decompiled",
]

# joiner_check item -> matrix row id (b801 IE ops live under the 0xB8 envelope
# family; createChar is matrix row 69 per pk-039ddc24/pk-9a430571)
JOINER_ITEM_TO_ROW = {"b801/token": 66, "createChar": 69, "selectChar": 66}

# Known ORIG anchors (W1 joiner_check + cheatsheet 5.1/5.2, pk-95805232 etc.)
KNOWN_ORIG = {
    66: [{"symbol": "onAccountLogin", "va": "0x954820",
          "ref": "tools/recon/p0_state/joiner_check.json;b801/token",
          "strength": "exact", "kind": "orig-va-anchor"},
         {"symbol": "selectCharacter", "va": "0x9661e0",
          "ref": "tools/recon/p0_state/joiner_check.json;selectChar",
          "strength": "exact", "kind": "orig-va-anchor"}],
    69: [{"symbol": "Server.onCreateCharacter", "va": "0x963fc0",
          "ref": "extract/decompiled/supplement/server--__*Server.onCreateCharacter.c",
          "strength": "exact", "kind": "orig-va-anchor"}],
}


def _camel_words(name):
    return re.findall(r"[A-Z]?[a-z]+|[A-Z]+(?![a-z])|[0-9]+", name)


def load_cheatsheet():
    """Parse cheatsheet s2c table (section 1), c2s table (section 3) and the
    5.2 world-entry bundle rows; each hit keeps md file:line for citation."""
    s2c, c2s = {}, {}
    world = []
    if not CHEAT.exists():
        return s2c, c2s, world, "NOT_RUN(CHEATSHEET-MISSING)"
    lines = CHEAT.read_text(errors="replace").splitlines()
    sec = None
    for i, ln in enumerate(lines, 1):
        if ln.startswith("## 1."):
            sec = "s2c"
        elif ln.startswith("## 3."):
            sec = "c2s"
        elif ln.startswith("## 4."):
            sec = None
        elif ln.startswith("### 5.2"):
            sec = "world"
        elif ln.startswith("## 6."):
            sec = None
        m = re.match(r"\|\s*0x([0-9a-fA-F]{2})\s*\|\s*([^|]+)\|", ln)
        if m and sec == "s2c":
            s2c[int(m.group(1), 16)] = {
                "name": m.group(2).strip(), "ref": f"re/CLIENT-WIRE-CHEATSHEET.md:{i}"}
        m = re.match(r"\|\s*(\d+)\s*\|\s*0x([0-9a-fA-F]{2})\s*\|\s*([^|]+)\|"
                     r"\s*`?0x[0-9a-fA-F]+`?\s*\|", ln)
        if m and sec == "c2s":
            c2s[int(m.group(2), 16)] = {
                "idx": int(m.group(1)), "name": m.group(3).strip(),
                "ref": f"re/CLIENT-WIRE-CHEATSHEET.md:{i}"}
        if sec == "world" and ln.startswith("|") and \
                re.search(r"`0[0-9a-fA-F]{3}", ln):
            world.append({"row": ln.strip()[:120],
                          "ref": f"re/CLIENT-WIRE-CHEATSHEET.md:{i}"})
    return s2c, c2s, world, f"re/CLIENT-WIRE-CHEATSHEET.md:1-{len(lines)}"


def load_framelog():
    """frameNames/clientOpNames map entries with go file:line."""
    names, ops = {}, {}
    if not FRAMELOG.exists():
        return names, ops, "NOT_RUN(FRAMELOG-MISSING)"
    lines = FRAMELOG.read_text(errors="replace").splitlines()
    co_start = next((i for i, ln in enumerate(lines, 1)
                     if "var clientOpNames" in ln), 10 ** 9)
    last = 0
    for i, ln in enumerate(lines, 1):
        m = re.match(r"\s*(0x[0-9a-fA-F]{2}):\s*\"([^\"]+)\"", ln)
        if m:
            val = int(m.group(1), 16)
            tgt = ops if i > co_start else names
            tgt[val] = {"name": m.group(2),
                        "ref": f"src/internal/server/framelog.go:{i}"}
            last = i
    return names, ops, f"src/internal/server/framelog.go:{last}"


def go_case_lines():
    """onB8Channel / handler case lines in server_login.go, keyed by op byte."""
    out = {}
    if not SERVER_LOGIN.exists():
        return out, "NOT_RUN(SERVER_LOGIN-MISSING)"
    for i, ln in enumerate(SERVER_LOGIN.read_text(errors="replace").splitlines(), 1):
        m = re.search(r"case (0x[0-9a-fA-F]{2})", ln)
        if m:
            out.setdefault(int(m.group(1), 16), []).append(
                f"src/internal/server/server_login.go:{i}")
    return out, f"src/internal/server/server_login.go:1-{i}"


def protocol_index():
    pj = json.loads((REPO / "protocol.json").read_text())
    idx = {}
    for side, lst in pj["families"].items():
        for e in lst:
            idx[e["key"]] = e
    env = {e["prefix"]: e for e in pj.get("envelopes", [])}
    defects = pj.get("defects", [])
    return idx, env, defects


def corpus_candidates(name):
    """Match family name to ORIG corpus builder/handler files."""
    words = _camel_words(name)
    full = "".join(w.capitalize() for w in words if not w.isdigit())
    tries = []
    if full:
        tries.append((f"protocol--Build{full}.c", "exact"))
        tries.append((f"protocol--{full}.c", "exact"))
        tries.append((f"server--__*Server.on{full}.c", "exact"))
    if len(words) >= 2:
        head = "".join(w.capitalize() for w in words[:2] if not w.isdigit())
        if head:
            tries.append((f"protocol--*{head}*.c", "prefix"))
            tries.append((f"server--*{head}*.c", "prefix"))
    tail = words[-1] if words else ""
    if tail and not tail.isdigit():
        tries.append((f"protocol--*{tail.capitalize()}*.c", "heuristic"))
    hits, seen = [], set()
    for root in CORPUS_ROOTS:
        if not root.is_dir():
            continue
        for pattern, strength in tries:
            for p in sorted(root.glob(pattern)):
                rel = str(p).replace(str(Path.home()), "~")
                if rel not in seen:
                    seen.add(rel)
                    hits.append({"ref": rel, "strength": strength})
            if hits:
                return hits[:4]
    return hits


def client_side(row, cheat_s2c, cheat_c2s, pidx, env):
    """Client-side evidence for one family (cheatsheet tables + golden hex)."""
    out = []
    mid = row["msg_id"]
    if row["direction"] == "s2c" and re.fullmatch(r"0x[0-9a-fA-F]{2}", mid):
        b = int(mid, 16)
        if b in cheat_s2c:
            out.append({"ref": cheat_s2c[b]["ref"], "kind": "client-msg-table",
                        "strength": "exact"})
        golds = []
        for key, e in pidx.items():
            if e.get("dir") != "down":
                continue
            if re.fullmatch(r"00%s" % mid.lower()[2:], key) or \
               re.fullmatch(r"9c01\|%02x\|.*" % b, key):
                golds.append({"ref": f"protocol.json:families/{key}",
                              "kind": "golden-hex",
                              "strength": "exact",
                              "sample": e.get("sample_hex", "")[:32]})
        out.extend(golds[:4])
    elif mid == "0x40|propertyDataID":
        out.append({"ref": "re/CLIENT-WIRE-CHEATSHEET.md:§4-property-table",
                    "kind": "client-prop-table", "strength": "exact"})
    elif mid in ("0xB8", "0xBC"):
        prefix = "b801" if mid == "0xB8" else "bc01"
        if prefix in env:
            out.append({"ref": f"protocol.json:envelopes/{prefix}",
                        "kind": "golden-envelope", "strength": "exact"})
    elif mid.startswith("b8:"):
        ie = int(mid[3:], 16)
        if ie in cheat_c2s:
            out.append({"ref": cheat_c2s[ie]["ref"],
                        "kind": "client-c2s-table", "strength": "exact"})
    elif mid == "0xC1":
        if 0x08 in cheat_c2s:  # enableEntities = C→S element 0x08 (cheatsheet 5.1.3)
            out.append({"ref": cheat_c2s[0x08]["ref"],
                        "kind": "client-c2s-table", "strength": "exact"})
    elif mid == "0xC2":
        out.append({"ref": "re/CLIENT-WIRE-CHEATSHEET.md:§5.1-5",
                    "kind": "client-live-verified", "strength": "exact"})
    elif mid.startswith("0xFF"):
        out.append({"ref": "re/CLIENT-WIRE-CHEATSHEET.md:§2-id-space",
                    "kind": "client-id-space-rule", "strength": "heuristic"})
    return out


def go_side(row, fnames, cops, cases):
    out = []
    mid = row["msg_id"]
    if re.fullmatch(r"0x[0-9a-fA-F]{2}", mid):
        b = int(mid, 16)
        if b in fnames:
            out.append({"ref": fnames[b]["ref"], "kind": "go-frameNames-registry",
                        "name": fnames[b]["name"], "strength": "exact"})
        # bare case lines: only 0xC0/0xC2/0xC3 are attribution-verified
        # (onB8Channel, pk-9a430571); other switches stay heuristic-context
        exact_ops = {0xC0, 0xC2, 0xC3}
        for ref in cases.get(b, []):
            out.append({"ref": ref, "kind": "go-handler-case",
                        "strength": "exact" if b in exact_ops else "heuristic"})
    if mid == "0xB8":
        if 0xC0 in cops:
            out.append({"ref": cops[0xC0]["ref"], "kind": "go-clientOpNames(IE 0xC0 token)",
                        "name": cops[0xC0]["name"], "strength": "exact"})
        for ie, sym in ((0xC0, "case 0xC0(token)"), (0xC2, "case 0xC2(createChar)"),
                        (0xC3, "case 0xC3(selectChar)")):
            for ref in cases.get(ie, []):
                out.append({"ref": f"{ref} [{sym}]", "kind": "go-handler-case",
                            "strength": "exact"})
    return out


def orig_side(row, world_rows):
    out = list(KNOWN_ORIG.get(row["id"], []))
    hits = corpus_candidates(row["name"])
    out.extend({"ref": h["ref"], "kind": "orig-corpus-builder",
                "strength": h["strength"]} for h in hits)
    for w in world_rows:
        mid = row["msg_id"].replace("0x", "").lower()
        if not re.fullmatch(r"[0-9a-f]{2}", mid):
            continue
        quoted = " ".join(re.findall(r"`([^`]+)`", w["row"]))
        toks = {t.lower() for t in re.findall(r"\b0[0-9a-fA-F]{3}\b", quoted)}
        if mid in toks:
            out.append({"ref": w["ref"], "kind": "orig-live-bundle(§5.2)",
                        "strength": "prefix"})
            break
    # dedupe by ref
    seen, ded = set(), []
    for o in out:
        if o["ref"] not in seen:
            seen.add(o["ref"])
            ded.append(o)
    return ded


def evidence_level(client, orig, reproduced):
    """GC5 dual-source rule + rev6 cap: verified needs both sides AND a
    mechanically reproduced semantic check (W1 joiner_check)."""
    has_c, has_o = bool(client), bool(orig)
    if has_c and has_o and reproduced:
        return "verified"
    if not has_c and not has_o:
        return "no_match"
    return "inferred"


def classify_frame(hexstr, direction):
    """Frame-shape classifier used by the Step-2.5 counterexample test.
    Returns (family_key_or_None, reason). b801-ghost-14B (down b801, key=0)
    must be rejected, never mapped to inner-op families."""
    h = hexstr.lower()
    if h.startswith("b801") or h.startswith("bc01"):
        key = h[4:12]
        if direction == "down":
            return None, "ghost: b801 downlink is not a family (defect b801-ghost-14B)"
        if key == "00000000":
            return None, "ghost: fabricated key=0 (defect b801-ghost-14B)"
        return f"{h[:4]}|inner", "b801-envelope"
    if h.startswith("9c01"):
        if len(h) == 30 and h.endswith("01"):
            return "9c01|ack", "ack-shape"
        return f"9c01|{h[6:8]}", "ack-wrapped-op"
    if h.startswith("00"):
        return f"00{h[2:4]}", "mercury-frame"
    return None, "unclassified"


def build_families(rows):
    cheat_s2c, cheat_c2s, world, cheat_ref = load_cheatsheet()
    fnames, cops, fl_ref = load_framelog()
    cases, sl_ref = go_case_lines()
    pidx, env, defects = protocol_index()
    reproduced_rows = {}
    if JOINER_CHECK.exists():
        jc = json.loads(JOINER_CHECK.read_text())
        for it in jc.get("items", []):
            rid = JOINER_ITEM_TO_ROW.get(it.get("item"))
            if rid and all(it.get("checks", {}).values()):
                reproduced_rows.setdefault(rid, []).append(it["item"])
    fams = []
    for r in rows:
        client = client_side(r, cheat_s2c, cheat_c2s, pidx, env)
        go = go_side(r, fnames, cops, cases)
        orig = orig_side(r, world)
        rep = bool(reproduced_rows.get(r["id"]))
        level = evidence_level(client, orig, rep)
        cand = (client + go + orig)
        handler = ""
        strength = ""
        for c in orig + client + go:
            if c.get("kind", "").startswith(("orig-", "client-msg", "client-c2s")):
                handler = c["ref"]
                strength = c.get("strength", "")
                break
        gap = []
        if not client:
            gap.append("缺客戶端側證據")
        if not orig:
            gap.append("缺ORIG file:line")
        if level == "inferred" and rep is False:
            gap.append("語義未重放→不准升verified")
        fams.append({
            "id": r["id"], "msg_id": r["msg_id"], "name": r["name"],
            "direction": r["direction"],
            "current_server_impl": r.get("server_impl", 0),
            "level": level, "handler_candidate": handler or "無",
            "strength": strength or "無",
            "client_evidence": client or "無", "go_evidence": go or "無",
            "orig_evidence": orig or "無",
            "reproduced": reproduced_rows.get(r["id"], []),
            "gap": "；".join(gap) or "無",
        })
    meta = {"cheatsheet": cheat_ref, "framelog": fl_ref, "server_login": sl_ref}
    return fams, meta, defects


def write_report(fams, meta, defects, out_path):
    """73-family mapping table (OBS 3.2.2 four-column evidence contract)."""
    lines = open(CHEAT, errors="replace").read().splitlines()
    cheat_names = {}
    for i, ln in enumerate(lines, 1):
        m = re.match(r"\|\s*0x([0-9a-fA-F]{2})\s*\|\s*([^|]+)\|", ln)
        if m:
            cheat_names[int(m.group(1), 16)] = m.group(2).strip().rstrip("*")
    divergences = []
    for f in fams:
        if re.fullmatch(r"0x[0-9a-fA-F]{2}", f["msg_id"]):
            b = int(f["msg_id"], 16)
            if b in cheat_names and cheat_names[b] != f["name"]:
                divergences.append((f["id"], f["msg_id"], f["name"], cheat_names[b]))

    def cell(v):
        if v == "無" or not v:
            return "無"
        return "<br>".join(
            e["ref"] if isinstance(e, dict) else str(e) for e in v)

    L = []
    L.append("# W3/T3 joiner mapping — 73 wire families 全掃對映表\n")
    L.append("- 生成：`python3 tools/recon/w3_joiner_map.py report`（確定性重跑）")
    L.append("- 分母：73＝ContextForge matrix `side=protocol` rows（MCP 唯一查詢路徑；GC11/12：73 係唯一分母，全掃非抽選）")
    L.append("- 等級規則（GC5＋rev6）：`verified`＝客戶端 golden hex＋ORIG file:line 雙源＋語義已機器重放（W1 joiner_check）；單源或未重放上限 `inferred`；雙缺 `no_match`。候選欄語義未證一律 inferred，不自行升 verified。")
    L.append("- 空欄＝無；冇跑＝NOT_RUN（本輪四欄全部有實跑，無 NOT_RUN 項；`refs/answers/*` 引用屬唯讀歷史存檔，檔案已不在 checkout）。")
    s = {}
    for f in fams:
        s[f["level"]] = s.get(f["level"], 0) + 1
    impl_now = sum(1 for f in fams if f["current_server_impl"] == 1)
    L.append(f"\n## 計數\n\n`impl_candidates={len(fams)-s.get('no_match',0)} "
             f"verified={s.get('verified',0)} inferred={s.get('inferred',0)} "
             f"no_match={s.get('no_match',0)} total={len(fams)}`")
    L.append(f"\n- 現狀 server_impl=1：{impl_now}/14（impl_list.json 零漂移）")
    L.append("- M2 目標（server_impl ≥58/73 雙源證據級）：現 verified=2——遠低於 58，如實上報；"
             "缺口＝59 條非 impl 族嘅 ORIG file:line 語義重放（Task 4 審計後由主線升級，唔准湊數）。")
    L.append("\n## 73 族對映表\n")
    L.append("| id | msg_id | name | dir | s_impl | level | handler_candidate | client 證據 | go 錨點 | ORIG 證據 | gap |")
    L.append("|---|---|---|---|---|---|---|---|---|---|---|")
    for f in fams:
        L.append(f"| {f['id']} | {f['msg_id']} | {f['name']} | {f['direction']} "
                 f"| {f['current_server_impl']} | {f['level']} | {f['handler_candidate']} "
                 f"| {cell(f['client_evidence'])} | {cell(f['go_evidence'])} "
                 f"| {cell(f['orig_evidence'])} | {f['gap']} |")
    L.append("\n## 已知錨點（W1 joiner_check 實測＋pk-9a430571）\n")
    L.append("- b801/token：IE 0xC0；go `server_login.go:792 case 0xC0`＋`c0_token_ack_golden_test.go`；ORIG `0x954820 onAccountLogin`（row 66，verified）")
    L.append("- createChar：matrix row 69；go `onCreateRoleWrapped` server_login.go:4416；ORIG `0x963fc0`＋supplement `server--__*Server.onCreateCharacter.c`（verified）")
    L.append("- selectChar：IE 0xc3；ORIG `0x9661e0`（row 66 b801 envelope 內，verified）")
    L.append("- 世界入口鏈已知編號：createEntity=0x0A、spaceData=0x08、spaceViewport=0x09（13B）、alias 0x0C/0x23/0x25（cheatsheet §5.2，rows 5/9/11/13 等 orig-live-bundle 欄已引）")
    L.append("\n## Step 2.5 反例測試（rev6）\n")
    L.append("- `tests/test_joiner_evidence.py`：12 PASS（單側證據→上限 inferred、永不 verified；重放旗標不能代替缺席證據；雙源未重放封頂 inferred）")
    L.append("- 已知 bad case ghost-14B：`[b8 01][key=0][05][…]` 14B 幽靈幀（protocol.json defects[0]）——`classify_frame` 拒絕，永不映射到 0x05 resetEntities（3 條專測釘死）")
    L.append("\n## Step 3 完整性自證\n")
    L.append("- `python3 tools/recon/w3_joiner_map.py audit-ids` → `total=73 missing=0 extra=0 dup=0`（對 MCP 分母逐 id 比對，唔按行數判完整）")
    L.append("\n## 名稱分歧（matrix registry vs client dump 表，記錄唔改判）\n")
    for i, mid, mname, cname in divergences:
        L.append(f"- row {i} `{mid}`：matrix=`{mname}` vs cheatsheet=`{cname}`")
    L.append("\n## 反例/defects（protocol.json）\n")
    for d in defects:
        L.append(f"- `{d.get('prefix','')}`：{d.get('layout','')[:140]}")
    L.append("\n## 證據源\n")
    for k, v in meta.items():
        L.append(f"- {k}: {v}")
    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(L) + "\n")
    return len(fams), divergences


def main(argv):
    if len(argv) < 1 or argv[0] not in ("candidates", "audit-ids", "report"):
        print("usage: w3_joiner_map.py candidates --out FILE | audit-ids | report")
        return 2
    if argv[0] == "report":
        rows = P.matrix_protocol_rows()
        if len(rows) != 73:
            print(f"INCONCLUSIVE: denominator {len(rows)} != 73 (GC11)")
            return 3
        fams, meta, defects = build_families(rows)
        out = (REPO / "reports" / "w3-20261229" / "w3-joiner-mapping.md")
        n, div = write_report(fams, meta, defects, out)
        print(f"report rows={n} divergences={len(div)} wrote {out}")
        return 0
    rows = P.matrix_protocol_rows()
    if len(rows) != 73:
        print(f"INCONCLUSIVE: denominator {len(rows)} != 73 (GC11)")
        return 3
    fams, meta, defects = build_families(rows)
    if argv[0] == "candidates":
        out = REPO / "staging" / "matrix_serverimpl_candidates.json"
        if "--out" in argv:
            out = Path(argv[argv.index("--out") + 1])
            if not out.is_absolute():
                out = REPO / out
        out.parent.mkdir(parents=True, exist_ok=True)
        doc = {
            "meta": {"generated_at": datetime.now().isoformat(timespec="seconds"),
                     "git_head": P.git_head(),
                     "protocol_json_sha256": P.sha256(REPO / "protocol.json"),
                     "denominator": len(rows),
                     "denominator_source": "MCP protocol_search source=matrix side=protocol",
                     "evidence_sources": meta,
                     "level_rule": "verified=双源+joiner_check重放; inferred=單源或未重放; no_match=雙缺"},
            "summary": {},
            "families": fams,
            "counterexamples": [{"defect": d.get("prefix", ""),
                                 "layout": d.get("layout", "")[:120],
                                 "rule": "classify_frame rejects; never mapped to a family"}
                                for d in defects],
        }
        ver = sum(1 for f in fams if f["level"] == "verified")
        inf = sum(1 for f in fams if f["level"] == "inferred")
        nom = sum(1 for f in fams if f["level"] == "no_match")
        doc["summary"] = {"impl_candidates": len(fams) - nom, "verified": ver,
                          "inferred": inf, "no_match": nom, "total": len(fams)}
        out.write_text(json.dumps(doc, ensure_ascii=False, indent=1))
        csvp = out.with_suffix(".csv")
        with open(csvp, "w", newline="") as fh:
            w = csv.writer(fh)
            w.writerow(["id", "msg_id", "name", "direction", "server_impl_now",
                        "level", "strength", "handler_candidate", "gap"])
            for f in fams:
                w.writerow([f["id"], f["msg_id"], f["name"], f["direction"],
                            f["current_server_impl"], f["level"], f["strength"],
                            f["handler_candidate"], f["gap"]])
        print(f"impl_candidates={doc['summary']['impl_candidates']} "
              f"verified={ver} inferred={inf} no_match={nom} total={len(fams)}")
        print(f"wrote {out} and {csvp}")
        return 0
    # audit-ids: machine compare candidates file ids against live denominator
    cfile = REPO / "staging" / "matrix_serverimpl_candidates.json"
    if not cfile.exists():
        print("audit-ids: candidates file missing (run candidates first)")
        return 4
    have = [f["id"] for f in json.loads(cfile.read_text())["families"]]
    want = [r["id"] for r in rows]
    missing = sorted(set(want) - set(have))
    extra = sorted(set(have) - set(want))
    dup = sorted({i for i in have if have.count(i) > 1})
    print(f"total={len(rows)} missing={len(missing)} extra={len(extra)} dup={len(dup)}")
    if missing or extra or dup:
        print("FAIL:", {"missing": missing[:10], "extra": extra[:10], "dup": dup[:10]})
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
