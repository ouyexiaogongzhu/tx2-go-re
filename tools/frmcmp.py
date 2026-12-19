#!/usr/bin/env python3
"""frmcmp.py — tx2 wire frame comparator (pure DATA layer, no code logic).

Separates captured wire DATA from server code LOGIC so divergence hunting is
a one-liner instead of ad-hoc grep/objdump. Two modes:

  census A B        IE-classify frames in capture A and B; show side-by-side
                    counts + frames present in one but not the other.
                    (instantly answers "does ORIG ever send b801 S>C?")

  diff HEXA HEXB    Align two same-type frames, byte-diff with region context.
                    Auto-handles variable-length name node (CCP) by aligning
                    the fixed-length tail, so a name-length difference does
                    not mask real field divergence.

Inputs: origF format ("FRAME origF NNN C>S/S>C len=N <hex>"), raw hex logs,
or a bare hex string. Frames are extracted as the longest hex runs per line.
"""
import re
import sys
from collections import Counter

HEXRUN = re.compile(r"[0-9a-fA-F]{8,}")


def frames_from_file(path):
    """Yield (label, direction, bytes) for each frame in a capture file."""
    out = []
    for line in open(path, errors="ignore"):
        # origF format carries explicit dir
        m = re.search(r"FRAME\s+\S+\s+(\d+)\s+(C>S|S>C)\s+len=(\d+)\s+([0-9a-fA-F]+)", line)
        if m:
            out.append((m.group(1), m.group(2), bytes.fromhex(m.group(4))))
            continue
        for h in HEXRUN.findall(line):
            if len(h) >= 8:
                # direction heuristic: gate send = S>C, recv = C>S
                d = "S>C" if ("send" in line or "S>C" in line) else "C>S"
                out.append((str(len(out)), d, bytes.fromhex(h[: len(h) - len(h) % 2])))
    return out


def classify(b):
    """Return (ie_label, kind) for a frame."""
    if len(b) < 2:
        return ("short", "?")
    if b[0] == 0x9C and b[1] == 0x01 and len(b) >= 7:
        return (f"9c01/ie={b[6]:02x}", "chan")
    if b[0] == 0x98 and b[1] == 0x01 and len(b) >= 6:
        return (f"9801/kind={b[4]:02x}", "push")
    if b[0] == 0xB8 and b[1] == 0x01 and len(b) >= 7:
        return (f"b801/ie={b[6]:02x}", "b801")
    if len(b) >= 2:
        ie = int.from_bytes(b[0:2], "big")
        return (f"merc/{ie:04x}", "merc")
    return ("?", "?")


def census(a, b):
    ca = Counter(classify(f[2])[0] for f in a)
    cb = Counter(classify(f[2])[0] for f in b)
    keys = sorted(set(ca) | set(cb))
    print(f"{'IE':<18}{'A':>6}{'B':>6}   note")
    for k in keys:
        na, nb = ca.get(k, 0), cb.get(k, 0)
        note = ""
        if na and not nb:
            note = "<-- only in A"
        elif nb and not na:
            note = "<-- only in B"
        elif na != nb:
            note = "count differs"
        print(f"{k:<18}{na:>6}{nb:>6}   {note}")


def lcs_suffix(a, b):
    n = min(len(a), len(b))
    i = 0
    while i < n and a[-1 - i] == b[-1 - i]:
        i += 1
    return i


def diff(ha, hb, nameA=None, nameB=None):
    a = bytes.fromhex(re.sub(r"[^0-9a-fA-F]", "", ha))
    b = bytes.fromhex(re.sub(r"[^0-9a-fA-F]", "", hb))
    print(f"A len={len(a)}  B len={len(b)}  (A={classify(a)[0]} B={classify(b)[0]})")

    # Name-aware alignment: the variable-length field is the name node
    # [nameLen u8][name bytes]. Everything outside it (head + fixed tail)
    # must match byte-for-byte if the two frames are the same type.
    def find_node(x, name):
        if name is None:
            return -1, 0
        nb = name if isinstance(name, bytes) else name.encode("latin-1")
        node = bytes([len(nb)]) + nb
        i = x.find(node)
        return (i, len(node)) if i >= 0 else (-1, 0)

    ia, la = find_node(a, nameA)
    ib, lb = find_node(b, nameB)
    if ia >= 0 and ib >= 0:
        headA, tailA = a[: ia + la], a[ia + la :]
        headB, tailB = b[: ib + lb], b[ib + lb :]
        print(f"name node: A@{ia}({la}B)  B@{ib}({lb}B)  -> head+tail aligned")
        diffs = []
        for i in range(min(len(headA), len(headB))):
            if headA[i] != headB[i]:
                diffs.append(("head", i, headA[i], headB[i]))
        for i in range(min(len(tailA), len(tailB))):
            if tailA[i] != tailB[i]:
                diffs.append(("tail", i, tailA[i], tailB[i]))
        if len(headA) != len(headB):
            diffs.append(("head", -1, len(headA), len(headB)))
        if len(tailA) != len(tailB):
            diffs.append(("tail", -1, len(tailA), len(tailB)))
        if not diffs:
            print("  IDENTICAL outside the name node.")
        else:
            print(f"  {len(diffs)} diff(s) outside the name node:")
            for region, off, x, y in diffs[:24]:
                if off >= 0:
                    print(f"    {region}[{off}]: A={x:02x}  B={y:02x}")
                else:
                    print(f"    {region} LEN: A={x}  B={y}")
        return
    # fallback: no name given -> LCP/LCS report
    p = 0
    while p < min(len(a), len(b)) and a[p] == b[p]:
        p += 1
    s = lcs_suffix(a, b)
    print(f"(no name alignment) common prefix={p}B  common suffix={s}B")
    amid = a[p : len(a) - s] if s else a[p:]
    bmid = b[p : len(b) - s] if s else b[p:]
    print(f"  variable middle: A={len(amid)}B  B={len(bmid)}B")


def main():
    if len(sys.argv) < 3:
        print(__doc__)
        sys.exit(1)
    mode = sys.argv[1]
    if mode == "census":
        a = frames_from_file(sys.argv[2])
        b = frames_from_file(sys.argv[3])
        print(f"census: A={sys.argv[2]} ({len(a)} frames)  B={sys.argv[3]} ({len(b)} frames)")
        census(a, b)
    elif mode == "diff":
        # usage: diff HEXA HEXB [nameA nameB]
        hexA, hexB = sys.argv[2], sys.argv[3]
        nameA = sys.argv[4] if len(sys.argv) > 4 else None
        nameB = sys.argv[5] if len(sys.argv) > 5 else None
        diff(hexA, hexB, nameA, nameB)
    else:
        print(__doc__)
        sys.exit(1)


if __name__ == "__main__":
    main()