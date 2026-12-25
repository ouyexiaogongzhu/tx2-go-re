#!/usr/bin/env python3
"""crashdump.py — read a Windows minidump (MDMP) with nothing but struct.

What it prints
  DMP     header / stream directory summary, module count, thread count
  EXC     exception code + name, exception address, NumberParameters,
          ExceptionInformation[0..] (for 0xC0000005: [0]=read/write/dep,
          [1]=fault address), thread id
  REG     x86 or amd64 CONTEXT registers of the faulting thread
  STACK   the dwords around ESP (default 128 dwords = 512B) and, for every
          dword that lands inside a module image, the `RET` candidate annotated
          as module+offset
  DISASM  (--exe <pe>) capstone: <=32 instructions before and <=32 after the
          crash address, the crash address marked with `>>`
  KNOWN   (--docs <dir>) grep the docs tree for the crash address
          (`460cb3` / `0x460cb3` / `46 0c b3`), one line per hit

This dump family is 32-bit (x86); the offsets below come from the Win32 CONTEXT
layout (edi 0x9c, esi 0xa0, ebx 0xa4, edx 0xa8, ecx 0xac, eax 0xb0, ebp 0xb4,
eip 0xb8, eflags 0xc0, esp 0xc4).  amd64 CONTEXT is handled too, keyed on the
context record size (716 = x86, 1232 = amd64).

Usage
  crashdump.py /tmp/crash-XXXX.dmp [--exe /tmp/tw2-vm.exe] [--docs docs/]
              [--stack-words 128] [--disasm 32] [--json]
"""
import argparse
import json
import os
import re
import struct
import sys

REPO = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", ".."))

EXC_NAMES = {
    0xC0000005: "ACCESS_VIOLATION",
    0xC0000006: "IN_PAGE_ERROR",
    0xC000001D: "ILLEGAL_INSTRUCTION",
    0xC0000025: "NONCONTINUABLE_EXCEPTION",
    0xC0000094: "INTEGER_DIVIDE_BY_ZERO",
    0xC0000095: "INTEGER_OVERFLOW",
    0xC00000FD: "STACK_OVERFLOW",
    0xC0000409: "STACK_BUFFER_OVERRUN",
    0xC000041D: "FATAL_USER_CALLBACK_EXCEPTION",
    0x80000001: "GUARD_PAGE_VIOLATION",
    0x80000003: "BREAKPOINT",
    0x80000004: "SINGLE_STEP",
    0xE06D7363: "CPP_EXCEPTION",
}
AV_OP = {0: "read", 1: "write", 8: "execute(DEP)"}

X86_REGS = [("edi", 0x9C), ("esi", 0xA0), ("ebx", 0xA4), ("edx", 0xA8), ("ecx", 0xAC),
            ("eax", 0xB0), ("ebp", 0xB4), ("eip", 0xB8), ("eflags", 0xC0), ("esp", 0xC4)]
AMD64_REGS = [("rax", 0x78), ("rcx", 0x80), ("rdx", 0x88), ("rbx", 0x90), ("rsp", 0x98),
              ("rbp", 0xA0), ("rsi", 0xA8), ("rdi", 0xB0), ("r8", 0xB8), ("r9", 0xC0),
              ("r10", 0xC8), ("r11", 0xD0), ("r12", 0xD8), ("r13", 0xE0), ("r14", 0xE8),
              ("r15", 0xF0), ("rip", 0xF8), ("eflags", 0x44)]


def u16(b, o):
    return struct.unpack_from("<H", b, o)[0]


def u32(b, o):
    return struct.unpack_from("<I", b, o)[0]


def u64(b, o):
    return struct.unpack_from("<Q", b, o)[0]


def cstr16(d, rva):
    n = u32(d, rva)
    return d[rva + 4:rva + 4 + n].decode("utf-16-le", errors="replace")


