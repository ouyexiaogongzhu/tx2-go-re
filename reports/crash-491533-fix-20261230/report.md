# crash-491533-fix（Lane 86）：BuildLeaveAoI 補 BE16 bodyLen＋wire-gate 0x0f00 族 enforce

- **branch**：`proto/crash-491533-fix`（worktree `~/rea-work/tx2-go-re-wt-c91533`，base `91d3d3927e85`——今日已部署樹，第二批部署可直接 cherry-pick）
- **族**：crash fix（ponytail 最小 diff：5 改檔＋2 新測試檔，+60/-18）
- **根因**（Lane 84 報告 `~/rea-work/tx2/reports/crash-491533-analysis-20261230/report.md`）：
  BuildLeaveAoI 出 6B 短形 `[00][0f][eid u32]`；ORIG 0x0F varlen stub 先讀 BE16 len →
  eid 低 16-bit 被當 len → parse dislocation → 誤中 0x19 handler（0x491510）→
  0x48fea0 查表 miss → 0x49152d `MOV EDI,[EBP]` 無閘 deref → C0000005@0x491533。
  session 實錄 503 個 6B leaveAoI，wire-gate 全 flag 但 observe 擋=false 照放。
  前科同機制：pk-df05c962（0x460CB3）。
- **ORIG golden**：`data/wire/golden_shapes.json` 0x0f00 class 8..8，sample `000f000402000000`
  ＝ `[00][0f][BE16 len=4][eid u32le]`。6B 重建 spec（`build_leave_aoi.json`）係 bug 源頭，本次改正。

## 改動清單（file:line，worktree 內）

| 檔 | 位置 | 內容 |
|---|---|---|
| `src/internal/protocol/builders_a.go` | :524-537（核心 :532） | BuildLeaveAoI body 補 `[00 04]` BE16 bodyLen → 輸出 8B；註釋引 golden sample＋崩潰機制 |
| `src/internal/protocol/wiregate.go` | :428-447、:468、:530 | 新增 `enforceAlwaysKeys{"0x0f00|"}`＋`escalateFamily`：0x0f00 族驗形違規就連 observe 都升 enforce（off 維持 off）；方法級 `CheckOutbound`／套件級 `CheckOutbound`（rawSend 實際路徑）都接線。其他族不動 |
| `src/internal/protocol/golden169_test.go` | :75-82 | TestGolden169LeaveAoI golden 改 `000f000402000000`（eid 2＝ORIG sample） |
| `src/internal/protocol/wire_spec_test.go` | :834 | build_leave_aoi case 改 `BuildLeaveAoI(2,0,0)` |
| `data/wire/build_leave_aoi.json` | 全檔 | spec 由 6B 改 8B：fields `len u16be@0`＋`eid u32le@2`，orig_samples `000f000402000000`（源 golden_shapes.json 0x0f00） |
| `src/internal/server/smoke_r7a.go` | :151-163 | R87SmokeForTest 對齊 8B（len 檢 `pkt[2:4]==0004`、eid 移 `pkt[4:8]`）——BuildLeaveAoI 唯一非測試調用方全數經 rawSend，無需改 |
| `src/internal/protocol/crash491533_test.go` | 新檔 | RED-1 parity／RED-2 gate 族 enforce／RED-3 套件級入口 |
| `src/internal/server/crash491533_rawsend_test.go` | 新檔 | rawSend observe 下 6B 必擋、8B 放行 |

## 調用鏈核對（逐個對）

- `server_grid.go:164`、`server_space.go:101`：`BuildLeaveAoI` → `s.rawSend` → `chanWrapB801`。
  ChannelKey==0／`pkt[0]!=0xb8` 時原樣透傳——BuildLeaveAoI a5=0 走 Fixed 短形 `[00][0f]…`，
  唔入 b8 包裹（短形本身就係 0x0f00 outer op），所以修正點係 builder 本體補 len，正確。
- `BuildLeaveAoIBatch`（0x82）走 `BuildClientInterface`（b8 有 BE16 len）：對照組，證 b8 路徑本已正確，不動。
- `BuildEnterAoI`（0x0C）等 fixed stub：ORIG 0x0C 係 fixed-size stub 唔讀 len，golden 7B 無 len 欄——**不動**（只收緊 0x0F）。

## RED→GREEN（原件）

RED（base `91d3d3927e85`，修復前；builders_a.go／wiregate.go／core.go 與 4bfc4f77 逐位相同
`git diff 4bfc4f77 91d3d3927e85 -- <該三檔> ＝ 空`，故 4bfc4f77 RED 等價成立）：

```
--- FAIL: TestCrash491533LeaveAoIParity  crash491533_test.go:23: BuildLeaveAoI(2,0,0) = 000f02000000, want 000f000402000000
--- FAIL: TestCrash491533WireGate0f00Enforce crash491533_test.go:40: 0x0f00 族違規 observe 下也應擋：mode=observe
--- FAIL: TestCrash491533PackageGate0f00 crash491533_test.go:71: viols=1 mode=observe
--- FAIL: TestGolden169LeaveAoI  got 000f02000000 want 000f000402000000
--- FAIL: TestBuildSpecFieldLevelLocked  builder output 000f02000000 != orig_sample 000f000402000000
--- FAIL: TestRawSendLeaveAoI0f00ObserveEnforce  6B 應被 rawSend 丟棄
```

GREEN（修復後全 PASS）：上列 6 條＋TestWireGate*／TestValidateFrameShape* 回歸 13+2 條全綠。

## 回歸

- `go build ./...` OK
- `go test ./internal/protocol/ ./internal/server/ ./internal/store/ -count=1`：ok / ok（64.3s）/ ok
- `go vet ./internal/protocol/ ./internal/server/ ./internal/store/`：exit 0，零輸出
- gofmt：新改行 0 問題；`builders_a.go`／`wiregate.go` 有 base 既有 gofmt 債（struct 對齊／註釋
  reflow，位置與本次改動無疊），按 ponytail 不做無關重排

## enforce 語義（避免誤擋）

- 只有 outer op `0x0f00`（`[00][0f]` 短形族）驗形違規 → observe 也擋；`TX2_WIRE_GATE=off` 維持全放行（操作員關閘優先）
- 8B golden 形任何模式放行（golden prefix 全遮罩、lengths=[8]）
- 其他族（如 0x0000 發明形）observe 維持只記錄——TestCrash491533WireGate0f00Enforce 有反例斷言

## 部署候選

base `91d3d3927e85`＝今日已部署樹；第二批部署可直接 cherry-pick 本 branch 單 commit。
NOT_RUN：真機 session 重放／在線驗證（唔部署唔重啟約束）；protocol.json 正本無掂（`data/wire/build_leave_aoi.json` 係 repo 內 wire-gate spec，唔係正本）。
