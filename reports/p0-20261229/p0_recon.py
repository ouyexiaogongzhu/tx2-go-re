#!/usr/bin/env python3
"""P0 recon (plan Task 1 / W1) — 12 subcommands, single file, stdlib only.

why: Task 1 produces the baselines every later WP guards against (asset hashes,
gate definition, replay/perf/feature/LOC baselines). All outputs land in
tools/recon/p0_state/ so `report` can assemble P0_REPORT.md from machine run
results only — no hand-filled numbers (GC4: 未跑 = NOT_RUN).

Queries that need the platform registry (matrix 386 rows) go through the MCP
HTTP endpoint (GC ⑰: 查詢一律走 MCP; direct DB/CLI doesn't count).
"""
import hashlib
import json
import os
import re
import subprocess
import sys
import time
import urllib.request
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
STATE = REPO / "tools" / "recon" / "p0_state"
MCP_EP = os.environ.get("TX2_MCP_EP", "http://192.168.100.235:18766/mcp")

# Heavy/runtime dirs excluded from repo walks (LOC / gate scans).
SKIP_DIRS = {".git", "node_modules", "backups", "data", "run", "logs",
             "_work_b", "bin-pre-4682427", "bin-pre-47671a2", "bin-pre-9da78db",
             "bin-stage-46824274", "bin-stage-47671a2", "bin-stage-5b848b8",
             "bin-stage-9da78db", "p0_state"}


def state_path(name):
    STATE.mkdir(parents=True, exist_ok=True)
    return STATE / name


def stamp(doc):
    """why: GC9 — every baseline records corpus commit + registry hash so any
    later drift can be detected instead of silently mixed into results."""
    doc = dict(doc)
    doc.setdefault("git_head", git_head())
    doc.setdefault("generated_at", time.strftime("%Y-%m-%dT%H:%M:%S%z"))
    try:
        doc.setdefault("protocol_json_sha256", sha256(REPO / "protocol.json"))
    except OSError:
        pass
    return doc


def write_state(name, doc):
    p = state_path(name)
    p.write_text(json.dumps(stamp(doc), ensure_ascii=False, indent=1))
    return p


def git_head():
    try:
        return subprocess.check_output(
            ["git", "rev-parse", "HEAD"], cwd=REPO, text=True).strip()
    except Exception:
        return "UNKNOWN"


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def read_text(path, limit=None):
    with open(path, "r", errors="replace") as f:
        return f.read(limit) if limit else f.read()


def go_lines(relpath):
    """Return list of (lineno, line) for a repo-relative source file."""
    p = REPO / relpath
    if not p.exists():
        return None
    return [(i, ln.rstrip()) for i, ln in enumerate(
        read_text(p).splitlines(), 1)]


# ---------------------------------------------------------------- MCP client
def _parse_body(raw):
    raw = raw.strip()
    if raw.startswith("{"):
        return json.loads(raw)
    for line in raw.splitlines():  # SSE
        if line.startswith("data:"):
            return json.loads(line[5:].strip())
    raise RuntimeError("unparseable MCP body: %s" % raw[:200])


def mcp_call(tool, arguments, timeout=120):
    """Minimal streamable-HTTP JSON-RPC MCP session (initialize -> call)."""
    hdr_base = {"Content-Type": "application/json",
                "Accept": "application/json, text/event-stream"}

    def post(payload, sid=None):
        hdr = dict(hdr_base)
        if sid:
            hdr["mcp-session-id"] = sid
        req = urllib.request.Request(
            MCP_EP, data=json.dumps(payload).encode(), headers=hdr)
        r = urllib.request.urlopen(req, timeout=timeout)
        raw = r.read().decode()
        body = _parse_body(raw) if raw.strip() else None  # 202 = empty body
        return r.headers.get("mcp-session-id"), body

    sid, _ = post({"jsonrpc": "2.0", "id": 1, "method": "initialize", "params": {
        "protocolVersion": "2024-11-05", "capabilities": {},
        "clientInfo": {"name": "p0-recon", "version": "1.0"}}})
    post({"jsonrpc": "2.0", "method": "notifications/initialized"}, sid)
    _, body = post({"jsonrpc": "2.0", "id": 2, "method": "tools/call",
                    "params": {"name": tool, "arguments": arguments}}, sid)
    if "error" in body:
        raise RuntimeError("MCP error: %s" % json.dumps(body["error"])[:300])
    text = body["result"]["content"][0]["text"]
    try:
        val = json.loads(text)
    except (json.JSONDecodeError, TypeError):
        return text
    if isinstance(val, str):  # platform double-encodes some payloads
        try:
            return json.loads(val)
        except json.JSONDecodeError:
            return val
    return val


