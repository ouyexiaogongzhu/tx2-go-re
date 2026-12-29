#!/usr/bin/env python3
"""obs_diag (OBS-L3): go test -json stream -> size-capped sanitized AI-triage summary.

Input: go test -json output (file arg or stdin). Optional metadata flags pin run
identity (run_id / commit / golden sha / protocol sha). Output: text summary
(default, capped by --max-bytes) or stable JSON (--json). Stdlib only.

Statuses: PASS FAIL PENDING UNKNOWN NOT_RUN NA BLOCKED.
Encoded rules: zero samples -> NOT_RUN; failing test with no evidenced
expected/actual -> first_diff UNKNOWN (never overrides a proven FAIL);
expected-rejection counts as PASS only when the test's OUTPUT itself
evidences the rejection (deny/rejected lines) or the metadata
expected_reject list names the test; an evidenced want/got diff in the
output is a real FAIL even under a deny/reject name (F1: the name list
is never a catch-all). The first evidenced difference is a clue,
not the root cause. Secrets, /home paths and long hex runs are redacted.
"""
import argparse
import json
import re
import sys

SCHEMA = "obs-l3-diag/1"
TOOL = "obs_diag/1.0"
MAXLINE = 240
MAXVAL = 120

SECRET_RE = re.compile(
    r'(?i)\b(password|passwd|pwd|secret|token|api[_-]?key|access[_-]?key|'
    r'session[_-]?key|skey|auth(?:orization)?|key)\b\s*[:=]\s*"?\s*([^\s",;}]+)')
# golden diffs legitimately carry small hex literals (0x1234); only mask those.
SMALL_HEX_RE = re.compile(r'^0[xX][0-9a-fA-F]{1,8}$')
HEX_RE = re.compile(r'\b[0-9a-fA-F]{32,}\b')
HOME_RE = re.compile(r'/home/[^/\s:,"\']+')
EXPECT_RE = re.compile(r'(?i)\b(expected|want|expect)\b')
ACTUAL_RE = re.compile(r'(?i)\b(actual|got|but got)\b')
NOTEQ_RE = re.compile(r'(?i)not equal|mismatch|期望|實際')
# Go's `x = %v, want %v` form: actual on the left of '=', expected after 'want'
EQWANT_RE = re.compile(r'(?i)(.+?)\s*=\s*([^\s,]+?)\s*,?\s+want\s+(\S+)$')
WANTGOT_RE = re.compile(
    r'(?i)\b(?:want|expected)\b\s*[:=]?\s*(.+?)\s*[;,.]?\s+\b(?:got|actual|but got|have)\b\s*[:=]?\s*(.+)$')
EXPECTED_VAL_RE = re.compile(r'(?i)\b(?:expected|want)\b\s*[:=]\s*(.+)$')
ACTUAL_VAL_RE = re.compile(r'(?i)\b(?:actual|got)\b\s*[:=]?\s*(\S.*)$')
SRC_REF_RE = re.compile(r'([A-Za-z0-9_./-]+\.go:\d+)')
RULE_RE = re.compile(
    r'(?i)\brule\b|violat|invariant|\bgate\b|forbidden|disallow|must not|不得|違反|規則')
REJECT_RE = re.compile(r'(?i)deny|reject|expectfail|expect_fail')
# F1: rejection must be evidenced by the test's OUTPUT, not just its name;
# an evidenced want/got diff in the output always beats the name.
REJECT_EVIDENCE_RE = re.compile(r'(?i)\b(denied?|reject(?:ed|ing)?|expect_?fail)\b')


def sanitize(line):
    line = line.rstrip()
    line = SECRET_RE.sub(
        lambda m: m.group(1) + "=<redacted>"
        if not SMALL_HEX_RE.match(m.group(2)) else m.group(0), line)
    line = HOME_RE.sub("<HOME>", line)
    line = HEX_RE.sub("<HEX>", line)
    if len(line) > MAXLINE:
        line = line[:MAXLINE] + "..."
    return line


def _clean(v):
    v = v.strip().strip('"').rstrip(";,. ")
    return v[:MAXVAL]


