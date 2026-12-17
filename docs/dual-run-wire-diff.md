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
---

# 2026-12-18 real-client b801 channel + charlist converge (ORIG live VM capture)

Vincent real-client test 2026-12-18 00:28 (tw2.exe @ 192.168.100.183:48421 →
235:32200): login a1→a4 OK, baseAppLogin OK, then client sent
`08 d3d3d3d3d3d3d3d3 01000000` (×3, b801-wrapped) + b801 ctr storm (53×,
incrementing seq) and froze at 创建角色 → 與服務器斷開 → relogin loop.
Go had NO handler for the b801 reliable channel: the 19B frame died in
ParseBaseAppPacketWith as `flags 0xd3 unsupported`, the 10B frames died as
`unknown IE 0x00`, zero 9c01 acks ever left the server.

## Method

`tools/probe_orig_replay.py` (in VM, guest python 3.11) replays the EXACT
tw2.exe frame sequence — a1 (163B byte-identical to the log capture, acct v /
machine E50622C4D7558), 0401 keepalive, baseAppLogin (rid 0x5d86),
[00 01 key] startBusiness ×2, b801 ctr=0 empty bundle, 19B enableEntities
`08 d3*8 seq=1`, 0401, b801 ctr=1..12 @65ms, C2 create, C3 select — against
ORIG (VM 127.0.0.1:32200/32201, tw2cluster.exe v1.0.106) and Go (235:32200).
Captures: `capture/orig-live-20261218/{orig_replay,go_replay2,go_replay3}.log`.

## ORIG ground truth (live capture, account v, 3 chars T10/T11/X1)

| client frame | ORIG response |
|---|---|
| a1 | a4ff 40B (identical shape to Go) |
| `040100000001` (6B, login socket) | **SILENT** |
| baseAppLogin 20B | `00ff` claim + ONE `9801 key 00 000000` (not 00+01) |
| `[00 01 key]` startBusiness | **SILENT** (ORIG onBaseApp 0x876780: body[1]==1 → return) |
| b801 ctr=0 (10B empty bundle) | `9c01 key 01 000000 00000000 01` ack FIRST, then `0006 0006 01000000 0200` account entity |
| b801 `08 d3*8 seq=1` (19B enableEntities) | `9c01 ieId=02 seq=1` ack + `9801 key 03 000000` + **charlist burst**: 0082 rows `[eid=1][nameLen][name GBK][lv][aspect15][physique9][final=01]`, 0081 `[eid=1][number=3][create=3][nameLen][last]`, 0080 flag=2 |
| b801 ctr=1..12 (10B retries) | one `9c01 ieId=04..0f seq=ctr` ack EACH (channel counter continues; trailing u32 = StripTail seq tail, NOT an IE) |
| C2 create | `9c01 key ctr 000000 <name tail 4B> 01` + 0080 (ORIG errored on probe's trailer-less C2: 角色创建失败 name truncated — real client sends rest 9B) |
| C3 select | same name ack + `000500` RESET + 9801 0x13/0x14 (world entry async; probe window too short to see it) |

Key decodes:
- `08 d3d3d3d3d3d3d3d3` = **enableEntities** (C2S msg id 0x08, FIXED 8B body;
  old-dial tx2_handle_b8.py: msg id lives at d[6], client pads body with d3).
  NOT a mercury kind/flags pair — Go's ParseBaseAppPacketWith read d3 as
  flags and rejected `flags&2`.
- b801 transport: `[b8][01][SessionKey u32 LE][msg/IEs][seq u32 LE]`; the
  trailing u32 is the client's OWN reliable send-ring seq (old-dial B8RR:
  unacked seq 0 pins slot 0 of the 256-entry ring → retransmit forever →
  Nub::send fail at seq 256 → 斷線 relogin loop).
- ORIG ParseBaseAppPacketWith (0x7e19a0): flags-tail==1 && len>=6 →
  Error="channel", RequestID=u32@data[2:6] (the key), IEs=SplitIEsWith;
  onBaseApp (0x876780) then runs onServerIE per IE. `[00 01 key]` (body[1]==1)
  is dropped silently; `body[0]&0x80==0` → onServerIE(ieId=body[1],
  len=ror16(u16@body[2]), body@body+4).
