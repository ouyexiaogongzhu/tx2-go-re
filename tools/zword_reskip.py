#!/usr/bin/env python3
"""Task H: re-name + re-decompile the 656 raw-C (unnamed) zword decompiles.

Phase 1: index all named functions across the 14 binaries in .zword store.
Phase 2: match each unnamed extract/decompiled/*.c (raw C text) to a symbol via
         the C identifier mangling (non-alnum -> '_').
Phase 3: zword decompile <bid> <symbol> -> JSON, overwrite the .c file.
"""
import json, os, re, subprocess, sys, collections

ROOT = '/home/vincent/rea-work/tx2-go-re'
ZW = '/home/vincent/bin/zword'
STORE = ROOT + '/.zword'
DEC = ROOT + '/extract/decompiled'

BINS = {
 'tw2server': 'be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45',
 'tw2mini':   '4f96ff563d89cd5f4d1ecb72ee23117c3573405afc8344d87d7b1dba6f84f9f7',
 'tw2dbmgr':  'dc674ec4f7d9195c193798fdc56943a89c09fe7646e7093a868087de68845a3f',
 'tw2team':   '2d0e429c58b9ac6af0a426c4e691e3c8aa2cf48b5b9fdc8c96807aa43f7e0fcd',
 'tw2cluster':'0186d91ffcb5a40b41797dde0e2b6c9742750e528fb6f1673ebebdd623c5ecff',
 'tw2gm':     'd3e49a1c461e09ec3647c654a35b8fbbd768f6480db0f744c30444cfe4b5709f',
 'tw2game':   'a4d92ab02817b9a5606482cf6902894a81beac5fcb725cc9d57bcd4c87c32da7',
 'tw2chat':   '6abd659e17e5057229a5117b1f1ca03bed0c11c8c0b8284c2e4dbaa1c0130142',
 'tw2actcodeq':'6bbfb329c0be4fbabc4ccb842d23a8fe60e316f5051b9269985203e6dc36b3d6',
 'tw2native': '2f44ffeeb62d337c23bd5d8351c3bb69f8e26ef284672eb553fc9d6752ecc664',
 'tw2actcode':'c018eacd7f88f4b43eae90b3200a19a03c4f99b8d91f7ba86ea4e46a9252b398',
 'tw2map':    '810abbd671711ee299bfae6223c2b3c349b963cd29f238b30a09500e114a3199',
 'tw2ctl':    '4b2effb003abca073fee3ca879f80cc651e6763ca808222acdd88ebe49deaa0d',
 'tw2gate':   'b83b202eda30d59a3655ef3c599fa77760cdde338d6817335214a1cbab2eb27a',
}

def zw(args, timeout=180):
    r = subprocess.run([ZW] + args, capture_output=True, text=True, timeout=timeout)
    try:
        return json.loads(r.stdout)
    except Exception:
        return {'_raw': r.stdout[:200], '_err': r.stderr[:200]}

def mangle(name):
    return re.sub(r'[^A-Za-z0-9]', '_', name)

def build_index():
    idx = {}  # mangled -> (name, bid, binname)
    for binname, bid in BINS.items():
        off = 0
        while True:
            d = zw(['functions', '--store', STORE, bid, '--limit', '128', '--offset', str(off)])
            fns = d.get('functions', [])
            for f in fns:
                nm = f.get('name')
                if not nm:
                    continue
                m = mangle(nm)
                idx.setdefault(m, (nm, bid, binname))
            if d.get('next_offset') is None or not fns:
                break
            off = d['next_offset']
        print(f'indexed {binname}: cum {len(idx)}', flush=True)
    return idx

def c_ident(path):
    """first C function identifier defined in a raw-C decompile"""
    txt = open(path, errors='replace').read()
    for m in re.finditer(r'(?:uint64_t|void|int64_t|bool|char|uint8_t|int32_t|double|float) ([A-Za-z_][A-Za-z0-9_]*)\(', txt):
        return m.group(1)
    return None

def main():
    phase = sys.argv[1] if len(sys.argv) > 1 else 'all'
    files = sorted(f for f in os.listdir(DEC) if f.endswith('.c'))
    unnamed = []
    for f in files:
        p = os.path.join(DEC, f)
        with open(p, 'rb') as fh:
            if fh.read(1) != b'{':
                unnamed.append(f)
    print(f'total {len(files)}, unnamed raw-C {len(unnamed)}', flush=True)
    if phase == 'match':
        cache = ROOT + '/extract/reskip_index.json'
        if os.path.exists(cache) and '--rebuild' not in sys.argv:
            idx = json.load(open(cache))
        else:
            idx = build_index()
        json.dump(idx, open(ROOT + '/extract/reskip_index.json', 'w'))
        matches, unmatched = {}, []
        for f in unnamed:
            ident = c_ident(os.path.join(DEC, f))
            if ident and ident in idx:
                matches[f] = idx[ident]
                continue
            # fallback: filename stem -> index entry whose mangled name ends with it
            stem = f[:-2].split('--', 1)[-1]
            cands = [(nm, b, bn) for m, (nm, b, bn) in idx.items()
                     if m.endswith(stem.replace('*', '_').replace('(', '_').replace(')', ''))]
            if len(cands) == 1:
                matches[f] = cands[0]
            else:
                unmatched.append((f, ident))
        json.dump({'matches': matches, 'unmatched': unmatched},
                  open(ROOT + '/extract/reskip_matches.json', 'w'), indent=1)
        print(f'matched {len(matches)}, unmatched {len(unmatched)}', flush=True)
        for f, i in unmatched[:30]:
            print('UNMATCHED', f, i)
        return
    # phase decompile
    mm = json.load(open(ROOT + '/extract/reskip_matches.json'))
    matches = mm['matches']
    ok = fail = 0
    fails = []
    log = open(ROOT + '/extract/decompile7-reskip.log', 'w')
    for i, (f, (name, bid, binname)) in enumerate(sorted(matches.items())):
        p = os.path.join(DEC, f)
        d = zw(['decompile', '--store', STORE, bid, name], timeout=300)
        pseudo = d.get('pseudocode') or (d.get('decompilation') or {}).get('pseudocode')
        fn = (d.get('function') or {}).get('name')
        if fn and pseudo:
            with open(p, 'w') as fh:
                json.dump(d, fh)
            ok += 1
        else:
            fail += 1
            fails.append((f, name, d.get('status', d.get('_err', '?'))))
            log.write(f'FAIL {f} <- {name} [{binname}] {d.get("status","?")}\n')
        if (i + 1) % 50 == 0:
            print(f'{i+1}/{len(matches)} ok={ok} fail={fail}', flush=True)
    log.write(f'# done ok={ok} fail={fail}\n')
    log.close()
    print(f'DONE ok={ok} fail={fail}', flush=True)
    for x in fails[:40]:
        print('FAIL', x)

if __name__ == '__main__':
    main()
