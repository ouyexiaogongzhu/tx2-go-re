#!/usr/bin/env python3
"""Lane ㊻ bd-nobuilder-scan: 0x2b/0x5a/0x5b sender rescan across ORIG Go exes.

Single streaming objdump pass per exe; per-exe symbol map via `go tool nm`.
Scans:
  A. BEMS caller census: every call to tx2/internal/protocol.BuildEntityClientMethodSub,
     capture 16-line context; extract candidate sub-id immediates.
  B. Global immediate writes: mov[bwlq] $0x2b/$0x5a/$0x5b -> RIP-relative global.
  C. Slot xrefs: any insn referencing tw2server slots 0x19d7090/0x19d7100/0x19d70f8.
  D. All-immediate census: any insn with $0x2b/$0x5a/$0x5b (capped), grouped by function.
Stdlib only. Writes JSON evidence + summary to --out.
"""
import subprocess, re, json, os, sys, glob
from collections import defaultdict, deque

BIN11 = os.path.expanduser("~/code/tx2djserver/tw2106serverc-v1.1/bin")
EXES = sorted(glob.glob(os.path.join(BIN11, "*.exe")))
EXES.append(os.path.expanduser("~/code/tx2djserver/tw2106serverc-v1.0/bin/tw2server.exe"))
SUBS = (0x2B, 0x5A, 0x5B)
SLOTS = (0x19D7090, 0x19D7100, 0x19D70F8)
CTX = 16
IMM_CAP = 4000  # per value per exe

RE_FUNC = re.compile(r"^([0-9a-f]+) <(.+)>:$")
RE_INSN = re.compile(r"^\s*([0-9a-f]+):\t(.+?)\s*(?:#.*)?\s*$")
RE_CMT = re.compile(r"#\s*([0-9a-f]+)")
RE_CALL = re.compile(r"^\s*call\s+([0-9a-f]+)")
RE_IMM = re.compile(r"\$0x([0-9a-f]+),")
RE_GLOBALW = re.compile(r"mov[bwlq]\s+\$0x([0-9a-f]+),0x[0-9a-f]+\(%rip\)")


def nm_funcs(path):
    out = subprocess.run(["go", "tool", "nm", path], capture_output=True,
                         text=True, errors="replace").stdout
    addrs = {}
    for line in out.splitlines():
        m = re.match(r"^\s*([0-9a-f]+)\s+\S+\s+(\S+)$", line)
        if m:
            addrs[int(m.group(1), 16)] = m.group(2)
    return addrs


def func_of(addrs_sorted, names, a):
    import bisect
    i = bisect.bisect_right(addrs_sorted, a) - 1
    if i < 0:
        return None
    return names[addrs_sorted[i]]


def scan_exe(path):
    names = nm_funcs(path)
    keys = sorted(names)
    bems = [a for a, n in names.items() if n.endswith("protocol.BuildEntityClientMethodSub")]
    bems_addr = bems[0] if bems else None

    bems_calls = []          # dict(site, func, ctx)
    global_writes = defaultdict(list)   # value -> list(site, target, func, insn)
    slot_refs = []                       # site, target, func, insn
    imm_hits = defaultdict(list)         # value -> list(site, func, insn) (capped)
    imm_cap_hit = defaultdict(bool)

    cur = None
    cur_name = None
    last = deque(maxlen=CTX)

    p = subprocess.Popen(["objdump", "-d", "--no-show-raw-insn", path],
                         stdout=subprocess.PIPE, text=True, errors="replace")
    for line in p.stdout:
        fh = RE_FUNC.match(line)
        if fh:
            cur = int(fh.group(1), 16)
            cur_name = fh.group(2)
            last.clear()
            continue
        m = RE_INSN.match(line)
        if not m:
            continue
        site = int(m.group(1), 16)
        insn = m.group(2).strip()
        fn = cur_name or func_of(keys, names, site)
        rec = (site, fn, insn)

        cm = RE_CMT.search(line)
        tgt = int(cm.group(1), 16) if cm else None

        if tgt is not None and tgt in SLOTS:
            slot_refs.append({"site": hex(site), "func": fn, "insn": insn,
                              "slot": hex(tgt)})

        gw = RE_GLOBALW.match(insn)
        if gw:
            v = int(gw.group(1), 16)
            if v in SUBS:
                global_writes[v].append({"site": hex(site), "target": hex(tgt) if tgt else None,
                                         "func": fn, "insn": insn})

        if bems_addr is not None:
            call = RE_CALL.match(insn)
            if call and int(call.group(1), 16) == bems_addr:
                bems_calls.append({"site": hex(site), "func": fn,
                                   "ctx": list(last)})

        im = RE_IMM.search(insn)
        if im:
            v = int(im.group(1), 16)
            if v in SUBS:
                if len(imm_hits[v]) < IMM_CAP:
                    imm_hits[v].append({"site": hex(site), "func": fn, "insn": insn})
                else:
                    imm_cap_hit[v] = True

        last.append(f"{site:x} {insn}")
    p.wait()

    # post: extract candidate sub-id immediates per BEMS caller
    for c in bems_calls:
        cands = defaultdict(list)
        for l in c["ctx"]:
            mm = re.match(r"^([0-9a-f]+) (.+)$", l)
            if not mm:
                continue
            for im in RE_IMM.finditer(mm.group(2)):
                cands[int(im.group(1), 16)].append(mm.group(2))
        c["hit"] = {hex(v): cands[v] for v in SUBS if v in cands}
        c["imm_sample"] = {hex(v): cands[v][:2] for v in sorted(cands) if v not in SUBS}
        if not c["hit"]:
            c.pop("ctx", None)
    return {
        "exe": os.path.basename(path),
        "path": path,
        "nfuncs": len(names),
        "bems_addr": hex(bems_addr) if bems_addr else None,
        "bems_calls": bems_calls,
        "n_bems_calls": len(bems_calls),
        "global_writes": {hex(k): v for k, v in global_writes.items()},
        "slot_refs": slot_refs,
        "imm_hits": {hex(k): v for k, v in imm_hits.items()},
        "imm_capped": {hex(k): v for k, v in imm_cap_hit.items()},
    }


def main():
    outdir = sys.argv[1]
    os.makedirs(outdir, exist_ok=True)
    summary = []
    for path in EXES:
        r = scan_exe(path)
        with open(os.path.join(outdir, r["exe"] + ".json"), "w") as f:
            json.dump(r, f, indent=1)
        hit_calls = [c for c in r["bems_calls"] if c["hit"]]
        summary.append({
            "exe": r["exe"], "nfuncs": r["nfuncs"], "bems": r["bems_addr"],
            "n_bems_calls": r["n_bems_calls"],
            "calls_hit_2b_5a_5b": [
                {"site": c["site"], "func": c["func"], "hit": c["hit"]} for c in hit_calls],
            "global_writes": r["global_writes"],
            "slot_refs": len(r["slot_refs"]),
            "imm_counts": {k: len(v) for k, v in r["imm_hits"].items()},
            "imm_capped": r["imm_capped"],
        })
        print(f"done {r['exe']}: bems={r['bems_addr']} calls={r['n_bems_calls']} "
              f"gw={ {k: len(v) for k, v in r['global_writes'].items()} } "
              f"slots={len(r['slot_refs'])} imm={ {k: len(v) for k, v in r['imm_hits'].items()} }",
              flush=True)
    with open(os.path.join(outdir, "summary.json"), "w") as f:
        json.dump(summary, f, indent=1)
    print("SUMMARY WRITTEN")


if __name__ == "__main__":
    main()
