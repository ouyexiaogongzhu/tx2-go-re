#!/usr/bin/env python3
"""stitch4.py — build-clean types.go + stubs.go generation.

- stdlib refs (sync/net/xml/...) get real imports
- cross-pkg tx2 refs (other.Type) get real imports tx2/internal/other
- stripped same-pkg refs whose type def is missing get placeholder aliases
"""
import json, os, re
from collections import defaultdict

ROOT = '/home/vincent/rea-work/tx2-go-re'
EXT = f'{ROOT}/extract'
SRC = f'{ROOT}/src'

STDLIB = {'sync','net','xml','time','http','bytes','io','strconv','strings','fmt',
          'errors','context','os','path','encoding','crypto','hash','bufio','sort',
          'unicode','math','runtime','sync/atomic','net/http','crypto/tls','encoding/json',
          'encoding/xml','compress','container','database','text','reflect','unsafe','sql','cipher','atomic'}

pkgs = set()
sym_by_pkg = defaultdict(list)
for fn in sorted(os.listdir(EXT)):
    if not fn.startswith('symbols-') or not fn.endswith('.txt'):
        continue
    binary = fn[8:-4]
    for line in open(f'{EXT}/{fn}'):
        m = re.match(r'tx2/internal/([a-z0-9]+)\.(.+)', line.strip())
        if m:
            pkgs.add(m.group(1))
            sym_by_pkg[m.group(1)].append((binary, m.group(2)))

types = {}
for fn in sorted(os.listdir(EXT)):
    if not fn.startswith('types-') or not fn.endswith('.json'):
        continue
    try:
        d = json.load(open(f'{EXT}/{fn}'))
    except Exception:
        continue
    for t in d.get('Types', []):
        name = t.get('Str', '')
        if not name or '.' not in name:
            continue
        pkg, _, typ = name.rpartition('.')
        base = pkg.split('/')[0]
        if base not in pkgs or not t.get('Reconstructed'):
            continue
        key = f'{base}.{typ}'
        if key not in types or len(t['Reconstructed']) > len(types[key]):
            types[key] = t['Reconstructed']

os.makedirs(f'{SRC}/internal', exist_ok=True)

def sanitize(fn):
    fn = re.sub(r'\.(func\d+|\d+|fm\d+)$', '', fn)
    fn = re.sub(r'[^\w]', '_', fn)
    return fn or 'todo'

