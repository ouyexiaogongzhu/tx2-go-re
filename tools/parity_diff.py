#!/usr/bin/env python3
"""Task B: full zword <-> Go <-> ORIG symbol parity diff via map_platform_dev 3-way graph.

Primary source: postgres map_platform_dev (183, docker map-pm-pg):
  ORIG  tw2106serverc-v1.1   3ea7ae67-a19f-4f23-82a8-808c5d641c5d  (16585 entities)
  Go    tx2-go-re            1077a112-2687-4455-8f4d-acad81caa54d  (11466)
  zword tx2106serverc-zword  9034c7f4-e4cc-4cee-ac1a-b2c9f99e42bc  (3707, source_range=zword:0xADDR)
  edges: 31999 call edges, per-repo (zword 15732, Go 16267; ORIG repo has none).

Outputs parity-report.md + parity.json in --out-dir.
Parity metric = matched / unique zword symbols (dedup by norm-name+address).

Usage: python3 parity_diff.py --out-dir DIR
"""
import csv, io, json, os, re, subprocess, sys, collections

ORIG_REPO = '3ea7ae67-a19f-4f23-82a8-808c5d641c5d'
GO_REPO   = '1077a112-2687-4455-8f4d-acad81caa54d'
ZW_REPO   = '9034c7f4-e4cc-4cee-ac1a-b2c9f99e42bc'

SEEDS = ['onBaseApp', 'onBaseAppPacketLocked', 'onLoginPacket', 'dispatchIE',
         'onServerIE', 'startBusiness', 'claimSessionForBaseApp']

PSQL = ['docker', 'exec', '-i', 'map-pm-pg', 'psql', '-U', 'postgres', '-d',
        'map_platform_dev', '-At']
# Gate hook: allow tunnelled psql (e.g. over ssh to the 183 docker host).
if os.environ.get('MAP_PM_PSQL'):
    import shlex
    PSQL = shlex.split(os.environ['MAP_PM_PSQL'])

MODS = {'server','store','config','protocol','cluster','remotedb','console','selfcheck',
        'itemdata','team','miniclient','logg','guidenpc','aoi','skilldata','questdata',
        'actcode','worldclock','proxy','dropdata','monsterdata','boatdata','itemrepair',
        'textenc','dakdata','npcdata','navgrid','cellmap','stonedata','leveldata',
        'namefilter','looks','itemtips','mercury','randprop','session',
        'tw2native','tw2cluster','tw2gm','tw2actcode','tw2actcodeq','tw2ctl','tw2map',
        'tw2mini','tw2team','tw2gate','tw2chat','tw2game','tw2dbmgr','tw2server'}

def q(sql):
    # SQL via stdin (not -c) so a tunnelled MAP_PM_PSQL (ssh) survives shell quoting.
    r = subprocess.run(PSQL, input=sql, capture_output=True, text=True, timeout=180)
    if r.returncode != 0:
        sys.stderr.write(r.stderr); raise SystemExit('psql failed: ' + sql[:100])
    return list(csv.reader(io.StringIO(r.stdout), delimiter='|'))

def load_entities(repo):
    return [{'id': r[0], 'name': r[1], 'sr': r[2]}
            for r in q(f"SELECT id, name, coalesce(source_range::text,'') FROM entities WHERE repository_id='{repo}'")]

def load_edges():
    return [(r[0], r[1]) for r in q(
        "SELECT e.source_entity_id, e.target_entity_id FROM edges e WHERE e.kind='call'")]

# ---------- normalization ----------
def strip_pkg_recv(n):
    """-> segment list. Handles ORIG full symbols, zword pkg-qualified, receivers."""
    n = re.sub(r'-fm$', '', n)
    n = re.sub(r'\.func\d+(\.\d+)?$', '', n)      # trailing closure index
    n = n.replace('..', '')                        # glob..funcN -> globfuncN
    m = re.match(r'^tx2(?:106)?/internal/([^./]+)(?:\.[^.]*)?\.(.*)$', n)
    if m:
        n = m.group(2)
    head = n.split('.', 1)[0]
    if head in MODS and '.' in n:
        n = n.split('.', 1)[1]
    n = re.sub(r'^\(\*?[^)]+\)\.?', '', n)         # (*Recv). / Recv)
    segs = [s for s in n.split('.') if s]
    return segs

