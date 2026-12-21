#!/usr/bin/env python3
"""C6 pass 3: resolve MISSING-CAND rows (.funcN fold, global name search) + dump STUB Go bodies."""
import json, os, re, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from c6_audit_engine import REPO, PKGS, load_c, parse_go

def go_func_index():
    idx = collections.defaultdict(list)  # bare name -> [pkg:file:line]
    root = os.path.join(REPO, 'src')
    for dirpath, _, files in os.walk(root):
        for f in files:
            if not f.endswith('.go'):
                continue
            p = os.path.join(dirpath, f)
            t = open(p).read()
            for m in re.finditer(r'^func\s+(?:\([^)]*\)\s*)?([A-Za-z_][A-Za-z0-9_]*)\s*\(', t, re.M):
                ln = t.count('\n', 0, m.start()) + 1
                idx[m.group(1)].append(os.path.relpath(p, REPO) + ':' + str(ln))
    return idx

def main():
    idx = go_func_index()
    out_rows = []
    for pkg in PKGS:
        c = load_c(pkg)
        g = parse_go(pkg)
        norm = lambda k: re.sub(r'[^a-z0-9]', '', k.lower())
        gn = {norm(k): k for k in g}
        for cn in c:
            key = norm(cn)
            hit = gn.get(key)
            if hit is None:
                tail = cn.rsplit('.', 1)[-1].lower()
                cands = [v for k, v in gn.items() if k.endswith(tail) and len(k) - len(tail) < 8]
                hit = cands[0] if len(cands) == 1 else None
            if hit:
                continue
            base = cn.split('.', 1)[1] if '.' in cn else cn
            bare = cn.rsplit('.', 1)[-1]
            if re.search(r'\.func\d+$', cn):
                parent = re.sub(r'\.func\d+$', '', cn)
                pn = norm(parent)
                parent_go = gn.get(pn)
                if parent_go:
                    out_rows.append((pkg, cn, 'FOLD-PARENT', parent_go))
                    continue
            hits = idx.get(bare, [])
            if hits:
                out_rows.append((pkg, cn, 'FOUND-ELSEWHERE', ';'.join(hits[:3])))
            else:
                out_rows.append((pkg, cn, 'TRULY-MISSING', ''))
    for r in out_rows:
        print('\t'.join(r))
    print('--- summary', collections.Counter(x[2] for x in out_rows), file=sys.stderr)

if __name__ == '__main__':
    main()
