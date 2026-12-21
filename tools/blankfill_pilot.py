#!/usr/bin/env python3
"""blankfill step2 pilot (2026-12-21): fresh-store zword re-decompile of a few
blank/defer-only candidates; compare pseudocode vs corpus to test if bypassing
the cached artifacts upgrades anything."""
import json, subprocess, sys, time, os

ROOT = "/home/vincent/rea-work/tx2-go-re"
ZW = "/home/vincent/bin/zword"
STORE = ROOT + "/.zword-bf"
BINDIR = "/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin"

EXES = {
    'be8c745082d1': BINDIR + '/tw2server.exe',
    '4f96ff563d89': BINDIR + '/tw2mini.exe',
    'dc674ec4f7d9': BINDIR + '/tw2dbmgr.exe',
    '0186d91ffcb5': BINDIR + '/tw2cluster.exe',
    '2d0e429c58b9': BINDIR + '/tw2team.exe',
    'a4d92ab02817': BINDIR + '/tw2game.exe',
    'b83b202eda30': BINDIR + '/tw2gate.exe',
    '810abbd67171': BINDIR + '/tw2map.exe',
}

def load_rows():
    rows = []
    for line in open(ROOT + '/re/blank-pseudo-inventory.tsv'):
        if line.startswith('#') or line.startswith('file\t'):
            continue
        f = line.rstrip('\n').split('\t')
        rows.append(dict(zip(['file','func_name','address','class','pseudo_len','n_sub','analysis_status','ir_status','binary_id'], f)))
    return rows

def decompile(exe, func, budget_ms=600000, timeout=900):
    r = subprocess.run([ZW, 'decompile', '--store', STORE,
                        '--budget-ms', str(budget_ms), exe, func],
                       capture_output=True, text=True, timeout=timeout)
    try:
        return json.loads(r.stdout), r.stderr[-500:]
    except Exception:
        return {'status': 'parse_error', 'raw': r.stdout[:300]}, r.stderr[-500:]

def main():
    rows = load_rows()
    cands = []
    # 1 blank from tw2dbmgr, 1 blank from tw2server, 2 defer-only (aoi tw2server, remotedb tw2dbmgr)
    want = [('blank', 'dc674ec4f7d9', 'remotedb'), ('blank', 'be8c745082d1', 'server'),
            ('defer-only', 'dc674ec4f7d9', 'remotedb'), ('defer-only', 'be8c745082d1', 'aoi')]
    for cls, bid, grp in want:
        for r in rows:
            if r['class'] == cls and r['binary_id'].startswith(bid) and r['file'].split('--')[0] == grp:
                cands.append(r)
                break
    print('pilot candidates:')
    for r in cands:
        print(' ', r['file'], r['func_name'], r['address'], r['class'])

    for r in cands:
        exe = EXES[r['binary_id'][:12]]
        t0 = time.time()
        try:
            d, err = decompile(exe, r['address'])
        except Exception as e:
            print(r['file'], 'EXC', e); continue
        dt = time.time() - t0
        status = d.get('status')
        pseudo = d.get('pseudocode') or (d.get('decompilation') or {}).get('pseudocode') or ''
        old_len = int(r['pseudo_len'])
        print(f"{r['file']}: status={status} new_len={len(pseudo)} old_len={old_len} ir={ (d.get('decompilation') or {}).get('ir_status') } dt={dt:.0f}s")
        if pseudo and len(pseudo) != old_len:
            outp = ROOT + '/re/blankfill-pilot/' + r['file'] + '.new.c'
            os.makedirs(os.path.dirname(outp), exist_ok=True)
            json.dump(d, open(outp, 'w'), indent=1)
            print('  saved', outp)
        sys.stdout.flush()

if __name__ == '__main__':
    main()