class MDMP:
    def __init__(self, data):
        self.d = data
        if data[:4] != b"MDMP":
            raise ValueError("not a minidump (no MDMP signature)")
        self.version = u32(data, 4)
        self.nstreams = u32(data, 8)
        self.dir_rva = u32(data, 12)
        self.timestamp = u32(data, 20)
        self.streams = {}
        for i in range(self.nstreams):
            o = self.dir_rva + i * 12
            st, sz, rva = u32(data, o), u32(data, o + 4), u32(data, o + 8)
            if sz:
                self.streams[st] = (sz, rva)
        self.modules = self._modules()
        self.threads = self._threads()
        self.memranges = self._memranges()

    def _modules(self):
        mods = []
        if 4 not in self.streams:
            return mods
        sz, rva = self.streams[4]
        n = u32(self.d, rva)
        for i in range(n):
            o = rva + 4 + i * 108
            base, size, chk, ts, name_rva = struct.unpack_from("<QIIII", self.d, o)
            try:
                name = cstr16(self.d, name_rva)
            except Exception:
                name = "?"
            mods.append({"base": base, "size": size, "ts": ts, "name": name})
        return mods

    def _threads(self):
        th = []
        if 3 not in self.streams:
            return th
        sz, rva = self.streams[3]
        n = u32(self.d, rva)
        for i in range(n):
            o = rva + 4 + i * 48
            tid = u32(self.d, o)
            stack_start = u64(self.d, o + 16)
            stack_size = u32(self.d, o + 24)
            stack_rva = u32(self.d, o + 28)
            ctx_size = u32(self.d, o + 32)
            ctx_rva = u32(self.d, o + 36)
            th.append({"tid": tid, "stack_start": stack_start, "stack_size": stack_size,
                       "stack_rva": stack_rva, "ctx_size": ctx_size, "ctx_rva": ctx_rva})
        return th

    def _memranges(self):
        rngs = []
        if 9 in self.streams:  # Memory64ListStream
            sz, rva = self.streams[9]
            n = u64(self.d, rva)
            base_rva = u64(self.d, rva + 8)
            cur = base_rva
            for i in range(n):
                o = rva + 16 + i * 16
                start, size = u64(self.d, o), u64(self.d, o + 8)
                rngs.append((start, size, cur))
                cur += size
            return rngs
        if 5 in self.streams:  # MemoryListStream
            sz, rva = self.streams[5]
            n = u32(self.d, rva)
            for i in range(n):
                o = rva + 4 + i * 16
                start, size, mrva = u64(self.d, o), u32(self.d, o + 8), u32(self.d, o + 12)
                rngs.append((start, size, mrva))
        return rngs

    def exception(self):
        if 6 not in self.streams:
            return None
        sz, rva = self.streams[6]
        tid = u32(self.d, rva)
        code = u32(self.d, rva + 8)
        flags = u32(self.d, rva + 12)
        addr = u64(self.d, rva + 24)
        nparams = u32(self.d, rva + 32)
        params = [u64(self.d, rva + 40 + i * 8) for i in range(min(nparams, 15))]
        ctx_size = u32(self.d, rva + 160)
        ctx_rva = u32(self.d, rva + 164)
        return {"tid": tid, "code": code, "flags": flags, "address": addr,
                "nparams": nparams, "params": params,
                "ctx_size": ctx_size, "ctx_rva": ctx_rva}

    def regs(self, ctx_rva, ctx_size):
        c = self.d[ctx_rva:ctx_rva + ctx_size]
        table = X86_REGS if ctx_size == 716 else (AMD64_REGS if ctx_size >= 1232 else X86_REGS)
        out = {}
        for name, off in table:
            if off + 4 <= len(c):
                out[name] = struct.unpack_from("<I", c, off)[0] if ctx_size == 716 \
                    else struct.unpack_from("<Q", c, off)[0]
        return out

    def mem_at(self, addr, nbytes):
        for start, size, rva in self.memranges:
            if start <= addr < start + size:
                off = addr - start
                return self.d[rva + off:rva + off + min(nbytes, size - off)]
        return b""

    def module_of(self, addr):
        for m in self.modules:
            if m["base"] <= addr < m["base"] + m["size"]:
                return m
        return None