total_t = total_s = 0
for pkg in sorted(pkgs):
    pdir = f'{SRC}/internal/{pkg}'
    os.makedirs(pdir, exist_ok=True)

    ptypes = {k: v for k, v in types.items() if k.startswith(pkg + '.')}
    defined = set()
    bodies = {}
    for key, rec in ptypes.items():
        _, _, typ = key.rpartition('.')
        if typ in defined:
            # keep longest
            if len(rec) > len(bodies.get(typ, '')):
                bodies[typ] = rec
            continue
        defined.add(typ)
        bodies[typ] = rec

    std_imports = set()
    tx2_imports = set()
    stripped_names = set()
    out_types = []
    for typ in sorted(defined):
        rec = bodies[typ]
        rec = re.sub(rf'^type {re.escape(pkg)}\.', 'type ', rec)
        # C-name leak fix: GoReSym sometimes emits `type pkg_Name` (CStr form)
        rec = re.sub(rf'^type {re.escape(pkg)}_(\w+)', r'type \1', rec)
        rec = re.sub(rf'\b{re.escape(pkg)}_(\w+)\b', r'\1', rec)
        # collect cross-pkg tx2 refs before stripping
        for ref in re.findall(r'\b([a-z][a-z0-9]+)\.[A-Z]', rec):
            if ref in pkgs and ref != pkg:
                tx2_imports.add(ref)
            elif ref in STDLIB or '/' in ref:
                std_imports.add(ref)
        # same-pkg stripped refs -> placeholder candidates
        for ref in re.findall(rf'\b{re.escape(pkg)}\.([A-Z]\w*)', rec):
            stripped_names.add(ref)
        rec = rec.replace(f'{pkg}.', '')
        out_types.append(rec + '\n')

    # import name vs declared type name collision → alias import (pkg_imp)
    collisions = tx2_imports & defined
    if collisions:
        new_recs = []
        for rec in out_types:
            for c in collisions:
                rec = rec.replace(f'{c}.', f'{c}_imp.')
            new_recs.append(rec)
        out_types = new_recs

    # placeholders: any bare Cap identifier used in recs or stub receivers but not defined here
    all_recs = '\n'.join(out_types)
    used = set(re.findall(r'\b([A-Z]\w*)\b', all_recs))
    for _src, _sym in sym_by_pkg.get(pkg, []):
        _m = re.match(r'\(\*(\w+)\)\.', _sym)
        if _m:
            used.add(_m.group(1))
    STD_TYPES = {'Time','Duration','Mutex','RWMutex','Once','WaitGroup','Buffer','Conn',
                 'Listener','Error','String','Builder','Writer','Reader','Request','Response',
                 'Client','Server','Addr','IP','TCPAddr','UDPAddr','Dialer','Listener'}
    placeholders = []
    for name in sorted((used - defined) | (stripped_names - defined)):
        if name in STD_TYPES:
            continue
        placeholders.append(f'type {name} = int // placeholder: {pkg}.{name} def missing (empty reconstruction)')

    header = f'// Code generated from GoReSym type recovery (tw2106serverc-v1.1).\npackage {pkg}\n'
    imports = []
    if std_imports:
        imports.append('import (')
        ALIAS = {'xml': 'encoding/xml', 'http': 'net/http', 'json': 'encoding/json',
                 'binary': 'encoding/binary', 'tls': 'crypto/tls', 'atomic': 'sync/atomic',
                 'sql': 'database/sql', 'cipher': 'crypto/cipher'}
        for s in sorted(std_imports):
            imports.append(f'\t"{ALIAS.get(s, s)}"')
        imports.append(')')
    if tx2_imports:
        imports.append('import (')
        for s in sorted(tx2_imports):
            if s in collisions:
                imports.append(f'\t{s}_imp "tx2/internal/{s}"')
            else:
                imports.append(f'\t"tx2/internal/{s}"')
        imports.append(')')
    content = header
    if imports:
        content += '\n'.join(imports) + '\n'
    content += '\n'.join(out_types)
    if placeholders:
        content += '\n// --- placeholders (defs lost in reconstruction) ---\n' + '\n'.join(placeholders) + '\n'
    open(f'{pdir}/types.go', 'w').write(content)
    total_t += len(defined)

    plist = sym_by_pkg.get(pkg, [])
    n_s = 0
    if plist:
        out = [f'// Function stubs recovered from zword sweep symbols.\npackage {pkg}\n']
        seen_m, seen_f = set(), set()
        for src, sym in sorted(set(plist)):
            m2 = re.match(r'\(\*(\w+)\)\.(.+)', sym)
            if m2:
                rcv, rest = m2.groups()
                rest = re.sub(r'\.\d+$', '', rest)
                if '.func' in rest:
                    rest = rest.split('.func')[0]
                fn = sanitize(rest.split('(')[0])
                if not fn or (rcv, fn) in seen_m:
                    continue
                seen_m.add((rcv, fn))
                out.append(f'// recovered from {src}: tx2/internal/{pkg}.{sym}\nfunc (s *{rcv}) {fn}() {{ panic("recovered: todo {pkg}.{sym}") }}\n')
                n_s += 1
            else:
                base = sym.split('.func')[0]
                fn = sanitize(base)
                if not fn or fn in seen_f or fn in defined or fn in tx2_imports:
                    continue
                seen_f.add(fn)
                out.append(f'// recovered from {src}: tx2/internal/{pkg}.{sym}\nfunc {fn}() {{ panic("recovered: todo {pkg}.{sym}") }}\n')
                n_s += 1
        open(f'{pdir}/stubs.go', 'w').write('\n'.join(out))
    total_s += n_s

print(f'TOTAL: {total_t} types, {total_s} stubs across {len(pkgs)} packages')