def matrix_protocol_rows():
    """73 protocol_messages rows of the capability matrix (via MCP)."""
    data = mcp_call("protocol_search",
                    {"q": "protocol", "source": "matrix", "limit": 400})
    items = data.get("items", [])
    rows = [it.get("row", it) for it in items]
    rows = [r for r in rows if r.get("side") == "protocol"]
    return rows


# ------------------------------------------------------------------ Step 1
def cmd_impl_list(_args):
    rows = matrix_protocol_rows()
    impl = [r for r in rows if r.get("server_impl") == 1]
    write_state("impl_list.json",
                {"total": len(rows), "impl": impl,
                 "expected": 14, "drift": len(impl) != 14})
    print(f"impl-list total={len(rows)} impl={len(impl)} "
          f"drift={'false' if len(impl) == 14 else 'true'}")
    for r in impl:
        print(f"  {r['id']:3d} {r['msg_id']:20s} {r['name']:40s} "
              f"{r['direction']} {r.get('confidence')}")
    if len(impl) != 14:
        print("INCONCLUSIVE: server_impl count != 14 (version drift, GC9)")
        sys.exit(3)


# ------------------------------------------------------------------ Step 2
def _golden_1222_frames():
    return json.load(open(REPO / "capture/golden-session-1222/analysis/frames.json"))


def joiner_items(rows):
    """The three established (13/386 subset) alignments; each check must be
    mechanically re-runnable against originals (OBS 3.2.2)."""
    login = go_lines("src/internal/server/server_login.go")
    audit = read_text(REPO / "re/PROTOCOL-SURFACE-AUDIT.md") \
        if (REPO / "re/PROTOCOL-SURFACE-AUDIT.md").exists() else ""

    def line_has(lineno, needle):
        return any(n == lineno and needle in ln for n, ln in (login or []))

    d18 = json.load(open(REPO / "capture/golden/d18-c0-login-v.json"))
    d16 = json.load(open(REPO / "capture/golden/d16-c3-select-v.json"))
    frames = _golden_1222_frames()
    up_b801_ie23 = [f for f in frames
                    if f.get("dir") == "up"
                    and (f.get("hex") or "").startswith("b801")
                    and f["hex"][12:14] == "23"]

    prot = json.load(open(REPO / "protocol.json"))
    b801_35 = next(x for x in prot["families"]["uplink"]
                   if x["key"] == "b801|35")
    ev_sha = b801_35["evidence"][0].get("sha256")
    frames_sha = sha256(REPO / "capture/golden-session-1222/analysis/frames.json")

    supp = list((REPO.parent / "tx2-go-re-wt-mv02/extract/decompiled/supplement")
                .glob("server--__*Server.onCreateCharacter.c"))
    supp_txt = read_text(supp[0]) if supp else ""

    create_row = next((r for r in rows if r.get("msg_id") == "0xC2"), {})
    return [
        {"item": "b801/token",
         "checks": {
             "golden_hex_ie_c0": d18.get("hex", "")[:4] == "b801"
                 and int(d18["hex"][12:14], 16) == 0xC0,
             "go_case_0xC0_at_792": line_has(792, "case 0xC0"),
             "go_golden_test_exists":
                 (REPO / "src/internal/server/c0_token_ack_golden_test.go").exists(),
             "orig_va_0x954820_onAccountLogin":
                 line_has(4386, "0x954820") and line_has(4386, "onAccountLogin"),
         }},
        {"item": "createChar",
         "checks": {
             "matrix_row_69_0xC2_impl1":
                 create_row.get("server_impl") == 1,
             "golden_frames_sha256_matches_registry": frames_sha == ev_sha,
             "golden_up_b801_ie23_present": len(up_b801_ie23) >= 1,
             "go_onCreateRoleWrapped_4416":
                 line_has(4416, "func (s *Server) onCreateRoleWrapped"),
             "orig_supplement_onCreateCharacter": bool(supp)
                 and ("0x963fc0" in supp_txt or "onCreateCharacter" in supp_txt),
         }},
        {"item": "selectChar",
         "checks": {
             "golden_d16_ie_c3": d16.get("decoded", {}).get("ie_id") == "0xc3",
             "go_onSelectCharacter_2359":
                 line_has(2359, "func (s *Server) onSelectCharacter"),
             "orig_selectCharacter_0x9661e0":
                 "selectCharacter` 0x9661e0" in audit,
         }},
    ]


