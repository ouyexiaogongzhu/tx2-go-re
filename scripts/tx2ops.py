#!/usr/bin/env python3
"""tx2ops.py — unified entry for the ops scripts (T10b sh→py equivalence migration).

Subcommands are faithful ports of the original sh scripts; stdout/stderr/exit
code are the contract. Logic moved as-is, no refactor (ponytail).

  stage    <- scripts/stage-data.sh
  triage   <- scripts/obs-triage.sh
  incident <- scripts/incident.sh
  obs      <- scripts/obs-run.sh
  e2e      <- scripts/e2e.sh
  extract  <- tools/extract.sh
  snapshot --baseline  <- T10b Step 1 LOC baseline

The .sh files are thin stubs that `exec` back into this entry with TX2OPS_PROG
set to the stub path, so usage lines print the same $0 the caller typed.
"""
import glob as _glob
import hashlib
import json
import os
import re
import shutil
import socket
import subprocess
import sys
import time
from datetime import datetime, timezone
from pathlib import Path

HERE = Path(__file__).resolve().parent          # scripts/
ROOT = HERE.parent                              # repo root

# extract.sh hardcodes these two paths (kept hardcoded for parity).
EXTRACT_ROOT = "/home/vincent/rea-work/tx2-go-re"
EXTRACT_BIN = "/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin"


def _prog(default):
    return os.environ.get("TX2OPS_PROG", default)


def _err(msg):
    print(msg, file=sys.stderr)


def _run(cmd, **kw):
    return subprocess.run(cmd, **kw)


