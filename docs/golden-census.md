# golden-census（GP-04 抽取器）

`tools/golden_census.py`：依 W1 規則書 v1（`~/rea-work/tx2/reports/golden-w1-20261226.md` R2/R3/R5/R6/R7）把 `capture/golden-session-1222/analysis/frames.json` 分族成協議家族登記，供 GP-08 寫入 `protocol.json` v2、GP-09/10 獨立重算與機器守門。

## 用法

```bash
# 主正本（capture 在 repo 內，預設路徑）
python3 tools/golden_census.py

# worktree（capture/ 為 untracked 不隨 worktree 帶出，指明正本路徑）
python3 tools/golden_census.py /home/vincent/rea-work/tx2-go-re/capture/golden-session-1222/analysis/frames.json
```

輸出（固定路徑，235 canonical）：

- `/home/vincent/rea-work/tx2/reports/golden-census-families.json` — 119 族（up 36 ＋ down 83），欄位按 R3：`key, dir, count, first_t, last_t, sample_hex, inner_prefix, class, handler, [op], status, evidence`。
- `/home/vincent/rea-work/tx2/reports/golden-w2-census.md` — GP-05 統計（家族計數、class 分佈、上下行前 20 族表）。

前置驗證（不符即非零退出）：frames.json sha256 == `d8c16d73…aa47ad`、總數 72054、up 31087、down 40967、每幀 `len*2 == len(hex)`；產出後再驗家族數 36/83 與幀數守恆。

## 族 key 口徑（R2 與 baseline 的調和）

- 上行：group `(env, len)`，key 字串 `env|inner0|len`（如 `b801|02|31`、`f754|54|8`）。`inner0` 取**樣本幀**的 inner 首 byte：b801/bc01 用 `b8Inner`（framelog.go:336，含長變體剝離），其他 env 取 `pkt[1]`。
- 下行頻道族：`(prefix4, len)`，key 如 `9c01|44`、`9801|10`。
- 下行 `[00][id]` mercury 族：**以 msg-id 為族**（key 形如 `0082`；len 是實例值不是族屬性）。
  **此合併是重現 baseline `families.down=83` 的唯一原則性口徑**：R2 字面 `prefix4|len` 會得 89，差 6 恰為 0008（26/97）、0080（10/22）、0081（23/25）、0082（37/38/47/49）的 len 變體數。已列規則書待修條目，由 Manager 定奪；GP-10 若按字面 R2 重算需以本檔口徑為準。
- `9c01` 非 ack 另加 `op` 欄位＝樣本 `pkt[6]`（framelog.go frameOp 規則；本會話 50 種 op，與 GP-03 D8 一致）。ack 族（`isAck9c01`，恰 15B）`op=""`。
- 10B b801 幀的 inner 恰為 reliable-seq tail：`inner0` 是 seq 低字節不是 op（故 `b801|00|10` 的 00 = 首顆 poll seq=0），class 一律走 `other:onB8Channel`。
- 合併族可能族內含多種 inner0/op（如 `b801|00|10`＝404 顆 seq 掃描 poll、`b801|c0|48`＝2 顆 token＋76 顆 82 開頭幀）：`key` 的 inner0、`op`、`class`、`handler` 取**首顆樣本幀**（與 `sample_hex`/evidence 幀號一致），混合分佈在 W2 report「混合族」表全量披露，逐 inner0/op 細化屬 GP-08。

## class 判別（R3 閉集，照 1b9819c 現行規則）

| class | 判別 | 依據（1b9819c） |
|---|---|---|
| `opaque-ack` | 下行 9c01 恰 15B 且尾 01 | `isAck9c01` framelog.go:355；builder `b8AckFrame` server_login.go:521 |
| `opaque-ack` | 上行 ieRegion 首 byte 02/03/05 或 `bd 00 10`（ack-only，不派發） | `isOpaqueMovementBundle` server_login.go:584（golden：ORIG 對全部 movement 只回 echo） |
| `dispatch:<f>` | 上行 b8 switch：C0→onAccountLogin、C2→onCreateRoleWrapped、C3→onSelectCharWrapped、`07 00 04`→manifestBurstWalk、08→onC2SSubSlot | server_login.go:693 switch、:542、:3426（channel kind 0x08 同路徑註記） |
| `dispatch:<name>` | 下行 mercury id／9c01 內嵌 op 在 `frameNames` 註冊表（spaceData、createEntity、detailedPosition…） | framelog.go:31 `frameNames`（語義名，非函數名；emitter 未逐一定位，handler 留空） |
| `dispatch:<f>` | 下行 9801 恰 10B＝`chan98Frame` 形；下行 a4ff＝loginReply | server_login.go:358、:44/:51 |
| `other:<path>` | 上行 generic b8 路徑（10B poll、無名 inner0 走 IE split）；上行 `0001` startBusiness pkt1 | server_login.go:598 onB8Channel、:221 onBaseAppPacket |
| `unknown` | 無 1b9819c 碼依據（f754 W2RDP 內部心跳、0100/0401、9801|39、非 frameNames 的 00xx/9c01-op） | 閉集禁造標籤 |

`handler` 為提案欄（R5）：已定位者為 `src/internal/server/<file>.go:<行>`（1b9819c 工作樹 grep -n 實測），未定位者空串。

## status 與 evidence

- `status` 全數 `inferred`（R4：單一 golden 來源；晉升 verified 是 Manager＋Qwen4 權責）。
- `evidence` 按 R7：`{"kind":"golden","ref":"capture/.../frames.json:frame<N>","sha256":"d8c16d73686a41b9"}`，`frame<N>` 為樣本幀在 frames.json 的序號（可機器回放驗 sample_hex）。
- 樣本會話單一（golden-session-1222，account v），依 R6 不得推廣至其他會話/帳號。

## 禁則

本工具唯讀 `capture/**` 與源碼；不改 `protocol.json`（GP-08 範圍）、不改 Go 碼、不用我們 server 輸出反推（R6）。