- 0081 create byte: ORIG live=3 with 3 chars, golden origF=5 with 1 char →
  create = 6 − charCount (free slots; dial2 CC_CAN_CREATE=3 ship-proven).

## Go fixes (commit this section)

1. `onB8Channel` (server_login.go): full b801/bc01 channel handler —
   key bind, 15B long-variant strip (K2 retries only), trailing-seq tail,
   IE split (G10 `[02 00]` header skipped), per-frame `9c01` ack
   `[9c 01][key][ctr][00 00 00][seq LE][01]` with per-session channel
   counter (matches ORIG 01,02,04..0f,11,12), first frame → 0006 account
   entity AFTER the ack, enableEntities IE 0x08 → 9c01 + 9801 kind=ctr +
   charlist burst (0082/0081/0080(2)/0005 via sendCharacterListNow),
   C0/C2/C3 → name-tail ack + existing handlers.
2. `040100000001` on login socket: silent (server_core.go handleDatagram
   a1-gate; was duplicate a4ff reqID=0).
3. startBusiness `[00 01 key]`: silent (was 9801 kind=02).
4. baseAppLogin claim: ONE 9801 kind=00 (was 00+01).
5. 0081 create byte = 6−charCount (was fixed 5).
6. Cold select: `000500` RESET before world-entry bundle (ORIG live).
7. Create path: single 9c01 name ack (onB8Channel); removed duplicate
   chan9cAck from onCreateRoleWrapped.

## Verification (probe vs ORIG, same sequence)

- acct v (2 chars): a4/00ff/9801(00)/silent-sb/9c01(01)+0006/9c01(02)+
  9801(03)+0082×2+0081(number=2,create=4)+0080(2)+0005, storm 12× 9c01
  ieId=04..0f seq-echo, C2 name-ack+"Char"+0080, C3 name-ack+0005+world
  entry (0006 player eid=2, 0008×2, 0007 CCP 622B, 0080(6), 9c01 world IEs).
- fresh acct vcap2: empty charlist 0081 `[00][06][00]` (create=6) → C2 →
  auto world-entry → C3 light-switch (9802 + e5/e6/9801×3).
- Remaining known deltas vs ORIG: 0080 createOK frame shape (Go
  loginReplyFrame(1,2) 22B vs ORIG 56B GBK 角色创建失败/success text —
  ORIG probe C2 was trailer-less so its success frame unobserved); ORIG's
  async 9801 kind=0x10/0x11/0x13/0x14 phantom pushes (AoI/timing artifacts).

## Reproduce

```
# VM (ORIG): sshpass -p vincent ssh -p 10022 admin@127.0.0.1
cd C:\Users\admin && python probe_orig_replay.py 127.0.0.1 32200 vprobe
# Go: same from VM against 192.168.100.235, or from 235:
python3 tools/probe_orig_replay.py 127.0.0.1 32200 vprobe
# fresh-account variant: PROBE_A1=<hex with acct patched @0x0b> python probe_orig_replay.py ...
```---

# 2026-12-18 Task E: AoI NPC entry wire = ORIG 9c01 channel storm (commit f54265b)

## Golden decode — origF storm structure (capture/t10/t10_origF.txt)

ORIG world entry (CCP 0007 fr020) streams 664 9c01 channel frames after:

| fr | class | len | content |
|----|-------|-----|---------|
| 022 | 9c01/0x33 | 44 | player detailedPosition: [u32 eid=2][6xf32 pos/hdr][u32 seq=4][u24 0][01][01] |
| 023 | 9c01/0xed | 30 | player shapeshift, static body `000c020000000200000000000000050000000000000101` |
| 024+ | 9c01/0x0c | 21 | attr row: [u32 tag(eid)][u8 a][u16 seq][u16 x][u16 y][00][01][01]; a=0x0a+i for 0x20/0x30/0x40 families, 0 for 0x11/0x21 |
| 028+ | 9c01/0x0a | 43-67 | avatarUpdate: [00][b1=bodylen-11][u32 eid][u16 u6][3xf32 pos][u32 u20][00][runs][u16 seq][00x5 01 01] |
| 196+ | 9c01/0x33 | 44 | mover pass: monsters (0x11) + 0x21 NPCs, heading hz!=0 |

