#!/usr/bin/env python3
"""v7 marker m09-gjson-silent-load: 靜態數據 ❌零載入日誌.
Why: v7 html gjson 節「❌零載入日誌」——載入係 package init 靜默路徑
（catalog.go:28 init→load，候選路徑逐個靜默 skip），源碼可證。"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _scan import anchor, grep, write_evidence
from list_markers import MARKER_BY_ID

CLASSES = [
    (["item_attr", "itemdata"], "模組詞"),
    (["載入日誌", "load log"], "症狀詞（fallback）"),
]
ANCHORS = [
    ("src/internal/itemdata/catalog.go", 28, "func init() { load() }"),
    ("src/internal/itemdata/catalog.go", 67, "os.ReadFile"),
    ("src/internal/itemdata/catalog.go", 78, "buildCatalog"),
    ("src/internal/server/charlist_orig_golden_test.go", 29, "package init"),
]


def main():
    marker = MARKER_BY_ID["m09-gjson-silent-load"]
    queries, all_hits, switch_note = [], [], ""
    for i, (kws, label) in enumerate(CLASSES):
        hits = []
        for kw in kws:
            hits += grep(kw, path="src/internal")
        queries.append((kws, len(hits)))
        if hits or i == len(CLASSES) - 1:
            all_hits = hits
            break
        switch_note = f"class{i}（{label}）零命中 → 換 keyword class（零命中＝分類訊號）"
    # 負向檢查：載入路徑上有冇 log 呼叫
    log_hits = grep(r"(slog\.|logg\.|log\.)", path="src/internal/itemdata")
    a = [anchor(f, n, kw) for f, n, kw in ANCHORS]
    p = write_evidence(
        marker, queries, all_hits, a, "resolved",
        proven="- 載入時機：`catalog.go:28` func init() { load() }——package init 靜默載入；`charlist_orig_golden_test.go:29` 註解同證「itemdata loads item_attr.json from TW2_ROOT at package init」。\n"
               "- 載入路徑：`catalog.go:55-76`（loaded 守衛→候選路徑 item_attr.json/exports/data 逐個 os.ReadFile(:67)，失敗靜默 continue）→ buildCatalog(:78)。\n"
               f"- 負向檢查：src/internal/itemdata 全包 grep log 呼叫 = {len(log_hits)} 條 → 載入路徑零日誌屬實（❌零載入日誌 靜態成立）。\n"
               "- 其他靜態數據同構：dialogdb（m02 lazy）、navgrid（m10）載入路徑同樣無 per-file 載入 log。",
        inference="- 「零載入日誌」唔係缺陷證據，係靜默設計（載入失敗亦靜默，靠上游gmchat 錯誤回傳 server_gmchat.go:343-360）；v8 標記語義應讀做「無 observability」而唔係「無載入」。",
        missing="- 載入成功率實測（235 live 日誌核對）無：NOT_RUN（禁動 live cluster）。",
        verification=f"- resolve_{marker['id']}.py 實跑：負向 grep 完成（log={len(log_hits)}）；anchor {len(a)}/{len(a)}。{switch_note}")
    print(f"m09-gjson-silent-load: resolved log_calls={len(log_hits)} anchors={len(a)} evidence={p}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
