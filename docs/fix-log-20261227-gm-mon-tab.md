# fix-log 2026-12-27：GM console 新增第 10 個 tab「場景怪物」（ORIG mon tab 復刻，切片②）

- 基線 `0135376`；分支 `feat/gm-mon`；worktree `~/rea-work/tx2-go-re-wt-gmmon`；只改 `src/internal/server/server_gmconsole.go`（+327 行，consoleHTML 內）＋新測試 `gmconsole_mon_tab_test.go`。未動 server 端 API、tw2gm proxy、protocol.json/golden。

## 變更
1. `PAGES` 追加 `["mon","Mon 場景怪物"]`（第 10 個 tab）；`show()` 加 `if(pg==="mon")monLoad();`。
2. 新增 `<section id="pg-mon">`（四卡）：
   - 場景地圖：場景選單（`/gm/api/scenemap` 的 scenes）＋ canvas 底圖（既有 `/gm/mapimg/` 代理，從 `/gm/mapimg/index.json` 按 key 挑 level）＋滾輪縮放／拖拽平移／＋－適應鈕／左鍵模式（取座標・點圖生成 1 隻・框選批量生成・點圖加路線點）＋怪點／巡邏圈／路線草稿／框選矩形繪製。
   - 怪物目錄：`/gm/api/npc/models`（models 空時退回 `/gm/api/monsters`）＋名稱/編號篩選＋點選填入 spawn 表單。
   - 生成表單：spawn（no/lv/x/y/z/space/persist，參數形依 `server_gm.go` gmSpawnHandler 的 query `no`,`lv`，座標欄位為 ORIG 契約先行欄位）、spawn_area（x1/z1/x2/z2/count/space）。
   - 已生成怪：`/gm/api/spawned` 清單（eid/名字/no/lv/space/x,z/patrol/rest/persist/route）＋單隻 patrol/rest/route/persist/del 操作＋route（points JSON）、snap_y（整圖空間）、batch（勾選＋action）表單；每次提交後重讀 spawned。
3. 座標口徑同 ORIG mon tab（底圖左上角=(minX,maxZ)，py 與 z 反相）。bounds 正式來源為 scenemap `map.bounds`；本後端 scenemap 目前僅回 `{ok,scenes}` ⇒ fallback：mapimg index 尺寸×(100m/128px，ORIG 註冊常數) 推算，頁面標明「未含圖界偏移」；index 不可用時預設 6km 圖界。
4. 錯誤／成功訊息沿用既有 `flash()`／`okerr()`；純 JS/CSS，無新外部庫。

## 測試（235 實跑）
- `go build ./...` → OK（go1.26.0）。
- `go test ./internal/server -run GMConsoleMonTab -count=1 -v` → **PASS**（24 條表驅動斷言：tab、section、canvas、9 條 API 字串、4 張表單 id、show hook）。無既有 GMConsole 測試，無舊斷言需改。
- 整包 `go test ./internal/server -count=1` → 1 個既有失敗 `TestCheckBoatsLoopBodyGolden`（insertion-sort branch），已在基線 0135376 主工作樹重現同樣 FAIL ⇒ 與本變更無關。
- JS 片段 `node --check` → OK。

## API 映射（9 條＋底圖代理）
scenemap（清單＋?space）、npc/models、spawned、spawn、spawn_area、spawned/patrol、spawned/rest、spawned/batch、spawned/route、spawned/snap_y（＋delete/persist 單隻操作）、/gm/mapimg/（底圖＋index.json）。

## 未驗項／風險
- 8081 實頁未拍（worktree 未重啟服務，遵守邊界）：canvas 互動、mapimg 實圖載入、spawn 實呼未在瀏覽器驗證。
- server 端 `gmScenes()`/`gmSpawnedRowsJSON()` 目前回空 stub、spawn 只讀 `no`/`lv` ⇒ 頁面會顯示空場景提示；座標欄位現階段由 server 忽略（前端已按 ORIG 契約送出，待 server 端補座標解析即生效）。
- bounds fallback 為推算值（ORIG 常數 1 chunk=100m=128px，無 offset），取座標精度待 scenemap 提供 map.bounds 後校正。

## 回滾
`git revert` 單 commit，或 `git checkout 0135376 -- src/internal/server/server_gmconsole.go && rm src/internal/server/gmconsole_mon_tab_test.go`。
