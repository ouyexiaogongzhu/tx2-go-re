#!/usr/bin/env python3
"""stitch3.py — GoReSym types → types.go + zword symbols → stubs.go, build-clean.

Fixes vs v2:
- closure suffixes (.funcN, .N) sanitized/deduped
- stubs deduped by generated func name (per receiver)
- types.go: same-pkg prefix stripped from field refs; cross-pkg refs get imports
"""
import json, os, re
from collections import defaultdict

ROOT = '/home/vincent/rea-work/tx2-go-re'
EXT = f'{ROOT}/extract'
SRC = f'{ROOT}/src'

pkgs = set()
sym_by_pkg = defaultdict(list)
for fn in sorted(os.listdir(EXT)):
    if not fn.startswith('symbols-') or not fn.endswith('.txt'):
        continue
    binary = fn[8:-4]
    for line in open(f'{EXT}/{fn}'):
        m = re.match(r'tx2/internal/([a-z0-9]+)\.(.+)', line.strip())
        if m:
            pkgs.add(m.group(1))
            sym_by_pkg[m.group(1)].append((binary, m.group(2)))

types = {}
for fn in sorted(os.listdir(EXT)):
    if not fn.startswith('types-') or not fn.endswith('.json'):
        continue
    try:
        d = json.load(open(f'{EXT}/{fn}'))
    except Exception:
        continue
    for t in d.get('Types', []):
        name = t.get('Str', '')
        if not name or '.' not in name:
            continue
        pkg, _, typ = name.rpartition('.')
        base = pkg.split('/')[0]
        if base not in pkgs or not t.get('Reconstructed'):
            continue
        key = f'{base}.{typ}'
        if key not in types or len(t['Reconstructed']) > len(types[key]):
            types[key] = t['Reconstructed']

os.makedirs(f'{SRC}/internal', exist_ok=True)

def sanitize(fn):
    # strip closure suffixes: .func1, .1, .fm1 etc.
    fn = re.sub(r'\.(func\d+|\d+|fm\d+)$', '', fn)
    fn = re.sub(r'[^\w]', '_', fn)
    return fn or 'todo'

total_t = total_s = 0
for pkg in sorted(pkgs):
    pdir = f'{SRC}/internal/{pkg}'
    os.makedirs(pdir, exist_ok=True)

    # ---- types.go ----
    ptypes = {k: v for k, v in types.items() if k.startswith(pkg + '.')}
    imports = set()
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
            # same-pkg refs: strip prefix; cross-pkg tx2 refs: collect for import
            rec = rec.replace(f'{pkg}.', '')
            for ref in re.findall(r'\b([a-z][a-z0-9]+)\.[A-Z]', rec):
                if ref in pkgs and ref != pkg:
                    imports.add(ref)
            out.append(rec + '\n')
        if imports:
            imp = 'import (\n' + ''.join(f'\t"{p}"\n' for p in [f'tx2/internal/{i}' for i in sorted(imports)]) + ')\n'
            # blank imports to avoid unused errors until bodies use them
            imp = imp.replace('"', '_ "\tx2/internal/', 0)  # noop keep simple
            out.insert(1, 'import (\n' + ''.join(f'\t_ "tx2/internal/{i}"\n' for i in sorted(imports)) + ')\n')
        open(f'{pdir}/types.go', 'w').write('\n'.join(out))
        n_t = len(seen)

    # ---- stubs.go ----
    plist = sym_by_pkg.get(pkg, [])
    n_s = 0
    if plist:
        out = [f'// Function stubs recovered from zword sweep symbols.\npackage {pkg}\n']
        seen_m = set()  # (receiver, name)
        seen_f = set()  # name
        for src, sym in sorted(set(plist)):
            m2 = re.match(r'\(\*(\w+)\)\.(.+)', sym)
            if m2:
                rcv, rest = m2.groups()
                rest = re.sub(r'\.\d+$', '', rest)  # strip trailing closure idx
                if '.func' in rest:
                    rest = rest.split('.func')[0]
                fn = sanitize(rest.split('(')[0])
                if not fn or (rcv, fn) in seen_m:
                    continue
                seen_m.add((rcv, fn))
                out.append(f'// recovered from {src}: tx2/internal/{pkg}.{sym}\nfunc (s *{rcv}) {fn}() {{ panic("recovered: todo {pkg}.{sym}") }}\n')
                n_s += 1
            else:
                base = sym.split('.func')[0]
                fn = sanitize(base)
                if not fn or fn in seen_f:
                    continue
                seen_f.add(fn)
                out.append(f'// recovered from {src}: tx2/internal/{pkg}.{sym}\nfunc {fn}() {{ panic("recovered: todo {pkg}.{sym}") }}\n')
                n_s += 1
        open(f'{pdir}/stubs.go', 'w').write('\n'.join(out))

    total_t += n_t
    total_s += n_s

print(f'TOTAL: {total_t} types, {total_s} stubs across {len(pkgs)} packages')