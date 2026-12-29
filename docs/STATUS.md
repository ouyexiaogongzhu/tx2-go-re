# STATUS — tx2-go-re 主線現況（v3.2 收尾）

> 產線：`docs/v32-close` worktree `tx2-go-re-wt-close`；本檔只記 git／檔案條目可核實事實。
> 詳細交付表見 `docs/superpowers/v3.2-delivery-report.md`。

## 主線

- HEAD：`c6404f5`（`Merge fix/gm-mapimg: fallback data/mapimg when terrain res missing`），分支 `integration/w3-20261224`
- 工作樹：`/home/vincent/rea-work/tx2-go-re`；build 36 pkgs / 12,904 行基線見 `docs/HANDOFF.md`

## 當前 run

- `obs-c6404f5`：`scripts/obs-run.sh` 啟動（首啟 2026-12-27；pid 以 `run/obs-c6404f5.pid` 現值為準，`1314572` 為歷史值、重啟後失效——auditv32close2 N-3）
- 產物：`run/cluster-manual-obs-c6404f5.log`、`run/obs-c6404f5.pid`（framelog 空——尚無登入流量；auditv32close2 N-4）
- 該 run 尚無實機登入流量；`parity_gate`／`p1_mainline` 對無 TX run 一律 FAIL（未登入前基線，非缺陷判定，見 `docs/superpowers/p1-acceptance.md` §2）

## 已合分支（`git log --oneline --merges`，近期 16 條）

| Merge | 分支 |
|---|---|
| `c6404f5` | fix/gm-mapimg |
| `7e42506` | chore/deadcode4 |
| `8690e8f` | fix/gm-race-reads |
| `41dec84` | fix/e2e-seed |
| `04fe192` | feat/gm-createdat |
| `4c2d4c0` | feat/gm-followup2 |
| `1d24da0` | feat/gm-third-tabs |
| `191d874` | docs/stub05-count |
| `10f1628` | chore/stub05 |
| `3f934c2` | feat/gm-followup |
| `8005f3c` | fix/key-blind |
| `17585db` | docs/p1-acceptance |
| `0dd300b` | feat/gm-stubs |
| `19d4280` | chore/p1-gate-hook |
| `bb231d9` | docs/p1-fixture |
| `f6dedec` | feat/p1-mainline |

## 待完成

1. **Vincent 上機驗收**：`docs/superpowers/p1-acceptance.md` 8 步清單全部待填（結果／截圖欄位留空＝未驗收）。
2. **parity.json 基準重索引**：deadcode4 刪除 `monsterPush`／`sendSkillQuery` 後，graph 重索引會使 matched -2——20261229 gate 實測 baseline matched=2508/0.8723、fresh 2538/0.8828 全 OK（餘裕 +30），重索引 -2 仍過 `ge`；重索引前照舊用 `parity_gate_check.py` 覆核（`reports/obs-v3.2/auditdeadcode.md` §5 advisory；證據 `run/gate-20261229-fix2closure.log`）。
3. **審計非阻塞 findings 清償**：✅ 20261229 清償完成（Manager）——代碼側已全部喺此前重構波閉環（逐項核對 master 原件）：auditgmstub 4 條＋auditgmfollow F1–F5（persist row eid＋錨點匹配、地形 fixture、boot 還原、bad y 400、串行鎖＋原子寫）→ `b53b294`＋`docs/fix-log-20261227-gm-followup2.md`；auditgmthird2 D2 XSS → `9892259`（merge `1d24da0`）→ `auditra.md` PASS；auditstub05 計數勘誤 → master 已更正 72/83 站；auditgate O1/O2＋audite2eseed 瑕疵B（EnsureAvatar MAX+1）→ 接受並延遲（DECISION `pk-a7ef941a`）；清償明細 → WORKING_NOTE `pk-48a8957a`；文書側修正＝本 commit。
4. **auditobstriage 遺留裁定**：✅ Manager 已裁定 20261229（DECISION `pk-a7ef941a`，PROPOSED 待獨立批准）：維持雙判準（key 前綴＋inner0 觀測）；驗收「不在族內」例由 0x99 改 0xb6；否決嚴格語義（會與原 0xa6 條款衝突）；status 維持 inferred 不升。
5. **e2e smoke 殘留**：seed 已修（`6a2ae22` → merge `41dec84`）：before 14 pass/12 fail → after **23 pass/3 fail**（audite2eseed PASS）；殘留 3 fail 已逐條歸屬既有 dial2↔ORIG 下行差距、未修（`reports/obs-v3.2/audite2eseed.md` §5）。
6. **W1–W4 域功能**：P1 範圍僅穩定性與可驗證性，域功能未開始（plan 範圍邊界）。
7. ~~已知紅測 `TestCheckBoatsLoopBodyGolden`~~ ✅ 20261229 已修（`f614326` boats 排序閘對齊 golden 契約；gate 4/4 全綠，證據 `run/gate-20261229-fix2closure.log`）。
