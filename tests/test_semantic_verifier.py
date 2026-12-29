"""W6 Step 1.5 tests: semantic verifier three-source gate.

Key invariant (Global Constraint 5): a candidate with only ONE evidence end
(probe-only / traffic-only / ORIG-only) must stay `inferred`, never upgraded.

Run: python3 -m pytest tests/test_semantic_verifier.py -q
Negative control (must FAIL; not committed — scratch copy, see
reports/w6-prep-20261229/report.md): point SEMANTIC_VERIFIER_PATH at a copy
whose decide() GC5 gate is broken.
"""
import importlib.util
import json
import os
import sys
from pathlib import Path

import pytest

REPO = Path(__file__).resolve().parents[1]
_VPATH = Path(os.environ.get(
    "SEMANTIC_VERIFIER_PATH",
    str(REPO / "tools" / "verify" / "semantic_verifier.py")))
_spec = importlib.util.spec_from_file_location("semantic_verifier", _VPATH)
SV = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(SV)

sys.path.insert(0, str(REPO / "tools" / "probe"))
import orig_prober as OP  # noqa: E402


@pytest.fixture(scope="module")
def ctx():
    prot = OP.load_protocol()
    frames, _ = SV.load_frames()
    return dict(prot_by_key=OP.protocol_samples(prot), frames=frames,
                frames_path=None, probe_records=[])


@pytest.fixture(scope="module")
def fams():
    return {f["id"]: f for f in SV.load_candidates()["families"]}


def probe_record(fam_fid, response_hex):
    return dict(run_id="t-1", case_id="t-case", family=fam_fid,
                channel="probe_msg", port=32201, request_hex="",
                keys={}, hold=True, status="sent", response_hex=response_hex)


# ------------------------------------------------- single-source rejections (GC5)

class TestSemanticVerifierRejectsSingleSource:
    """Each single-source candidate must stay inferred."""

    def _verdict(self, fam, ctx):
        return SV.verify_family(fam, ctx)

    def test_probe_only_stays_inferred(self, fams, ctx):
        # id=2-like synthetic: probe end present, traffic+orig absent
        fam = dict(id=999, msg_id="0x08", name="probe-only-synthetic",
                   direction="s2c", level="inferred", orig_evidence="無",
                   reproduced=[])
        rec = probe_record("msg_0008_space_data", "0008005d01000000000000000000000001000000")
        c = dict(ctx, probe_records=[rec], frames=None, prot_by_key={})
        r = self._verdict(fam, c)
        assert r["sources"] == {"probe": True, "traffic": False, "orig": False}
        assert r["verdict"] == "inferred"

    def test_traffic_only_stays_inferred(self, fams, ctx):
        # real spaceData family: protocol.json sample exists, probe+orig stripped
        fam = dict(fams[9], id=998, level="inferred", orig_evidence="無", reproduced=[])
        r = self._verdict(fam, dict(ctx, probe_records=[]))
        assert r["sources"]["traffic"] is True
        assert r["sources"]["probe"] is False and r["sources"]["orig"] is False
        assert r["verdict"] == "inferred"

    def test_orig_only_stays_inferred(self, fams, ctx):
        # real ORIG corpus ref present, probe+traffic stripped
        fam = dict(fams[9], id=997, level="inferred")
        c = dict(ctx, probe_records=[], prot_by_key={}, frames=None)
        r = self._verdict(fam, c)
        assert r["sources"]["orig"] is True
        assert r["sources"]["probe"] is False and r["sources"]["traffic"] is False
        assert r["verdict"] == "inferred"

    def test_two_of_three_stays_inferred(self, fams, ctx):
        fam = dict(fams[9], id=996, level="inferred")
        rec = probe_record("msg_0008_space_data", "0008005d01000000000000000000000001000000")
        c = dict(ctx, probe_records=[rec], frames=None, prot_by_key={})
        r = self._verdict(fam, c)
        assert r["sources"]["probe"] and r["sources"]["orig"]
        assert not r["sources"]["traffic"]
        assert r["verdict"] == "inferred"

    def test_decide_unit_single_sources(self):
        for src in ({"probe": True, "traffic": False, "orig": False},
                    {"probe": False, "traffic": True, "orig": False},
                    {"probe": False, "traffic": False, "orig": True},
                    {"probe": True, "traffic": True, "orig": False},
                    {"probe": True, "traffic": False, "orig": True},
                    {"probe": False, "traffic": True, "orig": True}):
            assert SV.decide("inferred", src, True, []) == "inferred"


