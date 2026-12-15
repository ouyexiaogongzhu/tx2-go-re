#!/usr/bin/env python3
"""fixup.py — self-healing loop: go build → parse errors → patch generated files → repeat."""
import os, re, subprocess, sys

SRC = '/home/vincent/rea-work/tx2-go-re/src'
GO = os.path.expanduser('~/opt/go/bin/go')

def build():
    r = subprocess.run([GO, 'build', './...'], cwd=SRC, capture_output=True, text=True)
    return r.returncode, r.stdout + r.stderr

def pkg_dir(pkg):
    return f'{SRC}/internal/{pkg}'

for it in range(8):
    if it == 0:
        # convert all placeholder aliases to defined types (methods need defined types)
        for pkg in os.listdir(f'{SRC}/internal'):
            tf = f'{SRC}/internal/{pkg}/types.go'
            if not os.path.exists(tf):
                continue
            c = open(tf).read()
            nc = re.sub(r'^type (\w+) = int //', r'type \1 int //', c, flags=re.M)
            if nc != c:
                open(tf, 'w').write(nc)
        print('iteration 0: converted aliases to defined types')
    code, out = build()
    if code == 0:
        print(f'iteration {it}: BUILD CLEAN')
        break
    fixed = 0
    # undefined: X  (in package P)
    cur_pkg = None
    for line in out.splitlines():
        m = re.match(r'# tx2/internal/(\w+)', line)
        if m:
            cur_pkg = m.group(1); continue
        m = re.match(r'internal/(\w+)/\w+\.go:\d+:\d+: undefined: (\w+)', line)
        if m and m.group(1) == cur_pkg:
            pkg, name = m.groups()
            tf = f'{pkg_dir(pkg)}/types.go'
            content = open(tf).read()
            if not re.search(rf'^type {name}\b', content, re.M):
                with open(tf, 'a') as f:
                    f.write(f'type {name} int // auto-placeholder (fixup iter {it})\n')
                fixed += 1
        # X redeclared: type in types.go vs func in stubs.go → rename func stub
        m = re.match(r'internal/(\w+)/(\w+)\.go:\d+:\d+: (\w+) redeclared in this block', line)
        if m:
            pkg, _, name = m.groups()
            sf = f'{pkg_dir(pkg)}/stubs.go'
            if os.path.exists(sf):
                content = open(sf).read()
                new = re.sub(rf'^func {name}\(\)', f'func {name}Stub()', content, flags=re.M)
                new = re.sub(rf'{name}\(\) \{{ panic', f'{name}Stub() {{ panic', new)
                if new != content:
                    open(sf, 'w').write(new)
                    fixed += 1
        # X already declared through import → alias import + rewrite refs
        m = re.match(r'internal/(\w+)/\w+\.go:\d+:\d+: (\w+) already declared through import', line)
        if m:
            pkg, name = m.groups()
            tf = f'{pkg_dir(pkg)}/types.go'
            c = open(tf).read()
            if f'{name}_imp' not in c:
                c = re.sub(rf'\b{name}\.', f'{name}_imp.', c)
                c = c.replace(f'\t"tx2/internal/{name}"', f'\t{name}_imp "tx2/internal/{name}"')
                open(tf, 'w').write(c)
                fixed += 1
        # too many errors → keep iterating
    print(f'iteration {it}: {fixed} fixes applied')
    if fixed == 0:
        print('no more auto-fixes; remaining errors:')
        print(out[:2000])
        break
else:
    print('max iterations reached')
    print(out[:2000])