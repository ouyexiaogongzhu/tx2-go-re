# Lane ㉜ bd00-semantics — bd_00 opaque compound 家族內部語義切解（2026-12-30）

```
CF gate: bd00-subfamily-audit count=0 opposing=false
branch : proto/bd00-semantics @ 001205e6225ca9d1839c57c0ac895fc8cc3812fc（base = lane ㉕ tip，零代碼改動）
台帳   : pk-77bd1c4e（㉕：bd0010 接收端白名單）＋ pk-5d4b1fda（⑨：0x02/0x03 切解）
facts  : movecap frames.tsv 8,399 幀；golden-session-1222 frames.json 72,054 幀（唯讀）
ORIG   : re/decomp/tw2server/server.(_Server).onC2SSubSlot__a7b3e0.c
         server.ParseDoEmote__a7b800.c
         server.(_Server).onDoEmote__a7bec0.c（契約⑮：tx2106serverc go1.18.10 偽代碼）
```

## 0. CORRECTION（對 bdm §3／§7 NOT_RUN「bd_00×132（golden 下行 sub=00）」）

**golden 下行「bd、sub=0×132」唔係 entity-method 幀。** 逐幀驗證：golden `9c01` 下行、
byte[6]==0xbd 共 236 幀，其中 **134 幀係 15-byte b8-ack**（132 幀被 bdm 直方圖誤讀成
「sub=00」＋2 幀 bodyLen<5 讀出 None）：

```
9c01 [key u32] [ctr u32 LE] [seq u32 LE] 01     ← byte[6]=0xbd 係 ctr 低 byte
```

與 Go `b8AckFrame(key, ctr, seq)`（server_login.go:535）逐 byte 吻合；byte[7]
係逐幀遞增 ack counter（01→4f），byte[8:14] echo 上行可靠 seq。其餘 **102 幀先係真
entity-method 0xBD**（sub 分佈見 §2c；每事件 ×2 頻道重複）。**兩個 capture 都無任何
下行 sub=0x00 entity 幀。**

→ pk-77bd1c4e「132 個 sub 值嘅內部語義未切」嘅前提出咗錯：132 係誤讀 ack 幀嘅
幀數，唔係 sub 值空間。⑱ 台帳亦無 0x00 slot（g_19d7000=0x5d 係最細 sub）。
⑨ pk-5d4b1fda（0x02/0x03 切解）本線無觸及、無矛盾。

## 1. 「bd00 10 家族」真身

`isOpaqueMovementBundle`（server_login.go:609）white-list arm 係**長度 key**：
`ieRegion[0]==0xbd && ieRegion[1]==0x00 && ieRegion[2]==0x10`
= 記錄 `[id 0xbd][len u16 BE 0x0010]`，**sub 無關**（any-sub 命中即整幀 opaque ack）。
實測兩 capture 內 len=0x10 記錄全部帶 sub=0x83（§2），同「10 家族」觀察一致。

## 2. 分佈盤點（canonical strict 記錄鏈 `[id u8][len u16 BE][body]`）

### a. movecap frames.tsv（上行 b801）

- leading-bd 幀 **335**；bd 記錄共 **664**：

| len (BE) | sub | count | body（16B 場合 body[4] 起） |
|---|---|---|---|
| 0x0010 (16B) | 0x83 | 617 | emote args（21 distinct bodies，見 §3） |
| 0x0012 (18B) | 0x83 | 1 | emote args 長版（`0c 8002 4b75 4b00 4b04 8771 012e`） |
| 0x0005 (5B) | 0x89 | 13 | `[eid u32=0][89]` zero-arg |
| 0x0005 | 0x78 | 3 | sit（zero-arg） |
| 0x0005 | 0x79 | 3 | zero-arg |
| 0x0005 | 0x7a | 1 | zero-arg |
| 0x0005 | 0x7b | 2 | zero-arg |
| 0x0005 | 0x7c | 2 | zero-arg |
| 0x0005 | 0x7f | 2 | zero-arg（**唔喺 arm set**，見 §4） |
| 0x0006 (6B) | 0x88 | 15 | `[eid u32=0][88][arg u8]`，arg∈{01×8, 02×7} |
| 0x0009 (9B) | 0x8a | 5 | `[eid u32=0][8a][target eid u32 LE]`（0x005c0cec） |

