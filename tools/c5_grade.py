#!/usr/bin/env python3
"""C5 pass 2: heuristic grading of paired ORIG .c vs Go funcs -> re/c6-grades.tsv"""
import json, os, re, sys, collections
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from c5_audit_engine import PKGS, load_c, parse_go, REPO

NOISE = re.compile(r'goroutine|runtime:|bad |malloc|sched |traceback|GOMAXPROCS|^\W{0,2}$')

def filt_strings(strs):
    out = []
    for s in strs:
        if len(s) < 4:
            continue
        printable = sum(1 for ch in s if ch.isprintable()) / max(1, len(s))
        if printable < 0.9 or NOISE.search(s):
            continue
        out.append(s)
    # drop generic go runtime fragments
    return sorted(set(out))

def main():
    rows = []
    queues = collections.defaultdict(list)
    # package-wide SQL literal pool (backtick + double-quoted, sql-ish)
    go_sql_pool = {}
    for pkg in PKGS:
        pd = os.path.join(REPO, 'src', 'internal', pkg)
        pool = []
        if os.path.isdir(pd):
            for f in os.listdir(pd):
                if not f.endswith('.go'):
                    continue
                t = open(os.path.join(pd, f)).read()
                pool += re.findall(r'`([^`]{8,})`', t)
                pool += re.findall(r'"([^"]{8,})"', t)
        go_sql_pool[pkg] = [x for x in pool if re.search(r'\b(select|insert|update|delete|create|drop|replace)\b', x, re.I)]
    global go_sql_pool_g
    go_sql_pool_g = go_sql_pool
    for pkg in PKGS:
        c = load_c(pkg)
        g = parse_go(pkg)
        gofile = {}
        for k, v in g.items():
            gofile.setdefault(v['file'], []).append(k)
        norm = lambda k: re.sub(r'[^a-z0-9]', '', k.lower())
        gn = {norm(k): k for k in g}
        for cn, cd in c.items():
            key = norm(cn)
            hit = gn.get(key)
            pair_mode = 'exact'
            if hit is None:
                tail = cn.rsplit('.', 1)[-1].lower()
                cands = [v for k, v in gn.items() if k.endswith(tail) and len(k) - len(tail) < 8]
                if len(cands) == 1:
                    hit = cands[0]
                    pair_mode = 'fuzzy'
            if hit is None:
                queues['MISSING-CAND'].append((pkg, cn, cd))
                rows.append([pkg, cn, cd['addr'], cd['file'], '-', 'MISSING-CAND',
                             pair_mode, 'lines=%d str=%d' % (cd['lines'], len(filt_strings(cd['strings']))),
                             'no Go counterpart'])
                continue
            gd = g[hit]
            ostr = filt_strings(cd['strings'])
            ftext = open(os.path.join(REPO, gd['file'])).read()
            nrm = lambda t: re.sub(r'\s+', ' ', t.lower()).strip()
            nb, nf = nrm(gd['body']), nrm(ftext)
            inbody = sum(1 for s in ostr if nrm(s) in nb)
            # SQL-ish ORIG strings: fuzzy-match against ALL sql literals in the go pkg
            import difflib
            sql_pat = re.compile(r'select |insert |update |delete |create |drop |replace ', re.I)
            go_sqls = [nrm(x) for x in go_sql_pool.get(pkg, [])]
            def sql_match(s):
                ns = nrm(s)
                if not sql_pat.match(ns):
                    return None
                best = 0.0
                for gq in go_sqls:
                    if ns in gq or gq in ns:
                        return 1.0
                    r = difflib.SequenceMatcher(None, ns[:120], gq[:120]).ratio()
                    best = max(best, r)
                return best
            infile = 0
            sql_checked = 0
            squash = lambda t: re.sub(r'[\s"+`]', '', t.lower())
            sq_file = squash(ftext)
            sq_body = squash(gd['body'])
            for s in ostr:
                if sql_pat.match(s):
                    sql_checked += 1
                    r = sql_match(s)
                    if r is not None and r >= 0.72:
                        infile += 1
                    elif squash(s) in sq_file:
                        infile += 1
                elif nrm(s) in nf or squash(s) in sq_file:
                    infile += 1
            den = len(ostr)
            if ostr:
                sfrac_body = inbody / len(ostr)
                sfrac_file = infile / len(ostr)
            else:
                sfrac_body = sfrac_file = None
            if gd['trivial'] and cd['lines'] >= 5:
                grade = 'STUB-CAND'
            elif sfrac_file is not None:
                grade = 'MATCH-CAND' if sfrac_file >= 0.7 else 'DIFF-CAND'
            else:
                grade = 'MANUAL'
            miss = [s for s in ostr if s not in ftext][:4]
            ev = 's_body=%.2f s_file=%.2f n=%s lines c%d/go%d %s' % (
                sfrac_body if sfrac_body is not None else -1,
                sfrac_file if sfrac_file is not None else -1,
                'n=NA',
                cd['lines'], gd['nlines'],
                'miss:' + '|'.join(x[:40] for x in miss))
            rows.append([pkg, cn, cd['addr'], cd['file'],
                         '%s:%d' % (gd['file'], gd['line']), grade, pair_mode, ev, hit])
            queues[grade].append((pkg, cn))
    os.makedirs(os.path.join(REPO_OUT := '/home/vincent/rea-work/tx2-go-re-c5/re',), exist_ok=True)
    with open(os.path.join(REPO_OUT, 'c5-grades.tsv'), 'w') as f:
        f.write('\t'.join(['pkg', 'orig', 'addr', 'c_file', 'go_loc', 'grade', 'pair', 'evidence', 'go_canon']) + '\n')
        for r in rows:
            f.write('\t'.join(x.replace('\t', ' ').replace('\n', ' ') for x in r) + '\n')
    for k, v in queues.items():
        print(k, len(v))
    print('per-pkg DIFF-CAND:', collections.Counter(x[0] for x in queues['DIFF-CAND']))
    print('per-pkg MISSING-CAND:', collections.Counter(x[0] for x in queues['MISSING-CAND']))
    print('per-pkg STUB-CAND:', collections.Counter(x[0] for x in queues['STUB-CAND']))

if __name__ == '__main__':
    main()
