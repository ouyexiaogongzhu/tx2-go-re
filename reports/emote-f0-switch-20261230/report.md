# Lane ㊱ emote-f0-switch：pushEmote 切換 0xF0 正形（三 delta）＋golden 對驗＋0xEF 保留

- 日期   : 2026-12-30
- 分支   : proto/emote-f0-switch（base proto/integrate-next-r2 fd82e74f41897be4cecfcf3440570637a113ae73）
- worktree: ~/rea-work/tx2-go-re-wt-f0s
- gate   : CF gate: emote-f0-switch count=0 opposing=false（無前例；supporting pk-4a3033f1／pk-9bca618f／pk-e05418e3）
- 台帳   : pk-4a3033f1（㉟ 三 delta 切換規格）＋pk-9bca618f（f0 golden 真幀 ×2）＋pk-e05418e3（⑰ builder 已建未接）
- 契約   : ⑮（ORIG 證據只用 tw2106serverc 偽代碼 pushEmote 0xa7c480 / BuildEmoteProperty.c 0x7f0360）；Ponytail 最小 diff

## 改動（3 檔，最小 diff）

1. **切換** `src/internal/server/server_sync.go:980`：pushEmote 發送形
   `BuildEmoteProperty`（0xEF）→ `BuildEmotePropertyF0`（0xF0 正形）。
   不 dedup（ORIG 預設；TW2_EMOTE_ALWAYS env 語義不搬）。
2. **入冊** `src/internal/protocol/reverse_gate_test.go:140`：BuildEmotePropertyF0
   加入 builderRegistry（reverse-gate 閘 0 要求常規路徑 builder 必須入冊；
   0xf0 已在 goldenDownlinkIDs，無需加 ID）。
3. **無觸發發明**：pushEmote 只由既有 aoi 路徑呼叫（server_sync.go:488），
   ORIG 觸發事件未定位，本線只切 builder 接線。

## 三 delta 逐項落實（㉟ 規格）

| # | delta | 落實點 | 驗證 |
|---|-------|--------|------|
| ① | propType 0x2f→0x30（wire EF→F0） | builders_a.go:144 `BuildEntityProperty(entityID, 0x30, …)` | golden f0 幀 msgID=f000 |
| ② | lead u32 3→2 | builders_a.go:141 `PutUint32(body, 2)` | golden body `02000000` |
| ③ | pickle 加 PROTO/STOP 包裹 | builders_a.go:137-139 seg=`80 02`＋pickleInt＋`2e` 再 packedShort | golden seg `05 80 02 4b 6f 2e` |

## Golden 對驗（byte-exact）

- `TestGoldenF0EmoteRealFrames`（f2_f0_golden_test.go:26，㉓ 留低）：
  families.csv（wt-f0 reports/f0-family-decode-20261230）movecap f0 真幀 ×2
  v=0x6f／0x7f 對 `BuildEmotePropertyF0(4, v, 0, 0, 0)` **byte-exact PASS**。
- golden169 舊 0xEF pin（golden169_test.go:414 TestGolden169EmoteProperty）保留綠
  ＝regression 對照。

## 0xEF 保留聲明

`BuildEmoteProperty`（builders_a.go:101）**原樣保留，未刪未改**；僅 pushEmote
發送點切換。golden169 0xEF pin 保留作 regression 對照。

## 閘（全部綠）

| 閘 | 結果 |
|----|------|
| `cd src && GOWORK=off go test ./...` | **exit 0**（25 ok，含 server 91.9s 長測；log /tmp/f0s_srctest.log） |
| `cd tools/probe && GOWORK=off go test ./...` | **exit 0**（fuzz / fuzzgen ok） |
| movecap 重放 TestMovecapReplayOpRecognition | **8,398/8,399＝99.9881%**（opaque 8334＋bdDispatch 37＋ieDispatch 27，unknown 1）＝零退化 |
| `python3 tools/probe/orig_prober.py schema-check` | **exit 0**；schemas=30 roundtrip_ok=20 failed=0 not_run=10；`GATE: failed=0 — pass`；step1 log 已還原 |

## 過程注記

- 首輪 src 全測 FAIL：TestReverseGateDownlinkIDsSubsetOfGolden 報
  BuildEmotePropertyF0 未入冊（builder 一旦接上常規路徑即觸發閘 0）→
  reverse_gate_test.go:140 入冊後 protocol 包連同全量綠。
- 期間發現 `cfgate.py` 在 235 不存在，gate 改走 platform MCP
  project-knowledge-search／project-knowledge-get（唯讀），符合⑰查詢走 MCP。

## NOT_RUN

- emote id→名稱映射（tw2.exe 字串表，未做）
- pushEmote 實機下推驗證（ORIG 觸發事件未定位；本線只切 builder 接線，無 live 發送）
- TW2_EMOTE_* 部署值（dedup 行為 live 未驗）

## 時間解剖

壓縮 45→30 分兌現：切換規格 ㉟ 已定死免再挖 ORIG（≈-10 分）；golden/replay/schema
閘全沿既有 harness 照跑（≈-5 分）。主要耗時：首輪全測 reverse-gate 失敗＋補入冊重跑（≈8 分）。
