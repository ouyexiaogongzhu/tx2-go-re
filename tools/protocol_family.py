#!/usr/bin/env python3
"""protocol_family.py <hex-opcode>: 在 protocol.json families（唯讀）中定位一個 opcode。

用法：python3 tools/protocol_family.py 0xa6（或 a6；最多 4 位 hex，>4 位拒絕）
匹配判準（與檔案實際結構一致）：families.*[i].key 前綴命中，或任一 entry 的
inner0 觀測直方圖含該位元組；兩者皆無 → 「不在族內」。inner0 是全量觀測
直方圖（b801 通道幾乎涵蓋所有位元組），觀測到即列出，不代表正式命名。
不改 protocol.json；單側觀測候選 status 維持 inferred，不由本工具升級。
"""
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent


def main():
    if len(sys.argv) != 2:
        sys.exit(f"usage: {sys.argv[0]} <hex-opcode>  (e.g. 0xa6 or a6; max 4 hex digits)")
    h = sys.argv[1].lower().removeprefix("0x")
    if not h or any(c not in "0123456789abcdef" for c in h):
        sys.exit(f"invalid opcode: {sys.argv[1]}")
    if len(h) > 4:
        sys.exit(f"invalid opcode: {sys.argv[1]} (max 4 hex digits)")
    key4 = h.zfill(4)[-4:]   # families.key 是 4 位 hex（如 0008、b801|10 取 | 前）
    inner2 = h[-2:].zfill(2)  # inner0 鍵是 2 位 hex
    fams = json.loads((ROOT / "protocol.json").read_text()).get("families", {})
    hits = 0
    for name, entries in fams.items():
        for i, e in enumerate(entries):
            k = str(e.get("key", "")).split("|")[0]
            if k == key4:
                print(f"{name}[{i}]  key={e.get('key')}  handler={e.get('handler', '')}  status={e.get('status', '')}")
                hits += 1
            inner = e.get("inner0") or {}
            if inner2 in inner:
                print(f"{name}[{i}]  key={e.get('key')}  inner0: {inner2}={inner[inner2]}  handler={e.get('handler', '')}  status={e.get('status', '')}")
                hits += 1
    if not hits:
        print(f"0x{h}: 不在族內")


if __name__ == "__main__":
    main()
