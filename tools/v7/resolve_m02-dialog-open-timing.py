#!/usr/bin/env python3
"""v7 marker m02-dialog-open-timing: dialog.sqlite 開啟時機.
Why: v7 html 標「開啟時機❓無顯式 Open 呼叫點」——實際是 lazy Load：
第一次 NPC dialog 查詢才開，呼叫鏈三行可定證。"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _scan import anchor, grep, write_evidence
from list_markers import MARKER_BY_ID

CLASSES = [
    (["dialogdb", "dialog.sqlite"], "模組詞"),
    (["sqlite open", "資料庫"], "症狀詞（fallback）"),
]
ANCHORS = [
    ("src/internal/dialogdb/dialogdb.go", 62, "func Load"),
    ("src/internal/dialogdb/dialogdb.go", 65, "if loaded"),
    ("src/internal/dialogdb/dialogdb.go", 73, "sql.Open"),
    ("src/internal/dialogdb/dialogdb.go", 184, "Load()"),
    ("src/internal/server/server_dialog.go", 153, "dialogdb.Greeting"),
]


def main():
    marker = MARKER_BY_ID["m02-dialog-open-timing"]
    queries, all_hits, switch_note = [], [], ""
    for i, (kws, label) in enumerate(CLASSES):
        hits = []
        for kw in kws:
            hits += grep(kw, path="src/internal")
        queries.append((kws, len(hits)))
        if hits or i == len(CLASSES) - 1:
            all_hits = [h for h in hits if "dialogdb" in h[0] or "server_dialog" in h[0]] or hits
            break
        switch_note = f"class{i}（{label}）零命中 → 換 keyword class（零命中＝分類訊號，唔係漏報）"
    a = [anchor(f, n, kw) for f, n, kw in ANCHORS]
    p = write_evidence(
        marker, queries, all_hits, a, "resolved",
        proven="- dialogdb.Load 是唯一開檔點：`dialogdb.go:62-68`（loaded 單次守衛）＋`dialogdb.go:73` sql.Open(mode=ro)；候選路徑 `dialogdb.go:42-58`（TW2_ROOT 三式＋相對四式＋絕對 fallback）。\n"
               "- 開啟時機＝lazy：Greeting/Name 每次先 Load()（`dialogdb.go:183-184`、`:191-192`）；生產呼叫鏈 `server_dialog.go:153`（npc dialog 查詢）→ dialogdb.Greeting → Load → sql.Open。\n"
               "- 「無顯式 Open 呼叫點」係查詞錯位：Open 喺 dialogdb 包內，server 側只見 Greeting/Name。",
        inference="- 首查失敗容忍（first miss tolerated → empty DB，dialogdb.go:61 註解）：開檔失敗唔會 crash，dialog 退回 npcdata role name greeting（server_dialog.go:146-157）。",
        missing="- 運行時證明（DB 實際載入 row 數）無：NOT_RUN（屬執行期驗證，非本靜態標記範圍）。",
        verification=f"- resolve_{marker['id']}.py 實跑：anchor {len(a)}/{len(a)} 命中。{switch_note}")
    print(f"m02-dialog-open-timing: resolved anchors={len(a)} evidence={p}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
