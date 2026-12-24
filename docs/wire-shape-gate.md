# wire-shape gate（發幀前驗形閘，P3）

每幀發出前比對兩個知識源；未知形回報違規明細（op、hex 前綴、最接近 golden 形）。
動機：pk-a49ecaf6——Go 發明幀形＝三次崩潰根因之一；閘把「發明形」從崩潰現場提前到發幀瞬間。
約束：不破壞既有全綠路徑（pk-72efe989：world-entry 主幹 730/730）——故先觀察模式上線。

## 組成

| 檔 | 角色 |
|---|---|
| `tools/wire_shapes/gen_golden_shapes.py` | 形庫生成腳本：`capture/golden-session-1222/analysis/frames.json`（72,054 幀 ORIG golden session）→ 形庫 |
| `data/wire/golden_shapes.json` | 形庫：15,201 條 (outer op, 內部 op, 長度級, 恆定前綴)（count≥2 的組；count=1 一次性幀不入庫） |
| `src/internal/protocol/wiregate.go` | `WireGate`：`ValidateFrameShape` / `CheckOutbound` / `GateOutbound` |
| `src/internal/protocol/wiregate_test.go` | TDD 測試（已知形 PASS／發明形 FAIL／三模式） |
| `src/internal/server/rawsend_wiregate_smoke_test.go` | rawSend 接線煙霧測試（enforce 丟幀／observe 放行） |
| `src/internal/server/server_core.go` | `rawSend`（唯一發幀 choke point，242 個呼叫端）接閘 |

## 形語義（與生成腳本逐位對齊）

- **outer op**＝u16le@0；**內部 op**＝u16le@6（僅信封幀 0x019c/9c01 down、0x01b8/b8 up，且 len≥8）
- **長度級**＝組內全長度集合（`lengths`＋`length_class` min/max）
- **正規化形**＝恆定前綴（組內全樣本同值的位元組；組樣本 <5 全遮罩；session 位元組 @2..6 一律遮罩；上限 16B；變動位元組記 `??`）
- proxy(32201) 鏡像流與 phase 流逐位相同，併入同形（`flows` 記來源流）

## 用法

```bash
export TX2_WIRE_GATE=observe   # 預設（未設/未知值同）：驗形、只記 log、不擋
export TX2_WIRE_GATE=enforce   # 違規幀拒發：rawSend 丟棄並記 INFO（含明細）
export TX2_WIRE_GATE=off       # 完全跳過
export TX2_WIRE_GATE_DATA=/path/to/golden_shapes.json  # 覆寫形庫路徑（可選）
```

Go API（`tx2/internal/protocol`）：

```go
g := protocol.DefaultGate()                     // 程序內單例；形庫載入失敗 → Enabled()==false（恆放行）
viols, mode := protocol.CheckOutbound(frame)    // off → (nil,"off")
g.ValidateFrameShape(frame) []protocol.Violation // 純驗形，不受 env 影響
err := g.GateOutbound(frame)                    // enforce+違規 → error（呼叫端丟幀）
protocol.FormatViolations(viols)                // 單行明細（log 用）
```

路徑探測（`DefaultGate`）：`TX2_WIRE_GATE_DATA` → `cwd/data/wire/golden_shapes.json`
→ `../../../data/wire/…`（自 `src/internal/*`）→ `../data/wire/…`（bin/ 與 data/ 同層）。
全落空 → 停用閘（恆放行）＋ stderr 一行警示；閘自身故障不可阻斷發幀。

## 驗證證據（2026-12-24，分支 feat/wire-shape-gate）

1. **TDD RED**（實作前）：`go test ./internal/protocol/ -run 'TestWireGate|TestValidateFrameShape'`
   → `undefined: WireGate / LoadWireGate / FormatViolations / GateObserve`（build failed）。
2. **GREEN**：6/6 PASS——形庫載入（0x019c/0x000a 主幹在庫）、spec 樣本 9801 PASS、
   golden createEntity 51B/15B PASS、9801 8B 短幀 FAIL（明細引 `aoi_9801_chanpush`）、
   **0x0000 40B 發明形 FAIL**（op=0x0000、hex 前綴 00002143…、最接近 golden 形＋距離）、
   三模式（off 不驗／observe 記錄不擋／enforce 拒發但已知形放行）。
3. **接線煙霧**：`TestRawSendWireGateSmoke`——enforce 經 rawSend 丟棄發明形
   （AvatarUpdates 不動）、observe 放行、DefaultGate 啟用。
   （此測試為 regression 而生：DefaultGate 曾因少一層 `filepath.Dir` 讀
   `data/data/wire` 而靜默停用。）
4. **無新紅**：`go test ./...` 基線唯一紅 `TestCheckBoatsLoopBodyGolden`（既有）；
   接閘後全庫仍僅此一紅，14 套件 ok。
5. **observe 零誤報**：全套件實際經 rawSend 的幀無一違規（world-entry 主幹不受影響）。

## 已知限制

- 內部 op 以 u16le@6 抽取是「位元形」記法（不解讀語義），同一 u8 內部 op 家族會依其
  後一位元組再細分——偵測更敏感，enforce 前應以觀察模式收集誤報樣本。
- 形庫 6.3MB（15,201 條，含每形 2 個樣本 hex）；載入一次約 0.5s（sync.Once 延遲）。
- golden session 單一帳號單一 session；session 位元組已遮罩，但其他「隨帳號變」的欄位
  若落在前 16B 恆定窗內且組內恰為同值，會被過度恆定——同樣靠觀察模式先行暴露。
- 再生形庫：`cd ~/rea-work/tx2-go-re && python3 tools/wire_shapes/gen_golden_shapes.py`
  （源 frames.json 路徑寫死在腳本頭）。
