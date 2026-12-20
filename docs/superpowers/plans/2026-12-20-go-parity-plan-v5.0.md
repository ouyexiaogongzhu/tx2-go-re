# Go Parity v5.0 — 多 Agent 並行修正計劃

> **For agentic workers:** REQUIRED SUB-SKILL: superpowers:subagent-driven-development。
> Steps use checkbox (`- [ ]`) syntax. 每個 Track 交一個 agent 執行，檔案所有權互斥（見 §2）。

**Goal:** tw2.exe (c81f260b) 登入→建角→選角→進世界→睇實體→移動 全通（M0-M2），真機截圖終審。

**Architecture:** 雙軸並行——(H) 183 自動化 harness 閉環取代人肉剝洋蔥；(S) 235 server 熱路徑字節級鎖定。兩軸檔案/機器互斥，Wave 合併。

**Tech Stack:** Go 1.18 parity server（tx2-go-re）／ORIG Go binary（zword 語料，parity 0.9965）／Python 3.11 + OpenPlaytest（183 Win10 VM）／ContextForge MCP（知識 canonical）。

**Spec:** v3.0（里程碑定義）＋ v4.1/v4.2（harness 選型＋拍板）＋ `docs/PROBLEMS.md`（G 表現狀）。

## Global Constraints

- **規範唯一＝ORIG**（tw2106serverc v1.1 Go binary＋zword 反編譯語料 0.9965）：只做 Go 重寫 ORIG，**不再引任何 BigWorld 源碼**（14.4.1／1.9.1／文檔一律不用）；行為爭議只准引 ORIG 實捕幀／zword 語料 offset 證據。
- 只本地 commit，**push 等 Vincent 批准**（standing rule）。
- 回歸閘每次 merge 前必跑：`go test ./...` 全綠 + `probe_orig_replay` 幀數 1132-2621 帶內 + `parity_diff ≥ 0.872`（2507/2875 基準）。
- fixture bytes 只可來自 tx2 實捕；lead/unknown 唔准入 sample window（quarantine，機器強制）。
- 每個 Track 收尾寫 ContextForge record（`project-knowledge-create`，需 idempotency_key）。
- 同時最多 2 個 agent（v4.2 拍板）。

## 檔案所有權（衝突防線——每個檔案只准一個 Track 開）

| Track | 機器 | 擁有檔案 |
|---|---|---|
| H harness | 183 | `~/rea-work/harness/`（新建）、Win10 VM；**零 server 代碼** |
| S1 attr-stream | 235 | `data/wire/ccp_attr_*.json`、`src/internal/ccp*/**`、`wire_spec_test.go`（追加段） |
| S2 crash-loc | 235 | `docs/superpowers/reports/*49b86a*`、probe 腳本 `probe_49b86a*`、只讀全部 src |
| S3 login-IE | 235 | `src/internal/protocol/login.go`（IE parse 段）＋其 test |
| S4 zword-supplement | 235 | `extract/decompiled/supplement/**`（純分析產物，零 Go 代碼） |

S2/S4 對 src 全唯讀——發現要改碼的點，寫成 divergence ticket 交返 S1/S3，唔准自己改。

## 數據＋邏輯隔離與反編譯的地位（釐清，v4.2 決定沿用）

- **隔離唔係獨立 track，係嵌入每個 fix**（v4.2 拍板 Hybrid scope B）：邊修邊把該家族搬入 `data/wire/` spec 層——S1（attr stream）＋S3（login IE）本身就係隔離工作嘅下兩個遷移目標；AoI/GM/sig-inferred 硬編碼數據嘅搬遷，喺 Wave 3 收斂迭代逐家族跟 fix 入 spec，唔阻塞 playable。
- **唔做全量 Ghidra/zword 重分析**（已定案，不再重開）：ORIG 本身係 Go binary，zword 語料 parity 0.9965（2263/2271，334 missing 全 cold path）夠用；缺口係 1210 sig-inferred 函數嘅質素。所以只有 **S4 按需補編**——S1/S2 嘅 divergence 命中邊個函數先補邊個，唔行全量掃。

## Wave 結構

```
Wave 1（並行 2）：H harness組裝  ‖  S2 0x49B86A 定位（用現有 probe，不等 H）
Wave 2（並行 2）：S1 attr-stream 鎖定（吃 S4 產物）  ‖  S3 login IE parse
Wave 3（並行 2）：S4 熱路徑補編（分析）  ‖  M0 收斂迭代（吃 H+S1+S2 產物）
Wave 4：M1/M2 真機驗證迭代 → 證據包 → Vincent 終審
```

---

### Track H: Harness 組裝（在途 sa-0-da20453e 續作）

**Files:** Create `~/rea-work/harness/{runner.py,login_fsm.py,capture.py,crashwatch.py,scenarios/m0.yaml}`；Test: scenarios 跑通＝pass。

**Interfaces:**
- Produces: `runner.py --scenario m0 --out evidence/`（輸出：逐幀截圖序列 PNG＋GameState dump＋server log 片段＋divergence.md 模板）；`crashwatch.py`（client 窗口消失→自動重啟→記 crash addr/ring dump）。
- Consumes: spike 產物（PrintWindow 806x629、PostMessage、server.lst→235:32200）。

