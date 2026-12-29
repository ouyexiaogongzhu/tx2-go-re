CF gate: avatar-state-nil count=0 opposing=false

# ㉙ AvatarStateAdd kind=0 張力審計（base proto/bd-dispatch-model 001205e）

TW2-RE-SWEEP: findings=81 via=contextforge kinds=address,format,key,patch,proto,struct
OLD-DIAL-REF: /home/vincent/rea-work/tx2/server-emu/bin/tx2_wire.py:478 MUX 欄序註釋

## 1. ORIG 偽代碼（契約⑮：tw2106serverc wc extract，tx2 Go build）

`extract/decompiled/protocol--BuildAvatarStateAdd.c`（0x816960，binary be8c74…），按 Go regabi 逐參解讀：

- rax=entityID（u32，原樣傳 BuildEntityClientMethod*）
- rbx=stateID（**先寫入 body 首 2 bytes LE**）；guard `v6 <= 0 → nil` ⇒ **stateID > 0**
- rcx=count（第 3 byte，僅 clamp 負值，**無任何 guard**）
- rdi=payload 值（u64，逐 byte 右移寫出）；rsi=payload byte-length（makeslice cap=rsi+3、寫出迴圈上界）；guard `rsi != 2 && rsi != 4 → nil` ⇒ **payloadLen ∈ {2,4}**
- 舊建模（`kind∈{2,4}`／`count>0`）係把 rsi/rbx 讀錯位——ORIG 根本無 count guard，也無獨立 kind 參數

## 2. 真golden bd_2c（golden-session-1222 frames.json，⑧）

down 9c01 全 72,054 幀掃描：bd+sub 0x2c 共 4 出現（phase2/proxy 各鏡像 2 幀）：

| t | on-wire segment（byte-exact） | stateID | count | payload |
|---|---|---|---|---|
| 1005.052 | `bd000c020000002c0c000009000000` | 12 | **00** | `09000000`（4B） |
| 1255.926 | `bd000c020000002c93000058020000` | 147 | **00** | `58020000`（4B） |

兩幀 payloadLen=4 ✓、stateID>0 ✓、**count=00 照出街**——證實 ORIG 無 count guard，Go `count<=0→nil` 係真缺口（張力收窄為缺口）。

## 3. Caller 逐個判定（base 001205e 實查）

⑱ report 稱「6 caller」，base 實查只有 **5 個 live call site**（全 `BuildAvatarStateAdd(e.WireEID, 1, 1, nil, 0, 0, 0)`）：

| caller | 檔:行 | 實參 | ORIG 對應路徑 | 判定 |
|---|---|---|---|---|
| pushAttribState | server_sync.go:940 | stateID=1,count=1,payload=nil(0B),kind=0 | ORIG 無此符號偽代碼（sig-inferred 名）；ORIG-equivalent 呼叫 payloadLen=0 → rsi guard → nil | **正確不送**（兩種 guard 讀法下皆 nil，零行為差） |
| pushStateAdd | server_sync.go:1239 | 同上 | 同上 | **正確不送** |
| pushStateAddID | server_sync.go:1251 | 同上 | 同上 | **正確不送** |
| pushCombatHitByState | server_gameplay.go:1849 | 同上 | ORIG pushCombatHitByState 偽代碼＝combat msg 分派（fmt.Sprintf→pushCombatMsg/pushCombatHit），唔經 BuildAvatarStateAdd | **正確不送**（Go 名借用，實為 state 訊息 helper） |
| pushCombatHitByStateFrom | server_gameplay.go:1861 | 同上 | 同上（pushCombatHitByStateFrom 同族） | **正確不送** |

結論：缺口唔喺 caller（kind=0 與 payload=nil 在 ORIG 語義下同樣返 nil），喺 builder guard 放錶——count guard 係 ORIG 無嘅發明，真 traffic 嘅 count=00 幀被 Go 靜默吞咗。

## 4. 微補丁（diff 摘要）

- `builders_a.go` BuildAvatarStateAdd：guard `kind!=2&&kind!=4→nil`＋`count<=0→nil` 改為 `len(payload)!=2&&len(payload)!=4→nil`＋`stateID==0→nil`（ORIG 0x816960 準）；`kind` 參保留（ORIG a6 slot），不再 guard。12 行。
- `golden169_test.go` TestGolden169AvatarStateAdd：舊合成 pin（payload 1B+kind=2——ORIG 會 reject 嘅呼叫形）retired，改釘兩條真golden bd_2c byte-exact（b8 envelope 全幀 hex）＋3 條 guard 反例（payloadLen 0→nil／count=0 照送／stateID 0→nil）。

## 5. golden／重放

- 真golden byte-exact：builder 輸出 `b80100000000bd000c020000002c0c00000900000000000000`／`…2c93000058020000…`，on-wire segment `bd000c…` 逐 byte 含於其中（frames.json t=1005.052/1255.926）✓
- movecap 重放：lines=8399 parsed=8399 badEnvelope=0、opaque=8334、bdDispatch=37、bdUnknownSub=0、ieDispatch=27、unknown=1（0xc1 自體 stat，⑱ baseline 同值）→ **99.9881% ≥ 99.98%**，零退化 ✓

## 6. 測試

- `GOWORK=off go test ./...`（src）：**exit 0**
- `GOWORK=off go test ./...`（tools/probe）：**exit 0**
- schema-check：`schemas=30 roundtrip_ok=20 failed=0 not_run=10`，GATE failed=0，**exit 0**；`reports/w5-20261229/step1_schema_check.log` 覆寫後已 `git checkout --` 還原

## 7. NOT_RUN

- ⑧ A/B（/tmp/int-bin／int-bin2）今晚唔掂（任務明示）
- server live 進程／實機客戶端對照：未跑（離線線）
- pushAttribState/pushStateAdd/pushStateAddID 係 sig-inferred 名，ORIG 是否存在同名同職 helper：wc extract 無該符號偽代碼，未證（唔阻本線結論——兩種語義下行為一致）
- 契約⑯表格 A/B 全量：本線係 builder-level 審計，非客戶端↔dial2 連線問題，收據照貼（見首行）

## 8. 產物

- `reports/avatar-state-audit-20261230/report.md`（本檔）
- branch `proto/avatar-state-audit`（自 001205e），修改 builders_a.go＋golden169_test.go
