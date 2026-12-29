#!/usr/bin/env python3
"""Table-driven tests for obs_diag (OBS-L3). Run: python3 tools/obs_diag_test.py"""
import json
import os
import sys
import unittest

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import obs_diag as od


def ev(pkg, test=None, action="pass", out=None, elapsed=None):
    e = {"Action": action, "Package": pkg, "Time": "2026-12-26T00:00:00Z"}
    if test:
        e["Test"] = test
    if out is not None:
        e["Output"] = out
    if elapsed is not None:
        e["Elapsed"] = elapsed
    return json.dumps(e)


def run_cases(lines, meta=None):
    return od.analyze(lines, meta or {})


class TestObsDiag(unittest.TestCase):
    def test_table_statuses(self):
        """Table: stream shape -> expected verdict + status field."""
        cases = [
            # (name, lines, meta, verdict, extra_fn)
            ("all_pass", [
                ev("p/a", "TestA", "run"), ev("p/a", "TestA", "pass", elapsed=0.1),
                ev("p/b", "TestB", "run"), ev("p/b", "TestB", "pass", elapsed=0.2),
                ev("p/a", None, "pass", elapsed=0.4),
                ev("p/b", None, "pass", elapsed=0.5),
            ], {}, "PASS", None),
            ("single_fail", [
                ev("p/a", "TestA", "run"),
                ev("p/a", "TestA", "output", "    a_test.go:10: want [3 1 2], got [1 2 3]"),
                ev("p/a", "TestA", "fail", elapsed=0.3),
                ev("p/a", None, "fail", elapsed=0.4),
            ], {}, "FAIL", None),
            ("zero_samples", [
                ev("p/empty", None, "output", "testing: warning: no tests to run"),
                ev("p/empty", None, "pass", elapsed=0.01),
            ], {}, "NOT_RUN", None),
            ("missing_evidence_fail", [
                ev("p/a", "TestBoom", "run"),
                ev("p/a", "TestBoom", "output", "    b_test.go:5: boom"),
                ev("p/a", "TestBoom", "fail", elapsed=0.1),
                ev("p/a", None, "fail", elapsed=0.2),
            ], {}, "FAIL", None),
            ("skip_is_na", [
                ev("p/a", "TestS", "run"), ev("p/a", "TestS", "skip"),
                ev("p/a", None, "pass", elapsed=0.1),
            ], {}, "PASS", None),
            ("pending_run_no_terminal", [
                ev("p/a", "TestP", "run"),
            ], {}, "PENDING", None),
            ("blocked_build", [
                ev("p/c", None, "build-output", "# p/c\n"),
                ev("p/c", None, "build-fail"),
            ], {}, "BLOCKED", None),
            ("empty_stream", [], {}, "NOT_RUN", None),
        ]
        for name, lines, meta, verdict, extra in cases:
            with self.subTest(case=name):
                r = run_cases(lines, meta)
                self.assertEqual(r["verdict"], verdict, r)
                if extra:
                    extra(self, r)

    def test_first_diff_forms(self):
        """Table: output phrasing -> expected/actual extraction."""
        cases = [
            ("want_got", ["    t.go:10: loop mismatch: want [3 1 2], got [1 2 3]"],
             "[3 1 2]", "[1 2 3]"),
            ("testify", ["Error:       Not equal: ", "expected: 5", "actual  : 7"],
             "5", "7"),
            ("expected_actual_lines", ["expected: alpha", "actual: beta"],
             "alpha", "beta"),
            ("eq_want", ["    g.go:346: empty_npcs: insertion-sort branch = false, want true"],
             "true", "false"),
        ]
        for name, outs, want_exp, want_act in cases:
            with self.subTest(form=name):
                lines = [ev("p", "TestX", "run")] + \
                        [ev("p", "TestX", "output", o) for o in outs] + \
                        [ev("p", "TestX", "fail"), ev("p", None, "fail")]
                r = run_cases(lines)
                self.assertEqual(r["verdict"], "FAIL")
                fd = r["failures"][0]["first_diff"]
                self.assertEqual(fd["status"], "OK")
                self.assertEqual(fd["expected"], want_exp)
                self.assertEqual(fd["actual"], want_act)

    def test_fail_and_unknown_coexist(self):
        """Proven FAIL with evidence is kept alongside UNKNOWN-diff FAIL + BLOCKED."""
        lines = (
            [ev("p1", "TestDiff", "run"),
             ev("p1", "TestDiff", "output", "    d.go:9: expected 3, actual 4"),
             ev("p1", "TestDiff", "fail"),
             ev("p1", None, "fail"),
             ev("p2", "TestNoEv", "run"),
             ev("p2", "TestNoEv", "output", "    n.go:2: boom"),
             ev("p2", "TestNoEv", "fail"),
             ev("p2", None, "fail"),
             ev("p3", None, "build-output", "# p3\n"),
             ev("p3", None, "build-fail")]
        )
        r = run_cases(lines)
        self.assertEqual(r["verdict"], "FAIL")  # UNKNOWN must not mask proven FAIL
        names = [f["test"] for f in r["failures"]]
        self.assertEqual(names, ["TestDiff", "TestNoEv"])
        self.assertEqual(r["failures"][0]["first_diff"]["status"], "OK")
        self.assertEqual(r["failures"][1]["first_diff"]["status"], "UNKNOWN")
        self.assertIn({"pkg": "p2", "test": "TestNoEv"}, r["missing_evidence"])
        self.assertEqual(r["blocked"][0]["pkg"], "p3")
        text = od.render_text(r, 0)
        self.assertIn("TestDiff", text)
        self.assertIn("BLOCKED", text)
        self.assertIn("UNKNOWN", text)

    def test_expected_reject_counts_pass(self):
        lines = [ev("p", "TestDenyBadPacket", "run"),
                 ev("p", "TestDenyBadPacket", "output", "    x.go:3: rejected as designed"),
                 ev("p", "TestDenyBadPacket", "fail"),
                 ev("p", None, "fail")]
        r = run_cases(lines)
        self.assertEqual(r["verdict"], "PASS")
        self.assertEqual(r["counts"]["expect_reject"], 1)
        text = od.render_text(r, 0)
        self.assertIn("expect-reject", text)
        # metadata-tagged variant
        r2 = run_cases(lines, {"expected_reject": ["TestDenyBadPacket"]})
        self.assertEqual(r2["verdict"], "PASS")

    def test_f1_evidenced_diff_beats_reject_name(self):
        """F1 audit repro: deny-named test failing with a want/got diff is a real FAIL."""
        lines = [ev("p", "TestShopRejectsOversizedStack", "run"),
                 ev("p", "TestShopRejectsOversizedStack", "output",
                    "    stack_test.go:88: inventory count mismatch: want 5 got 6"),
                 ev("p", "TestShopRejectsOversizedStack", "fail"),
                 ev("p", None, "fail")]
        r = run_cases(lines)
        self.assertEqual(r["verdict"], "FAIL")
        self.assertEqual(r["counts"]["fail"], 1)
        self.assertEqual(r["counts"]["expect_reject"], 0)
        self.assertEqual(r["failures"][0]["first_diff"]["expected"], "5")
        self.assertEqual(r["failures"][0]["first_diff"]["actual"], "6")
        # metadata expected_reject list is not a catch-all either
        r2 = run_cases(lines, {"expected_reject": ["TestShopRejectsOversizedStack"]})
        self.assertEqual(r2["verdict"], "FAIL")
        self.assertEqual(r2["counts"]["fail"], 1)

    def test_f1_reject_name_without_output_evidence_is_fail(self):
        """F1: reject name but output shows no rejection — uncertain, stays FAIL."""
        lines = [ev("p", "TestDenyBadPacket", "run"),
                 ev("p", "TestDenyBadPacket", "output", "    x.go:3: nil map access"),
                 ev("p", "TestDenyBadPacket", "fail"),
                 ev("p", None, "fail")]
        r = run_cases(lines)
        self.assertEqual(r["verdict"], "FAIL")
        self.assertEqual(r["counts"]["fail"], 1)
        self.assertEqual(r["counts"]["expect_reject"], 0)
        self.assertTrue(any("unconfirmed" in t for t in r["failures"][0]["tags"]))

    def test_known_regression_tag(self):
        lines = [ev("p", "TestCheckBoatsLoopBodyGolden", "run"),
                 ev("p", "TestCheckBoatsLoopBodyGolden", "output",
                    "    boats_test.go:57: want 3 boats, got 2"),
                 ev("p", "TestCheckBoatsLoopBodyGolden", "fail"),
                 ev("p", None, "fail")]
        r = run_cases(lines, {"known_fail": ["TestCheckBoatsLoopBodyGolden"]})
        self.assertTrue(any("known-regression" in t for t in r["failures"][0]["tags"]))
        self.assertEqual(r["known_regression"], ["TestCheckBoatsLoopBodyGolden"])
        text = od.render_text(r, 0)
        self.assertIn("known-regression", text)
        self.assertIn("baseline red", text)

    def test_subtest_path(self):
        lines = [ev("p", "TestTop", "run"), ev("p", "TestTop/sub1", "run"),
                 ev("p", "TestTop/sub1", "output", "    s.go:4: want 1, got 2"),
                 ev("p", "TestTop/sub1", "fail"),
                 ev("p", None, "fail")]
        r = run_cases(lines)
        self.assertEqual(r["counts"]["subtests"], 1)
        self.assertEqual(r["failures"][0]["test"], "TestTop/sub1")

    def test_size_cap(self):
        lines = [ev("big", "TestHuge", "run")]
        for i in range(2000):
            lines.append(ev("big", "TestHuge", "output",
                            "    h.go:%d: expected very_long_value_%d_xxx, actual other_%d" % (i, i, i)))
        lines += [ev("big", "TestHuge", "fail"), ev("big", None, "fail")]
        r = run_cases(lines)
        text, lv, tr = od.cap_fit(r, 5120)
        self.assertLessEqual(len(text.encode()), 5120)
        self.assertGreater(len(text.encode()), 0)
        r2 = run_cases(lines)
        self.assertEqual(r2["verdict"], "FAIL")   # verdict survives truncation
        self.assertEqual(r2["counts"]["fail"], 1)  # counts survive truncation

    def test_pass_size_target(self):
        lines = []
        for i in range(8):
            lines += [ev("pkg%d" % i, "TestT%d" % i, "run"),
                      ev("pkg%d" % i, "TestT%d" % i, "pass"),
                      ev("pkg%d" % i, None, "pass")]
        r = run_cases(lines)
        text = od.render_text(r, 0)
        self.assertLessEqual(len(text.encode()), 3072)
        self.assertNotIn("FAIL", text)
        self.assertIn("verdict: PASS", text)

    def test_sanitize(self):
        lines = [ev("p", "TestSec", "run"),
                 ev("p", "TestSec", "output",
                    "    s.go:8: connect password=hunter2 token=abcdef1234 key=deadbeefdeadbeefdeadbeefdeadbeef path=/home/vincent/secret/x_test.go:3"),
                 ev("p", "TestSec", "output", "    s.go:9: small hex ok 0x1f4 digest a1b2c3d4e5f6a7b8a1b2c3d4e5f6a7b8 end"),
                 ev("p", "TestSec", "fail"), ev("p", None, "fail")]
        r = run_cases(lines)
        text = od.render_text(r, 0)
        self.assertNotIn("hunter2", text)
        self.assertNotIn("abcdef1234", text)
        self.assertNotIn("/home/vincent", text)
        self.assertIn("<HOME>", text)
        self.assertIn("<HEX>", text)
        self.assertIn("0x1f4", text)  # small hex preserved for golden diffs
        self.assertIn("key=<redacted>", text)

    def test_json_stable_mode(self):
        lines = [ev("p", "TestA", "run"), ev("p", "TestA", "output",
                 "    a.go:1: want x, got y"), ev("p", "TestA", "fail"),
                 ev("p", None, "fail")]
        r1 = run_cases(lines, {"run_id": "r1", "commit": "abc"})
        r2 = run_cases(lines, {"run_id": "r1", "commit": "abc"})
        j1 = json.dumps(r1, sort_keys=True, separators=(",", ":"))
        j2 = json.dumps(r2, sort_keys=True, separators=(",", ":"))
        self.assertEqual(j1, j2)                      # byte-stable
        parsed = json.loads(j1)
        self.assertEqual(parsed["verdict"], "FAIL")   # valid JSON with verdict
        self.assertEqual(parsed["schema"], od.SCHEMA)

    def test_metadata_flags_merge(self):
        meta = {"run_id": "rid", "commit": "1292f89", "golden_sha": "g" * 64,
                "protocol_sha": "p" * 64}
        r = run_cases([], meta)
        self.assertEqual(r["run"]["commit"], "1292f89")
        self.assertEqual(r["run"]["golden_sha"], "g" * 64)
        self.assertEqual(r["caveats"], [])

    def test_cli_file_json_mode(self):
        lines = [ev("p", "TestA", "run"), ev("p", "TestA", "output",
                 "    a.go:1: want x, got y"), ev("p", "TestA", "fail"),
                 ev("p", None, "fail")]
        import tempfile
        with tempfile.NamedTemporaryFile("w", suffix=".jsonl", delete=False) as fh:
            fh.write("\n".join(lines))
            path = fh.name
        try:
            rc = od.main(["--json", "--run-id", "cli", "--max-bytes", "5120", path])
            self.assertEqual(rc, 0)
        finally:
            os.unlink(path)


if __name__ == "__main__":
    unittest.main(verbosity=2)
