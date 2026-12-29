# W5/T5 合成探測器 — 離線步報告（2026-12-29）

- CF gate: `CF gate: plan-task-decomposition count=0 opposing=false`
- 壓縮：原 ETA 1d → 實際 0.5d｜依據：pk-039ddc24（離線步/實埠步切開）；Step 2-4 打埠＝HOLD（W2 capture 佔用集群）
- 工作區：`~/rea-work/tx2-go-re-wt-w5`（branch `proto/w5-prober`，base=W4 tip `f955eab`）
- 隔離：235 主 checkout 未動；wt-w2/w7/w8/w10fix 未動；capture/golden、protocol.json 唯讀；
  parity 只讀 183 map-pm-pg（ssh tunnel，SELECT only）；**零集群埠接觸、零進程重啟**

## 結論一行

`schemas=19 ksc_ok=19/19 roundtrip_ok=9 failed=0 not_run=10（硬閘 PASS）｜fuzz 19 decoders 60s PASS crashes=0｜probe 14 cases 全 hold=true，--live 雙重閘拒絕打埠｜Step 1.5 工具前題不符如實登記 G18`

## Step 0 — Kaitai 工具鏈驗證（fallback 決定記錄）

```
命令：java -cp $(cat ~/tools-kaitai/classpath.txt) io.kaitai.struct.JavaMain --version
退出碼：0；輸出：kaitai-struct-compiler 0.10
```

- Docker Hub 無 kaitai 鏡像（`kaitai/kaitai_struct_cli`、`kaitai/struct-compiler` 均 pull access denied）；
  GitHub release zip 404；235 無 ksc.jar。
- **決定（非靜默）**：Maven Central 組裝 ksc 0.10（compiler+scala+scopt+fastparse+fastparse-utils+sourcecode+snakeyaml）→
  `~/tools-kaitai/`，entry `io.kaitai.struct.JavaMain`（jar manifest Main-Class）。手寫 fallback **不觸發**。
- 詳錄：`reports/w5-20261229/step0_ksc.log`。orig_prober 硬依賴該 classpath（env `KSC_CLASSPATH` 可覆寫；
  缺檔＝hard error）。

## Step 1 — schemas ≥10 + roundtrip 硬閘

```
命令：cd ~/rea-work/tx2-go-re-wt-w5 && python3 tools/probe/orig_prober.py schema-gen && python3 tools/probe/orig_prober.py schema-check
退出碼：0；原始輸出：reports/w5-20261229/step1_schema_check.log
```

`schemas=19 roundtrip_ok=9 failed=0 not_run=10` — **GATE PASS**（failed>0 即 exit 1，本輪曾兩次如實 gate-block
後修正：classpath 傳遞 bug、9c01 op 欄重複）。

- 19 份 `.ksy` 骨架（`tools/probe/schemas/`）：世界入口鏈 b801/0006/0007/0008/0009/000a(createEntity)/
  000c(enterAoI)/000d(enterAoIThruViewport)＋weakest-first 0004/0035/0036/0037/0038/0039/003a/003b/0040/00ff。
  全部 `status=inferred`（Task 6 細化）；每份 doc 帶 candidate id＋layout 源引用。
- roundtrip：decode→re-encode→位元組比對，對 protocol.json sample_hex（9 條：0005/0006/0007/0008/
  00ff、9c01|0a|48、9c01|0c|21、golden d16-c3、cheatsheet §5.2 `000d` 10B 實測形）＝**9/9 逐字相等**。
- not_run=10：protocol.json 無對應 sample（0004/0009/0035/0036/0037/0038/0039/003a/003b/0040）——
  如實 NOT_RUN，冇數據冇作數。Task 6 補 layout 時可從 probe 窗口取樣後補驗。

## Step 1.5 — 三方差分（離線）→ 前題不符，G18 登記

```
命令：MAP_PM_PSQL="ssh vincent@192.168.100.183 docker exec -i map-pm-pg psql -U postgres -d map_platform_dev -At" python3 tools/parity_diff.py --out-dir reports/w5-20261229/step15_parity
退出碼：0；輸出：reports/w5-20261229/step15_parity/{parity-report.md,parity.json,run.log}
```

