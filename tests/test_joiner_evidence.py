"""T3 Step 2.5 — joiner dual-source evidence rule counterexample tests (rev6).

Feeds single-side candidates (client hex only / ORIG file:line only / go
anchor only) and asserts the output level never exceeds `inferred`.
`verified` requires BOTH sides plus a mechanically reproduced semantic check
(W1 joiner_check items). Also pins the known bad case: the b801-ghost-14B
phantom frame (down b801, key=0, mis-sent BuildClientInterface 0x05) must be
rejected by the classifier and never mapped to a legit family (e.g. 0x05
resetEntities). Rule lives in tools/recon/w3_joiner_map.py until phase 2
ports it into capture-joiner.py (sole-writer: W2 owns that file this wave).
"""
import sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(REPO / "tools" / "recon"))

from w3_joiner_map import classify_frame, evidence_level  # noqa: E402


def _c(ref="re/CLIENT-WIRE-CHEATSHEET.md:20"):
    return [{"ref": ref, "kind": "client-msg-table", "strength": "exact"}]


def _o(ref="protocol--BuildCreateBasePlayer.c"):
    return [{"ref": ref, "kind": "orig-corpus-builder", "strength": "exact"}]


class TestJoinerRejectsSingleSourceMapping:
    def test_client_only_is_inferred(self):
        assert evidence_level(_c(), [], reproduced=False) == "inferred"

    def test_orig_only_is_inferred(self):
        assert evidence_level([], _o(), reproduced=False) == "inferred"

    def test_client_only_never_verified(self):
        assert evidence_level(_c(), [], reproduced=True) != "verified"

    def test_orig_only_never_verified(self):
        assert evidence_level([], _o(), reproduced=True) != "verified"

    def test_reproduced_flag_without_evidence_is_no_match(self):
        # a claimed reproduction cannot substitute for missing side evidence
        assert evidence_level([], [], reproduced=True) == "no_match"

    def test_dual_source_unreproduced_capped_inferred(self):
        # semantics not re-reproduced → must NOT self-promote to verified
        assert evidence_level(_c(), _o(), reproduced=False) == "inferred"

    def test_dual_source_reproduced_is_verified(self):
        assert evidence_level(_c(), _o(), reproduced=True) == "verified"


class TestJoinerRejectsGhost14B:
    # protocol.json defects[0]: [b8 01][key=00000000][05][00 01 00 00 00 00 00]
    GHOST = "b8010000000005000100000000 00".replace(" ", "")

    def test_ghost_downlink_rejected(self):
        fam, why = classify_frame(self.GHOST, "down")
        assert fam is None
        assert "ghost" in why

    def test_ghost_never_maps_to_reset_entities(self):
        # inner 0x05 must not leak through as the 0x05 resetEntities family
        fam, _ = classify_frame(self.GHOST, "down")
        assert fam != "0005"

    def test_ghost_fabricated_key_rejected_even_uplink(self):
        fam, why = classify_frame(self.GHOST, "up")
        assert fam is None
        assert "key=0" in why

    def test_legit_downlink_still_classified(self):
        fam, _ = classify_frame("000500", "down")
        assert fam == "0005"

    def test_legit_ack_still_classified(self):
        fam, _ = classify_frame("9c01" + "01000000" + "02000000" + "0a000000" + "01", "down")
        assert fam == "9c01|ack"
