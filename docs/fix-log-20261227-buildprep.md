# fix-log 20261227 — buildprep：5b848b8 staging 編譯與重啟準備（唯讀＋新目錄，未執行重啟）

- 工單：GLM 準備票「從 integration HEAD 5b848b8 編譯 staging 二進位到 bin-stage-5b848b8」
- 執行主機：235（ssh desktop）；工作樹 `/home/vincent/rea-work/tx2-go-re`
- HEAD 驗證：`git rev-parse HEAD` = `5b848b85045dbb8591fc1bc669860b41391d3061` ✅（commit 2026-12-27 18:50:57 +0800）
- 界線：不 push、不合入、不停/不換 running 部署、不重啟、不清鎖；bin/ 未動、追蹤檔未動
  （僅新增本文件與未追蹤目錄 bin-stage-5b848b8/）

## 1. 現況（唯讀觀測）

- running cluster：supervisor `./bin/tw2cluster run --conf conf-test/cluster.ini`，pid **2417255**，
  2026-12-27 13:03:22 啟動（`run/tw2cluster.lock` 內容即 2417255，鎖為活鎖非殘留）。
  子行程 16 個：tw2dbmgr×1、tw2gate×3（space 1/2/3）、tw2map×8（space 1-6,14,16,17）、
  tw2game×1、tw2chat×1、tw2team×1；per-service pid 在 `run/{dbmgr,gate,zone-2,zone-3,map-*,game,chat,team}.pid`。
  觀測 run-id：`run/obs-c7a491e.pid`（13:03 同批）。
- running bin/ 內 2026-12-27 14:20 同批編譯的九支：tw2chat、tw2cluster、tw2ctl、tw2dbmgr、
  tw2game、tw2gate、tw2gm、tw2map、tw2team（其餘 tw2actcode/actcodeq/e2e/mini/native/server 為
  12/21-22 舊檔，不在本次九支範圍）。
- **結論：九支 running binary 皆非對應最新 HEAD 5b848b8。** running bin 編於 14:20，
  其後 14:59（413058b）至 18:50（5b848b8）另有 40+ 個 commit，改動集中在
  `src/internal/server/`（server_sync.go +316、server_stall.go、server_login.go 等，
  61 files / +3877 −358），全部九支都靜態鏈結該 package，故九支 sha256 全部不同。

## 2. staging 編譯（已執行）

口徑：`src/cmd/<name>` 一對一 `go build -o ../bin-stage-5b848b8/<name> ./cmd/<name>`（repo 無
build 腳本/Makefile target 產 bin/，Makefile 的 `build` 僅 `go build ./...` 不落 bin/）。

```
cd /home/vincent/rea-work/tx2-go-re/src
export PATH=/home/vincent/go/bin:$PATH TMPDIR=/home/vincent/tmp-go
for n in tw2chat tw2cluster tw2ctl tw2dbmgr tw2game tw2gate tw2gm tw2map tw2team; do
  go build -o ../bin-stage-5b848b8/$n ./cmd/$n
done
```

- 編譯退出碼：**0**（九支全成功，無 BUILD_FAIL）
- 產物目錄：`/home/vincent/rea-work/tx2-go-re/bin-stage-5b848b8/`（9 支 binary）

## 3. sha256 / size 比對表（stage=HEAD 5b848b8 vs running bin/）

| binary | 判定 | stage sha256(16) | stage size(B) | running sha256(16) | running size(B) |
|---|---|---|---|---|---|
| tw2chat | DIFF | 22c6a783490400c8 | 20,842,761 | f4f19f61359b58d9 | 20,786,874 |
| tw2cluster | DIFF | 96338f54cf211ed2 | 17,939,257 | b841fdef0d3dc424 | 17,734,432 |
| tw2ctl | DIFF | 632675d0be9d2c7a | 18,003,950 | 325dd9fc87e0c3ec | 17,782,315 |
| tw2dbmgr | DIFF | a9a644f14b1adf87 | 26,896,620 | 58269ea96366e69e | 26,680,641 |
| tw2game | DIFF | b51edb730850667a | 20,854,388 | f94fe352d4dcc214 | 20,622,305 |
| tw2gate | DIFF | 0623e06aaf5888a5 | 30,549,618 | 834ec95c23ca07cd | 30,504,170 |
| tw2gm | DIFF | f23c3a76a93b8710 | 27,441,437 | 298daf16b94824e2 | 27,442,221 |
| tw2map | DIFF | 857fa89f4ec27513 | 30,549,910 | 148272fb2756291f | 30,503,358 |
| tw2team | DIFF | 55b664ab65cead1a | 20,804,087 | 140367ec61c5402c | 20,571,596 |

（tw2gm 為唯一 running 略大於 stage 者，其餘八支 stage 較大，符合 14:20 後 +3877 行改動。）

## 4. 重啟 cluster 完整步驟（僅記錄，未執行）

停（用現行 supervisor 自帶命令，勿手 kill、勿手刪鎖）：
1. `./bin/tw2cluster status` 記錄停前各服 alive/pid。
2. `./bin/tw2cluster stop` —— `cmdStopAll`（src/cmd/tw2cluster/loop.go:186）對 per-service
   pid 檔逐一送 SIGTERM；supervisor（loop.go:55 signal handler / loop.go:23-29 lock
   defer unlock）退出時自行釋放 `run/tw2cluster.lock`。
3. 驗停成功：`ps -ef | grep tx2-go-re/bin` 無 tw2* 行程；`run/tw2cluster.lock` 已消失；
   `./bin/tw2cluster status` 全部非 alive。

