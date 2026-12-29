#!/usr/bin/env python3
"""W6/T6-prep semantic verifier — three-source consistency gate (offline only).

Per staging candidate family (staging/matrix_serverimpl_candidates.json, 73
families), three evidence ends must all be present AND consistent before any
upgrade to verified (Global Constraint 5):
  (a) probe   — W5 probe records (record schema per
                /home/vincent/rea-work/tx2-go-re-wt-w6/tools/probe/orig_prober.py
                cmd_probe: run_id/case_id/family/channel/port/request_hex/keys/
                hold/status/response_hex); response must decode under the
                family layout (prefix + LE fields)
  (b) traffic — real same-class frames: protocol.json sample_hex,
                capture/golden/*.json, golden-session frames.json
  (c) ORIG    — ORIG handler logic refs only (kind=orig-*): decompiled corpus
                (extract/decompiled/*.c, mirror of ~/code/tx2djserver) or
                tx2-go-re source; ref must resolve on disk (file:line kept)

Any missing end -> verdict stays inferred, never upgraded (GC5).
Staged verified (dual-source + joiner reproduced: ids 66, 69) is carried.
verify-all is HOLD-honest: empty probe_records => NOT_RUN candidates=0;
probe records are never fabricated (window owned by Manager post-W2-capture).

Subcommands:
  verify      three-source check over all staging candidates
  classify    frame classifier incl. b801-ghost-14B guards over golden frames
  verify-all  M3 pre-flight; honest NOT_RUN while probe_records is empty

Exit codes: 0 ok; 2 usage; 3 INCONCLUSIVE (staging/frames missing).
"""
import argparse
import json
import os
import re
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(REPO / "tools" / "probe"))
import orig_prober as OP  # noqa: E402  (stdlib only; wire layouts + decode)

STAGING = REPO / "staging" / "matrix_serverimpl_candidates.json"
REPORT_DIR = REPO / "reports" / "w6-prep-20261229"
GOLDEN_DIR = REPO / "capture" / "golden"
FRAMES_CANDIDATES = [
    REPO / "capture" / "golden-session-1222" / "analysis" / "frames.json",
    Path.home() / "rea-work" / "tx2-go-re" / "capture" / "golden-session-1222" / "analysis" / "frames.json",
]
DEFAULT_PROBE_DIRS = [
    REPO / "tools" / "probe" / "probe_records",
    REPO / "reports" / "w5-20261229" / "probe_results",
]

DIR_MAP = {"s2c": "down", "c2s": "up"}


# ---------------------------------------------------------------- staging / inputs

def load_candidates():
    if not STAGING.exists():
        sys.exit("INCONCLUSIVE: staging candidates missing")
    return json.loads(STAGING.read_text())


def load_frames():
    for p in FRAMES_CANDIDATES:
        if p.exists():
            return json.loads(p.read_text()), p
    return None, None


def load_probe_records(dirs):
    out = []
    for d in dirs:
        d = Path(d)
        if not d.is_dir():
            continue
        for p in sorted(d.glob("*.json")):
            try:
                out.append(json.loads(p.read_text()))
            except Exception as e:
                print("warn: unreadable probe record %s: %s" % (p, e))
    return out


def prober_fam_for(staging_fam):
    """Map a staging family to the W5 prober wire family (by msg_id/wire)."""
    mid = staging_fam["msg_id"]
    wire = mid.split("|")[0].split("#")[0]
    alias = {"0xB8": "b801"}
    wire = alias.get(wire, wire)
    for f in OP.FAMILIES:
        if f["wire"] == wire:
            return f
    return None


# ---------------------------------------------------------------- frame classifier (b801-ghost-14B guards)

def classify_frame(hx, direction):
    """Classify one frame hex. Returns (label, detail).

    Guards (W1 recon / Task 1 Step 7 ghost-status):
      - down b801 is never a protocol frame (golden-1222 down b801 = 0 in
        72054 frames); any down b801 => ghost counterexample, never mapped
        to a family.
      - up b801 with key u32 == 00000000 => KEY0 GATE reject (fabricated
        envelope, never reaches the wire post-fix).
      - up b801 with movement head (inner head 02/03/05, or bd 00 10) is an
        opaque movement bundle routed ack-only BEFORE any IE split — this is
        the discriminator that stops a 31B position frame `02 00` head from
        being mis-split as IE 0xC0 into a 14B ghost frame.
    """
    h = hx.lower()
    if h.startswith("b801"):
        if DIR_MAP.get(direction, direction) == "down":
            return "ghost-rejected", "down b801 forbidden (b801-ghost-14B counterexample)"
        if h[4:12] == "00000000":
            return "ghost-rejected", "KEY0 GATE: key=00000000 envelope rejected"
        head = h[12:14]
        if head in ("02", "03", "05") or (head == "bd" and h[14:18] == "0010"):
            return "opaque-movement", "head %s: ack-only, no IE split (anti-ghost discriminator)" % head
        return "b801-uplink", "IE-parseable uplink envelope"
    return "generic", ""


# ---------------------------------------------------------------- the three sources