- 交叉核對 bdm replay：leading len5/6/9 = 17+15+5 = **37 = bdm bdDispatch=37** ✓。
- **132 出現過嘅 sub 值**：movecap 實測只出現 **9 個**（0x78,79,7a,7b,7c,7f,88,89,8a,83
  中 len5/6/9 記錄 9 個＋0x83），其餘全部 UNKNOWN／未觀察。

### b. golden-1222 frames.json（上行 b801）

- leading-bd 幀 **790**；bd 記錄 **1450**，**全部 len=0x10、sub=0x83**，得 2 個
  distinct body：canonical `00000000 83 0a 8002 4b00 4b00 8671012e` ×1448、
  `...4b01...` ×2。
- trailing 記錄（bd 之後、movement tail 之前）：`0x95/6 ×40`（use-common-item，
  body `00000000 0001|0002`）、`0x99/7 ×14`（equip exchange，bd-bundle fix 已 dispatch）、
  `0x07/4 ×2`（entity-report burst，eid 0x005c0cbf）。

### c. golden-1222 下行 `9c01` byte[6]=0xbd

- **134** ack 幀（§0）＋ **102** entity 幀，sub 直方圖：
  `1d×56, 06×16, 5d×6, 2a/2b/2c/2d×4 each, 20×2, 5a×2, 5b×2, 5e×2`（每事件 ×2 頻道）。
- **sub=0x00 entity 幀：0**（兩 capture 同）。

## 3. sub=0x83（emote）語義切解 — ORIG builder/parser 名直證

- **dispatch**：ORIG `onC2SSubSlot__a7b3e0` :98 `if (uVar2 == 0x83) → func_0x00a7bec0`
  （=onDoEmote）。Go 對應 onC2SSubSlotOp（server_login.go:1194）arm 0x80–0x83。
- **body 結構**：`[eid u32][0x83][n u8][n-byte blob]`
  - `ParseDoEmote__a7b800` :65–73：**第一 byte 係 u8 長度 prefix n**，要求 len≥n+1；
    :102 `func_8125e0(blob, n, …, elem=4)` 切 blob 成 4-byte 元素抽兩個 int 返回。
  - len16（n=0x0a，blob 10B）：`80 02 4b XX 4b 00 86 71 01 2e`
  - len18（n=0x0c，blob 12B）：`80 02 4b 75 4b 00 4b 04 87 71 01 2e`
  - len5（無 args）：`[eid u32][0x83]` zero-arg form（movecap ×13）
- **onDoEmote__a7bec0**：:82 push property（0xa75080）；:84–85 **dedup**——blob 兩 int
  與上一次（+0x448/+0x450）相同且 config==1&&'0' → log 後 return；:98 存新對；
  :109 `func_0x00a7c480(sess, entry, int1, int2)` 廣播。
  → 解釋咗客端點解每個 move burst 連發兩條相同 emote 記錄：第二條被 ORIG dedup 吸收。
- **blob 內欄位語義：UNKNOWN**（無 builder 名直證每欄位）。觀察：blob 首 2B 恆
  `80 02`；`4b XX` 欄 XX∈{00,01(golden),66,67,6c,6f,70,76,7d,7e,7f}（movecap 移動中
  變化，似角度量化，疑似 int8 yaw——**未證**）；尾 4B `8[6|7] 71 01 2e` 隨長度 +1。

## 4. 逐 sub 判定表

