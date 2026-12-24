# wire-spec-migration — P4 golden169 Tier1 Build* 幀形數據化

任務：p2b-wave2 / P4（2026-12-24）。
分支：`feat/p4-wire-spec`（自 `feat/wire-shape-gate` tip ed4c34a 切出；因該分支已被
`/tmp/wt-gate` 工作樹佔用 checkout，隔離作業以子分支進行，收尾可 ff 併回）。
工作樹：`/tmp/wt-p4`。

## 背景

`golden169_test.go` + `golden169b_test.go` 以 hex 字串 byte-exact 鎖定 97 個 `Build*`
符號引用，但幀形知識只存在測試代碼。本波把 Tier1（login→charlist→create→world
主幹）的 23 個 builder 函數 / 25 個 golden 鎖定形遷為 `data/wire/build_*.json`
欄位級 spec（模板照 `aoi_9801_chanpush.json`：spec_version / frame /
canonical_reason / fields[offset,type,provenance,source] / orig_samples[hex,decoded,
provenance,sources]），並擴展 `wire_spec_test.go` 資料驅動逐欄位驗證。
**golden 測試零修改**（byte-exact 地面真值保留在測試層）。

## 遷移清單（20 spec / 23 builder / 27 orig_samples / 97 fields）

| spec | builder | envelope | msgID | zword 位址 | fields |
|---|---|---|---|---|---|
| build_login_status | BuildLoginStatus | CI | 0x80 | 0x7dd1a0 (framing) | 4 |
| build_character_count | BuildCharacterCount | CI | 0x81 | 0x7dfe92 | 6 |
| build_character_detail | BuildCharacterDetail | CI | 0x82 | 0x7e0174 | 8 |
| build_create_entity | BuildCreateEntity | CI | 0x0a | 0x7df244 | 7 |
| build_create_base_player | BuildCreateBasePlayer | CI | 0x06 | 0x7dda88 | 2 |
| build_enter_aoi | BuildEnterAoI | fixed | 0x0C | 0x7deaf2 | 2 |
| build_enter_aoi_on_vehicle | BuildEnterAoIOnVehicle | fixed | 0x0e | 0x7debd0 | 3 |
| build_leave_aoi | BuildLeaveAoI | fixed | 0x0F | g_1726128 (R87) | 1 |
| build_leave_aoi_batch | BuildLeaveAoIBatch | CI | 0x82 | 0x7dd6c4 | 2 |
| build_space_data | BuildSpaceData | CI | 0x08 | 0x7df82a | 7 |
| build_space_data_tod | BuildSpaceDataTod | CI | 0x08 | 0x7df980 | 7 |
| build_space_data_remove_entry | BuildSpaceDataRemoveEntry | CI | 0x08 | 0x7df8c6 | 3 |
| build_server_time | BuildServerTime | CI | 0x5b | 0x7f2048 | 3 |
| build_cell_player_header_v | BuildCellPlayerHeaderV | CI | 0x07 | 0x7dfb73/0x800e53 | 9 |
| build_update_entity | BuildUpdateEntity | CI | 0x12 | 0x7df46f | 3 |
| build_forced_position | BuildForcedPosition ×2形 | fixed＋CI-nolen | 0x34 | 0x7dd857/0x7feb37 | 9 |
| build_detailed_position | BuildDetailedPosition | fixed | 0x33 | 0x7feb80 | 7 |
| build_avatar_update_rel | BuildAvatarUpdateRel | fixed | 0x13 | 0x805a83 | 6 |
| build_client_interface | BuildClientInterface＋Fixed ×3形 | envelope 本體 | — | 0x7dd1a0/0x7dd4f2 | 6 |
| build_entity_client_method | EntityClientMethod＋Sub＋EntityProperty ×3形 | CI | 0x93/0x56/0xdb | 0x7e2850/0x7e2a07/0x7e02c1 | 2 |

排除（已有 spec 涵蓋或非本波 Tier1）：charlist wireids（charlist_wireids.json）、
CCP 0007 attrstream（ccp_attr_*.json）、physique（physique9.json）、AOI 9801/9c01/b801
（aoi_*.json）、C2 建角（char_create_c2.json）。長尾（stall/dak/npc/quest/tagged/combat
家族）留待同模板擴充。

## 覆蓋前後對比

| 項目 | 前 | 後 |
|---|---|---|
| data/wire declarative spec | 10 | 30（+20 build_*） |
| 欄位級 Build* 幀形 spec | 0 | 20 |
| wire_spec_test.go test 函數 | 9 | 11（+2） |
| golden169/169b 測試 | byte-exact 鎖定 | 零修改，另被 spec 逐欄位鏡像 |

新增測試：
- `TestBuildSpecFieldLevelLocked`：每 case 三重鎖 — ① builder 輸出 == orig_sample
  hex（byte-exact）② 每欄位依 spec type/offset decode == spec documented decoded 值
  ③ fields+decoded reassemble == 幀位元組。
- `TestBuildSpecMigrationInventory`：build_*.json 全部綁定 builder case（無孤兒資料）、
  數量防護 15..20。

## provenance 政策

- fields / orig_samples 全部 `tx2-decompile`；hex 由
  `tools/wire_shapes/gen_build_specs.py` 程序化收割自 golden169 測試（零轉錄風險）。
- source 鏈：`extract/decompiled/protocol--Build*.c`（zword 位址）＋ golden169
  live-builder captures（2026-12-17，field-verified against decompile，golden169
  header 記載）。`extract/` 為 gitignored，引用路徑相對主 checkout
  `~/rea-work/tx2-go-re`。
- v2.4 檢疫（`TestWireSpecDirQuarantine`）擴及全部 30 spec，通過。

## 驗證證據（2026-12-24，/tmp/wt-p4）

- `go test ./src/internal/protocol/ -run 'TestBuildSpec|TestWireSpecDirQuarantine'`
  → PASS。
- `go test ./src/...` 全套件：僅 2 個**分支既有紅**（與改動前基線完全一致，無新紅）：
  1. `TestCheckBoatsLoopBodyGolden`（任務書已知）；
  2. `TestRawSendWireGateSmoke` — 根因分支狀態：形庫 commit a6324a5
     （golden_shapes.json＋gen 腳本）**不是** feat/wire-shape-gate（ed4c34a）的祖先，
     `wiregate.go:158` 在乾淨 checkout 載入不到 `data/wire/golden_shapes.json`。
     非本波引入。
- gofmt：wire_spec_test.go clean。

## 數據化過程抓出的手寫錯誤（欄位級驗證的價值）

1. `build_leave_aoi_batch` eids decoded hex 誤重複 count 段 → 測試紅燈修正。
2. `build_space_data` w/h/tod 與 `build_space_data_tod` x/y 一度誤判 BE →
   實為 u16LE（golden bytes 4000/6400/c800）。
3. `build_space_data` entries 16×u32 誤以 BE 數字編碼 → 改 LE。

## 後續

- 長尾家族（stall/dak/npc/quest/tagged/combat，~70 符號）同模板擴充：gen 腳本加
  spec 定義 + `buildSpecCases` 加一行。
- `feat/p4-wire-spec` 以 ff 併回 `feat/wire-shape-gate`（/tmp/wt-gate 釋放後）。
- golden_shapes.json（P3 形庫）宜補進 feat/wire-shape-gate（cherry-pick a6324a5
  的檔案），否則 WireGate enforce 在乾淨 checkout 必紅。
