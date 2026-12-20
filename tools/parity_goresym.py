#!/usr/bin/env python3
"""GoReSym-rebased parity: tw2server.exe (v1.1) GoReSym full symbols vs Go rewrite.

Replaces the zword reference side of docs/parity.json (2,875 zword rows, half of
the binary missing) with GoReSym UserFunctions from the actual v1.1 exe
(3,306 tx2/* user funcs). Addresses are real exe addresses (Start), not zword
source_range guesses.

Matching / normalization / module attribution / artifact filter: identical to
tools/parity_diff.py (imported) so old-vs-new comparison stays apples-to-apples.

Reachability (HOT/COLD): ORIG side now uses the unstrip --xrefs call graph of
the same exe (tx2/* nodes only) BFS from client-entry seeds
(login -> charlist -> world -> move/AoI/chat); Go side unchanged (DB call edges
from the same seed keys).

DB access via MAP_PM_PSQL env (ssh tunnel), same as parity_diff.py.

Usage: MAP_PM_PSQL='ssh ... psql -U postgres -d map_platform_dev -At' \
       python3 parity_goresym.py --out-dir DIR
Outputs DIR/parity-goresym.json (never touches parity.json).
"""
import argparse, collections, json, os, re, sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from parity_diff import (keys_for, primary_key, is_artifact, module_of_orig,
                         load_entities, load_edges, GO_REPO, ORIG_REPO, SEEDS,
                         module_of_go)

# fuzzy matcher + HOT ranking patterns: copied verbatim from parity_diff.main()
# (they are nested defs there, not importable).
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

HOT_MODS = {'server','miniclient','protocol','aoi','session','cluster','store','config'}
HOT_PAT = re.compile(r'login|baseapp|charlist|combat|attack|shop|stall|trader|consign|dak|auction|'
                     r'aoi|space|neighbors|observer|move|enterworld|world|spawn|ie$|dispatch|'
                     r'packet|session|emit|send|recv|parse', re.I)

EXE = 'tw2server.exe'
BUILD = 'tw2106serverc-v1.1'
OUT_ROOT = '/home/vincent/rea-work/zword-rescue-scout/out'
DEFAULT_GORESYM = os.path.join(OUT_ROOT, 'tw2server-v1.1-goresym.json')
DEFAULT_XREFS = os.path.join(OUT_ROOT, 'tw2server-v1.1-unstrip-xrefs.txt')

# client-entry packet handlers present in the binary (GoReSym-confirmed)
EXTRA_SEEDS = ['onAccountLogin', 'onRequestCharList', 'onBaseAppLogin',
               'onWorldChatIE', 'onLoginPacketLocked']

# wrapper/closure suffixes that duplicate a canonical function entry
DUP_SUFFIX = re.compile(r'(-fm|\.func\d+(\.\d+)?)$')


def load_goresym(path):
    with open(path) as f:
        d = json.load(f)
    return d


def ref_rows(gs):
    """GoReSym UserFunctions -> tx2/* reference rows, deduped by primary key."""
    raw = [f for f in gs['UserFunctions']
           if f['FullName'].startswith(('tx2/', 'main.'))]
    by_pk = {}
    for f in raw:
        name = f['FullName']
        ks = keys_for(name)
        if not ks:
            continue
        pk = primary_key(name)
        r = {'name': name, 'key': pk, 'keys': sorted(ks),
             'addr': hex(f['Start']), 'end': hex(f['End']),
             'artifact': is_artifact(name), 'dup': bool(DUP_SUFFIX.search(name))}
        cur = by_pk.get(pk)
        # prefer: non-artifact > non-wrapper > lower address
        rank = (r['artifact'], r['dup'], f['Start'])
        if cur is None or rank < cur['_rank']:
            r['_rank'] = rank
            by_pk[pk] = r
    return raw, list(by_pk.values())


def load_xrefs(path):
    """unstrip --xrefs lines 'caller -> callee' restricted to tx2/* nodes."""
    adj = collections.defaultdict(set)
    n = 0
    with open(path) as f:
        for line in f:
            if ' -> ' not in line:
                continue
            a, b = line.rstrip('\n').split(' -> ', 1)
            n += 1
            if a.startswith('tx2/') and b.startswith('tx2/'):
                adj[a].add(b)
    return adj, n


