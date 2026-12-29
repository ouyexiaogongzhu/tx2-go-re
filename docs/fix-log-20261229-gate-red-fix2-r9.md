# fix-log 20261229 — gate-red harness 修復＋Fix2 返工統合

版本基線：`8d61ea1`（分支 `fix/zombie-session-reap`）
CF：`pk-4a90d8ee`（FINDING：gate 基線已紅）、`pk-1d2d6cb2`（HANDOFF：Fix2 返工候選）

## §1 TestCheckBoatsLoopBodyGolden — harness sort-branch 公式錯誤

### 邏輯（根因／修法）
- 根因：`GoldencheckBoats_test.go:344` 計算公式
  `wantSort := tc.npcCount > 0 && checkBoatsSortBranch(tc.npcCount)` 的 `npcCount > 0`
  閘門與兩件事矛盾：
  1. ORIG mirror 語義（同檔 :126 註釋）：`if ((int64_t)v11 <= 8) sub_465602(...)`
     —— v11=0 滿足 0<=8，sort branch 照入；
  2. golden 表自身（:313）：`{"empty_npcs", false, 0, ..., true}` wantSort=true。
  `npcs_error_passthrough` 行（npcsErr=true, wantSort=false）證明正確閘門條件是
  「npcsErr early-exit」，而非「count>0」。
- 修法（一行）：`wantSort := !tc.npcsErr && checkBoatsSortBranch(tc.npcCount)`。
  8 條 golden 行全部手工覆核通過。產品碼零改動
  （`checkBoatsSortBranch` 是測試內部 mirror，其實作 `n <= 8` 正確）。

### 數據（證據）
- 修復前失敗（確定性，兩樹相同）：
  `GoldencheckBoats_test.go:346: empty_npcs: insertion-sort branch = false, want true`
  —— 2026-12-28 staging 隔離區＋2026-12-29 11:44 產品樹唯讀診斷跑。
- 血緣：此測試檔 last touched `7fcd001`（自稱 "pass full gate"），為 `64810d5` 祖先；
  公式與表由同檔自相矛盾 → 該測試自我離職以嚟確定性失敗，
  「基線變紅無人知」流程缺口見 `pk-4a90d8ee`。
- 修復後：`--- PASS: TestCheckBoatsLoopBodyGolden (0.00s)`（2026-12-29，產品樹）。

## §2 TestD20A7A11RawKeyFamily — 0x99 handler 升級後測試 body 契約漂移

### 邏輯（根因／修法）
- 根因：equip 四連修（`e7b7920`→`ea5467f`→`5eea003`→`46466ee`，全部晚於測試 last
  touched `968e7d9`，其後至 HEAD 計 122 commits）將 `onExchangeInvEqu` 由
  sig-inferred stub 升級為 decompile-derived handler：`parseExchangeInvEqu`
  （server_sync.go:604） rejects len 4..6（ORIG v6<7 branch；「无法解析（不动手）」
  @0xd16330），reject 路徑在 `e.Signal++` 之前 return。家族測試對所有 key 使用
  合成 body `u32le(1)`（4 bytes）→ 0x99 parse 失敗 → Signal 唔郁。
- 產品端行為有證據支撐（decompile＋golden-1222＋equip golden 測試釘死 parse 形狀）
  → **唔改產品碼**；改測試：0x99 改用受接受的 3B 形 `{0,0,0}`
  （page=0, pos=0, part=0 < 0xa → parse ok → Signal++），恢復家族測試原契約
  「dispatch 可達性」。其後 `exchangeInvEquState` 因背包／裝備皆空而空閘 reject
  （@0xd10218），無 burst、無狀態改動——與 ORIG 一致。
- 其餘 22 個 key 逐一核實仍係 sig-inferred stub（無條件 `Signal++`，無 parse 閘）
  → 0x99 修正後全家族應齊 Pass（已實測驗證）。

### 數據（證據）
- 修復前失敗（確定性）：
  `d20_dispatch_keys_test.go:350: IE 0x99 did not reach its handler (Signal 3->3)`
  —— 0x93/0x94/0x95 已各貢獻 1 次 Signal（3），0x99 無；測試 log 顯示
  `onExchangeInvEqu: tag="" len=4` 有被調用（dispatch 可達，parse 閘擋住）。
- pickaxe 時序：`git log -S "onExchangeInvEqu"` → 四個 equip 修復皆
  `968e7d9` 之後（`git merge-base --is-ancestor` 逐一驗證）。
