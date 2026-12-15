#!/usr/bin/env python3
"""Resolve &g_XXXXX address refs in decompiled pseudocode to PE strings."""
import json, os, re, struct, sys, glob

EXE = '/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin/tw2server.exe'
DEC = '/home/vincent/rea-work/tx2-go-re/extract/decompiled'

data = open(EXE, 'rb').read()
pe = struct.unpack_from('<I', data, 0x3c)[0]
nsec = struct.unpack_from('<H', data, pe + 6)[0]
optsz = struct.unpack_from('<H', data, pe + 20)[0]
image_base = struct.unpack_from('<Q', data, pe + 24 + 24)[0]
secs = []
so = pe + 24 + optsz
for i in range(nsec):
    o = so + 40 * i
    name = data[o:o+8].rstrip(b'\0').decode()
    vsize, vaddr, rsize, raddr = struct.unpack_from('<IIII', data, o + 8)
    secs.append((name, image_base + vaddr, vsize, raddr, rsize))

def va2off(va):
    for name, base, vsize, raddr, rsize in secs:
        if base <= va < base + max(vsize, rsize):
            return va - base + raddr
    return None

def cstr(va, maxlen=200):
    o = va2off(va)
    if o is None:
        return None
    e = data.index(b'\0', o) if b'\0' in data[o:o+maxlen] else o + maxlen
    b = data[o:e]
    try:
        return b.decode('utf-8')
    except UnicodeDecodeError:
        return repr(b)

def resolve_file(path):
    d = json.load(open(path))
    p = d.get('pseudocode', '')
    refs = []
    for m in re.finditer(r'&g_([0-9a-f]{4,16})', p):
        va = int(m.group(1), 16)
        s = cstr(va)
        refs.append((hex(va), s))
    # also bare g_ loads without & (data pointers)
    return d.get('function', {}).get('name'), p, refs

if __name__ == '__main__':
    for f in sorted(glob.glob(sys.argv[1])):
        name, p, refs = resolve_file(f)
        print('=' * 10, os.path.basename(f), name)
        seen = set()
        for va, s in refs:
            if s and (va, s) not in seen:
                seen.add((va, s))
                print(f'  {va}: {s[:120]!r}')