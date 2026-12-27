# fix-log 2026-12-27｜土地公公 summonKobold（0xBD/sub122）落地

- 分支：`fix/kobold-orig`（worktree `tx2-go-re-wt-kobold`，自 `integration/w3-20261224 @ed982d7` 新建）
- 證據基準：`/home/vincent/rea-work/tx2/reports/obs-v3.2/orig-kobold-evidence.md`（§1 已證／§3 缺證／§4 差距表）
- 遵守 ponytail：最小 diff；不新增抽象／選項／設定

## 根因

go-re 的 `onSummonKobold`（server_login_g.go:636）與 `koboldCoolPush`（server_sync.go:379）
是「只 log Signal++／worldLen」的佔位 stub，config 無任何 `Kobold*` 常數；ORIG v1.1
（tw2server.exe，onSummonKobold @0xa2ab60、koboldCoolPush @0xa2b120）有完整六分支流程
與 0xBD/sub20 回包＋0xBD/sub46 冷卻推送（取証報告 §1.2／§1.4／§1.5）。分派表已存在
（server_login.go:1035 `sub==0x7a → onSummonKobold`），故上行能進來但只空轉。

## 修法 vs 證據

| # | 修改 | ORIG 依據 |
|---|---|---|
| 1 | config/types.go 新增 `AvatarKoboldSummonMsgID=0xbd`、`AvatarKoboldSummonSubIdx=20`、`AvatarOrderCoolDownMsgID=0xbd`、`AvatarOrderCoolDownSubIdx=46`（const 區塊，仿 AvatarRes 族） | §1.5：g_19d6b47=0xbd、g_19d7050=0x14、g_19d6b4c=0xbd、g_19d7078=0x2e |
| 2 | config/config_impl.go 新增 `KoboldEnabled()=EnvNotOff("TW2_KOBOLD")`（預設開）、`KoboldCoolSec()=EnvIntMin("TW2_KOBOLD_COOL",2,0)` | §1.5：g_19d6baf、g_19d7320 |
| 3 | onSummonKobold stub → 六分支真流程：a 帶體只 log 不消費；b world 無條目忽略；c TW2_KOBOLD=0 不回包；d NPCSpace==14 拒＋pushCombatNotice「此界尚無土地神」；e 無 conn 不回包；f 回包＋冷卻 | §1.2 a–f |
| 4 | 回包：`protocol.BuildEntityClientMethodSub(0xbd, e.WireEID, 20, nil, 0,0,0)`（零參、eid=playerEid→WireEID，沿用 sendInvMoveAckKind 的 field_18=WireEID 對位與 0xBD/sub 幀式先例）；builder_b 的 0x57 形 `BuildAvatarKoboldSummon` 線形不符 ORIG 已證常數且僅測試引用，**留置不動**（不破 golden169 釘住的 tw2gate zword 形） | §1.2 f、§1.3、§4 #2 |
| 5 | koboldCoolPush stub → `BuildEntityClientMethodSub(0xbd, WireEID, 46, [u32 id=3][u32 cd], …)`，只發本人；早退 entry nil／無 conn／cool≤0；order 鍵 3（神石鍵 1、斂財鬼鍵 4 分槽共用 TW2_ORDER_CD） | §1.4 |
| 6 | 測試：internal/server/kobold_orig_test.go（5 案，loopback 逐位元組形斷言）、internal/config/kobold_orig_test.go（2 案） | §1.2/§1.4/§1.5 |

不移植項（有意）：ORIG carrier(g_19d73a0)==0 早退——go-re `orderCoolDownWire()`
是常數 0x50（config_impl.go:893/:901），分支恆死，移植即死碼。

## 驗證結果（235，worktree src/，go1 PATH=/home/vincent/go/bin TMPDIR=/home/vincent/tmp-go）

- 紅先確認：實作前 `go test ./internal/config/ -run TestKobold` → undefined:
  AvatarKoboldSummonSubIdx 等（build failed）；`go vet ./internal/server/` →
  koboldCoolPush arity 不符。均為預期紅。
- `go build ./...` → PASS（exit 0）
- `go test ./internal/config/ ./internal/protocol/ -count=1` → ok / ok
- `go test ./internal/server/ -run "TestKobold|TestReplayCh0|TestReplay0007" -count=1` →
  ok；5×TestKobold*＋4×TestReplay* 全 PASS（TestKoboldSummonSuccessReplyAndCooldown
  斷言回包 `b80100000000bd0005020000001400000000`＋冷卻
  `b80100000000bd000d020000002e030000000200000000000000`）
- 既有紅 `TestCheckBoatsLoopBodyGolden` 不在 -run 範圍（工單既有認定）。

## UNVERIFIED（§3 沿列，未升 verified）

- 回包／冷卻幀 **逐位元組真機對照**（0xBD/sub20、0xBD/sub46）：本票僅靜態＋單元
  線形，NOT_RUN；需 runtime probe／隔離 Run。
- `orderCoolDownWire` 的 env 名與模式候選值：UNVERIFIED（本票未動）。
- `entry->field_94 → go-re NPCSpace` 欄位對位是推論（§2 inferred）；go-re 目前
  **無任何路徑賦值 NPCSpace**，黃泉閘對真實流量是否觸發取決於後續欄位接線——
  本票只落地閘本身，未發明賦值邏輯。
- 0x57 builder 與 ORIG 0xBD/sub20 的語義對照：UNVERIFIED（§4 #2），builder 未動。
- cd 值單位（秒 vs ms）與 body 雙 u32 形：沿 go-re 既有形，ORIG 位元級 UNVERIFIED。
- tbl_Kobold 語義、pushCombatNotice 載體編號：UNVERIFIED（不在本票範圍）。

## 回滾

`git revert <commit>`（單 commit，未 push）；或 worktree 直接删除：
`cd ~/rea-work/tx2-go-re && git worktree remove tx2-go-re-wt-kobold && git branch -D fix/kobold-orig`。
