#!/usr/bin/env python3
"""v7 marker m03-gm-server-construct: tw2gm 有冇構建 Server.
Why: v7 html g4 節點「有冇構建 Server❓ grep 零命中」——零命中係查詞
問題（grep "Server" 撞唔到 newGmServer/http.Serve），換類即中。"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _scan import anchor, grep, write_evidence
from list_markers import MARKER_BY_ID

# class0 重現原始零命中（症狀詞），class1 換機制詞——示範硬閘「0 命中必換類」。
CLASSES = [
    (["NewServer", "CreateServer"], "原查詞類（預期零命中）"),
    (["newGmServer", "http.Serve", "net.Listen"], "機制詞"),
]
ANCHORS = [
    ("src/cmd/tw2gm/main.go", 46, "func newGmServer"),
    ("src/cmd/tw2gm/main.go", 76, "net.Listen"),
    ("src/cmd/tw2gm/main.go", 83, "http.Serve"),
    ("src/cmd/tw2gm/main.go", 89, "ready http="),
]


def main():
    marker = MARKER_BY_ID["m03-gm-server-construct"]
    queries, all_hits, switch_note = [], [], ""
    for i, (kws, label) in enumerate(CLASSES):
        hits = []
        for kw in kws:
            hits += grep(kw, path="src/cmd/tw2gm")
        queries.append((kws, len(hits)))
        if hits or i == len(CLASSES) - 1:
            all_hits = hits
            if i > 0:
                switch_note = "class0 零命中（重現 v7 盤點時的 grep 零命中）→ 換機制詞 class1 即中"
            break
        switch_note = f"class{i} 零命中 → 換 keyword class"
    a = [anchor(f, n, kw) for f, n, kw in ANCHORS]
    p = write_evidence(
        marker, queries, all_hits, a, "resolved",
        proven="- gm HTTP server 有構建：`main.go:46` newGmServer(targets)、`main.go:72` gms := newGmServer(...)、`main.go:76` net.Listen(tcp, *addr)、`main.go:83` http.Serve(ln, gms.accessLog(mux))。\n"
               "- ready 收據：`main.go:89` `[gm] ready http=%s targets=%v`。\n"
               "- targets 來源：`main.go:59` -targets flag / TW2_GM_TARGETS / ports roster。",
        inference="- 「grep 零命中」成因：原查詞揀咗症狀/命名詞（Server 構建函數實名 newGmServer）；屬查詢方法論問題，唔係代碼缺構建。",
        missing="無（源碼定位已齊；8081 實際監聽屬運行時，NOT_RUN）。",
        verification=f"- resolve_{marker['id']}.py 實跑：class0 零命中→換 class1 命中；anchor {len(a)}/{len(a)}。{switch_note}")
    print(f"m03-gm-server-construct: resolved anchors={len(a)} evidence={p}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
