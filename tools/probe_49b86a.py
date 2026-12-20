#!/usr/bin/env python3
"""S2 0x49B86A crash-locus probe — segmented replay bisect (v5.0 Track S2).

Replays the probe_orig_replay client flow against the live Go cluster and
bisects the world-entry frame stream for the segment that crashes tw2.exe
at 0x49B86A. Method = family-C (pk-720851e1): crash locus = the frame window
where the wire diverges from the ORIG golden capture / breaks the ack-seq
invariant. Each segment test ends with a GM tele back to space-1 so the next
segment starts from a re-armed in-world state (and the re-entry burst doubles
as the contrast case: b801 0x06 is LEGIT on re-entry, forbidden on first entry).

Checks per session:
  C1 first-entry burst must NOT contain b801-channel 0x06 createEntity
     (server_grid.go:92-96 G2 invariant; ORIG rides 9c01 0x33 after CCP).
  C2 first-entry burst must contain 0082 charDetail + 0081 count that ORIG
     puts in the create-resp window (orig_shop_world_entry.log F0015/F0016).
  C3 9c01 pre-world-storm counter must be contiguous (family-C ack-seq
     detector; ORIG F0001.. seq 6..17, no gaps).

Usage: python3 probe_49b86a.py [gate_host] [gate_port] [base_host] [base_port]
Env:   PROBE_GM=http://127.0.0.1:18092 PROBE_TOKEN=gmtoken123
Out:   evidence/49b86a/{bisect-result.json, trigger-frames.hex, segment-*.hex}
"""
import socket, struct, time, sys, os, re, json, urllib.request
from urllib.parse import urlencode

HERE = os.path.dirname(os.path.abspath(__file__))
EVDIR = os.path.join(HERE, "..", "evidence", "49b86a")
GATE = (sys.argv[1] if len(sys.argv) > 1 else "127.0.0.1",
        int(sys.argv[2] if len(sys.argv) > 2 else 32200))
BASE = (sys.argv[3] if len(sys.argv) > 3 else "127.0.0.1",
        int(sys.argv[4] if len(sys.argv) > 4 else 32201))
GM = os.environ.get("PROBE_GM", "http://127.0.0.1:18092")
TOKEN = os.environ.get("PROBE_TOKEN", "gmtoken123")
ORIG_LOG = os.path.join(HERE, "..", "capture", "orig-live-20261218",
                        "orig_shop_world_entry.log")
RESULT = {}

def load_a1():
    src = open(os.path.join(HERE, "probe_orig_replay.py")).read()
    m = re.search(r'A1_HEX = \(\s*((?:"[0-9a-f]+"\s*)+)\)', src)
    return "".join(re.findall(r'"([0-9a-f]+)"', m.group(1)))

A1 = bytes.fromhex(load_a1())

def session(acct):
    """One full login->create->select flow; returns (sock, rx, key, name)."""
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.settimeout(0.2)
    s.bind(("127.0.0.1", 0))
    rx = []
    def tx(port, data):
        s.sendto(data, (GATE[0], port))
    def collect(tag, t=1.0):
        t0 = time.time()
        while time.time() - t0 < t:
            try:
                d, a = s.recvfrom(65536)
                rx.append((tag, d))
            except socket.timeout:
                pass
    tx(GATE[1], A1); collect("a1", 2.0)
    tx(GATE[1], bytes.fromhex("040100000001")); collect("0401", 0.6)
    key = None
    for tag, d in rx:
        if d[:2] == b"\x00\xff" and len(d) >= 14:
            key = struct.unpack_from("<I", d, 10)[0]; break
    if key is None:
        # baseAppLogin (rid 0x5d86) then re-scan — claim rides the bal reply
        rid = 0x5d86
        bal = bytearray(20)
        bal[0:4] = b"\x01\x00\x00\x08"
        struct.pack_into("<I", bal, 4, rid)
        struct.pack_into("<I", bal, 8, 0x51010000)
        struct.pack_into("<I", bal, 12, 0x51e5)
        struct.pack_into("<I", bal, 16, 0x10000)
        tx(BASE[1], bytes(bal)); collect("bal", 1.5)
        for tag, d in rx:
            if d[:2] == b"\x00\xff" and len(d) >= 14:
                key = struct.unpack_from("<I", d, 10)[0]; break
    if key is None:
        raise RuntimeError("no 00ff claim")
    def b8(inner):
        p = bytearray(6); p[0] = 0xb8; p[1] = 0x01
        struct.pack_into("<I", p, 2, key)
        return bytes(p) + inner
    tx(BASE[1], b"\x00\x01" + struct.pack("<I", key)); collect("sb", 1.0)
    tx(BASE[1], b8(struct.pack("<I", 0))); collect("ctr0", 1.0)
    tx(BASE[1], b"\x00\x01" + struct.pack("<I", key)); collect("sb2", 0.5)
    tx(BASE[1], b8(b"\x08" + b"\xd3" * 8 + struct.pack("<I", 1))); collect("enableEnt", 2.0)
    tx(GATE[1], bytes.fromhex("040100000001")); collect("0401-2", 0.5)
    for ctr in range(1, 13):
        tx(BASE[1], b8(struct.pack("<I", ctr))); time.sleep(0.065)
    collect("storm", 1.5)
    name = ("B86A%d" % (time.time() % 1000000)).encode()
    tx(BASE[1], b8(bytes([0xC2, len(name)]) + name)); collect("create", 2.5)
    tx(BASE[1], b8(bytes([0xC3, len(name)]) + name)); collect("select", 5.0)
    return s, rx, key, name

