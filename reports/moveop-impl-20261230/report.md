# Lane ⑯ moveop-impl — Go 端 0x02 鼠標移動 20B 格式實裝修正（下一輪整合用）

- 分支：`proto/moveop-impl`（基於合併樹 `proto/integrate-dec30` = 582b80f914968188101e9cef6b85ec0da7bc1726）
- 工作樹：`~/rea-work/tx2-go-re-wt-mvop`（離線編碼線：未掂 VM、未掂主 checkout、未掂 wt-w2b2／wt-pdeep、未重啟任何服務）
- 台帳：pk-5d4b1fda（movecap 雙格式解碼）＋ pk-a03df28d（⑫ b801-move02/move03 信封入冊）
- 約束遵守：未掂 protocol.json、未掂 ⑫ 信封代碼、今晚 live A/B 二進制（/tmp/int-bin/）未動、未 merge、未 push、未寫 CF/MCP

## 1. 現狀實查（任務 2a）

`GOWORK=off` grep `src/internal/server`＋逐段讀 `onB8Channel`（server_login.go:697 起）：

| op | 現行狀態 | 位置 |
|---|---|---|
| 0x02 | **有 handler**：`isOpaqueMovementBundle` → ack-only＋`movementFramePos` 按 `off=1` 解析＝**[op][12B pos f32×3][8B tail] 21B inner（無 eid 前綴）**，yaw byte @region[13]（len≥14） | server_login.go:634-660 |
| 0x03 | 同上，`off=9`＝[op][8B eid+pad][12B pos][8B tail] 29B inner（帶 eid） | 同上 |
| 0x05 | 同上，`off=13` | 同上 |

**結論：lane ⑨ 提出嘅矛盾點（「Go 現行 0x02 若按 28B 帶 eid 解析會錯」）經實查不成立**——fix/movepos 已按無 eid 20B 格式解析 0x02（pos @region[1:13]），與 ⑨ 雙格式欄位表逐 byte 吻合（golden-1222 31B/39B 既有 fixture 已證）。本線改動＝廣播補齊＋0x83 誤路由防護，**0x02/0x03 解析邏輯零改動**。

證偽條款（契約⑩）檢查：ORIG extract 偽代碼（movementFramePos 註釋引 0x958580/0x9578e0 dispatch）與 ⑨ 表無矛盾——0x02→onAvatarUpdate、0x03→onPoseUpdate 分開 handler，支持雙格式分立，毋須 CORRECTION。

## 2. 改動清單（file:line）

### src/internal/server/server_login.go
1. **isOpaqueMovementBundle（:598-625）**：opaque 家族加 top-level `0x83`（case 行 :614）。⑨ digest 證實 ORIG 有 standalone up 0x83 len11 召喚施法（body `00000000b9000004000000` 欄位 UNKNOWN）；舊 lenient split 會產生 IE{0x83,len=0}（dispatchIE 三個 guard 全不中→logUnknownIe）＋ tail ghost IE（0xb9→onFriendLeadBy 誤路由）——⑨ 類缺陷。**只防護、唔實裝語義**（任務 2c）；stall/dak/guide 的 IE-0x83 只經 compound record 抵達，不受影響（guide 走 0x80 head、stall 測試走 handler 直呼）。
2. **movementFramePos（:682）**：move 之後呼叫 `s.chanBroadcastPos(e)`。
3. **chanBroadcastPos（新函數 :697-716）**：dn 0x33 44B 廣播（任務 2b）。收件人＝同 SpaceID 且有 session 者（self 包含——golden frames.json own-33 ×20；怪/NPC 無 session）。frame＝既有 `protocol.BuildChanDetailedPosition`（aoi_storm.go，Task E origF 逐 byte；44B＝[9c01][key][33][eid u32][pos f32×3][dir f32×3][seq u32][echo][01]），與 ⑨ 表 44B 全長吻合；世界入口 anchor／mover sweep 已 live 發同型 frame。dir 三元組傳 0：⑨ 表明 tail yaw 語義 UNKNOWN（推斷未定案），唔發明轉換。
   - `aoiBroadcastPos`（crash-460cb3 no-op）**保持 no-op**：其餘 11 個 caller（boat/dialog/GM/0x2A）行為不變，廣播只掛 movement path。

### 測試
4. **b8_movement_pos_test.go（:44-51, 79-160）**：新增 golden fixture `movecap02-20b`——⑨ 表 20B 樣本 hex `0d52c744aaa8bcbeeb3988c30000003affef0000`（verbatim body，b8 信封 key/seq 合成型）；斷言升級為 [15B ack][44B 9c01/0x33] 兩幀：ack byte-identical（key/ctr/echo/trailer）＋廣播幀 key/eid=WireEID/pos f32×3＝解析座標/seq=ctr+1/trailer 01。
5. **b8_opaque_movement_test.go（:57-61, 136-139）**：`movecap83-summoncast` 22B 幀入 TestB8OpaqueMovementAckOnly（無 world entry harness→恰單 ack，斷言零 ghost dispatch／零 charlist）；`TestIsOpaqueMovementBundle` 真值表加 0x83 兩行（12B→true、1B short→false）。

## 3. 測試證據

| 閘 | 命令 | 結果 |
|---|---|---|
| src 全量 | `cd src && GOWORK=off go test ./...` | **EXIT=0**（25 ok，0 FAIL） |
| probe 全量 | `cd tools/probe && GOWORK=off go test ./...` | **EXIT=0** |
| schema-check | `python3 tools/probe/orig_prober.py schema-check` | **EXIT=0**，`schemas=19 roundtrip_ok=9 failed=0 not_run=10`，`GATE: failed=0 — pass` |
| 目標測試 -v | `go test ./internal/server -run "TestB8MovementFrameUpdatesPos\|TestB8OpaqueMovementAckOnly\|TestIsOpaqueMovementBundle" -v` | 三個全 PASS（含 movecap02-20b／movecap83-summoncast fixture） |

**Golden fixture 結果**：movecap02-20b 樣本經 onB8Channel→opaque→movementFramePos：entry Pos 落於 (1594.56409, -0.36847, -272.45248)（f32 LE 逐 byte 由樣本原碼推得）＋ ack＋44B 0x33 廣播幀欄位全中。

## 4. 附帶修復／注意

- schema-check 工具會覆寫 tracked 檔 `reports/w5-20261229/step1_schema_check.log`（預設輸出路徑撞名）——已 `git checkout --` 還原，該檔零改動入本分支。建議下次 lane 跑 schema-check 後檢查 `git status`。

## 5. NOT_RUN

- live A/B 對 0x02/0x03 真機驗證（本分支明晚整合輪才 build／跑；今晚 /tmp/int-bin/ 未動）
- 0x03 期帶 eid 廣播語義（eid+pad 對 dn 0x33 eid 的映射未逐案驗——本線僅證 0x02 無 eid 格式）
- tail 8B 欄位語義（yaw u16／u8 ef/ff／計數）——⑨ 標 UNKNOWN，本線維持原樣
- 召喚/表情 handler（0x83 body、bd 動作族個別語義 UNKNOWN，超出 lane 範圍）
- 44B 0x33 對「多 watcher 不同 space」的分空間路由（現按 SpaceID 相等過濾，AoI 半徑未做）

## 6. 縮時

壓縮：60 分 → 約 45 分｜依據：0x02 解析實查即現行正確（零 diff），改動收斂為廣播＋0x83 防護兩點；測試升級沿既有 harness。
