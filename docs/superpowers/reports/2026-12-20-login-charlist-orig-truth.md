# ORIG login→charlist 零角色帳號真相（G1 定點補編，2026-12-20）

CF gate: orig-login-charlist-ghidra count=23 opposing=true（override：純取證零代碼；opposing 為 dial2 軌）
TW2-RE-SWEEP: findings=6/8 via=contextforge kinds=behavior/proto/format/struct/key/deadend
OLD-DIAL-REF: /home/vincent/c9/dial2/tx2_wire.py:318 build_charlist_msgs_ex（只取位元形，無控制流搬移）

來源：ORIG tw2106serverc-v1.1 `bin/tw2server.exe`（sha256 be8c745082d1…，zword，
產物 extract/decompiled/supplement/ 10 檔＋本筆記＋SUPPLEMENT-INDEX.md G 節）。

## 1. a1 login（163B）欄位解讀（ORIG protocol.ParseLoginRequest 0x801da0 ＋ miniclient.buildLoginRequest 0x875640 互證）

```
[0]      u8  op = 0xA1
[2]      u16 0x0093（內長）
[4]      u32 rid（request id，回包原樣帶回）
[8]      u16 0
[0xa]    u8  0x22 —— 常量標記（帳號槽容量 34），非帳號長度
[0xb]    34B 帳號槽：GBK，NUL 補滿（buildLoginRequest 直接寫 0x22 常量＋GBK 截斷 34B）
其後     mercury.StripTail 尾段：機器碼（如 E50622C4D7558）、16B digest、trailer 52 01 00 01 00 00 00
```
帳號槽含 NUL → ORIG 靠 store.ResolveAccountKey／normalizeAccountName（inline 於 onAccountLogin
的 printable 檢查 0x20..0x7e）規整，不是逐欄位嚴格拒收。

## 2. 密碼分支（ORIG store.Store.Login 0x784aa0——D3 分叉的根）

ORIG 三條路，**幾乎不會走到 bad password**：
1. 帳號無 credential（首次登入）→ `HashPassword(客戶端 digest)`＋`Db.UpsertAccountPassword`
   → **自動開戶並成功**（回 ok=1）。
2. 有 stored credential＋客戶端 digest、VerifyPassword **過**，但 credential 旗標未設
   → `HashPassword`＋`Db.SetAccountPassword` **重置為本次 digest** → 成功。
3. 已有客戶端自置 credential 且 VerifyPassword 不過 → 才回
   `BuildLoginStatus(1, code, EncodeGBK("…密碼錯誤…21字"))`（a4ff fail 形）。
onAccountLogin（0x9604c0，語料已有）尾段：成功→stage=6、sess+0xDA 寫 u16 0x0101、
`if !charListSettled → sendCharacterList`。

## 3. 零角色 charlist 幀序（ORIG sendCharacterList 0x962a00 → sendCharacterListNow 0x962d20）

零角色帳號 ORIG 實發（實測幀序，客戶端可吃）：
1. **不發任何 per-char 幀**：0082 BuildCharacterDetail 只在 ListCharacters 迴圈內（每角一幀、
   afterFunc 各錯開 15ms）；0 角＝整段跳過。**沒有 createBasePlayer、沒有空 detail。**
2. +15ms afterFunc：**0081 BuildCharacterCount**（body=[u32 count][u8][u8][u8 nameLen][GBK name]，
   走 BuildClientInterface op 0x81；附 6-角槽位餘量欄位 `6-count` clamped ≥0）。
3. **sendLoginStatus(status=2)** → afterFunc → a4ff loginStatus OK 幀（sess 旗標防重發）。
密碼/act-code 閘未過時整段延後（sendCharacterList→gatePwdAfter→afterFunc func1 補發）。

## 4. createRole（0xC2）／select（0xC3）空名回法

- create：全域重名檢查 FindCharacterByNameGlobal；**任何失敗（含 nil request／空名）＝
  func1：EncodeGBK(18字訊息)→BuildLoginStatus(1, code, msg)（a4ff fail），不是 loginFail 幀**。
