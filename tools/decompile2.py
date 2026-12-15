#!/usr/bin/env python3
# zword decompile round 2: config + store (tw2server.exe), miniclient (tw2mini.exe), remotedb (tw2dbmgr.exe)
import subprocess, json, os, sys

ROOT = '/home/vincent/rea-work/tx2-go-re'
ZW = '/home/vincent/bin/zword'
STORE = ROOT + '/.zword'
BIDS = {
    'tw2server': 'be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45',
    'tw2mini':   '4f96ff563d89cd5f4d1ecb72ee23117c3573405afc8344d87d7b1dba6f84f9f7',
    'tw2dbmgr':  'dc674ec4f7d9195c193798fdc56943a89c09fe7646e7093a868087de68845a3f',
}
JOBS = [
    ('tw2server', 'config',     'config'),
    ('tw2server', 'store',      'store'),
    ('tw2mini',   'miniclient', 'miniclient'),
    ('tw2dbmgr',  'remotedb',   'remotedb'),
]

os.makedirs(ROOT + '/extract/decompiled', exist_ok=True)
log = open(ROOT + '/extract/decompile2-configstore.log', 'w')
log.write('# config+store+miniclient+remotedb decompile job log (zword 0.2.2, round 2)\n')
counts = {}
fails = []
for binname, pkg, pref in JOBS:
    bid = BIDS[binname]
    syms = [l.strip() for l in open(f'{ROOT}/extract/symbols-{binname}.txt')
            if l.strip().startswith(f'tx2/internal/{pkg}.')]
    n = 0
    for s in syms:
        short = s[len(f'tx2/internal/{pkg}.'):]
        fn = short.replace('(*', '').replace(')', '').replace('*', '')
        out = f'{ROOT}/extract/decompiled/{pref}--{fn}.c'
        r = subprocess.run([ZW, 'decompile', '--store', STORE, bid, s],
                           capture_output=True, text=True, timeout=120)
        try:
            d = json.loads(r.stdout)
        except Exception:
            fails.append((s, 'parse:' + r.stdout[:80]))
            continue
        pseudo = d.get('pseudocode') or (d.get('decompilation') or {}).get('pseudocode')
        if d.get('status') == 'not_found' or not pseudo:
            fails.append((s, d.get('status', '?')))
            continue
        with open(out, 'w') as f:
            f.write(r.stdout)
        n += 1
    counts[pref] = (n, len(syms))
    log.write(f'{pref}: {n}/{len(syms)} decompiled from {binname}.exe (binary_id {bid[:12]}...)\n')
    print(f'{pref}: {n}/{len(syms)}')
    sys.stdout.flush()

log.write('\nfailures:\n')
for s, why in fails:
    log.write(f'  {s}: {why}\n')
log.write('CONFIGSTORE_DECOMPILE_DONE\n')
log.close()
print(json.dumps({'counts': counts, 'fails': len(fails)}))