# ------------------------------------------------- positive path (all three)

class TestAllThreeSourcesUpgrade:
    def test_all_three_present_verified(self, fams, ctx):
        # spaceData: traffic = protocol.json sample, orig = exact corpus ref,
        # probe = synthetic record whose response decodes under the layout
        sample = None
        for _, it in ctx["prot_by_key"].get("0008", []):
            if it.get("sample_hex"):
                sample = it["sample_hex"]
                break
        assert sample, "protocol.json 0008 sample missing"
        fam = dict(fams[9], level="inferred")
        rec = probe_record("msg_0008_space_data", sample)
        r = SV.verify_family(fam, dict(ctx, probe_records=[rec]))
        assert r["sources"] == {"probe": True, "traffic": True, "orig": True}
        assert r["consistent"] is True
        assert r["verdict"] == "verified"

    def test_inconsistent_probe_response_not_verified(self, fams, ctx):
        fam = dict(fams[9], level="inferred")
        rec = probe_record("msg_0008_space_data", "000801")  # truncated body
        r = SV.verify_family(fam, dict(ctx, probe_records=[rec]))
        assert r["sources"]["probe"] is True and r["consistent"] is False
        assert r["verdict"] == "inferred"

    def test_staged_verified_carried(self, fams, ctx):
        r = SV.verify_family(fams[66], ctx)
        assert r["staged"] == "verified" and r["verdict"] == "verified"


# ------------------------------------------------- b801-ghost-14B guards (Step 2)

class TestGhost14BGuards:
    LIVE_DEFECT = "b801000000000500010000000000"          # 14B ghost op05 sid=45535
    POS_31B = "b801ba853d8a0200c0c5440000803f000097c300"  # golden 31B position head 02 00
    MOV_BD = "b801ba853d8abd001000000000830a80024b004b"   # bd 00 10 movement head

    def test_down_b801_rejected(self):
        assert SV.classify_frame(self.LIVE_DEFECT, "down")[0] == "ghost-rejected"

    def test_key0_uplink_rejected(self):
        assert SV.classify_frame(self.LIVE_DEFECT, "up")[0] == "ghost-rejected"

    def test_31b_position_frame_not_ie_split(self):
        lab, why = SV.classify_frame(self.POS_31B, "up")
        assert lab == "opaque-movement"
        assert "no IE split" in why

    def test_bd0010_movement_head_opaque(self):
        assert SV.classify_frame(self.MOV_BD, "up")[0] == "opaque-movement"

    def test_golden_has_zero_ghosts(self, ctx):
        assert ctx["frames"] is not None, "golden frames.json missing"
        ghosts = [fr for fr in ctx["frames"]
                  if SV.classify_frame(fr.get("hex", ""), fr.get("dir", ""))[0] == "ghost-rejected"]
        assert ghosts == [], "golden corpus must contain zero ghost frames"


# ------------------------------------------------- HOLD-honest verify-all

class TestVerifyAllHonest:
    def test_empty_probe_records_not_run(self, tmp_path):
        empty = tmp_path / "probe_records"
        empty.mkdir()
        ctx = SV.build_ctx([str(empty)])
        assert len(ctx["probe_records"]) == 0
        lines = SV.verify_all_lines(0)
        assert "verdict=NOT_RUN" in lines[0]
        assert "candidates=0" in lines[0]
