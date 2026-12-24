#!/usr/bin/env python3
"""P2b-inbound golden fixture generator.

Reads the two golden capture sources and emits the c2s maintenance-frame
instances (a100/0401/0001/0100) as a JSON testdata file for
src/internal/protocol/login_p2bi_golden_test.go.

硬約束：golden hex 一律由本腳本從 capture JSON 生成到 testdata/，
禁止手抄長 hex 進 Go 源碼（重寫本檔輸出後重跑即可）。

Sources:
  <repo>/capture/golden/session-v-20261218T002816.json   (frames[].hex/dir/ch/t_ms)
  <repo>/capture/golden-session-1222/analysis/frames.json (hex/dir/flow/t)
"""
import argparse
import json
import os
from collections import Counter

OP_BY_PREFIX = {"a100": 0x00A1, "0401": 0x0104, "0001": 0x0100, "0100": 0x0001}
SRC_A = "capture/golden/session-v-20261218T002816.json"
SRC_B = "capture/golden-session-1222/analysis/frames.json"


def is_c2s(f):
    return f.get("dir") in ("c2s", "up")


def collect(repo):
    frames = []
    d = json.load(open(os.path.join(repo, SRC_A)))
    for f in d["frames"]:
        if is_c2s(f):
            frames.append(dict(op=f["hex"][:4], source=SRC_A, chan=f.get("ch", ""),
                               t=f.get("t_ms"), length=f.get("len"), hex=f["hex"]))
    d2 = json.load(open(os.path.join(repo, SRC_B)))
    for f in d2:
        if is_c2s(f):
            frames.append(dict(op=f["hex"][:4], source=SRC_B, chan=f.get("flow", ""),
                               t=f.get("t"), length=f.get("len"), hex=f["hex"]))
    return [f for f in frames if f["op"] in OP_BY_PREFIX]


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--repo", default=os.environ.get("TX2_GO_RE", "/home/vincent/rea-work/tx2-go-re"))
    ap.add_argument("--out", default=None, help="output path (default <repo>/src/internal/protocol/testdata/p2bi_golden_frames.json)")
    args = ap.parse_args()

    frames = collect(args.repo)
    uniq, seen = [], set()
    for f in sorted(frames, key=lambda x: (x["op"], x["source"], x["hex"])):
        # 同源內去重；跨源保留（同一 hex 在兩個獨立捕包源各留一實例）
        key = (f["source"], f["hex"])
        if key in seen:
            continue
        seen.add(key)
        f["op_value"] = OP_BY_PREFIX[f["op"]]
        uniq.append(f)

    doc = {
        "generated_by": "tools/frame_audit/gen_p2bi_golden.py",
        "note": "程式產生（勿手改）：c2s 維護幀 a100/0401/0001/0100 的 golden 唯一實例，hex 原文自 capture JSON 抽取。",
        "op_map": OP_BY_PREFIX,
        "sources": sorted({f["source"] for f in uniq}),
        "frames": uniq,
    }
    out = args.out or os.path.join(args.repo, "src/internal/protocol/testdata/p2bi_golden_frames.json")
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "w") as fh:
        json.dump(doc, fh, ensure_ascii=False, indent=1)
        fh.write("\n")
    print("wrote", out, "unique_frames:", len(uniq), "by_op:", dict(Counter(f["op"] for f in uniq)))


if __name__ == "__main__":
    main()