- create 成功＝func2：**0082 detail(新角) → 0081 count → a4ff loginStatus(1,2,"")**，即時連發。
- select：onSelectCharacter→selectCharacter(-1)；未知／空名→**rawSendQuiet 靜默錯誤幀
  （13B GBK 訊息）**，不進世界、**無 loginFail 風暴**。

## 5. 逐幀對照（ORIG 應該送 vs D3 實捕 vs Go 現狀）

| 場景 | ORIG 應該送 | D3 實捕（/tmp/m0cap*.txt） | Go 現狀 | 判定 |
|---|---|---|---|---|
| 真 client 163B a1（帳號 m0probe6，槽含 NUL＋16B digest） | 首登自動開戶→40B a4ff loginReply OK（ip4+port2+pad2+rid4+D3D3D3D3 D4D4D4D4） | 33B a4ff "bad password"（/tmp/m0cap3.txt 17:53:00） | server_login.go:83 ErrWrongPassword→sendLoginFail("bad password") | **分叉＝Go 對非 client 自置 credential 的帳號走拒絕；ORIG 會重置/開戶後放行** |
| probe（miniclient 同形 163B） | 同上 40B | 40B OK | 過（probe 帳號 credential 由 probe 首登自置） | 一致，反證分叉在 credential 來源而非幀形 |
| 零角色 charlist | 0081 count（+15ms）＋a4ff status2，無 0082/無 createBasePlayer | （gate log 982 次空名 createRole 迴圈，pk-0f5d8b3f——dial2 翻譯軌） | server_login.go:1191 起 | 幀序已對齊 R195/D2；殘局在 dial2 空名迴圈（另一案） |
| 空名 createRole 0xC2 | a4ff BuildLoginStatus(1, code, GBK 18字)（fail） | gate 收到 nameLen>1 空名包（pk-0f5d8b3f） | Task 9a "bad name"／loginFail | 回形不同：ORIG 用 loginStatus fail 幀 |
| 空名 select 0xC3 | rawSendQuiet 13B 靜默幀，無其他 | client 被 dial2 毒化自爆（pk-0f5d8b3f） | — | 靜默處理可斷 client 毒化迴圈 |

## 6. D3 行動清單（Go 逐項）

1. `src/internal/store/store_impl.go:2314`（Login ErrNoRows→`return false,nil`）：ORIG 首登
   `HashPassword(digest)`+`UpsertAccountPassword` 自動開戶（store--Store.Login.c:124-147）——
   改為未知帳號用本次 digest 建立 credential 後回成功。
2. `src/internal/server/server_login.go:83`（ErrWrongPassword→"bad password"）：ORIG 對
   credential 旗標未設／非 client 自置的帳號是 `SetAccountPassword` 重置＋放行
   （store--Store.Login.c:210-230），僅 client 自置且不符才拒——零角色真 client 登入不應拒。
3. `server_login.go:77`（ErrNoPasswordSent→"no password sent"）：ORIG 無此拒絕；stored 空＋
   有 digest＝重置路徑（第 2 條已覆蓋），保留與否需 S1 實捕再定。
4. 零角色 charlist（`server_login.go:1191` sendCharacterListNow）：照 ORIG 幀序——0 角不發
   0082／不合成 createBasePlayer；+15ms 0081 count；隨後 a4ff loginStatus status=2。
5. createRole 失敗回形：改 `BuildLoginStatus(1, code, GBK 18字)`（ORIG func1 0x965200），
   取代現 loginFail/"bad name" 文本。
6. select 未知/空名：改 rawSendQuiet 靜默 13B GBK 錯誤幀（ORIG selectCharacter 0x9661e0），
   不回 loginFail、不進世界——直接斷 pk-0f5d8b3f 的空名毒化迴圈放大。

## 語料

supplement/ 新增 10 檔（onCreateCharacter×4、onSelectCharacter、selectCharacter、
gatePwdAfter×2、actCodeGate、sendAccountDisconnectLocked）＋SUPPLEMENT-INDEX.md G 節。
inline 未補（邏輯已在呼叫者語料內）：validAccount、packetHasAccountLogin、fallbackAccountFor、
charListSettled、isPrintableAccount、Db.GetAccount、protocol.BuildAccountDisconnect、
CreateCharacterIE、SelectCharacterIE、sendCharacterList.func1、onLoginPacket 本體。