def _sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as fh:
        for chunk in iter(lambda: fh.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def _md5(path):
    h = hashlib.md5()
    with open(path, "rb") as fh:
        for chunk in iter(lambda: fh.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def _read(path):
    try:
        with open(path, encoding="utf-8", errors="replace") as fh:
            return fh.read()
    except OSError:
        return ""


# ---------------------------------------------------------------- stage ----
# Port of scripts/stage-data.sh (idempotent static-data staging). Prints
# "MISSING"/"ok"/"staged" lines; always exits 0 (loaders tolerate absence).
def cmd_stage(argv):
    dst = ROOT / "data"
    exports = "/home/vincent/rea-work/tx2/exports"
    conv = "/home/vincent/rea-work/tx2/conv-tables"
    v11 = "/home/vincent/code/tx2djserver/tw2106serverc-v1.1"

    os.makedirs(dst / "npc", exist_ok=True)
    os.makedirs(dst / "content", exist_ok=True)

    staged = 0
    missing = 0

    def stage(src, dstf):
        nonlocal staged, missing
        if not os.path.exists(src):
            print(f"MISSING  {dstf}  (want {src})")
            missing += 1
            return
        if os.path.exists(dstf) and _md5(src) == _md5(dstf):
            # cmp -s is content compare; md5 avoids mmap quirks on big files
            print(f"ok       {dstf} (unchanged)")
            staged += 1
            return
        shutil.copyfile(src, dstf)
        print(f"staged   {dstf}  <- {src}")
        staged += 1

    stage(f"{exports}/item_attr.json", dst / "item_attr.json")
    stage(f"{exports}/skills.json", dst / "skills.json")
    stage(f"{conv}/monsters.json", dst / "monsters.json")
    stage(f"{conv}/exports/monster_skills.json", dst / "monster_skills.json")
    stage(f"{exports}/content/loot.json", dst / "loot.json")
    stage(f"{exports}/content/spawns.json", dst / "spawns.json")
    stage(f"{exports}/content/quest_chains.json", dst / "quest_chains.json")
    stage(f"{exports}/content/quest_chain_graph.json", dst / "quest_chain_graph.json")
    stage(f"{exports}/content/balance_warnings.json", dst / "balance_warnings.json")
    stage(f"{exports}/content/stats.json", dst / "stats.json")

    # npcdata / guidenpc
    if os.path.isdir(f"{v11}/data/npc"):
        for f in sorted(_glob.glob(f"{v11}/data/npc/*.json")):
            shutil.copyfile(f, dst / "npc" / os.path.basename(f))
        print(f"staged   {dst}/npc/*.json  <- {v11}/data/npc/")
        staged += 1
    else:
        print(f"MISSING  npc/*.json  (want {v11}/data/npc/)")
        missing += 1
    stage(f"{v11}/bin/conf/npc_override.json", dst / "npc_override.json")

    # round 3A: export_r4 definitions (authoritative when present)
    r4 = os.path.expanduser("~/scratch/tx2dj/export_r4")
    if os.path.isdir(r4):
        if os.path.exists(f"{r4}/drops_rate_model_r4.json"):
            shutil.copyfile(f"{r4}/drops_rate_model_r4.json", dst / "rate_model.json")
            print(f"staged   {dst}/rate_model.json <- export_r4")
        # re-run merge so the exports staging above never wins
        if os.path.exists("/usr/bin/python3"):
            env = dict(os.environ, TX2GO_ROOT=str(ROOT))
            r = _run(["/usr/bin/python3", str(ROOT / "tools/stage_r4.py")],
                     env=env, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            if r.returncode == 0:
                print(f"staged   {dst}/{{skills,loot,quest_*}}.json <- export_r4 merge")
            else:
                print("WARN stage_r4 merge failed")

    # store / config / worldclock
    stage(f"{v11}/data/schema.sql", dst / "schema.sql")
    stage(f"{v11}/data/ports.xml", dst / "ports.xml")
    stage(f"{v11}/data/worldclock.json", dst / "worldclock.json")
    stage(f"{v11}/data/rate_mul.xml", dst / "rate_mul.xml")

    # spawned-monster persistence
    os.makedirs(dst / "spawned", exist_ok=True)
    spawned = sorted(_glob.glob(f"{v11}/data/spawned_monsters_*.json"))
    if spawned:
        for f in spawned:
            n = os.path.basename(f)
            n = n[len("spawned_monsters_"):]
            n = n[: -len(".json")] if n.endswith(".json") else n
            shutil.copyfile(f, dst / "spawned" / f"spawned_{n}.json")
        print(f"staged   {dst}/spawned/spawned_*.json  <- {v11}/data/spawned_monsters_*.json")
        staged += 1

    # known-missing upstream inputs (loaders tolerate absence)
    for m in ("item_visual.json weapon_alias.json quest_fixed.json quest_henshin.json "
              "quest_bonus.json quest_bonus_exp.json quest_items.json skill_forms.json "
              "skill_states.json skill_souls.json pet_beasts.json monster_protos.json "
              "rate_model.json quest_need.json boats.json stones.json dak.json "
              "shops.json itemtips.json").split():
        print(f"MISSING  {m}  (no upstream source found; loader search paths documented in stage-data.sh header)")
        missing += 1

    print(f"stage-data: staged={staged} missing={missing} root={ROOT}")
    return 0


# --------------------------------------------------------------- triage ----
# Port of scripts/obs-triage.sh: collect keyword-matching lines from a run's
# four log sources into one evidence pack.
def cmd_triage(argv):
    if len(argv) != 2:
        _err(f"usage: {_prog('scripts/tx2ops.py triage')} <run-id> <keyword>")
        return 1
    run_id, keyword = argv

    run_dir = ROOT / "run"
    safe_kw = re.sub(r"[^A-Za-z0-9]", "_", keyword)
    out = ROOT / "reports" / "obs-v3.2" / "packs" / f"{run_id}-{safe_kw}.md"
    max_lines = 40

    os.makedirs(out.parent, exist_ok=True)

    lines = []

    def dump_facts(path, label):  # facts are never capped
        lines.append(f"### {label}")
        if os.path.isfile(path):
            with open(path, encoding="utf-8", errors="replace") as fh:
                for line in fh:
                    if keyword in line:
                        lines.append(line.rstrip("\n"))
        else:
            lines.append(f"（檔案不存在：run/{os.path.basename(path)}）")
        lines.append("")

    def dump_capped(path, label):
        lines.append(f"### {label}")
        if os.path.isfile(path):
            matches = []
            with open(path, encoding="utf-8", errors="replace") as fh:
                for line in fh:
                    if keyword in line:
                        matches.append(line.rstrip("\n"))
            total = len(matches)
            lines.extend(matches[:max_lines])
            if total > max_lines:
                lines.append(f"（截斷：共 {total} 行匹配，僅列前 {max_lines} 行）")
        else:
            lines.append(f"（檔案不存在：run/{os.path.basename(path)}）")
        lines.append("")

    lines.append(f"# OBS triage pack：run={run_id} keyword={keyword}")
    lines.append("")
    lines.append(f"產生時間：{datetime.now(timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')}")
    lines.append("")
    lines.append("## L2 facts 匹配行")
    dump_facts(run_dir / f"facts-{run_id}.jsonl", f"facts-{run_id}.jsonl")
    dump_facts(run_dir / f"facts-ent-{run_id}.jsonl", f"facts-ent-{run_id}.jsonl")
    # span-local-sink (2026-12-30): local JSONL span files (TW2_TRACE_FILE,
    # default run/spans-<service>.jsonl) — one span per line, read like facts.
    for f in sorted(run_dir.glob("spans-*.jsonl")):
        dump_facts(f, f"spans（{f.name}）")
    lines.append("## L1 framelog 匹配行")
    dump_capped(run_dir / f"framelog-{run_id}.log", f"framelog-{run_id}.log")
    lines.append("## cluster log 匹配行")
    dump_capped(run_dir / f"cluster-manual-{run_id}.log", f"cluster-manual-{run_id}.log")
    lines.append("## 後續查詢")
    lines.append("- Jaeger：http://127.0.0.1:16686/trace?service=tx2-tw2gate")
    lines.append(f"- L3：python3 tools/obs_diag.py --run-id {run_id} run/test-{run_id}.json（go test -json 輸出檔）")

    with open(out, "w", encoding="utf-8") as fh:
        fh.write("\n".join(lines) + "\n")

    print(f"pack: {out}")
    return 0


# ----------------------------------------------------------------- obs ----
# Port of scripts/obs-run.sh: launch the test cluster with the full
# L1/L2/L5 observation env, refuse double-start.
def cmd_obs(argv):
    if len(argv) != 1:
        _err("usage: scripts/obs-run.sh <run-id>")
        return 2

    os.chdir(ROOT)
    run_id = argv[0]
    os.makedirs("run", exist_ok=True)

    if os.path.exists(f"run/{run_id}.pid") or os.path.exists("run/tw2cluster.lock"):
        _err("error: run/{0}.pid 或 run/tw2cluster.lock 已存在，先確認舊 run 已停再啟".format(run_id))
        return 1

    # M1: pid 殘留 — cluster started outside this script leaves no
    # tw2cluster.lock/<run_id>.pid, so live service pids must also block.
    for f in ("run/game.pid", "run/chat.pid", "run/dbmgr.pid", "run/gate.pid"):
        if os.path.exists(f):
            p = _read(f).strip()
            if p:
                try:
                    os.kill(int(p), 0)
                    alive = True
                except (ProcessLookupError, ValueError):
                    alive = False
                except PermissionError:
                    alive = True
                if alive:
                    _err(f"error: {f} 指向活行程 pid={p}（cluster 可能經腳本外啟動），拒絕雙開")
                    return 1

    env = dict(os.environ)
    env.update({
        "TW2_RUN_ID": run_id,
        "TW2_FRAMELOG": "1",
        "TW2_FRAMELOG_FILE": f"run/framelog-{run_id}.log",
        "TW2_FRAMELOG_ECHO": "1",
        "TW2_FACTS_FILE": f"run/facts-{run_id}.jsonl",
        "TW2_FACTS_B_FILE": f"run/facts-ent-{run_id}.jsonl",
        "TW2_OTEL_ENDPOINT": "127.0.0.1:4317",
        "TW2_OTEL_SAMPLING": "1",
        "TW2_BLACKBOX": "1",
        "TW2_BLACKBOX_DIR": f"run/blackbox-{run_id}",
    })
    os.environ.clear()
    os.environ.update(env)

    logf = open(f"run/cluster-manual-{run_id}.log", "w")
    proc = subprocess.Popen(
        ["nohup", "./bin/tw2cluster", "run", "--conf", "conf-test/cluster.ini"],
        stdout=logf, stderr=subprocess.STDOUT,
        stdin=subprocess.DEVNULL, start_new_session=True)
    with open(f"run/{run_id}.pid", "w") as fh:
        fh.write(f"{proc.pid}\n")
    print(f"started run-id={run_id} pid={proc.pid} log=run/cluster-manual-{run_id}.log")
    print(f"verify: python3 tools/parity_gate.py --run {run_id} && python3 tools/p1_mainline.py --run {run_id}")
    return 0


# ------------------------------------------------------------- incident ----
# Port of scripts/incident.sh: one-shot incident bundle for a crash window.
def cmd_incident(argv):
    py = os.environ.get("PY", "python3")
    repo = Path(os.environ.get("INCIDENT_REPO") or str(ROOT))

    if len(argv) < 2:
        _err("usage: scripts/incident.sh <t0> <t1> [outdir]")
        _err("  e.g. scripts/incident.sh 2026-12-25T22:53:37 2026-12-25T22:54:08")
        return 2
    t0, t1 = argv[0], argv[1]
    slug = re.sub(r"[:\[\]-]", "", t0)
    out = Path(argv[2]) if len(argv) > 2 else repo / "run" / f"incident-{slug}"
    os.makedirs(out, exist_ok=True)
    out = out.resolve()

    log = os.environ.get("INCIDENT_LOG", "")
    if not log:
        for c in (repo / "run/cluster-manual-w3.log",
                  repo.parent / "tx2-go-re/run/cluster-manual-w3.log"):
            if os.path.isfile(c):
                log = str(c)
                break
    golden = os.environ.get("INCIDENT_GOLDEN", "")
    if not golden:
        for c in (repo / "capture/golden-session-1222/analysis/frames.json",
                  repo.parent / "tx2-go-re/capture/golden-session-1222/analysis/frames.json"):
            if os.path.isfile(c):
                golden = str(c)
                break
    tw2_exe = os.environ.get("TW2_EXE", "/tmp/tw2-vm.exe")
    dmp_glob = os.environ.get("INCIDENT_DMP_GLOB", "/tmp/crash-*.dmp")

    print(f"[incident] repo={repo}")
    print(f"[incident] window={t0} .. {t1}  out={out}")
    print(f"[incident] log={log or '<none>'}")

    # ---- 1. log window
    def _epoch(s):
        s = s.strip().replace("/", "-")
        if s.endswith("Z"):
            s = s[:-1] + "+00:00"
        d = datetime.fromisoformat(s)
        if d.tzinfo is None:
            d = d.replace(tzinfo=timezone.utc)
        return d.timestamp()

    if log and os.path.isfile(log):
        ts1 = re.compile(r"^\[[^\]]+\] (\d{4}-\d\d-\d\dT\d\d:\d\d:\d\d(?:\.\d+)?)")
        ts2 = re.compile(r"^\[[^\]]+\] (?:\[[^\]]+\] )?(\d{4}/\d\d/\d\d \d\d:\d\d:\d\d(?:\.\d+)?)")
        a, b = _epoch(t0), _epoch(t1)
        n = kept = 0
        with open(log, encoding="utf-8", errors="replace") as fi, \
                open(out / "log-window.txt", "w") as fo:
            for line in fi:
                n += 1
                m = ts1.match(line) or ts2.match(line)
                if not m:
                    continue
                try:
                    t = _epoch(m.group(1))
                except ValueError:
                    continue
                if a <= t <= b:
                    fo.write(line)
                    kept += 1
        print(f"log-window: {kept}/{n} lines in [{t0}, {t1}] -> {out}/log-window.txt")
    else:
        _err("[incident] WARN no log found; skipping log-window.txt")
        open(out / "log-window.txt", "w").close()

    # ---- 2. frames + diff
    sd = repo / "tools/frame_audit/session_diff.py"
    if os.path.isfile(sd) and log and os.path.isfile(log):
        gargs = ["--golden", golden] if os.path.isfile(golden) else []
        r = _run([py, str(sd), "--log", log, "--since", t0, "--until", t1, *gargs,
                  "--show", "20", "--frames-out", str(out / "frames.tsv")],
                 stdout=open(out / "session-diff.txt", "w"), text=True)
        if r.returncode != 0:
            return r.returncode
        r = _run([py, str(sd), "--log", log, "--since", t0, "--until", t1, *gargs,
                  "--json"], stdout=open(out / "session-diff.json", "w"), text=True)
        if r.returncode != 0:
            return r.returncode
        with open(out / "session-diff.txt", encoding="utf-8", errors="replace") as fh:
            for line in fh.readlines()[:6]:
                print(line, end="")
    else:
        _err("[incident] WARN session_diff.py or log missing; skipping frame diff")

    # ---- 3. frame stats
    if os.path.exists(out / "frames.tsv") and os.path.getsize(out / "frames.tsv") > 0:
        rows = []
        import collections
        with open(out / "frames.tsv") as fh:
            fh.readline()
            for line in fh:
                p = line.rstrip("\n").split("\t")
                if len(p) < 6:
                    continue
                rows.append(dict(ts=p[0], dir=p[1], op=p[2], len=int(p[3]),
                                 label=p[4], hex=p[5]))
        o = []
        o.append("frames=%d up=%d down=%d bytes=%d" % (
            len(rows), sum(1 for r in rows if r["dir"] == "up"),
            sum(1 for r in rows if r["dir"] == "down"), sum(r["len"] for r in rows)))
        if rows:
            o.append("window=%s .. %s" % (rows[0]["ts"], rows[-1]["ts"]))
        o.append("")
        o.append("== OP histogram (dir op len -> n) ==")
        c = collections.Counter((r["dir"], r["op"], r["len"]) for r in rows)
        for k, v in c.most_common(30):
            o.append("OP    %-4s %-8s %4dB  x%d" % (k[0], k[1], k[2], v))
        o.append("")
        o.append("== LEN histogram ==")
        cl = collections.Counter(r["len"] for r in rows)
        for k, v in cl.most_common(20):
            o.append("LEN   %5dB x%d" % (k, v))
        o.append("")
        o.append("== 9c.ack sequence (pkt[6] counter of 15B 9c frames, dir=down) ==")
        seqs = [int(r["hex"][12:14], 16) for r in rows
                if r["op"] == "9c.ack" and r["dir"] == "down"]
        if seqs:
            gaps = [(x, y) for x, y in zip(seqs, seqs[1:]) if (y - x) % 256 != 1]
            o.append("ACK   n=%d first=%d last=%d gaps=%d %s" % (
                len(seqs), seqs[0], seqs[-1], len(gaps), gaps[:8]))
        else:
            o.append("ACK   n=0")
        o.append("")
        o.append("== b8.c0 (0xC0 token upload) and the 15B ack that must follow ==")
        n_c0 = n_paired = 0
        for i, r in enumerate(rows):
            if r["dir"] == "up" and r["op"] == "b8.c0":
                n_c0 += 1
                nxt = rows[i + 1] if i + 1 < len(rows) else None
                if nxt and nxt["dir"] == "down" and nxt["op"] == "9c.ack" and nxt["len"] == 15:
                    n_paired += 1
        o.append("C0    uploads=%d followed_by_15B_ack=%d missing_ack=%d" % (
            n_c0, n_paired, n_c0 - n_paired))
        with open(out / "frames-stats.txt", "w") as fh:
            fh.write("\n".join(o) + "\n")
        print(f"frames-stats: {len(rows)} frames -> {out}/frames-stats.txt")

    # ---- 4. crash dump
    dmps = sorted(_glob.glob(dmp_glob), key=lambda p: os.stat(p).st_mtime_ns, reverse=True)
    if dmps:
        latest = dmps[0]
        shutil.copy2(latest, out / os.path.basename(latest))
        print(f"[incident] crash dump: {latest} -> {out}/{os.path.basename(latest)}")
        if os.path.isfile(tw2_exe):
            r = _run([py, str(repo / "tools/frame_audit/crashdump.py"),
                      str(out / os.path.basename(latest)),
                      "--exe", tw2_exe, "--docs", str(repo / "docs")],
                     stdout=open(out / "crashdump.txt", "w"), text=True)
            with open(out / "crashdump.txt", encoding="utf-8", errors="replace") as fh:
                for line in fh.readlines()[:4]:
                    print(line, end="")
        else:
            _err(f"[incident] WARN no tw2 exe ({tw2_exe}); crashdump.py skipped")
    else:
        print(f"[incident] no crash dump matching {dmp_glob}")

    # ---- 5. env
    def _out_cmd(cmd):
        r = _run(cmd, text=True, capture_output=True)
        return (r.stdout + r.stderr).rstrip("\n")

    e = []
    e.append(f"# env collected {datetime.now(timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')} on {_out_cmd(['hostname'])}")
    e.append(f"repo={repo}")
    e.append(f"uname={_out_cmd(['uname', '-a'])}")
    e.append(f"python={_out_cmd([py, '--version'])}")
    e.append(f"capstone={_out_cmd([py, '-c', 'import capstone;print(capstone.__version__)'])}")
    e.append("")
    e.append("## git")
    e.append(f"HEAD={_out_cmd(['git', '-C', str(repo), 'rev-parse', 'HEAD'])}")
    # shell: $(git symbolic-ref --short -q HEAD 2>&1 || echo detached) — keeps
    # the fatal text AND appends detached
    _br = _run(["git", "-C", str(repo), "symbolic-ref", "--short", "-q", "HEAD"],
               capture_output=True, text=True)
    if _br.returncode == 0:
        br = _br.stdout.strip()
    else:
        _c = (_br.stdout + _br.stderr).rstrip("\n")
        br = f"{_c}\ndetached" if _c else "detached"
    e.append(f"branch={br or 'detached'}")
    e.append(f"describe={_out_cmd(['git', '-C', str(repo), 'describe', '--always', '--dirty'])}")
    st = _run(["git", "-C", str(repo), "status", "--short"], capture_output=True, text=True)
    e.append(f"dirty_files={len(st.stdout.splitlines()) if st.returncode == 0 else 0}")
    e.append(f"log={_out_cmd(['git', '-C', str(repo), 'log', '-1', '--format=%h %ci %s'])}")
    e.append("")
    e.append("## conf files")
    for d in sorted(_glob.glob(str(repo / "conf-*"))):
        if not os.path.isdir(d):
            continue
        found = []
        for dirpath, dirnames, filenames in os.walk(d):
            depth = os.path.relpath(dirpath, d).count(os.sep)
            if depth >= 2:
                dirnames[:] = []
                continue
            for f in filenames:
                found.append(os.path.join(dirpath, f))
        for f in sorted(found):
            if "/log/" in f:
                continue
            e.append(f"conf  {_md5(f)}  {f[len(str(repo)) + 1:]}")
    e.append("")
    e.append("## binaries")
    found_bin = 0
    for b in (str(repo / "bin"), str(repo.parent / "tx2-go-re/bin")):
        if not os.path.isdir(b):
            continue
        found_bin = 1
        for f in sorted(_glob.glob(os.path.join(b, "*"))):
            if os.path.isfile(f):
                e.append(f"bin   {_md5(f)}  {f}")
    if not found_bin:
        e.append(f"bin   <no bin/ dir in {repo} or {repo.parent / 'tx2-go-re'}>")
    for exe in (tw2_exe, "/tmp/tw2-vm.exe"):
        if os.path.isfile(exe):
            e.append(f"exe   {_md5(exe)}  {exe}")
            break
    e.append("")
    e.append("## log")
    if log and os.path.isfile(log):
        nl = sum(1 for _ in open(log, "rb"))
        e.append(f"log   {_md5(log)}  {log}  lines={nl}  bytes={os.path.getsize(log)}")
    else:
        e.append("log   <none>")
    with open(out / "env.txt", "w") as fh:
        fh.write("\n".join(e) + "\n")

    # ---- 6. manifest
    def _head(path, n):
        if not os.path.isfile(path):
            return []
        with open(path, encoding="utf-8", errors="replace") as fh:
            return [l.rstrip("\n") for l in fh.readlines()[:n]]

    m = []
    m.append("# incident bundle")
    m.append(f"window   {t0} .. {t1}")
    m.append(f"created  {datetime.now(timezone.utc).strftime('%Y-%m-%dT%H:%M:%SZ')}")
    m.append(f"repo     {repo}")
    gshort = _run(["git", "-C", str(repo), "rev-parse", "--short", "HEAD"],
                  capture_output=True, text=True)
    _brm = _run(["git", "-C", str(repo), "symbolic-ref", "--short", "-q", "HEAD"],
                capture_output=True, text=True)
    m.append("git      {} {}".format(
        gshort.stdout.strip() if gshort.returncode == 0 else "",
        # shell: $(git symbolic-ref --short -q HEAD 2>/dev/null || echo detached)
        _brm.stdout.strip() if _brm.returncode == 0 else "detached"))
    m.append(f"log      {log or '<none>'}")
    m.append("")
    m.append("## verdict")
    m.extend(_head(out / "session-diff.txt", 5))
    m.extend(_head(out / "frames-stats.txt", 4))
    m.extend(_head(out / "crashdump.txt", 3)[1:3])
    m.append("")
    m.append("## files")
    for f in sorted(os.listdir(out)):
        if f == "manifest.txt":
            continue
        fp = out / f
        m.append(f"{f:<24} {os.path.getsize(fp):>10}  {_sha256(fp)}")
    with open(out / "manifest.txt", "w") as fh:
        fh.write("\n".join(m) + "\n")

    print(f"[incident] bundle ready: {out}")
    for f in sorted(os.listdir(out)):
        print(f)
    return 0


# ------------------------------------------------------------------ e2e ----
# Port of scripts/e2e.sh: build + stage + seed + run the E2E driver.
def _fail(msg):
    _err(f"e2e: FATAL: {msg}")
    sys.exit(1)


def _udp_listening(port, mode):
    # same probe body as the original embedded python
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.settimeout(0.6)
    if mode == "login":
        acct = b"probe"
        tail = acct + b"\x00" + b"a" * 32
        pkt = bytearray(163)
        pkt[0] = 0xA1
        pkt[2] = 0x00
        pkt[3] = 0x93
        pkt[4:8] = (12345).to_bytes(4, "little")
        pkt[0x0A] = len(tail)
        pkt[0x0B:0x0B + len(tail)] = tail
        pkt[0x8B:0x9B] = bytes.fromhex("28421709430404007434844970703125")
        pkt[0x9B:0x9D] = (1).to_bytes(2, "little")
        pkt[0x9F:0xA3] = (1).to_bytes(4, "little")
        pkt = bytes(pkt)
    else:
        pkt = bytes([0x02, 0x00, 0x01, 0x00])
    s.sendto(pkt, ("127.0.0.1", port))
    try:
        s.recvfrom(2048)
        return 0  # server answered -> listening
    except socket.timeout:
        return 1
    finally:
        s.close()


def cmd_e2e(argv):
    here = HERE
    root = ROOT
    os.chdir(root)

    go = os.environ.get("GO", "/home/vincent/go/bin/go")
    bin_ = root / "bin"
    logroot = root / "logs"
    ts = time.strftime("%Y%m%d-%H%M%S")
    e2e_logdir = f"{logroot}/e2e-{ts}"
    os.makedirs(bin_, exist_ok=True)
    os.makedirs(logroot, exist_ok=True)

    def _x(p):
        return os.path.isfile(p) and os.access(p, os.X_OK)

    # ---- 1. build
    if not _x(go):
        if not (_x(bin_ / "tx2seed") and _x(bin_ / "tw2e2e")):
            _fail(f"no go toolchain ({go}) and no prebuilt bin/tx2seed|bin/tw2e2e")
    else:
        r = _run([go, "build", "-o", str(bin_ / "tx2seed"), "./cmd/tx2seed"],
                 cwd=str(root / "src"))
        if r.returncode != 0:
            _fail("build tx2seed")
        r = _run([go, "build", "-o", str(bin_ / "tw2e2e"), "./cmd/tw2e2e"],
                 cwd=str(root / "src"))
        if r.returncode != 0:
            _fail("build tw2e2e")
        # rebuild the service set when sources are newer than the supervisor
        if _x(bin_ / "tw2cluster"):
            newest_src = None
            newest_mtime = os.stat(bin_ / "tw2cluster").st_mtime
            for dirpath, _, filenames in os.walk(root / "src"):
                for f in filenames:
                    if f.endswith(".go"):
                        fp = os.path.join(dirpath, f)
                        if os.stat(fp).st_mtime > newest_mtime:
                            newest_src = fp
                            break
                if newest_src:
                    break
            if newest_src:
                print("e2e: sources newer than bin/tw2cluster — rebuilding service set")
                ok = True
                for name, pkg in (("tw2dbmgr", "./cmd/tw2dbmgr"), ("tw2gate", "./cmd/tw2gate"),
                                  ("tw2map", "./cmd/tw2map"), ("tw2game", "./cmd/tw2game"),
                                  ("tw2chat", "./cmd/tw2chat"), ("tw2team", "./cmd/tw2team"),
                                  ("tw2cluster", "./cmd/tw2cluster")):
                    r = _run([go, "build", "-o", str(bin_ / name), pkg],
                             cwd=str(root / "src"))
                    if r.returncode != 0:
                        ok = False
                        break
                if not ok:
                    print("e2e: WARN service rebuild failed — using stale binaries")

    if not _x(bin_ / "tx2seed"):
        _fail("bin/tx2seed missing")
    if not _x(bin_ / "tw2e2e"):
        _fail("bin/tw2e2e missing")

    # ---- 2. stage data (in-process port of scripts/stage-data.sh)
    if cmd_stage([]) != 0:
        print("e2e: WARN stage-data reported missing inputs (tolerated)")

    # ---- 3. seed
    os.environ["TW2_ROOT"] = str(root)
    db_file = f"{root}/data/tw2-e2e-{ts}.db"  # per-run DB: no leftover-char collisions
    os.environ["TW2_DB_FILE"] = db_file
    if os.path.exists(db_file):
        os.remove(db_file)
    r = _run([str(bin_ / "tx2seed"), "-db", db_file,
              "-schema", f"{root}/data/schema.sql", "-q"])
    if r.returncode != 0:
        _fail(f"tx2seed against {db_file}")
    print(f"e2e: seeded account/character into {db_file}")

    # ---- 4+5. run
    cluster_pids = []
    mode = "inprocess"

    def teardown():
        if cluster_pids:
            for pid in list(cluster_pids):
                try:
                    os.kill(pid, 15)
                except OSError:
                    pass
            time.sleep(1)
            for pid in list(cluster_pids):
                try:
                    os.kill(pid, 9)
                except OSError:
                    pass
            # belt and braces: stray children from this conf
            _run(["pkill", "-KILL", "-f", "rea-work/tx2-go-re/bin/tw2"],
                 stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)

    def have_cluster():
        return all(_x(bin_ / n) for n in ("tw2cluster", "tw2dbmgr", "tw2gate", "tw2map"))

    try:
        if have_cluster():
            mode = "cluster"
            print("e2e: booting cluster (conf-test/cluster.ini)")
            _run(["pkill", "-KILL", "-f", "rea-work/tx2-go-re/bin/tw2"],
                 stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
            time.sleep(0.5)
            # cluster mode serves the live DB; seed SeedChar there too or the
            # 0xc3 select denies no_char (p1-fixture-char.md §4)
            r = _run([str(bin_ / "tx2seed"), "-db", f"{root}/data/tw2.db",
                      "-schema", f"{root}/data/schema.sql", "-q"])
            if r.returncode != 0:
                print("e2e: WARN live-db seed failed — expect entry_deny no_char")
            sup_log = open(f"{e2e_logdir}-cluster-supervisor.log", "w")
            sup = subprocess.Popen(
                [str(bin_ / "tw2cluster"), "run", "--conf", f"{root}/conf-test/cluster.ini",
                 "--ports", f"{root}/data/ports.xml"],
                stdout=sup_log, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL)
            cluster_pids.append(sup.pid)
            up = 0
            for _ in range(50):
                if _udp_listening(32200, "login") == 0 and _udp_listening(32201, "base") == 0:
                    up = 1
                    break
                time.sleep(0.5)
            if up != 1:
                print("e2e: WARN cluster ports 32200/32201 never came up — falling back to inprocess")
                print("----- supervisor log -----")
                sys.stdout.write(_read(f"{e2e_logdir}-cluster-supervisor.log"))
                print("--------------------------")
                mode = "inprocess"
                teardown()
                cluster_pids.clear()
        else:
            print("e2e: cluster binaries absent (need bin/tw2cluster tw2dbmgr tw2gate tw2map) — using --inprocess")

        rc = 0
        if mode == "cluster":
            r = _run([str(bin_ / "tw2e2e"), "-host", "127.0.0.1",
                      "-login-port", "32200", "-base-port", "32201",
                      "-account", "e2euser", "-password", "e2epass",
                      "-char", "SeedChar", "-newchar", f"E2EHero{ts}",
                      "-outdir", e2e_logdir, "-timeout", "25s"])
            rc = r.returncode
        else:
            # in-process: fresh DB per run so seeded-state assertions are deterministic
            indb = f"{e2e_logdir}/tw2.db"
            r = _run([str(bin_ / "tx2seed"), "-db", indb,
                      "-schema", f"{root}/data/schema.sql", "-q"])
            rc = r.returncode
            if rc == 0:
                r = _run([str(bin_ / "tw2e2e"), "-inprocess",
                          "-login-port", "32200", "-base-port", "32201",
                          "-account", "e2euser", "-password", "e2epass",
                          "-char", "SeedChar", "-newchar", f"E2EHero{ts}",
                          "-db", indb, "-outdir", e2e_logdir, "-timeout", "25s"])
                rc = r.returncode
    finally:
        teardown()

    print(f"e2e: mode={mode} logs={e2e_logdir} rc={rc}")
    return rc


# -------------------------------------------------------------- extract ----
# Port of tools/extract.sh: full Go-recovery extraction pipeline (GoReSym +
# zword sweep + symbol dump). Hardcoded paths kept as-is for parity.
def cmd_extract(argv):
    root = EXTRACT_ROOT
    bin_ = EXTRACT_BIN
    goresom = "/tmp/goresym/GoReSym"
    zw = "/home/vincent/bin/zword"
    store = f"{root}/.zword"
    for d in ("extract", "tools", "docs", "src"):
        os.makedirs(f"{root}/{d}", exist_ok=True)
    os.chdir(root)

    exes = ("tw2cluster tw2gate tw2map tw2server tw2dbmgr tw2gm tw2ctl tw2chat "
            "tw2mini tw2team tw2native tw2actcode tw2actcodeq").split()
    # tw2game.exe too if present
    if os.path.isfile(f"{bin_}/tw2game.exe"):
        exes.append("tw2game")

    for name in exes:
        exe = f"{bin_}/{name}.exe"
        if not os.path.isfile(exe):
            print(f"SKIP {name} (no exe)")
            continue
        print(f"=== {name} ===")

        # 1. GoReSym types
        if not os.path.exists(f"extract/types-{name}.json") or os.path.getsize(f"extract/types-{name}.json") == 0:
            with open(f"extract/types-{name}.json", "w") as fo, \
                    open(f"extract/types-{name}.err", "w") as fe:
                try:
                    _run([goresom, "-t", exe], stdout=fo, stderr=fe, timeout=600)
                except subprocess.TimeoutExpired:
                    pass
            print(f"goresym: {os.path.getsize(f'extract/types-{name}.json')} bytes")

        # 2. zword sweep (prepare + run all)
        def _json_field(field):
            # shell sent stderr to /dev/null; we capture and ignore it
            r = _run([zw, "sweep-prepare", "--store", store, exe],
                     capture_output=True, text=True)
            try:
                return str(json.loads(r.stdout).get(field, ""))
            except Exception:
                return ""

        sid = _json_field("sweep_id")
        bid = _json_field("binary_id")
        print(f"sweep_id={sid} binary_id={bid}")
        with open("extract/sweep-ids.txt", "a") as fh:
            fh.write(f"{name} {bid} {sid}\n")
        try:
            _run([zw, "sweep-run", "--all", "--store", store, bid, sid],
                 stdout=open(f"extract/sweeprun-{name}.json", "w"),
                 stderr=subprocess.STDOUT, timeout=900)
        except subprocess.TimeoutExpired:
            pass
        try:
            d = json.load(open(f"extract/sweeprun-{name}.json"))
            p = d.get("progress", {})
            summary = f"published={d.get('published')} cand={p.get('candidate_count')}"
        except Exception:
            summary = "parse-fail"
        print(f"sweep done: {summary}")

        # 3. symbol dump (tx2/* only, paginated)
        names, off = [], 0
        while off < 40000:
            r = _run([zw, "sweep-page", "--store", store,
                      "--offset", str(off), "--limit", "128", bid, sid],
                     capture_output=True, text=True)
            try:
                d = json.loads(r.stdout)
            except Exception:
                break
            rows = d.get("entries", [])
            if not rows:
                break
            for row in rows:
                n = (row.get("candidate") or {}).get("name", "")
                if n:
                    names.append(n)
            off += len(rows)
        tx2 = sorted(set(n for n in names
                         if n.startswith("tx2/") or n.startswith("internal/")))
        with open(f"extract/symbols-{name}.txt", "w") as fh:
            fh.write("\n".join(tx2))
        print(f"{name}: {len(names)} candidates, {len(tx2)} tx2 symbols")

    print("=== EXTRACTION COMPLETE ===")
    # keep ls -lh format byte-identical (date/size columns)
    r = _run(["ls", "-lh", f"{root}/extract/"], capture_output=True, text=True)
    for line in r.stdout.splitlines()[:45]:
        print(line)
    return 0


# -------------------------------------------------------------- snapshot ----
# T10b Step 1: LOC baseline from the frozen original scripts.
def cmd_snapshot(argv):
    baseline = ROOT / "tests/fixtures/tx2ops_orig"
    outdir = ROOT / "reports/t10b"
    os.makedirs(outdir, exist_ok=True)
    total = 0
    for name in ("e2e", "incident", "obs-run", "obs-triage", "stage-data", "extract"):
        src = baseline / f"{name}.sh"
        with open(src, "rb") as fh:
            content = fh.read()
        # wc -l semantics exactly (newline count) to match the locked ledger
        loc = content.count(b"\n")
        total += loc
        rec = {
            "name": name,
            "path": str(src.relative_to(ROOT)),
            "loc": loc,
            "sha256": _sha256(src),
            # behavioral baseline (stdout/exit/side-effect probes):
            "probes": "tests/test_tx2ops_equivalence.py",
        }
        with open(outdir / f"baseline-{name}.json", "w") as fh:
            json.dump(rec, fh, indent=2, ensure_ascii=False)
    print(f"baseline_loc_total={total}")
    return 0


def main():
    subs = {
        "stage": cmd_stage,
        "triage": cmd_triage,
        "incident": cmd_incident,
        "obs": cmd_obs,
        "e2e": cmd_e2e,
        "extract": cmd_extract,
        "snapshot": cmd_snapshot,
    }
    if len(sys.argv) < 2 or sys.argv[1] not in subs:
        _err(f"usage: scripts/tx2ops.py <{'|'.join(subs)}> [args...]")
        return 2
    return subs[sys.argv[1]](sys.argv[2:])


if __name__ == "__main__":
    sys.exit(main() or 0)
