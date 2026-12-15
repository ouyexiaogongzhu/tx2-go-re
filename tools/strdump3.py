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

# find env-var-like keys: uppercase_with_underscore tokens
import re
cands = {}
for q in ['_PATH', 'ROOT', 'CFG', 'CONF', 'ADDR', 'HOST', 'PASS', 'USER', 'DB', 'GATE', 'MAP', 'LOGIN', 'CHAR', 'PORT', 'SLOW', 'AOI', 'TEAM', 'ACT', 'LOOT', 'RIDE', 'YAW', 'POS', 'TURN', 'MIN', 'MAX', 'HZ', 'MS', 'MODE', 'ON', 'OFF', 'ID', 'IDS', 'ENC', 'CNT', 'FLIP', 'SRC', 'SAVE', 'SYNC', 'PROBE', 'RESEND', 'PKTS', 'WALK', 'FORCE']:
    for s in strings(q):
        if re.fullmatch(r'[A-Z][A-Z0-9_]{2,40}', s):
            cands[s] = cands.get(s, 0) + 1

print(len(cands))
for s in sorted(cands):
    print(s)