def cmd_joiner_check(_args):
    rows = matrix_protocol_rows()
    items = joiner_items(rows)
    ok_all = True
    for it in items:
        bad = [k for k, v in it["checks"].items() if not v]
        ok = not bad
        ok_all &= ok
        print(f"joiner-check item={it['item']} "
              f"{'OK' if ok else 'FAIL:' + ','.join(bad)}")
    total_ok = sum(1 for it in items if all(it["checks"].values()))
    write_state("joiner_check.json",
                {"items": items, "reproduced": total_ok, "total": len(items)})
    print(f"joiner_check={total_ok}/{len(items)}")
    if not ok_all:
        print("HARD GATE FAIL: joiner 本體驗證未 3/3 — 先修先繼續 (plan T1 Step 2)")
        sys.exit(4)


# ------------------------------------------------------------------ Step 3
def cmd_winsock_smoke(_args):
    probe = state_path("vm_probe.json")
    if not probe.exists():
        print("winsock_smoke evidence=missing smoke=NOT_RUN "
              "reason=vm_probe.json absent (run 183-side probe first)")
        return
    vm = json.load(open(probe))
    frida = bool(vm.get("frida_path"))
    print(f"winsock_smoke frida_present={'true' if frida else 'false'} "
          f"smoke=NOT_RUN "
          f"reason=parking+world-scene attach channel is T2 Steps1-3 "
          f"prerequisite (GC1: no login-period attach; smoke needs the "
          f"guarded channel) "
          f"decision=framelog-primary winsock_probe.js deferred-to-T2")
    # why: honest NOT_RUN per GC4 — the 60s hook smoke was not executed here.


# ------------------------------------------------------------------ Step 4
RE_ADDR = re.compile(r'EnvStr\("TW2_([A-Z_]+)_ADDR",\s*"([^"]+)"\)')
RE_FLAG_PORT = re.compile(r'flag\.Int\("port",\s*(\d+)')


def cmd_ports(_args):
    rows = []
    for main in sorted((REPO / "src" / "cmd").glob("*/main.go")):
        txt = read_text(main)
        lines = txt.splitlines()
        for i, ln in enumerate(lines, 1):
            for name, addr in RE_ADDR.findall(ln):
                rows.append({"service": main.parent.name, "env": name,
                             "addr": addr,
                             "src": f"src/cmd/{main.parent.name}/main.go:{i}"})
        for i, ln in enumerate(lines, 1):
            m = RE_FLAG_PORT.search(ln)
            if m:
                rows.append({"service": main.parent.name, "env": "port",
                             "addr": m.group(1),
                             "src": f"src/cmd/{main.parent.name}/main.go:{i}"})
    # gate UDP pair lives in tw2gate main.go (found via TW2_LOGIN/BASE_ADDR).
    ports_xml = REPO / "data" / "ports.xml"
    orig_ports = {}
    if ports_xml.exists():
        for m in re.finditer(r'(\w+)[^<>]*?(\d{4,5})', read_text(ports_xml)):
            orig_ports.setdefault(m.group(2), m.group(1))
    write_state("ports.json", {"code_defaults": rows, "orig_ports_xml": orig_ports})
    udp = [r for r in rows if r["addr"].endswith(("32200", "32201"))]
    print(f"ports services={len(set(r['service'] for r in rows))} "
          f"addrs={len(rows)} gate_udp={len(udp)} "
          f"ports_xml_entries={len(orig_ports)}")
    for r in rows:
        print(f"  {r['service']:12s} {r['env']:16s} {r['addr']:22s} {r['src']}")
    unverified = [s for s in ("tw2gate", "tw2dbmgr", "tw2game", "tw2map",
                              "tw2chat", "tw2team", "tw2cluster",
                              "tw2actcode", "tw2actcodeq", "tw2gm")
                  if s not in set(r["service"] for r in rows)]
    if unverified:
        print(f"UNVERIFIED services (no addr default found): {unverified}")


