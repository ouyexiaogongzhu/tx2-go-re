#!/usr/bin/env python3
"""For each decompiled function, resolve every &g_VA data ref to the string it
points at, reading Go contiguous-blob keys correctly (stop before next TW2_)."""
import json, os, re, struct, sys, glob, bisect

BINS = {
    'tw2server': '/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin/tw2server.exe',
    'tw2mini': '/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin/tw2mini.exe',
    'tw2dbmgr': '/home/vincent/code/tx2djserver/tw2106serverc-v1.1/bin/tw2dbmgr.exe',
}
DEC = '/home/vincent/rea-work/tx2-go-re/extract/decompiled'

def load_pe(path):
    data = open(path, 'rb').read()
    pe = struct.unpack_from('<I', data, 0x3c)[0]
    nsec = struct.unpack_from('<H', data, pe + 6)[0]
    optsz = struct.unpack_from('<H', data, pe + 20)[0]
    image_base = struct.unpack_from('<Q', data, pe + 24 + 24)[0]
    secs = []
    so = pe + 24 + optsz
    for i in range(nsec):
        o = so + 40 * i
        name = data[o:o+8].rstrip(b'\0').decode(errors='replace')
        vsize, vaddr, rsize, raddr = struct.unpack_from('<IIII', data, o + 8)
        secs.append((name, image_base + vaddr, max(vsize, rsize), raddr, rsize))
    return data, secs

def mk(exe):
    data, secs = load_pe(exe)
    def off2va(o):
        for name, base, span, raddr, rsize in secs:
            if raddr <= o < raddr + rsize:
                return base + (o - raddr)
        return None
    def va2off(va):
        for name, base, span, raddr, rsize in secs:
            if base <= va < base + span:
                return va - base + raddr
        return None
    return data, secs, va2off

UP = set(b'ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_')

def read_key(data, va2off, va):
    """Read the string token at va. For TW2_ keys stop before the next TW2_."""
    o = va2off(va)
    if o is None:
        return None
    if data[o:o+4] == b'TW2_':
        i = 4
        n = len(data)
        while i < 64 and o + i < n and data[o+i] in UP:
            if data[o+i:o+i+4] == b'TW2_' and i > 0:
                break
            i += 1
        # careful: stop when next chars begin TW2_
        j = 4
        while j < 64 and o + j < n:
            if data[o+j:o+j+4] == b'TW2_':
                break
            if data[o+j] not in UP:
                break
            j += 1
        try:
            return data[o:o+j].decode()
        except Exception:
            return None
    # generic: printable run, stop at NUL or non-text
    i = 0
    while i < 256 and o + i < len(data) and 32 <= data[o+i] < 127:
        i += 1
    if i < 2:
        return None
    return data[o:o+i].decode(errors='replace')

def run(pref, binname):
    data, secs, va2off = mk(BINS[binname])
    out = {}
    PAIR = re.compile(r'&g_([0-9a-f]{4,16})\s*,\s*(\d{1,6})\b')
    BARE = re.compile(r'&g_([0-9a-f]{4,16})\b')
    for f in sorted(glob.glob(f'{DEC}/{pref}--*.c')):
        d = json.load(open(f))
        p = d.get('pseudocode', '')
        name = d.get('function', {}).get('name', os.path.basename(f))
        res, seen = [], set()
        paired = set()
        for m in PAIR.finditer(p):
            va, n = int(m.group(1), 16), int(m.group(2))
            if n > 512:
                continue
            o = va2off(va)
            if o is None:
                continue
            paired.add(va)
            try:
                t = data[o:o+n].decode('utf-8')
            except UnicodeDecodeError:
                t = repr(data[o:o+n])
            if t not in seen:
                seen.add(t)
                res.append(t)
        for m in BARE.finditer(p):
            va = int(m.group(1), 16)
            if va in paired:
                continue
            t = read_key(data, va2off, va)
            if t and t not in seen:
                seen.add(t)
                res.append(t)
        out[name] = res
    json.dump(out, open(f'/home/vincent/rea-work/tx2-go-re/extract/envkeys-{pref}.json', 'w'),
              ensure_ascii=False, indent=1)
    print(pref, len(out), 'funcs;', sum(len(v) for v in out.values()), 'tokens')

if __name__ == '__main__':
    run(sys.argv[1], sys.argv[2])