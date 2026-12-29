# integrate-dec30 A/B 預組（live 驗證手冊——唔重啟，留 manager 做）

Base：`proto/integrate-dec30`（合併 10 lane，見同目錄 report.md）。
Build 產物：`/tmp/int-bin/{tw2cluster,tw2gate,tw2game}`（sha256 見 report.md §4）。
本文件照抄 lane ⑪ `reports/props-entry-fix-20261230/report.md` §3 live 驗證四項（NOT_RUN——由 manager 安排 A/B），未增刪判準。

## 1. 重啟步驟（停 tw2cluster → 換 bin → 啟動）

現行 live（2026-12-30 實查 `ps`）：tw2cluster pid 常駐，托管
`~/rea-work/tx2-go-re/bin/tw2gate --space 1|2|3` ×3 ＋ `bin/tw2game --name game`，
啟動命令 `./bin/tw2cluster run --conf conf-test/cluster.ini`（working dir = 主 checkout）。

1. 備份現行 bin：`cd ~/rea-work/tx2-go-re/bin && mkdir -p bak-pre-intdec30 && cp -p tw2cluster tw2gate tw2game bak-pre-intdec30/`
2. 停 tw2cluster：對 supervisor pid 送 SIGTERM（`tw2cluster` 收訊後退出；boot-set 文檔註明訊號路徑「管理器退出（进程不会跟着退）」——退出後逐一確認 `bin/tw2gate --space 1/2/3`、`bin/tw2game` 子進程已停，殘留則按 pid 收掉）。
3. 換 bin：`cp -p /tmp/int-bin/tw2cluster /tmp/int-bin/tw2gate /tmp/int-bin/tw2game ~/rea-work/tx2-go-re/bin/`
4. 啟動：`cd ~/rea-work/tx2-go-re && { nohup ./bin/tw2cluster run --conf conf-test/cluster.ini > run/cluster-intdec30.log 2>&1 & } ;`
5. 健康確認：`./bin/tw2cluster status`（或 `tw2ctl status`）＋ probe health，gate ×3 ＋ game 全部 `run/*.pid` 在位。

## 2. 探測命令（orig_prober live）

```
cd ~/rea-work/tx2-go-re-wt-int
W5_LIVE_WINDOW=1 python3 tools/probe/orig_prober.py probe --live
```

（prober 機制：`--live` 仍拒絕撥號，除非 case.hold=false 且 `W5_LIVE_WINDOW=1`——orig_prober.py:434。）

## 3. 判準（照抄 lane ⑪ report §3 四項，原文）

1. 補丁版本 live 登錄入世界：入口窗（up 08 enableEntities 前後）應出現 bb 族（背包每格 1 幀 0xBB，空背包 0 幀）；對照補丁前 6/6 session 同窗全 0。
2. 判決門檻（lane ⑧ 證偽條款）：≥1 個 session 收齊 props 族且 client 持續 ack >60s（對照凍結窗 5m13s 斷線基準）→ 因果成立；全部仍凍結 → props 族缺失非根因，回滾本補丁並記 CORRECTION。
3. tradeGrant（交易給物）路徑回歸：0xBB 應取代舊 0x12 placeholder（server log `sendResInsert: eid=… item=…`）。
4. m1_check.py／cross_check.py Golden 對照（需 live capture 後跑）。

回滾：步驟 1 的 `bak-pre-intdec30/` 三個 bin 複回 `bin/`，同步驟 2/4 重啟。
