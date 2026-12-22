# Golden Parity Audit — 2026-12-22（全量輪：進場時序／死 client 洩漏／0x0A 變長）

CF gate: `golden-parity-audit` count=0 opposing=false（無前例，屬新問題）
支持：pk-8fff255c（charlist 140B 逐位元一致，剩餘偏差集中信封/時序）；
矛盾：pk-91a23862（D14 guard 被 0xC0 keepalive 架空，D16 已部分修正）；
證偽：無。TW2-RE-SWEEP findings=96/96 via=contextforge。

基準：`capture/golden-session-1222/analysis/frames.json`（72,054 幀，C3@t=361.34，
wall 錨 t=341.700 ≡ 08:58:38.143）vs Go 實錄 `log/gate.log` :60120 session
（C3@18:46:30.392，1,277 幀解析）。branch `fix/loopback-session-merge` @ ace28f5。

---

## 一、邏輯（每偏差根因/修法）

### 偏差 1｜進場放行節奏：Go +1.196s vs golden +0.414s（誘發 client 重複 C3）

**根因（兩層疊加，均為碼級實證）**
1. `server_login.go` paced goroutine `for _, st := range steps` **無排序**：
   steps 構建順序把 +1170ms 的 log 步（emitFn(1170)）排在最前，順序釋放
   goroutine 先睡滿 1.17s，才輪到 208/222ms 的 0006/0008/0007/flag6。
2. D11 錨點（probe_d11.py create-ack 合成紀元：2740/2890/6050/6550/1060/
   11050/17050/19000/31540）與 golden 真 client（C3-relative：0.192/0.400/
   0.414/3.136/3.21/6.122/13.204）系統性差 ~+2.4s 且 bundle 形狀不同——
   golden cold-select 把 0006→0008×2→0007→flag6 在 208→222ms 內捆髮。

**修法**（`server_login.go` autoEnterAfterCreate）
- `sort.SliceStable(steps, ...)` 按 `.at` 排序後再釋放；
- create 路徑 0005 維持 +1170ms（B9 RESET），bundle 步改掛
  `resetAt+208` / `resetAt+222`（cold 路徑 resetAt=0）——兩條路徑都保住
  ORIG 0005→0006 次序，且放行 ≈ resetAt+222ms；
- 全部維護步按 golden C3-relative 重錨：
  self 0x33 @415 / 0xED @565（原 2740/2890）、storm 645..2156
  （原 3120+1480i，改 645+1511i）、movers 700..1700（原 3300+3200i）、
  9801 @3136/8134/13135（原 1060/6050/11050/17050）、e5/e6 對 @3210 與
  @6370（原 6550 單對）、d9/da/c9 @6120（原 19000）、e7 @13200（原 31540）、
  ticker：e5/e6 5s 從 +8.21s 錨（首發 +13.21s，golden 13.20 ✓）、
  9801 5s 從 +18.14s（golden 長跑 5s 節奏，原 10s 從 +27.05s 廢除）。
- **發射序＝時間序**：維護塊 emit 順序重排為 3136→3210(e5,e6)→6120(d9,da,c9)
  →6370(e5,e6)→8134→13135→13200(e7)，令單一 B801ChanCtr（ORIG 0x876780
  連續計數）排序後在 wire 上維持單調。

**偏差 2｜死 client 維護幀洩漏（26B@5s / 10B@10s / 25B@2.5s，死後 ~13 分鐘）**

**根因**：gate.log :60120 session client 於 ~18:46:44 死後，e5/e6 ticker、
9801 ticker、vitalsRegenTick→pushLoad(0xA4) 照發至 18:59:17；唯一清理路徑
`sweepSessions` idle=TW2_SESSION_IDLE_SEC 預設 900s。golden 真 client 上行
最大靜默僅 **4.14s**（frames.json phase1/phase2）。

**修法**：`server_core.go` 新增 `sessDead(sess)`（TW2_DEAD_CLIENT_SEC，預設
30s ≈ golden 極值 7x；≤0 停用）；四處掛 guard——paced 釋放循環（中止排程）、
e5/e6 ticker、9801 ticker（goroutine 直接 return，永久停發）、
vitalsRegenTick（跳過 pushLoad/回生）。

### 偏差 3｜0x0A createEntity：Go 142 幀劃一 61B vs golden 223 幀 48–80B 變長，且遲到 ~2.5s

**根因（長度）**：`applySpaceStatics`（server_statics.go）nameHex enrich 只
命中 116/223（spawned=158），未命中 StormRuns 的 row 落入 fallback
`stormBlob(o,6)/stormBlob(o,8)`——舊實作以 `byte(0xd3+i)` **補零填充到固定
寬度**（違反「絕不發明 nonzero bytes」，pk-b04ea584 教訓），令 runs 區
`[len][blob]` 恆為 6/8B → 幀長塌成劃一 61B。
**修法**：stormBlob 改為只回傳真實位元組（name/AppearanceHex，超寬才截到
ORIG fallback 上限 4/6/8B，**絕不補造**）；ChanAvRunC 的 N1/N2 改傳
`len(look)/len(phys)`。兩處（進場 storm builder + 單體 pushAvatarUpdate）
同步修正。length 分佈隨實名長度自然展開回 golden 區間。
**時序根因/修法**：attr atMs 3120+1480i → 645+1511i（見偏差 1 重錨）。

