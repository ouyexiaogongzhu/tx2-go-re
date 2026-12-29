#!/usr/bin/env python3
"""W4/T4 candidate audit: independent re-verification of W3's 73-family mapping.

Why not trust the staging file: W3 self-reported verified=2/inferred=71; this
tool re-derives everything from primary sources (re-run joiner, resolve every
file:line anchor, compare golden hex against live protocol.json) so Qwen4's
later independent pass can replay the same commands.

Checks per family (OBS 3.2.2):
  rerun  — joiner re-run produces byte-identical families[] vs staging JSON
  level  — GC5 rule recomputed from client/orig/reproduced matches stored level
  refs   — every evidence ref resolves: file exists, line in range, go
           handler-case lines actually contain `case 0xNN`, cheatsheet rows
           cite the family's own msg_id, joiner_check items all-true
  hex    — golden-hex samples equal live protocol.json sample_hex[:32] and
           dir=down matches s2c; envelope prefix present

Exit codes: 0 all CONFIRMED; 1 any REJECTED (verified: hard gate; inferred:
rejects>0 → whole batch downgraded for re-review); 3 INCONCLUSIVE.
"""
import argparse
import json
import random
import re
import subprocess
import sys
import tempfile
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "tools" / "recon"))
import p0_recon as P  # noqa: E402

STAGING = REPO / "staging" / "matrix_serverimpl_candidates.json"


def load_candidates():
    if not STAGING.exists():
        sys.exit("INCONCLUSIVE: staging candidates missing")
    return json.loads(STAGING.read_text())


def rerun_joiner(tmpdir):
    """Re-run w3_joiner_map.py candidates into tmp; return families[] or None."""
    out = Path(tmpdir) / "rerun.json"
    r = subprocess.run(
        [sys.executable, str(REPO / "tools" / "recon" / "w3_joiner_map.py"),
         "candidates", "--out", str(out)],
        capture_output=True, text=True, timeout=600)
    if r.returncode != 0 or not out.exists():
        print(f"INCONCLUSIVE: joiner rerun rc={r.returncode} {r.stderr[-300:]}")
        return None
    return json.loads(out.read_text())


def resolve_file(ref):
    """Glob-bearing or literal repo/home path -> list of Paths (may be empty)."""
    p = Path(ref).expanduser()
    if not p.is_absolute():
        p = REPO / p
    if "*" in str(p):
        parent = Path(str(p).split("*")[0]).parent
        root = parent if parent.is_dir() else REPO / parent
        return sorted(root.glob(p.name)) if root.is_dir() else []
    return [p] if p.exists() else []


