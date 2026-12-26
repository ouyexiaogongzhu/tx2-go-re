# fix-log 2026-12-27｜GM console token gate（O2 調查）

base=c6404f5；分支 fix/gm-token（worktree tx2-go-re-wt-gmtok）；遵守 ponytail 最小 diff。

## 結論
- O2 的 gmtoken123 在 c6404f5 源碼上**會正確放行**（TestGMTokenAuth/query-ok PASS）。
  審計 curl 被拒非 gate 讀錯 env 名：gate 與 obs-run/cluster.ini 皆用 TW2_GM_TOKEN，
  cluster.ini（commit 版）即設 TW2_GM_TOKEN = gmtoken123。審計嘗試的第二個值
  gmtoken-obs-20261227 在整個 repo／reports／refs 均無出處，非配置值。
- **真缺陷（已修）**：gmTokenAuth 經 config.EnvStr 讀 token，EnvStr 依 ORIG 語義將值
  lower-case → 混合大小寫 token（如 GmToken123）會被悄悄改寫，字面 env 值反而被拒，
  症狀與 O2 同形。改為直接 os.Getenv（TrimSpace、不轉小寫），1 行＋why 註解。
- 拒絕回應回 HTTP 200 + {"ok":false,"msg":"gm token required…"} 係既有設計 quirk
  （非 401/403）；驗收請驗 body，勿只看 status。

## 實測矩陣（TestGMTokenAuth，go1.26.0，worktree fix/gm-token）
| # | env TW2_GM_TOKEN | 請求 | 修前 c6404f5 | 修後 |
|---|---|---|---|---|
| 1 | 未設 | 不帶 token | 放行（gate 關閉） | 同左 |
| 2 | gmtoken123 | ?token=gmtoken123 | 200 放行 | 200 放行 |
| 3 | gmtoken123 | ?token=nope | 拒（gate JSON） | 同左 |
| 4 | gmtoken123 | 不帶 token | 拒 | 同左 |
| 5 | gmtoken123 | Authorization: Bearer gmtoken123 | 200 放行 | 200 放行 |
| 6 | GmToken123 | ?token=GmToken123 | **拒（缺陷重現，RED）** | **200 放行（GREEN）** |

live curl 對 obs-c6404f5（18092）：**NOT_RUN**——現行 run 之 gate/dbmgr 服務監督未拉起
（stat 行 gate=stopped），18092 無 listener（ss 空、curl 000 連線拒絕），依工單不重啟。
gate 機制以 HEAD 源碼單元測試＋05:12 e2e（tw2gate pid 1227282 帶 token 全 200）雙重佐證。

## 正確存取法（下輪 e2e／驗收用）
- 18092 屬 [gate]（tw2gate）服務；run 內 gate 未 alive 時 18092 必連線拒絕，先確認
  cluster-manual-<id>.log 的 stat 行 gate=alive。
- curl 'http://127.0.0.1:18092/gm/api/audit?n=10&token=gmtoken123'
  或 curl -H 'Authorization: Bearer gmtoken123' …；token 為 cluster.ini 全域 TW2_GM_TOKEN。
- 拒絕時回 HTTP 200＋gate JSON（見上 quirk），判斷放行以 body "ok":true 為準。

## 證據
- 修前 RED／修後 GREEN：go test ./src/internal/server/ -run TestGMTokenAuth -v（6 子測試全綠）。
- 回歸：整包 go test ./src/internal/server/ 修前後均僅 TestCheckBoatsLoopBodyGolden 失敗，
  與 c6404f5 基線一致（既有失敗，非本票引入）；go build ./src/internal/server/ OK。
- env 事實：tw2game pid 1314581 environ TW2_GM_TOKEN=gmtoken123、TW2_GM_ADDR=0.0.0.0:18092；
  cluster.ini 唯一 dirty 為 GM_ADDR 127.0.0.1→0.0.0.0（未提交運維改動，本票不動）。

## 變更與回滾
- src/internal/server/server_gmaudit.go：gmTokenAuth 改讀 os.Getenv("TW2_GM_TOKEN")（1 行＋why 註解）。
- src/internal/server/server_gmaudit_token_test.go：新增 gate 矩陣測試。
- 回滾：git revert 本 commit（f9e77ba）或刪除 worktree；現行 run 未動，無需重啟即安全。
