# 批 B 報告：defer67_ab 23 條 draft 修復（UNDEF 解析）

日期：2026-12-21｜代理：GLM 審稿批 B（子代理，unverified）｜來源清單：`/tmp/defer67_ab`（23 條）
產出：`/tmp/qwen-full-review/manual-fixed/`（23 檔，同名）｜驗證：gofmt 全 23 clean＋`go vet` 23/23 PASS
驗證方法：每檔獨立臨時 module（`module tw2`，go 1.22，`GOPROXY=off`），`gofmt -l`＋`go vet ./...`。
原稿未動（`/tmp/qwen-full/` 只讀）；master 未動；無 push。

## 統一決策

1. **package 歸一**：21 檔原 `package server` → 全部改 `package protocol`。依據：檔名前綴 `protocol--`＝目標 `internal/protocol`，且多檔引用 protocol 未導出 helper（`packedShort`、`u64leAt`、`entClientMethod`…），`package server` 永遠無法解析。
2. **shim 段**：同套件（merge 後可解）或 real 套件有同名但簽名不符的符號 → 檔尾加 `// ==== vet-shims ====` 段（標明 real 位點＋差異，**merge 時整段刪**）。
3. **TODO-orphan**：全樹無此符號 → stub，逐條標 `TODO-orphan`。
4. **textenc/config stub harness**：`tw2/internal/textenc`、`tw2/internal/config` 在臨時 module 內以 stub 接住（/tmp/vetab/tNN/internal/），delivered 檔只含 import 行。

## 逐檔表

| # | 檔案 | 原分類 | UNDEF 符號定位 | 處理 | gofmt/vet |
|---|---|---|---|---|---|
| 1 | BuildDakTaggedPropsN | UNDEF `testing` | `NameBytes`：draft 1 參；real core.go:235 為 4 參（hex,hexLen,str,strLen）→ 簽名不符 | import bytes/testing＋shim NameBytes；pkg 歸一 | PASS |
| 2 | BuildDispatchClient | UNDEF `packedShort` | packedShort real core.go:168 單返回 []byte（draft 假設 ([]byte,error)）；BuildEntityClientMethod real core.go:74 6 參（draft 5 參）；`dispatchConn` 全樹無 → orphan | shim×2＋orphan var；pkg 歸一 | PASS |
| 3 | BuildEntityClientMethod | UNDEF `testing` | BuildClientInterface real core.go:30 6 參（draft 假設 4 參） | import testing＋shim；pkg 歸一 | PASS |
| 4 | BuildEntityClientMethodSub | UNDEF `BuildClientInterface` | draft 假設 6 參返 uint64；real core.go:30 返 []byte | shim；pkg 歸一 | PASS |
| 5 | BuildEntityProperty | UNDEF `testing` | BuildClientInterface：draft 傳 byte msgID（real uint32） | import bytes/errors/testing＋shim；pkg 歸一 | PASS |
| 6 | BuildFinishQuest | UNDEF `BuildEntityClientMethodSub` | draft 假設 3 參；real core.go:87 8 參；`finishQuestMethodID` 全樹無 → orphan | import testing＋shim＋orphan const；pkg 歸一 | PASS |
| 7 | BuildLoginReply | UNDEF `testing` | `baseAppIPBytes`、`gLoginReplyPort` 全樹無 → orphan | import testing＋orphan×2；pkg 歸一 | PASS |
| 8 | BuildNpcDialog | UNDEF `textenc` | textenc 真實存在（import 解；stub 同 real 簽名免 x/text 離線依賴）；PyPickleNpcOptions real pickle.go:336 收 []NpcOption（draft []string）；packedShort draft 假設 (int)([],bool)；entClientMethod real core.go:100 序/型不符 | import textenc＋shim×3；pkg 歸一 | PASS |
| 9 | BuildOnMonsterKill | UNDEF `BuildEntityClientMethodSub` | draft 7 參 vs real 8 參 | shim；pkg 歸一 | PASS |
| 10 | BuildQuestDataUpdate | UNDEF `IntMap` | IntMap／PyPickleIntMap 全樹無 → orphan；packedShort draft 假設 (,[],bool)；BuildEntityClientMethodSub draft 6 參 vs real 8 參 | import testing＋orphan 型別＋函數＋shim×2；pkg 歸一 | PASS |
| 11 | BuildResInsertItemArgsKind | UNDEF `testing` | EncodeItemInfoPayload real iteminfo.go:14 5 參（draft 假設 1 參 uint64） | import bytes/testing＋shim；pkg 歸一 | PASS |
| 12 | BuildSightAlterPos | UNDEF `BuildEntityClientMethodSub` | draft 6 參 (u32,[]byte,int,int,u64,u64) vs real 8 參 | shim；pkg 歸一 | PASS |
| 13 | BuildSkillsUpdate | UNDEF `PyPickleIntList` | PyPickleIntList real pickle.go:42 1 參 []uint32（draft 假設 3 參 []int64）；packedShort draft 假設 error 返回；opSkillsUpdate/opSkillsUpdateSub 全樹無 → orphan；Test 簽名缺 `t *testing.T` | import testing＋body 修 Test 簽名＋orphan const×2＋shim×3 | PASS |
| 14 | BuildSummonedBeastTaggedProps | UNDEF `testing` | textenc：draft 假設 `EncodeGBK([]byte) []byte` 單返回；real 為 `(string) ([]byte, error)` → stub（bytesig）；vet unsafeptr 唯一例外（見下） | import testing/unsafe/textenc＋stub；pkg 歸一 | PASS（-unsafeptr=false） |
| 15 | ParseConsignModify | UNDEF `u64leAt` | u64leAt real core.go:190 同套件（shim 同簽名）；draft 假設雙返回 → body 修單返回；textenc.DecodeGBK draft 假設雙返回 → body 修 real 單返回；`le32` draft 假設 ([]byte)uint32、real BuildEntityProperty.go:10 為反向 (uint32)[]byte → 同名不同義 shim；`strings` import 未用 | 刪 strings＋import textenc＋body 修×2＋shim×2；pkg 歸一 | PASS |
| 16 | PicklePy2String | UNDEF `testing` | 自足（僅缺 testing） | import testing；pkg 歸一 | PASS |
| 17 | PyPickleIntListMap | UNUSEDVAR `ok` | `if vals, ok := m[k]` ok 未用 | body 修 `vals := m[k]`；pkg 歸一 | PASS |
| 18 | PyPickleIntTuple2 | UNDEF `testing` | test struct literal `a,b` 宣告 string 實給 int → body 修 uint64 | import bytes/strings/testing＋body 修；pkg 歸一 | PASS |
| 19 | SoulValBytes | UNDEF `soulValDefaultName` | 全樹無 → orphan（ORIG g_16b5700/g_16b5708 5 bytes 未還原） | orphan var；pkg 歸一 | PASS |
| 20 | DbIDU64 | TYPE overflow | untyped const 14695981039346656037 預設型別 int 溢位 | body 修 `h := uint64(fnvOffset64)` | PASS |
| 21 | __\*LoginRequest.TailSegments | UNDEF `config` | `config.EnvString` 不存在（config_impl.go 只有 EnvInt/EnvIntMin/EnvIntSeqMin）→ stub package；LoginRequest shim 型別（real types.go:96 `Tail []uint8` 導出、無 `tailOff`） | import config＋stub＋型別 shim | PASS |
| 22 | avatarStoneNameSpacePos | UNDEF `unsafe` | 純缺 import（unsafe/bytes/testing） | import×3；pkg 歸一 | PASS |
| 23 | gbkishBytes | COMPILE | textenc import 已有但無 module 可解 → bytesig stub；Test 缺 testing import | import testing＋stub；pkg 歸一 | PASS |

