# fix-log 2026-12-27 replay-ch0：入世回放 ch=0 裸幀寫死 golden 自角色值（11 幀）＋0007 tail physique9

- 分支：`fix/replay-ch0`（worktree `/home/vincent/rea-work/tx2-go-re-wt-ch0`，
  base `c7a491e`；**不 push、不合併、不重建、不重啟 cluster**）
- CF gate: goldench0 count=0 opposing=false（無前例，屬新問題）；
  支持 pk-506bd556＋`/home/vincent/rea-work/tx2/reports/obs-v3.2/crash491533b-analysis.md:1`；
  矛盾／證偽：無前例
- 症狀：golden1222-entry.json（729 幀）ch=0 裸幀 18 幀中 14 幀 payload 帶
  golden 擷取角 eid=2；`replaySelfIdentityRewrite`（8b3c407→c7a491e）只改寫
  d3/d6/d7＋0007 名字，其餘 **11 幀仍原樣送 golden 值**（live eid=3，
  obs-30f87b4 log `aoiEnter grid: eid=3`）。

## 根因

ch=0 重放分支（`server_login.go` 重放迴圈）對非 d3/d6/d7 帳一律逐位元組原樣；
而 eid=2 的 14 幀中 11 幀承載擷取角（lv1 school0 hp/sp 滿）的自身數值帳：

| op | doc# | 幀（golden） | 語義（payload 佈局） | golden 值 | live 來源 |
|----|------|--------------|----------------------|-----------|-----------|
| 0006 | #2 | `00060006020000000400` | createBasePlayer `[eid u32le][type u16le]` | eid=2,type=4 | `e.WireEID`（type 保留 golden） |
| c1 | #589 | `00c100050200000001` | lv u8 | 01 | `e.Level` |
| e3 | #594 | `00e300050200000001` | isAlive u8 | 01 | `!e.Dead` |
| c3 | #590 | `00c30008020000005c000000` | mhp u32 | 92 | `config.MaxHPForSchool(e.School,lv)` |
| c4 | #591 | `00c4000802000000f0000000` | msp u32 | 240 | `config.MaxSPForSchool(e.School,lv)` |
| e5 | #592 | `00e50008020000005c000000` | hp u32 | 92 | `e.HP` |
| e6 | #593 | `00e6000802000000f0000000` | sp u32 | 240 | `e.SP` |
| e4 | #595 | `00e4001e02…`＋13×`0600` | attrib 13×u16（slots0-5 base＋加点） | base lv1 6×13 | `config.BaseAttributeBuf(lv)`＋`e.AttribAdd` |

語義依據：`sendOrigWorldAttrPush.attrBlock`（`server_login.go` ~3400-3473，
D6 own-attr timeline 註解＋ORIG orv4 對照）；golden lv1 值 92/240/6×13 與
`MaxHPForSchool(0,1)=92`、`MaxSPForSchool(0,1)=240`、`BaseAttributeBuf(1)=[6×6]`
實跑一致（config probe test 實測）。

### 未定清單（保留原樣，不硬寫推測）

| op | doc# | golden payload | 不寫原因（反例） |
|----|------|----------------|------------------|
| cb | #596 | `[6][3,3,6,4,4,6]` | phy_magic `[n u32][n×u16]` 佈局已知，但唯一在庫公式 `config.DerivedStatsForAttr(BaseAttributeBuf(1))` 實測 `PhyMagic=[12 12 9 12 12 6]`，與 ORIG golden lv1 值矛盾——公式未經 ORIG 驗證 |
| cc | #597 | `[3][6,6,0]` | 同上：`HitAvoidCri=[18 24 18]`（公式）vs golden `[6,6,0]` |
| cd | #598 | `[8][6,6,0×6]` | 同上（cd 以 HitAvoidCri[0..1] 構建，同矛盾） |

反例憑證：worktree 內 `config` probe（`go test` 臨時 test，已刪）輸出
`base(1)=[6 6 6 6 6 6]; PhyMagic=[12 12 9 12 12 6]; HitAvoidCri=[18 24 18];
MaxHP(0,1)=92 MaxSP(0,1)=240`。cb/cc/cd 留待 ORIG decomp 導出真實派生公式後
另票補（`replaySelfStatsPayload` 註解已標）。

## 修法（最小 diff）

