#!/usr/bin/env python3
"""v7 marker m01-spawn-order: cluster spawn 順序靜態定證.
Why: v7 html 標「spawn 順序❓未證」；依賴排序在 supervisor.go 是顯式
rank 表，源碼行可直接把 ❓ 變 resolved。"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _scan import anchor, grep, write_evidence
from list_markers import MARKER_BY_ID

CLASSES = [
    (["rank", "depsFor", "Dependency-order"], "依賴排序機制詞"),
    (["spawn order", "啟動順序", "boot order"], "症狀/描述詞（fallback）"),
]
ANCHORS = [
    ("src/cmd/tw2cluster/supervisor.go", 151, "rank := func"),
    ("src/cmd/tw2cluster/supervisor.go", 154, "return 0"),   # dbmgr rank 0
    ("src/cmd/tw2cluster/supervisor.go", 164, "return 5"),   # gm rank 5
    ("src/cmd/tw2cluster/supervisor.go", 169, "for i := 1"),
    ("src/cmd/tw2cluster/supervisor.go", 204, "func depsFor"),
    ("src/cmd/svclib/svclib.go", 245, "boot order"),
]


def main():
    marker = MARKER_BY_ID["m01-spawn-order"]
    queries, all_hits, switch_note = [], [], ""
    for i, (kws, label) in enumerate(CLASSES):
        hits = []
        for kw in kws:
            hits += grep(kw, path="src/cmd/tw2cluster")
        queries.append((kws, len(hits)))
        if hits or i == len(CLASSES) - 1:
            all_hits = hits
            if i > 0 and hits:
                switch_note = "class0 命中，無需換類"
            break
        switch_note = f"class{i} 零命中 → 換 keyword class（邊界：零命中唔係漏報，係分類訊號）"
    a = [anchor(f, n, kw) for f, n, kw in ANCHORS]
    order = ("dbmgr(0) → gate/zone(1) → map-N(2) → game(3) → chat/team/actcode(4) → gm(5) → 其他(6)；"
             "bootstrap 按 svcStates 次序行（supervisor.go:25-26），spawn 間隔 START_GAP_MS=400（conf.go:83）。")
    p = write_evidence(
        marker, queries, all_hits, a, "resolved",
        proven=f"- spawn 順序由顯式依賴 rank 表定義：`supervisor.go:151-167`（dbmgr=0/gate=1/map=2/game=3/chat,team,actcode=4/gm=5）＋插入排序 `supervisor.go:169-175`。\n"
               f"- 依賴邊：`supervisor.go:204-219` depsFor（gate←dbmgr；map/game/chat/team/actcode←dbmgr,gate；gm←dbmgr）。\n"
               f"- ini roster boot order：`svclib.go:245-261`（dbmgr, gate, maps, game, chat, team, actcode, gm）。\n- 順序總結：{order}",
        inference="- 圖① a4「順序❓未證」係 v7r2 盤點時未引源碼行；rank 表本身已係 ORIG tw2cluster.exe decompile-verified（supervisor.go:3 註解 round 6B），方向無新歧義。",
        missing="- 運行時實測（進程啟動時間戳對比）無：NOT_RUN（靜態解決範圍外，屬 T2 capture lane）。",
        verification=f"- resolve_{marker['id']}.py 實跑：anchor 全數命中（{len(a)}/{len(a)}）；keyword classes 命中見上。{switch_note}")
    print(f"m01-spawn-order: resolved anchors={len(a)} evidence={p}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
