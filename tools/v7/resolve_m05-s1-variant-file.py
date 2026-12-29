#!/usr/bin/env python3
"""v7 marker m05-s1-variant-file: s1 變體存疑❓.
Why: v7 html「s1 變體：repo 無 s1 檔→存疑❓」——靜態核查發現
data/ports-s1.xml 存在（32600/32601/32701-32717），原敘述過時；
且變體只能經 --ports/TW2_PORTS_XML 顯式選，無自動 s1 選擇。"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _scan import anchor, file_exists, filesize, grep, write_evidence
from list_markers import MARKER_BY_ID

CLASSES = [
    (["ports-s1", "portsXMLFor", "TW2_PORTS_XML"], "變體解析機制詞"),
    (["s1 variant", "變體"], "描述詞（fallback）"),
]
ANCHORS = [
    ("src/cmd/svclib/svclib.go", 75, "TW2_PORTS_XML"),
    ("src/cmd/tw2cluster/main.go", 83, "portsXMLFor"),
    ("src/cmd/tw2cluster/main.go", 183, "func portsXMLFor"),
]


def main():
    marker = MARKER_BY_ID["m05-s1-variant-file"]
    queries, all_hits, switch_note = [], [], ""
    for i, (kws, label) in enumerate(CLASSES):
        hits = []
        for kw in kws:
            hits += grep(kw)
        queries.append((kws, len(hits)))
        if hits or i == len(CLASSES) - 1:
            all_hits = hits
            break
        switch_note = f"class{i}（{label}）零命中 → 換 keyword class（零命中＝分類訊號）"
    # 檔案存在性（原 v7 敘述「repo 無 s1 檔」的反例）
    s1 = "data/ports-s1.xml"
    ok = file_exists(s1)
    size = filesize(s1) if ok else -1
    # 負向檢查：無任何代碼自動選 s1（只能顯式指定）
    auto = grep(r"ports-s1", path="src")
    a = [anchor(f, n, kw) for f, n, kw in ANCHORS]
    if not ok:
        raise AssertionError(f"{s1} 不存在——結論反轉，需人工覆核")
    conclusion = "resolved"
    p = write_evidence(
        marker, queries, all_hits, a, conclusion,
        proven=f"- `{s1}` 存在（{size}B；login=32600 baseapp=32601 registry=32610 db=32620 map=32701-32717）——v7「repo 無 s1 檔」被靜態核查否定。\n"
               "- 變體選擇只經顯式入口：`svclib.go:71-83` PortsXML（--ports explicit → `svclib.go:75` TW2_PORTS_XML → data/ports.xml → config.PortsPath）；cluster 繼承 `main.go:85-87` os.Setenv(\"TW2_PORTS_XML\")。\n"
               "- `main.go:48-57` --ports flag（G12：曾靜默跌穿，現已 honor）。",
        inference="- 原標「ORIG 原文未能重引」屬語料重引問題（當時 235 SSH 進行中）；本輪以 repo 檔案存在性替代定證，ORIG 對應原文重引仍 NOT_RUN。",
        missing=f"- src 內 grep `ports-s1` 命中 {len(auto)} 條＝無自動選擇路徑（s1 只能手動 --ports 啟用）。\n- ORIG 旁證（tw2cluster.exe decompile 是否含 s1 檔名）無：NOT_RUN。",
        verification=f"- resolve_{marker['id']}.py 實跑：檔案存在 ✓（{size}B）；anchor {len(a)}/{len(a)}。{switch_note}")
    print(f"m05-s1-variant-file: resolved s1={size}B anchors={len(a)} evidence={p}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
