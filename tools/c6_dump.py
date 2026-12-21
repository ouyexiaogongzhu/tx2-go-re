#!/usr/bin/env python3
"""Dump one .c with g_ refs rendered inline + matching Go func."""
import json, re, sys
sys.path.insert(0, '/home/vincent/rea-work/tx2-go-re-c6/tools')
from c6_audit_engine import GREF, cstr, REPO

pkg, frag = sys.argv[1], sys.argv[2]
d = REPO + '/extract/decompiled'
cf = [f for f in __import__('os').listdir(d) if f.startswith(pkg + '--') and frag in f and f.endswith('.c')][0]
j = json.load(open(d + '/' + cf))
p = j['pseudocode']

def render(m):
    va = int(m.group(1), 16)
    ln = m.group(2)
    s = cstr(va)
    if s is None:
        return '&g_' + m.group(1)
    if ln:
        s = s[:int(ln, 0)]
    return repr(s)

p2 = re.sub(GREF, render, p)
p2 = re.sub(r'while \(\w+ [+-]= [^)]*morestack.*?\n    \}', '', p2, flags=re.S)
p2 = re.sub(r'/\* arguments inferred \*/', '', p2)
p2 = re.sub(r'\s+', ' ', p2)
print('==== ORIG', cf, j.get('address'))
print(p2[:4000])
pd = REPO + '/src/internal/' + pkg
import os
tail = frag.split('.')[-1] if '.' in frag else frag
for f in sorted(os.listdir(pd)):
    if not f.endswith('.go'):
        continue
    t = open(pd + '/' + f).read()
    for m in re.finditer(r'^func\s+(?:\([^)]*\)\s*)?' + re.escape(tail) + r'\s*\(', t, re.M):
        lines = t.split('\n')
        st = t.count('\n', 0, m.start())
        print('==== GO %s:%d' % (f, st + 1))
        print(t.split('\n')[st][:200])
        depth = None
        for i in range(st, len(lines)):
            depth = (lines[i].count('{') - lines[i].count('}')) if depth is None else depth + lines[i].count('{') - lines[i].count('}')
            if depth is not None and depth <= 0:
                print('\n'.join(lines[st:i + 1]))
                break
