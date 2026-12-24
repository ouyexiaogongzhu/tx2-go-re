# fix-log 2026-12-24 — P2c：ORIG 9c01 15B keepalive 族 golden 對賬（補 round7 殘餘開口）

任務：確認 Go 對 ORIG 9c01 15B keepalive 族（`9c01+key4+ctrA+ctrB+01`，golden 14,464 幀）
的構幀路徑現狀；缺則照 0x9502c0 位形補齊、偏則修，golden 實例逐幀 pin 驗證。
分支：`fix/p2c-keepalive15`（worktree `/tmp/wt-p2c`，基底 `b2f68ab`；主 worktree 未動）。

## 1. 現狀判定

**verdict：Go 已有此族、位形一致，僅從未對 golden-session-1222 對賬 → 主族零改碼。**

- Go 構幀器：`src/internal/server/server_login.go:488` `b8AckFrame(key, ctr, seq)` =
  `[9c 01][key u32 LE][ctr u32 LE][seq u32 LE][01]`，`make([]byte,0,15)`。
- 接線：每個 b801 必 ack（`onB8Channel` → `ackId := sess.B801ChanCtr`（讀舊值）
  → `chanSeqSend` (`:2786`，先送 `b8AckFrame(key, ackId, seq)` 再 `B801ChanCtr++`)）。
  與 ORIG 的「pre-inc 取舊值」語義逐位對齊。
- 計數器同源：AOI/9801 幀亦由 `B801ChanCtr` 取槽（`:2325` nextSeq 閉包、`:2787`），
  即 T2 已證的「同一通道計數器」模型。

## 2. 歸因（ORIG 位形，0x9502c0）

`extract/decompiled/server--__*Server.onBaseAppPacketLocked.c`（JSON stub 內含全量偽代碼，
binary_id be8c7450…，構幀塊）：

```c
if (v86[0x12] != 0) {                      // 封包帶 echo 欄位
    v87 = v86 + 0x14;                      // client echo u32
    *(uint64_t*)(v84 + 0x60) = *v87;       // sess+0x60 = client echo
    v88 = v84 + 0x58;
    v89 = *(uint32_t*)v88;
    *(uint32_t*)v88 = v89 + 1;             // sess+0x58 pre-inc
    v93 = *(uint32_t*)(v84 + 0x34);        // key
    v95 = runtime_makeslice(..., 0xf);     // 15B
    *(uint16_t*)v95 = 0x19c;               // 9c01 LE
    *(uint32_t*)(v95+2)  = v93;            // +2  key
    *(uint32_t*)(v95+6)  = v89;            // +6  舊計數器（pre-inc）
    *(uint32_t*)(v95+0xa)= v91;            // +0xa client echo
    *(uint8_t*)(v95+0xe) = 1;              // +0xe tail 01
    rawSend / rawSendQuiet
}
```

漏對賬的原因：round7 對賬採「<17B 9c ack 兩側排除」規則（pk-72efe989 v2 制定），
15B 族全數落在排除區間 → 14,464 幀從未被逐幀核對。本任務即該排除的補償對賬；
對賬結果支持把該規則縮小為「兩側都有**且形同**才排除，否則列差異」
（本次排除區間內就藏著 3 幀 C2/C3 子型差異，見 §5）。

## 3. 修法（TDD，不改生產碼）

新增 `src/internal/server/keepalive15_golden_test.go`：
- `TestKeepalive15GoldenPinInstances`：golden 抽樣 82 幀（頭 5＋每 200 幀＋尾 5），
  `b8AckFrame(key,ctr,seq)` 逐幀 byte-exact ＋ 反向欄位解碼 round-trip。
- `TestKeepalive15GoldenStreamWindows`：3×25 幀連續窗，用 golden 差分槽帳
  （`slots_between`）重放共享計數器，證明「pre-inc 讀舊值→送幀→++」的算術
  能重製 golden 位元組流，非只靜態位形。
- RED→GREEN 過程：首輪紅（測試自身 2 bug：hex 未 decode、slotsBetween 越界），
  修測試碼後綠；生產碻零改動。

## 4. 數據（golden-session-1222，非 proxy 流 37,104 幀）

