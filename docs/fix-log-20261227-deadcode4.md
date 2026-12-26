# fix-log 20261227 deadcode4：key0-audit §4 死碼 4 站移除

base=8690e8f，branch=chore/deadcode4，worktree=tx2-go-re-wt-deadcode。
audit 依據：/home/vincent/rea-work/tx2/reports/obs-v3.2/key0-audit.md:77（死碼 4 站）。
逐站全 src 樹 grep（含 cmd/、測試、字串）確認無 caller，、 綠。

## 逐站判定

| 站 | 判定 | 證據 |
|---|---|---|
| core:535,539 entityMethod / entityMethodSub | 刪 | 全樹 grep 0 引用（無 caller、無測試、無字串/reflection 引用；unexported 方法無法外部反射呼叫） |
| gameplay:2119 sendSkillQuery（2101-2120） | 刪 | 非 test 碼 0 caller；唯一引用在 server_gameplay_c1r5_test.go 僅註解/Fatal 訊息——TestSendSkillQueryFrameShape 實際以 protocol.BuildEntityClientMethod 直接建幀斷言（frame shape 回歸 pin），不呼叫本函數，幀形 pin 不受影響 |
| monsterai:940-944 monsterPush（935-966 含註解） | 刪 | 全樹 0 caller；專屬 log 標籤 "spawn-life"（唯一出現處）隨之移除；共用的 npcAliasHoldAt/spawnedEnsureCombatRec/spawnedBroadcastRaw/monsterWorldEntry/scheduleMonsterLife 均有其他 caller，保留 |

## 變更

- src/internal/server/server_core.go：刪 entityMethod、entityMethodSub（8 行）
- src/internal/server/server_gameplay.go：刪 sendSkillQuery 含 decompile 註解（31 行）
- src/internal/server/server_monsterai.go：刪 monsterPush 含 ORIG 註解（32 行）
- 共 -71 行；不改 protocol.json / golden。

## 驗證（實跑輸出）

- go build ./... → OK
- go vet ./... → OK
- go test -run 'GM|Gm|Skill|Monster|Entity' ./internal/server -count=1 → ok tx2/internal/server 3.392s
- go test ./internal/protocol -count=1 → ok tx2/internal/protocol 3.310s

回滾：git revert 本 commit（單 commit 純刪除）。
