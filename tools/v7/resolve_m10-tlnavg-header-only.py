#!/usr/bin/env python3
"""v7 marker m10-tlnavg-header-only: tl.navg 僅 24B 疑空圖.
Why: v7 html「⚠️tl.navg 僅24B 疑空圖」——檔案確係 24B header-only，
但 parser 對 header-only 係合法輸入（0 blocks、無 error），行為可證。"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _scan import anchor, filesize, grep, write_evidence
from list_markers import MARKER_BY_ID

CLASSES = [
    (["tl.navg", "parseNavg"], "機制詞"),
    (["空圖", "nav 空"], "症狀詞（fallback）"),
]
ANCHORS = [
    ("src/internal/navgrid/navgrid_test.go", 66, "tl.navg: header only"),
    ("src/internal/navgrid/navgrid_test.go", 67, "parseNavg(navData(t, \"tl.navg\")"),
]
NAV = "data/nav/tl.navg"


def main():
    marker = MARKER_BY_ID["m10-tlnavg-header-only"]
    queries, all_hits, switch_note = [], [], ""
    for i, (kws, label) in enumerate(CLASSES):
        hits = []
        for kw in kws:
            hits += grep(kw, path="src/internal/navgrid")
        queries.append((kws, len(hits)))
        if hits or i == len(CLASSES) - 1:
            all_hits = hits
            break
        switch_note = f"class{i}（{label}）零命中 → 換 keyword class（零命中＝分類訊號）"
    size = filesize(NAV)
    if size != 24:
        raise AssertionError(f"{NAV} size={size}, want 24（與 v7 盤點不符，需人工覆核）")
    a = [anchor(f, n, kw) for f, n, kw in ANCHORS]
    p = write_evidence(
        marker, queries, all_hits, a, "resolved",
        proven=f"- 檔案實測：`{NAV}` = {size} bytes（與 v7 盤點「僅24B」一致）。\n"
               "- parser 行為：`navgrid_test.go:66-70` characterization test 釘死——tl.navg header only（0 blocks）、parseNavg 無 error、dim=100、grids=0；即 header-only 係合法輸入，唔會令 map 載入失敗。\n"
               "- 同族對照：`navgrid_test.go:24-64` jn.navg（590 blocks）/ hq.navg（48 blocks）正常解析——得 tl 一檔係 header-only。",
        inference="- 「疑空圖」的靜態判讀：24B＝純 header 無障礙記錄；係 ORIG 資產本身如此（天牢圖無 nav 資料）定導出缺陷，語料外無法判——靜態範圍內結論止於「檔案如此、loader 容忍」。",
        missing="- ORIG 側 tl 對應原始檔重引無：NOT_RUN；運行時 walkability fallback 行為（G3）實測無：NOT_RUN。",
        verification=f"- resolve_{marker['id']}.py 實跑：檔案 {size}B ✓；anchor {len(a)}/{len(a)}。{switch_note}")
    print(f"m10-tlnavg-header-only: resolved size={size} anchors={len(a)} evidence={p}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