def keys_for(name):
    """match keys: last segment, and full joined path (alnum lowercase)."""
    segs = strip_pkg_recv(name)
    if not segs:
        return set()
    ks = {re.sub(r'[^a-z0-9]', '', segs[-1].lower())}
    if len(segs) > 1:
        ks.add(re.sub(r'[^a-z0-9]', '', ''.join(segs).lower()))
    return {k for k in ks if k}

def primary_key(name):
    ks = keys_for(name)
    return sorted(ks)[0] if ks else ''

def is_artifact(name):
    """compiler-generated closure/init noise, not a real API symbol."""
    n = name.replace('..', '')
    if re.search(r'glob\.?func\d+$', n): return True
    if re.search(r'\.func\d+\.\d+$', n): return True
    if re.search(r'(^|\.)init(\.\d+)?$', n): return True
    return False

def module_of_orig(name):
    m = re.match(r'^tx2/internal/([^.]+)\.', name)
    if m: return m.group(1)
    m = re.match(r'^tx2106([A-Za-z0-9]+?)[._]', name)
    if m: return m.group(1).lower()
    return 'other'

def module_of_go(e):
    m = re.search(r'/src/internal/([^/]+)/', e['sr'])
    if m: return m.group(1)
    m = re.search(r'/src/cmd/([^/]+)/', e['sr'])
    if m: return 'cmd-' + m.group(1)
    return 'other'

def module_of_zword(name):
    m = re.match(r'^(?:tx2/internal/)?([A-Za-z0-9]+)\.', name)
    if m and m.group(1) in MODS: return m.group(1)
    return None

def zword_addr(e):
    m = re.search(r'(0x[0-9a-fA-F]+)', e['sr'])
    return m.group(1) if m else ''