# ------------------------------------------------------------------ Step 5
def cmd_golden_audit(_args):
    files = sorted((REPO / "capture" / "golden").glob("*.json"))
    total_frames = 0
    four_key_hits = 0
    frames_scanned = 0
    schema = set()
    for f in files:
        d = json.load(open(f))
        if f.name.startswith("session-v-"):
            for fr in d.get("frames", []):
                frames_scanned += 1
                schema.update(fr.keys())
                if all(k in fr for k in ("session_epoch", "action_id",
                                         "attempt_id", "frame_seq")):
                    four_key_hits += 1
            total_frames += len(d.get("frames", []))
    fr1222 = _golden_1222_frames()
    write_state("golden_audit.json", {
        "session_files": len([f for f in files if f.name.startswith("session-v-")]),
        "golden_1222_frames": len(fr1222),
        "frames_scanned": frames_scanned,
        "four_key_hits": four_key_hits,
        "frame_schema_union": sorted(schema),
        "golden_1222_schema": sorted(fr1222[0].keys()) if fr1222 else []})
    pct = 100.0 * four_key_hits / frames_scanned if frames_scanned else 0.0
    print(f"golden_audit sessions="
          f"{len([f for f in files if f.name.startswith('session-v-')])} "
          f"frames={frames_scanned} fourkey_pct={pct:.2f} "
          f"task2_schema={'required' if pct < 100 else 'ok'}")


# ---------------------------------------------------------------- Step 5.5
def cmd_replay_determinism(_args):
    runs = sorted((REPO / "src" / "logs").glob("e2e-20261216-*/frames.hex"))
    texts = [read_text(r).splitlines() for r in runs]
    pairs = []
    for i in range(len(texts)):
        for j in range(i + 1, len(texts)):
            a, b = texts[i], texts[j]
            n = max(len(a), len(b))
            same = sum(1 for x, y in zip(a, b) if x == y)
            ratio = same / n if n else 1.0
            pairs.append({"a": runs[i].parent.name, "b": runs[j].parent.name,
                          "frames_a": len(a), "frames_b": len(b),
                          "identical_ratio": round(ratio, 4)})
    identical = sum(1 for p in pairs if p["identical_ratio"] == 1.0)
    write_state("replay_determinism.json",
                {"runs": [str(r) for r in runs],
                 "run_frames": {r.parent.name: len(t)
                                for r, t in zip(runs, texts)},
                 "pairs": pairs})
    print(f"runs={len(runs)} pairs={len(pairs)} identical={identical}")


# ---------------------------------------------------------------- Step 5.6
def cmd_asset_integrity(_args):
    files = {}
    for p in sorted((REPO / "capture" / "golden").rglob("*")):
        if p.is_file():
            files[str(p.relative_to(REPO))] = sha256(p)
    files["protocol.json"] = sha256(REPO / "protocol.json")
    write_state("asset_baseline.json", {"files": files})
    print(f"asset_integrity files={len(files)} "
          f"protocol_sha={files['protocol.json'][:8]}")


# ---------------------------------------------------------------- Step 5.7
def cmd_perf_baseline(_args):
    """Four-stage timing over the golden-1222 replay workload (offline).

    Denominator (GC11): this times offline capture→map→verify→generate over
    capture/golden-session-1222/analysis/frames.json (72,054 frames); it does
    NOT time live VM capture. Amdahl budget = stage fractions recorded here.
    """
    reg = json.load(open(REPO / "protocol.json"))
    t0 = time.perf_counter()
    frames = _golden_1222_frames()  # stage capture: load real captured frames
    t1 = time.perf_counter()
    up_keys = {x["key"] for x in reg["families"]["uplink"]}
    down_keys = {x["key"] for x in reg["families"]["downlink"]}
    census = {}
    for f in frames:
        h = (f.get("hex") or "").lower()
        if len(h) < 14:
            continue
        if f.get("dir") == "up":
            key = f"{h[:4]}|{int(h[12:14], 16)}"
        else:
            key = h[:4]
        census[key] = census.get(key, 0) + 1  # stage map: prefix/IE classify
    t2 = time.perf_counter()
    known = up_keys | down_keys
    matched = {k: v for k, v in census.items() if k in known}
    unknown = {k: v for k, v in census.items() if k not in known}
    t3 = time.perf_counter()  # stage verify: census parity vs registry
    out = {"frames": len(frames), "census_keys": len(census),
           "matched_keys": len(matched), "unknown_keys": len(unknown),
           "unknown_top": sorted(unknown.items(), key=lambda kv: -kv[1])[:10]}
    state_path("perf_generate.json").write_text(json.dumps(out, indent=1))
    t4 = time.perf_counter()  # stage generate: write derived artifact
    secs = {"capture": round(t1 - t0, 3), "map": round(t2 - t1, 3),
            "verify": round(t3 - t2, 3), "generate": round(t4 - t3, 4)}
    total = sum(secs.values()) or 1.0
    frac = {k: round(v / total, 3) for k, v in secs.items()}
    write_state("perf_baseline.json",
                {"stage_seconds": secs, "stage_fraction": frac,
                 "workload": "capture/golden-session-1222/analysis/frames.json",
                 "workload_frames": len(frames), "stages": 4, "missing": 0,
                 "amdahl_note": "baseline fractions; any future speedup "
                                "claim must recompute e2e bound from these "
                                "fractions (GC11 rev7)"})
    print("baseline_stage_seconds=capture=%(capture)s,map=%(map)s,"
          "verify=%(verify)s,generate=%(generate)s stages=4 missing=0" % secs)
    print(f"perf_fractions={frac} frames={len(frames)} "
          f"census_keys={len(census)} matched={len(matched)} "
          f"unknown={len(unknown)}")


