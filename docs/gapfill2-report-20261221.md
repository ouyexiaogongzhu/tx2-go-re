# gapfill2 — B1b 定向補偽代碼報告（w4-gapfill2-20261221）

日期：2026-12-21（UTC）｜性質：純機械驗證＋帳本修補，零 LLM 出稿
CF gate: w4-gapfill2-20261221 count=0 opposing=false（無前例）

## 結論（一句）

**341 條「對唔上」帳本條目其實全部有 .c＋偽代碼**——係 deep-read-paths.tsv
生成時嘅 heuristic 過時（325 條之後 corpus 再擴過，含 reskip Task-H 改名批次），
唔係 decompile 缺口。**冇需要再跑 Ghidra/zword 批量**：抽查重跑
`zword decompile`，pseudocode 與現存檔 byte-identical（cached artifact）。

## ① 341 條 exe/source 分佈（reskip_index.json sym→exe 反查）

| exe | 條數 |
|---|---|
| tw2server | 228 |
| tw2dbmgr | 48 |
| tw2gate | 36 |
| tw2team | 19 |
| tw2map | 7 |
| tw2cluster | 2 |
| tw2game | 1 |
| 合計 | **341** |

## ② 機械驗證（照 /tmp/run-gapfill.sh 自檢精神，逐條過）

- 341/341：`extract/decompiled/*.c` 內 JSON `function.name` 與 Go symbol 完全相等
- 偽代碼覆蓋：**ok=341 / fail=0**
  - 327 條 substantive（≥120 chars）
  - 14 條 tiny（51–117 chars）但 `analysis_status=complete`，屬合法小閉包
    （例：`config--HPBaseHP60Max.func1.c` = 空 function；`config--glob..func8.c`
    = `return 0xffffff8d`）
- 分析狀態：321 partial（`// assumes: go_internal_amd64 … inferred arguments`）
  ＋ 20 complete。partial 唔等於缺偽代碼——pseudo key 都有內容，deep-read 池可直接讀

## ③ 抽查重 decompile（證明批量係 no-op）

3 樣本跨 exe（tw2server glob..func1 / tw2team Envelop.AsTeamAsk）重跑
`zword decompile --store .zword <exe> <sym>`：pseudocode 與現存檔完全相等，
status 維持 partial（zword 對 Go binary 無 PDB/DWARF，ABI 推斷常態標 partial）。

## ④ 帳本修補

- `re/deep-read-paths.tsv`：325 → **666 行**（＝ queue 全覆蓋），追加 341 行
  `func → pseudo_path（function.name 實配檔）→ grade（承 queue）`
- `re/deep-read-queue.tsv`：不變
- 備份：`re/deep-read-paths.tsv.bak-gapfill2`
- 驗證腳本：`extract/gapfill2-verify.py`（idempotent，可重跑）

## ⑤ 放棄咗乜（表 B「不補」）

- **zword/Ghidra 341 條批量重 decompile**：抽查證明輸出 identical（cached），
  跑 1–2h 純浪費；partial→complete 無 cheap 升級路徑（缺 Go 型別注入），
  深層函數要 complete 應該行 REA 定點（pipeline 第 3 級），另開任務。