# ---------- main ----------
def main():
    out_dir = sys.argv[sys.argv.index('--out-dir')+1] if '--out-dir' in sys.argv else '.'
    orig, go, zw = load_entities(ORIG_REPO), load_entities(GO_REPO), load_entities(ZW_REPO)
    edges = load_edges()

    # Go index: dedupe by (keyset, sr); keep first
    go_by_key = collections.defaultdict(list)
    go_seen = set()
    for e in go:
        ks = keys_for(e['name'])
        sk = (tuple(sorted(ks)), e['sr'])
        if sk in go_seen: continue
        go_seen.add(sk)
        for k in ks: go_by_key[k].append(e)
    go_keys = set(go_by_key)
    go_stub_keys = {k for k, es in go_by_key.items() if any('stubs.go' in x['sr'] for x in es)}

    # ORIG index for entity-id linking + module attribution
    orig_by_key = collections.defaultdict(list)
    orig_mod = {}
    for e in orig:
        for k in keys_for(e['name']):
            orig_by_key[k].append(e)
        orig_mod.setdefault(primary_key(e['name']), module_of_orig(e['name']))

    # dedupe zword by (primary key, addr)
    zw_dedup, seen_z = [], set()
    for e in zw:
        sig = (primary_key(e['name']), zword_addr(e))
        if sig in seen_z: continue
        seen_z.add(sig)
        zw_dedup.append(e)

    def fuzzy(k, pool):
        for c in pool:
            if c == k: continue
            a, b = k, c
            if abs(len(a)-len(b)) <= 2 and min(len(a), len(b)) >= 6:
                if a.startswith(b) or b.startswith(a): return c
            if abs(len(a)-len(b)) <= 1 and min(len(a), len(b)) >= 6:
                la, lb = a, b
                if len(la) > len(lb): la, lb = lb, la
                i = 0
                while i < len(la) and la[i] == lb[i]: i += 1
                tail_a, tail_b = (la[i+1:], lb[i:]) if len(la) != len(lb) else (la[i:], lb[i:])
                if sum(1 for x, y in zip(tail_a, tail_b) if x != y) <= 1: return c
        return None

    rows, matched, renamed = [], 0, 0
    for e in zw_dedup:
        ks = keys_for(e['name'])
        k = primary_key(e['name'])
        mod = module_of_zword(e['name']) or orig_mod.get(k, 'unattributed')
        hit, status = None, None
        for kk in sorted(ks):
            if kk in go_keys:
                hit = go_by_key[kk][0]; status = 'MATCHED'; break
        if not hit:
            for kk in sorted(ks):
                fk = fuzzy(kk, go_keys)
                if fk:
                    hit = go_by_key[fk][0]; status = 'RENAMED'; break
        if status is None:
            status = 'STUBBED' if (ks & go_stub_keys) else 'MISSING'
        if status == 'MATCHED': matched += 1
        if status == 'RENAMED': renamed += 1
        oe = next((orig_by_key[kk][0] for kk in sorted(ks) if kk in orig_by_key), None)
        rows.append({'name': e['name'], 'key': k, 'keys': sorted(ks), 'module': mod,
                     'addr': zword_addr(e), 'status': status, 'id': e['id'],
                     'go_name': hit['name'] if hit else None,
                     'go_sr': hit['sr'] if hit else None,
                     'go_stub': bool(hit and 'stubs.go' in hit['sr']),
                     'orig_id': oe['id'] if oe else None,
                     'orig_name': oe['name'] if oe else None,
                     'artifact': is_artifact(e['name'])})

    total = len(zw_dedup)
    parity = matched / total if total else 0

    # ---------- reachability (HOT/COLD) ----------
    zw_ids = {e['id'] for e in zw}
    go_ids = {e['id'] for e in go}
    def fwd_adj(ent_ids):
        adj = collections.defaultdict(list)
        for s, t in edges:
            if s in ent_ids and t in ent_ids: adj[s].append(t)
        return adj
    zw_adj, go_adj = fwd_adj(zw_ids), fwd_adj(go_ids)
    seed_keys = {s.lower() for s in SEEDS}
    def bfs(adj, ent_list):
        seed_ids = {e['id'] for e in ent_list if keys_for(e['name']) & seed_keys}
        seen = set(seed_ids); st = list(seed_ids)
        while st:
            n = st.pop()
            for t in adj.get(n, ()):
                if t not in seen: seen.add(t); st.append(t)
        return seen
    rz, rg = bfs(zw_adj, zw), bfs(go_adj, go)
    zw_by_id = {e['id']: e for e in zw}
    go_by_id = {e['id']: e for e in go}
    rz_names = set().union(*(keys_for(zw_by_id[i]['name']) for i in rz)) if rz else set()
    rg_names = set().union(*(keys_for(go_by_id[i]['name']) for i in rg)) if rg else set()

    for r in rows:
        r['hot'] = bool(set(r['keys']) & (rz_names | rg_names))
        r['triage'] = ('HOT' if r['hot'] else 'COLD') if (r['status'] in ('MISSING', 'STUBBED') or r['go_stub']) else '-'

    # ---------- per-module matrix ----------
    mod_names = sorted({r['module'] for r in rows} | {module_of_go(e) for e in go} |
                       {module_of_orig(e['name']) for e in orig})
    matrix = []
    for m in mod_names:
        z = [r for r in rows if r['module'] == m]
        matrix.append({'module': m,
                       'orig': sum(1 for e in orig if module_of_orig(e['name']) == m),
                       'go': sum(1 for e in go if module_of_go(e) == m),
                       'zword': len(z),
                       'zword_real': sum(1 for r in z if not r['artifact']),
                       'matched': sum(1 for r in z if r['status'] == 'MATCHED'),
                       'renamed': sum(1 for r in z if r['status'] == 'RENAMED'),
                       'stubbed': sum(1 for r in z if r['status'] == 'STUBBED' or r['go_stub']),
                       'missing': sum(1 for r in z if r['status'] == 'MISSING'),
                       'missing_cold': sum(1 for r in z if r['status'] in ('MISSING','STUBBED') and r['triage'] == 'COLD')})
    matrix.sort(key=lambda x: -x['zword'])

    gap = [r for r in rows if (r['status'] in ('MISSING','STUBBED') or r['go_stub']) and not r['artifact']]

    # HOT ranking: client-path priority (login/baseApp/IE/charlist/combat/shop/dak/AoI first)
    HOT_MODS = {'server','miniclient','protocol','aoi','session','cluster','store','config'}
    HOT_PAT = re.compile(r'login|baseapp|charlist|combat|attack|shop|stall|trader|consign|dak|auction|'
                         r'aoi|space|neighbors|observer|move|enterworld|world|spawn|ie$|dispatch|'
                         r'packet|session|emit|send|recv|parse', re.I)
    def hot_rank(r):
        score = 0
        if r['module'] in HOT_MODS: score -= 100
        if HOT_PAT.search(r['name']): score -= 50
        if r['module'] in ('selfcheck','tw2ctl','console','logg'): score += 100
        return (score, r['module'], r['name'])
    hot_missing = sorted([r for r in gap if r['triage'] == 'HOT'], key=hot_rank)
    cold_missing = sorted([r for r in gap if r['triage'] == 'COLD'], key=lambda r: (r['module'], r['name']))
    artifacts = [r for r in rows if r['artifact'] and r['status'] != 'MATCHED']

    stats = {'orig_total': len(orig), 'go_total': len(go), 'go_dedup': len(go_seen),
             'zword_total_raw': len(zw), 'zword_total': total,
             'matched': matched, 'renamed': renamed,
             'stubbed': sum(1 for r in rows if r['status'] == 'STUBBED' or r['go_stub']),
             'missing': sum(1 for r in rows if r['status'] == 'MISSING'),
             'artifacts_unmatched': len(artifacts),
             'parity_metric': round(parity, 4),
             'hot_missing': len(hot_missing), 'cold_missing': len(cold_missing),
             'edges': len(edges), 'reachable_zw': len(rz), 'reachable_go': len(rg)}

    json.dump({'stats': stats, 'matrix': matrix, 'hot_missing': hot_missing,
               'cold_missing': cold_missing, 'rows': rows},
              open(os.path.join(out_dir, 'parity.json'), 'w'), ensure_ascii=False, indent=1)
    write_report(out_dir, rows, matrix, hot_missing, cold_missing, artifacts, stats, matched, total, renamed)
    print(json.dumps(stats, indent=1))

