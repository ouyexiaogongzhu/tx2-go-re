#!/usr/bin/env python3
import subprocess, json
BID = 'be8c745082d122149817e190cc61b3676c561055fabb467405dbc2e4d4e96c45'
ZW = '/home/vincent/bin/zword'
ROOT = '/home/vincent/rea-work/tx2-go-re'

def strings(query=None, limit=256, maxoff=200000):
    out = []
    off = 0
    while off < maxoff:
        args = [ZW, 'strings', '--store', ROOT + '/.zword', '--limit', str(limit), '--offset', str(off), BID]
        if query:
            args += ['--query', query]
        r = subprocess.run(args, capture_output=True, text=True)
        d = json.loads(r.stdout)
        rows = d.get('strings', [])
        if not rows:
            break
        out += [s['text'] for s in rows]
        off += len(rows)
        if d.get('next_offset') is None:
            break
    return out

tx2 = strings('TX2_')
open(ROOT + '/extract/strings-tx2-server-env.txt', 'w').write('\n'.join(sorted(set(tx2))))
print('TX2_ strings:', len(set(tx2)))

create = strings('CREATE TABLE')
open(ROOT + '/extract/strings-tx2-server-sql.txt', 'w').write('\n'.join(create))
print('CREATE TABLE:', len(create))

for q in ['CREATE INDEX', 'INSERT INTO', 'SELECT ', 'pbkdf2', 'sha256', 'md5', 'act_code', 'sqlite']:
    rs = strings(q)
    print(q, len(rs))
    open(f'{ROOT}/extract/strings-tx2-server-{q.strip().replace(" ", "_")}.txt', 'w').write('\n'.join(rs))