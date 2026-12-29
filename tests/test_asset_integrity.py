#!/usr/bin/env python3
"""why: GC2 guard — capture/golden/ and the mainline protocol.json are
read-only for every WP. This test fails if any hash drifts from the baseline
recorded by `p0_recon.py asset-integrity` (tools/recon/p0_state/asset_baseline.json).
"""
import hashlib
import json
import unittest
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
BASELINE = REPO / "tools" / "recon" / "p0_state" / "asset_baseline.json"


def sha256(path):
    h = hashlib.sha256()
    with open(path, "rb") as f:
        for chunk in iter(lambda: f.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def current_hashes():
    files = {}
    for p in sorted((REPO / "capture" / "golden").rglob("*")):
        if p.is_file():
            files[str(p.relative_to(REPO))] = sha256(p)
    files["protocol.json"] = sha256(REPO / "protocol.json")
    return files


class TestAssetIntegrity(unittest.TestCase):
    def test_golden_and_registry_unchanged(self):
        self.assertTrue(BASELINE.exists(),
                        "asset baseline missing — run: python3 "
                        "tools/recon/p0_recon.py asset-integrity")
        base = json.loads(BASELINE.read_text())["files"]
        cur = current_hashes()
        modified = sorted(k for k in cur
                          if k in base and cur[k] != base[k])
        removed = sorted(k for k in base if k not in cur)
        self.assertEqual(modified, [],
                         "GC2 violation — protected assets modified: %s"
                         % modified[:5])
        self.assertEqual(removed, [],
                         "GC2 violation — protected assets removed: %s"
                         % removed[:5])


if __name__ == "__main__":
    unittest.main()
