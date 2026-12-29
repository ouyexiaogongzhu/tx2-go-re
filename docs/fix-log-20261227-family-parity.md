# fix-log 2026-12-27 family parity（tools/family_parity.py）

## 邏輯
- 目的：把 live run 的 downlink 幀分族，對比 `protocol.json` `families.downlink`（golden 派生正典，全 inferred）的 key 集合，抓 live-only extra 族。背景：crash 分析三次 session 0xA6 後斷流，而 protocol.json 只有 `/families/uplink[4]/inner0/a6=2`、無 downlink a6 族——本工具把這類形狀判成 extra。只新增工具，不改 protocol.json、不改 Go 碼。
- 分族 keying 全數 reuse `tools/golden_census.py` 的 `down_group()`（R2 v1.1：`9c01|ack`、`9c01|<op>|<len>`、`9c01|<len>`、`9801|<len>`、plain prefix4），不重造輪子。
- framelog 解析沿用 `tools/frame_audit/session_diff.py` 慣例：`(NB)` trigger 行起幀、其後 `INFO framelog` hex 行收滿 NB 位元組；收不滿的區塊計入 unknown skip 行。
- framelog 未入 git（run/ 不追蹤 .log）：`<repo>/run/` 找不到時退回主 checkout `/home/vincent/rea-work/tx2-go-re/run/`。
- stdout 一頁：A) live-only extra（key／count／首見時間，按 first_t 排序）＋unknown skip 行；B) 命中 golden 族 x/145；C) golden-only 未走到（只給數字，場景未必走到）。
- 自測 `tools/family_parity_test.py`：合成 log 驗 `9c01|ack`／`a600` 分族、truncated skip、rx 幀忽略。

## 數據（235 實跑，worktree tx2-go-re-wt-familyparity）
- `python3 -m py_compile tools/family_parity.py` → OK。
- 自測：`family_parity_test OK: keys ['9c01|ack', 'a600'], skipped=1`。
- `--run 30b456d`（6.3MB，7730 TX 幀 → down_families=60）：
  - A) extras=3：`b801 count=3 first=2026-12-26T22:24:07.846`（op=0xf1 57B，`b8 01` 開頭）、**`a600 count=3 first=2026-12-26T22:24:17.089`（0xA6 npc_dialog ＝ live-only extra；count 3 對應三個 session，與斷流 crash 分析一致）**、`9c01|05|63 count=1 first=2026-12-26T23:08:39.799`（op 05 不在 golden 50 ops）。
  - unknown skip=1：同毫秒兩幀交錯（line 41606 的 15B ack 收 0/15B 即被下一 trigger 打斷），session_diff 同款 SKIP，非解析錯誤。
  - B) 57/145；C) 88。
- `--run obs-6bb39c6c`（僅 e2e 登入）：down_families=4（`9c01|ack`、`9801|10`、`a4ff`、`00ff`，全在 golden）；A) extras=0（不誤報）；B) 4/145；C) 141。
- 分支 `feat/family-parity`（base 6bb39c6）；commit 內容僅 `tools/family_parity.py`、`tools/family_parity_test.py`、本文件；不 push、不重啟 cluster。
- 回滾：`git revert <commit>`。