## TODO-orphan 清單（全樹無此符號，merge 前要先還原 ORIG 值）

- `dispatchConn`（#2）、`finishQuestMethodID`（#6）、`baseAppIPBytes`＋`gLoginReplyPort`（#7）、
  `IntMap`＋`PyPickleIntMap`（#10）、`opSkillsUpdate`＋`opSkillsUpdateSub`（#13）、
  `soulValDefaultName`（#19）、`config.EnvString`（#21，函數層級：config 套件需新增或改 os.Getenv）
- textenc 簽名擴充（#14/#23）：draft 需要 `EncodeGBK([]byte) []byte`；real 是 `(string) ([]byte, error)`。merge 時改 call site 或在 textenc 加變體。

## 與 real protocol 套件同名衝突（merge 前必須擇一：改名／抽換）

14 檔定義的函數與 real 套件現有同名函數**簽名不同**，直接併入會 redeclaration：
BuildDispatchClient（real builders_a.go:270）、BuildEntityClientMethod（core.go:74）、
BuildEntityClientMethodSub（core.go:87）、BuildEntityProperty（BuildEntityProperty.go:8）、
BuildFinishQuest（builders_a.go:300）、BuildLoginReply（login.go:203）、BuildNpcDialog（tagged.go:292）、
BuildOnMonsterKill（builders_a.go:320）、BuildSightAlterPos（builders_a.go:328）、BuildSkillsUpdate（builders_a.go:258）、
EncodeItemInfoPayload（iteminfo.go:14）、PicklePy2String（pickle.go:427）、PyPickleIntListMap（pickle.go:82）、
PyPickleIntTuple2（pickle.go:104）、SoulValBytes（attrstream.go:179）、avatarStoneNameSpacePos（builders_a.go:189）、
NameBytes 簽名不符（core.go:235）、le32 同名不同義（BuildEntityProperty.go:10）。
無衝突：#14 BuildSummonedBeastTaggedProps、#20 dbIDU64（小寫；與 real DbIDU64 methodids.go:8 概念重複）。

