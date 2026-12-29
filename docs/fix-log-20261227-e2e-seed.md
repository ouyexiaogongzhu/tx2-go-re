# fix-log 2026-12-27 — e2e smoke `entry_deny no_char`（SeedChar 不在 cluster DB）

- 分支 `fix/e2e-seed`（base `191d874`，worktree `tx2-go-re-wt-e2eseed`）
- CF gate: e2eseed count=1 opposing=false；支持 pk-c95fd841-e353-4009-aa0e-0cde01157325
- 驗證方式：既有 live cluster（235，`conf-test/cluster.ini`，ports 32200/32201）上以
  `bin/tw2e2e`（`scripts/e2e.sh` cluster 分支的同一入口/同一參數）直接実跑前後對照；
  不重啟、不更動該 cluster 正式 run，不改 protocol.json/golden。

## 根因

`scripts/e2e.sh` 只 seed 拋棄式 `data/tw2-e2e-$TS.db`（`:60-63`）；cluster 模式下
dbmgr 32220 服務的是 live `data/tw2.db`，兩者不同庫。`tw2e2e` 預設 `-char SeedChar`
（`src/cmd/tw2e2e/main.go:86`），而 live DB `e2euser` 名下 0 角 →
`selectCharacterImpl`（`src/internal/server/server_login.go:2269-2274`）→
`FindCharacterByNameGlobal`（`src/internal/store/store_impl.go:1664-1672`）查無此列
→ deny `no_char`（charref `d7ad3578bf43`，`run/facts-ent-obs-10f1628.jsonl`、
gate log `04:03:55 login rejected reason=select: no char SeedChar`）。

## 修法（最小 diff，2 檔）

1. `scripts/e2e.sh`（+5 行）：cluster 分支在起 `tw2cluster` 前對 live
   `data/tw2.db` 補一次 `tx2seed`（冪等），使 e2e 自建 SeedChar——即
   `docs/superpowers/p1-fixture-char.md` 建議票 1。
2. `src/cmd/tx2seed/main.go`：修種子冪等性。`characters` 無 UNIQUE 索引
   （僅非唯一 `idx_characters_account`），原「UNIQUE 錯誤→UPDATE」路徑永不觸發，
   重複 seed 會每次多插一列（實測 seed×2 → 2 列）。改為先按
   `(account,name)` 查 id：有列→UPDATE 該列，無列→`AddCharacter`。
   實測 seed×3 → 單列、id 穩定。

## 前後對照（同一 live cluster，同一 tw2e2e 參數，-timeout 25s）

- BEFORE（`run/e2eseed-before-040339.out`，檔內時間戳 04:03:42；audite2eseed §6 瑕疵A 更正）：`total=26 pass=14 fail=12`
  gate log deny `no char SeedChar`；12 條失敗全為 no_char 下游
  （charlist/RESET_ENTITIES/spaceData/Tod/0x06/0x0c/0x07/EW2CCP/roleName/attr 等皆缺）。
- AFTER（`run/e2eseed-after-040629.out`；live DB 種入 SeedChar id=14 e2euser）：
  **`total=26 pass=23 fail=3`**；gate log `04:06:43 select "SeedChar" eid=2 space=1`，
  04:06 無任何 rejected；facts `aoi_enter` 連續入世界（sid=58251）。
  no_char 消失。

## 殘留 3 條失敗（逐條，皆為既有 dial2↔ORIG 下行差距，與本修無關、不屬本票範圍）

1. `account entity createBasePlayer eid=1 not seen`：捕獲僅一幀 0x06 且
   eid=2（`frames.hex #008` body `02000000`）；ORIG golden 期待的帳號實體
   eid=1 幀 dial2 未合成（player eid=2 的 0x06 已 PASS）。
2. `charlist frame (seeded char present) not seen`：49 幀捕獲內無 0x82
   charlist 幀；登入後 charlist burst（fixture 文檔 §2 步驟 3）dial2 未發。
3. `roleName SeedChar inside 0x07 attr stream`：0x07 CCP attr stream（ccpLen=621）
   內帶的是 entry 捕獲樣本的 GBK 名 `0cb6a5…b5d8b7bd`＝「顶顶顶顶地方」
   （`golden1222-entry.json` 模板，`server_login.go:2453`、
   `golden1222_entry_head9_test.go:96` 即按此斷言），未被即時角色名改寫；
   `replaySelfIdentityRewrite` 只覆寫 AoI 重放的 d3/d6/d7，不含 0x07 本體。

## 回滾

`git revert` 本 commit（單 commit 兩檔）；live DB 的 SeedChar(id=14) 可留
（冪等種子）或 `DELETE FROM characters WHERE id=14` 手動移除。

## 未測/邊界

- inprocess 模式未実跑（路徑未動，fresh-DB seed 邏輯不變）。
- `scripts/e2e.sh` 全流程（含 pkill/自起 cluster）未在 worktree 実跑——
  會與正在服務的 live cluster 撞 port 且 e2e.sh 會 pkill 主庫 binary，
  違反「不改 cluster 正式 run」；改以同參數直接驅動 `tw2e2e` 對照。
- 殘留 3 條屬 dial2 下行合成議題，另行立票。