- 倉內 `tools/parity_diff.py` 實為 **symbol-graph parity**（zword↔Go↔ORIG，postgres 源），無
  `--sources` flag、不吃記錄幀 → 期望的 `pairs=N diverged=D` **無法由既有工具產出**（前題不符，唔靜默）。
- 已如實跑：`parity_metric=0.8828（2538/2875）`、HOT gaps=55、MISSING=310 — 與 Task H 基準一致，非退步。
- 幀級 orig/go/miniclient 三方差分＝**NOT_RUN**；已記 `docs/PROBLEMS.md` **G18**（OPEN，等定奪：起幀 diff 工具 or 接受 symbol parity 代理）。
- 埠衝突：全離線（postgres SELECT），無集群埠接觸 ✓

## Step 2 — 探測器骨架（代碼就緒，零打埠）

```
命令：python3 tools/probe/orig_prober.py probe（dry）
退出碼：0；原始輸出：reports/w5-20261229/step2_probe_dry.log
```

- `tools/probe/orig_prober.py`（stdlib only）：`schema-gen|cases-gen|schema-check|probe|list|fuzzgen-gen`。
- encode：request 模板從 golden/觀察 hex 推導（例 b801 token 模板 = `[b801][key][IE c0][token b81f01…][seq]`），
  mutation 按 case 欄位打補；每 case 獨立 `run_id`（`<case_id>-<epoch>-a<attempt>`）；記錄四鍵
  （player/session_epoch/action_id/attempt_id）＋`probe_<family>` 通道標記；live 結果落
  `reports/w5-20261229/probe_results/<run_id>.json`。
- **雙重 live 閘**：`--live` flag ＋ case `hold=false` ＋ env `W5_LIVE_WINDOW=1`，缺一即拒撥（exit 路徑實測：
  hold 時全數 `HOLD: live probing disabled — W2 capture owns the cluster`）。本輪零 socket 撥號。
- `tools/probe/probe_cases/*.json`：14 cases（weakest-first seq 1-10：63 property、70 replyEnv、58/59/60、
  5 setGameTime、54 controlEntity、55/56/57＋入口鏈 e01-e04）全 `hold=true`，port 標 32200(login)/32201(baseapp)
  源 `docs/ports.xml.utf8`。

## Step 4.5 — fuzz targets

```
命令：python3 tools/probe/orig_prober.py fuzzgen-gen && cd tools/probe && GOWORK=off go test ./fuzz/ -fuzz=FuzzDecode -fuzztime=60s
退出碼：0；原始輸出：reports/w5-20261229/step45_fuzz.log
```

`fuzz_targets=1 entry（FuzzDecode）decoders=19 crashes=0` — 60s PASS（兩輪：417k execs、13k execs，機器負載浮動；種子 51）。

- `tools/probe/fuzzgen/`：ksc 0.10 生成的 19 個 Go decoder（`fuzzgen-gen` 可全量重生成；ksc 輸出無 package 行，
  生成步會自動補 `package fuzzgen`）。
- `tools/probe/fuzz/{fuzz_test.go,seeds_gen.go}`：panic=FAIL（parse error 不算 crash）；種子＝
  protocol.json samples＋capture/golden hex＋`~/rea-work/tx2-go-re/capture/golden-session-1222/analysis/frames.json`
  每 3000 幀取 1（唯讀，切片 full/8B/4B）。
- 模組：`tools/probe/go.mod`（nested module `w5probe`，不動 src/go.mod；dep `kaitai_struct_go_runtime v0.10.0`）。
  **命令注意**：tools/ 喺 src module 同根 go.work 之外，`go test ./tools/probe/...` 由 repo 根跑會
  `directory prefix` 錯——實際命令須 `cd tools/probe && GOWORK=off go test ./fuzz/ -fuzz=FuzzDecode`。

## Step 3/4（探測循環＋記錄落地）＝HOLD「就緒待窗口」

- 探測序（W4 Step3 weakest-first）：**63,70,58,59,60,5,54,55,56,57**；入口鏈 b801 token→（選角後）
  0008/000a/000c 合成驗證。