def write_report(out_dir, rows, matrix, hot_missing, cold_missing, artifacts, stats, matched, total, renamed):
    L = []
    L.append('# Parity Report — zword ↔ Go ↔ ORIG（Task B，map_platform_dev 3-way graph）')
    L.append('')
    L.append('> 生成：`tools/parity_diff.py`（primary source = postgres `map_platform_dev` @183 map-pm-pg；addresses 由 zword `source_range` 攞）')
    L.append(f'> ORIG `tw2106serverc-v1.1` `{ORIG_REPO[:8]}` / Go `tx2-go-re` `{GO_REPO[:8]}` / zword `tx2106serverc-zword` `{ZW_REPO[:8]}`')
    L.append('')
    L.append('## Baseline metrics')
    L.append('')
    L.append('| metric | value |')
    L.append('|---|---|')
    L.append(f"| ORIG entities（tx2/internal＋tx2106 filter） | {stats['orig_total']} |")
    L.append(f"| Go entities（raw / dedup） | {stats['go_total']} / {stats['go_dedup']} |")
    L.append(f"| zword entities（raw / dedup by name+addr） | {stats['zword_total_raw']} / **{total}** |")
    L.append(f"| **parity metric（matched/unique zword）** | **{stats['parity_metric']}**（{matched}/{total}） |")
    L.append(f"| RENAMED（fuzzy） | {renamed} |")
    L.append(f"| STUBBED（Go impl 喺 stubs.go） | {stats['stubbed']} |")
    L.append(f"| MISSING | {stats['missing']} |")
    L.append(f"| compiler artifacts（closure/init，unmatched） | {stats['artifacts_unmatched']} |")
    L.append(f"| **HOT gaps**（missing＋call-graph reachable） | **{stats['hot_missing']}** |")
    L.append(f"| COLD gaps | {stats['cold_missing']} |")
    L.append(f"| call edges | {stats['edges']}（zword-reachable {stats['reachable_zw']}、Go-reachable {stats['reachable_go']}） |")
    L.append('')
    L.append('Parity metric = matched/unique zword symbols —— baseline，往後每 wave 重跑呢個 tool 計 progress。')
    L.append('')
    L.append('aoci-code cross-check（183:3001 `aoci_search scope=code`）：top hot symbols（onServerIE / startBusiness / dispatchIE / onBaseAppPacketLocked / claimSessionForBaseApp / Space.neighborsLocked / dropdata.load）全部 **0 curated Entries** —— 無现成知識可 link；已記入 PROBLEMS G11 resolved 段落，往後有 Entry 先補 link。')
    L.append('')
    L.append('## Per-module matrix')
    L.append('')
    L.append('| module | ORIG | zword | zword(real) | Go | matched | RENAMED | STUBBED | MISSING | miss-COLD |')
    L.append('|---|---|---|---|---|---|---|---|---|---|')
    for m in matrix:
        if m['zword'] == 0 and m['go'] == 0 and m['orig'] == 0: continue
        L.append(f"| {m['module']} | {m['orig']} | {m['zword']} | {m['zword_real']} | {m['go']} | {m['matched']} | {m['renamed']} | {m['stubbed']} | {m['missing']} | {m['missing_cold']} |")
    L.append('')
    L.append('## HOT gaps（real-client 熱路徑 — feed Task C/D/E）')
    L.append('')
    L.append('Seeds: ' + ', '.join(f'`{s}`' for s in SEEDS) + ' — forward call-graph reachability（zword 15732 edges ＋ Go 16267 edges；ORIG repo 無 edges）。')
    L.append('')
    L.append('| # | symbol | module | tag | zword addr | ORIG entity |')
    L.append('|---|---|---|---|---|---|')
    for i, r in enumerate(hot_missing, 1):
        tag = 'STUBBED' if (r['status'] == 'STUBBED' or r['go_stub']) else 'MISSING'
        L.append(f"| {i} | `{r['name']}` | {r['module']} | {tag} | {r['addr'] or '—'} | `{r['orig_name'] or '—'}` |")
    if not hot_missing: L.append('| — | （無） | | | | |')
    L.append('')
    L.append('## COLD gaps（selfcheck/tooling/remotedb 冷路 — deprioritize）')
    L.append('')
    by_mod = collections.defaultdict(list)
    for r in cold_missing: by_mod[r['module']].append(r)
    for m in sorted(by_mod, key=lambda m: -len(by_mod[m])):
        lst = by_mod[m]
        names = ', '.join(f"`{r['name']}`" for r in lst[:50])
        more = f" ＋{len(lst)-50}" if len(lst) > 50 else ''
        L.append(f"- **{m}**（{len(lst)}）: {names}{more}")
    L.append('')
    art = collections.Counter(r['module'] for r in artifacts)
    L.append('## Compiler artifacts（closure/init，不計 gap）')
    L.append('')
    L.append(', '.join(f'{m}: {c}' for m, c in art.most_common()) or '（無）')
    L.append('')
    ren = [r for r in rows if r['status'] == 'RENAMED']
    if ren:
        L.append('## RENAMED（fuzzy match — 要 verify）')
        L.append('')
        for r in sorted(ren, key=lambda r: r['name'])[:60]:
            L.append(f"- `{r['name']}`（{r['module']}）→ Go `{r['go_name']}`")
        L.append('')
    L.append('## Method')
    L.append('')
    L.append('- Name normalize：strip `tx2/internal/<pkg>.`、receiver `(*T).`、`-fm`、尾部 `.funcN`；match key = lowercase alnum（last segment ＋ full joined path 雙key）。')
    L.append('- zword dedup：raw 3707 → unique（norm-name＋addr）；`Session.X` 同 `X` 係 duplicate entries。')
    L.append('- STUBBED = Go impl 喺 `stubs.go`；RENAMED = fuzzy（≤2 edit / prefix，len≥6）。')
    L.append('- HOT = zword/Go entity 由 client-entry seeds forward-reachable（call edges）。')
    L.append('- ARTIFACT = `glob..funcN`/`init.N`/`X.funcN.M` compiler-generated，唔計 gap。')
    L.append('- Addresses：zword `source_range`（`zword:0x…`）；ORIG entity ids 喺 parity.json 畀 graph join。')
    open(os.path.join(out_dir, 'parity-report.md'), 'w').write('\n'.join(L) + '\n')

if __name__ == '__main__':
    main()
