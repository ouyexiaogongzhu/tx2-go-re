#!/usr/bin/env python3
"""C6 semantic-audit engine: pair ORIG decompiled .c vs Go port, extract signals, grade.

Scope: store + misc packages (itemdata team remotedb guidenpc aoi skilldata questdata proxy actcode).
Outputs re/c6-inventory.json (pairing + signals + heuristic grade) for manual verification pass.
"""
import json, os, re, struct, sys, collections

REPO = '/home/vincent/rea-work/tx2-go-re'
EXE = '/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin/tw2server.exe'
DEC = os.path.join(REPO, 'extract', 'decompiled')
PKGS = ["store", "itemdata", "team", "remotedb", "guidenpc", "aoi",
        "skilldata", "questdata", "proxy", "actcode"]

# ---------- PE string table (from tools/resolve_refs.py logic) ----------
_data = open(EXE, 'rb').read()
_pe = struct.unpack_from('<I', _data, 0x3c)[0]
_nsec = struct.unpack_from('<H', _data, _pe + 6)[0]
_optsz = struct.unpack_from('<H', _data, _pe + 20)[0]
_image_base = struct.unpack_from('<Q', _data, _pe + 24 + 24)[0]
_secs = []
_so = _pe + 24 + _optsz
for _i in range(_nsec):
    _o = _so + 40 * _i
    _vsize, _vaddr, _rsize, _raddr = struct.unpack_from('<IIII', _data, _o + 8)
    _secs.append((_image_base + _vaddr, _vsize, _raddr, _rsize))

def va2off(va):
    for base, vsize, raddr, rsize in _secs:
        if base <= va < base + max(vsize, rsize):
            return va - base + raddr
    return None

_str_cache = {}
def cstr(va, maxlen=300):
    if va in _str_cache:
        return _str_cache[va]
    o = va2off(va)
    s = None
    if o is not None:
        end = _data.find(b'\0', o, o + maxlen)
        if end == -1:
            end = o + maxlen
        try:
            s = _data[o:end].decode('utf-8', 'replace')
        except Exception:
            s = None
    _str_cache[va] = s
    return s

# ---------- .c side ----------
GREF = re.compile(r'&g_([0-9a-f]+)(?:\s*,\s*(0x[0-9a-fA-F]+|\d+))?')
NUM = re.compile(r'\b(0x[0-9a-fA-F]+|\d{2,})\b')
CALL = re.compile(r'\b((?:tx2_internal|runtime|database_sql|encoding_json)[_a-zA-Z0-9]*)\s*\(')

def load_c(pkg):
    out = {}
    d = DEC
    for f in sorted(os.listdir(d)):
        if not f.startswith(pkg + '--') or not f.endswith('.c'):
            continue
        try:
            j = json.load(open(os.path.join(d, f)))
        except Exception:
            continue
        fn = j.get('function', {}).get('name', '')
        if not fn.startswith('tx2/internal/' + pkg + '.'):
            continue
        pseu = j.get('pseudocode', '') or ''
        strings = []
        for m in GREF.finditer(pseu):
            va = int(m.group(1), 16)
            ln = m.group(2)
            s = cstr(va)
            if s is None:
                continue
            if ln is not None:
                try:
                    s = s[:int(ln, 0)]
                except Exception:
                    pass
            strings.append(s)
        out[fn] = dict(
            file=f, addr=j.get('address', ''),
            status=j.get('analysis_status', ''),
            complete=j.get('complete_text', False),
            confidence=(j.get('decompilation', {}) or {}).get('confidence', {}).get('min', ''),
            lines=j.get('decompilation', {}).get('line_count', 0),
            pseu=pseu,
            strings=[s for s in strings if len(s) >= 3],
            nums=sorted(set(x for x in NUM.findall(pseu))),
            calls=sorted(set(x for x in CALL.findall(pseu) if x.startswith('tx2_internal'))),
        )
    return out

# ---------- Go side ----------
FUNC = re.compile(r'^func\s+(?:\(([^)]*)\)\s*)?([A-Za-z_][A-Za-z0-9_]*)\s*\(', re.M)

