"""warnloop apply — process WARN TSV against draft Go files."""

from __future__ import annotations

import csv
import shutil
import subprocess
from pathlib import Path

from .handlers import (
    apply_complex,
    apply_deadcode,
    apply_gofmt,
    apply_noimport,
    apply_pkgname,
    apply_typecast,
    gofmt_l_clean,
    resolve_path,
)

HANDLERS = {
    "GOFMT": lambda path, content, note, write: apply_gofmt(path, content, write),
    "PKGNAME": lambda path, content, note, write: apply_pkgname(content, note),
    "NOIMPORT": lambda path, content, note, write: apply_noimport(content, note),
    "DEADCODE": lambda path, content, note, write: apply_deadcode(content, note),
    "TYPECAST": lambda path, content, note, write: apply_typecast(content, note),
    "COMPLEX": lambda path, content, note, write: apply_complex(content, note),
}


def read_warns(path: Path) -> list[tuple[str, str, str]]:
    rows: list[tuple[str, str, str]] = []
    with path.open(encoding="utf-8", newline="") as f:
        reader = csv.reader(f, delimiter="\t")
        for row in reader:
            if not row or all(not c.strip() for c in row):
                continue
            if row[0].strip().lower() == "file" and len(row) >= 2 and row[1].strip().lower() == "category":
                continue
            while len(row) < 3:
                row.append("")
            rows.append((row[0].strip(), row[1].strip().upper(), row[2].strip()))
    return rows


def process_warn(
    drafts_dir: Path,
    file_field: str,
    category: str,
    note: str,
    *,
    write: bool,
) -> tuple[str, str, str, str]:
    """Return (file, category, action, detail)."""
    category = category.upper()
    path = resolve_path(drafts_dir, file_field)
    file_out = str(path)

    if category not in HANDLERS:
        return file_out, category, "DEFER", f"unknown category: {category}"

    if not path.is_file():
        return file_out, category, "FAIL", "draft file not found"

    try:
        content = path.read_text(encoding="utf-8")
    except OSError as e:
        return file_out, category, "FAIL", str(e)

    handler = HANDLERS[category]
    try:
        new_content, action, detail = handler(path, content, note, write)
    except Exception as e:  # noqa: BLE001 — top-level CLI boundary
        return file_out, category, "FAIL", f"handler error: {e}"

    if action != "APPLIED" or new_content is None:
        return file_out, category, action, detail

    if new_content == content and category != "GOFMT":
        return file_out, category, "APPLIED", detail

    if not write:
        return file_out, category, "APPLIED", detail + " (dry-run)"

    bak = path.with_suffix(path.suffix + ".bak")
    try:
        shutil.copy2(path, bak)
        if category == "GOFMT":
            # apply_gofmt already wrote and formatted
            ok, msg = gofmt_l_clean(path)
            if not ok:
                shutil.copy2(bak, path)
                return file_out, category, "FAIL", msg
            return file_out, category, "APPLIED", detail
        path.write_text(new_content, encoding="utf-8")
        r = subprocess.run(["gofmt", "-w", str(path)], capture_output=True, text=True)
        if r.returncode != 0:
            shutil.copy2(bak, path)
            return file_out, category, "FAIL", (r.stderr or r.stdout or "gofmt -w failed").strip()
        ok, msg = gofmt_l_clean(path)
        if not ok:
            shutil.copy2(bak, path)
            return file_out, category, "FAIL", msg
        return file_out, category, "APPLIED", detail
    except OSError as e:
        return file_out, category, "FAIL", str(e)


def run_apply(warns_path: Path, drafts_dir: Path, result_path: Path, *, write: bool) -> int:
    warns = read_warns(warns_path)
    results: list[tuple[str, str, str, str]] = []
    for file_field, category, note in warns:
        results.append(process_warn(drafts_dir, file_field, category, note, write=write))

    result_path.parent.mkdir(parents=True, exist_ok=True)
    with result_path.open("w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["file", "category", "action", "detail"])
        for row in results:
            w.writerow(row)
    return 0