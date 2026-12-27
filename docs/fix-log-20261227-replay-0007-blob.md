# fix-log 2026-12-27 replay-0007：入世回放 0007 寫死 golden 角值（155B attr blob＋tail 數值區）改 live

- 分支：`fix/replay-0007`（worktree `/home/vincent/rea-work/tx2-go-re-wt-0007blob`，
  base `5d5045a` = fix/replay-ch0 tip；不 push、不重啟 cluster）
- CF gate：`golden0007blob count=0 opposing=false`（無前例）

## 根因

docHasHead 入世回放（`src/internal/server/server_login.go` entryReplay 段）的 0007
createCellPlayer 整幀原樣取自 `data/statics/golden1222-entry.json`（asset 幀 idx5，
625B＝[00][07][621 u16be][32B header＋155B blob＋namelen12＋擷取名＋421B tail]）。
經 fix/replay-ch0 後只改寫 name（`replayCCPNameRewrite`）與 tail@17..25 physique9；
其餘仍是擷取角（lv1 school9 hp92 sp240）寫死值：

- 155B blob（doc[36:191]）：lv=`00 01`、RUN2 MaxHP/MaxSP=`005c0000`/`00f00000`
  （92/240 high-u16）、RUN3/FIX4B/RUN10 str=6 派生、RUN6 六列 starter 技能。
- tail 數值區：@32..33 load=`7800`（120）、@73..98 `0600`×13（str=6）、
  @99..106 現 hp/sp=`5c000000`/`f0000000`。

DB 角色 id=11 恰好也是 lv1 school9 92/240，與 golden 同值，現象不會立刻現形；
一旦 live 角值不同（升級、轉系、不同 HP），客戶端收到的仍是擷取角數值。

## 修法（ponytail 最小 diff）

`replayCCPNameRewrite`（server_login.go）在既有閘（doc 形狀＋擷取名 gate＋
live 名非空非擷取名）通過後，不再逐段 splice，改用與 synth 路徑同一 builder
重算整個 orig155 body：

- `ch` 來源：header spaceID/vehicleID/pos 取自 doc（與回放的 9c33/ed 風暴
  位置一致）；lv/school/hp/sp/load 取 `e *aoiEntry`；attrs 用
  `config.AttrBaseForLevelSchool(e.Level, e.School)`（與 synth 路徑
  server_login.go:2800 同源）；name 用既有 `NameBytes(e.NameHex,…)`（GBK
  位元組來源不變，`encodeGBK(GBK bytes)` pass-through 已探針驗證）；
  physique9 用既有 `livePhysique9(e)`（與 d7 account 同一來源，性別不矛盾）。
- `protocol.BuildCellPlayerFrame(CCPOrig155, ch)` 後重打 [00][07][len u16be]
  信封；形長不變（32B header＋155B blob＋namelen/name＋421B tail；name 長度
  變化只動信封 len，與既有 name-rewrite 行為一致）。
- 刪除舊的逐段 splice（doc[:nameAt]＋name＋doc 剩餘＋capPhys gate splice）。

## 數據／對齊證明

- **golden 值逐位元組 parity**（最小安全斷言）：以擷取角值
  （lv1 school9 92/240、擷取名、doc tail@17..25 physique、doc header）餵
  `buildCCPOrig155`，輸出與 doc body 621B 逐位元組相同
  — `TestReplay0007BuilderParityForGoldenChar`（base 上即 PASS，證明對齊
  欄位零改動；修後仍 PASS）。
- **live 跟值**：lv20 school9 hp500 sp800 → blob lv=`00 14`、RUN2=`01f40000`/
  `03200000`（500/800 high-u16）、FIX4B str=AttrBaseForLevelSchool(20,9)[0]、
  tail load=str×20、@99..106=500/800 LE、tail 寬 421、信封 len 自洽
  — `TestReplay0007AttrBlobLiveValues`（base 實跑紅：`blob level = 00 01
  want 0014`；修後綠）。
- 既有 `TestEntryReplay0007CarriesLiveName` 斷言放寬：head 鎖縮為 envelope＋
  32B header（out[:36]），tail 鎖 @0..17＋@26..99（blob 與 cur hp/sp 已由新
  測試鎖 live）；name／physique／envelope 斷言不變。
- 既有 `TestReplay0007TailPhysiqueLive`、`TestEntryReplay0007WithoutLiveName
  StaysVerbatim`、`TestReplayCh0*` 不改即綠（physique9 仍由 livePhysique9
  而來；無 live 名仍回 nil 原樣）。

## 驗證（235 實跑，go=~/go/bin/go）

- 紅（base 5d5045a，未改）：`go test ./internal/server -run TestReplay0007…`
  → `TestReplay0007AttrBlobLiveValues FAIL`（level=0001）。
- 修後：`go build ./...` OK；`go vet ./internal/server ./internal/protocol` OK；
  目標測試 7/7 PASS；`go test ./internal/server -count=1` 僅既有紅
  `TestCheckBoatsLoopBodyGolden`（未新增紅）。

## cb/cc/cd 厘清（保留 golden，未定）

`config.DerivedStatsForAttr`（config_impl.go:1423，BW 派生公式）對 lv1
school9（attrs 全 6）給 `PhyMagic=[12 12 9 12 12 6]`、`HitAvoidCri=[18 24 18]`，
與 golden cb `[6][3,3,6,4,4,6]`、cc `[3][6,6,0]`、cd `[8][6,6,0×6]` 矛盾
（ch0 fix-log 同一反例，`/home/vincent/rea-work/tx2-go-re-wt-ch0/docs/
fix-log-20261227-replay-ch0.md` 未定清單）。庫內唯一候選公式未經 ORIG decomp
驗證，不得硬猜 → 三幀維持 golden 原樣（`TestReplayCh0DerivedAndOthersStay
Verbatim` 鎖住），待 ORIG decomp 導出真實派生公式後再改 live。

## 回滾

```
git -C /home/vincent/rea-work/tx2-go-re worktree remove ../tx2-go-re-wt-0007blob \
  && git -C /home/vincent/rea-work/tx2-go-re branch -D fix/replay-0007
```