# --------------------------------------------------------------------- PE
class PE:
    def __init__(self, path):
        self.data = open(path, "rb").read()
        d = self.data
        if d[:2] != b"MZ":
            raise ValueError("not a PE (no MZ)")
        pe = u32(d, 0x3C)
        if d[pe:pe + 4] != b"PE\x00\x00":
            raise ValueError("not a PE (no PE\\0\\0)")
        self.machine = u16(d, pe + 4)
        nsec = u16(d, pe + 6)
        opt = pe + 24
        self.opt_size = u16(d, pe + 20)
        self.magic = u16(d, opt)
        self.image_base = u32(d, opt + 28) if self.magic == 0x10B else u64(d, opt + 24)
        self.entry = u32(d, opt + 16)
        self.sections = []
        so = opt + self.opt_size
        for i in range(nsec):
            s = d[so + i * 40:so + (i + 1) * 40]
            name = s[:8].rstrip(b"\0").decode(errors="replace")
            vsize, vaddr, rsize, raw = struct.unpack_from("<IIII", s, 8)
            chars = u32(s, 36)
            self.sections.append({"name": name, "vaddr": vaddr, "vsize": vsize,
                                  "raw": raw, "rsize": rsize, "chars": chars})

    def rva_to_off(self, rva):
        for s in self.sections:
            if s["vaddr"] <= rva < s["vaddr"] + max(s["vsize"], s["rsize"]):
                return s["raw"] + (rva - s["vaddr"]), s
        return None, None

    def read_rva(self, rva, n):
        off, _ = self.rva_to_off(rva)
        if off is None:
            return b""
        return self.data[off:off + n]


def disasm(pe, addr, before=32, after=32):
    rva = addr - pe.image_base
    out = []
    try:
        import capstone
    except ImportError:
        return None, "capstone not installed"
    start_rva = max(0, rva - 0x80)
    code = pe.read_rva(start_rva, 0x80 + 0x200)
    if not code:
        return None, "address not mapped in PE sections (rva=0x%x)" % rva
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32 if pe.machine == 0x14C else capstone.CS_MODE_64)
    insns = list(md.disasm(code, pe.image_base + start_rva))
    pre = [i for i in insns if i.address < addr][-before:]
    post = [i for i in insns if i.address >= addr][:after]
    for i in pre:
        out.append((i.address, "%08x  %-8s %s" % (i.address, i.mnemonic, i.op_str), False))
    for i in post:
        out.append((i.address, "%08x  %-8s %s" % (i.address, i.mnemonic, i.op_str),
                    i.address == addr))
    return out, None


def grep_docs(docs_dir, addr):
    """Find the crash address mentioned in docs (460cb3 / 0x460cb3 / 46 0c b3)."""
    h = "%x" % addr
    bytepat = " ".join(h[i:i + 2] for i in range(0, len(h), 2))
    pats = [re.compile(re.escape(h), re.I), re.compile(r"0x" + re.escape(h), re.I),
            re.compile(re.escape(bytepat), re.I)]
    hits = []
    if not docs_dir or not os.path.isdir(docs_dir):
        return hits
    for root, _dirs, files in os.walk(docs_dir):
        for fn in sorted(files):
            if not fn.endswith((".md", ".txt", ".json", ".log", ".py")):
                continue
            p = os.path.join(root, fn)
            try:
                with open(p, encoding="utf-8", errors="replace") as fh:
                    for ln, line in enumerate(fh, 1):
                        if any(pat.search(line) for pat in pats):
                            hits.append((p, ln, line.rstrip()))
            except OSError:
                pass
    return hits