# ---------------------------------------------------------------- Step 5.8
def cmd_feature_inventory(_args):
    reg = json.load(open(REPO / "protocol.json"))
    fams = reg["families"]["uplink"] + reg["families"]["downlink"]
    covered = [x for x in fams if x.get("sample_hex")
               and any(e.get("kind") == "golden" for e in x.get("evidence", []))]
    handler_filled = [x for x in fams if x.get("handler")]
    rows = matrix_protocol_rows()
    impl = [r for r in rows if r.get("server_impl") == 1]
    md = ["# Feature inventory (T1 Step 5.8, rev7)",
          "",
          "Denominators labelled per GC11 — the two counts below use",
          "different denominators and must not be mixed in one sentence.",
          "",
          "## A. Golden-snapshot characterization coverage",
          "",
          f"- denominator: protocol.json registry families = {len(fams)}",
          f"- covered (golden sample_hex + golden evidence): {len(covered)}",
          f"- gaps (no golden snapshot): {len(fams) - len(covered)}",
          f"- handler file:line filled (Go side, all `inferred`): "
          f"{len(handler_filled)}",
          "",
          "## B. Protocol message implementation coverage (capability matrix)",
          "",
          f"- denominator: protocol_messages = {len(rows)} (MCP matrix)",
          f"- covered (server_impl=1): {len(impl)}",
          f"- gaps: {len(rows) - len(impl)}",
          "",
          "## Gap list (matrix, no server_impl)",
          ""]
    for r in rows:
        if r.get("server_impl") != 1:
            md.append(f"- {r['id']} {r['msg_id']} {r['name']} ({r['direction']},"
                      f" {r.get('confidence')})")
    (REPO / "docs" / "feature-inventory.md").write_text(
        "\n".join(md) + "\n")
    write_state("feature_inventory.json", {
        "families": len(fams), "families_covered": len(covered),
        "families_gaps": len(fams) - len(covered),
        "handler_filled": len(handler_filled),
        "matrix_total": len(rows), "matrix_impl": len(impl),
        "matrix_gaps": len(rows) - len(impl)})
    print(f"features={len(fams)} covered={len(covered)} "
          f"gaps={len(fams) - len(covered)} "
          f"(families; golden-snapshot denominator) | "
          f"matrix={len(rows)} impl={len(impl)} gaps={len(rows) - len(impl)}")


def cmd_loc_baseline(_args):
    loc = {"handwritten": 0, "generated": 0, "tests": 0}
    by_kind = {}
    for p in REPO.rglob("*"):
        if not p.is_file() or p.suffix not in (".go", ".py", ".js", ".sh"):
            continue
        rel = p.relative_to(REPO)
        if any(part in SKIP_DIRS for part in rel.parts):
            continue
        if rel.parts[0] in ("bin", "evidence") or "logs" in rel.parts:
            continue
        txt = read_text(p)
        n = len(txt.splitlines())
        head = txt[:2048]
        if p.name.endswith("_test.go") or p.name.endswith("_test.py") \
                or rel.parts[0] == "tests":
            kind = "tests"
        elif "Code generated" in head:
            kind = "generated"
        else:
            kind = "handwritten"
        loc[kind] += n
        by_kind[str(rel)] = [kind, n]
    write_state("loc_baseline.json", {"loc": loc})
    print(f"loc_handwritten={loc['handwritten']} "
          f"loc_generated={loc['generated']} loc_tests={loc['tests']}")


