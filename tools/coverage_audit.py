#!/usr/bin/env python3
"""ORIG decompiled-vs-Go coverage audit: TSV + missing queue + summary (stdlib only)."""
from __future__ import annotations

import argparse
import os
import re
import sys
from collections import Counter, defaultdict

GO_FUNC = re.compile(r"^func\s+(?:\([^)]*\)\s*)?([A-Za-z_][A-Za-z0-9_]*)\s*\(", re.M)
FUNC_SUFFIX = re.compile(r"\.func\d+(?:\.\d+)*$")


def canonical_func(func_part: str) -> str:
    name = func_part
    while True:
        m = FUNC_SUFFIX.search(name)
        if not m:
            break
        name = name[: m.start()]
    return name


def parse_c_filename(filename: str) -> tuple[str, str] | None:
    if not filename.endswith(".c") or "--" not in filename:
        return None
    base = filename[:-2]
    module, func_part = base.split("--", 1)
    return module, canonical_func(func_part)


def snake_to_pascal(s: str) -> str:
    return "".join(p[:1].upper() + p[1:] if p else "" for p in s.split("_"))


def name_variants(func: str) -> list[str]:
    out: set[str] = set()
    candidates = [func]
    if "." in func:
        candidates.append(func.split(".")[-1])
    for n in candidates:
        if not n:
            continue
        out.add(n)
        if "_" in n:
            out.add(snake_to_pascal(n))
        for sep_in, sep_out in (("-", "_"), ("_", "-")):
            if sep_in in n:
                out.add(n.replace(sep_in, sep_out))
        if n[0].islower():
            out.add(n[0].upper() + n[1:])
        if n[0].isupper():
            out.add(n[0].lower() + n[1:])
    return sorted(out, key=len, reverse=True)


def is_selfcheck_row(module: str, func: str) -> bool:
    return module == "selfcheck"


def should_exclude_from_main(module: str, func: str, include_selfcheck: bool) -> bool:
    if include_selfcheck:
        return False
    return is_selfcheck_row(module, func)


def build_go_func_index(src_root: str) -> dict[str, list[tuple[str, int]]]:
    idx: dict[str, list[tuple[str, int]]] = defaultdict(list)
    for dirpath, _, files in os.walk(src_root):
        for fn in files:
            if not fn.endswith(".go") or fn.endswith("_test.go"):
                continue
            path = os.path.join(dirpath, fn)
            try:
                text = open(path, encoding="utf-8", errors="replace").read()
            except OSError:
                continue
            for m in GO_FUNC.finditer(text):
                line = text.count("\n", 0, m.start()) + 1
                rel = os.path.relpath(path, src_root)
                idx[m.group(1)].append((rel, line))
    return idx


def module_go_files(src_root: str, module: str) -> list[str]:
    hits: list[str] = []
    internal_pkg = os.path.join(src_root, "internal", module)
    for dirpath, _, files in os.walk(src_root):
        for fn in files:
            if not fn.endswith(".go") or fn.endswith("_test.go"):
                continue
            path = os.path.join(dirpath, fn)
            rel = os.path.relpath(path, src_root).replace("\\", "/")
            in_pkg = (
                path.startswith(internal_pkg + os.sep)
                or f"/internal/{module}/" in f"/{rel}/"
                or fn.startswith(module + "_")
                or fn == module + ".go"
            )
            if in_pkg:
                hits.append(path)
    return hits


def file_cache(paths: list[str]) -> dict[str, str]:
    cache: dict[str, str] = {}
    for p in paths:
        try:
            cache[p] = open(p, encoding="utf-8", errors="replace").read()
        except OSError:
            cache[p] = ""
    return cache


def find_coverage(
    module: str,
    func: str,
    go_idx: dict[str, list[tuple[str, int]]],
    mod_files: list[str],
    mod_text: dict[str, str],
    src_root: str,
) -> tuple[str, str]:
    mod_rel = {os.path.relpath(p, src_root).replace("\\", "/") for p in mod_files}
    for variant in name_variants(func):
        hits = go_idx.get(variant)
        if hits:
            in_mod = [h for h in hits if h[0].replace("\\", "/") in mod_rel]
            rel, line = (in_mod or hits)[0]
            return "COVERED", f"{rel}:{line}"
    for variant in name_variants(func):
        if len(variant) < 2:
            continue
        pat = re.compile(r"\b" + re.escape(variant) + r"\b")
        for path in mod_files:
            text = mod_text.get(path, "")
            if pat.search(text):
                rel = os.path.relpath(path, src_root)
                line = 1
                for i, line_text in enumerate(text.splitlines(), 1):
                    if pat.search(line_text):
                        line = i
                        break
                return "PARTIAL", f"{rel}:{line}"
    return "MISSING", ""


def enumerate_decompiled(extract_dir: str) -> dict[tuple[str, str], list[str]]:
    """Map (module, canonical_func) -> list of absolute .c paths."""
    groups: dict[tuple[str, str], list[str]] = defaultdict(list)
    for fn in os.listdir(extract_dir):
        parsed = parse_c_filename(fn)
        if not parsed:
            continue
        module, func = parsed
        groups[(module, func)].append(os.path.join(extract_dir, fn))
    for key in groups:
        groups[key].sort()
    return groups


