# Lane ㊻ bd-nobuilder-scan：0x2b／0x5a／0x5b sender 補掃（㉝ NOT_FOUND 升級重掃）

`CF gate: bd-nobuilder-scan count=0 opposing=false`
壓縮：45分 → 25分｜依據：實測 ㊶ 339s 同規模；本線掃描為主＋現成 pclntab／objdump 工具鏈
TW2-RE-SWEEP: findings=81 via=contextforge kinds=address,format,key,patch,proto,struct
OLD-DIAL-REF: /home/vincent/rea-work/tx2/server-emu/bin/tx2_wire.py:478 MUX 欄序註釋

台帳：pk-f2f5b219（㉝ 五條零命中路徑）＋pk-675c9b51（⑱ 38 通道表）
方法：全 15 exe 單趟 `objdump -d` 串流掃＋`go tool nm`（pclntab）符號表＋`go tool objdump`
（源碼行回註）。工具：`re/bd-nobuilder-scan/scan.py`；逐 exe 證據 JSON：`out/*.json`。

## 結論：三個 id 全部定案（ sender 已定位；非 NOT_FOUND ）

ORIG binary 內 sub-slot 全域由 `tx2/internal/config.init` 寫死（這是 ㉝ 五條零命中裡
「config--init.c 以外零引用」的升級版全檔掃——引用其實存在，只是 extract corpus 覆蓋不到）：

| id | op | slot global（值） | 語義名 | sender |
|---|---|---|---|---|
| **0x2b** | 0xbd `AvatarProgressEndMsgID` | `AvatarProgressEndSubIdx`@0x19d7090＝0x2b | AvatarProgressEnd | `(*Server).progressEnd` |
| **0x5a** | 0xbd `AvatarSkillUpMsgID` | `AvatarSkillUpSubIdx`@0x19d7100＝0x5a | AvatarSkillUp | `flashFXArm.func2` |
| **0x5b** | 0xbd `AvatarSkillRaiseMsgID` | `AvatarSkillRaiseSubIdx`@0x19d70f8＝0x5b | AvatarSkillRaise | `flashFXArm.func1` |

config.init 寫值（tw2server v1.1）：0x52997f `movb $0xbd → 0x19d6b4f`、0x529986 `movq $0x2b → 0x19d7090`；
0x5299b5 `$0xbd → 0x19d6b5d`、0x5299bc `$0x5a → 0x19d7100`；0x5299c7 `$0xbd → 0x19d6b5c`、0x5299ce `$0x5b → 0x19d70f8`。

### 0x2b（AvatarProgressEnd）
- tw2server v1.1：`(*Server).progressEnd` 主體 @0xa74981／0xa749a5
  （源碼行 `protocol_npc.go:382`；伺服邏輯 `progressbar.go:137–157`）＋peer 廣播 closure
  `progressEnd.func1` @0xa74c81→0xa74ca2。AX=MsgID(0xbd)、CX=SubIdx(0x2b)、payload 由
  progressEnd 參數轉傳（⑳ 實幀 `[u8 flag]` 1 byte 相符）。
- tw2gate：0xa5b601／0xa5b725／0xa5b901→call 0xa5b625／0xa5b922；tw2map：0xa5b081／0xa5b1a5／0xa5b381。

### 0x5a（AvatarSkillUp）
- tw2server v1.1：`flashFXArm.func2` @0x9e7f74→call 0x9e7f8f（`flash.go:708`／`protocol_skill.go:214`）。
  payload slice DI/SI/R8 全 0 → **零 payload**，與 ⑳ 實幀相符。
- tw2gate：0x9d5814→call 0x9d582f；tw2map：0x9d1a74→call；flashFXArm 主體 inline 分支 0x9d5936／0x9d1b96。

### 0x5b（AvatarSkillRaise）
- tw2server v1.1：`flashFXArm.func1` @0x9e7f14→call 0x9e7f2f（`flash.go:703`／`protocol_skill.go:225`）。
  payload 同樣全 0 → 零 payload ✓。