**不修聲明（表 B）**
- storm 幀數 142 vs golden 223 缺口：屬 statics spawn 進 world set 的時機/
  AOI 過濾差異（enriched=116/spawned=158 vs doc=223），需逐實體對賬，本輪
  不動（風險：動 spawn 集會碰 AOI 九宮格正確性）→ 留待下輪。
- e5/e6 早期 31B×5 輪（+0.5..2.7s，golden 無）：發送源在 charlist/name-echo
  stage 既有路徑（早於 paced goroutine 首步），本輪未定位到行級，不動。
- 0007 625B vs Go 618B（2B attr-width）、ToD initialTimeOfDay 值：T10 已列
  降級項，非本輪範圍。

---

## 二、數據（幀證據 file:line + 時戳）

### golden（frames.json，C3@t=361.34）
- +0.192 `000500` 3B RESET；+0.385 cf00 15B
- +0.400 `0006` 10B（eid,type=4）＋`0008` 97B（"universes/eg/jn"）＋`0008` 26B（ToD）
- +0.414 `0007` **625B** CCP＋`0080` flag=6 10B ｜ +0.415 `0x33` 44B self
- +0.565 `0xED` 30B
- storm 223 幀（0x0c 21B＋0x0a 48–80B）@+0.645→+2.156；runs 變長
  `0106/0108/010c/010e`；type=97 尾恆 `[02][00]`
- 9801 15B @+3.136/+8.134/+13.135（5.0s 節奏，長跑 524.5/529.5/534.5 同）
- e5/e6 26B @+3.211/+3.368/+6.371/+8.212/…/+33.213
- d9/da/c9（24/24/32B）@+6.122；e7 24B @+13.204
- 上行靜默極值：phase1 4.14s／phase2 0.56s

### Go 修前（gate.log :60120，C3@18:46:30.392）
- flag6@+1.196（+0.78s）；CCP 618B
- storm 142 幀**全 61B**@+3.129→+4.597（runs 樣本 `0200 06 cebeb3d9dec8
  0108 cebeb3d9dec8 c8d9 02 00 …`——d3 補形可辨）
- a4 25B @+9.954/+13.554（golden 零）；d9/da/c9@+19.009；e7@+31.54
- 10B keepalive 每 10s from +27.05
- 死 client 續發至 18:59:17.447（~13min）

### 修復錨點落點（server_login.go，本輪 commit）
| 幀 | golden (C3-rel) | 修前 Go | 修後 |
|---|---|---|---|
| 0005（create） | +0.192 | +1.170 | +1.170（B9 保留） |
| 0006/0008×2 | +0.400 | +1.190 | resetAt+208 |
| 0007/flag6 | +0.414 | +1.196 | resetAt+222 |
| self 0x33 / 0xED | +0.415/+0.565 | +2.740/+2.890 | +415/+565 |
| storm | +0.645→+2.156 | +3.129→+4.597 | +645→+2156 |
| movers | +0.645→+1.70 | +3.300→+6.500 | +700→+1700 |
| 9801 ×3 | +3.136/+8.134/+13.135 | +1.060/+6.050/+11.05/+17.05 | +3136/+8134/+13135（後續 5s ticker from +18.14） |
| e5/e6 對 | +3.21/+6.37/… | +6.550 單對 | +3210/+6370（ticker 5s from +8.21） |
| d9/da/c9 | +6.122 | +19.009 | +6120 |
| e7 | +13.204 | +31.540 | +13200 |
| 0x0A 長度 | 48–80B 變長 | 61B 劃一 | 真實名長變長 |

### 已知殘留（未修，見表 B）
1. storm 幀數缺口 142 vs 223（spawn/AOI 涵蓋，下輪逐實體對賬）
2. e5/e6 早期 31B×5 輪（charlist stage 路徑，未定位行級）
3. 0007 618B vs 625B；ToD 值差（T10 降級項）
4. parity metric 0.8723 baseline（Task-B 圖譜口徑）未重跑

### 測試
- `go build ./...` OK（235，修後）；`go vet`/`go test` 結果見回報 JSON
  （既有 FAIL：TestC3DedupeFlagOffFiveSelects、TestD20A1AvatarKeyIsNotSelect
  ＝ D16 前既有，非本輪造成）。
- 不部署：僅產出 build 產物＋md5；不 pkill、不重啟 gate（PID 2432103）。

CF: 見回報（project_knowledge_create，idempotency_key 綴 -audit-20261222）