def probe_source(fam, pfname, probe_records):
    """(present, records, consistent) — probe records for this family whose
    response decodes under the family layout."""
    if pfname is None:
        return False, [], False
    hits = [r for r in probe_records
            if r.get("family") == pfname and r.get("status") == "sent"
            and r.get("response_hex")]
    if not hits:
        return False, [], False
    consistent = True
    for r in hits:
        try:
            OP.decode(_prober_by_fid(pfname), bytes.fromhex(r["response_hex"]))
        except Exception:
            consistent = False
    return True, hits, consistent


def _prober_by_fid(fid):
    return next(f for f in OP.FAMILIES if f["fid"] == fid)


def traffic_source(fam, pfname, prot_by_key, frames):
    """(present, refs) — real captured frames of the same class."""
    refs = []
    if pfname is not None:
        pf = _prober_by_fid(pfname)
        samples = OP.load_samples(pf, prot_by_key)
        for hx, ref in samples:
            refs.append("sample:%s:%s" % (ref, hx[:16]))
    if not refs:
        # prefix scan over golden frames for simple 0xNN families
        m = re.fullmatch(r"0x([0-9A-Fa-f]{2})", fam["msg_id"].split("|")[0].split("#")[0])
        if m and frames is not None:
            prefix = m.group(1).lower().zfill(4)
            want = DIR_MAP.get(fam["direction"])
            n = 0
            for fr in frames:
                d = DIR_MAP.get(fr.get("dir"), fr.get("dir"))
                if (want is None or d == want) and fr.get("hex", "").lower().startswith(prefix):
                    n += 1
            if n:
                refs.append("frames:%s x%d" % (prefix, n))
    return bool(refs), refs


def orig_source(fam):
    """(present, refs) — ORIG handler refs only (kind=orig-*), must resolve."""
    ev = fam.get("orig_evidence")
    if not isinstance(ev, list) or not ev:
        return False, []
    out = []
    for e in ev:
        kind = e.get("kind", "")
        ref = e.get("ref", "")
        if not kind.startswith("orig") or not ref:
            continue
        path = ref.split(";")[0]
        m = re.fullmatch(r"(.*\.c):(\d+)", path)
        line = None
        if m:
            path, line = m.group(1), int(m.group(2))
        p = Path(path).expanduser()
        if not p.is_absolute():
            p = REPO / p
        if "*" in str(p):
            parent = Path(str(p).split("*")[0]).parent
            hits = sorted(parent.glob(p.name)) if parent.is_dir() else []
            if hits:
                out.append("%s (glob x%d, kind=%s)" % (hits[0], len(hits), kind))
            continue
        if p.exists() and (line is None or line > 0):
            out.append("%s%s (kind=%s)" % (p, (":%d" % line) if line else "", kind))
    return bool(out), out


# ---------------------------------------------------------------- verdict

def decide(staged, src, consistent, reproduced):
    """GC5 verdict. Keep this gate one line so the negative control is a
    single mechanical substitution (see reports/w6-prep-20261229/report.md)."""
    if staged == "verified":
        return "verified" if reproduced else "inferred"
    if not (src["probe"] and src["traffic"] and src["orig"] and consistent):
        return "inferred"  # GC5: any missing/inconsistent end -> stay inferred, never upgrade
    return "verified"


def verify_family(fam, ctx):
    pfname = prober_fam_for(fam)
    pfname = pfname["fid"] if pfname else None
    p_ok, p_recs, p_cons = probe_source(fam, pfname, ctx["probe_records"])
    t_ok, t_refs = traffic_source(fam, pfname, ctx["prot_by_key"], ctx["frames"])
    o_ok, o_refs = orig_source(fam)
    src = {"probe": p_ok, "traffic": t_ok, "orig": o_ok}
    consistent = p_cons if p_ok else True  # no probe data -> nothing to contradict
    verdict = decide(fam["level"], src, consistent, fam.get("reproduced"))
    missing = [k for k, v in src.items() if not v]
    return dict(id=fam["id"], msg_id=fam["msg_id"], name=fam["name"],
                staged=fam["level"], verdict=verdict,
                probe_family=pfname, sources=src,
                consistent=consistent if p_ok else None,
                missing=missing,
                probe_records=len(p_recs),
                traffic_refs=t_refs[:3], orig_refs=o_refs[:3],
                reason=("all three ends present+consistent" if verdict == "verified" and fam["level"] != "verified"
                        else "staged verified carried (joiner reproduced)" if verdict == "verified"
                        else "missing/inconsistent: %s%s" % (",".join(missing) or "-",
                                                             "; probe response undecodable" if p_ok and not p_cons else "")))


def build_ctx(probe_dirs=None):
    prot = OP.load_protocol()
    frames, frames_path = load_frames()
    return dict(prot_by_key=OP.protocol_samples(prot),
                frames=frames, frames_path=frames_path,
                probe_records=load_probe_records(probe_dirs or DEFAULT_PROBE_DIRS))


# ---------------------------------------------------------------- commands