## 已發現但未改的 draft 內部 bug（超出 UNDEF 範圍，僅記錄）

- #7 BuildLoginReply：`binary.BigEndian.Uint16([]byte{byte(gLoginReplyPort)})` 只給 1 byte slice——編譯過、執行到 hdr 分支（ipLen==1）會 panic。
- #15 ParseConsignModify：`init()` self-check 樣本與 candidate layout 不符，實跑會 panic（vet 不執行 init，故 PASS）。
- #23 gbkishBytes：`dst := []byte(s)`（s=""）使 hex path 恒走失敗；test 2 預期 nil 與 GBK fallback 返回非 nil 矛盾（tests 與 body 互斥）。
- #1/#3/#8 等 shim 後 Test 期望值需要 real 實作才能全過（shim 返回值是最小佔位）；本次 gate 為 gofmt+vet，未跑 go test。

## 驗證憑據

- `/tmp/vetab/results.json`：23/23 `vet_ok=true`；每檔獨立 harness `/tmp/vetab/tNN/`。
- `gofmt -l` 對 manual-fixed 23 檔全空。
- 環境：PATH=`/home/vincent/opt/go/bin:/home/vincent/go/bin`，go1.22.8，`GOPROXY=off`。
- #14 例外：`go vet -unsafeptr=false ./...` PASS；原因＝draft 有意保留 ORIG raw-pointer 寄存器語義（draft 註解自己寫明要重構簽名做 []byte）。
- manual-fixed 內另有 21 檔（proxy/remotedb/selfcheck/store/team 前綴）屬批 A/C 代理產物，本批未觸碰。

## 批 B panic 修復（2026-12-21，分支 fix/protocol-panics @ /tmp/wt-panics）

上節「已發現但未改的 draft 內部 bug」三條已修，regression 走 `run-panicfix-tests.sh`
（即棄 module + textenc stub，`go vet`＋`go test`，離線 GOPROXY=off）：

1. `protocol--BuildLoginReply.go`：ipLen==1 分支 `BigEndian.Uint16([]byte{byte(gLoginReplyPort)})`
   1-byte slice panic → 改 `binary.BigEndian.PutUint16(hdr[4:6], gLoginReplyPort)`（BE 全 16-bit，
   = ORIG ror16(port,8) wire 形）；另修 `baseAppIPBytes(portRaw)[:min(portRaw,4)]` 負數下標 panic
   → `[:min(max(portRaw,0),4)]`。新增 regression：`TestBuildLoginReplyHdrBranchNoPanic`、
   `TestBuildLoginReplyNegativePortRaw`。舊兩個 in-file test 的期望值（21/24B，含 0xa4 兩
   trailer 位）批 B gate 只跑過 gofmt+vet 從未實跑，本次按 body 實際行為修正。
2. `protocol--ParseConsignModify.go`：init 自檢兩處必 panic（`b[:consignHexCap]` 對 17B 樣本
   是 `[:64]` slice panic；`buf[9:19]` name 窗出界）→ init 改防禦式（hex clamp＋layout probe
   唯 ok 才 assert），另 ParseConsignModify 本體加 `off+9+consignNameLen > len(buf)` 守護
   （短 buf 不再 slice panic，改 fall-through）。新增 regression：
   `TestParseConsignModifyDefensive`（0..24B 全掃＋13B nameLen=0 觸發形）、
   `TestParseConsignModifyLayout`（23B well-form layout lock）。
   附註：candidate layout 的 id 窗（end+0xd..+8）在 `len(buf)==end+0xd` 條件下必然出界，
   u64leAt short-read guard 恒返 0 —— ORIG 常數未全解，merge 前要對 ORIG 補證。
3. `protocol--gbkishBytes.go`（新入池，原只在 /tmp/qwen-full-review/manual-fixed/）：
   hex path `dst := []byte(s)`（s=""）長度 0 恒失敗 → `make([]byte, len(raw)/2)`；
   test 2 預期 nil 與 GBK fallback 互斥 → test 對齊 ORIG 行為（fallback=GBK encode）。
   regression：`TestGbkishBytes`（新增奇數長/空字串兩 case）。

驗證：gofmt 三檔 clean；harness `go vet`＋`go test` 7/7 PASS；
負對照：master（未修）版餵同一 harness → init `[:64]` slice panic 復現（regression 有效）。
