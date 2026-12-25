# fix-log 2026-12-25 — 0xC0 varlen token 幀漏回 15B reliable-channel ack

- 分支：`fix/c0-token-ack`（base `integration/w3-20261224` @ `ac6633c`；不 push）
- 範圍：`src/internal/server/server_login.go`（onB8Channel case 0xC0，ack 一行）
  ＋新測試 `src/internal/server/c0_token_ack_golden_test.go`＋本文檔。不改 golden、不重啟 cluster。

## 1. 結論

D18r2 路徑把 varlen 0xC0 pwd-token 幀送 `onAccountLogin` 後 `return`，
繞過了 b8 通用「先 ack 再 dispatch」路徑（fallback :602 / C2·C3 :634 都有
`chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, seq))`）。ORIG
`onBaseAppPacketLocked`（tw2gate 0x9502c0）的 15B ack builder 是**無條件**
的（與 C2/C3 仲裁同一条 builder 規則，見 c2c3_nameack_golden_test.go 頭註），
token 幀沒有豁免。漏 ack → 客戶端 GBN b8 pump 的 ring 永不排空 → 每 ~63ms
重送同一 48B token → 卡登錄 0% → 22.6s 後崩 `C0000005@0x460cb3`。

修法：token 分支在 `onAccountLogin` 之前補
`s.chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, seq))`（ack 帶
pre-increment ctr、echo = 該幀尾 seq u32），與其他 b8 路完全同形，不重複發
（token 分支 ack 後即 `return`，不會再落到 fallback ack）。

## 2. 症狀（實機 2026-12-25 22:53，run/cluster-manual-w3.log）

真機 client `192.168.100.183:47940`（帳號 "v"，ProbeChar×2）登入後：

- `22:53:37.717` gate 收 48B token 幀
  `b8 01 47 9e 29 9e c0 00 23 20 39…61 00 00 02 00 00 00`（尾 seq=2），
  記 `selectCharacter(0xC0-token)… -> onAccountLogin (D18r2)`，隨後只發
  0082×2（37.723/37.726）、0081（37.736）、0080 status=2（37.736）——
  **該時刻起至 45.217 沒有任何一發 9c01 echo 對到 token 的 seq=2**。
- 客戶端重送同一 48B token 共 **99 次**（`selectCharacter(0xC0-token)` 行
  計數），`22:53:37.717 → 45.217`（span 7.50s），cadence median 63.5ms /
  mean 76.5ms / min 12ms / max 1.13s（tail 2MB 內 C0-token 99 次）。
- ack 階梯佐證：token 前最後兩發 ack `22:53:37.656` ctr=1 seq=0、`37.657`
  ctr=2 seq=1；token 之後下一發 ack 已是 `22:53:38.784` ctr=4 seq=3——
  應該落在中間的「ctr=3 seq=2」（token 那發）不存在。
- `45.217` 之後 client 完全靜默（最後收包=最後一個 token＋一發 15B client ack），
  server 單向續發 1598 行（世界入口 replay），至 `22:54:07.847/848` 斷流
  ＝崩潰時刻（client 端 `C0000005@0x460cb3`，距最後發送 22.6s）。

## 3. 根因邏輯

- `server_login.go`（修前）`:599` `s.onAccountLogin(sess, nil)` 接 `:600`
  `return`——D18r2 早退分支直接進 dispatch，跳過 `:602` 的通用 ack；
  對照：parse-fail fallback `:602` ack 後才 `onBaseLoginWrapped`，
  C2/C3 `:634` ack 後才 dispatch（ORIG 同規則：先 ack 再 dispatch）。
- 可靠通道是 stop-and-wait/GBN：客戶端 b8 pump 收不到 seq=2 的 15B echo
  就視為丟失，整幀重送；server 端 charlist 已 GATED（SentCharList）不重爆，
  但 token 分支每次重入都走 `onAccountLogin`，狀態機原地打轉。
- 客戶端卡登錄 0%：token 是登入憑證幀，ORIG 收到即 ack＋進登入處理；
  客戶端在等「ack→登入響應」鏈，漏 ack 讓 pump 佔死入口路徑，
  最終 22.6s 後在 `0x460cb3`（STL vector realloc helper 附近，
  cf. pk-20738b8a UAF 形）崩潰。

## 4. 證據

### 4.1 golden（ORIG 標準答案）

`capture/golden-session-1222/analysis/frames.json`（72054 幀）`t=341.849`：

- up 48B：`b801ba853d8ac00023203965333636396431396236373562643537303538666434363634323035643261000002000000`
  ＝ `[b8 01][key ba853d8a][c0][len BE16 0023][" "+md5hex("v")][0000][seq 02000000]`（尾 seq=2）
- 同 t down 15B：`9c01ba853d8a020000000200000001`
  ＝ `[9c 01][key][ctr=2][echo=2][01]`；0082 角色列表 burst 73ms 後
  （t=341.922）才出現——**ack 先於 dispatch**。