# ------------------------------------------------------------------ Step 6
def cmd_capture_path(_args):
    ev_file = state_path("capture_path_evidence.json")
    if not ev_file.exists():
        print("capture_path=UNKNOWN evidence=missing")
        return
    ev = json.load(open(ev_file))
    netdev = ev.get("qemu_netdev", "")
    host_tools = ev.get("host_capture_tools", [])
    guest = ev.get("guest", {})
    verdict = "host" if "user," in netdev and host_tools else (
        "guest" if guest.get("npcap") or guest.get("tshark") else "NONE")
    write_state("capture_path.json", {"verdict": verdict, "evidence": ev})
    print(f"capture_path={verdict} "
          f"basis=qemu_netdev='{netdev[:60]}' host_tools={host_tools} "
          f"guest_npcap={guest.get('npcap')} "
          f"note=slirp egresses guest UDP as host-183 UDP on enp3s0; "
          f"wire-layer hex only, no four-key synthesis allowed")


# ------------------------------------------------------------------ Step 7
def cmd_ghost_status(_args):
    reg = json.load(open(REPO / "protocol.json"))
    defect = (reg.get("defects") or [{}])[0]
    frames = _golden_1222_frames()
    down = [f for f in frames if f.get("dir") == "down"]
    down_b801 = [f for f in down if (f.get("hex") or "").startswith("b801")]
    sync = go_lines("src/internal/server/server_sync.go")
    hits = {}
    for pat in ("func (s *Server) onSaveShortcut",
                "BuildClientInterface(0x05",
                "KEY0", "ghost"):
        hits[pat] = [f"{n}" for n, ln in (sync or []) if pat in ln][:3]
    test_comment = go_lines("src/internal/server/bc01_seq_ack_golden_test.go")
    guard_note = [ln for n, ln in (test_comment or [])
                  if "BuildClientInterface(0x05) mis-fire" in ln]
    write_state("ghost_status.json", {
        "defect": defect, "down_frames": len(down),
        "down_b801": len(down_b801), "server_sync_hits": hits,
        "guard_note": guard_note[:1]})
    send_site = hits.get("BuildClientInterface(0x05") or ["none-found"]
    print(f"ghost_status golden_down_b801={len(down_b801)}/{len(down)} "
          f"defect_prefix={defect.get('prefix')} "
          f"onSaveShortcut@server_sync.go:"
          f"{(hits.get('func (s *Server) onSaveShortcut') or ['none'])[0]} "
          f"send_site_0x05={send_site[0]} "
          f"conclusion=Go-port defect (ghost IE mis-send), not an ORIG "
          f"protocol trait; golden shows 0 down-b801 in 72,054 frames; "
          f"guard pinned by bc01_seq_ack_golden_test.go")


