# fix-log 20261227 — GM 切片③：console 新增 7 個小 tab（feat/gm-third-tabs）

base `0dd300b`（feat/gm-stubs merge），worktree `../tx2-go-re-wt-gmthird`。
票源：`/home/vincent/rea-work/tx2/reports/obs-v3.2/gm-parity-inventory.md` §5 票 3。

## 變更清單

| 檔案 | 變更 |
|---|---|
| `src/internal/server/server_gmconsole.go` | PAGES + 7 tab（give/notice/rate/act/kick/bot/npc）；7 個 `pg-*` section（表單＋列表＋結果顯示）；`show()` 掛 rate/act/bot/npc 載入 hook；新增各 tab JS handler |
| `src/internal/server/server_gm.go` | `gmRateMulHandler` 改呼 `gmRateMulQuery`；`gmNpcModelsHandler` 由假 OK stub 改為真實 guidenpc 模型目錄聚合；`gmBotRows` 空清單回 `[]` 非 `null` |
| `src/internal/server/server_ratemul.go` | 新增 `gmRateMulQuery`：GET 回全部倍率；`exp/drop/atk/hp/dodge/cha_atk` query 運行時設定（同一 RWMutex，遊玩 getter 立即生效）；非正數/非數值回 `ok:false+error`，不假 OK |
| `src/internal/server/gmconsole_third_tabs_test.go` | 新增：`TestGMConsoleThirdTabs`（30 條頁面/API 存在性表驅動）＋ `TestGMThirdTabAPIs`（httptest 直呼 12 條 API 實際行為，含透明失敗路徑） |

## 7 tab ↔ API 對照

| tab | API | 後端狀態 |
|---|---|---|
| give 道具發放 | `/gm/api/give?name=&item=&count=` | 既有真實（入 Inventory＋inv ack） |
| notice 公告 | `/gm/api/notice?msg=` | 既有真實（mailNoticeFrame 廣播全線上） |
| rate 倍率 | `/gm/api/ratemul[?exp=&drop=&atk=&hp=&dodge=&cha_atk=]` | **本次補運行時 setter**（原本只讀；atk/hp/dodge 設定同時重置三階層為新基準，同 LoadRateMul 無 tag 語義） |
| act 激活碼 | `/gm/api/actcode` 列表＋`/gm/api/actcode/grant?name=` | 既有真實（actcode Manager Grant/FreeCodes） |
| kick 強下線 | `/gm/api/kick[?name=]` | 既有真實（留空=踢全部已選角，binary parity） |
| bot 模擬玩家 | `/gm/api/bots`＋`bot/spawn?name=&lv=&school=`＋`bot/clear` | 既有真實 |
| npc 外觀 | `/gm/api/npcs`＋`npc/models`＋`npc/apply?placeId=&model=&typeNo=&dir=&x=&y=&z=&entityType=[&clear=1]` | `npcs`/`apply` 既有真實；**`npc/models` 本次由假 OK stub 改真實**（guidenpc 目錄聚合 model/typeNo/table/source/count） |

tw2gm proxy（`cmd/tw2gm/main.go`）：give/notice/ratemul/npc/models/actcode(/grant)/kick/bots(/spawn/clear)/npcs/apply 切片①時已全數入 mux（gather 或 handlePost），本次未動。

## 透明失敗（不得假 OK）實例

- `notice` 缺 `msg` → `{ok:false,msg:"missing msg"}`（測試釘住）
- `ratemul` 非正數/非數值 → `{ok:false,error:"bad exp: …"}`（測試釘住）
- `actcode/grant` 缺 `name` / grant 錯誤 → `ok:false`
- `npc/apply` 壞 `placeId` → `ok:false`
- `give` 缺 name／無此線上角色 → `ok:false`

## 驗證

- `go build ./...`：OK（worktree src/）
- `go vet ./internal/server/`：OK
- `go test -run 'GMConsole|GM|Gm' ./internal/server -count=1`：ok（含新 `TestGMConsoleThirdTabs`、`TestGMThirdTabAPIs`，全數 PASS；已知紅 boats 未觸發）
- 未測範圍：瀏覽器實頁操作（集群運行的是舊 binary 0dd300b，未授權重啟，故 7 tab 的 API 命中以 httptest 直呼 handler 代替；頁面元素由表驅動存在性測試覆蓋）

## 回滾

`git checkout 0dd300b -- src/internal/server/server_gmconsole.go src/internal/server/server_gm.go src/internal/server/server_ratemul.go && rm src/internal/server/gmconsole_third_tabs_test.go`


## 審計返工（auditgmthird D1/D2/D3，2026-12-27）

依 Qwen4 `reports/obs-v3.2/auditgmthird.md`（Verdict: FAIL，範圍限定）最小修正：

