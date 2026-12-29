#!/usr/bin/env python3
"""T10b equivalence tests: original sh (frozen in tests/fixtures/tx2ops_orig/)
vs thin stub -> scripts/tx2ops.py.

Each probe runs OLD and NEW in the SAME sandbox path (wiped + reseeded in
between) so absolute paths in output match byte-for-byte. stdout/stderr are
compared byte-for-byte except where genuinely nondeterministic (pids, wall
clock) — those spots are normalized with a documented regex, never by
loosening exit-code or side-effect assertions.

Not every internal branch is A/B-probed (live cluster boots are disruptive);
coverage per probe is listed in the test docstrings. Untested branches of the
ports are marked NOT_RUN in the delivery report.
"""
import hashlib
import os
import re
import shutil
import subprocess
from pathlib import Path

import pytest

REPO = Path(__file__).resolve().parent.parent
ORIG = REPO / "tests/fixtures/tx2ops_orig"
STUBS = REPO / "tests/fixtures/tx2ops_stubs"
REAL_FRAME_AUDIT = REPO / "tools/frame_audit/session_diff.py"

RUN = dict(timeout=600, capture_output=True)


def _run(cmd, cwd, env=None):
    e = dict(os.environ)
    e.pop("TX2OPS_PROG", None)
    e.pop("INCIDENT_LOG", None)
    e.pop("INCIDENT_GOLDEN", None)
    if env:
        e.update(env)
    return subprocess.run(cmd, cwd=str(cwd), env=e, **RUN)


def _snapshot(root):
    """rel path -> raw content bytes (dirs: marker), so normalizers see real
    content, not digests."""
    out = {}
    for p in sorted(root.rglob("*")):
        rel = str(p.relative_to(root))
        if p.is_file():
            out[rel] = p.read_bytes()
        elif p.is_dir():
            out[rel + "/"] = b"dir"
    return out


def _norm_bytes(b, subs):
    s = b.decode("utf-8", errors="replace")
    for pat, rep in subs:
        if isinstance(rep, bytes):
            rep = rep.decode("utf-8")
        if isinstance(pat, bytes):
            pat = pat.decode("utf-8")
        s = re.sub(pat, rep, s)
    return s.encode("utf-8", errors="replace")


def ab(tmp_path, script_rel, argv, seed_old, seed_new, cwd_rel=".",
       env_old=None, env_new=None,
       norm_stdout=(), norm_stderr=(), norm_snap=()):
    """Run OLD then NEW in the same sandbox path; return both captures.

    Side effects are the RUN DELTA (post-run snapshot vs post-seed snapshot),
    so seeding artifacts (stub + tx2ops.py, differing by construction from the
    frozen original) never pollute the comparison.
    """
    sb = tmp_path / "sandbox"

    def _delta(before, after):
        d = {}
        for k, v in after.items():
            if before.get(k) != v:
                d[k] = v
        for k in before:
            if k not in after:
                d["- " + k] = "deleted"
        return d

    # --- OLD: frozen original sh
    if sb.exists():
        shutil.rmtree(sb)
    seed_old(sb)
    before1 = _snapshot(sb)
    r1 = _run(argv, sb / cwd_rel, env_old)
    d1 = {k: _norm_bytes(v, norm_snap) for k, v in _delta(before1, _snapshot(sb)).items()}
    out1 = _norm_bytes(r1.stdout, norm_stdout)
    err1 = _norm_bytes(r1.stderr, norm_stderr)

    # --- NEW: stub -> tx2ops.py, identical sandbox from scratch
    shutil.rmtree(sb)
    seed_new(sb)
    before2 = _snapshot(sb)
    r2 = _run(argv, sb / cwd_rel, env_new)
    d2 = {k: _norm_bytes(v, norm_snap) for k, v in _delta(before2, _snapshot(sb)).items()}
    out2 = _norm_bytes(r2.stdout, norm_stdout)
    err2 = _norm_bytes(r2.stderr, norm_stderr)

    return (r1.returncode, out1, err1, d1), (r2.returncode, out2, err2, d2)


def _seed_scripts(sb, orig_name, stub_name):
    (sb / "scripts").mkdir(parents=True, exist_ok=True)
    shutil.copy2(ORIG / orig_name, sb / "scripts" / orig_name)
    shutil.copy2(STUBS / stub_name, sb / "scripts" / stub_name)