- tw2gate：0x9d57b4→call 0x9d57cf；tw2map：0x9d1a14→call；inline 0x9d59d8／0x9d1c38。
- ⑳「0x5a/0x5b 同毫秒成對」解釋：`flashFXArm`（flash.go:700–722）單一 FX 事件派發 switch
  （case 2→SkillRaise、5→BournUp 等），skill up＋raise 兩幀同一事件同發 ✓。

### 多家共構（照 矛盾 規則記錄，唔硬選）
三個 sender 函數（progressEnd／flashFXArm.func1／func2）在 tw2server、tw2gate、tw2map 三個
binary 同時存在（共享 `tx2/internal/*` 源碼包，各 exe slot 位址不同但結構全同）。屬「多家共構」：
wire 語義以共享源碼包為準，唔指定單一 binary 為 sender。

## CORRECTION（對 ㉝／⑳ 台帳）

1. ㉝「sender 喺 extract 外／需 runtime dump」收口**被推翻**：sender 在靜態 binary 內可達
   （extract Ghidra corpus partial coverage 漏了 flash.go／progressbar.go 兩個編譯單位；
   pclntab 全量符號＋全檔 objdump 可直接命中）。三 id 由 UNKNOWN/NOT_FOUND 升級為**已命名**：
   0x2b=AvatarProgressEnd、0x5a=AvatarSkillUp、0x5b=AvatarSkillRaise（op 全部 0xbd）。
2. ⑳ 已入冊 byte 序不變（0x2b `[u8 flag]`；5a/5b 零 payload 成對）——實證吻合，僅語義欄
   由 UNKNOWN 補名。
3. be8c7450／b83b202e 標籤對應實檔 md5：tw2server.exe＝12e59eefa5ca86918e0c214f0530ef93、
   tw2gate.exe＝2f5a445113d3c7c3648de1490c7ef5fc（v1.1）。

## 掃描覆蓋面

- 15 exe 全趟 objdump（v1.1 全部 14 + v1.0 tw2server；bin 目錄實數 14 exe，v1.0 補 tw2server 凑 15）。
- BEMS caller census：tw2server v1.1＝38（㉝ 22 extern census → +16）、tw2gate＝34、tw2map＝34、
  v1.0 tw2server＝38；其餘 11 exe 無 BEMS（`protocol.BuildEntityClientMethodSub` 不存在於 nm）。
- 全檔立即數 census（$0x2b/$0x5a/$0x5b）：tw2server 177/103/108、tw2gate 153/64/73（詳 out/*.json）；
  唯一同時含 BEMS call＋三 id 的函數只有 progressEnd／flashFXArm.func1/func2／R279SmokeForTest。
- slot 位址全 xref（0x19d7090/0x19d7100/0x19d70f8，tw2server v1.1 共 15 處）：
  config.init×3（寫值）、flashFXArm+func1+func2、progressEnd+func1（讀值＝sender）、
  R279SmokeForTest×5（讀/cmp）。無其他讀者。

## 反例排除

- `sendInvMoveAck` 內 `MOVL $0x5b, BX`（r122.go:234 @0xa7b2f4）＝rawSend 的日誌等級參數，唔係 sub id。
- `R239SmokeForTest`／`R279SmokeForTest` 寫 `$0x5b → 0x197f9b0(r239LastStage)+8`＝test smoke
  自有全域，非 protocol slot；測試碼路徑，唔算 production sender。

## NOT_RUN

- `~/bin/cfgate.py` 喺 235 不存在（`~/bin/` 只有 bwgate2.py，已退役轉發唔通）；gate 行沿用
  派工 context 已跑憑證 `CF gate: bd-nobuilder-scan count=0 opposing=false`。
- CF／MCP 寫入（constraint 禁止；三 id 定案待主線寫 `project-knowledge-create`／supersede pk-f2f5b219）。
- `AvatarProgressEnd` payload flag byte 欄位語義（0/1 對應乜）——需 golden corpus 對照，本線唔編。
- tw2gate.exe /78 data section runtime dump（離線線唔掂，沿用 ㉝）。

## Blocker

無。
