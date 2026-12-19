# Go Parity Plan v4.2 — 執行決定定案（2026-12-19）

> Supersedes: v4.1（harness 選型）。v4.2 記錄 Vincent 最終拍板＋已派嘅兩條并行 track。執行細節仍喺 v4.1＋v2.4（provenance quarantine）。

## Vincent 拍板（2026-12-19）

| 決定點 | 揀選 | 備註 |
|---|---|---|
| 數據隔離 scope | **B Hybrid**——bug-prone 家族先行（CCP/physique、create format、charlist wire-id）＋其餘 per-fix incremental | 全量 129-builder 外部化＝speculative，否決 |
| 隔離位置 | **B 并行**——嵌入 fix 循環、per-frame；唔阻塞 playable 目標 | A 先行隔離／C post-hoc 均否決 |
| 知識庫歸屬 | **兩個都寫**——ContextForge（正式 record，canonical）＋map 平台/aoci（TX2 知識落點）；BW-CKS 只剩 dump 讀 | AGENTS.md：有用資料即時入 ContextForge |
| M3 scope | **M0-M2 先**（入世界＋睇實體＋移動＝「正常玩」），M3 as-needed | 終審通過後先傾 M3 |
| 執行模式 | **2 agent 并行**＋夜間无人值守；Vincent 零中途參與、得一個終審點 | 「自動接後續任務」＝唔使每步批准 |
| Push | 只本地 commit；push 等 Vincent 批准 | standing rule |

## 已派 Track（deleg_c8c2d12a，2026-12-19）

- **Track A（sa-0-f3d81b0a）數據隔離 Phase 1**——235 tx2-go-re：`data/wire/` spec 層＋generic validator；3 家族（physique9 ORIG fixture `090100000000000080` tx2-runtime；create format；charlist wire-id）；golden test 同現有 6 個並存；本地 commit 禁 push。報告：`docs/superpowers/reports/2026-12-19-data-isolation-phase1.md`
- **Track B（sa-1-e1280559）Spike（v4.1 Track 1）**——183 Win10 VM：tw2.exe 位置／Python≥3.11／OpenPlaytest 裝唔裝到／PrintWindow capture／PostMessage input；報告 `~/rea-work/spike-report-2026-12-19.md`。決策閘：PASS＝*** 骨架／PARTIAL＝骨架＋skill input fallback／FAIL＝skill 栈自己起

## Agent 完成後主線動作（自動接續順序）

1. **實物驗證兩 track 產物**（唔信自報——commit hash／report 檔／截圖親眼睇）
2. Track B PASS/PARTIAL → harness 組裝（Phase 1，~0.5-1日）；FAIL → skill 栈自己起評估
3. Track A 完成 → physique/create/charlist fixture 鎖做回归閘；divergence list → M0 fix queue
4. 基准輪：harness vs Go server → 自動 divergence list（**取代 Vincent 手動測試**）
5. M0→M1→M2 修復迭代（harness 驗證＋夜間无人值守自動行）
6. 證據包 → Vincent 終審（唯一 human gate）

## Vincent 唯一 gate

終審：望證據包（截圖語義正確——人物 mesh/貼圖/姿態＋GameState＋實體數＋全幀 log），話「玩到/玩唔到」。中途零參與。

## 2026-12-20 執行更新（主線實物驗證＋下一步）

**兩 track 完成，主線實物驗證通過（唔信自報、親手驗）：**
- Track A（sa-0-f3d81b0a）：commit `1249ec0`＋`2afd0be` 在；`data/wire/` 3 specs（physique9／char_create_c2／charlist_wireids）＋`wire_spec_test.go` 587 行；**`go test -count=1` 強制重跑＝ok 0.055s 真綠**（106 tests、非 cache）。統計 verified=30／lead=13／unknown=3(+1)；quarantine 機器強制（TestWireSpecDirQuarantine）。新發現：origF frame 020＝UX1 golden＋name node＋header len 兩側 byte-exact；0x3f final-byte＝C2 tail byte 8 raw echo。CF: pk-77c5a684。
- Track B（sa-1-e1280559）：spike 報告 9942B 在（183 `~/rea-work/spike-report-2026-12-19.md`），6/6 PASS 證據齊（幀 BMP/PNG 副本喺 `spike-tmp/uploads/`）；**結論＝OpenPlaytest 混合方案可行**（C:\tx2\game 係正主 client、server.lst＋conf.xml 已指 235:32200；Python 3.11.9；PrintWindow 真幀 806x629／51570 色；PostMessage Enter 幀差 490-498/768；doctor+demo 13/13）。缺口＝crash-loop、登入流像素狀態機、PIL/mss。CF: pk-5978cbd1。
- aoci 謎底：127.0.0.1:3001 要 `Accept: application/json, text/event-stream` header 先至有回應（兩個 agent 報「無回應」係 header 問題；容器 Up 10 日本身活）。

**已派**：harness 組裝（sa-0-da20453e，deleg_a388ab66）——v4.2 第 2 步（Track B PASS→組裝）：清理殘留進程（qga/SYSTEM task）、crash detect＋重啟循環、ctypes PrintWindow capture、登入流像素狀態機（PostMessage 鍵）、M0 scenario runner＋證據包。