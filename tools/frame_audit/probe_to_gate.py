#!/usr/bin/env python3
"""Convert probe replay RX lines to synthetic gate.log for diffgate.

Input: probe_orig_replay-style lines:
  [  7.714] RX after-enableEnt len= 10 980184b106b103000000
Also accepts FRAME origF S>C lines from t10_origF.txt.

Output: gate.log lines matching diffgate ParseLog (发 + 4-space hex continuation).
"""
from __future__ import annotations

import argparse
import re
from datetime import datetime, timedelta

RX = re.compile(r"^\[\s*([\d.]+)\]\s+RX\s+.+\s+len=\s*(\d+)\s+([0-9a-fA-f]+)\s*$")
FRAME_SC = re.compile(
    r"^FRAME\s+\S+\s+(\d+)\s+S>C\s+len=(\d+)\s+([0-9a-fA-F]+)\s*$"
)

FOCUS_OPCODES = {0x98, 0x01, 0x00, 0x81, 0x00, 0x80}  # 9801, 0081, 0080


def emit_headers(ts: str, payload: bytes, out) -> str:
    """Write diffgate-compatible duplicate title lines; return primary label."""
    n = len(payload)
    peer = "127.0.0.1:0"
    if len(payload) >= 2 and payload[0] == 0x98 and payload[1] == 0x01:
        out.write(f"{ts} INFO gate 发 clientInterface(b801) {n}B → {peer}\n")
        out.write(f"{ts} INFO gate 发 clientInterface(b801) ({n}B)\n")
        return "clientInterface(b801)"
    if len(payload) >= 2 and payload[0] == 0x9C and payload[1] == 0x01:
        out.write(f"{ts} INFO gate 发 clientInterface(b801) {n}B → {peer}\n")
        out.write(f"{ts} INFO gate 发 clientInterface(b801) ({n}B)\n")
        return "clientInterface(b801)"
    if len(payload) >= 2 and payload[0] == 0x00 and payload[1] == 0xFF:
        out.write(f"{ts} INFO gate 发 id=ff id=ff {n}B → {peer}\n")
        out.write(f"{ts} INFO gate 发 id=ff id=ff ({n}B)\n")
        return "id=ff"
    if len(payload) >= 2 and payload[0] == 0x00 and payload[1] == 0x06:
        out.write(f"{ts} INFO gate 发 id=6 createBasePlayer eid=1 type=0 {n}B → {peer}\n")
        out.write(f"{ts} INFO gate 发 id=6 createBasePlayer eid=1 type=0 ({n}B)\n")
        return "id=6"
    if len(payload) >= 2:
        ie = (payload[0] << 8) | payload[1]
        title = f"id={ie:02x}"
        out.write(f"{ts} INFO gate 发 {title} mercury {n}B → {peer}\n")
        out.write(f"{ts} INFO gate 发 {title} mercury ({n}B)\n")
        return title
    out.write(f"{ts} INFO gate 发 adapted {n}B → {peer}\n")
    out.write(f"{ts} INFO gate 发 adapted ({n}B)\n")
    return "adapted"


def hex_lines(payload: bytes) -> list[str]:
    s = payload.hex()
    parts = [s[i : i + 2] for i in range(0, len(s), 2)]
    lines: list[str] = []
    for i in range(0, len(parts), 16):
        chunk = " ".join(parts[i : i + 16])
        lines.append(chunk)
    return lines


def emit_frame(ts: str, payload: bytes, out) -> None:
    emit_headers(ts, payload, out)
    for chunk in hex_lines(payload):
        # diffgate: message after "gate " must start with four spaces
        out.write(f"{ts} INFO gate     {chunk}\n")


def parse_probe(path: str) -> list[tuple[float, bytes]]:
    frames: list[tuple[float, bytes]] = []
    with open(path, errors="replace") as f:
        for line in f:
            line = line.rstrip("\n")
            m = RX.match(line)
            if m:
                t, ln, hx = float(m.group(1)), int(m.group(2)), m.group(3)
                if ln == 0 or hx.lower() == "none":
                    continue
                b = bytes.fromhex(hx)
                if len(b) != ln and ln > 0:
                    pass
                frames.append((t, b))
                continue
            m = FRAME_SC.match(line)
            if m:
                b = bytes.fromhex(m.group(3))
                frames.append((float(m.group(1)), b))
    return frames


def window_slice(frames: list[tuple[float, bytes]], mode: str) -> list[tuple[float, bytes]]:
    if mode == "full":
        return frames
  # login bookkeeping: first 00ff through last 0080 flag=2 before storm
    out: list[tuple[float, bytes]] = []
    started = False
    for t, b in frames:
        if len(b) >= 2 and b[0] == 0x00 and b[1] == 0xFF:
            started = True
            out = [(t, b)]
            continue
        if not started:
            continue
        out.append((t, b))
        if len(b) >= 10 and b[0] == 0x00 and b[1] == 0x80:
            # charlist 0080: body flag at offset 8 typically
            if b[8] == 2:
                break
    return out if out else frames


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("probe")
    ap.add_argument("-o", "--out", required=True)
    ap.add_argument(
        "--window",
        choices=("bookkeeping", "full"),
        default="bookkeeping",
        help="bookkeeping = 00ff..0080(flag=2)",
    )
    ap.add_argument("--base-ts", default="2026-12-21T12:00:00.000")
    args = ap.parse_args()

    frames = parse_probe(args.probe)
    frames = window_slice(frames, args.window)
    base = datetime.strptime(args.base_ts[:23], "%Y-%m-%dT%H:%M:%S.%f")

    with open(args.out, "w") as out:
        t0 = frames[0][0] if frames else 0.0
        for t, payload in frames:
            ts = (base + timedelta(seconds=t - t0)).strftime("%Y-%m-%dT%H:%M:%S.") + f"{int((t - t0) % 1 * 1000):03d}"
            emit_frame(ts, payload, out)


if __name__ == "__main__":
    main()