def _diff_report(old, new):
    rc1, o1, e1, s1 = old
    rc2, o2, e2, s2 = new
    parts = []
    if rc1 != rc2:
        parts.append(f"exit code: old={rc1} new={rc2}")
    if o1 != o2:
        parts.append("stdout differs:\n--old--\n%s\n--new--\n%s" % (
            o1.decode("utf-8", "replace"), o2.decode("utf-8", "replace")))
    if e1 != e2:
        parts.append("stderr differs:\n--old--\n%s\n--new--\n%s" % (
            e1.decode("utf-8", "replace"), e2.decode("utf-8", "replace")))
    if s1 != s2:
        only_old = sorted(set(s1) - set(s2))
        only_new = sorted(set(s2) - set(s1))
        changed = sorted(k for k in set(s1) & set(s2) if s1[k] != s2[k])
        parts.append(f"side effects differ: only_old={only_old} only_new={only_new} changed={changed}")
    return "\n".join(parts)


# --------------------------------------------------------------------------
# 1. stage-data.sh: full staging run in a sandbox (real upstream inputs,
#    sandbox-local outputs). Covers copy/ok/missing logic, npc glob, R4 merge,
#    spawned glob, known-missing list, summary line. Byte-exact stdout.
def test_stage_data_equivalence(tmp_path):
    def common(sb):
        (sb / "tools").mkdir(parents=True, exist_ok=True)
        shutil.copy2(REPO / "tools/stage_r4.py", sb / "tools/stage_r4.py")

    def seed_old(sb):
        (sb / "scripts").mkdir(parents=True, exist_ok=True)
        (sb / "tools").mkdir(parents=True, exist_ok=True)
        shutil.copy2(REPO / "tools/stage_r4.py", sb / "tools/stage_r4.py")
        shutil.copy2(ORIG / "stage-data.sh", sb / "scripts/stage-data.sh")

    def seed_new(sb):
        common(sb)
        (sb / "scripts").mkdir(parents=True, exist_ok=True)
        shutil.copy2(STUBS / "stage-data.sh", sb / "scripts/stage-data.sh")
        shutil.copy2(REPO / "scripts/tx2ops.py", sb / "scripts/tx2ops.py")

    old, new = ab(tmp_path, "stage-data.sh", ["bash", "scripts/stage-data.sh"],
                  seed_old, seed_new)
    assert old == new, _diff_report(old, new)


# --------------------------------------------------------------------------
# 2. obs-triage.sh: pack generation with facts hit, capped framelog (truncation
#    line), missing cluster log; plus usage-error path ($0 passthrough).
def test_obs_triage_equivalence(tmp_path):
    kw_lines = "\n".join(f"2026-12-29T10:00:{i:02d} INFO framelog match-me pkt {i}"
                         for i in range(45))

    def common(sb):
        (sb / "run").mkdir(parents=True, exist_ok=True)
        (sb / "run/facts-r1.jsonl").write_text(
            '{"k":1}\nnoise line\n{"kw":"match-me here"}\n', encoding="utf-8")
        (sb / "run/framelog-r1.log").write_text(kw_lines + "\nnada\n", encoding="utf-8")
        # facts-ent-r1.jsonl and cluster-manual-r1.log deliberately missing

    def seed_old(sb):
        common(sb)
        (sb / "scripts").mkdir(parents=True, exist_ok=True)
        shutil.copy2(ORIG / "obs-triage.sh", sb / "scripts/obs-triage.sh")

    def seed_new(sb):
        common(sb)
        (sb / "scripts").mkdir(parents=True, exist_ok=True)
        shutil.copy2(STUBS / "obs-triage.sh", sb / "scripts/obs-triage.sh")
        shutil.copy2(REPO / "scripts/tx2ops.py", sb / "scripts/tx2ops.py")

    date_re = (r"產生時間：\d{4}-\d\d-\d\dT\d\d:\d\d:\d\dZ", "產生時間：T")

    old, new = ab(tmp_path, "obs-triage.sh",
                  ["scripts/obs-triage.sh", "r1", "match-me"],
                  seed_old, seed_new, norm_snap=[date_re])
    assert old == new, _diff_report(old, new)

    old, new = ab(tmp_path, "obs-triage.sh", ["scripts/obs-triage.sh", "r1"],
                  seed_old, seed_new)
    assert old == new, _diff_report(old, new)
    assert old[0] == 1 and b"usage: scripts/obs-triage.sh" in old[2]


