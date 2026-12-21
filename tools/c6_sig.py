#!/usr/bin/env python3
"""Compact per-function signature: ORIG calls + resolved strings + Go body."""
import json, re, sys, os
sys.path.insert(0, '/home/vincent/rea-work/tx2-go-re-c6/tools')
from c6_audit_engine import GREF, cstr, REPO, parse_go

def render(m):
    va = int(m.group(1), 16)
    ln = m.group(2)
    s = cstr(va)
    if s is None:
        return None
    if ln:
        s = s[:int(ln, 0)]
    s = s.replace('\n', ' ')
    return s if len(s) <= 60 else s[:57] + '...'

def summarize(cname):
    pkg = cname.split('.')[0].replace('tx2/internal/', '')
    base = cname.split('.', 1)[1] if '.' in cname else cname
    d = REPO + '/extract/decompiled'
    cands = [f for f in os.listdir(d) if f.startswith(pkg + '--') and f.endswith('.c')]
    pick = None
    for f in cands:
        jname = json.load(open(d + '/' + f)).get('function', {}).get('name', '')
        if jname == cname:
            pick = f
            break
    if pick is None:
        # try filename heuristic
        want = base.replace('(*', '').replace(')', '').replace('*', '')
        for f in cands:
            if want.replace('.', '') in f.replace('.', '').replace('*', ''):
                j = json.load(open(d + '/' + f))
                if j.get('function', {}).get('name') == cname:
                    pick = f
                    break
    print('#####', cname)
    if pick is None:
        print('  NO CORPUS')
        return
    j = json.load(open(d + '/' + pick))
    p = j['pseudocode']
    strs = sorted(set(x for x in (render(m) for m in GREF.finditer(p)) if x))
    calls = sorted(set(re.findall(r'((?:tx2_internal|encoding_json|encoding_gob|encoding_base64|crypto_|time_|database_sql|fmt_|runtime_)[A-Za-z0-9_.]+)\s*\(', p)))
    calls = [c for c in calls if not c.startswith('runtime_')]
    print(' ORIG', j.get('address'), pick, 'conf', (j.get('decompilation', {}).get('confidence', {}) or {}).get('min'))
    print('  calls:', ', '.join(calls)[:400])
    print('  strs :', ' | '.join(strs)[:500])
    # go side
    tail = base.rsplit('.', 1)[-1]
    pd = REPO + '/src/internal/' + pkg
    for f in sorted(os.listdir(pd)):
        if not f.endswith('.go'):
            continue
        t = open(pd + '/' + f).read()
        for m in re.finditer(r'^func\s+(?:\([^)]*\)\s*)?' + re.escape(tail) + r'\s*\(', t, re.M):
            lines = t.split('\n')
            st = t.count('\n', 0, m.start())
            depth = None
            for i in range(st, len(lines)):
                depth = (lines[i].count('{') - lines[i].count('}')) if depth is None else depth + lines[i].count('{') - lines[i].count('}')
                if depth is not None and depth <= 0:
                    print(' GO %s:%d' % (f, st + 1))
                    print('   ', '\n    '.join(lines[st:i + 1])[:700])
                    break

for cn in sys.argv[1:]:
    summarize(cn)
