# T10 Dual-Run Wire Diff — ACTUAL RESULTS (2026-12-17)

原裝 tw2106serverc v1.0.106（Windows VM on 183 KVM, qemu pid 198466, guest SSH
admin@127.0.0.1:10022）同 Go we cluster 32800（TW2_CCP_MODE=orig155）同時行，
probe `t10_capture.py` v2（真實客戶端 varlen wire） drove 同一操作序列：
fresh account login → 0006 createBasePlayer → 0081 charCount → 0082 charDetail
→ 0xC2 create ×2 → 0xC3 select → CCP 0007 → world entry。

## Captures

- ORIG: `origF.txt` 697 frames（account t10origF, gate 32200 on VM 127.0.0.1）
- GO:   `goG7.txt` 46 frames（account t10goG7, gate 32800 on 235）
- 原始服務端 = Go build（tw2map.exe 符號 `tx2/internal/config.*`、`protocol.CreateCharacterIE`）
- ORIG DB copy: `orig_tw2.db`（characters 表 40 欄）

## Per-frame diff table (login→create→CCP chain)

| op | ORIG hex (frame#) | GO hex (frame#) | verdict |
|----|-------------------|-----------------|---------|
| 00ff claim | `00ff00000009 67f4402b 65097995 a5` (004) | `00ff00000009 0dad81fc 0fe8de6a a5` (004) | IDENTICAL (skey/rid per-session) |
| 9801 kind=00 | `9801 65097995 00000000` (005) | `9801 0fe8de6a 00000000` (005) | IDENTICAL |
| 9801 kind=01 | `9801 65097995 01000000` (006) | `9801 0fe8de6a 01000000` (006) | IDENTICAL |
| 9801 kind=02 (startBusiness ack) | `9801 65097995 02000000` (008) | `9801 0fe8de6a 02000000` (008) | IDENTICAL |
| 9c01/03 create ack | `9c01 65097995 03 000000 000001 01` (010) | `9c01 0fe8de6a 03 000000 000001 01` (010) | IDENTICAL |
| 0006 account entity | `00060006 01000000 0200` (011) | same (011) | **BYTE-IDENTICAL** |
| 0080 createOK | `00800012 01000000 02 0c bdc7c9abb4b4bda8b3c9b9a6` (012) | same (012) | **BYTE-IDENTICAL** |
| 0082 charDetail | `00820023 01000000 04 bcd7d2d2 01 00×15 090100000000000080 3f` (013) | same (013) | **BYTE-IDENTICAL** |
| 0081 charCount | `0081000b 01000000 01 05 04 bcd7d2d2` (014) | same (014) | **BYTE-IDENTICAL** |
| 0080 flag=2 | `00800006 01000000 0200` (015) | same (015) | **BYTE-IDENTICAL** |
| 0005 RESET | `000500` (016) | same (016) | **BYTE-IDENTICAL** |
| 0006 player entity | `00060006 02000000 0400` (017) | same (022) | **BYTE-IDENTICAL** (eid=2 ORIG parity) |
| 0008 spaceData 97B | `0008005d ...756e697665727365732f65672f6a6e` (018) | same (023) | **BYTE-IDENTICAL** |
| 0008 Tod 26B | `...70dd8d47 00000041` (019) | `...b1678242 00000041` (024) | IDENTICAL structure; worldTime f32 = real clock (state) |
| 0007 CCP orig155 617B | frame 020 | frame 025 | **BYTE-IDENTICAL — ZERO DIFF (613B body)** |
| 0080 flag=6 | `00800006 01000000 0600` (021) | same (026) | **BYTE-IDENTICAL** |
| create2 ack | `9c01 65097995 00 02 000000 000001 01` (531) | `9c01 0fe8de6a 00 02 000000 000001 01` (032) | IDENTICAL |
| create2 0080 | `00800012 ...角色创建成功` (532) | same (033) | **BYTE-IDENTICAL** |
| select 9c01/98 ack | `9c01 65097995 98 02 0000 b1fbb6a1 01` (688) | same (037) | IDENTICAL |
| select e5/e6 ×3 | `9c01<sk> e5 00 08 02 000000 {3,4,5}000000 {665,668,671}0000 b1fbb6a1 01` 26B (689/692/695) | same structure 26B, entID base=2 (038/041/044) | IDENTICAL structure; entID base state-dependent (ORIG 665 = entity counter continuation, GO 2 = player eid) |
| select e6 n values | 6,8,10 (690/693/696) | 6,8,10 (039/042/045) | IDENTICAL |
| 9801 9b/9e/a1 | `9801<sk> 9b/9e/a1 020000` (691/694/697) | same (040/043/046) | IDENTICAL |

## CCP orig155 617B decode (ORIG live lv1 school9 = ground truth)

frame = [00 07][BE16 0265][body 613B]; body = header 32B + attr 155B + namelen+name 5B + tail 421B.

- header: `01000000 00000000` spaceID=1 veh=0 + pos 6×f32 (1582.0, 1.0, -302.0, 0,0,0)
- attr[0:2] = level BE u16 (`0001` lv1 / `0046` lv70 golden)
- attr RUN2 vitals = u16pair(0, hp)/u16pair(0, mp) → lv1 school9: 0x005c0000/0x00f00000 (92/240)
- attr FIX 2B `0000` + RUN2 [0,0] + FIX 5B `00 0000803f`
- attr RUN3 = lv1 school9 (330,48),(0,3),0 | golden lv70 school0 (339,50),(0,3),0
- attr RUN0 es + RUN6 skills = lv1 school9 starter (3,3)(6,4)(4,6)(3,0)(6,6)(0,8) | golden lv70 (5,5)(10,7)(7,10)(3,0)(15,11)(2,8)
- attr FIX4 = `00 00 06 00` lv1 / `00 00 0a 00` lv70
- attr RUN10 = lv1 cnt6 [0,0,u16pair(0,3),0,0,u16pair(24,0)] + 28 zeros | lv70 cnt10 same vals + 12 zeros; ff marker lands @141 either way
- tail @0..15 zeros, @16=00, @17..25 physique 9B verbatim (school-first `09 01 00 [scale f32] [hair] [hc]`), @26..31 zeros, @32..33 load u16 (120 lv1 / 200 lv70), @34=01, @35..71 zeros, @72=01, @73..98 `06 00`×13 lv1 (`0a 00`×13 lv70), @99..102 hp u32 LE, @103..106 mp u32 LE, @107..120 14 zeros, @121..124 u32 2, @125..133 9 zeros, @134..137 u32 2, @138..143 pickleInt0, @144..149 pickleInt0, @150..157 8 zeros, @158..164 emptyDict, @165..174 10 zeros, @175..181 emptyDict, @182..193 12 zeros, @194..200 emptyDict, @201..216 16 zeros, @217..220 u32 6 row count, @221..382 6×27B pickle skill rows (0,0), @383..389 emptyDict, @390..393 u32 4, @394..420 27 zeros.

## Divergences (categorized)

### (a) Go bugs — FIXED (commit 641256b)
1. 0xC2/0xC3 varlen BE16 skip — Go read the BE16 high byte 0x00 as nameLen → 21B garbage name, corrupted 0082/0081, select lookup failure (角色不存在).
2. 0080 createOK — mercury [00][80] envelope + 简体 角色创建成功 12B GBK (was bare 0x80 + 繁體 創建成功 8B).
3. 0081 create byte 3→5 (ORIG live).
4. 0082 look15 all-zero (removed 2196/2197/2198/1089 starter seeding), physique verbatim, final=raw birthplace byte.
5. startBusiness auth flow — single 9801 kind=02 ack; post-claim 9801 00/01 pushes; account entity+charlist deferred to first create; immediate auto world-entry.
6. create2 — light 9c01/00 sub=02 ack + 0080 only (no charlist re-push).
7. select in-world — 9c01/98 name ack + 3×(e5,e6,9801 9b/9e/a1); e5/e6 +3 zero bytes (ORIG 26B).
8. player wire eid — dedicated playerEidSeq (account=1, player=2 ORIG parity); avatarIDAlloc scan polluted by monster eids 2..408 → player got 409.
9. CCP orig155 — level BE marker, vitals u16pair(0,hp), RUN3/RUN6/FIX4/RUN10 lv1 school9 values, tail physique/load/0600×13/hp/mp/14-zeros/u32-2 layout, dropped stale SeedChar constants.
10. hpSchools[9]={1.0,1.0} — ORIG MaxHP(9,1)=92, MaxSP(9,1)=240 (default 0.9/1.3 gave 83/0).

### (b) State-dependent (not bugs)
- Tod worldTime f32: real clock (ORIG 0x478ddd70 vs GO 0x428267b1 at capture time).
- e5/e6 entID base: ORIG 665 (entity counter continuation after ~660 AoI entities) vs GO 2 (player eid). Structure + n values identical.
- 9801 94/97 pre-select pushes (ORIG 683/686): AoI activity artifacts before select; GO has no equivalent pre-select state.

### (c) Structural AoI divergence (OPEN — new problem)
- ORIG NPC visibility = 9c01 channel storm (~500 frames: 0x33 detailedPosition 44B, 0xed shapeshift 30B, 0x0c attr 21B, 0x0a avatarUpdate 51B) AFTER the CCP frame.
- GO = 5× b801/0x06 createEntity 44-46B frames BEFORE the player entity, then partial 9c01.
- NPC eid spaces differ (ORIG 665+, GO 271+). Frame classes exist on both sides; ordering + b801-vs-9c01 choice diverges.

## Method (reproduce)

1. VM: `ssh -p 10022 admin@127.0.0.1`; original cluster auto-runs (tw2cluster run, gate 32200/baseApp 32201).
2. 235: we cluster `bin/tw2cluster run --conf conf-test/cluster-we.ini --ports conf-test/ports-we.xml` (gate 32800, TW2_CCP_MODE=orig155 in cluster-we.ini [env]).
3. `python3 t10_capture.py <tag> <acct> <gate> [base]` from each host (probe binds 127.0.0.1).
4. Diff: skey/rid-normalized frame compare; CCP = raw 613B body diff.

## Evidence

- ORIG captures: origF.txt (697 frames), orig_tw2.db (characters: 甲乙 id=10 lv1 school9 hp6 sp12 pp1 birthplace=63 physique=090100000000000080; 丙丁 id=11; T8 lv1 school9 hp92 sp240 physique=0902000000803f0300; SeedChar lv70 school0 hp119 sp374).
- GO captures: goG2..goG7.txt (iteration history; goG7 = final converged).
- Commit: ccp-wire 641256b.