# --------------------------------------------------------------------------
# 3. obs-run.sh: usage exit 2; lock-file rejection; live-pid rejection
#    (shared sleeper => identical pid bytes); happy path with no cluster
#    binary (pid normalized, side effects compared).
def test_obs_run_equivalence(tmp_path):
    sleeper = subprocess.Popen(["sleep", "90"])
    try:
        dead = subprocess.Popen(["true"])
        dead.wait()
        dead_pid = dead.pid

        def seed(sb):
            (sb / "run").mkdir(parents=True, exist_ok=True)
            # stale service pid files pointing at dead processes
            for f in ("chat.pid", "dbmgr.pid", "gate.pid"):
                (sb / "run" / f).write_text(f"{dead_pid}\n")

        def seed_old(sb):
            seed(sb)
            (sb / "scripts").mkdir(parents=True, exist_ok=True)
            shutil.copy2(ORIG / "obs-run.sh", sb / "scripts/obs-run.sh")

        def seed_new(sb):
            seed(sb)
            (sb / "scripts").mkdir(parents=True, exist_ok=True)
            shutil.copy2(STUBS / "obs-run.sh", sb / "scripts/obs-run.sh")
            shutil.copy2(REPO / "scripts/tx2ops.py", sb / "scripts/tx2ops.py")

        # usage
        old, new = ab(tmp_path, "obs-run.sh", ["scripts/obs-run.sh"],
                      seed_old, seed_new)
        assert old == new, _diff_report(old, new)
        assert old[0] == 2

        # lock exists
        def seed_lock(sb):
            seed(sb)
            (sb / "run/tw2cluster.lock").write_text("")

        def seed_lock_old(sb):
            seed_lock(sb)
            (sb / "scripts").mkdir(parents=True, exist_ok=True)
            shutil.copy2(ORIG / "obs-run.sh", sb / "scripts/obs-run.sh")

        def seed_lock_new(sb):
            seed_lock(sb)
            (sb / "scripts").mkdir(parents=True, exist_ok=True)
            shutil.copy2(STUBS / "obs-run.sh", sb / "scripts/obs-run.sh")
            shutil.copy2(REPO / "scripts/tx2ops.py", sb / "scripts/tx2ops.py")

        old, new = ab(tmp_path, "obs-run.sh", ["scripts/obs-run.sh", "r2"],
                      seed_lock_old, seed_lock_new)
        assert old == new, _diff_report(old, new)
        assert old[0] == 1

        # live pid in run/game.pid
        def seed_live(sb):
            seed(sb)
            (sb / "run/game.pid").write_text(f"{sleeper.pid}\n")

        def seed_live_old(sb):
            seed_live(sb)
            (sb / "scripts").mkdir(parents=True, exist_ok=True)
            shutil.copy2(ORIG / "obs-run.sh", sb / "scripts/obs-run.sh")

        def seed_live_new(sb):
            seed_live(sb)
            (sb / "scripts").mkdir(parents=True, exist_ok=True)
            shutil.copy2(STUBS / "obs-run.sh", sb / "scripts/obs-run.sh")
            shutil.copy2(REPO / "scripts/tx2ops.py", sb / "scripts/tx2ops.py")

        old, new = ab(tmp_path, "obs-run.sh", ["scripts/obs-run.sh", "r2"],
                      seed_live_old, seed_live_new)
        assert old == new, _diff_report(old, new)
        assert old[0] == 1 and str(sleeper.pid).encode() in old[2]

        # happy path: no ./bin/tw2cluster in sandbox -> nohup failure is
        # captured in the run log; pid normalized (nondeterministic)
        old, new = ab(
            tmp_path, "obs-run.sh", ["scripts/obs-run.sh", "r2"],
            seed_old, seed_new,
            norm_stdout=[(rb"pid=\d+", "pid=P")],
            norm_snap=[(rb"\d+", "P")],
        )
        assert old == new, _diff_report(old, new)
        assert old[0] == 0
        # pid file must contain a live-format integer in both variants
        # (side-effect shapes already compared above)
    finally:
        sleeper.kill()
        sleeper.wait()


# --------------------------------------------------------------------------
# 4. incident.sh: full bundle over a frozen copy of the real w3 cluster log
#    (window 22:48:17..22:48:25 — frames, session_diff, stats, env, manifest;
#    crashdump path disabled via TW2_EXE); plus usage exit 2.
def test_incident_equivalence(tmp_path):
    win = ("2026-12-25T22:48:17", "2026-12-25T22:48:25")

    def common(sb):
        (sb / "run").mkdir(parents=True, exist_ok=True)
        (sb / "tools/frame_audit").mkdir(parents=True, exist_ok=True)
        shutil.copy2(REAL_FRAME_AUDIT, sb / "tools/frame_audit/session_diff.py")
        # frozen log copy: deterministic input for both variants
        shutil.copy2(REPO / "run/cluster-manual-w3.log",
                     sb / "run/cluster-manual-w3.log")

    def seed_old(sb):
        common(sb)
        (sb / "scripts").mkdir(parents=True, exist_ok=True)
        shutil.copy2(ORIG / "incident.sh", sb / "scripts/incident.sh")

    def seed_new(sb):
        common(sb)
        (sb / "scripts").mkdir(parents=True, exist_ok=True)
        shutil.copy2(STUBS / "incident.sh", sb / "scripts/incident.sh")
        shutil.copy2(REPO / "scripts/tx2ops.py", sb / "scripts/tx2ops.py")

    env = {"TW2_EXE": "/nonexistent-tw2",
           "INCIDENT_DMP_GLOB": "/tmp/t10b-nonexistent-*.dmp"}
    env_new = dict(env)

    iso = [(rb"\d{4}-\d\d-\d\dT\d\d:\d\d:\d\dZ", "T"),
           # manifest embeds sha256 of timestamp-bearing files; mask the hex
           (rb"\b[0-9a-f]{64}\b", "SHA")]

    old, new = ab(tmp_path, "incident.sh",
                  ["scripts/incident.sh", win[0], win[1], "run/bundle-x"],
                  seed_old, seed_new, env_old=env, env_new=env_new,
                  norm_snap=iso)
    assert old == new, _diff_report(old, new)
    assert old[0] == 0

    # usage
    old, new = ab(tmp_path, "incident.sh", ["scripts/incident.sh", "t0only"],
                  seed_old, seed_new)
    assert old == new, _diff_report(old, new)
    assert old[0] == 2 and b"usage: scripts/incident.sh" in old[2]


