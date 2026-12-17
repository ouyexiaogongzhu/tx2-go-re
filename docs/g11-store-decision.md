# G11 — crg vs map-pm store decision (2026-12-17, Task 11)

## Decision

**兩個 store 並存、分工明確，不合并：**

1. **map-pm（ContextForge platform, repo `tx2106serverc-zword`=9034c7f4）= binary/RE 知識的權威 store。**
   - 入面係 zword 3707 symbols + 20343 CALLS edges —— binary wins 原則下，函數Body真相
     （spawnedPersistLoad@0xb31120、loadSpawnedOnce@0xb31140、SpaceOf 等）全部以呢邊為準。
   - Task 11 嘅 G12 实做就係行呢條路：zword decompiles（`extract/decompiled/*.c`）直接引
     symbol+address，冇經 crg。
2. **crg（code-review-graph, `--data-dir .graph-tx2`）= Go 重建 repo 嘅 call-graph 工具，
   只用喺 Go 側 audit（dead-code/stub/impact），唔做 RE 知識庫。**
   - 2026-12-17 rebuilt：`.graph-tx2/graph.db` = **16368 nodes / 50286 edges / 3161 files**
     （PROBLEMS.md 舊數字 5017/17648 已過時；master 合併 Wave 1-3 後 repo 大咗 3 倍）。
   - `dead-code --data-dir .graph-tx2` verified 行得（ Airport repo isolation rule：
     必須帶 `--data-dir`，唔然會撞 ~/.code-review-graph 全局 db）。
   - 入面大量 `sig-inferred stubs.go` 節點係重建痕跡——正好俾 dead-code/impact 查询用，
     唔係知識入庫候選。

## Rationale

- 兩邊入嘅嘢唔同物：map-pm 入係**原裝 binary**（zword decompiles、symbols、CALLS），
  crg 入係**Go 重建碼**。原裝 binary 無 call graph（PROBLEMS.md G11 原文），所以 crg
  永远取代唔到 map-pm；map-pm 都無 Go 重建嘅 stub/dead-code 視圖，所以唔使搬入 map-pm。
- 查詢路徑已經機器鎖定：RE/源碼查詢行 platform MCP（rule_gate.py 強制）；crg 係本地
  dev 工具，無 gate 依賴。合并兩邊只会造多 one store two truth。
- 代價零：crg rebuild 一次 ~4 分鐘（3161 files），無需 wire 任何 code。

## Verified facts (2026-12-17)

- `code-review-graph build --data-dir .graph-tx2` @ tx2-go-re: OK（16368 nodes/50286 edges,
  built on master@722aa94）。
- `code-review-graph dead-code --data-dir .graph-tx2`: OK（列出 stubs.go dead funcs）。
- ContextForge `code_search_text repository_id=tx2106serverc-zword` → **REPOSITORY_NOT_FOUND**
  （project=tianxia2-revival）。map-pm 嗰 3707 symbols 喺 platform API 呢層而家搵唔到——
  要嘛 repo registered 喺别的 project/ID，要嘛未 migrate 過嚟 18766。見 new problems。

## New problem flagged

- **G11a**: map-pm repo `tx2106serverc-zword`(9034c7f4) 喺 ContextForge platform
  (192.168.100.235:18766, project tianxia2-revival) `code_search_text` 404。
  zword decompiles 目前靠磁盘 `~/rea-work/tx2-go-re/extract/decompiled/`（2849 files）
  直接讀，唔靠 platform index。Map platform 邊要確認 repo registration status。