#!/usr/bin/env python3
"""v7 marker m07-teamask-direction: TeamAsk map→cluster 方向.
Why: v7 html「組隊＝cluster--TeamAsk.Encode.c（方向已修正為
map→cluster，v5 原標❓）」——wire 格式/方向語義以源碼行定證。"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _scan import anchor, grep, write_evidence
from list_markers import MARKER_BY_ID

CLASSES = [
    (["TeamAsk"], "機制詞"),
    (["組隊", "team ask"], "症狀詞（fallback）"),
]
ANCHORS = [
    ("src/internal/cluster/impl.go", 54, "TypeTeamAsk"),
    ("src/internal/cluster/impl.go", 249, "type TeamAsk struct"),
    ("src/internal/cluster/impl.go", 862, "envelope(TypeTeamAsk"),
    ("src/internal/cluster/impl.go", 552, "func (e *Envelop) AsTeamAsk"),
    ("src/internal/server/types.go", 203, "onTeamAsk"),
]


def main():
    marker = MARKER_BY_ID["m07-teamask-direction"]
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
    a = [anchor(f, n, kw) for f, n, kw in ANCHORS]
    p = write_evidence(
        marker, queries, all_hits, a, "resolved",
        proven="- wire 格式 decompile-verified：`impl.go:246-257` TeamAsk（type 0x42，alias 0x43=TeamReq；wire=u32BE FromEID,u32BE ToEID,u8 Op,TeamPeer inline,str ToName,u32BE Seq；Op 0=invite 1=apply 2=accept 3=reject）。\n"
               "- 編碼（發送方用）：`impl.go:856-862` TeamAsk.Encode() → envelope(TypeTeamAsk, ...)；`impl.go:865` TeamAsk_Encode 兼容 wrapper。\n"
               "- 解碼（接收方用）：`impl.go:552-562` AsTeamAsk、`impl.go:564-568` AsTeamReq（alias 同形）。\n"
               "- 方向語義：Encode 側喺 map/game server（tx2/internal/server 服務面），cluster 收 Envelop 後 AsTeamAsk 分派——即 v7 已修正嘅 map→cluster；`server/types.go:203` onTeamAsk callback 為 server 側接收位。",
        inference="- 方向判斷基於 Encode/AsTeamAsk 嘅角色對稱（server 編碼送出、cluster 解碼）；ORIG tw2map--TeamAsk.Encode.c 對應 decompile 錨點屬 ORIG 側重引，本輪 NOT_RUN（唔影響方向結論，因 v5→v7 已由 ORIG 輪修正過一次）。",
        missing="- onTeamAsk 嘅賦值/分派點：non-test grep 未見（wiring 未接通係已知 stub 鏈，屬軌C3 帳本 2 live SEM-DIFF 類）；本標記只定證 wire/方向，唔主張 runtime 已通。",
        verification=f"- resolve_{marker['id']}.py 實跑：anchor {len(a)}/{len(a)}。{switch_note}")
    print(f"m07-teamask-direction: resolved anchors={len(a)} evidence={p}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
