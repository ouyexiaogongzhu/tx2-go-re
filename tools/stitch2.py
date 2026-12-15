#!/usr/bin/env python3
"""stitch.py v2 — GoReSym types JSON → src/internal/<pkg>/types.go + function stubs.

Whitelist derived from actual tx2/internal/* packages in symbols-*.txt.
Usage: python3 tools/stitch.py
"""
import json, os, re
from collections import defaultdict

ROOT = '/home/vincent/rea-work/tx2-go-re'
EXT = f'{ROOT}/extract'
SRC = f'{ROOT}/src'

# 1. derive package whitelist from symbol dumps
pkgs = set()
sym_by_pkg = defaultdict(list)  # pkg -> [(src_binary, sym)]
for fn in sorted(os.listdir(EXT)):
    if not fn.startswith('symbols-') or not fn.endswith('.txt'):
        continue
    binary = fn[8:-4]
    for line in open(f'{EXT}/{fn}'):
        line = line.strip()
        m = re.match(r'tx2/internal/([a-z0-9]+)\.(.+)', line)
        if m:
            pkgs.add(m.group(1))
            sym_by_pkg[m.group(1)].append((binary, m.group(2)))

print(f'packages from symbols: {len(pkgs)}')

# 2. merge types across binaries (longest reconstruction wins)
types = {}
empty_rec = defaultdict(int)
for fn in sorted(os.listdir(EXT)):
    if not fn.startswith('types-') or not fn.endswith('.json'):
        continue
    try:
        d = json.load(open(f'{EXT}/{fn}'))
    except Exception as e:
        print(f'skip {fn}: {e}'); continue
    for t in d.get('Types', []):
        name = t.get('Str', '')
        if not name or '.' not in name:
            continue
        pkg, _, typ = name.rpartition('.')
        base = pkg.split('/')[0]
        if base not in pkgs:
            continue
        rec = t.get('Reconstructed', '')
        if not rec:
            empty_rec[base] += 1
            continue
        key = f'{base}.{typ}'
        if key not in types or len(rec) > len(types[key]):
            types[key] = rec

# 3. emit
os.makedirs(f'{SRC}/internal', exist_ok=True)
total_t = total_s = 0
for pkg in sorted(pkgs):
    pdir = f'{SRC}/internal/{pkg}'
    os.makedirs(pdir, exist_ok=True)
    ptypes = {k: v for k, v in types.items() if k.startswith(pkg + '.')}
    n_t = 0
    if ptypes:
        out = [f'// Code generated from GoReSym type recovery (tw2106serverc-v1.1).\npackage {pkg}\n']
        seen = set()
        for key, rec in sorted(ptypes.items()):
            _, _, typ = key.rpartition('.')
            if typ in seen:
                continue
            seen.add(typ)
            rec = re.sub(rf'^type {re.escape(pkg)}\.', 'type ', rec)
            out.append(rec + '\n')
        open(f'{pdir}/types.go', 'w').write('\n'.join(out))
        n_t = len(seen)
    # stubs
    n_s = 0
    plist = sym_by_pkg.get(pkg, [])
    if plist:
        out = [f'// Function stubs recovered from zword sweep symbols. Bodies: per-package recovery.\npackage {pkg}\n']
        seen = set()
        for src, sym in sorted(set(plist)):
            if sym in seen:
                continue
            seen.add(sym)
            m2 = re.match(r'\(\*(\w+)\)\.(\w+)(.*)', sym)
            if m2:
                rcv, fn_, rest = m2.groups()
                out.append(f'// recovered from {src}: tx2/internal/{pkg}.{sym}\nfunc (s *{rcv}) {fn_}{rest or "()"} {{ panic("recovered: todo {sym}") }}\n')
            else:
                fn_ = sym.split('.')[0]
                out.append(f'// recovered from {src}: tx2/internal/{pkg}.{sym}\nfunc {fn_}() {{ panic("recovered: todo {sym}") }}\n')
        open(f'{pdir}/stubs.go', 'w').write('\n'.join(out))
        n_s = len(seen)
    total_t += n_t
    total_s += n_s
    miss = empty_rec.get(pkg, 0)
    print(f'{pkg}: {n_t} types, {n_s} stubs' + (f', {miss} empty-rec skipped' if miss else ''))

print(f'TOTAL: {total_t} types, {total_s} stubs across {len(pkgs)} packages')