def cmd_verify(_args):
    ctx = build_ctx(_args.probe_dir)
    fams = load_candidates()["families"]
    rows = [verify_family(f, ctx) for f in fams]
    n_ver = sum(1 for r in rows if r["verdict"] == "verified")
    upgrades = [r for r in rows if r["verdict"] == "verified" and r["staged"] == "inferred"]
    lines = []
    for r in rows:
        lines.append("id=%-3s %-12s %-38s staged=%-8s verdict=%-8s probe=%s traffic=%s orig=%s %s"
                     % (r["id"], r["msg_id"], r["name"][:38], r["staged"], r["verdict"],
                        r["sources"]["probe"], r["sources"]["traffic"], r["sources"]["orig"], r["reason"]))
    summary = ("families=%d verified=%d (staged_carried=%d upgrades=%d) inferred=%d "
               "probe_records=%d frames=%s"
               % (len(rows), n_ver, n_ver - len(upgrades), len(upgrades),
                  len(rows) - n_ver, len(ctx["probe_records"]),
                  ctx["frames_path"]))
    lines.append(summary)
    if upgrades:
        for r in upgrades:
            lines.append("UPGRADE_CANDIDATE id=%d %s (Manager review required, not auto-applied)" % (r["id"], r["name"]))
    out = "\n".join(lines) + "\n"
    REPORT_DIR.mkdir(parents=True, exist_ok=True)
    (REPORT_DIR / "step1_semantic_verify.log").write_text(out)
    print(out, end="")


def cmd_classify(_args):
    frames, frames_path = load_frames()
    if frames is None:
        sys.exit("INCONCLUSIVE: golden frames.json not found in %s" % FRAMES_CANDIDATES)
    stats = {}
    samples = {
        "ghost14b_live_defect": ("b801000000000500010000000000", "down"),
        "key0_envelope": ("b801000000000500010000000000", "up"),
        "pos31b_head02": ("b801ba853d8a0200c0c5440000803f000097c300", "up"),
        "movement_bd0010": ("b801ba853d8abd001000000000830a80024b004b", "up"),
    }
    lines = ["frames=%s source=%s" % (len(frames), frames_path)]
    for fr in frames:
        lab, _ = classify_frame(fr.get("hex", ""), fr.get("dir", ""))
        stats[lab] = stats.get(lab, 0) + 1
    lines.append("golden_stats=%s" % json.dumps(stats, sort_keys=True))
    for name, (hx, d) in samples.items():
        lab, why = classify_frame(hx, d)
        lines.append("sample_%s=%s (%s)" % (name, lab, why))
    # invariants: golden must contain zero ghost classes; defect frame must reject
    ok = stats.get("ghost-rejected", 0) == 0
    g_lab, _ = classify_frame(samples["ghost14b_live_defect"][0], "down")
    p_lab, _ = classify_frame(samples["pos31b_head02"][0], "up")
    ok = ok and g_lab == "ghost-rejected" and p_lab == "opaque-movement"
    lines.append("GUARD_CHECK=%s (golden ghost-rejected=0, live defect frame rejected, 31B pos frame opaque-not-split)"
                 % ("PASS" if ok else "FAIL"))
    out = "\n".join(lines) + "\n"
    REPORT_DIR.mkdir(parents=True, exist_ok=True)
    (REPORT_DIR / "step1_classify.log").write_text(out)
    print(out, end="")
    if not ok:
        sys.exit(1)


def verify_all_lines(n, rows=None):
    """HOLD-honest M3 pre-flight lines. Empty probe_records => NOT_RUN only."""
    if n == 0:
        return ["M3 verify-all: probe_records=0 candidates=0 verdict=NOT_RUN",
                "HOLD: live probing window owned by Manager (post-W2-capture); "
                "no probe records fabricated, no M3 claimed"]
    n_ver = sum(1 for r in (rows or []) if r["verdict"] == "verified")
    return ["M3 verify-all: probe_records=%d candidates=%d verified=%d inferred=%d"
            % (n, len(rows or []), n_ver, len(rows or []) - n_ver)]


def cmd_verify_all(_args):
    ctx = build_ctx(_args.probe_dir)
    n = len(ctx["probe_records"])
    rows = None
    if n:
        fams = load_candidates()["families"]
        rows = [verify_family(f, ctx) for f in fams]
    lines = verify_all_lines(n, rows)
    out = "\n".join(lines) + "\n"
    REPORT_DIR.mkdir(parents=True, exist_ok=True)
    (REPORT_DIR / "verify_all.log").write_text(out)
    print(out, end="")


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--probe-dir", action="append", dest="probe_dir",
                    help="extra probe record dir (repeatable)")
    sub = ap.add_subparsers(dest="cmd")
    sub.add_parser("verify")
    sub.add_parser("classify")
    sub.add_parser("verify-all")
    args = ap.parse_args(argv)
    cmds = {"verify": cmd_verify, "classify": cmd_classify, "verify-all": cmd_verify_all}
    if not args.cmd:
        ap.print_usage()
        sys.exit(2)
    cmds[args.cmd](args)


if __name__ == "__main__":
    main()