def extract_evidence(out_lines):
    """First evidenced diff from a failing test's output. None found -> UNKNOWN."""
    san = [sanitize(l) for l in out_lines]
    win_i = None
    for i, l in enumerate(san):
        if NOTEQ_RE.search(l) or (EXPECT_RE.search(l) and (
                ACTUAL_RE.search(l) or any(ACTUAL_RE.search(x) for x in san[i + 1:i + 3]))) \
                or EQWANT_RE.search(l):
            win_i = i
            break
    if win_i is None:
        return {"status": "UNKNOWN", "expected": None, "actual": None,
                "line": None, "window": san[:2]}
    w = san[win_i:win_i + 8]
    exp = act = None
    for l in w:
        if exp is None or act is None:
            m = EQWANT_RE.search(l)
            if m:
                act, exp = _clean(m.group(2)), _clean(m.group(3))
                break
            m = WANTGOT_RE.search(l)
            if m:
                exp, act = _clean(m.group(1)), _clean(m.group(2))
                break
            if exp is None:
                m = EXPECTED_VAL_RE.search(l)
                if m:
                    exp = _clean(m.group(1))
            if act is None:
                m = ACTUAL_VAL_RE.search(l)
                if m:
                    act = _clean(m.group(1))
    status = "OK" if (exp or act) else "UNKNOWN"
    return {"status": status, "expected": exp, "actual": act,
            "line": w[0], "window": w[:6]}


def parse_stream(lines):
    tests, pkgs = {}, {}
    non_json = 0

    def pkg(p):
        return pkgs.setdefault(p, {"pkg": p, "out": [], "status": None,
                                   "elapsed": None, "build_failed": False})

    for ln in lines:
        ln = ln.strip()
        if not ln:
            continue
        try:
            ev = json.loads(ln)
        except ValueError:
            non_json += 1
            continue
        if not isinstance(ev, dict):
            non_json += 1
            continue
        p = ev.get("Package") or ev.get("ImportPath") or ""
        out = ev.get("Output")
        act = ev.get("Action", "")
        test = ev.get("Test")
        if act.startswith("build-") or ev.get("FailedBuild"):
            b = pkg(p)
            b["build_failed"] = True
            if out:
                b["out"].append(out.rstrip("\n"))
            continue
        if test:
            t = tests.setdefault((p, test), {"pkg": p, "test": test, "out": [],
                                             "status": None, "elapsed": None})
            if act == "output" and out is not None:
                t["out"].append(out.rstrip("\n"))
            elif act in ("pass", "fail", "skip"):
                t["status"] = act
                t["elapsed"] = ev.get("Elapsed")
        elif act in ("pass", "fail", "skip"):
            b = pkg(p)
            b["status"] = act
            b["elapsed"] = ev.get("Elapsed")
        elif act == "output" and out is not None:
            pkg(p)["out"].append(out.rstrip("\n"))
        elif act == "start":
            pkg(p)
    for (p, _t) in tests:
        pkg(p)
    return tests, pkgs, non_json


