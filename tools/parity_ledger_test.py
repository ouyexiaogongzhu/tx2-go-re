import json, subprocess, sys, tempfile, os
from pathlib import Path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import parity_ledger as pl

def write(tmp, proto, doms=None):
    (Path(tmp)/"protocol.json").write_text(json.dumps(proto))
    if doms is not None:
        (Path(tmp)/"docs").mkdir(exist_ok=True)
        (Path(tmp)/"docs"/"orig-parity-domains.json").write_text(json.dumps(doms))

PROTO = {"families": {"uplink": [{"key":"0001|6","dir":"up","count_recorded":4,"class":"other:onBaseAppPacket","handler":"src/x.go:1","status":"inferred"}],
                      "downlink": [{"key":"a600","dir":"down","count_recorded":3,"class":"unknown","handler":"","status":"inferred"}]}}
DOMS = {"schema":"orig-parity-domains-v1","families":{
  "0001|6":{"domain":"world","feature":"enter","evidence":"src:src/x.go:1"},
  "a600":{"domain":"npc_quest","feature":"npc dialog","evidence":"golden:a600"}}}
with tempfile.TemporaryDirectory() as t:
    write(t, PROTO, DOMS)
    fams = pl.load_families(Path(t)); doms = pl.load_domains(Path(t)/"docs"/"orig-parity-domains.json")
    rows = pl.build_rows(fams, doms)
    assert [r["domain"] for r in rows] == ["world","npc_quest"], rows
    assert pl.validate(rows, fams, doms) == []
    # unclassified + unknown-no-evidence + stale + dup
    d2 = {"schema":"orig-parity-domains-v1","families":{"stale": {"domain":"world","feature":"x","evidence":"src:x"}}}
    rows2 = pl.build_rows(fams, d2)
    probs = pl.validate(rows2, fams, d2)
    assert "UNCLASSIFIED 0001|6" in probs and "UNCLASSIFIED a600" in probs and "STALE_KEY stale" in probs, probs
    d3 = {"schema":"orig-parity-domains-v1","families":{"0001|6":{"domain":"world","feature":"e","evidence":"src:x"},"a600":{"domain":"unknown","feature":"","evidence":""}}}
    probs3 = pl.validate(pl.build_rows(fams, d3), fams, d3)
    assert "UNKNOWN_NO_EVIDENCE a600" in probs3, probs3
    # dup key in protocol -> DUP_KEY
    proto_dup = {"families": {"uplink": [], "downlink": [PROTO["families"]["downlink"][0], PROTO["families"]["downlink"][0]]}}
    fd = pl.load_families(Path(t))  # unchanged real file
    doms_d = {"schema":"orig-parity-domains-v1","families":{"a600":{"domain":"npc_quest","feature":"d","evidence":"golden:a600"}}}
    assert "DUP_KEY a600" in pl.validate(pl.build_rows(proto_dup["families"]["downlink"], doms_d), proto_dup["families"]["downlink"], doms_d)
    # main --check: clean domains -> 0; bad domains -> 1; missing domains file -> 1 (no traceback)
    write(t, PROTO, DOMS)
    assert pl.main(["--repo", t, "--check"]) == 0
    write(t, PROTO, d2)
    assert pl.main(["--repo", t, "--check"]) == 1
    os.unlink(Path(t)/"docs"/"orig-parity-domains.json")
    assert pl.main(["--repo", t, "--check"]) == 1
# real repo pins
repo = Path(__file__).resolve().parent.parent
fams = pl.load_families(repo)
assert len([f for f in fams if f["dir"]=="up"]) == 36 and len([f for f in fams if f["dir"]=="down"]) == 145
print("parity_ledger_test OK")
