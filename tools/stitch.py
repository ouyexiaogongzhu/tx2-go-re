#!/usr/bin/env python3
"""stitch.py — GoReSym types JSON → src/internal/<pkg>/types.go + function stubs.

tx2 Go server recovery. Reads extract/types-<name>.json (GoReSym -t output),
emits per-package types.go with dedup, prefix stripping, cross-package imports.
Usage: python3 tools/stitch.py
"""
import json, os, re, sys
from collections import defaultdict

ROOT = '/home/vincent/rea-work/tx2-go-re'
EXT = f'{ROOT}/extract'
SRC = f'{ROOT}/src'

# tx2 own packages (from zword symbol tx2/internal/*); stdlib excluded
TX2_PKGS = {
    'protocol', 'server', 'store', 'config', 'aoi', 'boatdata', 'itemdata',
    'skilldata', 'questdata', 'guidenpc', 'worldclock', 'itemrepair', 'actcode',
    'cluster', 'proxy', 'console', 'mapdata', 'npcdata', 'log', 'util', 'util2',
    'version', 'db', 'model', 'entity', 'item', 'skill', 'quest', 'npc', 'map',
}

def main():
    # merge types from all binaries (same module, dedup by name)
    types = {}  # fullname -> reconstructed
    pkg_funcs = defaultdict(set)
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
            if base not in TX2_PKGS:
                continue
            rec = t.get('Reconstructed', '')
            if not rec:
                continue
            # prefer longest (most fields) reconstruction
            key = f'{base}.{typ}'
            if key not in types or len(rec) > len(types[key]):
                types[key] = rec
        for f in d.get('Functions', d.get('Funcs', [])) or []:
            pass  # funcs handled from symbols files below

    # function stubs from symbol dumps
    stubs = defaultdict(list)
    for fn in sorted(os.listdir(EXT)):
        if not fn.startswith('symbols-') or not fn.endswith('.txt'):
            continue
        name = fn[8:-4]
        for line in open(f'{EXT}/{fn}'):
            line = line.strip()
            if not line: continue
            # tx2/internal/protocol.BuildLoginReply or tx2/internal/server.(*Server).AoiEnter
            m = re.match(r'tx2/internal/([a-z0-9]+)/(.+)', line)
            if not m: continue
            pkg, sym = m.groups()
            if pkg not in TX2_PKGS: continue
            stubs[pkg].append((name, sym))

    os.makedirs(f'{SRC}/internal', exist_ok=True)
    total_t = total_s = 0
    for pkg in sorted(TX2_PKGS):
        pdir = f'{SRC}/internal/{pkg}'
        os.makedirs(pdir, exist_ok=True)
        # types.go
        ptypes = {k: v for k, v in types.items() if k.startswith(pkg + '.')}
        if ptypes:
            out = [f'// Code generated from GoReSym type recovery. DO NOT EDIT TYPES BY HAND.\npackage {pkg}\n']
            seen = set()
            for key, rec in sorted(ptypes.items()):
                _, _, typ = key.rpartition('.')
                if typ in seen: continue
                seen.add(typ)
                # strip leading pkg. on type name; keep cross-pkg refs (imported)
                rec = re.sub(rf'^type {re.escape(pkg)}\.', 'type ', rec)
                out.append(rec + '\n')
            open(f'{pdir}/types.go', 'w').write('\n'.join(out))
            total_t += len(seen)
        # stubs.go
        pk_stubs = stubs.get(pkg, [])
        if pk_stubs:
            out = [f'// Function stubs from zword symbol recovery. Bodies: recovered per-package.\npackage {pkg}\n']
            seen = set()
            for src, sym in sorted(set(pk_stubs)):
                if sym in seen: continue
                seen.add(sym)
                # (*Server).AoiEnter -> (s *Server) AoiEnter; plain BuildX -> BuildX
                m2 = re.match(r'\(\*(\w+)\)\.(\w+)(.*)', sym)
                if m2:
                    rcv, fn, rest = m2.groups()
                    out.append(f'// recovered from {src}: tx2/internal/{pkg}.{sym}\nfunc (s *{rcv}) {fn}{rest or "()"} {{ panic("recovered: todo {sym}") }}\n')
                else:
                    fn = sym.split('.')[0]
                    out.append(f'// recovered from {src}: tx2/internal/{pkg}.{sym}\nfunc {fn}() {{ panic("recovered: todo {sym}") }}\n')
            open(f'{pdir}/stubs.go', 'w').write('\n'.join(out))
            total_s += len(seen)
        print(f'{pkg}: {len(seen)} stubs, {len(seen and ptypes or {})} types')
    print(f'TOTAL: {total_t} types, {total_s} stubs')

if __name__ == '__main__':
    main()