def go_canon(pkg, recv, name):
    if recv:
        m = re.search(r'\*\s*([A-Za-z_][A-Za-z0-9_]*)', recv) or re.match(r'\s*([A-Za-z_][A-Za-z0-9_]*)', recv)
        if m:
            return 'tx2/internal/%s.(*%s).%s' % (pkg, m.group(1), name)
    return 'tx2/internal/%s.%s' % (pkg, name)

def parse_go(pkg):
    out = {}
    pd = os.path.join(REPO, 'src', 'internal', pkg)
    if not os.path.isdir(pd):
        return out
    for f in sorted(os.listdir(pd)):
        if not f.endswith('.go'):
            continue
        text = open(os.path.join(pd, f)).read()
        lines = text.split('\n')
        for m in FUNC.finditer(text):
            recv, name = m.group(1), m.group(2)
            start = text.count('\n', 0, m.start())
            # body: to next line that is exactly '}' at col 0 after start
            end = start
            depth = None
            for i in range(start, len(lines)):
                if depth is None:
                    depth = lines[i].count('{') - lines[i].count('}')
                else:
                    depth += lines[i].count('{') - lines[i].count('}')
                if depth is not None and depth <= 0 and '{' in ''.join(lines[start:i + 1]):
                    end = i
                    break
            body = '\n'.join(lines[start:end + 1])
            canon = go_canon(pkg, recv, name)
            body_s = re.sub(r'^\s*//.*$', '', body, flags=re.M).strip()
            n_effective = len([l for l in body_s.split('\n') if l.strip()])
            trivial = n_effective <= 4 and ('TODO' in body or 'panic(' in body or n_effective <= 2)
            out[canon] = dict(
                file='src/internal/%s/%s' % (pkg, f), line=start + 1,
                recv=bool(recv), name=name, body=body, nlines=n_effective,
                trivial=trivial,
                strings=[s for s in re.findall(r'"((?:[^"\\]|\\.){3,})"', body) if not s.startswith('%')],
            )
    return out

# ---------- pairing + grading ----------
def norm(k):
    return re.sub(r'[^a-z0-9]', '', k.lower())

def main():
    inv = {}
    summary = {}
    par = json.load(open(os.path.join(REPO, 'docs', 'parity-goresym.json')))
    parity = {r['name']: r for r in par['rows'] if r.get('module') in PKGS or
              (r.get('name', '').startswith('tx2/internal/') and
               r['name'].split('.')[0].replace('tx2/internal/', '') in PKGS)}
    for pkg in PKGS:
        c = load_c(pkg)
        g = parse_go(pkg)
        pairs, c_only, g_only = [], [], []
        gn = {norm(k): k for k in g}
        for cn, cd in c.items():
            key = norm(cn)
            hit = gn.get(key)
            if hit is None:
                # method name suffix match fallback
                tail = cn.rsplit('.', 1)[-1].lower()
                cands = [v for k, v in gn.items() if k.endswith(tail) and len(k) - len(tail) < 8]
                hit = cands[0] if len(cands) == 1 else None
            if hit:
                pairs.append((cn, hit))
            else:
                c_only.append(cn)
        gnset = set(g)
        cset = set(c)
        for cn in g:
            if cn not in cset:
                g_only.append(cn)
        inv[pkg] = dict(
            c={k: {kk: vv for kk, vv in v.items() if kk != 'pseu'} for k, v in c.items()},
            go={k: {kk: vv for kk, vv in v.items() if kk != 'body'} for k, v in g.items()},
            pairs=pairs, c_only=c_only, g_only=g_only,
        )
        summary[pkg] = dict(c=len(c), go=len(g), paired=len(pairs),
                            c_only=len(c_only), g_only=len(g_only))
    json.dump(inv, open(os.path.join(REPO, 're', 'c6-inventory.json'), 'w'), ensure_ascii=False)
    print(json.dumps(summary, indent=1))
    tp = sum(s['paired'] for s in summary.values())
    print('total paired', tp, 'c_only', sum(s['c_only'] for s in summary.values()),
          'g_only', sum(s['g_only'] for s in summary.values()))

if __name__ == '__main__':
    main()
