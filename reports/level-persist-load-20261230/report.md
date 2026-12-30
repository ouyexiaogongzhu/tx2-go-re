# Lane 85 level-persist-load — 重登後 level 重置修復（2026-12-30）

Branch: `proto/level-persist-load`（base 4bfc4f777ce9839303a243ddb002152a3379b2f3，worktree `~/rea-work/tx2-go-re-wt-lpl`）

## 症狀
真機重登後角色 123456 level 2→1、exp=40 保留（`logs/tw2cluster-20261230.log`
`persistRoleData "123456" id=18 errs=0 level=2 ... exp=40` → 同行 10:11:28 `level=1 exp=40`）。

## ORIG 對照（契約⑮證據）
- ORIG `persistRoleData @0xae7f40`（偽代碼 `extract/decompiled/server--__*Server.persistRoleData.c`）：
  SaveCharacterQuests → QuestProgress → Cash → PP(flag) → Vitals → **Exp** → Inventory → Equipment →
  Skills → SkillData → Shortcut(len gate) → MonsterSouls → Friends。**沒有獨立 SaveCharacterLevel**。
- ORIG exp 寫入 SQL＝**`UPDATE characters SET level=?, exp=? WHERE id=?`**（tw2server.exe 字串表，
  長度 47=0x2f 與 SaveCharacterExp 偽代碼 `&g_d0d2e2, 0x2f` 精確吻合）→ level 與 exp 同一條 UPDATE 持久化。
- 載入側：ORIG charlist `SELECT id, COALESCE(level,1), COALESCE(exp,0) FROM characters`（字串表）；
  Go `characterFromVals` 讀 `level` 欄（store_impl.go:1748）、selectCharacter 帶入 entry
  （server_login.go:2596 `Level: c.Level`）——載入鏈完整，缺的只有 save 側 level 欄。
- 旁證：Go `roleSaveFingerprint`（server_gameplay.go:79）本來就把 `{exp, level}` 當同一持久化 domain。
- 修法＝**save 補 level 寫入**（ORIG 同款合併 UPDATE），非 load 由 exp 重推（ORIG 不這樣做；
  `leveldata--ApplyExp` 在 ORIG 語料 0 個調用者）。

## 修復（最小 diff）
- `src/internal/store/store_impl.go` `SaveCharacterExp`：`saveCharSimple("exp")` →
  `UPDATE characters SET level = ?, exp = ? WHERE id = ?`（c.Level, c.Exp, c.ID）。
- `src/internal/server/server_gameplay.go:397` 註釋修正：原「ORIG folds ToLocal(pos,space) into exp write」
  有誤，實為 level+exp 合併 UPDATE（position 另有獨立 UPDATE，行為不變）。

## 任務（quest）重置判定
quest 持久化鏈**完整無缺口**：`SaveCharacterQuests` 已寫 `quests=?, questFlags=?`（與 ORIG 字串表
`UPDATE characters SET quests=?, questFlags=? WHERE id=?` 一致）；載入 `characterFromVals` 反序列化
quests/questFlags；selectCharacter 帶入 entry。用戶報「任務重置」與 level 回退同期出現，
判定為 level 回退的下游症狀（客戶端按 level 門任務可得性/顯示），未發現第二個持久化缺陷。

## 測試（RED→GREEN）
- RED `internal/store/level_persist_test.go TestSaveCharacterExpKeepsLevel`（修復前）：
  `reload level = 1, want 2 (exp=40 kept)` — FAIL，與 log regression 同形。
- GREEN（修復後）：`ok tx2/internal/store`。
- 回歸：`go test ./internal/server/ -count=1` → ok (74.6s)；`go test ./internal/store/ -count=1` → ok；
  `go vet ./internal/store/ ./internal/server/` → 0 輸出；新改 hunks gofmt 0
  （store_impl.go 有 base 即存在的無關 drift @2635 Store wrapper 對齊，未動）。

## 部署候選
commit 之後的 `proto/level-persist-load` head 是 level 重置修復的部署候選；本次唔部署唔重啟，
在線服務繼續跑舊 build（重登仍會回退 level，直至部署）。

## NOT_RUN
- 真機重登驗證（需部署新 build；現網未動）。
- ORIG 偽代碼 g_d0d2e2 常數→字串的逐位址映射（用字串表長度 0x2f 精確匹配代替）。