| 項目 | 值 |
|---|---|
| 15B 9c01 族 | **14,464** 幀（proxy 鏡像另 14,464，28,928 總計）＝phase1 7,476＋phase2 6,988 |
| key | 單值 `ba853d8a`（14,464/14,464，上下行同 key） |
| tail | 恆 `01`（14,464/14,464） |
| echo 配對 | ack seq == 上行 b801/bc01 尾 u32，**逐一對齊 0..14463（14,464/14,464，wire order）**，零重試、零缺漏 |
| ctr | 0 起、終值 20442；單調 14,463/14,463；模型「每下行通道幀（9c01/9801 命名空間）耗 1 槽、ack 讀 pre-inc 值」在 **14,448/14,463 缺口 deficit=0** |
| 缺口殘差 | 15 個：11 個來自非通道幀（0006/0082/0081/0080/0005/00d7/d6/d3/c1/000f——本就不耗槽，符合模型）；4 個為 AoI 爆發窗 inventory 噪聲（±8 槽：deficit -5/-2/-1 與 +5，frames.json t 只到 ms 的爆發排序所致） |
| 9801 keepalive 10B | 有耗槽證據（193 個乾淨缺口命中）——與 T2「208=9c01 204+9801 4」一致 |
| C2/C3 子型 | golden 3 幀（seq 182/194/195）ack 全為 **plain echo 形**（見 §5） |

## 5. C2/C3 子型開口（本次不修，列主線仲裁）

golden-1222 的 C2 create（`b801 ba853d8a c2 …` seq=182）ack 為
`9c01ba853d8a ba000000 b6000000 01`＝plain echo（slot B=182=seq）；
空白 poll（seq=194/195）亦同。但 Go `b8NameAckFrame`（`server_login.go:507`，
證據＝2026-12-18 live「ProbeChar→name tail 4B」收據）對 C2/C3 送 name-tail 形。
兩個 live 證據互相衝突（12-18 語料 vs 12-22 語料），屬 ORIG 行為分歧判定，
非 P2c 單方面可改；影響面＝C2/C3 ack 3 類帧，主族（b8AckFrame 路徑）不受影響。
→ 開口留給主線：比對 12-18 原始捕獲逐幀後擇一（若 name-tail 形僅在「帶可印 ASCII 名」
的 12-18 帳號成立而 12-22 為 Big5/UTF-16 名，可能兩者皆是、按名编码分流）。

## 6. 環境勘誤與語料還原

- 183 本機的 `~/rea-work/tx2-go-re` 是**陳舊迷你鏡像**（單 commit 0c38454、src untracked、
  無 frames.json/decompiled），正本在 235（b2f68ab，全量 tracked）。初段在 183 誤建
  worktree，已清除重做於 235 `/tmp/wt-p2c`。
- `sniff.log` 不在兩機 repo 內，於 **183:/tmp/sniff.log** 找回（8,147,443B、72,055 行，
  md5 `4941519995eafb02d8d775461fa5dbd7`），已複製到 235
  `capture/golden-session-1222/sniff.log`；frames.json（72,054 幀）235 主 worktree 原樣在。
- 派工單 `b2f68ab` 在 235 存在（=HEAD），在 183 不存在。

## 7. 時間解剖＋壓縮方案

- 壓縮：原 ETA 1.5h｜實際 ~1.6h｜超支主因：派工收據所指路徑在 183 鏡像失效、
  主機判位（183 vs 235）重探＋worktree 重做（~25 min）。
- 時間解剖：環境勘誤 25｜語料還原 5｜ORIG 偽代碼＋Go 現狀 15｜corpus 對賬
  （LE 修正→槽帳模型→C2/C3）30｜TDD pin 兩輪紅綠 15｜全測＋文件＋commit＋知識 15。
- 壓縮方案：frames.json 10MB 一次 scp 到本地分析（免逐欄位 ssh 往返）；單代理批次
  完成（0 額外登入）；知識寫入走 MCP 單條（1 次而非多條 candidate）。

## 8. 引用知識條目

- 支持 pk-0619f1e3（P2b 裁決：15B 族 14,464 幀歸因＋seq 槽位址）——本次逐幀證實。
- 檢討 pk-72efe989 v2（round7 排除規則制定者）——排除區間內有實差異（§5），
  建議縮小為「兩側都有且形同才排除」。
- 一致 pk-11a36d57 v3（byte6 遞增屬 15B 族、勿歸因 AOI）——語料 ctr 槽帳再次證實。
- 新增：cursor-p2c-keepalive15-golden-20261224（本結論，unverified，待主線複核升級）。