換 binary（staging → bin/，先留滾回檔）：
4. `cp -a bin bin-pre-5b848b8`（或僅備份九支同名檔為 bin/<name>.pre-5b848b8）。
5. `cp bin-stage-5b848b8/<n> bin/<n>`（九支同名覆蓋；只動九支，不碰 bak-*/舊檔）。

起：
6. `scripts/obs-run.sh <run-id>`（新 run-id，勿沿用 obs-c7a491e；腳本在
   `run/<id>.pid` 或 `run/tw2cluster.lock` 存在時 exit 1 防雙開）。腳本 export 8 個 env
   （TW2_RUN_ID、TW2_FRAMELOG=1、TW2_FRAMELOG_FILE、TW2_FRAMELOG_ECHO=1、TW2_FACTS_FILE、
   TW2_FACTS_B_FILE、TW2_OTEL_ENDPOINT=127.0.0.1:4317、TW2_OTEL_SAMPLING=1）後
   `nohup ./bin/tw2cluster run --conf conf-test/cluster.ini`，pid 寫 `run/<id>.pid`。

驗成功：
7. `./bin/tw2cluster status` 16 服全 alive；`./bin/tw2cluster check`（端口/註冊表/DB 體檢）、
   `./bin/tw2cluster probe`（端點探測）通過。
8. 觀測驗證：`python3 tools/parity_gate.py --run <run-id> && python3 tools/p1_mainline.py --run <run-id>`
   （obs-run.sh 尾行自帶的 verify 命令）；產物 `run/framelog-<id>.log`、`run/facts-<id>.jsonl`、
   `run/facts-ent-<id>.jsonl`、`run/cluster-manual-<id>.log`。

滾回：`stop` → `cp -a bin-pre-5b848b8/<n> bin/<n>`（九支）→ `obs-run.sh <新run-id>`。

## 5. 風險

1. **行為斷層大**：running（~14:20 基準）→ HEAD 之間 40+ commit，涵蓋 shop 0xBC/0xBB/0xD8、
   equip 0x99/cb/cc/cd/e4、0x80/0x82 demux、dialog b3/b4、kobold 0xBD 等主線修復；
   重啟後 parity/census 指標會移動，`tools/golden_census.py` 0x80/0x82 demux 行為已變，
   需以新 run 重算而非沿用舊基準。
2. **tw2gm 是唯一 running 略大於 stage 的檔**（27,442,221 vs 27,441,437）：表示 14:20→HEAD
   之間該 binary 有程式碼淨縮減，換版後其行為差異需另行關注（gm 管理面功能）。
3. **舊 run 產物相容性**：重啟換 run-id 後，`run/parity-gate/`、facts/framelog 舊檔
   屬舊 binary 行為，不可與新 run 混算（session/run 對窗）。
4. **鎖是活鎖**：`run/tw2cluster.lock`=2417255 為現行 supervisor；絕不可手刪，
   只能經 `tw2cluster stop` 正常釋放，否則 obs-run.sh 防雙開會擋新啟動。
5. 編譯僅驗證 build 成功（exit 0），未跑測試/未驗運行；功能驗證屬重啟後驗收範圍。

## 6. 本票變更清單

- 新增：`docs/fix-log-20261227-buildprep.md`（本文件，未追蹤）
- 新增：`bin-stage-5b848b8/`（9 支 binary，未追蹤）
- 未動：`bin/`、追蹤檔、running 行程、鎖。

## 7. 補段 20261227 — staging 重編至新 HEAD 9da78db（bin-stage-5b848b8 作廢）

- 舊 stage 基準 5b848b8 已過期（其後 9da78db 合入 fix/kobold-space），**bin-stage-5b848b8/ 作廢，不得用於重啟**。
- 本節只記錄 staging 重編與 doc 收版；重啟步驟仍以第 4 節為準且**未執行**。
- 新 HEAD：`git rev-parse HEAD` = `9da78db`（Merge fix/kobold-space: kobold hell gate on SpaceID==tpHellSpace, drop dead NPCSpace）。
- 編譯口徑同第 2 節，僅目錄改為 `bin-stage-9da78db/`；九支全成功（無 BUILD_FAIL）。
- 產物目錄：`/home/vincent/rea-work/tx2-go-re/bin-stage-9da78db/`（9 支齊全）。

### 九支 sha256 / size 表（HEAD 9da78db）

| binary | sha256(16) | size(B) |
|---|---|---|
| tw2chat | 18416b02f44aec6a | 20,842,761 |
| tw2cluster | 94cb27a01a460958 | 17,939,257 |
| tw2ctl | 5ca7730ae6a71d9d | 18,003,950 |
| tw2dbmgr | 7c914c48e5ad474c | 26,896,620 |
| tw2game | bb68242bb6311f2a | 20,854,388 |
| tw2gate | b2475632a0f40279 | 30,549,746 |
| tw2gm | 51887072d9963474 | 27,441,437 |
| tw2map | 3983df2d741d826b | 30,549,310 |
| tw2team | 9128c9bffcac568b | 20,804,087 |

- 與 5b848b8 stage 差異：tw2gate 30,549,618→30,549,746、tw2map 30,549,910→30,549,310，
  其餘七支 size 不變但 sha256 全異（kobold-space 改動經 static link 影響九支）。
- 變更：本 doc 由主工作樹未追蹤檔收進 `fix/buildprep` 分支版本；主樹未追蹤副本已刪除避免雙 Source。