1. `server_login.go` `replaySelfIdentityRewrite`：
   - op gate switch 增 `0x06,0xc1,0xc3,0xc4,0xe3,0xe4,0xe5,0xe6`（eid==2＋
     長度嚴格閘原樣保留；cb/cc/cd 不入 gate）；
   - payload switch 加 default → 新 `replaySelfStatsPayload(op, doc[8:], e)`：
     同 attrBlock 公式重算，goldenPayload 長度不符即 nil（原樣重放）；
   - 幀頭/eid 改寫沿用既有 envelope 重組（eid=`e.WireEID`，len u16be 重算，
     形長度/信封不變；0006 payload 兩位元組 type 原樣保留）。
2. 0007 tail physique9（補充範圍）：golden tail[17:26]＝擷取角
   `0902010000803f0002`（sex=02 女），而 d7 帳已改 live physique（sex=01 男）
   ——兩幀性別矛盾。`replayCCPNameRewrite` 在名字 splice 後，tail 相對偏移
   17..25 等於擷取角 physique 時原位替換為 live 9B；新增 `livePhysique9(e)`
   為 d7 與 0007 共用唯一來源（`PhysiqueHex`＋`phys[0]=e.School`，空儲存回落
   D15 預設 9B），tail 寬度與 envelope len 不變。
3. 不改 doc 檔、protocol.json/golden、ch=1 幀、其餘 715 帳（執行時動態改寫）。

## 測試（先紅後綠）

- 新 `server_login_replay_ch0_stats_test.go`：
  - `TestReplayCh0SelfFramesUseLiveIdentity`（8 幀，doc #2/#589-#595 原始 hex）：
    eid==live、c1 lv、c3/c4 MaxHP/SP、e5/e6 hp/sp、e4 13 槽逐欄、0006 type 保留。
    **紅**（c7a491e 未修實跑：8 幀 nil 原樣）→ **綠**。
  - `TestReplayCh0DerivedAndOthersStayVerbatim`：cb/cc/cd 原樣恰 nil＋eid=5
    反例幀不遮罩（基線即 PASS，鎖未定清單不回歸）。
  - `TestReplay0007TailPhysiqueLive`：真 doc #5 0007＋live
    `PhysiqueHex=0901000000803f0000, School=9` → tail[17:26]==live 9B
    （sex byte [1]==01）。**紅**（got `09 02 01 00 00 80 3f 00 02`）→ **綠**。
- 既有測試更新（語義修正，非放寬）：
  - `server_login_aspect_livepath_test.go`：doc 內 c1/c3（eid=2）原標
    「旁觀者」——新語義下 eid=2＝擷取角自身帳；斷言改為帶 live eid 的
    自身形（live lv1 mhp=92，數值欄同 golden）。firstLoginEID2／
    secondLoginEID3 兩 subtest 綠。
  - `entry_ccp_name_test.go`：tail「逐位元組原樣」改為「除 physique9 @17 外
    原樣」。`TestEntryReplay0007CarriesLiveName`／`…WithoutLiveNameStaysVerbatim` 綠。
- 回歸：`go build ./...` OK；`go test ./internal/server -count=1` 唯一紅＝
  既有基線紅 `TestCheckBoatsLoopBodyGolden`（HEAD c7a491e 未改碼即紅）；
  `go vet ./internal/server` EXIT=0；gofmt：兩改動 .go 檔的 gofmt -d 差異與
  base 完全相同（@660/@17 CJK 對齊，非本次引入）；新檔 gofmt clean。

## 風險

- c3/c4/e4 以 live `e.School/e.Level/e.AttribAdd` 重算：若 store 載入時序
  使 autoEnter 重放窗內欄位未就緒（lv=0 → clamp 1），值回落 golden 等價 lv1，
  不劣於現狀。
- cb/cc/cd 維持 golden 值：若 ORIG 值含 session 動態成分，live 角屬性變動後
  此三幀仍顯示擷取角派生值（已知缺口，未定清單）。
- 0007 physique 替換以「tail[17:26]==擷取角 physique」為閘，其他形 0007 不受影響。

## 回滾

worktree 未合併未 push：
`git -C /home/vincent/rea-work/tx2-go-re worktree remove ../tx2-go-re-wt-ch0 && git -C /home/vincent/rea-work/tx2-go-re branch -D fix/replay-ch0`；
或 `git -C /home/vincent/rea-work/tx2-go-re-wt-ch0 revert <commit>`。