def pick_queue_path(paths: list[str], module: str, func: str) -> str:
    exact = f"{module}--{func}.c"
    for p in paths:
        if os.path.basename(p) == exact:
            return p
    return paths[0]


def write_coverage_tsv(
    path: str,
    rows: list[tuple[str, str, str, str]],
) -> None:
    with open(path, "w", encoding="utf-8") as f:
        f.write("module\tfunc\tstatus\tgo_evidence\n")
        for row in rows:
            f.write("\t".join(row) + "\n")


def write_queue(path: str, queue_paths: list[str]) -> None:
    with open(path, "w", encoding="utf-8") as f:
        for p in queue_paths:
            f.write(p + "\n")


def write_summary(
    path: str,
    main_rows: list[tuple[str, str, str, str]],
    sc_rows: list[tuple[str, str, str, str]],
    include_selfcheck: bool,
) -> None:
    def stats(rows: list[tuple[str, str, str, str]]):
        c = Counter(r[2] for r in rows)
        total = len(rows)
        covered = c.get("COVERED", 0)
        partial = c.get("PARTIAL", 0)
        missing = c.get("MISSING", 0)
        pct = (100.0 * covered / total) if total else 0.0
        return total, covered, partial, missing, pct

    total, covered, partial, missing, pct = stats(main_rows)
    lines = [
        "# ORIG coverage audit summary",
        "",
        "## Main corpus (selfcheck excluded)"
        if not include_selfcheck
        else "## Full corpus (includes selfcheck)",
        "",
        f"| metric | value |",
        f"|---|---|",
        f"| total functions | {total} |",
        f"| COVERED | {covered} |",
        f"| PARTIAL | {partial} |",
        f"| MISSING | {missing} |",
        f"| coverage % (COVERED/total) | {pct:.2f}% |",
        "",
    ]
    assert covered + partial + missing == total
    miss_by_mod = Counter(r[0] for r in main_rows if r[2] == "MISSING")
    lines += ["## MISSING by module (top 20)", ""]
    for mod, n in miss_by_mod.most_common(20):
        lines.append(f"- `{mod}`: {n}")
    lines.append("")

    if not include_selfcheck and sc_rows:
        st, sc, sp, sm, spct = stats(sc_rows)
        lines += [
            "## Selfcheck / infrastructure (excluded from main queue)",
            "",
            f"| metric | value |",
            f"|---|---|",
            f"| total | {st} |",
            f"| COVERED | {sc} |",
            f"| PARTIAL | {sp} |",
            f"| MISSING | {sm} |",
            f"| coverage % | {spct:.2f}% |",
            "",
        ]
        assert sc + sp + sm == st

    with open(path, "w", encoding="utf-8") as f:
        f.write("\n".join(lines))


def main() -> int:
    ap = argparse.ArgumentParser(description="ORIG decompiled vs Go coverage audit")
    ap.add_argument("--extract", required=True, help="extract/decompiled directory")
    ap.add_argument("--src", required=True, help="Go src root")
    ap.add_argument("--out", required=True, help="output directory")
    ap.add_argument(
        "--include-selfcheck",
        action="store_true",
        default=False,
        help="include selfcheck--* in main totals and queue",
    )
    args = ap.parse_args()

    extract_dir = os.path.abspath(args.extract)
    src_root = os.path.abspath(args.src)
    out_dir = os.path.abspath(args.out)
    os.makedirs(out_dir, exist_ok=True)

    groups = enumerate_decompiled(extract_dir)
    go_idx = build_go_func_index(src_root)
    mod_file_cache: dict[str, list[str]] = {}

    all_rows: list[tuple[str, str, str, str]] = []
    for (module, func), paths in sorted(groups.items()):
        if module not in mod_file_cache:
            mod_file_cache[module] = module_go_files(src_root, module)
        mod_files = mod_file_cache[module]
        mod_text = file_cache(mod_files)
        status, evidence = find_coverage(module, func, go_idx, mod_files, mod_text, src_root)
        all_rows.append((module, func, status, evidence))

    main_rows = [
        r
        for r in all_rows
        if not should_exclude_from_main(r[0], r[1], args.include_selfcheck)
    ]
    sc_rows = [r for r in all_rows if is_selfcheck_row(r[0], r[1])]

    queue_paths: list[str] = []
    for (module, func), paths in sorted(groups.items()):
        if should_exclude_from_main(module, func, args.include_selfcheck):
            continue
        row = next((r for r in all_rows if r[0] == module and r[1] == func), None)
        if row and row[2] == "MISSING":
            queue_paths.append(pick_queue_path(paths, module, func))

    write_coverage_tsv(os.path.join(out_dir, "coverage.tsv"), all_rows)
    write_queue(os.path.join(out_dir, "queue-missing.txt"), queue_paths)
    summary_rows = all_rows if args.include_selfcheck else main_rows
    write_summary(
        os.path.join(out_dir, "summary.md"),
        summary_rows,
        sc_rows if not args.include_selfcheck else [],
        args.include_selfcheck,
    )
    return 0


if __name__ == "__main__":
    sys.exit(main())