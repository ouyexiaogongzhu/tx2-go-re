"""pytest coverage for all six WARN categories."""

from __future__ import annotations

import csv
import subprocess
import sys
from pathlib import Path

import pytest

# Package lives next to tests/
ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))

from warnloop.apply import process_warn, read_warns, run_apply  # noqa: E402
from warnloop.handlers import (  # noqa: E402
    apply_deadcode,
    apply_gofmt,
    apply_noimport,
    apply_pkgname,
    apply_typecast,
    gofmt_l_clean,
)
from warnloop.stats import run_stats  # noqa: E402

requires_gofmt = pytest.mark.skipif(
    subprocess.run(["which", "gofmt"], capture_output=True).returncode != 0,
    reason="gofmt not in PATH",
)


def test_pkgname_applied():
    src = "package wrong\n\nfunc main() {}\n"
    new, action, _ = apply_pkgname(src, "main")
    assert action == "APPLIED"
    assert new is not None
    assert new.startswith("package main\n")


def test_pkgname_prepend_missing():
    src = "\nfunc main() { fmt.Println(1) }\n"
    new, action, detail = apply_pkgname(src, "server")
    assert action == "APPLIED"
    assert new is not None
    assert new.startswith("package server\n\n")
    assert "prepended" in detail


def test_pkgname_defer_empty_note():
    src = "func main() {}\n"
    new, action, detail = apply_pkgname(src, "")
    assert new is None
    assert action == "DEFER"
    assert "empty package target" in detail


def test_noimport_applied():
    src = "package main\n\nfunc f() { fmt.Println(1) }\n"
    new, action, detail = apply_noimport(src, "missing fmt")
    assert action == "APPLIED"
    assert new is not None
    assert 'import "fmt"' in new
    assert "fmt" in detail


def test_noimport_defer_unsafe():
    src = "package main\n"
    new, action, detail = apply_noimport(src, "need encoding/json")
    assert new is None
    assert action == "DEFER"
    assert "safe stdlib" in detail


def test_deadcode_applied():
    src = "package main\n\nfunc f() int {\n\treturn 1\n\tx := 2\n\t_ = x\n}\n"
    new, action, detail = apply_deadcode(src, "")
    assert action == "APPLIED"
    assert new is not None
    assert "x := 2" not in new
    assert "removed" in detail


def test_typecast_applied():
    src = "package main\n\nvar x int = int32(3)\n"
    new, action, _ = apply_typecast(src, "int32(3) => int(3)")
    assert action == "APPLIED"
    assert new is not None
    assert "int(3)" in new
    assert "int32(3)" not in new


def test_complex_defer_via_apply(tmp_path: Path):
    go = tmp_path / "x.go"
    go.write_text("package main\n", encoding="utf-8")
    _, cat, action, detail = process_warn(
        tmp_path, "x.go", "COMPLEX", "needs human", write=False
    )
    assert cat == "COMPLEX"
    assert action == "DEFER"
    assert "human" in detail


@requires_gofmt
def test_gofmt_applied(tmp_path: Path):
    go = tmp_path / "badfmt.go"
    go.write_text("package main\nfunc main(){}\n", encoding="utf-8")
    content = go.read_text(encoding="utf-8")
    new, action, _ = apply_gofmt(go, content, write=True)
    assert action == "APPLIED"
    assert new is not None
    ok, _ = gofmt_l_clean(go)
    assert ok


@requires_gofmt
def test_apply_write_gofmt_l_passes(tmp_path: Path):
    go = tmp_path / "draft.go"
    go.write_text("package main\nfunc main(){\nreturn\n}\n", encoding="utf-8")
    warns = tmp_path / "warns.tsv"
    warns.write_text(f"{go.name}\tGOFMT\t\n", encoding="utf-8")
    result = tmp_path / "result.tsv"
    assert run_apply(warns, tmp_path, result, write=True) == 0
    assert go.with_suffix(".go.bak").is_file()
    ok, msg = gofmt_l_clean(go)
    assert ok, msg
    rows = list(csv.reader(result.read_text(encoding="utf-8").splitlines(), delimiter="\t"))
    assert rows[1][2] == "APPLIED"


@requires_gofmt
def test_integration_all_categories(tmp_path: Path):
    drafts = tmp_path / "drafts"
    drafts.mkdir()
    (drafts / "a.go").write_text("package old\n\nfunc main() {}\n", encoding="utf-8")
    (drafts / "b.go").write_text(
        "package main\n\nfunc f() { strings.Trim(\"a\",\"b\") }\n", encoding="utf-8"
    )
    (drafts / "c.go").write_text(
        "package main\n\nfunc g() int {\n\treturn 0\n\t_ = 1\n}\n", encoding="utf-8"
    )
    (drafts / "d.go").write_text("package main\n\nvar n = float64(1)\n", encoding="utf-8")
    (drafts / "e.go").write_text("package main\nfunc main(){\n}\n", encoding="utf-8")
    (drafts / "f.go").write_text("package main\n", encoding="utf-8")

    warns = tmp_path / "warns.tsv"
    warns.write_text(
        "\n".join(
            [
                "a.go\tPKGNAME\tmain",
                "b.go\tNOIMPORT\tneed strings",
                "c.go\tDEADCODE\t",
                "d.go\tTYPECAST\tfloat64(1) => int(1)",
                "e.go\tGOFMT\t",
                "f.go\tCOMPLEX\tlogic bug",
            ]
        )
        + "\n",
        encoding="utf-8",
    )
    result = tmp_path / "result.tsv"
    run_apply(warns, drafts, result, write=True)
    assert run_stats(result) == 0
    parsed = read_warns(warns)
    assert len(parsed) == 6