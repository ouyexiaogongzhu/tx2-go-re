# fix-log 2026-12-28 部署殘留舊組件二進制（三案修復未生效）

## 邏輯（根因／修法）

### 症狀
Vincent 實機驗證（session 00:57–01:02，新 run obs-07fb8da）：三案（①無法接任務／②NPC 無反饋／⑤重登回出生點）全部未解決。

### 根因
2026-12-28 00:53 的部署只重建了 `bin/tw2cluster`（supervisor）。`conf-test/cluster.ini` 以 `exe = bin/tw2gate|tw2map|tw2game|tw2chat|tw2dbmgr|tw2team` 將各組件 spawn 為**獨立進程**；這些組件二進制仍是 Dec 27 22:52（修復前 4682427 時代） Builds。客戶端互動路徑（login／quest accept／NPC dialog／persistRoleData／b801 clientInterface 發幀）全部在 **gate** 組件內（日誌前綴 `[gate]`、framelog `mode=gate发`）→ 三案修復代碼（8058a8b／440e951／b2daf4d）雖然已在 tree 上，執行的進程卻係舊代碼。

### 修法
1. 重建全部七個二進制（tw2cluster/chat/dbmgr/game/gate/map/team，01:07–01:08）。
2. SIGTERM 舊 run（pid 77424）→ `scripts/obs-run.sh obs-07fb8da-r2`（新 pid 113235）。
3. 驗證：全部組件 manifest `git_commit=07fb8da66ae7643c583b9c3ed98cebdad1fa32a6`（全 40 位）、build_id 一致、零 ERROR、UDP 32200/32201 綁定。

### 教訓（部署檢查單）
- 「重建＋重啟」必須覆蓋 cluster.ini 列出嘅**所有** `exe=` 組件，逐一核對各組件進程manifest，唔可以只驗 supervisor。
- `scripts/e2e.sh` 已有「源碼新過二進制→自動重建服務集」邏輯；手動部署唔好繞過呢個標準。
- manifest 綠色＋端口綠＋零錯誤 ≠ 正確二進制喺跑——本次全部綠住但係舊代碼。

## 數據（證據）

### 舊 run（obs-07fb8da，pid 77424）wire 證據 — `run/framelog-obs-07fb8da.log`
- 00:57:42.423–425 quest accept 下行：`op=0x9c01/0xf1` 30B ＋ **`op=0x9c01/0x52` 55B** ＋ **`op=0x9c01/0x59` 43B`**
  → 440e951 後應係 0xbd（sub 0x5d）且無 0x59；wire 上仍係修復前序列（同 12-27 舊證據 30/55/43B 完全一致）。
- 00:57:58 b3 dialog tx ×20 幀、每幀 131B，hex 頭 `b3 00 71 04 20 00 00 87 00 00 00` — 無 `60 00 21 00` param（8058a8b 嘅 `npcDialogParam1222` 未生效）。
- 二進制 mtime：`tw2cluster` Dec 28 00:53 vs `tw2gate/tw2game/tw2map/tw2chat/tw2dbmgr` **Dec 27 22:52**。
- `ps --ppid 77424`：子進程 exe → `bin/tw2gate --space 1` 等舊檔。
- 服务端業務日誌確係行到（`npc dialog: place=135 role="王得力" … src=dialog.sqlite` ×8、`quest accept: q=1301 total=1`）→ 舊代碼處理咗請求，只係發舊形幀。

### 新 run（obs-07fb8da-r2，pid 113235）部署證據
- 七個二進制重建於 01:07–01:08（`go build ./cmd/<c>`，HEAD 07fb8da）。
- 全部組件 manifest：`git_commit=07fb8da66ae…32a6` 全 40 位、`build_id=36f9570215fb`、零 ERROR、ports 2/2。
- in-process 冒煙（`tw2e2e -inprocess`）：入世界流程 16 PASS（login/AOI/physique/shapeshift 原形確認）；bot 無 quest/dialog 步驟，呢兩案嘅 wire 級確認待 Vincent 重測 framelog。

### 未驗證項
- ①②③ 三案 Vincent 重測：**NOT_RUN**（等重測後查 `run/framelog-obs-07fb8da-r2.log` 應見 0xbd／b3 帶 `60 00 21 00`／重登位置正確）。
- ⑤ keepaliveScan／leaveStaleAccountEntry 喺新 binary 嘅實際觸發：NOT_RUN（同上待重測）。