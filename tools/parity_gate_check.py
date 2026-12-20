#!/usr/bin/env python3
"""Regression check: fresh parity.json (from tools/parity_diff.py) vs docs/parity.json baseline.

Usage: python3 parity_gate_check.py BASELINE.json FRESH.json
Gate: orig_total must be unchanged; matched and parity_metric must not drop.
go_total drift only WARNs (graph DB re-indexing shifts it; not a code regression).
Exit 0 = pass, non-zero = regression.
"""
import json
import sys


def main() -> int:
    baseline_path, fresh_path = sys.argv[1], sys.argv[2]
    b = json.load(open(baseline_path))['stats']
    f = json.load(open(fresh_path))['stats']
    checks = [
        ('orig_total',    b['orig_total'],    f['orig_total'],    'eq'),
        ('matched',       b['matched'],       f['matched'],       'ge'),
        ('parity_metric', b['parity_metric'], f['parity_metric'], 'ge'),
    ]
    bad = []
    for name, bv, fv, mode in checks:
        ok = (fv == bv) if mode == 'eq' else (fv >= bv)
        if not ok:
            bad.append(name)
        print(f'parity {name:<14} baseline={bv:<8} fresh={fv:<8} '
              + ('OK' if ok else 'REGRESSION'))
    gt = 'OK' if f['go_total'] == b['go_total'] else 'WARN(drift, not gated)'
    print(f'parity {"go_total":<14} baseline={b["go_total"]:<8} fresh={f["go_total"]:<8} {gt}')
    if bad:
        print(f'parity regression vs {baseline_path}: {",".join(bad)}')
        return 1
    return 0


if __name__ == '__main__':
    sys.exit(main())
