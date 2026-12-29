# fix-log-20261227-bind2 — own-player bind（0x491533 crash）根因與最小修

Branch: `fix/entry-bind2`（base b00ef91，worktree tx2-go-re-wt-bind2）
Build: VM tw2-vm.exe md5 76b31ae4100e1ed28d165c9b7cbdaa27（/home/vincent/rea-work/tx2/crash-20261227/）
CF gate: bindtrace count=0 opposing=false（無前例）

## 1. 靜態鏈（本 build r2 地址）

- 崩潴點：`0x49152d mov eax,[esi+0x1ddc]` → `0x491533 mov ecx,[eax+0x10]`（eax=0）。
  唯一非零寫入 `[esi+0x1ddc]` 的函數＝bind `0x490b90`（唯一 caller `0x483270`）。
- bind 條件：record+0x21 == 1（`0x490bc8 cmp ebx,1`）才走 copy path；其他值走
  `0x4013e0` select 重試 path，不綁。
- pump `0x483190`（唯一 caller `0x446903`，每幀跑）：this+8 flag + this+0x28 + record
  （this+4，來自 `0x49c780` getter）+0x20 byte ≠ 0 才取 record → bind。
- **record+0x21 的寫入點＝`0x48eb90` LoginReplyHandler::handleMessage**
  （字串 "LoginReplyHandler::handleMessage: Got reply of unexpected size (%d)" 可證）：
  `0x48ebad mov byte [edi+0x21],al`——al 是 **0x82 characterDetail stream 的第一個
  byte**（＝entityID u32 LE 的低位 byte）。==1 才繼續讀 0x14 bytes payload；
  <0x14 → "unexpected size" → +0x21=2。
- record+0x21 其他寫入：timeout `0x48c0f0` 設 +0x20=1、+0x21=2（error 字串 0x8b1328）；
  BaseApp 連線失敗 `0x48e429` 設 +0x21=2（NAT/firewall 字串 0x8b1350）。ctor `0x48ea80`
  設 +0x21=0。**==1 只來自 0x48eb90 的成功 reply。**
- 0x82 body 首 4B＝entityID u32 LE；G13（pk-0a51c41a）已證 ORIG rows 全帶 eid=1——
  即 `[0x21]=1 ⇔ eid==1 的 0x82 row`。G13 的 eid=3/4 bug 同源印證。

## 2. golden vs obs 對比（create vs select 流）

- golden-1222（frames.json）：#1205 up **C2 create**（`b801ba853d8a c2 0016 0c
  "顶顶顶顶地方" + appearance + seq`）→ #1208 down **0x80 22B**（`01 000000 02 0c
  "角色创建成功"`）→ #1218 down **0x82 47B**（eid=1 + 0x0c name + lv 01 + aspect 15B 零
  + physique `09 02 01 00 00 80 3f 00 02` + final 01）→ #1220 down 0x81 23B →
  1.1s 後入口 burst（#1305-#1313）。客戶端 bind 成功。
- obs-b00ef91 sid=46961（framelog）：n=76 up **C3 select**（name G2P678625F）
  → **只有 9c01 ack**；n=110 起直接入口 burst。**0x80(1)/0x82/0x81 三幀全缺**。
  C2 create 路徑（onCreateRoleWrapped）本來就有送 0x82（server_login.go:4102/4127），
  C3 select 路徑（selectCharacterImpl）沒有。
- 時序吻合：C3 無 reply → 客戶端 Mercury timeout（0x48c0f0）→ record[0x21]=2 →
  pump 取件 → bind 跳過 → 45 秒後第一個 own-avatar client method（0xa6 npc dialog，
  n=1539）在 0x491533 崩。入世 45 秒、0x02 移動、AoI 全正常——皆不依賴 binding。

## 3. 已排除

- 幀形假說：入口 burst 五幀與 golden #1305-#1313 逐 byte 一致（前份 fix-log 已證）。
- 假說 (b)「bind 後被 teardown 0x490670/0x4908f0 清」：teardown callers
  （0x48317c/0x4834c1/0x4908d1/0x490910/0x49142e/0x49147b/0x491db9）都在 socket 關閉
  /leave/dispatch 清理路徑；obs 客戶端 45 秒內無離世/換角 uplink，無觸發點。
- 0x49c780 getter 本身：單例 0xa752f0 讀取，不產生狀態。

## 4. 修（最小，服務端一行）

`src/internal/server/server_login.go` selectCharacterImpl 尾端、autoEnterAfterCreate
之前補：
```go
s.rawSend(sess, mercFrame(0x82, charlistDetailRowFinal(c, byte(c.Birthplace))))
```
與 create 路徑同 builder（eid=1 row，byte-family 與 golden #1218 一致）。
不動 protocol.json、不動 golden、不動客戶端、不動現行 run。

## 5. 測試

- 新增 `src/internal/server/bind2_select_detail_row_test.go`
  `TestC3SelectEmits82DetailRowBeforeEntry`：C3 select（ProbeChar）→ 必須在 0005 入世
  burst 前出現 0x82 row（`b[1]==0x82`、body 首 byte=0x01、body ≥21B）。
  修前 RED（0.77s FAIL，與 obs 證據一致）→ 修後 GREEN。
- 回歸：`go test ./...`（wt-bind2 @ 本修）唯一 FAIL＝`TestCheckBoatsLoopBodyGolden`，
  在乾淨 b00ef91 主 worktree 同樣 FAIL——既有基線失敗，非本次引入。
- 未測：真實 VM 客戶端重放（需跑 cluster 驗證 sid 不再崩——未授權不動現行 run，
  留給驗收）。

## 6. 回滾

```bash
cd /home/vincent/rea-work/tx2-go-re-wt-bind2 && git revert <commit>   # 或
git checkout b00ef91 -- src/internal/server/server_login.go
```

## 7. 風險

- select 0x82 的 0x14-byte payload 內容以 charlist row 填充（aspect 全零／starter
  physique）；bind 只吃前 20 bytes 並以客戶端自有 ip/port 覆寫前 8 bytes
  （0x48ec27 `mov [ebx],edx; mov [ebx+4],eax`），語義風險低。
- c3DedupeSuppress poll guard 未動：空白 poll 不會重複送 row。
- 0x80(status=1)/0x81 兩幀未補（golden create 流有、select 流無 ORIG 樣本；
  bind 靜態鏈不依賴）——如驗收發現 UI 異常再補。