- 窗口開啟後的操作：Manager 設 case `hold=false` ＋ runner env `W5_LIVE_WINDOW=1` →
  `python3 tools/probe/orig_prober.py probe --live`；結果 JSON 落 `reports/w5-20261229/probe_results/`。
- 本輪 NOT_RUN（誠實欄）：live 撥號、live 回應記錄、幀級三方差分、10 份無 sample schema 嘅 roundtrip。

## 證據 contract（OBS 3.2.2 四欄）

| 欄 | 本輪狀態 |
|---|---|
| client | tw2.exe 布局證據＝`re/CLIENT-WIRE-CHEATSHEET.md`（dump 提煉，逐條 verified/unverified 沿用原級）；17 條 family layout 源自 §1/§3/§4/§5 ✓ |
| go | protocol.json sample_hex（meta 明示 pinned to `src/internal/server`，drift=red test）→ roundtrip 9/9 逐字相等 ✓ |
| orig | b801 golden `capture/golden/d16-c3-select-v.json`（ORIG live 2026-12-18 實錄）roundtrip ✓；ORIG struct 佈局經 cheatsheet（tw2106serverc dump 系）✓；無直接 ORIG binary 觸碰 |
| reproduced | ksc 0.10 編譯 19/19＋roundtrip 9/9＋fuzz 60s 0 crash＋parity baseline 0.8828，全部機器可重現（命令見各步）✓；live 探測 NOT_RUN（HOLD） |

## 回歸

- repo 測試未動（本輪只加新檔，無 src/ 改動）→ 無需全量回歸；`go build ./...`（tools/probe module）rc=0。

## CF record candidates（留 Manager 提交，W5 subagent 不寫 MCP）

```json
[
  {"record_type": "FINDING", "idempotency_key": "w5-ksc010-maven-assembly-20261229",
   "title": "Kaitai 工具鏈：Docker Hub 無鏡像、GitHub 404；以 Maven Central 組裝 ksc 0.10（JavaMain）可用",
   "body": "classpath ~/tools-kaitai/classpath.txt；docker run 兩個鏡像名均 pull denied；ksc.jar 無；版本輸出 kaitai-struct-compiler 0.10",
   "source": "reports/w5-20261229/step0_ksc.log", "status": "unverified"},
  {"record_type": "FINDING", "idempotency_key": "w5-19-ksy-roundtrip-9-0fail-20261229",
   "title": "W5 19 份 .ksy 骨架（世界入口鏈+weakest-first）：ksc 19/19 ok、roundtrip 9 ok / 0 fail / 10 無 sample NOT_RUN，硬閘 PASS",
   "body": "schema-check 機器閘 failed>0 即 exit1；9 條含 protocol.json sample_hex、golden d16、cheatsheet §5.2 000d 10B 實測形",
   "source": "reports/w5-20261229/step1_schema_check.log", "status": "unverified"},
  {"record_type": "FINDING", "idempotency_key": "w5-step15-paritydiff-premise-mismatch-20261229",
   "title": "Step 1.5 前題不符：parity_diff.py 係 symbol-graph parity（0.8828 基準跑通），幀級 orig/go/miniclient diff 倉內無工具 → G18 OPEN",
   "body": "無 --sources flag、唔吃幀；已如實跑 baseline metric=0.8828/2538 matched/HOT 55；幀級三方差分 NOT_RUN 等定奪",
   "source": "reports/w5-20261229/step15_parity/parity.json; docs/PROBLEMS.md G18", "status": "unverified"},
  {"record_type": "FINDING", "idempotency_key": "w5-prober-ready-hold-19fuzz-20261229",
   "title": "W5 探測器就緒待窗口：14 cases 全 hold=true、--live 三重閘（flag+hold=false+W5_LIVE_WINDOW）、fuzz 19 decoders 60s 0 crash",
   "body": "探測序 63,70,58,59,60,5,54,55,56,57＋入口鏈；零集群埠接觸；results 落 reports/w5-*/probe_results/",
   "source": "reports/w5-20261229/step2_probe_dry.log; step45_fuzz.log", "status": "unverified"}
]
```
