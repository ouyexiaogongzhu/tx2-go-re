# v7 rev2 marker registry — T7 Step 1 fixed list.
# Why: Task 8 migrate must reconcile against exactly this set (plan L246:
# v8 marker count == v7 marker count), so the list is data, not prose.
# Source of markers: file:///home/vincent/tx2-map-v7.html (v7r2, pk-2c44da76).
# Scope: the 10 statically-solvable markers; the other v7 markers (runtime
# zero-span ❌, live-log ⚠️) need runtime evidence and belong to T10/OBS lane.

import sys

MARKERS = [
    {"id": "m01-spawn-order", "sym": "❓",
     "problem": "cluster spawn 各服務順序未證（圖① a4 節點「順序❓未證」）",
     "need": "spawn 排序機制的 file:line（依賴 rank/deps）"},
    {"id": "m02-dialog-open-timing", "sym": "❓",
     "problem": "dialog.sqlite 開啟時機❓，無顯式 Open 呼叫點",
     "need": "sqlite 開啟呼叫鏈的 file:line（lazy load 路徑）"},
    {"id": "m03-gm-server-construct", "sym": "❓",
     "problem": "tw2gm 有冇構建 Server❓（grep 零命中）",
     "need": "gm HTTP server 構建/listen/serve 的 file:line"},
    {"id": "m04-world-persist-knob", "sym": "❓⚠️",
     "problem": "worldclock.json TW2_WORLD_PERSIST 代碼零命中",
     "need": "真實 persist knob 名＋寫檔路徑的 file:line"},
    {"id": "m05-s1-variant-file", "sym": "❓",
     "problem": "s1 變體：repo 無 s1 檔、ORIG 原文未能重引→存疑❓",
     "need": "ports-s1.xml 存在性＋變體選擇機制的 file:line"},
    {"id": "m06-gm-forward-write", "sym": "❓",
     "problem": "tw2gm GM console 8081 轉發未證（自己路由 main:75,145,173）",
     "need": "write endpoint 轉發的 file:line（handlePost 路由）"},
    {"id": "m07-teamask-direction", "sym": "❓",
     "problem": "TeamAsk 方向 map→cluster（v5 原標❓，v7 已改）是否源碼可證",
     "need": "TeamAsk wire encode/decode 的 file:line"},
    {"id": "m08-actcode-not-in-roster", "sym": "❌",
     "problem": "actcode ❌未啟動——靜態上係咪 roster 不含",
     "need": "spawn roster 來源＋ini 節缺席的 file:line"},
    {"id": "m09-gjson-silent-load", "sym": "❌",
     "problem": "item_attr 等靜態數據 ❌零載入日誌",
     "need": "載入路徑的 file:line＋路徑上無 log 的靜態結論"},
    {"id": "m10-tlnavg-header-only", "sym": "⚠️",
     "problem": "tl.navg 僅 24B 疑空圖",
     "need": "檔案實際 bytes＋parser 對 header-only 的行為 file:line"},
]

MARKER_BY_ID = {m["id"]: m for m in MARKERS}


def main():
    print("marker_id           sym   problem                                    required evidence")
    for m in MARKERS:
        print(f"{m['id']:<19} {m['sym']:<5} {m['problem']:<42} {m['need']}")
    print(f"total={len(MARKERS)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
