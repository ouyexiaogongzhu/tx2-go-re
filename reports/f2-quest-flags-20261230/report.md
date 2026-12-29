# lane ㉓ f2-quest-flags（2026-12-30）— f2 旗標 slot↔quest 映射定位＋f2 補送＋emote 0xF0 正形 builder

- branch `proto/f2-quest-flags`，base = **proto/integrate-next @ 3614ed8**（merge 樹已存在，依任務改用；非 582b80f9）
- CF gate: f2-quest-flags-impl count=1 opposing=false（pk-9bca618f）
- 範圍：離線補丁線；唔掂 VM／在跑 worktree（wt-w2b2／wt-int2）／/tmp/int-bin*／服務；今晚 A/B 唔掂

## 1. 映射定位（任務 2）— 公式已定位（非 parity-only）

**slot = questID >> 5，bit = questID & 31**；旗標陣列長度 = max slot+1；完成時 OR bit。

ORIG 偽代碼錨（契約⑮）：
- `server--__*Server.onQuestCompleteIE.c`：`v91 = questID`；`v92 = v91 >> 5`（growslice avatar+0xf8/+0x100/+0x108 旗標 slice 至 slot+1）；`v100 = (u32)1 << (v91 & 0x1f)`；`flags[v92] |= v100`。完成後緊接 `pushQuestList`。
- `protocol--BuildQuestFlagPropUpdate.c@0x7ef460`：outer = `[u32 arg1][u32 count][u32 × count]`，經 `BuildClientInterface(0xfffffff2, …)`（-14 → 0xF2）。
- caller `server--__*Server.portalTeleport.func3.c`：`BuildQuestFlagPropUpdate(eid, avatar+0xf8 slice, 0, 0)` → 進世界時全量重發。

對時驗證（families.csv 32 實幀，wt-f0）：
| 幀 | f1 quest id | f2 slot40 | 推導 |
|---|---|---|---|
| loopcap +43.1s | 1301 (0x515) | 0x200000 | 1301>>5=40、1301&31=21 → 1<<21 ✓ |
| loopcap +79.4s 起（4 幀＋movecap） | 1302 (0x516) 出現後 | 0x600000 | +1302 → bit22，21|22=0x600000 ✓ |
| movecap f2 | 1303 (0x517) 在 f1 | 0x600000 | 1303 未完成，不設 bit ✓ |

6/6 f2 實幀 content 逐字節 = `[eid u32][count u32=41][41×u32 slots]`（len 172）✓。

## 2. 補丁 A：f2 補送

- `src/internal/protocol/builders_b.go` `BuildQuestFlagPropUpdate`：body 加回 `[u32 eid]` 前綴（原 Go 形掉咗 eid，`_ = entityID`）——見 §4 CORRECTION-1。
- `src/internal/server/server_sync.go`：`pushQiXingReliveQuest`／`pushQuestList` 兩處 f1 nil refresh 旁加送 f2（帶 `e.Sess.ChannelKey` 進 a5 slot，照 f1 同款 key 規則）；旗標陣列由 `e.QuestDone`（現成完成記錄，已隨 char 持久化）以映射公式派生——零新狀態；`len(flags)==0` 唔發（⑰ c1 先例）。
- 新 helper `questFlagSlots(done []int) []uint32`（同檔，含公式註釋＋實幀對時註釋）。
- 註：ORIG onQuestCompleteIE 係完成當刻發 f2；本線按任務只接 server_sync 兩點，turn-in 當刻（`pushQuestListReal`） ride f2 屬後續候補（NOT_RUN）。

## 3. 補丁 B：emote 0xF0 正形 builder

- `src/internal/protocol/builders_a.go` 新增 `BuildEmotePropertyF0(entityID, emoteID, param, a5, a6)`：body `[u32 2][packedShort(80 02 + PyPickleInt op + 2e)]×2`，經 `BuildEntityProperty(0x30)` → msgID **0xF0**（ORIG protocol--BuildEmoteProperty.c@0x7f0360 尾 `BuildEntityProperty(eid, 0x30, …)`）。Go 現有 `PyPickleInt` 只出裸 op（無 PROTO/STOP），F0 builder 內自行補 `\x80\x02…\x2e` 包裹，唔掂 `pickleIntBytes` 本身（多處共用）。
- **唔掂現有 0xEF builder（BuildEmoteProperty, propType 0x2f）理由**：有 live caller `pushEmote`（server_sync.go:976，`BuildEmoteProperty(WireEID,1,0,0,0)`）依賴現形；corpus（aoi_storm_golden1222_corpus.go:45）有真 0xEF 幀，兩形並存非同幀異名——未定位 0xEF 發送語義前不准切換。
- 本補丁只加 builder＋golden，未接發送點（0xF0 觸發 gameplay 事件屬 ㉑ UNKNOWN，NOT_RUN）。

## 4. 矛盾線處理（CORRECTION，收窄/修正 ㉑ 兩點）

