#!/usr/bin/env python3
"""protocol_family_test.py — self-test for tools/protocol_family.py.

Debt fix 2026-12-27: hex input longer than 4 digits (e.g. 123456) used to be
silently truncated; it must now be rejected with a non-zero exit, while a
normal opcode like 0xa6 still exits 0.

Run: python3 tools/protocol_family_test.py
"""
import subprocess
import sys
from pathlib import Path

TOOL = Path(__file__).resolve().parent / "protocol_family.py"
REPO = TOOL.parent.parent


def run(arg):
    return subprocess.run([sys.executable, str(TOOL), arg],
                          capture_output=True, text=True, cwd=str(REPO))


def main():
    bad = run("123456")
    assert bad.returncode != 0, \
        "123456 should exit non-zero, got 0 (stdout=%r)" % bad.stdout
    assert "invalid opcode" in bad.stderr + bad.stdout, \
        "rejection should mention invalid opcode, got %r" % (bad.stderr + bad.stdout)
    good = run("0xa6")
    assert good.returncode == 0, \
        "0xa6 should exit 0, got %d (stderr=%r)" % (good.returncode, good.stderr)
    assert "a6" in good.stdout.lower(), \
        "0xa6 should print a family report, got %r" % good.stdout
    print("protocol_family_test OK: 123456 rejected exit=%d, 0xa6 exit=0"
          % bad.returncode)


if __name__ == "__main__":
    main()
