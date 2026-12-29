# P1 Task 5 — Vincent 上機驗收清單

> 計劃：`docs/superpowers/plans/2026-12-27-p1-enter-world-stable.md:65`（Task 5）
> 基準：`0dd300b`；worktree `tx2-go-re-wt-p1acc`；分支 `docs/p1-acceptance`。
> 本文件是**待填清單**，所有「結果／截圖」欄位留空 = 未驗收；不得預填通過。

## 1. 逐步驗收清單（登入→選角→進世界→看場景物件→NPC 對話→走動→過圖→重登）

| # | 步驟 | 對應主線 | 驗收命令（run-id 換成新 run） | 看到什麼（待填） | 截圖檔名（待填） |
|---|---|---|---|---|---|
| 1 | 登入（帳密送出） | M1 | `grep entry_requested run/facts-ent-<id>.jsonl`；Jaeger `session.auth` span 存在 | ＿ | ＿ |
| 2 | 選角（fixture 角，0xc3 select） | M1 | `grep entry_decision run/facts-ent-<id>.jsonl` → `allow`（fixture ref `d9bf012a2f15`）；若見 `deny reason=no_char` → 停，回六步流程開缺陷票 | ＿ | ＿ |
| 3 | 進世界（角色落地） | M1 | `python3 tools/p1_mainline.py --run <id>` → M1 PASS（0080/0081/0082 uplink、0005/0006/0007/0008/9c01\|0a 各族齊）；Jaeger `session.enter_world` span 存在 | ＿ | ＿ |
| 4 | 看場景物件（AoI 進場物件渲染） | M3 | `python3 tools/p1_mainline.py --run <id>` → M3 PASS（aoi-families>=2、9c01\|0a 數量與 golden 範圍一致、無 key0-drop） | ＿ | ＿ |
| 5 | 開 NPC 對話（0xA6） | M2 | `python3 tools/p1_mainline.py --run <id>` → M2 PASS（a600 文字幀 + keyed-b801 同幀帶非 0 ChannelKey） | ＿ | ＿ |
| 6 | 走動（WASD 移動） | M4 | `python3 tools/p1_mainline.py --run <id>` → M4 的 9801\|33 keyed、實體決策行出現 | ＿ | ＿ |
| 7 | 過圖（傳送/換場景） | M4 | 同上 → M4 PASS（0008 spaceData、000f leaveAoI 出現且 keyed） | ＿ | ＿ |
| 8 | 重登（殺 cluster 重啟後再走 1–3） | M5 | `python3 tools/p1_mainline.py --run <new-id>` → M5 PASS（second-enterWorld keyed、extra=0、facts 有實體決策） | ＿ | ＿ |

目視重點：無斷線、無 mojibake 導致不可選角（中文名以 UTF-8 bytes 儲存，0082 在 GBK 客戶端顯示 mojibake 但 0xc3 同 bytes 仍可選中，見 fixture 文件 §6）。

## 2. 目前基線：run `obs-0dd300b` 工具實測（2026-12-27，未登入前基線）

> 以下為實際執行輸出。**此 run 尚無實機登入流量，FAIL / no TX 是未登入前基線，不是缺陷判定。**

```
$ python3 tools/parity_gate.py --run obs-0dd300b
PARITY GATE: FAIL run=obs-0dd300b reason=no TX frames
（exit 1）

$ python3 tools/p1_mainline.py --run obs-0dd300b
p1_mainline run=obs-0dd300b framelog=/home/vincent/rea-work/tx2-go-re/run/framelog-obs-0dd300b.log facts=None cluster=/home/vincent/rea-work/tx2-go-re/run/cluster-manual-obs-0dd300b.log
M1 FAIL missing:0080,0081,0082,0005,0006,0007,0008,9c01|0a
M2 FAIL missing:a600,keyed-b801
M3 FAIL missing:aoi-families>=2
M4 FAIL missing:9801|33,0008,000f
M5 FAIL missing:second-enterWorld
key0-drop PASS
key0-drop total=0 ghost=0 non-ghost=0
P1 MAINLINE: FAIL M1 reason=missing:0080,0081,0082,0005,0006,0007,0008,9c01|0a
P1 MAINLINE: FAIL M2 reason=missing:a600,keyed-b801
P1 MAINLINE: FAIL M3 reason=missing:aoi-families>=2
P1 MAINLINE: FAIL M4 reason=missing:9801|33,0008,000f
P1 MAINLINE: FAIL M5 reason=missing:second-enterWorld
（exit 1）
```

## 3. Fixture 角指引（詳細見 `docs/superpowers/p1-fixture-char.md`）

- 角色：`characters.id=13`，帳號 **botv43**，名 江南·流雲渡（charref `d9bf012a2f15`），level 1，space 1 / (1582.0, 1.0, -302.0)。
- 帳密：**[REDACTED]**（不落檔；憑證指針 `src/cmd/botv43/main.go:33`）。botv43 在 DB 有 pbkdf2 密碼，**非任意放行**：client 有送 digest 時，錯密碼會被拒 `bad password`（`src/internal/server/server_login.go:108-121`）；wire digest 形見 `tools/probe_botv43.py:120`。
- 已知坑：e2e probe 預設選 `SeedChar`（live DB 無此列）必撞 `entry_deny no_char`——上機請選 botv43 名下角色，勿用 probe 預設名。
- **重登流程（步驟 8）**：先停舊 cluster（清掉舊 run 的連線與 span 上下文），再起新 run（2026-12-26 實測：進程全部為 `bin/tw2*` 前綴——tw2cluster/tw2gate/tw2map/tw2dbmgr/tw2game/tw2chat/tw2team，共 17 個）：
  ```
  # 1) 列出現行 cluster 進程（注意：pgrep 會連調用 shell 自身含該字串一併列出，kill 時跳過該 pid 以免誤殺自己終端——auditpacc2 M-c）
  pgrep -af 'bin/tw2'
  # 2) 對上面列出的每個 pid 逐一 kill（勿 pkill 整批，避免誤殺）
  kill <pid> <pid> ...
  # 3) 確認 lock/pid 檔已清；未清則手動刪除，否則 obs-run.sh 拒啟
  ls run/tw2cluster.lock run/obs-<舊id>.pid 2>/dev/null   # 應無輸出
  rm -f run/tw2cluster.lock run/obs-<舊id>.pid            # 僅在進程已停但仍殘留時執行
  # 4) 起新 run
  cd /home/vincent/rea-work/tx2-go-re && scripts/obs-run.sh obs-<new-id>
  ```
  新 run-id 換進上表所有命令再重跑。

## 4. 驗收通過的客觀判定（全部滿足才算 P1 過）

| 判定 | 命令 | 預期 |
|---|---|---|
| 通道乾淨 | `python3 tools/family_parity.py --run <id>` | extras=0 |
| 總閘 | `python3 tools/parity_gate.py --run <id>` | `PARITY GATE: PASS` |
| 五主線 | `python3 tools/p1_mainline.py --run <id>` | M1..M5 全 PASS（5/5） |
| 零槽丟幀 | `grep -c "key0-drop" run/cluster-manual-<id>.log` | 0（ghost 0x05 除外，數字寫明） |
| Jaeger | `http://127.0.0.1:16686` 查該 run trace | 有 `session.auth` 與 `session.enter_world` span |

未過任一項 → 開缺陷票回六步流程（plan Task 5 step 3），本清單結果欄不得標通過。