1. **CORRECTION-1**：㉑「f2 builder byte-exact golden 已有」——golden169b 只凍結咗當時 Go builder 自己嘅輸出；實查 ORIG 偽代碼（arg1 寫入 outer head）＋真幀（content 開頭 `[eid u32]`，兩 session eid=2/4）證明 Go 形**掉咗 eid 前綴**。已修 builder＋更新 golden169b hex（`f2000c02000000…` → `f2001007000000…`，即 body `[eid][count][flags]`）。f1 姊妹 builder `BuildQuestsPropUpdate` 一向有 eid 前綴，f2 係孤例偏差。
2. **CORRECTION-2**：㉑ P2-send 行「slot40 bit13/14 累積」猜測不成立——實際 **bit21/22**（1301/1302），由偽代碼公式＋實幀 0x200000/0x600000 直證。

## 5. golden 對照（逐字節）

| golden | 對象 | 結果 |
|---|---|---|
| `TestGoldenF2RealFrameLoopcapRow0` | families.csv loopcap f2#0 全幀（key 0x23943DD4、eid=2、41 slots、slot40=0x200000；hex 由 CSV 程式化產生非手抄；a6 slot 係 transport seq，golden 用 0） | PASS（逐字節） |
| `TestGoldenF2RealFrameLoopcapRow1` | loopcap f2#1（slot40=0x600000） | PASS（逐字節） |
| `TestGoldenF0EmoteRealFrames` | movecap f0 兩幀 content（v=0x6f/0x7f） | PASS（逐字節） |
| `TestGolden169BQuestFlagPropUpdate` | 修正後 hex（見 CORRECTION-1） | PASS |
| `TestQuestFlagSlotsFormula`（server） | 公式：1301→41 slots/0x200000；+1302→0x600000；其餘 0 | PASS |

## 6. 測試

- `src`: `GOWORK=off go test ./...` → **exit 0**（全 ok，含 D1/D2 quest 回歸、reverse-gate）
- `tools/probe`: `GOWORK=off go test ./...` → **exit 0**
- `python3 tools/probe/orig_prober.py schema-check` → **exit 0**（`schemas=30 roundtrip_ok=20 failed=0 not_run=10`，`GATE: failed=0 — pass`）；`reports/w5-20261229/step1_schema_check.log` 已 `git checkout --` 還原，不入 diff
- reverse-gate：`BuildQuestFlagPropUpdate` 接上發送端後首次入 regular path，按閘規則擴 `decompCitedIDs` 加 0xf2 條目（附 builder 名＋decomp 地址＋真幀憑據）

## 7. 證據契約四欄

- **支持**：pk-9bca618f（四族定案＋f2 真零發送缺口）＋ORIG 偽代碼三錨（onQuestCompleteIE／BuildQuestFlagPropUpdate@0x7ef460／portalTeleport.func3）＋families.csv 6 幀 f2＋10 幀 f0 對時逐字節。
- **矛盾**：㉑ byte-exact 聲稱（→ CORRECTION-1，eid 前綴缺失）；㉑ slot40 bit13/14 猜測（→ CORRECTION-2，實際 bit21/22）。「0xEF/0xF0 同幀異名」證偽線：唔成立——ORIG 0xF0 由 propType 0x30 直出，Go 0xEF 形（corpus 有真幀）語義未定位，兩 builder 並存、0xEF caller 未動。
- **證偽**：f2 補送無破壞任何 quest 回歸／golden169（D1 turn-in、D2 journal、reverse-gate 全綠）→ 證偽線不觸發，唔使停手。
- **UNKNOWN**：slot 0..39 對應 qid ≤1343 之外嘅業務義（公式已定，但捕捉期只踩到 slot40）；0xF0 emote 觸發 gameplay 事件與 emote 值（0x66..0x7f）業務義；ORIG 完成當刻 f2（pushQuestListReal ride）未接；0xEF corpus 幀語義。

## 8. Diff 摘要

| 檔 | 變更 |
|---|---|
| src/internal/protocol/builders_b.go | BuildQuestFlagPropUpdate 加 eid 前綴（16 行±） |
| src/internal/protocol/builders_a.go | +BuildEmotePropertyF0（21 行） |
| src/internal/server/server_sync.go | +questFlagSlots helper＋兩處 f1 旁 f2 補送（32 行） |
| src/internal/protocol/golden169b_test.go | f2 golden hex 修正（CORRECTION-1） |
| src/internal/protocol/reverse_gate_test.go | +0xf2 decomp 憑據條目（1 行） |
| src/internal/protocol/f2_f0_golden_test.go | 新檔：真幀逐字節 golden ×3 |
| src/internal/server/quest_flags_test.go | 新檔：公式單元測試 |

5 modified + 2 new，+69/−8（新檔另計）。契約⑮合規（證據全 ORIG 偽代碼／真幀）；protocol.json 正冊／gold corpus／驗收基準零改動；唔 push。