def main():
    ap = argparse.ArgumentParser(description="minidump (MDMP) triage: exception, registers, stack, disasm, docs")
    ap.add_argument("dmp", help="path to the .dmp file")
    ap.add_argument("--exe", default=None, help="PE image to disassemble around the crash address (uses capstone)")
    ap.add_argument("--docs", default=os.path.join(REPO, "docs"), help="docs tree to grep for the crash address")
    ap.add_argument("--stack-words", type=int, default=128, help="how many dwords above ESP to scan")
    ap.add_argument("--disasm", type=int, default=32, help="instructions before/after the crash address")
    ap.add_argument("--no-docs", action="store_true", help="skip the docs grep")
    ap.add_argument("--json", action="store_true")
    args = ap.parse_args()

    data = open(args.dmp, "rb").read()
    md = MDMP(data)
    exc = md.exception()
    if exc is None:
        raise SystemExit("no exception stream in %s" % args.dmp)
    thr = next((t for t in md.threads if t["tid"] == exc["tid"]), None)
    ctx_rva = exc["ctx_rva"] or (thr["ctx_rva"] if thr else 0)
    ctx_size = exc["ctx_size"] or (thr["ctx_size"] if thr else 0)
    regs = md.regs(ctx_rva, ctx_size)
    sp_name = "esp" if "esp" in regs else "rsp"
    ip_name = "eip" if "eip" in regs else "rip"
    sp, ip = regs.get(sp_name, 0), regs.get(ip_name, exc["address"])
    code = exc["code"]
    fault = exc["params"][1] if (code == 0xC0000005 and len(exc["params"]) > 1) else None

    stack = md.mem_at(sp, args.stack_words * 4)
    rets = []
    for i in range(0, len(stack) - 3, 4):
        v = struct.unpack_from("<I", stack, i)[0]
        m = md.module_of(v)
        if m:
            rets.append({"off": i, "addr": v, "module": m["name"], "mod_off": v - m["base"]})

    mod = md.module_of(exc["address"])
    dis, dis_err = (disasm(PE(args.exe), exc["address"], args.disasm, args.disasm) if args.exe else (None, "no --exe"))
    hits = [] if args.no_docs else grep_docs(args.docs, exc["address"])

    if args.json:
        print(json.dumps({
            "dump": args.dmp, "size": len(data), "streams": {str(k): v for k, v in md.streams.items()},
            "modules": len(md.modules), "threads": len(md.threads),
            "exception": {"code": hex(code), "name": EXC_NAMES.get(code, "?"), "address": hex(exc["address"]),
                          "nparams": exc["nparams"], "params": [hex(p) for p in exc["params"]],
                          "fault": hex(fault) if fault is not None else None, "tid": exc["tid"]},
            "regs": {k: hex(v) for k, v in regs.items()},
            "stack_returns": [{"esp_off": r["off"], "addr": hex(r["addr"]), "module": r["module"],
                               "mod_off": hex(r["mod_off"])} for r in rets],
            "crash_module": mod["name"] if mod else None,
            "crash_module_off": hex(exc["address"] - mod["base"]) if mod else None,
            "disasm": {"error": dis_err, "insns": [{"addr": hex(a), "text": t, "crash": c} for a, t, c in dis]} if dis else {"error": dis_err},
            "known_docs": [{"file": p, "line": l, "text": t} for p, l, t in hits],
        }, indent=1, ensure_ascii=False))
        return

    P = print
    P("DMP     %s size=%d streams=%s modules=%d threads=%d" %
      (args.dmp, len(data), sorted(md.streams), len(md.modules), len(md.threads)))
    P("EXC     code=0x%08x %s eip=0x%x fault=%s nparams=%d params=%s tid=0x%x" %
      (code, EXC_NAMES.get(code, "?"), exc["address"],
       ("0x%x (%s)" % (fault, AV_OP.get(exc["params"][0], "?"))) if fault is not None else "-",
       exc["nparams"], " ".join("0x%x" % p for p in exc["params"]), exc["tid"]))
    P("MODULE  %s +0x%x" % ((mod["name"], exc["address"] - mod["base"]) if mod else ("?", 0)))
    order = ["edi", "esi", "ebx", "edx", "ecx", "eax", "ebp", "eip", "eflags", "esp"]
    order = [n for n in order if n in regs] + [n for n in regs if n not in order]
    P("REG     " + " ".join("%s=0x%x" % (n, regs[n]) for n in order))
    P("CTX     size=%d rva=0x%x (%s)" % (ctx_size, ctx_rva, "x86" if ctx_size == 716 else "amd64"))
    P("STACK   %s=0x%x bytes=%d" % (sp_name, sp, len(stack)))
    for i in range(0, min(len(stack), 32), 4):
        P("STACK   +0x%02x  %08x" % (i, struct.unpack_from("<I", stack, i)[0]))
    P("RET     candidates=%d (dwords in [%s, %s+%dB) that fall inside a module)" %
      (len(rets), sp_name, sp_name, len(stack)))
    for r in rets[:24]:
        P("RET     +0x%03x 0x%08x %s+0x%x" % (r["off"], r["addr"], os.path.basename(r["module"]), r["mod_off"]))
    if dis:
        P("DISASM  %s (rva=0x%x) 32 before / 32 after, linear sweep from eip-0x80" %
          (os.path.basename(args.exe), exc["address"] - PE(args.exe).image_base))
        for a, t, is_crash in dis:
            P("DISASM  %s %s" % (">>" if is_crash else "  ", t))
    else:
        P("DISASM  skipped: %s" % dis_err)
    if not args.no_docs:
        P("KNOWN   addr=0x%x hits=%d in %s" % (exc["address"], len(hits), args.docs))
        for p, l, t in hits:
            P("KNOWN   %s:%d: %s" % (os.path.relpath(p, REPO) if p.startswith(REPO) else p, l, t.strip()[:160]))


if __name__ == "__main__":
    main()