| 項 | 檔案 | 變更 |
|---|---|---|
| D1 | `src/internal/server/server_ratemul.go:126` | setter 拒收條件加 `math.IsNaN(f) \|\| math.IsInf(f, 0)`；NaN/±Inf 與其他壞值同路回 `ok:false`，不再污染全域倍率／回空 body |
| D2 | `src/internal/server/server_gmconsole.go:568` | `esc()` 字元類加 `'`，映射加 `"'" -> "&#39;"`；giveOnline onclick 單引號 JS 字串不可再被角色名逃逸 |
| D3 | `gmconsole_third_tabs_test.go` | 測試設 exp=3.5 前保存原值，`t.Cleanup` 還原全域 exp（不再洩漏狀態） |
| D3 | `src/internal/server/server_gm.go:393` | 註解：`npc/models` 的 TypeNo 取組內首列目錄行，一模型多 typeNo 時屬任意（apply 另收 typeNo） |

新測試：
- `TestGMThirdTabAPIs`：`exp=NaN/Inf/-Inf/-0` → 全部 `ok:false`，且 `ExpMultiplier()` 維持 3.5 不變（bad set 後斷言未變）。
- `TestGMConsoleThirdTabs` 表驅動加 2 條：`&#39;` 映射與 `/[&<>"']/g` regex 存在性。

驗證（worktree src/，go1.26.0）：
- `go build ./...`：OK
- `go test -run 'GMConsole\|GM\|Gm\|RateMul' ./internal/server -count=1`：ok（全 PASS；已知紅 boats 未觸發）
- TDD：還原 `server_ratemul.go`／`server_gmconsole.go` 至 HEAD 53295d9 → 新案例 RED（NaN/Inf 案與 esc 兩案皆 FAIL）；套回修正 → GREEN
- `gofmt -l`：本機 gofmt(go1.26) 對 base 0dd300b 即標 45 檔（含全部既有檔），本次 4 個改動檔無新增格式違規（gofmt -d 差異均為既有段落）；非本切片回歸

回滾：`git revert <本 commit>` 或 `git checkout 53295d9 -- src/internal/server/server_ratemul.go src/internal/server/server_gmconsole.go src/internal/server/server_gm.go src/internal/server/gmconsole_third_tabs_test.go`

## CORRECTION：D2「已閉合」為假宣告（auditgmthird2 返工，2026-12-27）

**前說法錯在哪**：上節宣稱「esc() 加 `'`→`&#39;` 後，giveOnline onclick 單引號 JS 字串不可再被角色名逃逸」——錯。`esc()` 是 HTML 層跳脫；onclick 屬性內的值會先被 HTML 解析器解碼 entity（`&#39;` 還原成 `'`），**然後**才編譯成 JS handler。角色名 `x';window.__inj=1;//` 逃逸仍成立（Qwen4 auditgmthird2 §2 同版機器重現）。上節的 2 條測試（`&#39;` 映射／regex 存在性）只釘原始碼文字，不驗行為，屬無效覆蓋，已移除。

**真修法**（`server_gmconsole.go`）：名稱類資料一律不進 onclick JS 字串——改放 `data-*` 屬性（esc 用於屬性值屬正確用法）＋ 事件委派 `closest()`/`dataset` 讀值：
- accounts（原 :615/:616）：lock/delete 按鈕改 `data-act`/`data-acc`/`data-v`，`#acc-t` 委派
- tele（原 :652）：del 按鈕改 `data-act='teledel'`/`data-tele`，`#tl-t` 委派
- giveOnline 選角按鈕（audit :1032）：改 `data-act='givepick'`/`data-name`，`#give-online` 委派直接設 form 欄位

**驗證到什麼程度**（worktree src/，commit feat/gm-third-tabs）：
- `TestGMD2NoOnclickNameEmbedding`：原始碼斷言 4 種 onclick 內嵌 esc(name) 模式不存在、7 種 data-*/委派模式存在。
- `TestGMD2AttributeEscapeBehavior`：node v22 實跑——從 `GMConsoleHTML()` 逐字抽出正式 `esc()` 與三處正式 row 模板，以惡意名 `x';window.__inj=1;//` 產生 row HTML，斷言：row 無 `onclick=`、payload 無未跳脫出現、data-* 屬性值 entity 解碼後與原名完全相等（getAttribute 取回原名）、委派 handler 存在。**邊界**：jsdom 未安裝，未做真瀏覽器點擊模擬；「payload 不在 JS 編譯語境」由 row 無 onclick＋屬性值封閉性證明。
- `go build ./...`：OK；`go test -run 'GMConsole\|GM\|Gm\|RateMul' ./internal/server -count=1`：ok。

回滾：`git revert <本 commit>`。
