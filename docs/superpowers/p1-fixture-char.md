# P1 Task 3 — 試用 fixture 角色取證固定

> 票：P1 Task 3（plan `docs/superpowers/plans/2026-12-27-p1-enter-world-stable.md:50`）
> 基準：`3ea89ee`（integration/w3-20261224）；分支 `docs/p1-fixture`；唯讀分析，未改源碼。
> 取數方法：235 `data/tw2.db`（live cluster DB，`conf-test/cluster.ini` → dbmgr 32220）以 python3 sqlite3 **read-only URI** 讀 `characters`／`accounts` 表（平台 MCP `game_find_*`／`game_decode_cdata` 工具指向 Day-1 遊戲庫，不含 go-re store，故不適用；未用 sqlite CLI）。

## 1. 選定的試用 fixture 角（characters 表實讀，2026-12-27）

| 欄位 | 值 |
|---|---|
| id | **13** |
| account | **botv43**（bot 帳號，`src/cmd/botv43/main.go:32` 預設登入者） |
| name | 江南·流雲渡（存儲 bytes `e6b19fe58d97c2b7e6b581e99bb2e6b8a1` = UTF-8 編碼） |
| charref（obs 鹽摘要） | `d9bf012a2f15` |
| level | 1 |
| school（存值） | 9（wire physique[0] 取 `school & 7`，`src/cmd/tx2seed/main.go:114`） |
| birthplace | 1 |
| slot | 1 |
| spaceID / pos | 1 / (1582.0, 1.0, -302.0)（已存檔位置） |
| dead | 0 |

選它而非其他 12 列的理由：**帳號非空（charlist 可見）＋名稱 bytes 穩定＋有已存位置＋登入憑證在 repo 內可追溯**。備選：id=6 `gmprobe`/`Dak娴嬪憳160737`（GM 白名單帳號，`TW2_GM_ACCOUNTS=gmprobe,gmadmin`）。

DB 其餘事實：13 列中 8 列 `ProbeChar`，其中 **6 列 `account=''`（孤兒列，charlist 永不可見）**；`e2euser` 帳號存在（accounts 表 2026-12-22 建，pbkdf2 credential）但 **名下 0 角**。

## 2. 登入→選角→進世界流程（供 M1 重放）

gate UDP 32200 / base 32201（`conf-test/cluster.ini`）：

1. `a1` 163B 登入（帳號+md5 wire digest）→ 0080 loginReply／token（dispatch `src/internal/server/server_login.go:28`）
2. b801 reliable channel → `onAccountLogin` b801|48（`server_login.go:1630`）→ `enableEntities` b801|19（`:886`）
3. charlist burst：0082 detail×N → 0081 count → 0080 flag=2（ORIG baseapp.go:3478 對照，`server_login.go:1706` 註解）
4. **0xc3 select**（`server_login.go:465-477`，name = `payload[1:1+n]`）→ `selectCharacterImpl`（`:2245`）
5. 進世界 bundle：0005 / 0006 / 0007 / 0008 / 9c01|0a 各族（M1 期待，見 plan 主線表）

## 3. M1 取證期望（fixture 角必須出現的 key）

- facts：`facts-ent-<run>.jsonl` 有 `entry_requested` → `entry_decision allow`（fixture ref `d9bf012a2f15`）
- downlink：0005/0006/0007/0008/9c01|0a 各族齊、皆 keyed、`key0-drop` == 0（ghost 除外）
- framelog 行可過 `tools/p1_mainline.py` M1；Jaeger 有 `session.auth`、`session.enter_world` span
- deny 時會見 `entry_decision deny reason=no_char`＋gate log `login rejected ... reason=select: no char <name>`

## 4. `entry_deny no_char` 根因（已釘，非待查）

**條件**：`selectCharacterImpl`（`src/internal/server/server_login.go:2269-2274`）呼叫 `FindCharacterByNameGlobal`（`src/internal/store/store_impl.go:1664-1672`，SQL `WHERE name = ? OR nameHex = ? ORDER BY id ASC LIMIT 1`）；**查無此列（err 或 nil）→ deny no_char ＋ `sendLoginFail("select: no char "+name)`**。

**誰被 deny**：`run/facts-ent-obs-6bb39c6c.jsonl` 兩行 `character_ref=d7ad3578bf43`（deny no_char，session 127.0.0.1:53688）；該 ref == `sha256("tx2-charref-v1|SeedChar")[:6]`（鹽演算法 `src/internal/obs/event.go:41-50`），與 DB 13 角逐一重算皆不符 → 被 deny 的名字是 **`SeedChar`，不存在於 live DB**。

**根因**：`tw2e2e`／probe 預設選 `SeedChar`（`src/cmd/tw2e2e/main.go:86`、`scripts/e2e.sh:159`），但 live `data/tw2.db` 從未種入該列——`scripts/e2e.sh:60-63` 只 seed 到拋棄式 `tw2-e2e-$TS.db`，cluster 模式下不碰 `data/tw2.db`；`accounts.e2euser` 卻已存在 → 每次實機/remote e2e 選角必撞 no_char。log 蹤跡：`run/cluster-manual-obs-6bb39c6c.log`（2 次，23:48/23:53）、`cluster-console.log`、`cluster-manual-6080891{,b}.log`、`cluster-manual-obs-128f85a.log`。

**e2e smoke「14 pass/12 fail」殘留**：235 `run/`、`logs/`、`docs/` 均無 `pass=14 fail=12` 的 tw2e2e 原始輸出（tw2e2e 摘要格式為 `total=N pass=N fail=N`，`src/cmd/tw2e2e/main.go:943`）。數字未落檔、無法對帳，本票以 log+facts 直接釘根因取代對帳。

## 5. 建議票（本票未動源碼）

1. **seed SeedChar**（修 no_char，小改）：`bin/tx2seed -db data/tw2.db -account e2euser -char SeedChar`（tx2seed 對已存在列冪等 upsert，`src/cmd/tx2seed/main.go:130-133`）；不改 server 碼。
2. **孤兒角所有權（INCONCLUSIVE，待 ORIG 對照）**：`FindCharacterByNameGlobal` 回 id 最小列 → `ProbeChar` 命中 id=3（`account=''`）；所有權檢查（`server_login.go:2291-2302`）僅在 `c.Account != ""` 時擋 → **任何已登入帳號可 0xc3 選進孤兒角**。ORIG 對空 account 列的行為未查，verdict=INCONCLUSIVE，補 decomp 證據後再定是否為 bug。
3. **183 實機亂碼名待查**：`run/cluster-manual-*.log` 2026-12-26 02:10 兩行 `192.168.100.183:45890` `select: no char \x01…`（0xc3 name 解出亂碼）；疑 name 長度/編碼解析，與本根因無關，另行立票。

## 6. 已知限制

- **帳密不落檔**：本文件一律 [REDACTED]。憑證指針（不載值）：`src/cmd/botv43/main.go:33`（bot 預設）、`scripts/e2e.sh:159-167`、`tools/probe_charlist.py:28`。
- 中文名以 UTF-8 bytes 儲存；0082 charlist 在 GBK 客戶端顯示 mojibake，但 0xc3 回傳同 bytes 仍可選中（botv43 已驗證流程）。
- fixture 角 position 為 seed 值；M1 重放以實際 facts 為準。

## 7. Ledger 對應更新（status 不變）

`docs/orig-parity-ledger.md` world 小節 `0081`/`0082` 兩列 feature 欄追加 fixture 參照（本 commit）。