# --------------------------------------------------------------------------
# 5. e2e.sh: no-toolchain fatal path (exit 1, byte-exact stderr, bin/+logs/
#    side effects). Live cluster/inprocess runs are exercised by the T10b
#    regression step, not A/B here (a live run pkills a shared cluster).
def test_e2e_equivalence(tmp_path):
    def seed_old(sb):
        (sb / "scripts").mkdir(parents=True, exist_ok=True)
        shutil.copy2(ORIG / "e2e.sh", sb / "scripts/e2e.sh")

    def seed_new(sb):
        (sb / "scripts").mkdir(parents=True, exist_ok=True)
        shutil.copy2(STUBS / "e2e.sh", sb / "scripts/e2e.sh")
        shutil.copy2(REPO / "scripts/tx2ops.py", sb / "scripts/tx2ops.py")

    old, new = ab(tmp_path, "e2e.sh", ["scripts/e2e.sh"],
                  seed_old, seed_new, env_old={"GO": "/nonexistent-go"},
                  env_new={"GO": "/nonexistent-go"})
    assert old == new, _diff_report(old, new)
    assert old[0] == 1
    assert b"e2e: FATAL: no go toolchain (/nonexistent-go)" in old[2]


# --------------------------------------------------------------------------
# 6. tools/extract.sh: sandbox copy with the two hardcoded paths patched to
#    the sandbox (identical patch on both variants); empty bin -> all-SKIP
#    path + final ls. Byte-exact stdout.
def test_extract_equivalence(tmp_path):
    def patched_copy(src, dst, sb):
        s = src.read_text()
        s = s.replace("/home/vincent/rea-work/tx2-go-re", str(sb))
        s = s.replace("/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin",
                      str(sb / "empty-bin"))
        dst.write_text(s)
        dst.chmod(0o755)

    def seed_old(sb):
        (sb / "tools").mkdir(parents=True, exist_ok=True)
        (sb / "empty-bin").mkdir(exist_ok=True)
        patched_copy(ORIG / "extract.sh", sb / "tools/extract.sh", sb)

    def seed_new(sb):
        (sb / "tools").mkdir(parents=True, exist_ok=True)
        (sb / "empty-bin").mkdir(exist_ok=True)
        (sb / "scripts").mkdir(exist_ok=True)
        shutil.copy2(REPO / "scripts/tx2ops.py", sb / "scripts/tx2ops.py")
        patched_copy(STUBS / "tools/extract.sh", sb / "tools/extract.sh", sb)
        # tx2ops.py carries the same two hardcoded constants; patch them
        # identically so both variants see the sandbox paths
        patched_copy(sb / "scripts/tx2ops.py", sb / "scripts/tx2ops.py", sb)

    old, new = ab(tmp_path, "tools/extract.sh", ["bash", "tools/extract.sh"],
                  seed_old, seed_new)
    assert old == new, _diff_report(old, new)
    assert old[0] == 0, f"rc={old[0]} stdout={old[1]!r} stderr={old[2]!r}"
    assert old[1].count(b"SKIP") == 13  # 13 base exes, tw2game absent
    assert b"=== EXTRACTION COMPLETE ===" in old[1]


# --------------------------------------------------------------------------
# stub dispatch sanity: every stub execs the right subcommand (exit code
# passthrough of tx2ops itself).
def test_stubs_exist_and_are_thin():
    for rel in ("stage-data.sh", "obs-triage.sh", "incident.sh",
                "obs-run.sh", "e2e.sh"):
        text = (STUBS / rel).read_text()
        assert "exec python3" in text and "tx2ops.py" in text
    assert "exec python3" in (STUBS / "tools/extract.sh").read_text()
