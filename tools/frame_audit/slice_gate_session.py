#!/usr/bin/env python3
"""Slice login bookkeeping window from Go gate.log (raw lines, diffgate-compatible)."""
from __future__ import annotations

import argparse
import re

LOGIN = re.compile(r'^(\S+) INFO gate login reqID=\d+ account="([^"]*)"')
GATE = re.compile(r"^(\d{4}-\d{2}-\d{2}T[\d:.]+)\s+\S+\s+gate (.*)$")


def payload_from_pending(hdr: str, hex_lines: list[str]) -> bytes | None:
    if not hex_lines:
        return None
    try:
        return bytes.fromhex("".join("".join(l.split()) for l in hex_lines))
    except ValueError:
        return None


def extract_frames(raw: list[str]) -> list[tuple[int, int, bytes]]:
    """Return (start_line, end_line_exclusive, payload) per send frame."""
    frames: list[tuple[int, int, bytes]] = []
    i = 0
    n = len(raw)
    while i < n:
        m = GATE.match(raw[i].rstrip())
        if not m or not m.group(2).startswith("发 "):
            i += 1
            continue
        start = i
        i += 1
        hexls: list[str] = []
        while i < n:
            m2 = GATE.match(raw[i].rstrip())
            if not m2:
                i += 1
                continue
            msg = m2.group(2)
            if msg.startswith("    "):
                hexls.append(msg)
                i += 1
                continue
            break
        pl = payload_from_pending(m.group(2), hexls)
        if pl is not None:
            frames.append((start, i, pl))
    return frames


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("gate_log")
    ap.add_argument("-o", "--out", required=True)
    ap.add_argument("--account", default="v")
    ap.add_argument("--after-ts", default="")
    args = ap.parse_args()

    raw = open(args.gate_log, errors="replace").readlines()
    login_i = None
    for i, line in enumerate(raw):
        m = LOGIN.match(line.rstrip())
        if not m or m.group(2) != args.account:
            continue
        if args.after_ts and m.group(1) < args.after_ts:
            continue
        login_i = i
        break
    if login_i is None:
        raise SystemExit(f"login not found for {args.account!r}")

    chunk = raw[login_i : login_i + 600]
    frames = extract_frames(chunk)
    win: list[tuple[int, int, bytes]] = []
    started = False
    for start, end, pl in frames:
        if len(pl) >= 2 and pl[0] == 0x00 and pl[1] == 0xFF:
            started = True
            win = []
        if not started:
            continue
        win.append((start, end, pl))
        if len(pl) >= 10 and pl[0] == 0x00 and pl[1] == 0x80 and pl[8] == 2:
            break

    if not win:
        raise SystemExit("bookkeeping window empty")

    out_lines: list[str] = []
    for start, end, _ in win:
        out_lines.extend(chunk[start:end])

    open(args.out, "w").writelines(out_lines)


if __name__ == "__main__":
    main()