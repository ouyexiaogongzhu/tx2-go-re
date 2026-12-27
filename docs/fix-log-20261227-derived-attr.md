# fix-log 2026-12-27 derived attr ORIG 公式（cb/cc/cd + e4 13 槽）

## 根因

`DerivedStatsForAttr`／`DerivedOfAttr`（src/internal/config/config_impl.go）用的是
重構猜測的 pow/iq 加權公式（如 phy=pow*1.5+iq*0.5、hit=str+con/2、dodge=dex*2），
與 golden1222 進世界幀矛盾：lv1 golden cb=[3,3,6,4,4,6]、cc=[6,6,0]，舊式算出
[12 12 9 12 12 6]/[18 24 18]，故 cb/cc/cd 在 replay 路徑只能逐位原樣重放、無法
live 重算（舊註解 server_login.go:2474/:2681「unverified / NOT handled」）。
e4 13 槽則用 `base[i%6]` 循環填充，槽 6-12 形狀未取証（slot9 應重覆 b2）。

## 修法（已証 ORIG 公式，pk-8fcefc1a）

輸入 a0..a5 = 六槽 base attr（school-aware：`AttrBaseForLevelSchool(lv, school)`，
lv≤10 與 school 無關；golden lv70 為 school5，base=[30,35,43,40,35,35] =
`schoolAttrBase[5]`），clamp≤100：

- F0(x)=⌊115x/200⌋、F2(x)=⌊3x/4⌋、f45(x)=x+5·⌊x/10⌋、f10(x)=x+⌊x/10⌋
- cb (0xcb PhyMagic)    = [F0(a0) F0(a0) a1 F2(a2) F2(a2) a3]
- cc (0xcc HitAvoidCri) = [f45(a4) f10(a5) 2·⌊a4/10⌋]
- cd (0xcd AttDef)      = [a1 a2 0×6]（call site 改用 d.AttDef[0..1]，原本錯用 HitAvoidCri）
- e4 13×u16 = [b0..b5, b0, b1, b2, b2, b3, b4, b5]（slot9 重覆 b2；b=base+加点）
  — 新增 `config.AttributeSlots13(base, alloc)`，兩處 call site 共用。

派生輸入含 加点（b=base+add）：golden lv10 e4=13×10、cc=[15,11,2]（f45(10)=15、
f10(10)=11）只在 b=base 全 10 時成立。Heavy／Resolve 等未驗証欄維持原式不動。

## 變更檔案

- `src/internal/config/config_impl.go`：DerivedOfAttr／DerivedStatsForAttr 改 ORIG 式
  （＋derivedAttrClamp clamp≤100）、新增 AttributeSlots13、註解更新為已証。
- `src/internal/server/server_login.go`：attrBlock（~3608-3652）e4 改 13 槽 ORIG 形、
  cd 改 d.AttDef[0..1]、派生輸入改 b=base+加点、base 來源改 school-aware；
  replaySelfStatsPayload 0xe4 同步；:2470/:2675 兩段「unverified/NOT handled」
  舊註解更新為已証（replay 路徑仍不重打 cb/cc/cd，維持逐位重放）。
- `src/internal/server/server_login_replay_ch0_stats_test.go`：e4 期望改用
  AttributeSlots13；cb/cc/cd verbatim 註解更新。
- `src/internal/config/derived_orig_test.go`（新增）：鎖 lv1/lv10/lv70 三組
  cb/cc/cd＋e4 13 槽（含 slot9=b2）＋clamp≤100。

## 證據

- 公式來源：pk-8fcefc1a-2b82-4a31-be7d-e1edba98b105（ORIG cb/cc/cd 與 e4 13 槽
  公式已証；cc[1] 舊誤植 f45(a5) 已由 golden lv10 cc=[15,11,2] 反証修正為 f10(a5)）。
- golden 錨點：data/statics/golden1222-entry.json #596-#598、
  capture/golden-session-1222/analysis/frames.json（proxy downlink）。
  lv1：cb=[3,3,6,4,4,6] cc=[6,6,0] cd=[6,6,0×6] e4=13×6；
  lv10：cb=[5,5,10,7,7,10] cc=[15,11,2] e4=13×10；
  lv70 golden 有裝幀值：cb=[26,28,35,32,32,40]（frames.json idx 45722，t=947.81，
  含木弓 pmin9/pmax11）cc=[50,38,6]（idx 45723）e4=[30,35,43,40,35,35,30,35,43,43,40,35,35]
  （idx 45718）。無裝公式輸出 cb=[17,17,35,32,32,40]（非 golden 幀值；golden 角色
  帶武器，cb[0..1] 含武器加成 17+9/17+11）。
- 日誌：reports/obs-v3.2/orig-attr-derived-evidence.md（F0(x)=⌊115x/200⌋）。

## 驗證（235，worktree tx2-go-re-wt-derived @ fix/derived-attr-orig）

```
go build ./...                                                  → BUILD_OK
go test ./internal/config/ -run TestDerivedOrig -v              → 2/2 PASS
go test ./internal/server/ -run 'TestReplayCh0|TestReplay0007' -v → 5/5 PASS
go test ./internal/config/ ./internal/server/ ./internal/protocol/ -count=1
  → config ok / protocol ok；server 僅 TestCheckBoatsLoopBodyGolden 紅
    （基線 15c3622 正本同樣紅，既有紅，與本次無關）
```

## 未動項／風險

- protocol.json、data/statics、golden 檔未改；未 push、未重啟 cluster。
- replay 路徑 cb/cc/cd 仍逐位重放（公式已証但 replay 不重打，行為不變）。
- DerivedStatsFinal 的 level 縮放（lf=1+lv*0.02）、Heavy／Resolve 舊式未驗証，未動。
- server_sync.attrBlockOf（0xE0 G16）仍用 BaseAttributeBuf+grow，未在本票範圍。
- attrBlock 無裝備項：cb/cc 公式不含武器/裝備加成，帶武器角色 live 輸出與 ORIG
  golden 幀值分歧（lv70 cb [17,17,…] vs golden [26,28,…]）；映射證據見
  reports/obs-v3.2/orig-equip-derived-evidence.md / pk-0fefd80c-60bb-4fdd-ba64-7b7aa44decf4。
