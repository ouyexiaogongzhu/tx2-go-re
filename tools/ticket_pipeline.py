#!/usr/bin/env python3
"""ticket_pipeline.py — divergence diff → ticket markdown pipeline (Ponytail: wraps
tools/frmcmp.py and tools/parity_gate_check.py; stdlib only, no new deps).

Modes:
  census  A B     Frame-census diff of two captures (A=ORIG replay, B=Go capture)
                  via frmcmp.frames_from_file/classify. One ticket per divergent
                  IE class (only-in-A / only-in-B; count-diff only past
                  --count-threshold).

  parity          Baseline vs fresh parity.json stats diff. One ticket per
                  regression (orig_total, matched, parity_metric, hot_missing)
                  with per-module matrix rows as evidence.

  gate            Wrap tools/parity_gate_check.py; on FAIL emit parity tickets
                  (Makefile hook: gate FAIL => auto tickets).

All tickets: docs/tickets/<date>-<label>-<id>.md with 現象 / 嫌疑 file:line /
建議修法 sections. Suspect file:line resolved live by grepping src/ (FRAME_HINTS
maps IE class -> anchor regexes). Existing ticket with identical content is
skipped (idempotent re-runs).

Usage:
  python3 tools/ticket_pipeline.py census capture/orig-live-20261218/orig_shop_world_entry.log \\
      evidence/49b86a/replay-full-20261220.log --label s2-49b86a
  python3 tools/ticket_pipeline.py parity --baseline docs/parity.json \\
      --fresh run/parity-gate/parity.json --label parity
"""
import argparse
import datetime
import hashlib
import json
import os
import re
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import frmcmp  # noqa: E402

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

# IE class -> suspect anchors: (reason, path relative to repo, grep regex in file)
FRAME_HINTS = [
    (r'^b801/ie=06$', [
        ('dispatch direction guard — first-entry b801 0x06 leak',
         'src/internal/server/server_grid.go', r'dispatch|PreEntryDone'),
        ('AOI enter feeds world-entry burst',
         'src/internal/server/server_space.go', r'aoiEnter|dispatch'),
        ('b801 0x06 createEntity wrapper',
         'src/internal/protocol/builders_b.go', r'BuildCreateEntity'),
    ]),
    (r'^merc/0082$', [
        ('0082 charDetail rows in create-resp window',
         'src/internal/server/server_login.go', r'sendCharDetailRows'),
    ]),
    (r'^merc/0081$', [
        ('0081 charCount in create-resp window',
         'src/internal/server/server_login.go', r'sendCharDetailRows'),
    ]),
]

GO_FILES = None  # lazy list of (relpath, text) under src/


def _go_texts(src_root):
    global GO_FILES
    if GO_FILES is None:
        GO_FILES = []
        for dirpath, _dirs, files in os.walk(src_root):
            for f in files:
                if f.endswith('.go'):
                    p = os.path.join(dirpath, f)
                    try:
                        GO_FILES.append((os.path.relpath(p, REPO),
                                         open(p, errors='ignore').read()))
                    except OSError:
                        pass
    return GO_FILES


def resolve_suspects(ie_label, src_root):
    """Return [('- path:line — reason',), ...] for an IE class label."""
    out = []
    hints = []
    for pat, hs in FRAME_HINTS:
        if re.match(pat, ie_label):
            hints = hs
            break
    if not hints:
        # fallback: grep the raw IE hex token (e.g. '0082') across src/
        tok = ie_label.split('/')[-1]
        hints = [('frames carrying IE %s' % tok, None, tok)]
    for reason, path, rx in hints:
        if path is None:
            for rel, text in _go_texts(src_root):
                for i, line in enumerate(text.splitlines(), 1):
                    if re.search(rx, line):
                        out.append('%s:%d — %s' % (rel, i, reason))
                        break
        else:
            full = os.path.join(REPO, path)
            if not os.path.isfile(full):
                out.append('%s:0 — %s (FILE NOT FOUND)' % (path, reason))
                continue
            for i, line in enumerate(open(full, errors='ignore'), 1):
                if re.search(rx, line):
                    out.append('%s:%d — %s' % (path, i, reason))
                    break
            else:
                out.append('%s:0 — %s (anchor %r not found)' % (path, reason, rx))
    return out


def slugify(s):
    return re.sub(r'[^a-z0-9.-]+', '-', s.lower()).strip('-')


