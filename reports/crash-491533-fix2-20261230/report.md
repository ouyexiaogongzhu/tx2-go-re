# crash-491533-fix2（Lane 91）：信封族單一 choke point＋leaveAoI 22B 通道形＋gate 三條 enforce

- **branch**：`fix/envelope-family-491533`（worktree `~/rea-work/tx2-go-re-wt-crash2`，base `53008242`——round-1 修復線之上）
- **族**：crash fix round 2（ponytail 最小 diff：4 改檔＋2 改測試檔＋2 新測試檔）
- **提案**：Lane 87 已驗證報告 `~/rea-work/tx2/reports/crash-491533-round2-20261230/report.md`（本修復照 §4/§5 落碼）
- **根因**（87 報告 §0 實錘）：keyed session 內照發 raw 幀（未經 9c01 通道封裝）——
  golden-1222 真機下行 40,967 幀 **100% 9c01、0 條 raw**。實錄四族：
  raw 8B leaveAoI `000f0004eb270000`（session2 11:04:18.758 burst 即場死）；
  raw b8 `0x00bd` 18B／`0x00e5·0x00e6` 21B（session1 10:56:40.8 死，23s 延遲）；
  raw b8 `0x0006` 34/44/46B（session2）。客端 keyed parser 幀邊界 desync →
  varlen stub over-read → 誤中 0x19 handler → C0000005@0x491533（與 round 1 同落點）。
  機制缺口：rawSend 的 `chanWrapB801` 在 keystamp **前**跑，零槽 b8 不封裝；
  keystamp 蓋章成真 key 後直接落線 → keyed 客端收到帶 key 的 raw b8。
- **CF gate**：`crash-491533-round2` count=0 opposing=false（無前例，屬新問題；
  MCP `project-knowledge-search` q="491533 envelope raw 9c01" total=0）
- **台帳**：pk-90e244f5（round 1 根因）＋87 報告（信封族實錄）
- **反例（不動）**：W1 窗內 15B `9c01…bd0f0000 f7030000 01`（0x0fbd keepalive reply）與
  44B `9c01…0x0333` detailedPosition 逐 byte＝golden parity——唔係兇手（87 報告 §1）。

## 改動清單（file:line，worktree 內）

| 檔 | 位置 | 內容 |
|---|---|---|
| `src/internal/server/server_core.go` | :528-556（rawSend keystamp 後） | **P0**：keyed session（ChannelKey≠0）殘餘 b8 信封一律回呼 `chanWrapB801` 封裝成 9c01——單一 choke point 覆蓋 0xbd／0xe5／0xe6／0x0006 全族，唔使逐個 builder 改。**P1(a)(b)**：keyed 下行 raw b8（P0 封裝後僅餘 len<13／畸形）與 raw headerless 0x0f00（8B 屬 keyless phase2/proxy）在 enforce 模式必丟、observe 只記錄（形庫無 session 概念，keyed 條件只能在 rawSend 層判） |
| `src/internal/server/server_core.go` | :472-478（chanWrapB801 註釋） | 註釋對齊新行為：零槽 b8 先 keystamp、再由 P0 choke point 回呼封裝；keyless 行為不變（fix/keystamp 裁定保留） |
| `src/internal/server/server_core.go` | :629-640 | **P0b**：新 `sendLeaveAoIFrame(sess, eid)`——keyed 走 `BuildLeaveAoI(eid, 0x0f, 0)`（a5=0x0f 令 builder 出 b8 信封非零槽形）→ keystamp＋P0 封裝 → 22B `9c01<key>0f0004<eid4><seq><echo>01`＝golden 0x019c/0x000f [22] parity；keyless 保持 8B raw（golden 0x0f00 [8] flows=phase2,proxy）。aoiDisabled guard 由 BuildLeaveAoI 本體保留 |
| `src/internal/server/server_grid.go` | :164 | grid dispatch leaveAoI 改走 `sendLeaveAoIFrame`（session2 11:04:18 實錄 burst 路徑，ev=59 sent=59 gridN=3819） |
| `src/internal/server/server_space.go` | :101 | aoiLeave leaveAoI 改走 `sendLeaveAoIFrame` |
| `src/internal/protocol/wiregate.go` | :241-251（parseShapePrefix） | **P1 prefix-mask 偽陽性修正**：信封形（inner_op≠空）恆遮罩 prefix bytes 9..12——golden-1222 單一 session（玩家 eid=2）令生成器把 body 頭 eid u32 當恆定「02 00 00 00」，我方 eid≠2 同構幀全數 prefix-mismatch 偽陽性（87 報告 §2：0x00f1 34B／0x00e5·0x00e6）。非信封形（0x0f00 等）eid 位置不同、不動 |
| `src/internal/protocol/wiregate.go` | :343-350（ValidateFrameShape） | **P1(c) 長度級**：`0x00e5/0x00e6/0x0006` 三 inner op 恆以 golden 形為準、不得借 spec 傘形過關——`aoi_9c01_storm` 傘形 ORIG 長度集含 21B（inner 0x000c/0x0c51 樣本），會令 21B e5 偽 PASS（RED 實測發現） |
| `src/internal/protocol/wiregate.go` | :448-466 | `enforceAlwaysKeys` 加三條：`0x019c|0x00e5`、`0x019c|0x00e6`（恆 26B）、`0x019c|0x0006`（恆 15B）——observe 也升 enforce（off 維持 off）；`envelopeLenClassOps` 配套 |
| `src/internal/server/envelope_family_491533_test.go` | 新檔 | RED-1（keyed 零槽 b8 → 9c01 26B parity）、RED-2（keyed leaveAoI 22B／keyless 8B）、RED-3（enforce keyed raw 8B 0x0f00 必丟／observe 放行／keyless 放行／畸形短 b8 必丟） |
| `src/internal/protocol/wiregate_envelope_491533_test.go` | 新檔 | RED-3(c)（e5/e6/0006 長度級 observe 也升 enforce＋GateOutbound 拒發）、RED-3(d)（34B f1 eid=4 應 PASS／38B k=5 仍 flag 且 observe 維持 observe）、W1 15B 0x0fbd＋44B 0x0333 golden parity 回歸 |
| `src/internal/server/levelup_frame_order_20261230_test.go` | :59-66、:104-108 | 既有測試釘住舊「stamped raw b8」合約（正是本次剷除的兇手族）→ 改以 `findChanWrappedFrame` 比對 9c01 形；frame 存在性＋ORIG 順序斷言不變 |
| `src/internal/server/quest_levelup_done_20261229_test.go` | :66-73、imports | 同上：BuildLevelUp 斷言由 stamped b8 改 `chanWrapMatchCount`；清走失效 imports |

