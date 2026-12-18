# AOCI Entry — tx2 charlist 0082 characterDetail row wire format

Task I / G13, 2026-12-18. Source: ORIG tw2cluster v1.0.106 live capture (VM,
acct v T10/T11/X1) + zword decompiles (server.sendCharacterListNow @0x962d20,
protocol.BuildCharacterDetail @0x7dfee0, server.AspectFromEquipWith @0x946a92,
store.PhysiqueWithSchoolHex @0x786e60, server.displayWeaponID @0x946c20).
Ingest to 183:3001 aoci_update_entry when the map-platform service is back up
(port refused 2026-12-18 ~21:20 UTC+8).

## Frame: mercury [00][82][len BE16][body], one frame per character

    [entityID u32 LE = 1]   # Account entity (0006 createBasePlayer); NOT the DB row id
    [nameLen u8]
    [name GBK bytes]
    [lv u8]                 # characters.level, clamped 1..255
    [aspect 15B]            # APPEARANCE_INFO — derived from EQUIPMENT, not stored blob
    [physique 9B]           # PHYSIQUE_INFO — stored physique, byte0 forced = school
    [final u8]              # birthBP (NOT birthplace); TW2_CHARLIST_FINAL=0 drops it

Body total = 31 + nameLen. ORIG live examples (acct v):

    T10 lv10 no equip:  01000000 03 543130 0a | 000000000000000000000000000000 | 0802030000803f0003 | 01
    T11 lv66 no equip:  01000000 03 543131 42 | 000000000000000000000000000000 | 0502010000803f0100 | 01
    X1  lv70 equip:     01000000 02 5831 46   | 9d08 9e08 9f08 0000 4404 0000000000 | 0602030000803f0201 | 01

## aspect 15B = AspectFromEquipWith(equipment)

Equipment sorted by item ID DESC (stable). Per item (itemdata catalog):

- type 1 (weapon): displayWeaponID(id) → weapons list.
  After loop: weapons[0] → u16 LE @8; if a 2nd weapon exists AND u16@6 == 0 → it goes @6.
- type 2 (armor), by stype: 2 → u16 LE @0; 4 → u16 LE @4; 5 or 6 → u16 LE @6;
  everything else (0,1,3,7+) → u16 LE @2.
- bytes 10-14 (stars): never written by AspectFromEquipWith — always zero.

X1 equip {part0:2205 stype2, part1:2206 stype1, part3:2207 stype4, part5:1092 type1}
→ aspect = 2205@0, 2206@2, 2207@4, 0@6, 1092@8 = `9d08 9e08 9f08 0000 4404` + `00×5`.

displayWeaponID: weapon_alias.json lookup (absent ship-side → identity);
kind "quiver" swaps when TW2_WEAPON_ALIAS not off (default on);
kind "nosset" (bytes 6e 6f 73 73 65 74) swaps when TW2_WEAPON_ALIAS_ALL on.

## physique 9B = PhysiqueWithSchoolHex(physiqueHex, school)

hex-decode stored physique; empty/invalid → dial2 default
`09 01 00 00 00 80 3f 00 00` (school ROOKIE, male, scale 1.0). Else byte0 := school
(characters.school column), rest verbatim. Layout: school u8, sex u8, face u8,
scale f32 LE, hair u8, hairColor u8.

## Sibling frames in the charlist burst (enableEntities IE 0x08 trigger)

Order: 0082 × N chars → 0081 → 0080(flag=2). NO 0005 (000500 RESET rides C3
select only). ORIG's own 0080/0081 order is non-deterministic (async afterFunc).

    0081: [00][81][0009][eid u32=1][number u8 = charCount][create u8 = 6−charCount][nameLen u8][last name GBK]
    0080: [00][80][0006][status u32=1][flag u8=2][00]

## Go port

src/internal/server/server_login.go: charlistDetailRow / aspectFromEquipCharlist /
displayWeaponIDCharlist / charlistPhysiqueBytes; golden
src/internal/server/charlist_orig_golden_test.go (byte-exact vs ORIG live).