# fix-log 2026-12-28 — monsterAI worldValues 全表排序（基線 CPU 55%+ 真根因）

基準：HEAD 3fbd665（branch fix/zombie-session-reap）；
證據：run/cluster-manual-obs-3fbd665-r1.log:13519 起（map-17 SIGQUIT goroutine dump）；
量度：/proc utime+stime 窗口差值（gate/map 多進程交叉印證）。

## 根因（邏輯）

- 鏈：monsterAITick（200ms ticker）→ monsterAIStep → monsterHomeStep →
  monsterSyncPos（每 monster 每 tick 最多 4 次呼叫點 :395/:412/:427/:459）
  → monsterWorldEntry（server_monsterai.go:610）→ worldValues()（server_core.go:639）。
- worldValues() 每次呼叫＝全 s.world（3870 entry）拷貝＋sort.Slice（按 Order）＋回傳；
  monsterWorldEntry 攞住佢做 EID 線性掃描——sort 對 EID 查找完全無用，純燒。
- 規模：n=3253 monster × ≤4 次/tick × 5 tick/s × (3870 拷貝＋排序) ≈ 每秒數億運算。
- 證據形態全部吻合：99% user time（純計算）；啟動即燒（11:53:41 n=1170，
  12:39 漲至 3253）；零 client 都燒；其他 goroutine 全 parked（dump 27 個全 idle，
  唯一熱 goroutine 39 被捉正在 sort.Slice 入面，帶 runtime.asyncPreempt）。

## 證據（數據）

- goroutine dump（pid 1661300＝map-17，SIGQUIT 2026-12-28 ~14:21，log:13519+）：
  goroutine 39 [runnable]：sort.Slice ← worldValues ← monsterWorldEntry ←
  monsterSyncPos ← monsterHomeStep ← monsterAIStep ← monsterAITick ←
  startTicker.func1（server_core.go:1219 monsterAITick 行）。
- 線程級（10s 窗口，/proc/task）：gate 1660975 三進程並燒 43/23/11%（tick＋GC）；
  map 1661281 燒 26/16/14%。進程級：gate 55.8% / map 59.9% / gate 66.2%。
- 工具限制（取證路徑記錄）：perf 不可用（perf_event_paranoid=4、無免密 sudo）；
  src/ 無 pprof endpoint；TW2_DIAG 未配置。SIGQUIT dump 經父進程 pipe 入集群 log 可行。
- 更正：先前 handover（reports/q-handover-zombie-reap-audit.md）把 55% CPU 歸因
  readProbeTick 死 session 重推——錯誤。重推僅 10B/5s·session（log 增速 322B/s、
  2 個 session），不足以燒 55%；op=0x9801 重推＋死 login session 無 swept 仍係真
  缺陷（另行處理），但唔係 CPU burning 根因。

## 修法

- monsterWorldEntry：先行 worldGet2(int(m.EID), m.SpaceOf()) O(1) 直搗——spawn 時
  entry 以 worldKey(eid, space)＝"%d/%d"（server_core.go:603）入 world；
  miss 先退化為無排序 s.world 掃描（同 predicate：EID 相符且 Sess==nil，
  保留 legacy 跨 space 語義）。
- 行為保持：predicate、回傳、鎖輪廓（worldMu.RLock）全部不變；只刪無用排序＋拷貝。
- 影響面：gate/map/zone 全部跑 monster AI 嘅進程（log 入 [gate] 有 141 條
  monsterAITick）；tw2game 無世界 tick 本來就 0%。

## 驗證（部署後填）

- [ ] 部署前→後 per-process CPU 窗口對比（預期 55–77% → 顯著下降）
- [ ] monsterAITick 日誌持續、monsterSyncPos 仍命中 entry（位置同步正常）
- [ ] parity_gate.py / p1_mainline.py（obs-run.sh 建議指令）
- [ ] 回歸測試 TestMonsterWorldEntryLookup（5 case：fast path／Sess 拒絕／
      跨 space fallback／legacy Space=0／nil）——已 PASS（2026-12-28）
