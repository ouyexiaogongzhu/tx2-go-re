# attrstream SUPPLEMENT — R.2 corpus prebuild (2026-12-20)

產物：`data/wire/attrstream_table.json`（dataID 1..78 共 78 行；provenance 逐欄標註）。

## 完整度

- 有源行（identity 精確 + width 可解，fixed 或 variable）：**66 / 78**
- 缺源行（**12**）：`17, 22, 29, 32, 34, 36, 42, 44, 73, 74, 76, 78`
- 其中 variable（有源、寬度隨內容）：25 行；fixed 已釘寬：42 行；offset 連續可算：僅前 1 行（id1 lv 之後 id2 ctype 是 array，鏈即斷）。

## 缺源行逐項（待決定是否開 Ghidra @0x7cf780，本輪未開）

- id 17 `effect` EFFECT_INFO — width 無 dump 出處
- id 22 `aspect` APPEARANCE_INFO — width 無 dump 出處
- id 29 `cityOwnerDBID` DB_ID — width 無 dump 出處
- id 32 `clan` CLAN_PERSON_INFO — width 無 dump 出處
- id 34 `teamDBID` STAMP — width 無 dump 出處
- id 36 `attrib` ATTRIBUTE_INFO — ATTRIBUTE_INFO ambiguous: 13xUINT16 => 24B dedup / 26B per dump double-read (dump-claim:cursor-ccp-positional-prefix-20261122)
- id 42 `pk_flag` opaque — width 無 dump 出處
- id 44 `monster_souls` MONSTER_SOUL_INFO — width 無 dump 出處
- id 73 `swim` opaque — width 無 dump 出處
- id 74 `sitz` opaque — width 無 dump 出處
- id 76 `signal` DWORD — width 無 dump 出處
- id 78 `formulas` <of DWORD> —  id not exact (wire_id_upper=101, needs bit-packed payload path)

## 錨點（cross-check 用）

- 10B blob（verified）：dump-claim:bw-cellprop-positional-blob-20261122 (verified): blob=01016400000064000000 => lv(1B)+isAlive(1B)+hp(4B)+sp(4B) — corroborates rows 1/35/37/38 widths.
- 71B 前綴（unverified）：dump-claim:cursor-ccp-positional-prefix-20261122 (unverified): prefix 0..16 fixed fields = 71B, lv at offset 1; pinning rows 17/22/23/32 widths is prerequisite for anything past id 16.
- PHYSIQUE_INFO 9B 來自 tx2-go-re physique9.json（tx2-runtime ORIG-verified，非 dump），已單獨標 provenance。

## dump 限制（重要）

bwcks_kb_dump_20261126.sql.gz **不含 property_data 表本身**（0 條 CREATE TABLE、6 處文字提及全在 claims）。行身份來源是 `~/rea-work/tx2/exports/property_map.json`（948 行），由 dump claim `property-id-map`（re_findings #205, verified）與 `defprops-property-map-primary-20261112`（verified）背書為與 bwcks.property_data 同內容。provenance 據此標 `property_data`。

## mapping hypothesis（未驗證，勿 pin）

client `buildAttrItems`@0x7cf780 產 0x4e=78 行 {Name,Width,Data}；78 == Avatar dataID 上限 78 只是巧合級假設。現有 `src/internal/protocol/attrstream.go` 的 attrRowNames/attrWidthFor 是早期猜測（註解自相矛盾：comment 寫 hp/mp/sp 2B、code 給 4B），本表供 S1/S4 對照，ORIG 驗證前不得 pin。對 src 唯讀，本輪未改。

## provenance 規則

- identity：`property_data`（經 property_map.json，dump claim 背書）
- width：`dump-claim:<slug>(<status>)` 或 `BW builtin scalar` 或 `tx2-runtime:…`（非 dump，單獨標）
- variable：型別語意可判（array/string/pickle），width_bytes=null
