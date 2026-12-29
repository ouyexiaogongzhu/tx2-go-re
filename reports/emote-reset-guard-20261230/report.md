# Lane 56 emote-reset-guard — Go pushEmote (0,0) 復位包抑制（2026-12-30）

```
CF gate: emote-reset-guard count=1 opposing=false（pk-9efdc525；矛盾檢查：ORIG pushEmote
         偽代碼 (0,0) 分支自回推確實唔存在 → 通過，郁手）
branch : proto/emote-reset-guard @ c0722e4f2612c1c845723c7dfc643eafd32e6bc5
台帳   : pk-9efdc525（53：ORIG pushEmote (0,0) 零推送 vs Go 照推 F0(1,0)＝parity 缺口＋R469 崩潰候選）
         ＋pk-f433e370（㊺ emote 位形＋心跳客端源）
facts  : ORIG pushEmote 0xa7c480 偽代碼（契约⑮）＋ParseDoEmote 0xa7b800；
         Go server_sync.go:969-981（pushEmote）、:483-490（onDoEmote）
TW2-RE-SWEEP: findings=81 via=contextforge kinds=address,format,key,patch,proto,struct
OLD-DIAL-REF: /home/vincent/rea-work/tx2/server-emu/bin/tx2_wire.py:478 MUX 欄序註釋
```

## 1. 根因

- ORIG pushEmote（0xa7c480）對 `(id,target)==(0,0)` 復位/心跳包，在部署預設
  （TW2_EMOTE_RESET_SELF/TW2_EMOTE_RESET 均 unset）下**零推送**：
  - 自回推分支（偽碼 :76）：`v17=1` → 跳過 BuildEmoteProperty+rawSend，只出
    0xd5487f log「本人复位包 ⇒ 不推（R469 UAF 嫌疑）」；
  - 廣播分支（偽碼 :165）：`v54=0` 收件人 → 跳過 worldValuesExcluding，只出
    0xd5690b log「对端复位包 ⇒ 只回推本人、不广播（R433）」。
- Go（c0722e4）onDoEmote 不解 body、pushEmote 無條件 `rawSend F0(1,0)` 給本人
  —即對每個 (0,0) 心跳照推＝parity 缺口＋R469 崩潰候選（客端收到會 stopAction，
  正常跑動高頻觸發 → UAF 崩潰嫌疑）。
- 矛盾檢查（任務前提）：直讀 0xa7c480 偽代碼確認 (0,0)＋unset 自回推**確實唔存在**
  （`v17` 路徑不觸及 BuildEmoteProperty），唔係「讀錯行」→ 照任務修正。

## 2. 修法（±25 行，ponytail 最小 diff）

- `src/internal/server/server_sync.go`（+22/−3）：
  - `onDoEmote`（:484）：照 ORIG ParseDoEmote 0xa7b800 解 body —
    `[count][pickle ints]`，`protocol.DecodePickleInts(body[1:1+count])`，
    `(id,target)=(ints[0],ints[1])`；parse 失敗＝ORIG error path（log＋唔推）。
  - `pushEmote(e, id, target)`：加 (0,0) 特判 — 零推送（唔自回推、唔廣播），
    註釋引 R469。**唔加 env 開關**（部署全 unset，YAGNI）。
- 有名 emote（id≥101）路徑零掂：照舊 `F0(1,0)` 自回推（golden169 回歸參照）。
- protocol.json 唔掂；BuildEmotePropertyF0（builders_a.go:135）零改動。
- 新測試 `src/internal/server/emote_reset_guard_test.go`（4 case）：
  heartbeat 用 corpus 真實幀 bytes（frames.tsv bd 0x83 心跳
  `0a 8002 4b00 4b00 86 7101 2e`＝pickle tuple (0,0)）。

## 3. 數據

單測（`go test -run 'TestOnDoEmote|TestPushEmote'`）：**4/4 PASS**
- TestOnDoEmoteHeartbeatZeroPush：corpus 心跳幀 → AvatarUpdates=0（零推送）✓
- TestOnDoEmoteNamedEmoteStillPushes：(101,0) → F0 照推 ✓
- TestPushEmoteResetPairZeroPush／TestPushEmoteNamedKeepsF0Form：直呼雙向 ✓

corpus 心跳幀普查（py 掃描，pickle 解碼）：movecap frames.tsv **298/8399** 幀、
golden-b801-up.tsv **790/28928** 幀全部係 bd-0x83 (0,0) 心跳 → 修正後全部零推送，
有名 emote 幀 corpus 0 幀（行為零變化面）。

四閘：

| 閘 | 指令 | exit | 結果 |
|----|------|------|------|
| go test src | `cd src && GOWORK=off go test ./...` | **0** | 25 ok packages，0 FAIL |
| go test probe | `cd tools/probe && GOWORK=off go test ./...` | **0** | ok |
| schema-check | `python3 tools/probe/orig_prober.py schema-check` | **0** | `schemas=30 roundtrip_ok=20 failed=0 not_run=10`；tracked log 已 `git checkout --` 還原 |
| movecap 重放 | `go test -run TestMovecapReplayOpRecognition`（frames.tsv） | PASS | `8399/8399 parsed, badEnvelope=0`；buckets opaque=8334 bd=36 unknownSub=1 short=0 ie=27 unknown=1＝㊞ 交付值逐項一致，**零退化** |
| golden 重放 | 同上（golden-b801-up.tsv，wt-aoi 唯讀複製入本樹 untracked） | PASS | `28928/28928 parsed, badEnvelope=0`；buckets opaque=28688 ie=238 unknown=2＝㊞ 交付值逐項一致 |

## 4. NOT_RUN

- 客端實機重放（51 live A/B 佔用中，唔掂 VM）：抑制效果只有單測＋corpus 普查佐證。
- R469/R433所指崩潰 case 追溯（唔開新掃）。
- TW2_EMOTE_RESET/RESET_SELF 設值行為（任務明確唔加 env 開關）。
- 有名 emote 真實 (id≥101) 上行幀 corpus 無樣本；測試用合成 body。

## 5. 時間解剖＋壓縮

壓縮：30 分 → 20 分｜依據：實測 ㊸ 414s 同規模；本線單函數特判。
實耗：worktree＋gate＋ORIG 偽碼矛盾檢查 8 分｜body 形取證（0xa7b800＋corpus 掃描）5 分｜
patch＋單測 5 分｜四閘＋report＋commit 5 分。
壓縮偵察：知識庫＝pk-9efdc525/pk-f433e370 已有全部位形｜網上＝無需（零新依賴，採用）。

## 6. 台帳引用

- pk-9efdc525 → 無矛盾；本線落地其「Go 補 (0,0) 抑制」後續項（eev report §6 NOT_RUN 第 2 條）。
- pk-f433e370 → 無矛盾；心跳客端源定案（C2S 幀）不受影響，本線只斷 S→C 回推。
- 契約⑮：證據全出自 tw2server.exe 偽代碼（0xa7c480/0xa7b800）＋Go 源碼行；
  未用 1.9.1／14.4.1／dial 源碼。
