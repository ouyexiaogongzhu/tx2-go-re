# fix-log 2026-12-27：土地公公拒閘改 SpaceID==tpHellSpace，刪 NPCSpace 死欄位

票別：修復票｜分支：`fix/kobold-space`（worktree `tx2-go-re-wt-kspace`，基線 `5b848b8`）｜執行主機：235（ssh desktop）
CF gate: koboldspace count=1 opposing=false（gate-excerpts/koboldspace.txt；pk-3e35c2ee-be76-4930-a719-57b45f0a07c5）
依據：`/home/vincent/rea-work/tx2/reports/obs-v3.2/orig-npcspace-evidence.md`（sha256 47efee06d6e89cb60b3ac753d8e4caa108d04e945953801bf58b9f3a59995ec6）

## 根因

ORIG onSummonKobold @0xa2ab60 拒閘讀 world 條目 +0x94＝SpaceID（obs-v3.2 P1/P3）。go-re 側
`aoiEntry.NPCSpace`（原 types.go:416）全 repo 零賦值（P7），`server_login_g.go:659`
`if e.NPCSpace == 14` 永假 → 拒閘死碼，黃泉幽境手打 summonKobold 不拒。

## 變更清單

| 檔案 | 變更 |
|---|---|
| `src/internal/server/server_login_g.go:659` | `if e.NPCSpace == 14` → `if e.SpaceID == tpHellSpace`（常數 `server_friendtp.go:53`，0x0e）；log 字串 `NPCSpace=%d` → `SpaceID=%d`；L639 分支註解同步 |
| `src/internal/server/types.go:416` | 刪 `NPCSpace uint32` 死欄位 |
| `src/internal/server/types.go:1865` | 刪 `type NPCSpace int` placeholder |
| `src/internal/server/kobold_orig_test.go:72` | `e.NPCSpace = 14` → `e.SpaceID = tpHellSpace`（真閘輸入）；L66 註解同步 |

grep NPCSpace 全 repo：0 命中（修後复核）。型別配對：`SpaceID uint32` vs 無型別常數 `tpHellSpace = 0x0e`，可比對；未動 `koboldWorldEntry` 的 `SpaceID: 1` 預設（成功路徑測試即普通空間樣本）。

## 先紅後綠

- RED（修前，僅 stage1 測試改動）：`TestKoboldSummonHellSpaceRejected` 以 `e.SpaceID = tpHellSpace` 驅動，舊 NPCSpace 閘不觸發 → 發出 summon+cool 2 幀：
  `--- FAIL: TestKoboldSummonHellSpaceRejected ... want exactly 1 frame (combat notice), got 2`（exit 1）
- GREEN（修後）：
  - (a) `TestKoboldSummonHellSpaceRejected`：SpaceID=tpHellSpace → 拒，恰 1 幀 combat notice，無 summon/cool 幀 — PASS
  - (b) `TestKoboldSummonSuccessReplyAndCooldown`：SpaceID=1（普通）→ 正常發 summon（b801…bd0005…14…）+cool（b801…bd000d…2e…）2 幀 — PASS
  - 另 3 條 kobold 測試 PASS（5/5）

## 驗證結果（235，worktree tx2-go-re-wt-kspace/src）

| 命令 | 結果 | 退出碼 |
|---|---|---|
| `go build ./...` | BUILD_OK | 0 |
| `go vet ./internal/server/` | VET_OK | 0 |
| `go test ./internal/server/ -run "TestKobold\|TestStall\|TestShop\|TestExchangeInvEqu" -count=1` | ok 35.521s | 0 |
| `go test ./internal/protocol/ -count=1` | ok 3.263s | 0 |
| `go test ./internal/server/ -run TestKobold -count=1 -v` | 5/5 PASS | 0 |

（環境：`PATH=/home/vincent/go/bin:$PATH TMPDIR=/home/vincent/tmp-go`）

## 缺證（維持 inferred／NOT_RUN）

- worldGet 本體（ORIG 0xaf7480）未 decomp：`e.SpaceID ≡ worldGet(e)+0x94` 為同形推論（obs-v3.2 I1），+0xc0/+0xc8 key 欄位名缺原件 → **inferred**。
- 真機對照（黃泉幽境實機 0xBD/sub122 應拒、原野應過）：**NOT_RUN**。

## 回滾

`cd /home/vincent/rea-work/tx2-go-re && git worktree remove ../tx2-go-re-wt-kspace --force && git branch -D fix/kobold-space`（或 revert 本分支 commit）。
