#!/usr/bin/env python3
"""v7 marker m04-world-persist-knob: worldclock.json persist 機制.
Why: v7 html e3「TW2_WORLD_PERSIST 代碼零命中⚠️」——env 名查錯：真
knob 係 TW2_WORLD_CLOCK_FILE；persist 寫檔鏈完整存在。"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _scan import anchor, grep, write_evidence
from list_markers import MARKER_BY_ID

# class0 重現原零命中 env 名；class1 換機制詞（worldclock/persist）。
CLASSES = [
    (["TW2_WORLD_PERSIST"], "原查詞（預期零命中）"),
    (["worldclock", "ClockFile", "savePersisted"], "機制詞"),
]
ANCHORS = [
    ("src/internal/worldclock/clock.go", 75, "TW2_WORLD_CLOCK_FILE"),
    ("src/internal/worldclock/clock.go", 78, "worldclock.json"),
    ("src/internal/worldclock/clock.go", 48, "loadPersisted()"),
    ("src/internal/worldclock/clock.go", 121, "os.WriteFile"),
    ("src/internal/worldclock/tod.go", 27, "savePersisted"),
]


def main():
    marker = MARKER_BY_ID["m04-world-persist-knob"]
    queries, all_hits, switch_note = [], [], ""
    for i, (kws, label) in enumerate(CLASSES):
        hits = []
        for kw in kws:
            hits += grep(kw, path="src/internal/worldclock")
        queries.append((kws, len(hits)))
        if hits or i == len(CLASSES) - 1:
            all_hits = hits
            if i > 0:
                switch_note = "class0（TW2_WORLD_PERSIST）零命中＝v7 原發現重現且正確；換機制詞 class1 定位真 knob"
            break
        switch_note = f"class{i} 零命中 → 換 keyword class"
    a = [anchor(f, n, kw) for f, n, kw in ANCHORS]
    p = write_evidence(
        marker, queries, all_hits, a, "resolved",
        proven="- 真實 knob＝`clock.go:75` TW2_WORLD_CLOCK_FILE（TrimSpace 非空則用），default `clock.go:78` filepath.Join(root, \"worldclock.json\")；TW2_WORLD_PERSIST 呢個名喺 corpus 確實零命中（class0 0 hits）——v7 原查詞錯名。\n"
               "- 讀路徑：`clock.go:43-48` package init → loadPersisted()；`clock.go:90-92` os.ReadFile(ClockFile())。\n"
               "- 寫路徑：`tod.go:21-27` SetRate → savePersisted(startMs)；`clock.go:108` savePersisted → `clock.go:121` os.WriteFile(ClockFile(), JSON, 0644)。\n"
               "- 觸發面：`tw2game/main.go:27` SetAuthoritative(true)（時鐘擁有者）；GM 寫入口 `tw2gm/main.go:172` /gm/api/worldclock handlePost。",
        inference="- 「代碼零命中」結論嘅正確表述：env 名 TW2_WORLD_PERSIST 不存在（零命中屬實），但 persist 機制存在且以 TW2_WORLD_CLOCK_FILE 命名——v7 標記嘅「機制不存在」暗示要更正為「knob 名不同」。",
        missing="- savePersisted 嘅非 SetRate 生產呼叫者：grep 另無（寫檔只由 SetRate 觸發）；未實測寫檔內容，NOT_RUN。",
        verification=f"- resolve_{marker['id']}.py 實跑：class0 零命中→換 class1；anchor {len(a)}/{len(a)}。{switch_note}")
    print(f"m04-world-persist-knob: resolved anchors={len(a)} evidence={p}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