| sub | len(s) | count(mc+gd) | 判定 | 證據 |
|---|---|---|---|---|
| 0x83 | 16/18/5 | 617+1 / 1450 / 13 | **emote**（onDoEmote；dedup 廣播） | ORIG :98→0xa7bec0＋ParseDoEmote :65-102；blob 欄位 UNKNOWN |
| 0x78 | 5 | 3 | sit（arm 0x78–0x7e 台帳名；zero-arg） | 台帳（⑳/⑨ onC2SSubSlot arm 表）；ORIG :72 有 0x78 arm |
| 0x79 | 5 | 3 | 台帳 arm 名；args 形 UNKNOWN | 台帳 |
| 0x7a | 5 | 1 | 同上 | 台帳 |
| 0x7b | 5 | 2 | 同上 | 台帳 |
| 0x7c | 5 | 2 | 同上 | 台帳 |
| 0x7f | 5 | 2 | **UNKNOWN／唔喺 arm set**：ORIG :40 guard `uVar2<0x7f`、無 0x7f arm → unknown-sub log；Go bdC2SSubKnown 同為 false | ORIG :40/:72/:98/:113-127 |
| 0x88 | 6 | 15 | SB setMode（arg u8 01/02） | 台帳 arm 0x88–0x8b；ORIG :113 |
| 0x89 | 5 | 13 | orderComeBack（zero-arg） | 台帳；ORIG :119 |
| 0x8a | 9 | 5 | orderAttack（target eid u32 LE） | 台帳；ORIG :123 |
| 0x8b | — | 0 | unsummon：未觀察，唔評 | — |
| 0x00（下行 entity） | — | 0 | **唔存在**（CORRECTION §0） | §0 逐幀驗證 |

其餘 132−10 個未出現 sub 值：唔評（契約：對唔上段記 UNKNOWN 唔編）。

## 5. FINDING（記錄唔實作）

1. **bd16-leading bundle 吸收 trailing 記錄**：`bdEquipBundleIEs`
   （server_login.go:725）只解 `[bd16][0x99/7]` 一款；golden 實測另有
   `[bd16][0x95/6]` ×40（use-common-item，dispatchIE case 0x95 server_login.go:1425）
   同 `[bd16][0x07/4]` ×2（entity-report burst；movecap 再 +11）喺 bd16 bundle 內，
   Go 行 opaque ack-only → **呢啲記錄永遠到唔到 dispatchIE**。ORIG 0x99 會 dispatch
   （equip fix 實證），故 ORIG 大概率同樣 dispatch 0x95/0x07——屬候選 dropped-record
   defect，須獨立 lane 對 ORIG 副作用驗證。
2. **replay harness sub 索引錯位**（b8_movecap_replay_test.go:104）：
   `bdC2SSubKnown(inner[4])` — `inner` 含 3-byte 記錄 header，`inner[4]`=body[1]
   （eid 低 byte，恆 0）→ 永遠命中 `sub<0x17`。所以 bdm「bdUnknownSub=0」係 harness
   artifact：實際 37 幀中 2 幀（sub 0x7f）行 unknown-sub log（同 ORIG 行為一致）。
   幀級分類（opaque vs dispatch=37）數字不受影響。harness 修正屬代碼改動，本線唔掂。

## 6. 收尾

- 時間解剖：~45 分鐘內（壓縮 60→45 維持）；主要耗時喺三隻掃描腳本互相對數
  （28/41 vs 26 等漂移）——根因係早期腳本無 leading-bd filter，movement-led 幀被
  當記錄鏈垃圾解析；canonical strict chain 後三 capture 數字自洽。
- 用咗嘅知識條目：pk-77bd1c4e、pk-5d4b1fda（唯讀台帳引用）。
- 本線 CORRECTION（§0）＋FINDING（§5）**未寫 CF/MCP**（任務約束：唔寫 CF/MCP），
  留主線晉升。
- 零代碼改動 ✓；protocol.json 未掂 ✓；無 push ✓；wt-asa／主 checkout／VM／
  /tmp/int-bin 未掂 ✓。
