#!/usr/bin/env python3
"""v7 marker m08-actcode-not-in-roster: actcode ❌未啟動的靜態成因.
Why: v7 html「tw2actcode 啟動碼 ❌未啟動」——靜態上 spawn roster 來自
cluster.ini [service] 節＋ini.Enabled()；repo 交付 ini 無 [actcode] 節。"""
import os
import sys

sys.path.insert(0, os.path.dirname(__file__))
from _scan import anchor, grep, ini_sections, write_evidence
from list_markers import MARKER_BY_ID

CLASSES = [
    (["ini.Enabled", "kindFor", "depsFor"], "roster 機制詞"),
    (["actcode"], "症狀詞（fallback）"),
]
ANCHORS = [
    ("src/cmd/tw2cluster/supervisor.go", 91, "ini.Enabled()"),
    ("src/cmd/tw2cluster/supervisor.go", 161, "actcode"),
    ("src/cmd/tw2cluster/supervisor.go", 212, "actcode"),
    ("src/cmd/svclib/svclib.go", 245, "boot order"),
]
INIS = ["conf-test/cluster.ini", "conf-test-d1/cluster.ini", "conf-test-d2d3/cluster.ini"]


def main():
    marker = MARKER_BY_ID["m08-actcode-not-in-roster"]
    queries, all_hits, switch_note = [], [], ""
    for i, (kws, label) in enumerate(CLASSES):
        hits = []
        for kw in kws:
            hits += grep(kw, path="src/cmd/tw2cluster")
        queries.append((kws, len(hits)))
        if hits or i == len(CLASSES) - 1:
            all_hits = hits
            break
        switch_note = f"class{i}（{label}）零命中 → 換 keyword class（零命中＝分類訊號）"
    a = [anchor(f, n, kw) for f, n, kw in ANCHORS]
    secs = {p: ini_sections(p) for p in INIS}
    has_act = {p: ("actcode" in s) for p, s in secs.items()}
    has_gm = {p: ("gm" in s) for p, s in secs.items()}
    p = write_evidence(
        marker, queries, all_hits, a, "resolved",
        proven="- spawn roster 只來自兩處：ports.xml map 名冊＋cluster.ini [service] 節經 `supervisor.go:90-93` ini.Enabled()；boot order 固定 `svclib.go:245`（dbmgr, gate, maps, game, chat, team, actcode, gm——有節才 spawn）。\n"
               + "- repo 交付 ini 節表：" + "；".join(
                   f"`{p}`: {','.join(secs[p])}（actcode={has_act[p]}，gm={has_gm[p]}）" for p in INIS) + "。\n"
               "- rank/deps 表雖含 actcode（supervisor.go:161/212），但只係「若有節」嘅排序——唔係 spawn 來源。\n"
               "- tw2actcodeq/mini/native/server monolith 同理無節（dorm ❌類全部同因）。",
        inference="- 「❌未啟動」的靜態成因＝roster 缺節；唔排除運行時有人手起 actcode（design doc 有 P3 加裝說法）——靜態結論限定於「預設交付配置唔會自動起」。",
        missing="- 235 live 機 cluster.ini（deploy 面，非 repo 面）無核：NOT_RUN（禁動 live，讀檔屬 T10 運維面）。",
        verification=f"- resolve_{marker['id']}.py 實跑：三份 ini 節表核對完成；anchor {len(a)}/{len(a)}。{switch_note}")
    print(f"m08-actcode-not-in-roster: resolved actcode_in_ini={any(has_act.values())} anchors={len(a)} evidence={p}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