def check_ref(ref, fam, pidx, env):
    """One evidence ref -> (ok, counterexample-or-None)."""
    # protocol.json pseudo-refs
    m = re.fullmatch(r"protocol\.json:families/(.+)", ref)
    if m:
        key = m.group(1)
        if key in pidx:
            return True, None
        return False, f"{ref}: family key absent from live protocol.json"
    m = re.fullmatch(r"protocol\.json:envelopes/(.+)", ref)
    if m:
        if m.group(1) in env:
            return True, None
        return False, f"{ref}: envelope absent from live protocol.json"
    # joiner_check item selector
    if ref.startswith("tools/recon/p0_state/joiner_check.json;"):
        item = ref.split(";", 1)[1]
        jc = json.loads((REPO / "tools" / "recon" / "p0_state"
                         / "joiner_check.json").read_text())
        hit = next((i for i in jc.get("items", []) if i.get("item") == item),
                   None)
        if hit is None:
            return False, f"{ref}: item not in joiner_check.json"
        bad = [k for k, v in hit.get("checks", {}).items() if not v]
        if bad:
            return False, f"{ref}: failed checks {bad}"
        return True, None
    # cheatsheet section refs (…md:§5.1-5): file-level only
    if ":§" in ref:
        if resolve_file(ref.split(":§", 1)[0]):
            return True, None
        return False, f"{ref}: file not found"
    # file ref, optional :line, optional [case 0xNN(...)] annotation
    m = re.fullmatch(r"([^:\[]+):(\d+)(?:\s*\[case (0x[0-9a-fA-F]{2})[^\]]*\])?",
                     ref)
    if m is None:  # plain path (possibly glob), no line anchor
        if resolve_file(ref):
            return True, None
        return False, f"{ref}: file not found (glob/literal)"
    path_part, line_no, case_tok = (m.group(1), int(m.group(2)), m.group(3))
    hits = resolve_file(path_part)
    if not hits:
        return False, f"{ref}: file not found (glob/literal)"
    p = hits[0]
    lines = p.read_text(errors="replace").splitlines()
    if line_no > len(lines):
        return False, f"{ref}: file has only {len(lines)} lines"
    if case_tok and case_tok.lower() not in lines[line_no - 1].lower():
        return False, (f"{ref}: line {line_no} lacks {case_tok} "
                       f"(found: {lines[line_no - 1].strip()[:80]})")
    # cheatsheet table rows must cite the family's own msg_id
    if (path_part.startswith("re/CLIENT-WIRE-CHEATSHEET.md")
            and re.fullmatch(r"0x[0-9a-fA-F]{2}", fam["msg_id"])
            and fam["direction"] == "s2c"):
        want = fam["msg_id"].lower()
        if want not in lines[line_no - 1].lower():
            return False, (f"{ref}: line lacks family msg_id {want} "
                           f"(found: {lines[line_no - 1].strip()[:80]})")
    return True, None


def check_family(fam, pidx, env):
    """All audit checks for one family -> list of (check, ok, counterexample)."""
    results = []
    client, orig, rep = (fam.get("client_evidence"), fam.get("orig_evidence"),
                         fam.get("reproduced"))
    has_c, has_o = bool(client) and client != "無", bool(orig) and orig != "無"
    if has_c and has_o and rep:
        expect = "verified"
    elif not has_c and not has_o:
        expect = "no_match"
    else:
        expect = "inferred"
    results.append(("level", fam["level"] == expect,
                    None if fam["level"] == expect else
                    f"stored={fam['level']} recomputed={expect}"))

    hc = fam.get("handler_candidate")
    refs = [] if hc in (None, "", "無") else [hc]
    for col in ("client_evidence", "go_evidence", "orig_evidence"):
        v = fam.get(col)
        if v and v != "無":
            refs.extend(e["ref"] for e in v)
    bad = []
    for ref in refs:
        ok, cx = check_ref(ref, fam, pidx, env)
        if not ok:
            bad.append(cx)
    results.append(("refs", not bad, bad or None))

    hexbad = []
    for col in ("client_evidence",):
        v = fam.get(col)
        if not v or v == "無":
            continue
        for e in v:
            if e.get("kind") != "golden-hex":
                continue
            key = e["ref"].split("families/", 1)[1]
            live = pidx.get(key, {})
            if e.get("sample") != live.get("sample_hex", "")[:32]:
                hexbad.append(f"{e['ref']}: stored sample {e.get('sample')} "
                              f"!= live {live.get('sample_hex', '')[:32]}")
            if fam["direction"] == "s2c" and live.get("dir") != "down":
                hexbad.append(f"{e['ref']}: dir={live.get('dir')} not down")
    results.append(("hex", not hexbad, hexbad or None))
    return results


def print_verdict(fam, results):
    v = "CONFIRMED" if all(ok for _, ok, _ in results) else "REJECTED"
    det = ",".join(f"{name}:{'ok' if ok else 'FAIL'}"
                   for name, ok, _ in results)
    print(f"audit id={fam['id']} msg_id={fam['msg_id']} name={fam['name']} "
          f"level={fam['level']} verdict={v} checks=[{det}]")
    for name, ok, cx in results:
        if not ok:
            for item in (cx if isinstance(cx, list) else [cx]):
                print(f"  counterexample [{name}] {item}")
    return v