def analyze(lines, meta):
    tests, pkgs, non_json = parse_stream(lines)
    known_fail = set(meta.get("known_fail", []))
    expect_reject = set(meta.get("expected_reject", []))

    failures, rejects, missing_ev, pending, known_reg = [], [], [], [], []
    counts = {"packages": len(pkgs), "tests": 0, "subtests": 0, "pass": 0,
              "fail": 0, "skip": 0, "pending": 0, "expect_reject": 0,
              "unknown_diff": 0}

    for (p, name), t in sorted(tests.items()):
        counts["tests"] += 1
        if "/" in name:
            counts["subtests"] += 1
        st = t["status"]
        ev = None
        if st == "fail":
            ev = extract_evidence(t["out"])
            if ev["status"] == "UNKNOWN":
                counts["unknown_diff"] += 1
            item = {"pkg": p, "test": name, "elapsed": t["elapsed"],
                    "first_diff": ev, "src_refs": [], "rule": None,
                    "evidence": ev["window"], "tags": []}
            # refs from sanitized lines so <HOME> masking also covers src list
            item["src_refs"] = sorted({m for l in t["out"]
                                       for m in SRC_REF_RE.findall(sanitize(l))})[:5]
            rules = [sanitize(l) for l in t["out"] if RULE_RE.search(l)]
            item["rule"] = rules[0] if rules else None
            named_reject = bool(REJECT_RE.search(name)) or name in expect_reject
            out_rejects = any(REJECT_EVIDENCE_RE.search(l) for l in t["out"])
            # F1: an evidenced want/got diff beats the reject name — never
            # mask a proven mismatch; the name counts as an expected
            # rejection only with rejection evidence in the output or an
            # explicit metadata expected_reject entry; otherwise uncertain.
            if named_reject and ev["status"] == "OK":
                item["tags"].append("expect-reject override: evidenced diff")
            elif named_reject and (out_rejects or name in expect_reject):
                counts["expect_reject"] += 1
                counts["pass"] += 1
                item["tags"].append("expect-reject -> PASS")
                rejects.append(item)
                continue
            elif named_reject:
                item["tags"].append(
                    "expect-reject unconfirmed: no rejection evidence in output")
            counts["fail"] += 1
            failures.append(item)
            if name in known_fail:
                item["tags"].append("known-regression (baseline red)")
                known_reg.append(name)
            if ev["status"] == "UNKNOWN":
                missing_ev.append({"pkg": p, "test": name})
        elif st == "pass":
            counts["pass"] += 1
        elif st == "skip":
            counts["skip"] += 1
        else:
            counts["pending"] += 1
            pending.append({"pkg": p, "test": name})

    pkg_rows, blocked, not_run = [], [], []
    for p in sorted(pkgs):
        b = pkgs[p]
        pt = [t for (pp, _n), t in tests.items() if pp == p]
        if b["build_failed"]:
            st = "BLOCKED"
            blocked.append({"pkg": p, "out": [sanitize(l) for l in b["out"][:3]]})
        elif b["status"] == "fail":
            st = "FAIL"  # proven at package level (test fail or process death)
        elif b["status"] == "pass":
            st = "NOT_RUN" if not pt else "PASS"
            if st == "NOT_RUN":
                not_run.append({"pkg": p})
        else:
            st = "PENDING"
        pkg_rows.append({"pkg": p, "status": st, "elapsed": b["elapsed"],
                         "tests": len(pt)})

    if counts["fail"]:
        verdict = "FAIL"
    elif blocked:
        verdict = "BLOCKED"
    elif pending:
        verdict = "PENDING"
    elif not_run and not [r for r in pkg_rows if r["status"] == "PASS"]:
        verdict = "NOT_RUN"
    elif not pkg_rows:
        verdict = "NOT_RUN"
    else:
        verdict = "PASS"

    caveats = []
    if not meta.get("commit") and not meta.get("run_id"):
        caveats.append("run identity UNKNOWN (no run_id/commit metadata)")
    elif not meta.get("commit"):
        caveats.append("no commit pin (same-version source cannot be asserted)")

    nxt = []
    if failures:
        f = failures[0]
        ref = f["src_refs"][0] if f["src_refs"] else None
        nxt.append("go test %s -run '^%s$' -count=1 -v%s" % (
            f["pkg"], f["test"], "  # start at " + ref if ref else ""))
        nxt.append("treat first diff as a clue, not the root cause")
    elif blocked:
        nxt.append("fix build first: go build ./%s" % blocked[0]["pkg"])
    elif pending:
        nxt.append("stream truncated or still running: re-capture full -json window")
    elif not_run and verdict == "NOT_RUN":
        nxt.append("zero samples matched: verify package/test pattern (NOT_RUN)")
    else:
        nxt.append("no failures: proceed to next layer / window extraction")

    return {
        "schema": SCHEMA, "tool": TOOL,
        "run": {"run_id": meta.get("run_id"), "commit": meta.get("commit"),
                "golden_sha": meta.get("golden_sha"),
                "protocol_sha": meta.get("protocol_sha")},
        "verdict": verdict, "caveats": caveats, "counts": counts,
        "packages": pkg_rows, "failures": failures[:40],
        "failures_truncated": max(0, len(failures) - 40),
        "expect_reject_passes": rejects[:10],
        "missing_evidence": missing_ev, "pending": pending,
        "blocked": blocked, "not_run": not_run,
        "known_regression": sorted(known_reg),
        "non_json_lines": non_json, "next": nxt,
        "notes": ["first diff != root cause",
                  "statuses: PASS/FAIL/PENDING/UNKNOWN/NOT_RUN/NA/BLOCKED",
                  "secrets, /home paths and 32+ hex runs redacted"],
    }


def _render_failure(f, level, out):
    tags = (" [" + "; ".join(f["tags"]) + "]") if f["tags"] else ""
    out.append("  FAIL %s %s (%ss)%s" % (f["pkg"], f["test"], f["elapsed"], tags))
    fd = f["first_diff"]
    if fd["expected"] is not None or fd["actual"] is not None:
        out.append("    first diff (not root cause): expected: %s | actual: %s"
                   % (fd["expected"], fd["actual"]))
    elif fd["line"] is not None:
        out.append("    first diff: UNKNOWN (no parsed expected/actual): %s" % fd["line"])
    else:
        out.append("    first diff: UNKNOWN (no evidenced expected/actual in output)")
    ev_n = (6, 3, 1, 0)[level]
    src_n = (5, 3, 1, 1)[level]
    if f["src_refs"][:src_n]:
        out.append("    src: " + ", ".join(f["src_refs"][:src_n]))
    if level < 3 and f["rule"]:
        out.append("    rule: " + f["rule"])
    for l in f["evidence"][:ev_n]:
        out.append("    | " + l)


