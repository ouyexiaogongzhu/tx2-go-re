# PARITY-REBASE-v2 — parity-goresym 基準對 HEAD 重算（2026-12-20）

```
CF gate: parity-rebase-v2 count=0 opposing=false
```

無前例，屬新問題（cfgate slug `parity-rebase-v2` 0 命中）。

## 點解要重算（基準過時原因）

- `docs/parity-goresym.json` 舊基準（2026-12-21 06:09 +0800 生成）嘅 Go 側 pool
  來自 map_platform_dev graph DB（183 `map-pm-pg`），索引凍結喺 commit
  `1d61b6f5`（2026-12-16），**落後 HEAD 188+ commits**——ccp.go `load=str×20`
  修復（9e20976）、navgrid 新包（ed34548/f082846e）、attrstream、proofing 全部
  唔喺 pool 入面。直接重跑 tools/parity_goresym.py 輸出同舊基準逐字节相同
  （matched 2297 / metric 0.9858），證實基準過時而非工具問題。
- PM API :8090 已死、map_ingest.py 失蹤（docs/PROBLEMS.md:592 前例），所以
  用 INSERT-only 增量重索引：由 HEAD working tree 解析 `src/**/*.go` 頂層
  宣告（func/type/var/const group members＋file rows；struct fields 唔收，
  舊索引有收但只係噪聲），對齊舊 row 形狀（bare name ＋
  `/repo/src/<rel>:<line>` jsonb source_range），`source_revision=f082846e`。
  **舊 5708 rows 一行唔郁**（備份喺 out dir），只加 1953 rows → go pool 7661。
  揀 first-per-key 嘅舊 hit 全部保留，唔會令任何 status 倒退。

## 結果（HEAD = `f082846ebfeda06f6782a4569a81ecc8d6660f58`）

| stats            | 舊（1d61b6f5 索引） | 新（HEAD f082846e） | Δ |
|------------------|--------------------|--------------------|---|
| go_total         | 5708               | 7661               | +1953 |
| matched          | 2297               | 2303               | **+6** |
| renamed          | 4                  | 5                  | +1 |
| stubbed          | 141                | 136                | −5 |
| missing          | 29                 | 22                 | **−7** |
| parity_metric    | 0.9858             | **0.9884**         | +0.0026 |
| hot_missing      | 85                 | 80                 | −5 |
| cold_missing     | 84                 | 77                 | −7 |
| reachable_go     | 834                | 839                | +5 |
| reachable_goresym| 1288               | 1288               | 0 |

**零回歸**：無任何 MATCHED→MISSING/STUBBED 倒退（delta-flips.json 全核對）。

## MISSING→實現（7 條）

| ORIG symbol | 新狀態 | Go 實現 | commit 緣由 |
|---|---|---|---|
| protocol.CellPlayerAttrOffsets | MATCHED | protocol/attrstream.go:173 | ccp/attrstream |
| protocol.attrValueOffsets | MATCHED | protocol/attrstream.go:161 | ccp/attrstream |
| server.(*dakBidBook).attach | MATCHED | server/server_dak.go:288 | dakBid schema 校對 |
| server.(*dakBidBook).takeSpecIncome | MATCHED | server/server_dak.go:363 | 同上 |
| skilldata.ParseMight | MATCHED | skilldata/proofing.go:27 | 9e20976 proofing-hot85 |
| skilldata.PetNOOf | MATCHED | skilldata/proofing.go:69 | 9e20976 proofing-hot85 |
| server.terrainNearest | RENAMED | terrainNearestR @ server/server_grid.go:821 | f082846e terrain navgrid（fuzzy 撻到近名；真正入口係 terrainNearestAt） |

## stub→真實實現（go_stub True→False，5 條）

| ORIG symbol | 舊 go_sr（stub） | 新 go_sr（真實） |
|---|---|---|
| navgrid.(*Nav).Blocked | navgrid/stubs.go:273 | **navgrid/nav.go:77**（navgrid 重寫） |
| navgrid.(*Nav).Occupied | navgrid/stubs.go:264 | **navgrid/nav.go:48** |
| boatdata.Total | npcdata/stubs.go:157 | server/types.go:1983 |
| guidenpc.Catalog | guidenpc/stubs.go:235 | itemdata/catalog.go:19 |
| randprop.Roll | randprop/stubs.go:9 | server/types.go:1896 |

## 淨低 MISSING（22 條；hot=11）

- **attackRoll.missPermille（HOT）**：實現其實存在——`attackRoll_missPermille`
  （server_gameplay.go:2590，9e20976 補編），但 ORIG key 係 `misspermille`
  （method on attackRoll type），Go 用底線命名 `attackrollmisspermille`，
  key/fuzzy 都撻唔到。屬命名口徑錯配，唔係缺實現；如要收編可喺 Go 側改名
  `missPermille` 或加 alias。
- dakBidBook corpus/income/persist 系列 13 條（HOT 為主）——真實未實現缺口。
- terrainResDir（COLD）、botFallbackHome、main.announceLogPath /
  printEnvWarnings、config.init.0、console/R228 test closures（COLD 噪聲）。

## ccp.go load=str×20 對 parity 嘅影響

`config.MaxLoadFinal`（load=str×20 bit-form veto，9e20976）兩邊基準都係
MATCHED、真實實現（config_impl.go:1520）——body 內公式修復唔改 symbol 面，
parity stats 無變化，符合預期；佢嘅正確性由 goexe golden tests 釘，唔係
parity 基準嘅職責。

## 方法論 caveat（記錄用）

1. 增量索引只加唔刪：HEAD 已刪/搬走嘅舊 symbol rows 仍喺 pool（go_total
   7661 係「舊+HEAD 聯集」，唔係純 HEAD 集合）。matched/missing 判定唔受影響
   （key 撞先到舊 row 嘅 hit 維持 MATCHED）。
2. 同名唔同檔（bare name 撞名，如 `Stats`/`Total`）嘅 go_sr 歸屬取決於 DB
   回序，屬非確定性歸屬；status 判定不受影響。
3. struct fields 唔入新索引（舊索引有入，純噪聲）。
4. 新 rows 無 call edges → reachable_go 只輕微上升（+5）；HOT/COLD 分類主要
   仍由 ORIG xref BFS 驅動，方法不變。

## 產物

- 新基準：`tx2-go-re/docs/parity-goresym.json`（stats 內嵌，metric 0.9884）
- 舊基準備份：`zword-rescue-scout/out/parity-rebase-v2/parity-goresym-OLD-baseline.json`
- Go entities 舊行備份：`.../entities-go-before-reindex.csv`（5708 rows，可回滾）
- row 級 delta：`.../delta-flips.json`；重索引 meta：`.../reindex-meta.json`
- 重跑憑據：`.../parity-goresym.json`（首次同舊基準全同 → 證 DB 過時）、
  重索引後重跑輸出（即新基準同源）
- 未掂 `src/`、未掂 tools/（parity 工具原樣重跑）
