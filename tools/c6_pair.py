#!/usr/bin/env python3
"""Dump ORIG pseudocode + Go body for one pair, side by side, boilerplate stripped."""
import json, os, re, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from c6_audit_engine import REPO

def clean_pseu(p):
    # strip stack-growth preamble: from 'uint64_t v1 = rsp;' to the line before '*(uint64_t*)(v1 - 8) = v3;' etc.
    p = re.sub(r'while \(v1 <= .{0,40}?\) \{.*?\n    \}', '/* morestack preamble */', p, flags=re.S)
    p = re.sub(r'^//.*$', '', p, flags=re.M)
    return p.strip()

def main(pkg, name_frag):
    d = os.path.join(REPO, 'extract', 'decompiled')
    cfile = None
    for f in os.listdir(d):
        if f.startswith(pkg + '--') and f.endswith('.c') and name_frag in f:
            cfile = f
            break
    if not cfile:
        print('NO C FILE for', pkg, name_frag)
        return
    j = json.load(open(os.path.join(d, cfile)))
    print('==== ORIG', cfile, j.get('address'), 'conf:', (j.get('decompilation', {}).get('confidence', {}) or {}).get('min'))
    print(clean_pseu(j.get('pseudocode', '')))
    # go side: find by name fragment in src/internal/<pkg>
    pd = os.path.join(REPO, 'src', 'internal', pkg)
    tail = name_frag.split('.')[-1] if '.' in name_frag else name_frag
    for f in sorted(os.listdir(pd)):
        if not f.endswith('.go'):
            continue
        t = open(os.path.join(pd, f)).read()
        if tail + '(' in t or tail + ' ' in t:
            for m in re.finditer(r'^func\s+(?:\([^)]*\)\s*)?' + re.escape(tail) + r'\s*\(', t, re.M):
                start = t.count('\n', 0, m.start())
                lines = t.split('\n')
                depth = None
                end = start
                for i in range(start, len(lines)):
                    depth = (lines[i].count('{') - lines[i].count('}')) if depth is None else depth + lines[i].count('{') - lines[i].count('}')
                    if depth is not None and depth <= 0:
                        end = i
                        break
                print('==== GO %s:%d' % (f, start + 1))
                print('\n'.join(lines[start:end + 1]))

if __name__ == '__main__':
    main(sys.argv[1], sys.argv[2])