## 「keyed session」判定條件（誤傷防護）

- keyed ＝ `sess.ChannelKey != 0`（b801 交換後才有 key；server_login.go :207/:255/:453/:791 設定）。
- 登入前／proxy／phase2 keyless 下行維持既有 raw 行為：8B leaveAoI（0x0f00 [8]）、
  key0 clientInterface、ghost 黑名單——全數不動（RED-2/RED-3 有 keyless 對照組斷言）。
- 87 報告「矛盾」條款檢查：實碼中無「登入前合法 raw b8 下行」被波及——chanWrapB801／
  keystamp／ghost 路徑全部保留原樣，P0/P1 只在 keyed 分支生效。無需 CORRECTION。

## RED→GREEN（原件）

RED（base `53008242`＋RED stub `sendLeaveAoIFrame` 透傳；修復碼未落）：

```
=== RUN   TestEnvelopeFamily491533KeyedRawB8Wrapped
    envelope_family_491533_test.go:38: RED-1: keyed zero-slot b8 必須行 chanWrapB801 出 9c01
        got:  b80161d663ede50008030000006500000000000000
        want: 9c0161d663ede500080300000065000000070000000000000001
--- FAIL: TestEnvelopeFamily491533KeyedRawB8Wrapped
=== RUN   TestEnvelopeFamily491533LeaveAoIChannelForm
    envelope_family_491533_test.go:59: RED-2: keyed leaveAoI 應出 22B 0x019c/0x000f 通道形
        got:  000f0004eb270000
--- FAIL: TestEnvelopeFamily491533LeaveAoIChannelForm
=== RUN   TestEnvelopeFamily491533GateEnforceKeyedRaw
    envelope_family_491533_test.go:84: RED-3: enforce keyed raw 8B 0x0f00 應丟棄（AvatarUpdates 未動）
--- FAIL: TestEnvelopeFamily491533GateEnforceKeyedRaw
--- FAIL: TestEnvelopeFamily491533LengthClassEnforce  e5-21B: 應 flag 違規（長度級外）   ← spec 傘形偽 PASS
--- FAIL: TestEnvelopeFamily491533PrefixEidMask        34B f1 eid=4 應 PASS，got prefix-mismatch
```

RED-1 `got` 逐 byte 重現 session1 實錄兇手形（keystamp 後 raw b8 21B）。

GREEN（修復後）：上列 6 條全 PASS＋W1 parity 回歸 PASS。

## 回歸

- `go build ./...` OK
- `go test ./internal/server/ -count=1`：ok（64-68s，含改約合約後的 3 條 levelup 測試）
- `go test ./internal/protocol/ -count=1`：ok（6.8s）
- `go vet ./internal/server/ ./internal/protocol/`：exit 0
- gofmt：新檔/新改行 0；`server_grid.go`／`wiregate.go` 的 gofmt -d 差異全屬 base 既有債
  （import 排序／struct 對齊，與本次改動行無疊），按 ponytail 不做無關重排

## P2（15B 0x0fbd per-uplink reply）＝ NOT_RUN

- 依據：該幀逐 byte＝golden parity（0x019c/0x0fbd [15]），且 golden flows 僅
  phase1/proxy 兩條；session1 ~80s 累積死與 raw-b8 風暴未能分離歸因（87 報告 §6）。
  內容形正確、只有發送節奏與 golden 不同——無實錘證據支持「砍」，證據唔夠照規則唔做。
- P0 落地後 raw b8 已清零，session1 第二嫌疑（0x0fbd 節奏）留待真機觀察：
  若 P0 後仍見 ~80s 累積死，再開獨立 lane 處理。

## NOT_RUN／限制

- 未真機驗證（offline 測試＋golden parity 斷言）；唔部署唔重啟，等 Vincent 決定。
- ghost replay／varlen stub over-read 端到端因果鏈沿用 87 報告實錄，本 lane 無新增模擬。
- `smoke_r7a.go:154` 仍有 BuildLeaveAoI 直呼（獨立 smoke 探針，非 crash 路徑），唔動。

## 收尾

- 時間解剖：偵察（87 報告＋呼叫點 grep＋既有測試盤點）約 1/3；落碼 1/3；RED→GREEN＋
  回歸（spec 傘形偽 PASS、levelup 舊合約、gofmt base 債三次往返）1/3。
- 壓縮：60 分 → 40 分｜依據：87 報告已含全部 RED hex＋golden 樣本＋呼叫點候選（實耗因
  spec 傘形偽 PASS 與既有測試合約更新略超，約 45 分）。
- 用咗嘅知識條目：pk-90e244f5（round 1 根因）、87 報告（信封族實錄＋objdump 表）、
  pk-df05c962（前科同機制，經 round-1 commit 訊息）。