- 修復後：`--- PASS: TestD20A7A11RawKeyFamily (0.14s)`（2026-12-29，產品樹）。

---

# 附錄 R9 — Fix2 返工候選：合併會話收割 no-op 修復（Qwen4 代作，未 commit）

> 工單：`task-8160ddeb-1675-4f86-a211-e37d56c121d0`（PENDING）｜基號：`8d61ea1`（fix/zombie-session-reap）
> 執行者：Qwen4（Vincent 2026-12-28 授權「按你的建議來，快點做完，不要分幾次」——本輪由審計方直接產出候選 patch）
> 界限：候選 patch **未 commit、未推**；正式 commit／放行歸實作方與獨立授權人。遵守 ponytail：最小 diff（+49/-2），不重構 merge 語義。
> 隔離區：`~/rea-work/staging-fix2-r8/`（`git clone --local`，不碰產品 tree 嘅運行時狀態）

## 邏輯（根因／修法）

**根因**（r8 實測定案，見附錄 R8）：
1. `handleDatagram` loopback-session-merge 令同一 session 物件掛兩個 map key（login peer `127.0.0.1:*` ＋ LAN alias `192.168.100.235:*`），`sess.Tag` 改寫為新 key，**舊 key 永不刪除**。
2. `ReapIdleSessions` 用 snapshot 迭代（每 key 一條目）→ 同一物件拜訪兩次 → `dropSessionLocked(ss.Tag)` 只刪新 key → 舊 key 永久殘留。
3. 後果鏈：每個 30s tick 再見同物件 → no-op drop ＋ `onDisconnect` 重觸發（`C0LogoutAt` 重設 → 世界內殭屍玩家永不 teardown；`persistRoleData` 週期性寫庫）→ synth tx 繼續爬升（殘留 key 仍被心跳迭代引用）。

**修法**（兩處，最小 diff）：
1. `dropSessionLocked`：刪除傳入 key 之外，**迭代刪除所有指向同一 session 物件嘅 key**（alias 兄弟鍵），`recvClockForget` 同 `session dropped` 日誌逐鍵執行。非合併會話（單鍵）行為與舊版完全一致（零回歸路徑）。
2. `ReapIdleSessions`：加 `reaped map[*session.Session]bool` 守衛——**每物件每輪只執行一次 `onDisconnect`**（快照入同一物件出現多次時跳過重複）。

**邊界**：`findAliasSessionLocked`／merge 區塊（server_core.go:352-361）**一字未改**——唔重構 merge 語義，只修收割器對 merge 產物嘅清理。

## 數據（證據）

### 單元測試（RED→GREEN，TDD）
- RED（未修補碼＋新測試）：`TestReapIdleSessionsDropsAllKeysOfMergedSession` **FAIL** —
  `merged session left 1 key(s) behind: map[127.0.0.1:39664:0x…]`；且 RED 輸出自帶 double-drop 簽名
  （同一輪 `session dropped 192.168.100.235:39664` ×2、`disconnect` ×2）＝r8 現場特徵喺單元級重現。[待補最終輸出檔]
- GREEN（套用 patch）：3/3 PASS；日誌顯示**兩個 key 都被刪**（`session dropped 192.168.100.235:39664` ＋ `session dropped 127.0.0.1:39664`）且 `disconnect` 只一次。
- 全量回歸 `go test ./... -count=1 -timeout 120s`：僅 `internal/server` 兩條**既有失敗**（見下節），其餘 packages 全 `ok`；`go vet ./...` 通過。

### 既有失敗（非本 patch 引入，git-stash 對照驗證）
| 測試 | 失敗點 | 純原 8d61ea1 對照 |
|---|---|---|
| `TestCheckBoatsLoopBodyGolden` | `GoldencheckBoats_test.go:346` — `empty_npcs: insertion-sort branch = false, want true` | **同樣 FAIL**（staging 同產品兩樹都係） |
| `TestD20A7A11RawKeyFamily` | `d20_dispatch_keys_test.go:350` — `IE 0x99 never reached its handler (Signal 3->3)` | **同樣 FAIL** |

兩測試檔案最後改動＝`7fcd001`／`968e7d9`（MERGE-W15 golden wave，**早於** lifecycle triple-fix 諸票）→ 屬倉庫既有紅盤，建議另票處理，唔阻塞本候選。