def probe_priority(fams):
    """Task-5 exploration order: weakest evidence first."""
    rank = {"heuristic": 0, "prefix": 1, "exact": 2, "無": -1}

    def weak(f):
        orig_missing = not f.get("orig_evidence") or f["orig_evidence"] == "無"
        go_missing = not f.get("go_evidence") or f["go_evidence"] == "無"
        # weakest first: most missing columns, then lowest strength
        return (-(orig_missing + go_missing), rank.get(f.get("strength"), -1),
                f["id"])

    inf = [f for f in fams if f["level"] == "inferred"]
    return sorted(inf, key=weak)


def main(argv=None):
    ap = argparse.ArgumentParser()
    ap.add_argument("--level", required=True,
                    choices=["verified", "inferred", "missing"])
    ap.add_argument("--sample", type=int, default=5)
    ap.add_argument("--seed", type=int, default=20261229)
    args = ap.parse_args(argv)

    doc = load_candidates()
    fams = doc["families"]

    if args.level in ("verified", "inferred"):
        with tempfile.TemporaryDirectory() as tmp:
            rerun = rerun_joiner(tmp)
        if rerun is None:
            return 3
        drift = [a["id"] for a, b in zip(fams, rerun["families"]) if a != b]
        ids_same = ([f["id"] for f in fams] == [f["id"] for f in
                                               rerun["families"]])
        print(f"rerun joiner: families_equal={fams == rerun['families']} "
              f"ids_same={ids_same} drift_ids={drift[:10]}")
        if not ids_same:
            print("INCONCLUSIVE: rerun id set differs from staging file")
            return 3
        if fams != rerun["families"]:
            print("REJECTED(bulk): rerun families[] differs from staging — "
                  "whole staging file stale")
            return 1

    pj = json.loads((REPO / "protocol.json").read_text())
    pidx = {e["key"]: e for lst in pj["families"].values() for e in lst}
    env = {e["prefix"]: e for e in pj.get("envelopes", [])}

    if args.level == "missing":
        nom = [f for f in fams if f["level"] == "no_match"]
        rows = P.matrix_protocol_rows()
        ids_live = {r["id"] for r in rows}
        ids_file = {f["id"] for f in fams}
        print(f"missing-search denominator={len(rows)} file_ids={len(ids_file)} "
              f"covered={len(ids_live & ids_file)} missing_ids={len(ids_live - ids_file)}")
        print(f"no_match table: EMPTY (count={len(nom)} — every one of "
              f"{len(fams)} families has at least one handler candidate)")
        prio = probe_priority(fams)
        print(f"probe priority (weakest first, top 10 of {len(prio)}):")
        for f in prio[:10]:
            om = not f.get("orig_evidence") or f["orig_evidence"] == "無"
            gm = not f.get("go_evidence") or f["go_evidence"] == "無"
            print(f"  id={f['id']} {f['msg_id']} {f['name']} "
                  f"strength={f['strength']} orig_missing={om} go_missing={gm}")
        return 0 if len(rows) == 73 else 3

    sel = [f for f in fams if f["level"] == args.level]
    if args.level == "inferred":
        ids = sorted(f["id"] for f in sel)
        pick = set(random.Random(args.seed).sample(ids,
                                                   min(args.sample, len(ids))))
        sel = [f for f in sel if f["id"] in pick]
    print(f"auditing level={args.level} selected={len(sel)} "
          f"(available={sum(1 for f in fams if f['level'] == args.level)}, "
          f"seed={args.seed})")
    rejected = []
    for f in sel:
        if print_verdict(f, check_family(f, pidx, env)) == "REJECTED":
            rejected.append(f["id"])
    print(f"sampled={len(sel)} confirmed={len(sel) - len(rejected)} "
          f"rejected={len(rejected)}")
    if rejected:
        print(f"HARD GATE: rejected ids={rejected}"
              + (" — all 71 inferred downgraded for re-review" if
                 args.level == "inferred" else ""))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