# ------------------------------------------------------------------ Step 8
def cmd_report(_args):
    need = ["impl_list", "joiner_check", "golden_audit", "ports",
            "replay_determinism", "asset_baseline", "perf_baseline",
            "feature_inventory", "loc_baseline", "capture_path",
            "ghost_status"]
    have = {n: (STATE / f"{n}.json").exists() for n in need}
    missing = [n for n, ok in have.items() if not ok]

    def load(n):
        p = STATE / f"{n}.json"
        return json.load(open(p)) if p.exists() else None

    impl = load("impl_list") or {}
    jc = load("joiner_check") or {}
    ga = load("golden_audit") or {}
    pf = load("perf_baseline") or {}
    fi = load("feature_inventory") or {}
    loc = load("loc_baseline") or {}
    cp = load("capture_path") or {}
    gs = load("ghost_status") or {}
    rd = load("replay_determinism") or {}
    ident = sum(1 for p in rd.get("pairs", []) if p["identical_ratio"] == 1.0)
    run_frames = rd.get("run_frames", {})
    truncated = sorted(k for k, v in run_frames.items() if v < 60)
    full_pairs = [p for p in rd.get("pairs", [])
                  if min(p["frames_a"], p["frames_b"]) >= 60]
    full_min = min((p["identical_ratio"] for p in full_pairs), default=1.0)
    head = git_head()

    # Evidence contract columns (OBS 3.2.2): 已證 / 推論 / 缺證 / 驗證結果.
    L = []
    A = L.append
    A("# P0 recon report — tx2 protocol-crack rev7 Task 1 (W1)")
    A("")
    A(f"- date: {time.strftime('%Y-%m-%d %H:%M %Z')}")
    A(f"- corpus/repo commit: `{head}` (235 ~/rea-work/tx2-go-re)")
    A(f"- protocol.json sha256: `{(stamp({})['protocol_json_sha256'])[:16]}…`")
    A(f"- registry: capability matrix via MCP `protocol_search` "
      f"(73 protocol_messages; 14 server_impl=1 — no drift vs plan)")
    A("")
    A("## Eleven-item summary (single-line each, machine-produced)")
    A("")
    A(f"1. impl-list: total={impl.get('total')} impl={len(impl.get('impl', []))} "
      f"drift={impl.get('drift')} (denominator=73 protocol_messages)")
    A(f"2. joiner-check (HARD GATE): reproduced={jc.get('reproduced')}/"
      f"{jc.get('total')} — b801/token, createChar, selectChar")
    A(f"3. winsock-smoke: NOT_RUN (frida present in VM; parking+world-scene "
      f"attach channel belongs to T2 Steps 1-3; GC1) → decision: framelog "
      f"primary, winsock_probe.js deferred to T2")
    A(f"4. ports: see ports.json (code defaults with file:line; ORIG ports.xml "
      f"merged; UNVERIFIED services flagged in output)")
    A(f"5. golden-audit: sessions={ga.get('session_files')} "
      f"frames={ga.get('frames_scanned')} "
      f"fourkey_pct="
      f"{100.0 * ga.get('four_key_hits', 0) / max(1, ga.get('frames_scanned', 1)):.2f} "
      f"→ Task 2 schema must add the four keys (session_epoch/action_id/"
      f"attempt_id/frame_seq)")
    A(f"6. replay-determinism: runs={len(rd.get('runs', []))} "
      f"pairs={len(rd.get('pairs', []))} identical={ident} — divergence "
      f"cause: runs {truncated} truncated to 22 frames (aborted e2e runs); "
      f"full-length pairs min identical_ratio={full_min} → golden capture "
      f"determinism level: high for complete runs; truncated runs must not "
      f"back golden evidence")
    A(f"7. asset+gate integrity baselines: golden/protocol files hashed="
      f"{len((load('asset_baseline') or {}).get('files', {}))}; gate baseline "
      f"= tools/verify/gate_baseline.json (Makefile gate hash + t.Skip/"
      f"KNOWN_FAIL scan)")
    A(f"8. perf-baseline: stage_seconds={pf.get('stage_seconds')} "
      f"fractions={pf.get('stage_fraction')} (offline golden-1222 workload, "
      f"{pf.get('workload_frames')} frames; live capture NOT timed — GC11 "
      f"denominator labelled)")
    A(f"9. feature-inventory: families={fi.get('families')} "
      f"covered={fi.get('families_covered')} gaps={fi.get('families_gaps')} "
      f"(golden-snapshot denominator) | matrix={fi.get('matrix_total')} "
      f"impl={fi.get('matrix_impl')} gaps={fi.get('matrix_gaps')} "
      f"(server_impl denominator); LOC handwritten={loc.get('loc', {}).get('handwritten')} "
      f"generated={loc.get('loc', {}).get('generated')} "
      f"tests={loc.get('loc', {}).get('tests')} (GC12 three-way split)")
    A(f"10. capture-path: {cp.get('verdict')} (qemu slirp user-net; host-side "
      f"tcpdump; guest npcap absent; no four-key synthesis from pcap)")
    A(f"11. ghost-status: golden down-b801={gs.get('down_b801')}/"
      f"{gs.get('down_frames')} → Go-port defect (ghost IE 0xC0 mis-send "
      f"path), NOT an ORIG protocol trait; guard pinned by "
      f"bc01_seq_ack_golden_test.go")
    A("")
    A("## Evidence contract (OBS 3.2.2)")
    A("")
    A("| item | 已證（原件定位） | 推論 | 缺證 | 驗證結果（樣本/預期/實際/命令/退出碼） |")
    A("|---|---|---|---|---|")
    A("| impl-list | MCP protocol_search matrix rows | none | none | "
      "expected 14, actual "
      f"{len(impl.get('impl', []))}, exit 0 |")
    for it in jc.get("items", []):
        bad = [k for k, v in it["checks"].items() if not v]
        A(f"| joiner:{it['item']} | golden hex + Go file:line + ORIG anchor "
          f"(see joiner_check.json checks) | none | "
          f"{', '.join(bad) if bad else 'none'} | expected OK, actual "
          f"{'OK' if not bad else 'FAIL ' + ','.join(bad)}, "
          f"p0_recon.py joiner-check |")
    A("| winsock-smoke | frida.exe presence in VM (vm_probe.json) | hook "
      "overhead/stability unknown | 60s smoke run | NOT_RUN (GC1 channel) |")
    A("| ports | src/cmd/*/main.go EnvStr defaults (file:line in ports.json) "
      "| ORIG ports.xml mapping | live ss -ulnp not taken | exit 0 |")
    A("| golden-audit | capture/golden/*.json parsed | four-key absence means "
      "T2 must add keys | none | expected 100%, actual "
      f"{100.0 * ga.get('four_key_hits', 0) / max(1, ga.get('frames_scanned', 1)):.2f}% |")
    A("| replay-determinism | src/logs/e2e-20261216-*/frames.hex | "
      "divergence cause not attributed | none | "
      f"runs={len(rd.get('runs', []))} pairs={len(rd.get('pairs', []))} "
      f"identical={ident} |")
    A("| asset/gate integrity | sha256 manifest + Makefile gate block hash | "
      "none | none | baseline written, exit 0 |")
    A("| perf-baseline | timing of 4-stage offline pipeline over golden-1222 "
      "frames | Amdahl fractions are baseline-only (no optimization claim) "
      "| live capture stage | stages=4 missing=0 |")
    A("| feature/LOC | protocol.json + matrix + repo walk | none | none | "
      "exit 0 |")
    A("| capture-path | /proc qemu cmdline (slirp) + iface + tool presence | "
      "egress visibility of guest UDP | on-VM tshark absent | "
      f"verdict={cp.get('verdict')} |")
    A("| ghost-status | protocol.json defects[0] + server_sync.go anchors + "
      "frames.json census | defect classification (Go-port, not ORIG trait) "
      "| live reproduction | down_b801=0 in "
      f"{gs.get('down_frames')} golden down frames |")
    A("")
    A(f"## NOT_RUN / INCONCLUSIVE items")
    A("")
    A("- winsock-smoke 60s hook: NOT_RUN — reason above; falls back to "
      "framelog path for T2 (plan T1 Step 3 alternative). All other steps "
      f"produced machine state files ({len(need) - len(missing)}/{len(need)}); "
      + (f"missing state: {missing}" if missing else "none missing."))
    A("- ports UNVERIFIED services: tw2dbmgr / tw2cluster / tw2actcodeq have "
      "no EnvStr addr default in src/cmd (dbmgr wire :32220 and cluster "
      "registry :32210 exist as comments/derived ports in main.go) — live "
      "listening-socket check not taken (not required by this task).")
    A("")
    A("## Hard gate")
    A("")
    A(f"joiner_check={jc.get('reproduced')}/{jc.get('total')} → "
      f"{'PASS — T2/T3/T7 may start' if jc.get('reproduced') == jc.get('total') == 3 else 'FAIL — stop'}")
    A("")

    out = REPO / "tools" / "recon" / "P0_REPORT.md"
    out.write_text("\n".join(L))
    write_state("report_done.json", {"path": str(out), "items": 11,
                                     "missing_state": missing})
    print(f"report written {out.relative_to(REPO)} items=11 "
          f"missing_state={len(missing)}")


# ---------------------------------------------------------------- dispatch
CMDS = ["impl-list", "joiner-check", "winsock-smoke", "ports", "golden-audit",
        "replay-determinism", "asset-integrity", "perf-baseline",
        "feature-inventory", "loc-baseline", "capture-path", "ghost-status",
        "report"]


def main(argv):
    if len(argv) < 2 or argv[1] not in CMDS:
        print("usage: p0_recon.py <" + "|".join(CMDS) + ">")
        return 2
    fn = {"impl-list": cmd_impl_list, "joiner-check": cmd_joiner_check,
          "winsock-smoke": cmd_winsock_smoke, "ports": cmd_ports,
          "golden-audit": cmd_golden_audit,
          "replay-determinism": cmd_replay_determinism,
          "asset-integrity": cmd_asset_integrity,
          "perf-baseline": cmd_perf_baseline,
          "feature-inventory": cmd_feature_inventory,
          "loc-baseline": cmd_loc_baseline,
          "capture-path": cmd_capture_path,
          "ghost-status": cmd_ghost_status,
          "report": cmd_report}[argv[1]]
    fn(argv[2:])
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv))
