import os, sys, tempfile
from pathlib import Path
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import parity_gate as pg

assert pg.gate({"a600","9c01|ack"}, {"9c01|ack"}) == ["a600"]
assert pg.gate(set(), {"9c01|ack"}) == []
LOG = """2026-12-26T22:24:17.001 INFO framelog sid=1 n=2 op=0xa6 dir=tx origin=synth mode=gate发 clientInterface(b801) (7B)
2026-12-26T22:24:17.001 INFO framelog     a6 00 8c 02 00 00 00
"""
EMPTY = "2026-12-26T22:24:17.002 INFO framelog sid=1 n=3 op=0x03 dir=rx origin=unknown mode=gate收包原文 (4B)\n2026-12-26T22:24:17.002 INFO framelog     b8 01 c3 0c\n"
with tempfile.TemporaryDirectory() as t:
    p = Path(t)/"f.log"; p.write_text(LOG)
    assert pg.main(["--run","x","--log",str(p)]) == 1
    p.write_text(EMPTY)
    assert pg.main(["--run","x","--log",str(p)]) == 1
print("parity_gate_test OK")