def write_ticket(out_dir, tickets_new, label, ticket_id, title, body, digest_key):
    date = datetime.date.today().isoformat()
    fname = '%s-%s-%s.md' % (date, slugify(label), slugify(ticket_id))
    path = os.path.join(out_dir, fname)
    # digest over the stable core (digest_key) so re-runs with a fresh
    # timestamp still hash equal and are reported as unchanged
    digest = hashlib.sha256(digest_key.encode()).hexdigest()[:12]
    marker = 'ticket-sha256: %s' % digest
    content = '# %s\n\n%s\n' % (title, body.rstrip() + '\n')
    content = content.rstrip('\n') + '\n\nticket-sha256: %s\n' % digest
    if os.path.isfile(path):
        if marker in open(path).read():
            tickets_new.append((path, 'unchanged'))
            return path
    with open(path, 'w') as f:
        f.write(content)
    tickets_new.append((path, 'written'))
    return path


TICKET_HEADER = """- 生成: tools/ticket_pipeline.py {mode} @ {now}
- inputs: A={a} B={b}
- pipeline run: label={label}

## 現象
{phenomenon}

## 嫌疑
{suspects}

## 建議修法
<!-- triager fills in -->
"""


def census_class_divergences(a_path, b_path, count_threshold):
    fa = frmcmp.frames_from_file(a_path)
    fb = frmcmp.frames_from_file(b_path)
    ca = {}
    cb = {}
    sa = {}
    sb = {}
    for n, d, bts in fa:
        k = frmcmp.classify(bts)[0]
        ca[k] = ca.get(k, 0) + 1
        sa.setdefault(k, bts)
    for n, d, bts in fb:
        k = frmcmp.classify(bts)[0]
        cb[k] = cb.get(k, 0) + 1
        sb.setdefault(k, bts)
    divs = []
    for k in sorted(set(ca) | set(cb)):
        na, nb = ca.get(k, 0), cb.get(k, 0)
        if na and not nb:
            divs.append((k, 'only_in_A', na, nb, sa[k]))
        elif nb and not na:
            divs.append((k, 'only_in_B', na, nb, sb[k]))
        elif na != nb and count_threshold and abs(na - nb) >= count_threshold:
            divs.append((k, 'count_diff', na, nb, sb.get(k) or sa.get(k)))
    return divs, len(fa), len(fb)


def run_census(args, tickets_new):
    divs, na_total, nb_total = census_class_divergences(args.a, args.b, args.count_threshold)
    for k, kind, na, nb, sample in divs:
        suspects = resolve_suspects(k, args.src)
        a_name, b_name = os.path.relpath(args.a, REPO), os.path.relpath(args.b, REPO)
        phenomenon = ('frmcmp census: A=%s (%d frames)  B=%s (%d frames)\n'
                      '- `%s`: A=%d  B=%d  → **%s**\n'
                      '- sample frame: `%s`'
                      % (a_name, na_total, b_name, nb_total, k, na, nb, kind,
                         sample.hex()[:160]))
        body = TICKET_HEADER.format(
            mode='census', now=datetime.datetime.now().isoformat(timespec='seconds'),
            a=a_name, b=b_name, label=args.label, phenomenon=phenomenon,
            suspects='\n'.join('- %s' % s for s in suspects) or '- (none resolved)')
        title = 'Divergence [%s]: %s (%s)' % (args.label, k, kind)
        write_ticket(args.out, tickets_new, args.label, '%s-%s' % (kind, k), title, body,
                     '%s\n%s\n%s' % (title, phenomenon, body.split('## 嫌疑')[1]))
    return len(divs)


def parity_regressions(b, f, matrix_b, matrix_f, metric_threshold):
    regs = []
    if f['orig_total'] != b['orig_total']:
        regs.append(('orig_total-changed', 'orig_total',
                     b['orig_total'], f['orig_total'], 'must be unchanged'))
    if f['matched'] < b['matched']:
        regs.append(('matched-drop', 'matched', b['matched'], f['matched'],
                     'matched must not drop'))
    if f['parity_metric'] < b['parity_metric'] - metric_threshold:
        regs.append(('parity_metric-drop', 'parity_metric',
                     b['parity_metric'], f['parity_metric'],
                     'parity_metric must not drop (threshold %g)' % metric_threshold))
    if f.get('hot_missing', 0) > b.get('hot_missing', 0) + metric_threshold * 1000:
        regs.append(('hot_missing-rise', 'hot_missing',
                     b.get('hot_missing', 0), f.get('hot_missing', 0),
                     'hot_missing must not rise'))
    # per-module matrix evidence for each regression
    ev = {}
    mb = {r['module']: r for r in matrix_b}
    for r in matrix_f:
        o = mb.get(r['module'])
        if o and r['matched'] < o['matched']:
            ev.setdefault('matched-drop', []).append(
                "module %s: matched %d→%d (missing %d→%d)"
                % (r['module'], o['matched'], r['matched'], o['missing'], r['missing']))
    return regs, ev