def render_text(r, level):
    out = ["== obs-l3 diag (%s, %s) ==" % (r["schema"], r["tool"])]
    run = r["run"]
    out.append("run: %s | commit: %s | golden: %s | protocol: %s" % (
        run.get("run_id") or "?", run.get("commit") or "?",
        (run.get("golden_sha") or "?")[:12], (run.get("protocol_sha") or "?")[:12]))
    v = r["verdict"]
    line = "verdict: " + v
    if v == "PASS" and r["caveats"]:
        line += " (caveat: %s)" % r["caveats"][0]
    out.append(line)
    c = r["counts"]
    out.append(
        "counts: pkgs=%d tests=%d subtests=%d pass=%d fail=%d skip=%d "
        "pending=%d unknown_diff=%d blocked=%d not_run_pkgs=%d non_json=%d"
        % (c["packages"], c["tests"], c["subtests"], c["pass"], c["fail"],
           c["skip"], c["pending"], c["unknown_diff"], len(r["blocked"]),
           len(r["not_run"]), r["non_json_lines"]))
    for p in r["packages"]:
        out.append("pkg %s %s (%d tests, %ss)" % (p["status"], p["pkg"], p["tests"], p["elapsed"]))
    for f in r["failures"]:
        _render_failure(f, level, out)
    if r["failures_truncated"]:
        out.append("  [+%d more failing tests]" % r["failures_truncated"])
    if r["expect_reject_passes"]:
        out.append("expect-reject -> PASS: %s" %
                   ", ".join(f["test"] for f in r["expect_reject_passes"]))
    if r["missing_evidence"]:
        out.append("missing evidence (FAIL w/o expected/actual): %s" %
                   ", ".join("%s/%s" % (m["pkg"], m["test"]) for m in r["missing_evidence"]))
    if r["pending"]:
        out.append("pending (no terminal event): %s" %
                   ", ".join("%s/%s" % (m["pkg"], m["test"]) for m in r["pending"]))
    for b in r["blocked"]:
        out.append("blocked: %s %s" % (b["pkg"], " | ".join(b["out"])[:160]))
    for n in r["not_run"]:
        out.append("not run (zero samples): %s" % n["pkg"])
    if r["known_regression"]:
        out.append("known-regression (baseline red): %s" % ", ".join(r["known_regression"]))
    out.append("next:")
    out.extend("  %d. %s" % (i + 1, s) for i, s in enumerate(r["next"][:3]))
    out.append("note: %s" % r["notes"][0])
    return "\n".join(out) + "\n"


def cap_fit(report, max_bytes):
    """Shrink evidence detail (never verdicts/counts/names) until under cap."""
    levels = (0, 1, 2, 3)
    text = render_text(report, 0)
    if len(text.encode()) <= max_bytes:
        return text, 0, False
    for lv in levels[1:]:
        text = render_text(report, lv)
        if len(text.encode()) <= max_bytes:
            return text, lv, False
    text = (render_text(report, 3).rstrip("\n")
            + "\n[truncated: evidence reduced to fit %d bytes; verdicts/counts complete]\n"
            % max_bytes)
    return text, 3, True


def main(argv=None):
    ap = argparse.ArgumentParser(description="go test -json -> sanitized diag summary")
    ap.add_argument("input", nargs="?", default="-",
                    help="go test -json stream file (default stdin)")
    ap.add_argument("--json", action="store_true", dest="as_json",
                    help="stable JSON output instead of text")
    ap.add_argument("--max-bytes", type=int, default=5120)
    ap.add_argument("--run-id"), ap.add_argument("--commit")
    ap.add_argument("--golden-sha", dest="golden_sha")
    ap.add_argument("--protocol-sha", dest="protocol_sha")
    ap.add_argument("--known-fail", action="append", default=[],
                    dest="known_fail", metavar="TEST")
    ap.add_argument("--meta", help="JSON file: run_id/commit/golden_sha/"
                                   "protocol_sha/known_fail[]/expected_reject[]")
    args = ap.parse_args(argv)

    meta = {}
    if args.meta:
        with open(args.meta, "r", encoding="utf-8") as fh:
            meta = json.load(fh)
    for k, v in (("run_id", args.run_id), ("commit", args.commit),
                 ("golden_sha", args.golden_sha), ("protocol_sha", args.protocol_sha)):
        if v:
            meta[k] = v
    if args.known_fail:
        meta["known_fail"] = list(set(meta.get("known_fail", [])) | set(args.known_fail))

    if args.input == "-":
        lines = sys.stdin.read().splitlines()
    else:
        with open(args.input, "r", encoding="utf-8", errors="replace") as fh:
            lines = fh.read().splitlines()

    report = analyze(lines, meta)
    if args.as_json:
        out = json.dumps(report, sort_keys=True, ensure_ascii=False,
                         separators=(",", ":")) + "\n"
    else:
        out, _lv, _tr = cap_fit(report, args.max_bytes)
    sys.stdout.write(out)
    return 0


if __name__ == "__main__":
    sys.exit(main())