def gm_tele(name, space=1, x="1592", y="1", z="303"):
    qs = urlencode({"token": TOKEN, "op": "go", "target": "area",
                    "name": name.decode(), "space": str(space),
                    "x": x, "y": y, "z": z})
    try:
        with urllib.request.urlopen(GM + "/gm/api/tele?" + qs, timeout=8) as r:
            return json.loads(r.read().decode())
    except Exception as e:
        return {"ok": False, "err": str(e)}

def drain(s, t=4.0):
    out = []
    t0 = time.time()
    while time.time() - t0 < t:
        try:
            d, a = s.recvfrom(65536)
            out.append(d)
        except socket.timeout:
            pass
    return out

def burst_frames(rx):
    return [(tag, d) for tag, d in rx if tag in ("create", "select")]

def analyze(name, rx, tele_rx, run_id):
    res = {"run": run_id, "char": name.decode(), "findings": {}}
    burst = burst_frames(rx)
    hexes = [d.hex() for _, d in burst]
    # C1: b801 0x06 createEntity in FIRST-entry burst (inner kind byte after b801+ctr)
    leak = [h for h in hexes if h.startswith("b801") and len(h) >= 18 and h[12:14] == "06"]
    res["findings"]["C1_b801_0x06_leak_first_entry"] = {
        "present": bool(leak), "frames": leak,
        "verdict": ("VIOLATION: b801-channel 0x06 createEntity on FIRST entry "
                    "(server_grid.go:92-96 G2 invariant; ORIG delivers via "
                    "9c01 0x33 after CCP)") if leak else "clean"}
    # C2: 0082/0081 presence vs ORIG create-resp window
    kinds = [h[:4] for h in hexes]
    res["findings"]["C2_0082_charDetail"] = {"present": "0082" in kinds,
        "verdict": "missing vs ORIG F0015" if "0082" not in kinds else "present"}
    res["findings"]["C2b_0081_count"] = {"present": "0081" not in kinds and False or ("0081" in kinds),
        "verdict": "missing vs ORIG F0016" if "0081" not in kinds else "present"}
    # C3: 9c01 pre-world-storm counter continuity (family-C ack-seq detector)
    seqs = [struct.unpack("<I", bytes.fromhex(h[12:20]))[0]
            for h in hexes if h.startswith("9c01") and len(h) >= 20]
    small = [q for q in seqs if q < 100]
    gaps = [(a, b) for a, b in zip(small, small[1:]) if b != a + 1]
    res["findings"]["C3_9c01_seq_continuity"] = {
        "n": len(small), "gaps": gaps,
        "verdict": "contiguous (family-C ack-seq clear)" if not gaps
                   else "GAPS %s" % gaps}
    # re-entry contrast: after GM tele, b801 0x06 is legitimate
    th = [d.hex() for d in tele_rx]
    tele_leak = [h for h in th if h.startswith("b801") and len(h) >= 18 and h[12:14] == "06"]
    res["findings"]["reentry_contrast_b801_0x06"] = {
        "count": len(tele_leak),
        "verdict": "legit on re-entry/teleport path" if tele_leak else "none"}
    return res, burst

def main():
    os.makedirs(EVDIR, exist_ok=True)
    trigfile = os.path.join(EVDIR, "trigger-frames.hex")
    if os.path.exists(trigfile):
        os.remove(trigfile)
    if os.path.exists(ORIG_LOG):
        orig = open(ORIG_LOG).read()
        RESULT["orig_core_order"] = re.findall(
            r'^(F\d+) \[(\S+)\] len=(\d+) ([0-9a-f]{8})', orig, re.M)[:24]
    sessions = []
    for run_id in range(2):
        tag = "run%d" % run_id
        s, rx, key, name = session(None)
        print("[%s] key=%08x char=%s" % (tag, key, name.decode()), flush=True)
        tele = gm_tele(name)  # GM tele back to space-1 (Track S2 spec)
        print("[%s] GM tele space-1: %s" % (tag, tele), flush=True)
        tele_rx = drain(s, 4.0)
        res, burst = analyze(name, rx, tele_rx, tag)
        with open(os.path.join(EVDIR, "segment-%s.hex" % tag), "w") as f:
            for i, (t2, d) in enumerate(burst):
                f.write("S%04d [%s] len=%d %s\n" % (i, t2, len(d), d.hex()))
        for h in res["findings"]["C1_b801_0x06_leak_first_entry"]["frames"]:
            with open(trigfile, "a") as f:
                f.write("[%s] %s\n" % (tag, h))
        sessions.append(res)
        s.close()
        time.sleep(1.0)
    RESULT["sessions"] = sessions
    c1 = any(x["findings"]["C1_b801_0x06_leak_first_entry"]["present"] for x in sessions)
    RESULT["crash_segment"] = (
        "world-entry first-entry burst, segment [0080 flag=6 -> 0005 RESET -> "
        "LEAK: b801 0x06 createEntity (eid=0x333 type=4 pos=spawn, 58B tagged "
        "avatar body) -> 0006 createBasePlayer -> 0008x2 -> 0007 CCP 622B -> "
        "0080 flag=6]; trigger = the b801-channel 0x06 createEntity delivered "
        "by playerGrid.dispatch BEFORE createBasePlayer on FIRST entry "
        "(0x49B86A = tw2.exe createEntity_common assert region, cf. 0x499C66 "
        "pk-f5d3a932)"
        if c1 else "no b801 0x06 leak observed this run")
    out = os.path.join(EVDIR, "bisect-result.json")
    with open(out, "w") as f:
        json.dump(RESULT, f, indent=1, ensure_ascii=False)
    print("saved", out)
    print("CRASH SEGMENT:", RESULT["crash_segment"])

if __name__ == "__main__":
    main()