### 實跑重現（staging 隔離區，修補後二進制，run=`obs-fix2-r8`）
場景與 r8 完全同構：探針 `timeout 5 ./bin/botv43 -replay capture/golden/d18-c0-login-v.json`（同機雙通道→必經 merge），loginKey=1373982977 與 r8 相同。

| 時間（23:xx） | 事件 | r8（FAIL）對照 |
|---|---|---|
| 45:53.318 | `建立會話 tag=127.0.0.1:38200 loginKey=1373982977` | 同構（tag=:39664） |
| 45:53.321 | **`會話合併 tag=192.168.100.235:38200 ← login peer=127.0.0.1:38200 (loopback alias)`** | 同構 |
| 45:53.412 | `diag: sessions 0->3` | 同構 |
| 45:57.7 | 探針結束（timeout 5），LastSeen 凍結 | 同構 |
| 51:16.099 | **最後一條 synth tx**（`framelog sid=38200 n=138 op=0x9801 dir=tx origin=synth`），其後計數凍結 1966 | synth 無限爬升（n=149→167→…） |
| 51:17.239 | `disconnect 127.0.0.1:58544 account="" selected="ProbeChar"`（物件2，一次） | — |
| 51:17.241885 | **`disconnect 192.168.100.235:38200 account="botv43"`（合併物件，僅一次）** | 每 30s 重複＋C0LogoutAt 重設 |
| 51:17.243947/.243952 | **`session dropped 192.168.100.235:38200` ＋ `session dropped 127.0.0.1:38200`（合併會話兩 key 同輪全清）** | 舊 key `127.0.0.1:*` 永不刪，新 key 每 30s no-op 重 drop |
| 51:17.317 | **`diag: sessions 3->0`** | `3->1`（殘留 key 永久洩漏） |
| 51:17 之後 | `session dropped` 總數恒為 **3**（跨 ≥2 個 30s tick 無新增） | 每 30s 固定新增 2 行 |

**四條轉綠判據：4/4 命中**（①每 key 一次無重複 ②每物件一次 disconnect ③synth 終止 ④sessions 歸零）。
完整證據檔：候選包 `repro-evidence.txt`（哨兵 23:55 取樣，含 +65s synth 複查）。

### Fix1 on-path 併跑（TW2_ACTCODE=on，run=`obs-fix2-on`，23:54-23:55）
- staging conf 翻 `TW2_ACTCODE = on` 重啟後，**全部 map 印 `actcode gate: manager started (daily=30 hour=4 length=16 log=actcodes.log free=8)`**（map-2/3/6/14/16/17）——Fix1（`42f8376`，`EnvNotOff` 將 "on" 誤歸 false 集→無聲唔開閘）嘅 on 路徑正確開啟閘門 ✓（補丁前 "on"＝靜默 ungated）
- 探針登入被閘實際處理：`23:55:00.229 actcode consume: account="botv43" code=HDK bound` → `baseapp login tag=192.168.100.235:35293 account="botv43"`——激活碼消耗／綁定路徑實際行通，非僅開關表面 ✓
- 附帶觀察：呢跑消耗 staging DB 1 個激活碼（free 8→7）；產品 repo `data/` 不受影響（rsync 單向產品→staging，產品樹唯讀）
- 集群乾淨收尾：`tw2cluster=0 tw2map=0`、R386 halt done
- 證據：`evidence/cluster-manual-obs-fix2-on.log`、`evidence/phase2-output.txt`

## 候選 patch 套件
- 路徑：`~/rea-work/tx2-fix2-rework-candidate-20261228/`
  - `fix2-rework.patch`（`git diff -- src/`，89 行，2 檔，+49/-2）
  - `README.md`（套用法＋驗證指令）
  - `repro-evidence.txt`（實跑證據，自 staging 區）
- 套用：`cd ~/rea-work/tx2-go-re && git apply ~/rea-work/tx2-fix2-rework-candidate-20261228/fix2-rework.patch`
- 驗證：`cd src && go test ./internal/server/ -run TestReapIdleSessions -count=1 -v`（3/3 綠）→ 實跑重現判據見 README。

## 實跑轉綠判據（README 同步）
1. `session dropped` 總數＝按 key 數各一次（合併會話 2 鍵＝2 行），**其後每 30s 無新增**。
2. `disconnect account=…` 每物件一次（合併會話只 1 行）。
3. 收割後 framelog `origin=synth` 計數**停止增長**（65s 兩次取樣相等）。
4. `diag: sessions` 歸零（3->0）。