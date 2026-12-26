#!/usr/bin/env python3
"""family_parity_test.py — self-check for family_parity.parse_down.

Synthetic framelog: one 9c01 ack (golden family), one a6 downlink frame
(the 30b456d crash shape, prefix4 key a600), one truncated block (unknown
skip), plus an rx frame that must be ignored.
"""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from family_parity import parse_down

LOG = """2026-12-26T22:24:17.000 INFO framelog sid=1 n=1 op=0x9c01(ack) ctr=0 dir=tx origin=synth mode=gate发 clientInterface(b801) (15B)
2026-12-26T22:24:17.000 INFO framelog     9c 01 2e c9 7e c9 ca 05 00 00 f3 02 00 00 01
2026-12-26T22:24:17.001 INFO framelog sid=1 n=2 op=0xa6 dir=tx origin=synth mode=gate发 clientInterface(b801) (7B)
2026-12-26T22:24:17.001 INFO framelog     a6 00 8c 02 00 00 00
2026-12-26T22:24:17.002 INFO framelog sid=1 n=3 op=0x03 dir=rx origin=unknown mode=gate收包原文 (4B)
2026-12-26T22:24:17.002 INFO framelog     b8 01 c3 0c
2026-12-26T22:24:17.003 INFO framelog sid=1 n=4 op=0x99 dir=tx origin=synth mode=gate发 clientInterface(b801) (8B)
2026-12-26T22:24:17.003 INFO framelog     aa 00 00 00 00
"""

fams, skipped = parse_down(LOG.splitlines(True))
assert fams == {"9c01|ack": [1, "2026-12-26T22:24:17.000"],
                "a600": [1, "2026-12-26T22:24:17.001"]}, fams
assert skipped == 1, skipped
print("family_parity_test OK: keys %s, skipped=%d" % (sorted(fams), skipped))