- 鄰幀 ack 階梯（seq→ctr 一一對應）：seq=0→ctr=0、seq=1→ctr=1、
  token seq=2→ctr=2、poll seq=3→ctr=3。token 幀在 ORIG 下與其他 b8 幀
  同樣被 ack。

### 4.2 活日誌（Go 實機）

見 §2；行號引註 `run/cluster-manual-w3.log`（4.5MB）內 substring
`selectCharacter(0xC0-token)`、`9c 01 47 9e 29 9e 02 00 00 00 01`、
`9c 01 47 9e 29 9e 04 00 00 00 03`。

### 4.3 dump（暫存，未載符號前不作硬事實）

`/tmp/crash-20261225-2254.dmp`（100310B；對位址 binary 用
`/tmp/tw2-vm.exe`，md5 `76b31ae4100e1ed28d165c9b7cbdaa27`；235 的
`~/rea-work/tx2/client/game/tw2.exe` 是 md5 `c81f…` 補丁版，不可混用）：
Exception `0xC0000005` @ `0x460cb3`，nparams `[0x0,0x114]`，`eax=0x10c`，
指令 `mov edi,[eax+8]`。與 pk-abcdc6c1 已修的 DetailedPosition 根因無關：
本次崩潰前 7.5s 內有 99 次同形 token 重送（本 log 無 40B id=0 幀，
Go 亦無 15B ack 對 token——若相反則本假設被證偽）。

## 5. 修法（diff 摘要）

`src/internal/server/server_login.go` 兩處：

1. case 0xC0 頭註前加「C0-ACK FIX 2026-12-25」更正段（撤銷 V4
   「token 不得 ack」結論，原文保留在後），引 golden t=341.849。
2. token 分支 `onAccountLogin` 之前插入一行＋註解：
   `s.chanSeqSend(sess, b8AckFrame(key, sess.B801ChanCtr, seq))`
   ——與 `:602` fallback、C2/C3 `:634` 同形；ctr 由 `chanSeqSend`
   送後自增（pre-increment 語義已在函數註解釘死），echo 用既有
   `seq`（inner 尾 4B LE），不新增狀態、不改其他行為。

連帶更正（V4 結論的機器固化，紅於本修）：
`src/internal/server/fix9c01_bookkeeping_golden_test.go` 的
`TestFix9c01C0TokenNoExtra9c01` → 更名 `TestFix9c01C0TokenAckOnce`，
斷言從「不得發 9c01」改為「恰一發 15B ack（echo=幀尾 seq、key=通道鍵、
trailer 01）」——該測試鎖的正是被 golden t=341.849 反證的 V4 行為。
其餘斷言（pwd-gate 扣住、3 條 0082 golden 行）不動。

## 6. 回歸測試（golden pin）

新檔 `src/internal/server/c0_token_ack_golden_test.go`，沿用
c2c3_ack harness（真 UDP 回環、store seeded、session ctr/key 可注入）：

- `TestC0TokenAckGolden1222PlainEcho`：餵 golden 48B token →
  斷言首幀即 15B 9c01（ack-before-dispatch 順序）、key=ba853d8a、
  ctr==注入值 2（變數，非整幀 hex pin）、echo==幀尾 seq（從幀尾
  u32 推導，golden=2）、trailer 01；且全線僅此一發 15B 9c01（不重複發）。
- `TestC0TokenAckCtrFollowsSessionCounter`：同一幀在 ctr=308 重放 →
  ctr 欄位跟隨 session 計數、echo 仍=幀尾 seq——鎖「欄位是變數」。

## 7. 基線與測試輸出

- 基線（ac6633c，修前）：`go build ./...` ✓、`go vet ./...` ✓、
  `go test -count=1 ./internal/server/... ./internal/protocol/...` →
  `tx2/internal/server` **FAIL（僅 `TestCheckBoatsLoopBodyGolden`，已知基線紅）**、
  `tx2/internal/protocol` ok（log：`/tmp/c0-baseline-test.log`）。
- 修後：同命令，預期僅餘同一基線紅，兩個新測試綠（見 commit 回報）。

## 8. 風險與未解

- 客戶端在收到 token ack 後是否穩定走完登入→選角→進世界，需真機重驗
  （本修不重啟 cluster，未實測）；崩潰點 `0x460cb3` 的其他污染源
  （同地址多源，cf. 12-22 二崩教訓）不在本修範圍。
- ⑯ 雙掃收據由派工端攜帶；本 fix 的直接憑據＝golden 幀＋活日誌，
  覆蓋 kind: format/behavior（0xC0 token 幀形與 ack 規則）。
- 若 ORIG 對「token 重送」（同一幀重入）有去重 ack 行為，本修按
  「每收一幀 ack 一幀」處理（與 ORIG builder 無條件規則一致）；
  golden 只有一發 token，重送去重行為無 golden 樣本可 pin。

## 9. 回滾

`git revert <本分支 commit>`（單檔一行邏輯＋獨立測試檔，無 schema/資料變更）；
或 `git checkout integration/w3-20261224 -- src/internal/server/server_login.go`。
