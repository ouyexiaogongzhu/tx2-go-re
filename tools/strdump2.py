#!/usr/bin/env python3
import subprocess, json
BID = 'be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45'
ZW = '/home/vincent/bin/zword'
ROOT = '/home/vincent/rea-work/tx2-go-re'

def strings(query, limit=256, maxoff=60000):
    out = []
    off = 0
    while off < maxoff:
        r = subprocess.run([ZW, 'strings', '--store', ROOT + '/.zword', '--limit', str(limit),
                            '--offset', str(off), '--query', query, BID], capture_output=True, text=True)
        d = json.loads(r.stdout)
        rows = d.get('strings', [])
        if not rows:
            break
        out += [s['text'] for s in rows]
        off += len(rows)
        if d.get('next_offset') is None:
            break
    return sorted(set(out))

for q in ['TW2_', 'TX2', '_PORT', 'PORT', 'XML', 'ENV', 'DAK', 'Getenv', 'os.Getenv']:
    rs = strings(q)
    print('====', q, len(rs))
    for s in rs[:60]:
        print(' ', s[:120])