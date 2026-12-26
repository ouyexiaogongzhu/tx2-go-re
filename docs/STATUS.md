# STATUS — tx2-go-re 主線現況（v3.2 收尾）

> 產線：`docs/v32-close` worktree `tx2-go-re-wt-close`；本檔只記 git／檔案條目可核實事實。
> 詳細交付表見 `docs/superpowers/v3.2-delivery-report.md`。

## 主線

- HEAD：`7e42506`（`Merge chore/deadcode4: remove 4 dead functions`），分支 `integration/w3-20261224`
- 工作樹：`/home/vincent/rea-work/tx2-go-re`；build 36 pkgs / 12,904 行基線見 `docs/HANDOFF.md`

## 當前 run

- `obs-7e42506`：`scripts/obs-run.sh` 啟動，pid `1258691`（`tw2cluster`，2026-12-27 實測在跑）
- 產物：`run/cluster-manual-obs-7e42506.log`、`run/framelog-obs-7e42506.log`、`run/obs-7e42506.pid`
- 該 run 尚無實機登入流量；`parity_gate`／`p1_mainline` 對無 TX run 一律 FAIL（未登入前基線，非缺陷判定，見 `docs/superpowers/p1-acceptance.md` §2）

## 已合分支（`git log --oneline --merges`，近期 15 條）

| Merge | 分支 |
|---|---|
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
2. **parity.json 基準重索引**：deadcode4 刪除 `monsterPush`／`sendSkillQuery` 後，graph 重索引會使 matched -2，`parity_gate_check.py`（`ge` 條件）將 FAIL——重索引前須更新基準（`reports/obs-v3.2/auditdeadcode.md` §5 advisory）。
3. **審計非阻塞 findings 清償**：auditgate 2 條、auditgmstub 4 條、auditgmfollow 5 條、audite2eseed 2 條等（見交付報告 §④）。
4. **auditobstriage 遺留裁定**：原驗收條款自我矛盾，待 Manager 裁定。
5. **e2e smoke 殘留**：14 pass / 12 fail 未查（fixture 預設名撞 `entry_deny no_char` 根因已釘，見 `docs/superpowers/p1-fixture-char.md`）。
6. **W1–W4 域功能**：P1 範圍僅穩定性與可驗證性，域功能未開始（plan 範圍邊界）。
7. 已知紅測：`TestCheckBoatsLoopBodyGolden`（base 同紅，plan Global Constraints）。