def bfs_names(adj, seeds):
    seen = set(seeds)
    st = list(seeds)
    while st:
        x = st.pop()
        for t in adj.get(x, ()):
            if t not in seen:
                seen.add(t)
                st.append(t)
    return seen


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--out-dir', required=True)
    ap.add_argument('--goresym', default=DEFAULT_GORESYM)
    ap.add_argument('--xrefs', default=DEFAULT_XREFS)
    args = ap.parse_args()

    gs = load_goresym(args.goresym)
    raw, refs = ref_rows(gs)
    go = load_entities(GO_REPO)
    edges = load_edges()
    try:
        orig = load_entities(ORIG_REPO)
    except Exception as e:
        sys.stderr.write(f'WARN: ORIG repo load failed ({e}); orig_id/orig_name will be null\n')
        orig = []
    orig_by_key = collections.defaultdict(list)
    for e in orig:
        for k in keys_for(e['name']):
            orig_by_key[k].append(e)

    # Go index: dedupe by (keyset, sr); keep first (same as parity_diff.py)
    go_by_key = collections.defaultdict(list)
    go_seen = set()
    for e in go:
        ks = keys_for(e['name'])
        sk = (tuple(sorted(ks)), e['sr'])
        if sk in go_seen:
            continue
        go_seen.add(sk)
        for k in ks:
            go_by_key[k].append(e)
    go_keys = set(go_by_key)
    go_stub_keys = {k for k, es in go_by_key.items() if any('stubs.go' in x['sr'] for x in es)}

    rows, matched, renamed = [], 0, 0
    for e in refs:
        ks = set(e['keys'])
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
        if status == 'MATCHED':
            matched += 1
        if status == 'RENAMED':
            renamed += 1
        oe = next((orig_by_key[kk][0] for kk in sorted(ks) if kk in orig_by_key), None)
        mod = module_of_orig(e['name']) if e['name'].startswith('tx2/') else 'unattributed'
        rows.append({'name': e['name'], 'key': e['key'], 'keys': e['keys'], 'module': mod,
                     'addr': e['addr'], 'end': e['end'], 'status': status,
                     'go_name': hit['name'] if hit else None,
                     'go_sr': hit['sr'] if hit else None,
                     'go_stub': bool(hit and 'stubs.go' in hit['sr']),
                     'orig_id': oe['id'] if oe else None,
                     'orig_name': oe['name'] if oe else None,
                     'artifact': e['artifact'], 'hot': False, 'triage': '-'})

    total = len(rows)
    parity = matched / total if total else 0

    # ---------- reachability (HOT/COLD) ----------
    seed_keys = {s.lower() for s in SEEDS + EXTRA_SEEDS}
    tx2_names = {e['name'] for e in refs}
    adj, xref_total = load_xrefs(args.xrefs)
    seeds = {n for n in tx2_names if keys_for(n) & seed_keys}
    rx = bfs_names(adj, seeds)
    rx_keys = set().union(*(keys_for(n) for n in rx)) if rx else set()

    go_ids = {e['id'] for e in go}
    go_adj = collections.defaultdict(list)
    for s, t in edges:
        if s in go_ids and t in go_ids:
            go_adj[s].append(t)
    go_by_id = {e['id']: e for e in go}
    gseeds = {e['id'] for e in go if keys_for(e['name']) & seed_keys}
    seen = set(gseeds); st = list(gseeds)
    while st:
        n = st.pop()
        for t in go_adj.get(n, ()):
            if t not in seen:
                seen.add(t); st.append(t)
    rg_keys = set().union(*(keys_for(go_by_id[i]['name']) for i in seen)) if seen else set()

    for r in rows:
        r['hot'] = bool(set(r['keys']) & (rx_keys | rg_keys))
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
                       'goresym': len(z),
                       'goresym_real': sum(1 for r in z if not r['artifact']),
                       'matched': sum(1 for r in z if r['status'] == 'MATCHED'),
                       'renamed': sum(1 for r in z if r['status'] == 'RENAMED'),
                       'stubbed': sum(1 for r in z if r['status'] == 'STUBBED' or r['go_stub']),
                       'missing': sum(1 for r in z if r['status'] == 'MISSING'),
                       'gap_cold': sum(1 for r in z if r['status'] in ('MISSING', 'STUBBED') and r['triage'] == 'COLD')})
    matrix.sort(key=lambda x: -x['goresym'])

    def hot_rank(r):
        score = 0
        if r['module'] in HOT_MODS: score -= 100
        if HOT_PAT.search(r['name']): score -= 50
        if r['module'] in ('selfcheck', 'tw2ctl', 'console', 'logg'): score += 100
        return (score, r['module'], r['name'])

    gap = [r for r in rows if (r['status'] in ('MISSING', 'STUBBED') or r['go_stub']) and not r['artifact']]
    hot_missing = sorted([r for r in gap if r['triage'] == 'HOT'], key=hot_rank)
    cold_missing = sorted([r for r in gap if r['triage'] == 'COLD'], key=lambda r: (r['module'], r['name']))

    stats = {'exe': EXE, 'build': BUILD, 'goresym_file': os.path.basename(args.goresym),
             'xrefs_file': os.path.basename(args.xrefs),
             'goresym_user_total': len(gs['UserFunctions']),
             'goresym_tx2_raw': len(raw),
             'goresym_total': total,
             'go_total': len(go),
             'go_dedup': len(go_seen),
             'orig_total': len(orig),
             'matched': matched, 'renamed': renamed,
             'stubbed': sum(1 for r in rows if r['status'] == 'STUBBED' or r['go_stub']),
             'missing': sum(1 for r in rows if r['status'] == 'MISSING'),
             'artifacts_unmatched': sum(1 for r in rows if r['artifact'] and r['status'] != 'MATCHED'),
             'parity_metric': round(parity, 4),
             'hot_missing': len(hot_missing), 'cold_missing': len(cold_missing),
             'xref_edges_total': xref_total,
             'xref_edges_tx2': sum(len(v) for v in adj.values()),
             'reachable_goresym': len(rx), 'reachable_go': len(seen),
             'seed_keys': sorted(seed_keys),
             'dedup_policy': 'by primary key; prefer non-artifact, non -fm/.funcN wrapper, lowest addr'}

    out = {'stats': stats, 'matrix': matrix, 'hot_missing': hot_missing,
           'cold_missing': cold_missing, 'rows': rows}
    os.makedirs(args.out_dir, exist_ok=True)
    outp = os.path.join(args.out_dir, 'parity-goresym.json')
    with open(outp, 'w') as f:
        json.dump(out, f, ensure_ascii=False, indent=1)
    print(json.dumps(stats, indent=1))
    print('wrote', outp)


if __name__ == '__main__':
    main()
