#!/usr/bin/env python3
"""Resolve (&g_ADDR, LEN) string refs in zword pseudocode to exact PE substrings.

Go stores string constants contiguously; the length literal in the call
disambiguates. Emits per-function string tables as JSON.
"""
import json, os, re, struct, sys, glob

BINS = {
    'tw2server': '/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin/tw2server.exe',
    'tw2mini': '/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin/tw2mini.exe',
    'tw2dbmgr': '/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin/tw2dbmgr.exe',
}
DEC = '/home/vincent/rea-work/tx2-go-re/extract/decompiled'
_cache = {}

def load_pe(path):
    if path in _cache:
        return _cache[path]
    data = open(path, 'rb').read()
    pe = struct.unpack_from('<I', data, 0x3c)[0]
    nsec = struct.unpack_from('<H', data, pe + 6)[0]
    optsz = struct.unpack_from('<H', data, pe + 20)[0]
    magic = struct.unpack_from('<H', data, pe + 24)[0]
    image_base = struct.unpack_from('<Q', data, pe + 24 + 24)[0]
    secs = []
    so = pe + 24 + optsz
    for i in range(nsec):
        o = so + 40 * i
        name = data[o:o+8].rstrip(b'\0').decode(errors='replace')
        vsize, vaddr, rsize, raddr = struct.unpack_from('<IIII', data, o + 8)
        secs.append((name, image_base + vaddr, max(vsize, rsize), raddr, rsize))
    _cache[path] = (data, secs)
    return _cache[path]

def mk_reader(exe):
    data, secs = load_pe(exe)
    def read(va, n):
        for name, base, span, raddr, rsize in secs:
            if base <= va < base + span:
                o = va - base + raddr
                return data[o:o+n]
        return None
    def cstr_nul(va, maxlen=256):
        b = read(va, maxlen)
        if b is None:
            return None
        i = b.find(b'\0')
        if i >= 0:
            b = b[:i]
        try:
            return b.decode('utf-8')
        except UnicodeDecodeError:
            return repr(b)
    return read, cstr_nul

# pattern: &g_HEX followed (within ~40 chars) by , LEN  — Go string arg pairs
PAIR = re.compile(r'&g_([0-9a-f]{4,16})\s*,\s*(\d{1,6})\b')
BARE = re.compile(r'&g_([0-9a-f]{4,16})\b')

def process(pref, exe):
    read, cstr_nul = mk_reader(exe)
    out = {}
    for f in sorted(glob.glob(f'{DEC}/{pref}--*.c')):
        d = json.load(open(f))
        p = d.get('pseudocode', '')
        name = d.get('function', {}).get('name', os.path.basename(f))
        strs = []
        seen = set()
        for m in PAIR.finditer(p):
            va, n = int(m.group(1), 16), int(m.group(2))
            if n > 512:
                continue
            b = read(va, n)
            if b is None:
                continue
            try:
                s = b.decode('utf-8')
            except UnicodeDecodeError:
                s = repr(b)
            key = (va, s)
            if key not in seen:
                seen.add(key)
                strs.append({'va': hex(va), 'len': n, 'text': s})
        # bare refs without length: NUL-terminated read
        for m in BARE.finditer(p):
            va = int(m.group(1), 16)
            s = cstr_nul(va)
            if s and len(s) >= 2 and (va, s) not in seen:
                seen.add((va, s))
                strs.append({'va': hex(va), 'len': None, 'text': s[:200]})
        out[name] = strs
    return out

if __name__ == '__main__':
    pref, exe = sys.argv[1], BINS[sys.argv[2]]
    res = process(pref, exe)
    json.dump(res, open(f'/home/vincent/rea-work/tx2-go-re/extract/strrefs-{pref}.json', 'w'),
              ensure_ascii=False, indent=1)
    tot = sum(len(v) for v in res.values())
    print(f'{pref}: {len(res)} funcs, {tot} string refs')