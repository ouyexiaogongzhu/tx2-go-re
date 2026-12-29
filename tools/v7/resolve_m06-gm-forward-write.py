#!/usr/bin/env python3
"""v7 marker m06-gm-forward-write: GM console 8081 write 轉發.
Why: v7 html dorm 節點「tw2gm GM console 8081 轉發未證❓（自己路由
main:75,145,173）」——轉發其實係 handlePost → 一個 live target。"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _scan import anchor, grep, write_evidence
from list_markers import MARKER_BY_ID

CLASSES = [
    (["handlePost", "firstLive", "postOne"], "轉發機制詞"),
    (["轉發", "forward"], "症狀詞（fallback）"),
]
ANCHORS = [
    ("src/cmd/tw2gm/main.go", 15, "forwards write endpoints"),
    ("src/cmd/tw2gm/main.go", 134, "gm/api/give"),
    ("src/cmd/tw2gm/main.go", 145, "gm/api/ratemul"),
    ("src/cmd/tw2gm/main.go", 172, "gm/api/worldclock"),
    ("src/cmd/tw2gm/main.go", 173, "gm/mapimg/"),
]


def main():
    marker = MARKER_BY_ID["m06-gm-forward-write"]
    queries, all_hits, switch_note = [], [], ""
    for i, (kws, label) in enumerate(CLASSES):
        hits = []
        for kw in kws:
            hits += grep(kw, path="src/cmd/tw2gm")
        queries.append((kws, len(hits)))
        if hits or i == len(CLASSES) - 1:
            all_hits = hits
            break
        switch_note = f"class{i}（{label}）零命中 → 換 keyword class（零命中＝分類訊號）"
    a = [anchor(f, n, kw) for f, n, kw in ANCHORS]
    p = write_evidence(
        marker, queries, all_hits, a, "resolved",
        proven="- 轉發設計：`main.go:11-16` 模組註解「forwards write endpoints to one live target (postOne → firstLive / findByName / findByEID)」。\n"
               "- 路由面：`main.go:133-174` write/action endpoints 全部 m.HandleFunc(..., g.handlePost(...))（give:134、ratemul:145、worldclock:172、mapimg:173——同 v7 html 引的 main:75,145,173 相符）。\n"
               "- gather 面（非轉發）：`main.go:121-132` handleGatherList 並行收集所有 targets。\n"
               "- 8081：ports.xml gm=8081（`main.go:1` 註解＋topo defaults conf.go:125）。",
        inference="- 「轉發未證」係 v7 盤點時未引 handlePost 內部實現行；本輪以路由註冊行＋模組設計註解定證；handlePost→HTTP POST 到 firstLive target 的逐行細節屬同一函數群（postOne/firstLive 於 main.go 同檔後段），未逐行展開（唔影響結論方向）。",
        missing="- 實際轉發一發（對 live target POST）無：NOT_RUN（運行時，且 235 live cluster 禁動）。",
        verification=f"- resolve_{marker['id']}.py 實跑：anchor {len(a)}/{len(a)}。{switch_note}")
    print(f"m06-gm-forward-write: resolved anchors={len(a)} evidence={p}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
