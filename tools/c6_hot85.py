#!/usr/bin/env python3
"""hot85 recheck: for each proofing-hot85 row, re-verify current Go state vs ORIG corpus.
Writes /home/vincent/rea-work/tx2-go-re-c6/re/hot85-recheck.tsv"""
import json, os, re, collections

REPO = '/home/vincent/rea-work/tx2-go-re'
C6RE = '/home/vincent/rea-work/tx2-go-re-c6/re'

rows = json.load(open('/tmp/hot85.json'))

# current Go function index across src/
idx = collections.defaultdict(list)
body_of = {}
for dirpath, _, files in os.walk(REPO + '/src'):
    for f in files:
        if not f.endswith('.go'):
            continue
        p = os.path.join(dirpath, f)
        t = open(p).read()
        for m in re.finditer(r'^func\s+(?:\(([^)]*)\)\s*)?([A-Za-z_][A-Za-z0-9_]*)\s*\(', t, re.M):
            rel = os.path.relpath(p, REPO) + ':' + str(t.count('\n', 0, m.start()) + 1)
            idx[m.group(2)].append(rel)

def real_body(rel):
    p = REPO + '/' + rel.split(':')[0]
    ln = int(rel.split(':')[1])
    lines = open(p).read().split('\n')[ln - 1:ln + 14]
    txt = '\n'.join(lines)
    txt = re.sub(r'^\s*//.*$', '', txt, flags=re.M).strip()
    return len([l for l in txt.split('\n') if l.strip()])

def find(name):
    # name like tx2/internal/server.(*dakBidBook).corpusAmounts -> bare name
    bare = name.rsplit('.', 1)[-1].strip()
    hits = idx.get(bare, [])
    real = [h for h in hits if real_body(h) > 3]
    return real or hits

out = []
summary = collections.Counter()
for tag, status, addr, orig, go_sr in rows:
    orig = orig.strip()
    go_sr = go_sr.strip()
    bare = orig.rsplit('.', 1)[-1].strip()
    hits = find(orig)
    if status == 'MISSING':
        real = [h for h in idx.get(bare, []) if real_body(h) > 3]
        if real:
            grade = 'NOW-IMPLEMENTED'
            ev = ';'.join(real[:2])
        else:
            grade = 'STILL-MISSING'
            ev = 'no Go func %s' % bare
    else:  # MATCHED (was: Go stub matched name)
        if not hits:
            grade = 'NOW-MISSING'
            ev = 'func disappeared'
        else:
            stubfile = 'stubs.go' in go_sr
            if stubfile:
                # was stub-matched; check if a real impl exists now elsewhere
                real = [h for h in idx.get(bare, []) if real_body(h) > 3]
                if real:
                    grade = 'RECONFIRMED-IMPL'
                    ev = ';'.join(real[:2])
                else:
                    grade = 'STUB-CONFIRMED'
                    ev = go_sr
            else:
                grade = 'RECONFIRMED-IMPL'
                ev = go_sr
    summary[grade] += 1
    out.append([tag or '-', status, addr, orig, go_sr or '-', grade, ev])

os.makedirs(C6RE, exist_ok=True)
with open(os.path.join(C6RE, 'hot85-recheck.tsv'), 'w') as f:
    f.write('\t'.join(['tag', 'waveA-status', 'addr', 'orig', 'waveA-go_sr', 'recheck', 'evidence']) + '\n')
    for r in out:
        f.write('\t'.join(x.replace('\t', ' ') for x in r) + '\n')
print(dict(summary))
for r in out:
    if r[5] in ('STILL-MISSING', 'NOW-MISSING', 'STUB-CONFIRMED'):
        print(r[2], r[3], '->', r[5])
