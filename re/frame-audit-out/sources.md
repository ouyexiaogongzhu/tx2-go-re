# 素材來源（9801/0081/0080 審計）

| 角色 | 請求路徑 | 實際使用 |
| --- | --- | --- |
| ORIG | `~/rea-work/tx2-go-re-sf-work/sf_orig_login.out` | **不存在**；改用 `wt-diffgate/capture/orig-live-20261218/go_replay_acctv2.log`（probe 對 VM ORIG，acct v / 3 角）→ `orig-gate-adapted.log` |
| Go | `sf_go_final1.out` / `sf_go_final2.out` | **不存在**；改用 `tx2-go-re/log/gate.log` 中 `account="v"` `2026-12-21T15:34:23` 會話 → `go-gate-slice.log` |
| 工具 | `wt-diffgate/tools/diffgate` | 已構建至 `re/frame-audit-out/diffgate` |

窗口定義：**bookkeeping** = 首個 `00ff`（baseApp claim）至首個 `0080` flag=2（回角色列表）。

Adapter：`tools/frame_audit/probe_to_gate.py`（僅本 worktree，未改 wt-diffgate 本體）。