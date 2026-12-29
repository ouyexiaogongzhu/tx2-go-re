#!/usr/bin/env python3
"""T2 Step 4.5 — dual-source cross check (rev6; capture_path=host only).

Source A = frida probe frames jsonl (client winsock buffers).
Source B = host-side pcap (slirp egress datagrams, IP-fragment-reassembled).
Same-run hex multiset comparison — timestamps are NOT compared across
machines (guest/host clocks are not synced; T10 Step 9.5 measures skew).

Divergence D = pcap payloads with no matching frida frame (pcap-only) plus
frida frames with no matching pcap payload (frida-only). D>0 → stop and
investigate which source lied before proceeding (plan hard gate).

Usage:
  cross_check.py --sourceA frames_run1.jsonl --sourceB run1.pcap \
                 [--ports 32200,32201]
"""
import argparse, json, struct, sys


def read_pcap_udp(path, ports):
    """Return [(dir, payload_hex)] — dir c2s if dstport in ports else s2c."""
    with open(path, "rb") as f:
        data = f.read()
    magic = data[:4]
    if magic == b"\xa1\xb2\xc3\xd4":
        end, nano = ">", False
    elif magic == b"\xd4\xc3\xb2\xa1":
        end, nano = "<", False
    elif magic == b"\xa1\xb2\x3c\x4d":
        end, nano = ">", True
    elif magic == b"\x4d\x3c\xb2\xa1":
        end, nano = "<", True
    else:
        sys.exit("cross_check: not a pcap file: %s" % path)
    linktype = struct.unpack(end + "I", data[20:24])[0]
    off = 24
    frags = {}  # (src,dst,id) -> {offset: bytes}
    out = []

    def ip_total(b):
        ihl = (b[0] & 0xF) * 4
        return ihl, b

    def handle_udp(payload):
        if len(payload) < 8:
            return
        sp, dp = struct.unpack(">HH", payload[:4])  # network order, not pcap order
        if sp in ports:
            out.append(("s2c", payload[8:].hex()))
        elif dp in ports:
            out.append(("c2s", payload[8:].hex()))

    def handle_ip(b):
        if len(b) < 20 or (b[0] >> 4) != 4:
            return
        ihl = (b[0] & 0xF) * 4
        proto = b[9]
        src = b[12:16]; dst = b[16:20]
        frag_off = (struct.unpack(">H", b[6:8])[0] & 0x1FFF) * 8
        more = (b[6] & 0x20) != 0
        ident = struct.unpack(">H", b[4:6])[0]
        payload = b[ihl:]
        if proto != 17:
            return
        if frag_off == 0 and not more:
            handle_udp(payload)
            return
        key = (src, dst, ident)
        frags.setdefault(key, {})[frag_off] = payload
        if not more:  # last fragment — try reassemble
            parts = frags[key]
            total = frag_off + len(payload)
            buf = bytearray(total)
            ok = True
            off = 0
            for o in sorted(parts):
                if o != off:
                    ok = False
                    break
                buf[off:off + len(parts[o])] = parts[o]
                off += len(parts[o])
            del frags[key]
            if ok:
                handle_udp(bytes(buf))

    while off + 16 <= len(data):
        ts_s, ts_f, incl, orig = struct.unpack(end + "IIII", data[off:off + 16])
        off += 16
        pkt = data[off:off + incl]
        off += incl
        if linktype == 1:  # EN10MB
            if len(pkt) < 14:
                continue
            etype = struct.unpack(">H", pkt[12:14])[0]
            body = pkt[14:]
            while etype == 0x8100 and len(body) >= 4:  # vlan
                etype = struct.unpack(">H", body[2:4])[0]
                body = body[4:]
            if etype != 0x0800:
                continue
            handle_ip(body)
        elif linktype == 113:  # LINUX_SLL
            if len(pkt) < 16:
                continue
            etype = struct.unpack(">H", pkt[14:16])[0]
            if etype == 0x0800:
                handle_ip(pkt[16:])
        else:
            sys.exit("cross_check: unsupported linktype %d" % linktype)
    return out


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--sourceA", required=True)
    ap.add_argument("--sourceB", required=True)
    ap.add_argument("--ports", default="32200,32201")
    a = ap.parse_args()
    ports = {int(x) for x in a.ports.split(",")}

    fa = []
    with open(a.sourceA) as f:
        for line in f:
            line = line.strip()
            if not line:
                continue
            r = json.loads(line)
            if r.get("rport") in ports and r.get("hex"):
                fa.append((r.get("dir", "?"), r["hex"]))
    fb = read_pcap_udp(a.sourceB, ports)

    counts = {}
    for d, h in fb:
        counts[(d, h)] = counts.get((d, h), 0) + 1

    matched = 0
    frida_only = 0
    for d, h in fa:
        # why: frida dump can be truncated at MAX_DUMP — allow prefix matching
        # so a truncated client buffer still pairs with its full pcap datagram.
        hit = None
        if counts.get((d, h), 0) > 0:
            hit = (d, h)
        elif len(h) >= 16384 * 2:
            for (dd, hh), c in counts.items():
                if dd == d and c > 0 and (hh.startswith(h) or h.startswith(hh)):
                    hit = (dd, hh)
                    break
        if hit:
            counts[hit] -= 1
            matched += 1
        else:
            frida_only += 1
    pcap_only = sum(c for c in counts.values() if c > 0)
    diverged = frida_only + pcap_only
    print("frames_A=%d frames_B=%d matched=%d diverged=%d frida_only=%d pcap_only=%d"
          % (len(fa), len(fb), matched, diverged, frida_only, pcap_only))
    return 0


if __name__ == "__main__":
    sys.exit(main())