def run_parity(args, tickets_new):
    b = json.load(open(args.baseline))
    f = json.load(open(args.fresh))
    bs, fs = b['stats'], f['stats']
    regs, ev = parity_regressions(bs, fs, b.get('matrix', []), f.get('matrix', []),
                                  args.metric_threshold)
    for rid, metric, bv, fv, rule in regs:
        phenomenon = ('parity regression: `%s` %s → %s (%s)'
                      % (metric, bv, fv, rule))
        extra = ev.get(rid, [])
        if extra:
            phenomenon += '\n' + '\n'.join('- %s' % e for e in extra[:20])
        suspects = ['docs/parity.json (baseline) vs %s (fresh) — '
                    'regen index via `make parity`; suspects from matrix rows above'
                    % os.path.relpath(args.fresh, REPO)]
        body = TICKET_HEADER.format(
            mode='parity', now=datetime.datetime.now().isoformat(timespec='seconds'),
            a=os.path.relpath(args.baseline, REPO), b=os.path.relpath(args.fresh, REPO),
            label=args.label, phenomenon=phenomenon,
            suspects='\n'.join('- %s' % s for s in suspects))
        title = 'Divergence [%s]: parity %s regression' % (args.label, metric)
        write_ticket(args.out, tickets_new, args.label, 'parity-%s' % rid, title, body,
                     '%s\n%s' % (title, phenomenon))
    return len(regs)


def run_gate(args, tickets_new):
    if not os.path.isfile(args.fresh):
        # gate died before the parity stage (build/vet/test) — emit a gate ticket
        now = datetime.datetime.now().isoformat(timespec='seconds')
        title = 'Divergence [%s]: gate FAIL at %s stage' % (args.label, args.stage)
        body = TICKET_HEADER.format(
            mode='gate', now=now, a='-', b='-', label=args.label,
            phenomenon='`make gate` failed at the **%s** stage; parity fresh run '
                       '(%s) not produced, so no parity diff available.' % (args.stage, args.fresh),
            suspects='- `make %s` locally to reproduce; offending change is the '
                     'newest commit touching src/ (`git log -1 --stat src/`)' % args.stage)
        write_ticket(args.out, tickets_new, args.label, 'gate-fail-%s' % args.stage,
                     title, body, '%s\n%s' % (title, body.split('## 現象')[1]))
        print('gate FAIL (%s stage, no parity fresh) → ticket written to %s'
              % (args.stage, args.out))
        return 2
    r = subprocess.run([sys.executable,
                        os.path.join(REPO, 'tools', 'parity_gate_check.py'),
                        args.baseline, args.fresh], capture_output=True, text=True)
    sys.stdout.write(r.stdout)
    sys.stderr.write(r.stderr)
    if r.returncode != 0:
        n = run_parity(args, tickets_new)
        print('gate FAIL → %d parity ticket(s) written to %s' % (n, args.out))
    return r.returncode


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = ap.add_subparsers(dest='cmd', required=True)

    ac = sub.add_parser('census', help='frmcmp census A vs B → tickets')
    ac.add_argument('a', help='capture A (ORIG replay log)')
    ac.add_argument('b', help='capture B (Go capture log)')
    ac.add_argument('--label', default='census')
    ac.add_argument('--out', default=os.path.join(REPO, 'docs', 'tickets'))
    ac.add_argument('--src', default=os.path.join(REPO, 'src'))
    ac.add_argument('--count-threshold', type=int, default=0,
                    help='also ticket count-diff classes with |Δ| >= N (default: off)')

    for name in ('parity', 'gate'):
        apx = sub.add_parser(name, help='%s diff → tickets' % name)
        apx.add_argument('--baseline', default=os.path.join(REPO, 'docs', 'parity.json'))
        apx.add_argument('--fresh', default=os.path.join(REPO, 'run', 'parity-gate', 'parity.json'))
        apx.add_argument('--label', default=name)
        apx.add_argument('--out', default=os.path.join(REPO, 'docs', 'tickets'))
        apx.add_argument('--src', default=os.path.join(REPO, 'src'))
        apx.add_argument('--metric-threshold', type=float, default=0.0,
                         help='tolerance before calling parity_metric a regression')
        if name == 'gate':
            apx.add_argument('--stage', default='parity', choices=['build', 'vet', 'test', 'parity'],
                             help='gate stage that failed (for pre-parity failures)')

    args = ap.parse_args()
    os.makedirs(args.out, exist_ok=True)
    tickets_new = []
    if args.cmd == 'census':
        n = run_census(args, tickets_new)
    elif args.cmd == 'parity':
        n = run_parity(args, tickets_new)
    else:
        sys.exit(run_gate(args, tickets_new))
    print('ticket_pipeline: %d divergence ticket(s) (%d written, %d unchanged) → %s'
          % (n, sum(1 for _, s in tickets_new if s == 'written'),
             sum(1 for _, s in tickets_new if s == 'unchanged'), args.out))
    for p, s in tickets_new:
        print('  [%s] %s' % (s, p))


if __name__ == '__main__':
    main()
