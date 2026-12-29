#!/usr/bin/env python3
"""T7 Step 4: 證據總表產生器.
Why: Task 8 遷移只准讀呢張表（resolved 先准轉綠），所以 file:line
硬閘喺呢度機器強制——任一 marker 證據檔無 file:line 即 fail。
證據定位欄優先取「錨點」節（機器驗證過嘅 file:line），唔係隨手掃描命中。"""
import os
import re
import sys

EV_DIR = os.path.join(os.path.dirname(os.path.abspath(__file__)), "evidence")
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from list_markers import MARKERS  # noqa: E402

FILELINE = re.compile(r"`[\w/.\-]+:[0-9]+`")
STATUS = re.compile(r"^- 結論：\*\*(\w+)\*\*", re.M)


def first_anchor(text):
    """Prefer the verified 錨點 section; fall back to any file:line."""
    m = re.search(r"## 錨點.*?\n(.*?)(?:\n## |\Z)", text, re.S)
    if m:
        hits = FILELINE.findall(m.group(1))
        if hits:
            return hits[0]
    hits = FILELINE.findall(text)
    return hits[0] if hits else None


def main():
    rows, missing, resolved = [], [], 0
    for m in MARKERS:
        path = os.path.join(EV_DIR, m["id"] + ".md")
        if not os.path.exists(path):
            rows.append((m["id"], "MISSING", "無證據檔"))
            missing.append(m["id"])
            continue
        text = open(path, encoding="utf-8").read()
        st = STATUS.search(text)
        status = st.group(1) if st else "UNKNOWN"
        loc = first_anchor(text)
        if loc is None:
            missing.append(m["id"])  # 硬閘：markers 無 file:line 即 FAIL
            rows.append((m["id"], status, "FAIL: 無 file:line"))
            continue
        if status == "resolved":
            resolved += 1
        rows.append((m["id"], status, loc))
    lines = [
        "# v7 marker 證據總表（T7 Step 4）",
        "",
        "| marker_id | 結論 | 證據定位（錨點 file:line） |",
        "|---|---|---|",
    ]
    lines += [f"| {mid} | {st} | {loc} |" for mid, st, loc in rows]
    lines += ["", f"markers={len(MARKERS)} resolved={resolved} "
                  f"unresolved={len(rows) - resolved} fileline_missing={len(missing)}"]
    out = os.path.join(EV_DIR, "SUMMARY.md")
    with open(out, "w", encoding="utf-8") as f:
        f.write("\n".join(lines) + "\n")
    print(f"markers={len(MARKERS)} resolved={resolved} "
          f"unresolved={len(rows) - resolved} fileline_missing={len(missing)} -> {out}")
    return 1 if missing else 0


if __name__ == "__main__":
    sys.exit(main())