- [ ] 清殘留進程（qga/SYSTEM task），乾淨起 client
- [ ] `crashwatch.py`：client 進程消失偵測→截最後幀→啟動器重啟→寫 crash log（含 0x49B86A 簽名）
- [ ] `login_fsm.py`：像素狀態機（login→charlist→create→world 四態，各態截圖錨點用 spike-tmp 實幀標定）
- [ ] `runner.py`：scenario YAML（steps/postconds/evidence dir），跑通 `m0.yaml`（postcond＝進世界畫面 or crash 截圖，兩者都算「跑通」——失敗證據亦是產物）
- [ ] 連跑 3 次無人值守成功；commit＋寫 report `~/rea-work/harness/REPORT.md`＋CF record

**驗收：** 3/3 无人值守；crash 時自動產出可 RE 嘅證據包。

### Track S2: 0x49B86A 定位（Wave 1，唔等 harness）

**Files:** Create `docs/superpowers/reports/2026-12-20-49b86a-locus.md`、`probe_49b86a.py`；唯讀 src。

**Interfaces:**
- Produces: 崩潰觸發最小步驟（幀級：哪個 0x49xxxx 前置 ack/seq 缺失）＋嫌疑函數清單（交 S1/S3）＋crash 家族歸類（C 入口順序 vs 新家族）。
- Consumes: `probe_orig_replay`（現成，1132-2621 幀）、GM tele、家族 C 前例 pk-720851e1/0x4900C6 方法論。

- [ ] 用 replay probe 分段重放：每段後 GM tele 回 space-1，二分定位崩潰觸發幀段
- [ ] 觸發點幀 hex dump 歸檔（evidence/49b86a/）
- [ ] 對照家族 C：ack-seq 錯位 vs 新模式，寫結論報告＋CF record
- [ ] 若歸入現有家族 → 直接給修法；若新家族 → 開 zword 補編需求單交 S4

### Track S1: CCP 屬性串流鎖定（Wave 2，M0 關鍵路徑）

**Files:** Create `data/wire/ccp_attr_plain32.json`、`ccp_attr_orig155.json`、`ccp_attr_zword739.json`；Modify `wire_spec_test.go`（追加 attr 段）；唯讀 `src/internal/ccp*/**`。

**Interfaces:**
- Produces: 三 spec 中**恰好一個**標 `canonical: true`（其餘 `deprecated`）；`ValidateAttrStream([]byte) error` 測試鎖死字節級。
- Consumes: ORIG golden fixture（tx2-runtime 實捕）、physique9 spec（Phase 1 產物同格式）、S4 補編語料。

- [ ] 三格式各寫 golden fixture 進 quarantine 規則目錄
- [ ] frmcmp 對拍：ORIG binary 實發 vs Go server 實發，三格式逐字節 diff 表
- [ ] 定 canonical（ORIG 實捕 byte-exact 者勝；平手才引 zword 語料），改 spec 標記
- [ ] `ValidateAttrStream` failing test→實現→全綠；`go test -count=1` 106+ tests 真綠
- [ ] commit＋CF record（引 diff 表證據）

### Track S3: 登入 IE parse 收尾（Wave 2，獨立）

**Files:** Modify `src/internal/protocol/login.go`（IE parse TODO 段）＋Create `login_ie_test.go`。

- [ ] 從 ORIG replay log 取 login 尾段實幀做 fixture
- [ ] failing test：IE 欄位逐一 assert（名稱/類型/序）
- [ ] 實現 parse；`go test -count=1 ./src/internal/protocol/` 綠
- [ ] probe_orig_replay 幀數不跌出帶；commit＋CF record

### Track S4: 熱路徑 zword 補編（Wave 3，純分析）

**Files:** Create `extract/decompiled/supplement/<fn>.c`＋`SUPPLEMENT-INDEX.md`；零 Go 代碼。

- [ ] 收 S2 嫌疑清單＋S1 diff 未決項→去重成需求單
- [ ] 逐個 `zword decompile` 補體，標 provenance（binary offset）
- [ ] 索引表：fn→file→結論一行；CF record

### Wave 3/4: M0 收斂迭代 → 終審

- [ ] H runner+S1 canonical+S2 定位合流：改碼（唯一寫 src 的波，主線自己改）→ harness 全自動 divergence list → 夜間迭代
- [ ] M0 過 → M1 真機驗證（grid dispatch 已 probe 3/3，補截圖）→ M2 移動/互動
- [ ] 證據包：人物 mesh/貼圖/姿態截圖＋GameState＋實體數＋全幀 log → **Vincent 終審（唯一 human gate）**

## Review Focus

1. **spec 冒充 source**：spec 層只驗證唔生成；任何 builder 改為讀 spec 生成 wire bytes＝違反 v4.2 拍板（S1 test 鎖）。
2. **fixture 來源污染**：非 tx2 實捕 bytes 入 `data/wire/`＝quarantine test 必須擋（已有 TestWireSpecDirQuarantine，S1 追加段不得繞過）。
3. **跨 Track 悄悄改碼**：S2/S4 對 src 唯讀——review 時查兩 track 的 commit 有無 src 檔案，有即拒收。
4. **「probe 綠＝玩到」自欺**：M0-M2 收斂以真機截圖語義（mesh/貼圖/姿態）為準，像素統計/幀數不當驗收（0x849BB3 前例）。
5. **回歸閘繞過**：merge 前三件套（go test / probe 幀帶 / parity_diff）缺一即不合併；文檔-only commit 亦要跑（防誤改）。