**Channel seq**: 0-based index of the frame in the session 9c01/9801 stream.
origF: 3x 9801 auth + 1x 9c01 create-ack precede -> first storm frame seq=4.
0x0c/0x0a carry u16 (wraps mod 256), 0x33 carries u32. Verified 656/664
exact (8 adjacent-transposition artifacts in ORIGs own send order).

**0x0a appearance run shapes** (region between [00] marker and seq):
- A16 (eid fam 0x11 monsters u6=0x61, 0x30 u6=0x13): `[u16 rid][01][N][blob N][02][00]`
- B8 (fam 0x20 NPCs u6=0x77): `[N][blob N][01][00]`
- C (fam 0x21 NPCs u6=0x7a): `[N1][blob N1][01][N2][blob N2][02][X][00]`
- u20 = u32 LE, hi16 = per-entity variant id, lo16 = 0.

**Space-wide**: ORIG 0x33 entities span 0-4043u from birthplace (median
1650u) — world entry streams the WHOLE space, not the 150u AoI radius.

## Go rework (f54265b)

- `protocol/aoi_storm.go`: BuildChanDetailedPosition / BuildChanShapeshift /
  BuildChanAttrRow / BuildChanAvatarUpdate + ChanAvRunA/B/C.
- `aoi_storm_golden_test.go`: 9 byte-exact golden cases vs origF — ALL PASS.
- autoEnterAfterCreate: player 0x33+0xed, then space-wide NPC batches of 4
  (0x0c block + 0x0a block), then 0x33 mover pass (monsters + 0x21).
  Session `AoiChanSeq`; `chanSeqSend` counts every 9c01/9801 frame.
- aoiEnter: pre-CCP b801/0x06 NPC createEntity burst suppressed on first
  entry (PreEntryDone false); re-entry/teleport keeps b801 path.

## Probe verification (goE4, t10_capture vs 235:32200 orig155)

| metric | ORIG origF | GO goE4 |
|--------|-----------|---------|
| 0x33 | 204 | 373 (1 player + 372 monsters) |
| 0xed | 1 | 1 |
| 0x0c | 223 | 423 (51 NPC 0x20 + 372 monster 0x11) |
| 0x0a | 223 | 423 |
| pre-CCP b801/0x06 NPC | 0 | 0 (was 5x in goG7) |
| seq continuity | 656/664 | 1222/1222 (gate.log) |
| chan frames total | 664 | 1222 |

Count delta = Go space-1 data density (372 spawned monsters + 66 npcdata
rows, 5 within birthplace) vs ORIG ~223 visible entities — wire structure
identical, entity population is a data-spawn issue (G12 spawned_*.json),
not a wire issue.

## Remaining known deltas

- seq base: Go storm starts seq=2 (1x 9801 kind=00 + 1x 9c01 create-ack);
  origF miniclient flow had 3x 9801 (kind 00/01/02). The 2026-12-18
  real-client ORIG capture shows startBusiness silent + single 9801 kind=00
  — Go matches the real-client flow; origFs extra 9801 pushes are
  miniclient-flow artifacts (pk-95805232).
- 0x21/0x30/0x40 NPC families: Go npcdata rows all classify as 0x20
  (AppearanceHex set) or monsters 0x11; ORIG had distinct 0x21 (u6=0x7a,
  run C), 0x30 (u6=0x13), 0x40 (u6=0x2a) populations. Builder supports all;
  server classification needs npcdata EntityType->family mapping (future).
- Probe UDP capture truncates the 1222-frame burst (rcvbuf); full storm
  verified via gate.log hex (TW2_LOG_HEX=1).