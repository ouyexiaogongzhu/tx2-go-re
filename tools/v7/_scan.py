"""Shared corpus scan helper for v7 marker resolvers.
Why: one grep/anchor/evidence-writer implementation instead of ten divergent
copies; keeps each resolve_<id>.py down to its marker-specific facts.
Corpus = this repo's checkout at the pinned commit (GC9: version recorded in
every evidence file header by write_evidence)."""
import datetime
import fnmatch
import os
import re
import subprocess


def repo_root():
    # tools/v7/_scan.py -> repo root is three levels up.
    return os.path.abspath(os.path.join(os.path.dirname(__file__), "..", ".."))


def commit_hash():
    try:
        return subprocess.run(
            ["git", "rev-parse", "--short", "HEAD"], cwd=repo_root(),
            capture_output=True, text=True, timeout=10).stdout.strip()
    except Exception:
        return "UNKNOWN"


def grep(pattern, path="src", glob="*.go"):
    """Return [(relpath, lineno, line)] of regex hits under repo_root/path."""
    root = repo_root()
    rx = re.compile(pattern)
    hits = []
    base = os.path.join(root, path)
    for dirpath, dirs, files in os.walk(base):
        dirs[:] = [d for d in dirs if d != ".git"]
        for fn in files:
            if not fnmatch.fnmatch(fn, glob):
                continue
            fp = os.path.join(dirpath, fn)
            try:
                with open(fp, encoding="utf-8", errors="replace") as f:
                    for i, line in enumerate(f, 1):
                        if rx.search(line):
                            hits.append((os.path.relpath(fp, root), i, line.rstrip()))
            except OSError:
                continue
    return hits


def line_of(relpath, lineno):
    fp = os.path.join(repo_root(), relpath)
    with open(fp, encoding="utf-8", errors="replace") as f:
        for i, l in enumerate(f, 1):
            if i == lineno:
                return l.rstrip()
    return None


def anchor(relpath, lineno, needle):
    """Verify the file:line anchor contains needle. Hard gate: a marker whose
    anchors fail has no valid file:line evidence and must FAIL (T7 gate)."""
    got = line_of(relpath, lineno)
    if got is None:
        raise AssertionError(f"anchor out of range: {relpath}:{lineno}")
    if needle not in got:
        raise AssertionError(
            f"anchor mismatch at {relpath}:{lineno}: want {needle!r}, got {got!r}")
    return f"{relpath}:{lineno}"


def filesize(relpath):
    return os.path.getsize(os.path.join(repo_root(), relpath))


def file_exists(relpath):
    return os.path.exists(os.path.join(repo_root(), relpath))


def ini_sections(relpath):
    fp = os.path.join(repo_root(), relpath)
    out = []
    with open(fp, encoding="utf-8", errors="replace") as f:
        for l in f:
            l = l.strip()
            if l.startswith("[") and l.endswith("]"):
                out.append(l[1:-1])
    return out


def write_evidence(marker, queries, hits, anchors, conclusion, proven,
                   inference, missing, verification):
    """Write tools/v7/evidence/<id>.md with the OBS 3.2.2 four-column contract.
    Empty sections stay present with 無; anything not executed says NOT_RUN."""
    ev_dir = os.path.join(os.path.dirname(__file__), "evidence")
    os.makedirs(ev_dir, exist_ok=True)
    q_lines = "\n".join(
        f"- class{i}: `{ '`, `'.join(kws) }` → {n} 命中" + (
            "（**0 命中 → 換類重查**）" if n == 0 and i > 0 else
            ("（0 命中 → 換類）" if n == 0 else ""))
        for i, (kws, n) in enumerate(queries))
    h_lines = "\n".join(f"- `{f}:{n}`: `{l.strip()[:110]}`" for f, n, l in hits[:12]) or "- 無"
    a_lines = "\n".join(f"- `{a}`" for a in anchors)
    rel = os.path.join(ev_dir, marker["id"] + ".md")
    with open(rel, "w", encoding="utf-8") as f:
        f.write(f"""# {marker['id']} {marker['sym']} — v7 marker 證據檔

- 問題：{marker['problem']}
- 所需證據類型：{marker['need']}
- 結論：**{conclusion}**
- corpus：tx2-go-re @ {commit_hash()}（本 worktree 唯讀掃描）
- 生成：tools/v7/resolve_{marker['id']}.py（機器產生，人審以 anchor 反查）

## MCP 查詢（ContextForge，via=platform MCP）

{q_lines}

## 掃描命中（源碼）

{h_lines}

## 錨點（硬閘：每 marker ≥1 file:line）

{a_lines}

## 證據契約（OBS 3.2.2）四欄

**Proven**（逐項原位置）：
{proven}

**Inference**：
{inference}

**Missing evidence／缺口（如實記，唔冒充覆蓋）**：
{missing}

**Verification result**：
{verification}
""")
    return rel
