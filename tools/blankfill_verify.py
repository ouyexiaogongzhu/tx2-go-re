#!/usr/bin/env python3
"""blankfill step2b (2026-12-21): fresh-store zword re-decompile of N candidates
per binary; verify deterministic no-op across the whole corpus. Writes
re/blankfill-verify.tsv"""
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

def decompile(exe, addr, timeout=600):
    r = subprocess.run([ZW, 'decompile', '--store', STORE, '--budget-ms', '600000',
                        exe, addr], capture_output=True, text=True, timeout=timeout)
    try:
        return json.loads(r.stdout)
    except Exception:
        return {'status': 'parse_error'}

def main():
    per_bin = int(sys.argv[1]) if len(sys.argv) > 1 else 3
    rows = load_rows()
    cand = [r for r in rows if r['class'] in ('blank', 'defer-only')]
    bybin = {}
    for r in cand:
        bybin.setdefault(r['binary_id'][:12], []).append(r)
    out = open(ROOT + '/re/blankfill-verify.tsv', 'w')
    out.write("# fresh-store (.zword-bf) re-decompile no-op verification, budget-ms=600000\n")
    out.write("\t".join(['file','class','status','old_len','new_len','identical_stripped']) + "\n")
    n_same = n_diff = n_fail = 0
    for bid, rs in sorted(bybin.items()):
        exe = EXES.get(bid)
        if not exe or not os.path.exists(exe):
            print(bid, 'NO EXE'); continue
        picks = []
        for cls in ('blank', 'defer-only'):
            picks += [r for r in rs if r['class'] == cls][:per_bin]
        for r in picks:
            t0 = time.time()
            try:
                d = decompile(exe, r['address'])
            except Exception as e:
                out.write(f"{r['file']}\t{r['class']}\tEXC:{e}\t{r['pseudo_len']}\t\t\n")
                n_fail += 1
                continue
            new = (d.get('pseudocode') or (d.get('decompilation') or {}).get('pseudocode') or '')
            old_f = ROOT + '/extract/decompiled/' + r['file'] + '.c'
            old = json.load(open(old_f)).get('pseudocode') or ''
            same = new.strip() == old.strip()
            status = d.get('status')
            out.write(f"{r['file']}\t{r['class']}\t{status}\t{len(old.strip())}\t{len(new.strip())}\t{same}\n")
            if same: n_same += 1
            elif status in ('complete', 'partial'): n_diff += 1
            else: n_fail += 1
            print(f"{bid} {r['file']}: {status} same={same} dt={time.time()-t0:.0f}s")
            sys.stdout.flush()
    out.close()
    print(f"SAME={n_same} DIFF={n_diff} FAIL={n_fail}")

if __name__ == '__main__':
    main()
