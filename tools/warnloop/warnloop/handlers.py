"""Per-category WARN handlers. Each returns (new_content | None, action, detail)."""

from __future__ import annotations

import re
import subprocess
from pathlib import Path
from typing import Literal

Action = Literal["APPLIED", "DEFER", "FAIL"]

SAFE_STDLIB = frozenset({"fmt", "strings", "strconv"})


def resolve_path(drafts_dir: Path, file_field: str) -> Path:
    p = Path(file_field)
    if p.is_absolute():
        return p
    return drafts_dir / file_field


def apply_gofmt(path: Path, content: str, write: bool) -> tuple[str | None, Action, str]:
    if write:
        path.write_text(content, encoding="utf-8")
        r = subprocess.run(["gofmt", "-w", str(path)], capture_output=True, text=True)
        if r.returncode != 0:
            return None, "FAIL", (r.stderr or r.stdout or "gofmt -w failed").strip()
        new = path.read_text(encoding="utf-8")
        return new, "APPLIED", "gofmt -w"
    r = subprocess.run(["gofmt"], input=content, capture_output=True, text=True)
    if r.returncode != 0:
        return None, "FAIL", (r.stderr or r.stdout or "gofmt failed").strip()
    return r.stdout, "APPLIED", "gofmt (dry-run)"


def apply_pkgname(content: str, note: str) -> tuple[str | None, Action, str]:
    target = note.strip()
    if not target:
        return None, "DEFER", "empty package target in note"
    if not re.match(r"^[a-zA-Z_][a-zA-Z0-9_]*$", target):
        return None, "DEFER", f"unsafe package name: {target!r}"
    m = re.search(r"^package\s+(\w+)\s*$", content, re.MULTILINE)
    if not m:
        if re.search(r"^package\s+\S", content, re.MULTILINE):
            return None, "DEFER", "unrecognized package declaration form"
        new = f"package {target}\n\n{content}"
        return new, "APPLIED", f"prepended package {target}"
    if m.group(1) == target:
        return content, "APPLIED", f"already package {target}"
    new = re.sub(r"^package\s+\w+\s*$", f"package {target}", content, count=1, flags=re.MULTILINE)
    return new, "APPLIED", f"package -> {target}"


def _stdlib_from_note(note: str) -> str | None:
    note_l = note.lower()
    for pkg in ("fmt", "strings", "strconv"):
        if pkg in note_l:
            return pkg
    return None


def apply_noimport(content: str, note: str) -> tuple[str | None, Action, str]:
    pkg = _stdlib_from_note(note)
    if not pkg or pkg not in SAFE_STDLIB:
        return None, "DEFER", f"not in safe stdlib set ({', '.join(sorted(SAFE_STDLIB))})"
    if re.search(rf'"{pkg}"', content):
        return content, "APPLIED", f"import {pkg} already present"

    import_line = f'import "{pkg}"\n'
    import_block = re.search(r"^import\s*\(", content, re.MULTILINE)
    if import_block:
        start = import_block.end()
        close = content.find(")", start)
        if close == -1:
            return None, "FAIL", "unclosed import ("
        inner = content[start:close]
        if pkg in inner:
            return content, "APPLIED", f"import {pkg} already present"
        insert = f'\t"{pkg}"\n'
        new = content[:close] + insert + content[close:]
        return new, "APPLIED", f"added {pkg} to import block"

    single = re.search(r'^import\s+"[^"]+"\s*$', content, re.MULTILINE)
    if single:
        # Convert single import to grouped and add pkg if needed.
        line = single.group(0)
        existing = re.search(r'"([^"]+)"', line)
        if existing and existing.group(1) == pkg:
            return content, "APPLIED", f"import {pkg} already present"
        pkg_m = re.search(r"^package\s+(\w+)\s*$", content, re.MULTILINE)
        if not pkg_m:
            return None, "FAIL", "no package declaration"
        rest = content[single.end() :]
        if existing:
            other = existing.group(1)
            block = f'import (\n\t"{other}"\n\t"{pkg}"\n)\n'
            new = content[: single.start()] + block + rest.lstrip("\n")
            return new, "APPLIED", f"grouped imports and added {pkg}"
        return None, "FAIL", "unexpected import line"

    pkg_m = re.search(r"^package\s+\w+\s*\n", content, re.MULTILINE)
    if not pkg_m:
        return None, "FAIL", "no package declaration"
    insert_at = pkg_m.end()
    new = content[:insert_at] + "\n" + import_line + content[insert_at:]
    return new, "APPLIED", f"added import {pkg}"


def apply_deadcode(content: str, note: str) -> tuple[str | None, Action, str]:
    lines = content.splitlines(keepends=True)
    removed = 0
    i = 0
    while i < len(lines) - 1:
        line = lines[i]
        stripped = line.strip()
        if stripped.startswith("return") and not stripped.endswith("{"):
            j = i + 1
            while j < len(lines) and not lines[j].strip():
                j += 1
            if j >= len(lines):
                break
            next_stripped = lines[j].strip()
            if next_stripped in ("}", "case", "default") or next_stripped.startswith("case "):
                i += 1
                continue
            if next_stripped.startswith("func ") or next_stripped.startswith("}"):
                i += 1
                continue
            del lines[j]
            removed += 1
            continue
        i += 1
    if removed == 0:
        return None, "DEFER", "no safe adjacent statement after return"
    return "".join(lines), "APPLIED", f"removed {removed} line(s) after return"


def apply_typecast(content: str, note: str) -> tuple[str | None, Action, str]:
    note = note.strip()
    for sep in ("=>", "->", "→"):
        if sep in note:
            old, new = (p.strip() for p in note.split(sep, 1))
            if not old or not new:
                return None, "DEFER", f"invalid typecast note split by {sep!r}"
            if old not in content:
                return None, "DEFER", f"pattern not found: {old!r}"
            return content.replace(old, new, 1), "APPLIED", f"replaced {old!r} -> {new!r}"
    return None, "DEFER", "typecast note must use old => new (or ->)"


def apply_complex(content: str, note: str) -> tuple[str | None, Action, str]:
    return None, "DEFER", note.strip() or "COMPLEX"


def gofmt_l_clean(path: Path) -> tuple[bool, str]:
    r = subprocess.run(["gofmt", "-l", str(path)], capture_output=True, text=True)
    if r.returncode != 0:
        return False, (r.stderr or r.stdout or "gofmt -l failed").strip()
    out = (r.stdout or "").strip()
    if out:
        return False, f"still needs format: {out}"
    return True, "gofmt -l ok"