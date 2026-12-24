#!/usr/bin/env python3
"""gen_build_specs.py — P4 wire-spec migration: generate data/wire/build_*.json
field-level specs for the Tier1 Build* frame shapes locked by golden169_test.go
/ golden169b_test.go.

Golden hexes are harvested programmatically from the golden test files (zero
transcription risk); field layouts/provenance derived from the zword decompile
addresses documented in the test comments + the golden fixture bytes.

Usage: gen_build_specs.py <repo-root>
"""
import json, os, re, sys

ROOT = sys.argv[1]
OUT = os.path.join(ROOT, "data", "wire")
PROTO = os.path.join(ROOT, "src", "internal", "protocol")

# ---------------------------------------------------------------- harvest
hexmap = {}
for rel in ("src/internal/protocol/golden169_test.go",
            "src/internal/protocol/golden169b_test.go"):
    txt = open(os.path.join(ROOT, rel), encoding="utf-8").read()
    for m in re.finditer(r'goldenHex\(t,\s*\w+,\s*"([0-9a-fA-F]+)",\s*"([^"]+)"\)', txt):
        hx, name = m.group(1).lower(), m.group(2)
        if name in hexmap and hexmap[name] != hx:
            sys.exit(f"FATAL: conflicting golden hex for {name}")
        hexmap[name] = hx

CAP_NOTE = ("golden hex captured from live Go builders 2026-12-17 (wd worktree), "
            "field-verified against zword decompiles per golden169 test headers")

def decomp_path(builder):
    """Return repo-relative .c path if the gitignored extract file exists."""
    p = os.path.join(ROOT, "extract", "decompiled", f"protocol--{builder}.c")
    if os.path.isfile(p):
        return f"extract/decompiled/protocol--{builder}.c"
    return None

def sample_sources(builder, addr, testfunc):
    s = []
    d = decomp_path(builder)
    if d:
        s.append(f"{d} (zword {addr})")
    s.append(f"src/internal/protocol/golden169_test.go {testfunc} golden hex — {CAP_NOTE}")
    return s

def F(name, typ, off, note, source):
    return {"name": name, "type": typ, "offset": off,
            "provenance": "tx2-decompile", "source": source, "note": note}

def spec_dict(frame, desc, canonical_reason, body_layout, builder, goloc,
              addr, testfunc, fields, samples):
    d = {
        "spec_version": 1,
        "frame": frame,
        "desc": desc,
        "canonical": True,
        "status": "canonical",
        "canonical_reason": canonical_reason,
        "provenance_policy": ("v2.4 quarantine: bytes from golden169 live-builder "
                              "captures field-verified against zword decompiles "
                              "(tagged tx2-decompile); ORIG runtime parity for "
                              "these shapes carried by golden169 tests + WireGate "
                              "golden_shapes.json."),
        "body_layout": body_layout,
        "fields": fields,
        "orig_samples": samples,
        "embeddings": [{
            "frame": frame,
            "builder": builder,
            "location": goloc,
            "tail_offset": 0,
            "body_offset_formula": "full body (spec fields are body-relative)",
            "provenance": "tx2-decompile",
            "note": f"golden169-locked builder; zword {addr}; bound in wire_spec_test.go buildSpecCases",
        }],
    }
    return d

def mk_sample(hexname, desc, decoded, builder, addr, testfunc):
    return {
        "hex": hexmap[hexname],
        "desc": desc,
        "decoded": decoded,
        "provenance": "tx2-decompile",
        "sources": sample_sources(builder, addr, testfunc),
    }

specs = []

# ---------------------------------------------------------------- Tier1 login/charlist
SRC_LS = "; ".join(sample_sources("BuildLoginStatus", "0x7dd1a0 (ClientInterface framing)", "TestGolden169BLoginStatus"))
specs.append(spec_dict(
    "build_login_status",
    "login status push: BuildClientInterface(0xffffff80) -> msgID 0x80; body [status u32le][flag u8][total_len u8 = strlen+6][server string].",
    "golden169 byte-exact: TestGolden169BLoginStatus locks builder output; framing per BuildClientInterface zword 0x7dd1a0 (login.go comment).",
    "CI envelope [b8 01][a5 u32][msgID 80][len BE16][body][a6]; body var len via string",
    "BuildLoginStatus", "src/internal/protocol/login.go",
    "0x7dd1a0", "TestGolden169BLoginStatus",
    [
        F("status", "u32le", 0, "login status code", SRC_LS),
        F("flag", "u8", 4, "status flag (golden arg 2)", SRC_LS),
        F("total_len", "u8", 5, "strlen+6 per login.go", SRC_LS),
        F("server_string", "var_bytes", 6, "server address string, wire bytes", SRC_LS),
    ],
    [mk_sample("LoginStatus", "status=1 flag=2 server 10.0.0.1",
               {"status": 1, "flag": 2, "total_len": 14, "server_string": "31302e302e302e31"},
               "BuildLoginStatus", "0x7dd1a0", "TestGolden169BLoginStatus")],
))

SRC_CC = "; ".join(sample_sources("BuildCharacterCount", "0x7dfe92", "TestGolden169CharacterCount"))
specs.append(spec_dict(
    "build_character_count",
    "charlist count row: msgID 0x81; body [count u32le][sex u8][race u8][classIdx u8][nameLen u8][GBK name].",
    "golden169 byte-exact: TestGolden169CharacterCount locks builder output; zword 0x7dfe92.",
    "CI envelope [b8 01][a5 u32][msgID 81][len BE16][body][a6]; body var len via name",
    "BuildCharacterCount", "src/internal/protocol/builders_b.go",
    "0x7dfe92", "TestGolden169CharacterCount",
    [
        F("count", "u32le", 0, "charlist count", SRC_CC),
        F("sex", "u8", 4, "sex", SRC_CC),
        F("race", "u8", 5, "race", SRC_CC),
        F("class_idx", "u8", 6, "class index", SRC_CC),
        F("name_len", "u8", 7, "GBK name byte length", SRC_CC),
        F("name_gbk", "var_bytes", 8, "GBK name wire bytes (golden: 劍俠)", SRC_CC),
    ],
    [mk_sample("CharacterCount", "count=1 sex=1 race=3 class=4 name 劍俠",
               {"count": 1, "sex": 1, "race": 3, "class_idx": 4, "name_len": 4,
                "name_gbk": "84a68262"},
               "BuildCharacterCount", "0x7dfe92", "TestGolden169CharacterCount")],
))

SRC_CD = "; ".join(sample_sources("BuildCharacterDetail", "0x7e0174", "TestGolden169CharacterDetail"))
specs.append(spec_dict(
    "build_character_detail",
    "charlist detail row: msgID 0x82; body [charID u32le][sex u8][GBK name<=0x19][face u8][look 25B][x u16le][extra 10B][flag u8]; golden body 48B (name 4B).",
    "golden169 byte-exact: TestGolden169CharacterDetail locks builder output; zword 0x7e0174.",
    "CI envelope [b8 01][a5 u32][msgID 82][len BE16][body][a6]; name varlen shifts later offsets (offsets below valid for golden 4B name)",
    "BuildCharacterDetail", "src/internal/protocol/builders_b.go",
    "0x7e0174", "TestGolden169CharacterDetail",
    [
        F("char_id", "u32le", 0, "character id (golden 0x1234)", SRC_CD),
        F("sex", "u8", 4, "sex", SRC_CD),
        F("name_gbk", "var_bytes", 5, "GBK name wire bytes (golden 劍俠, len 4; <=0x19)", SRC_CD),
        F("face", "u8", 9, "face id", SRC_CD),
        F("look", "raw", 10, "25B look blob", SRC_CD),
        F("x", "u16le", 35, "x coord (golden 0x0102)", SRC_CD),
        F("extra", "raw", 37, "10B extra blob", SRC_CD),
        F("flag", "u8", 47, "flag (golden 0xff)", SRC_CD),
    ],
    [mk_sample("CharacterDetail", "charID 0x1234 sex1 劍俠 face9 look 010203.. x 0x0102 flag ff",
               {"char_id": 4660, "sex": 1, "name_gbk": "84a68262", "face": 9,
                "look": "010203" + "00" * 22, "x": 258,
                "extra": "09080700000000000000", "flag": 255},
               "BuildCharacterDetail", "0x7e0174", "TestGolden169CharacterDetail")],
))

# ---------------------------------------------------------------- Tier1 world entry
SRC_CE = "; ".join(sample_sources("BuildCreateEntity", "0x7df244", "TestGolden169CreateEntity"))
specs.append(spec_dict(
    "build_create_entity",
    "createEntity mercury frame msgID 0x0a: body [eid u32le][typeID u16le][3xf32 pos][3x AngleToInt8][payload].",
    "golden169 byte-exact: TestGolden169CreateEntity locks builder output; zword 0x7df244 (mercury 0x0a ciID create_entity; ⑯ createEntity 0x0A).",
    "CI envelope [b8 01][a5 u32][msgID 0a][len BE16][body][a6]",
    "BuildCreateEntity", "src/internal/protocol/builders_b.go",
    "0x7df244", "TestGolden169CreateEntity",
    [
        F("eid", "u32le", 0, "entity id", SRC_CE),
        F("type_id", "u16le", 4, "entity type id", SRC_CE),
        F("pos_x", "f32le", 6, "position x", SRC_CE),
        F("pos_y", "f32le", 10, "position y", SRC_CE),
        F("pos_z", "f32le", 14, "position z", SRC_CE),
        F("angles_raw", "raw", 18, "yaw/pitch/roll AngleToInt8 3B", SRC_CE),
        F("payload", "var_bytes", 21, "entity payload tail", SRC_CE),
    ],
    [mk_sample("CreateEntity", "eid7 type4 pos 1.5/2.5/3.5 payload aabb",
               {"eid": 7, "type_id": 4, "pos_x": 1.5, "pos_y": 2.5, "pos_z": 3.5,
                "angles_raw": "000000", "payload": "aabb"},
               "BuildCreateEntity", "0x7df244", "TestGolden169CreateEntity")],
))

SRC_CBP = "; ".join(sample_sources("BuildCreateBasePlayer", "0x7dda88", "TestGolden169CreateBasePlayer"))
specs.append(spec_dict(
    "build_create_base_player",
    "createBasePlayer msgID 6: body [playerID u32le][race u16le] (6B). Old-dial m1 adds typeid+account keyname (varlen) — zword body is the 6-byte pair; binary wins.",
    "golden169 byte-exact: TestGolden169CreateBasePlayer locks builder output; zword 0x7dda88.",
    "CI envelope [b8 01][a5 u32][msgID 06][len BE16][body][a6]",
    "BuildCreateBasePlayer", "src/internal/protocol/builders_b.go",
    "0x7dda88", "TestGolden169CreateBasePlayer",
    [
        F("player_id", "u32le", 0, "player id", SRC_CBP),
        F("race", "u16le", 4, "race", SRC_CBP),
    ],
    [mk_sample("CreateBasePlayer", "player 1 race 2",
               {"player_id": 1, "race": 2},
               "BuildCreateBasePlayer", "0x7dda88", "TestGolden169CreateBasePlayer")],
))

SRC_EA = "; ".join(sample_sources("BuildEnterAoI", "0x7deaf2", "TestGolden169EnterAoI"))
specs.append(spec_dict(
    "build_enter_aoi",
    "enterAoi fixed frame msgID 0x0C (a5<=0 default g_1726118): body [eid u32le][flag u8]. a5==0 must never yield msgID 0 — [00 00] downlink = C0000005 crash class (pk-df05c962).",
    "golden169 byte-exact: TestGolden169EnterAoI locks builder output; zword 0x7deaf2; old dial tx2_wire ENTER_AOI_ID 0x0C (⑯ alias 0x0C).",
    "fixed envelope [00][msgID][body]",
    "BuildEnterAoI", "src/internal/protocol/builders_a.go",
    "0x7deaf2", "TestGolden169EnterAoI",
    [
        F("eid", "u32le", 0, "entity id entering AoI", SRC_EA),
        F("flag", "u8", 4, "2nd builder arg (golden 0xff; zword 0x7deaf2)", SRC_EA),
    ],
    [mk_sample("EnterAoI", "eid7 flag ff",
               {"eid": 7, "flag": 255},
               "BuildEnterAoI", "0x7deaf2", "TestGolden169EnterAoI")],
))

SRC_EAV = "; ".join(sample_sources("BuildEnterAoIOnVehicle", "0x7debd0", "TestGolden169EnterAoIOnVehicle"))
specs.append(spec_dict(
    "build_enter_aoi_on_vehicle",
    "enterAoiOnVehicle fixed frame msgID 0x0e: body [eid u32le][vehicleID u16le][seat u8]. Old dial used vehicle u32+alias u8 — zword u16+u8 wins.",
    "golden169 byte-exact: TestGolden169EnterAoIOnVehicle locks builder output; zword 0x7debd0.",
    "fixed envelope [00][msgID][body]",
    "BuildEnterAoIOnVehicle", "src/internal/protocol/builders_a.go",
    "0x7debd0", "TestGolden169EnterAoIOnVehicle",
    [
        F("eid", "u32le", 0, "entity id", SRC_EAV),
        F("vehicle_id", "u16le", 4, "vehicle entity id", SRC_EAV),
        F("seat", "u8", 6, "seat (golden 0xff)", SRC_EAV),
    ],
    [mk_sample("EnterAoIOnVehicle", "eid7 vehicle9 seat ff",
               {"eid": 7, "vehicle_id": 9, "seat": 255},
               "BuildEnterAoIOnVehicle", "0x7debd0", "TestGolden169EnterAoIOnVehicle")],
))

SRC_LA = "; ".join(sample_sources("BuildLeaveAoI", "0x7deaf2 family / R87 verdict g_1726128", "TestGolden169LeaveAoI"))
specs.append(spec_dict(
    "build_leave_aoi",
    "leaveAoi fixed frame msgID 0x0F (glob.leaveAoIDef g_1726128): body [eid u32le].",
    "golden169 byte-exact: TestGolden169LeaveAoI locks builder output; R87 verdict msgID 0x0F.",
    "fixed envelope [00][msgID][body]",
    "BuildLeaveAoI", "src/internal/protocol/builders_a.go",
    "0x0F (g_1726128)", "TestGolden169LeaveAoI",
    [
        F("eid", "u32le", 0, "entity id leaving AoI", SRC_LA),
    ],
    [mk_sample("LeaveAoI", "eid7",
               {"eid": 7},
               "BuildLeaveAoI", "0x0F (g_1726128)", "TestGolden169LeaveAoI")],
))

SRC_LAB = "; ".join(sample_sources("BuildLeaveAoIBatch", "0x7dd6c4", "TestGolden169LeaveAoIBatch"))
specs.append(spec_dict(
    "build_leave_aoi_batch",
    "leaveAoiBatch CI frame msgID 0x82: body [count u32le][eid u32le xN].",
    "golden169 byte-exact: TestGolden169LeaveAoIBatch locks builder output; zword 0x7dd6c4.",
    "CI envelope [b8 01][a5 u32][msgID 82][len BE16][body][a6]; eid table varlen N=count",
    "BuildLeaveAoIBatch", "src/internal/protocol/builders_a.go",
    "0x7dd6c4", "TestGolden169LeaveAoIBatch",
    [
        F("count", "u32le", 0, "eid count", SRC_LAB),
        F("eids", "var_bytes", 4, "eid u32le table xN", SRC_LAB),
    ],
    [mk_sample("LeaveAoIBatch", "eids 3,4,5",
               {"count": 3, "eids": "030000000400000005000000"},
               "BuildLeaveAoIBatch", "0x7dd6c4", "TestGolden169LeaveAoIBatch")],
))

entries_hex = "".join(f"{i:02x}000000" for i in range(1, 17))  # 16x u32 LE
SRC_SD = "; ".join(sample_sources("BuildSpaceData", "0x7df82a", "TestGolden169SpaceData"))
specs.append(spec_dict(
    "build_space_data",
    "spaceData CI frame msgID 0x08: body [spaceID u32le][flags u32le][w u16be][h u16be][tod u16be][16x u32le entries][name raw]. Golden name bytes e6b19fe58d97 = UTF-8 江南 (builder passes Go string through; test comment labels it GBK — wire bytes win).",
    "golden169 byte-exact: TestGolden169SpaceData locks builder output; zword 0x7df82a (⑯ spaceData 0x08).",
    "CI envelope [b8 01][a5 u32][msgID 08][len BE16][body][a6]; name varlen tail",
    "BuildSpaceData", "src/internal/protocol/builders_b.go",
    "0x7df82a", "TestGolden169SpaceData",
    [
        F("space_id", "u32le", 0, "space id", SRC_SD),
        F("flags", "u32le", 4, "flags", SRC_SD),
        F("w", "u16le", 8, "map width (LE per golden)", SRC_SD),
        F("h", "u16le", 10, "map height (LE per golden)", SRC_SD),
        F("tod", "u16le", 12, "time-of-day (LE per golden)", SRC_SD),
        F("entries", "var_bytes", 14, "16x u32le entry table", SRC_SD),
        F("name", "var_bytes", 78, "space name raw bytes (golden UTF-8 江南)", SRC_SD),
    ],
    [mk_sample("SpaceData", "space9 64x64 tod12 entries 1..16 name 江南",
               {"space_id": 9, "flags": 0, "w": 64, "h": 64, "tod": 12,
                "entries": entries_hex, "name": "e6b19fe58d97"},
               "BuildSpaceData", "0x7df82a", "TestGolden169SpaceData")],
))

SRC_SDT = "; ".join(sample_sources("BuildSpaceDataTod", "0x7df980", "TestGolden169SpaceDataTod"))
specs.append(spec_dict(
    "build_space_data_tod",
    "spaceData tod variant CI frame msgID 0x08: body [spaceID u32le][flags u32le][x u16be][y u16be][0 u16][tod1 f32le][tod2 f32le] (22B).",
    "golden169 byte-exact: TestGolden169SpaceDataTod locks builder output; zword 0x7df980.",
    "CI envelope [b8 01][a5 u32][msgID 08][len BE16][body][a6]",
    "BuildSpaceDataTod", "src/internal/protocol/builders_b.go",
    "0x7df980", "TestGolden169SpaceDataTod",
    [
        F("space_id", "u32le", 0, "space id", SRC_SDT),
        F("flags", "u32le", 4, "flags", SRC_SDT),
        F("x", "u16le", 8, "x coord (LE per golden)", SRC_SDT),
        F("y", "u16le", 10, "y coord (LE per golden)", SRC_SDT),
        F("pad_zero", "u16le", 12, "zero pad u16", SRC_SDT),
        F("tod1", "f32le", 14, "time-of-day 1", SRC_SDT),
        F("tod2", "f32le", 18, "time-of-day 2", SRC_SDT),
    ],
    [mk_sample("SpaceDataTod", "space9 x100 y200 tod 0.5/1.5",
               {"space_id": 9, "flags": 0, "x": 100, "y": 200, "pad_zero": 0,
                "tod1": 0.5, "tod2": 1.5},
               "BuildSpaceDataTod", "0x7df980", "TestGolden169SpaceDataTod")],
))

SRC_SDR = "; ".join(sample_sources("BuildSpaceDataRemoveEntry", "0x7df8c6", "TestGolden169SpaceDataRemoveEntry"))
specs.append(spec_dict(
    "build_space_data_remove_entry",
    "spaceData remove-entry CI frame msgID 0x08: body [spaceID u32le][entryID u32le][0xffff u16] (10B).",
    "golden169 byte-exact: TestGolden169SpaceDataRemoveEntry locks builder output; zword 0x7df8c6.",
    "CI envelope [b8 01][a5 u32][msgID 08][len BE16][body][a6]",
    "BuildSpaceDataRemoveEntry", "src/internal/protocol/builders_b.go",
    "0x7df8c6", "TestGolden169SpaceDataRemoveEntry",
    [
        F("space_id", "u32le", 0, "space id", SRC_SDR),
        F("entry_id", "u32le", 4, "entry id to remove", SRC_SDR),
        F("marker", "raw", 8, "constant 0xffff", SRC_SDR),
    ],
    [mk_sample("SpaceDataRemoveEntry", "space9 entry42 ffff",
               {"space_id": 9, "entry_id": 42, "marker": "ffff"},
               "BuildSpaceDataRemoveEntry", "0x7df8c6", "TestGolden169SpaceDataRemoveEntry")],
))

SRC_ST = "; ".join(sample_sources("BuildServerTime", "0x7f2048", "TestGolden169ServerTime"))
specs.append(spec_dict(
    "build_server_time",
    "serverTime entity client method 0x5b: body [eid u32le][sec u32le][frac u32le] (12B).",
    "golden169 byte-exact: TestGolden169ServerTime locks builder output; zword 0x7f2048.",
    "CI envelope [b8 01][a5 u32][msgID 5b][len BE16][body][a6]",
    "BuildServerTime", "src/internal/protocol/builders_a.go",
    "0x7f2048", "TestGolden169ServerTime",
    [
        F("eid", "u32le", 0, "entity id", SRC_ST),
        F("sec", "u32le", 4, "seconds", SRC_ST),
        F("frac", "u32le", 8, "fraction", SRC_ST),
    ],
    [mk_sample("ServerTime", "eid7 sec1000 frac2000",
               {"eid": 7, "sec": 1000, "frac": 2000},
               "BuildServerTime", "0x7f2048", "TestGolden169ServerTime")],
))

SRC_CPH = "; ".join(sample_sources("BuildCellPlayerHeaderV", "0x7dfb73/0x800e53", "TestGolden169CellPlayerHeaderV"))
specs.append(spec_dict(
    "build_cell_player_header_v",
    "cellPlayer 0007 header-v CI frame msgID 0x07: body [f1 u32le][f2 u32le][6x f32le][payload] (0x20 header + payload).",
    "golden169 byte-exact: TestGolden169CellPlayerHeaderV locks builder output; zword 0x7dfb73/0x800e53; CCP 0007 family specs in ccp_attr_*.json.",
    "CI envelope [b8 01][a5 u32][msgID 07][len BE16][body][a6]; payload varlen tail",
    "BuildCellPlayerHeaderV", "src/internal/protocol/builders_b.go",
    "0x7dfb73/0x800e53", "TestGolden169CellPlayerHeaderV",
    [
        F("id1", "u32le", 0, "header id1 (golden 0x11223344)", SRC_CPH),
        F("id2", "u32le", 4, "header id2 (golden 0x55667788)", SRC_CPH),
        F("v1", "f32le", 8, "header float 1", SRC_CPH),
        F("v2", "f32le", 12, "header float 2", SRC_CPH),
        F("v3", "f32le", 16, "header float 3", SRC_CPH),
        F("v4", "f32le", 20, "header float 4", SRC_CPH),
        F("v5", "f32le", 24, "header float 5", SRC_CPH),
        F("v6", "f32le", 28, "header float 6", SRC_CPH),
        F("payload", "var_bytes", 32, "payload tail", SRC_CPH),
    ],
    [mk_sample("CellPlayerHeaderV", "ids 0x11223344/0x55667788 floats 1..6 payload dead",
               {"id1": "0x11223344", "id2": "0x55667788", "v1": 1.0, "v2": 2.0,
                "v3": 3.0, "v4": 4.0, "v5": 5.0, "v6": 6.0, "payload": "dead"},
               "BuildCellPlayerHeaderV", "0x7dfb73/0x800e53", "TestGolden169CellPlayerHeaderV")],
))

SRC_UE = "; ".join(sample_sources("BuildUpdateEntity", "0x7df46f", "TestGolden169UpdateEntity"))
specs.append(spec_dict(
    "build_update_entity",
    "updateEntity CI frame msgID 0x12 (zword default 0x0b, override arg): body [subID u8][eid u32le][payload].",
    "golden169 byte-exact: TestGolden169UpdateEntity locks builder output; zword 0x7df46f.",
    "CI envelope [b8 01][a5 u32][msgID 12][len BE16][body][a6]; payload varlen tail",
    "BuildUpdateEntity", "src/internal/protocol/builders_b.go",
    "0x7df46f", "TestGolden169UpdateEntity",
    [
        F("sub_id", "u8", 0, "sub id (golden arg 0)", SRC_UE),
        F("eid", "u32le", 1, "entity id (unaligned at +1)", SRC_UE),
        F("payload", "var_bytes", 5, "payload tail", SRC_UE),
    ],
    [mk_sample("UpdateEntity", "sub0 eid7 payload 0102 msgID 0x12",
               {"sub_id": 0, "eid": 7, "payload": "0102"},
               "BuildUpdateEntity", "0x7df46f", "TestGolden169UpdateEntity")],
))

SRC_FP = "; ".join(sample_sources("BuildForcedPosition", "0x7dd857/0x7feb37", "TestGolden169ForcedPosition"))
_fp_fields = [
    F("eid", "u32le", 0, "entity id", SRC_FP),
    F("x", "u32le", 4, "x coord", SRC_FP),
    F("y", "u32le", 8, "y coord", SRC_FP),
    F("z", "f32le", 12, "z coord", SRC_FP),
    F("dir_x", "f32le", 16, "direction x", SRC_FP),
    F("dir_y", "f32le", 20, "direction y", SRC_FP),
    F("dir_z", "f32le", 24, "direction z", SRC_FP),
    F("dx", "f32le", 28, "delta x", SRC_FP),
    F("dy", "f32le", 32, "delta y", SRC_FP),
]
_fp_dec = {"eid": 7, "x": 100, "y": 200, "z": 0.5, "dir_x": 1.0, "dir_y": 2.0,
           "dir_z": 3.0, "dx": 4.0, "dy": 5.0}
specs.append(spec_dict(
    "build_forced_position",
    "forcedPosition 36B body [eid u32le][x u32le][y u32le][z f32le][dir 3xf32le][dx f32le][dy f32le]; server path msgID 0x34 (ciID glob, pk-9aade2be); fixed a5=0 -> [00][34][body], a5!=0 -> [b8 01][a5][34][body][a6] no len. a5==0 must never yield msgID 0 (pk-df05c962 C0000005 class).",
    "golden169 byte-exact: TestGolden169ForcedPosition locks both envelope forms; zword 0x7dd857/0x7feb37.",
    "two envelope forms share the identical 36B body; sample0 fixed [00][34][body], sample1 srv [b8 01][a5=ffffffff][34][body][a6]",
    "BuildForcedPosition", "src/internal/protocol/builders_a.go",
    "0x7dd857/0x7feb37", "TestGolden169ForcedPosition",
    _fp_fields,
    [
        mk_sample("ForcedPosition", "eid7 100/200/0.5 dir 1/2/3 d 4/5 (fixed a5=0)",
                  dict(_fp_dec), "BuildForcedPosition", "0x7dd857/0x7feb37", "TestGolden169ForcedPosition"),
        mk_sample("ForcedPosition srv", "same body, srv path a5=0xffffffff msgID 0x34 + a6",
                  dict(_fp_dec), "BuildForcedPosition", "0x7dd857/0x7feb37", "TestGolden169ForcedPosition"),
    ],
))

SRC_DP = "; ".join(sample_sources("BuildDetailedPosition", "0x7feb80", "TestGolden169DetailedPosition"))
specs.append(spec_dict(
    "build_detailed_position",
    "detailedPosition fixed 0x1c=28B body [eid u32le][pos 3xf32le][dir 3xf32le]; 12B target block DROPPED (decompile hard-bounds 0x1c; 40B old form caused C0000005@0x460CB3 pk-df05c962); msgID 0x33 (ciID detailed_position).",
    "golden169 byte-exact: TestGolden169DetailedPosition locks builder output; zword 0x7feb80.",
    "fixed envelope [00][msgID][body]",
    "BuildDetailedPosition", "src/internal/protocol/builders_a.go",
    "0x7feb80", "TestGolden169DetailedPosition",
    [
        F("eid", "u32le", 0, "entity id", SRC_DP),
        F("pos_x", "f32le", 4, "position x", SRC_DP),
        F("pos_y", "f32le", 8, "position y", SRC_DP),
        F("pos_z", "f32le", 12, "position z", SRC_DP),
        F("dir_x", "f32le", 16, "direction x", SRC_DP),
        F("dir_y", "f32le", 20, "direction y", SRC_DP),
        F("dir_z", "f32le", 24, "direction z (golden -1)", SRC_DP),
    ],
    [mk_sample("DetailedPosition", "eid7 pos 1/2/3 dir 0/0/-1",
               {"eid": 7, "pos_x": 1.0, "pos_y": 2.0, "pos_z": 3.0,
                "dir_x": 0.0, "dir_y": 0.0, "dir_z": -1.0},
               "BuildDetailedPosition", "0x7feb80", "TestGolden169DetailedPosition")],
))

SRC_AUR = "; ".join(sample_sources("BuildAvatarUpdateRel", "0x805a83", "TestGolden169AvatarUpdateRel"))
specs.append(spec_dict(
    "build_avatar_update_rel",
    "avatarUpdateRel fixed frame method 0x13 (avupBuild): 12B body [eid u32le][packed axis u32le][encY>>8 u8][round u8][encPR pitch u8][encPR roll u8]; x/y/z via avupEncAxis/avupEncY encoding.",
    "golden169 byte-exact: TestGolden169AvatarUpdateRel locks builder output; zword 0x805a83.",
    "fixed envelope [00][msgID][body]",
    "BuildAvatarUpdateRel", "src/internal/protocol/builders_a.go",
    "0x805a83", "TestGolden169AvatarUpdateRel",
    [
        F("eid", "u32le", 0, "entity id", SRC_AUR),
        F("packed_axis", "u32le", 4, "packed axis encoding (golden 0x03002001)", SRC_AUR),
        F("enc_y", "u8", 8, "encY>>8", SRC_AUR),
        F("round", "u8", 9, "rounding", SRC_AUR),
        F("enc_pitch", "u8", 10, "encPR pitch", SRC_AUR),
        F("enc_roll", "u8", 11, "encPR roll", SRC_AUR),
    ],
    [mk_sample("AvatarUpdateRel", "eid7 pos 1.5/2.5/3.5 -> packed 0x03002001",
               {"eid": 7, "packed_axis": "0x03002001", "enc_y": 0, "round": 0,
                "enc_pitch": 0, "enc_roll": 0},
               "BuildAvatarUpdateRel", "0x805a83", "TestGolden169AvatarUpdateRel")],
))

# ---------------------------------------------------------------- framing primitives
SRC_CI = "; ".join(sample_sources("BuildClientInterface", "0x7dd1a0 / 0x7dd4f2", "TestGolden169BFramingPrimitives"))
specs.append(spec_dict(
    "build_client_interface",
    "CI envelope primitive: BuildClientInterface [b8 01][a5 u32le][msgID u8][len u16 BE][body][a6 u32le] (zword 0x7dd1a0); BuildClientInterfaceFixed (zword 0x7dd4f2) a5==0 -> [00][msgID][body], a5!=0 -> [b8 01][a5][msgID][body][a6] no len.",
    "golden169 byte-exact: TestGolden169BFramingPrimitives locks all three forms; zword 0x7dd1a0/0x7dd4f2; this is the frame EVERY Tier1 CI-envelope builder rides on.",
    "sample0 = full CI envelope (fields frame-relative); sample1/2 = Fixed forms locked byte-exact (no per-field decoded)",
    "BuildClientInterface", "src/internal/protocol/core.go",
    "0x7dd1a0/0x7dd4f2", "TestGolden169BFramingPrimitives",
    [
        F("magic", "raw", 0, "constant b8 01", SRC_CI),
        F("a5", "u32le", 2, "a5 arg (LE)", SRC_CI),
        F("msg_id", "u8", 6, "msgID byte", SRC_CI),
        F("len", "u16be", 7, "body length BE16", SRC_CI),
        F("body", "var_bytes", 9, "body (len bytes)", SRC_CI),
        F("a6", "u32le", 12, "a6 tail (LE)", SRC_CI),
    ],
    [
        mk_sample("ClientInterface", "msgID 0x42 a5 0xaabbccdd body 010203 a6 0x11223344",
                  {"magic": "b801", "a5": "0xaabbccdd", "msg_id": 66, "len": 3,
                   "body": "010203", "a6": "0x11223344"},
                  "BuildClientInterface", "0x7dd1a0", "TestGolden169BFramingPrimitives"),
        mk_sample("ClientInterfaceFixed a5=0", "fixed form [00][42][010203]", {},
                  "BuildClientInterfaceFixed", "0x7dd4f2", "TestGolden169BFramingPrimitives"),
        mk_sample("ClientInterfaceFixed a5!=0", "fixed form with a5, no len: [b8 01][a5][42][body][a6]", {},
                  "BuildClientInterfaceFixed", "0x7dd4f2", "TestGolden169BFramingPrimitives"),
    ],
))

SRC_ECM = "; ".join(sample_sources("BuildEntityClientMethod", "0x7e2850 / 0x7e2a07 / 0x7e02c1", "TestGolden169BFramingPrimitives"))
specs.append(spec_dict(
    "build_entity_client_method",
    "entity-method family (CI envelope): BuildEntityClientMethod (zword 0x7e2850) body [eid u32le][payload]; BuildEntityClientMethodSub (0x7e2a07) body [eid u32le][subID u8][payload]; BuildEntityProperty (0x7e02c1) msgID (propType&0x3f)|0xc0 body [eid u32le][data].",
    "golden169 byte-exact: TestGolden169BFramingPrimitives locks all three; zword 0x7e2850/0x7e2a07/0x7e02c1; ride-along for most Tier1 entity pushes.",
    "sample0 = BuildEntityClientMethod (fields describe its body); sample1 = Sub variant, sample2 = EntityProperty (byte-exact only, body layouts differ)",
    "BuildEntityClientMethod", "src/internal/protocol/core.go",
    "0x7e2850", "TestGolden169BFramingPrimitives",
    [
        F("eid", "u32le", 0, "entity id", SRC_ECM),
        F("payload", "var_bytes", 4, "payload tail", SRC_ECM),
    ],
    [
        mk_sample("EntityClientMethod", "msgID 0x93 eid7 payload 0102",
                  {"eid": 7, "payload": "0102"},
                  "BuildEntityClientMethod", "0x7e2850", "TestGolden169BFramingPrimitives"),
        mk_sample("EntityClientMethodSub", "msgID 0x56 eid7 subID3 payload 0102", {},
                  "BuildEntityClientMethodSub", "0x7e2a07", "TestGolden169BFramingPrimitives"),
        mk_sample("EntityProperty", "propType 0x1b -> msgID 0xdb eid7 data ff", {},
                  "BuildEntityProperty", "0x7e02c1", "TestGolden169BFramingPrimitives"),
    ],
))

# ---------------------------------------------------------------- validate + write
os.makedirs(OUT, exist_ok=True)
errors = []
seen_frames = set()
for d in specs:
    fr = d["frame"]
    if fr in seen_frames:
        errors.append(f"duplicate frame {fr}")
    seen_frames.add(fr)
    if len(d["fields"]) and d["fields"][0]["offset"] != 0:
        errors.append(f"{fr}: first field offset != 0")
    prev = 0
    for f in d["fields"]:
        if f["offset"] < prev:
            errors.append(f"{fr}: field {f['name']} out of order")
        prev = f["offset"]
    for sm in d["orig_samples"]:
        if len(sm["hex"]) % 2:
            errors.append(f"{fr}: odd hex")
        if not sm["sources"]:
            errors.append(f"{fr}: sample without sources")
        for fn in sm["decoded"]:
            if fn not in {f["name"] for f in d["fields"]}:
                errors.append(f"{fr}: decoded key {fn} has no field")

if errors:
    sys.exit("FATAL: " + "; ".join(errors))

for d in specs:
    p = os.path.join(OUT, d["frame"] + ".json")
    with open(p, "w", encoding="utf-8") as fh:
        json.dump(d, fh, ensure_ascii=False, indent=1)
        fh.write("\n")
    print(f"WROTE {p} fields={len(d['fields'])} samples={len(d['orig_samples'])}")

print(f"TOTAL {len(specs)} build_* specs; hexmap entries used: "
      f"{sorted(set(s['desc'] and s['hex'][:8] for d in specs for s in d['orig_samples']))[:0] or len(hexmap)} golden names available")
missing = [n for n in ("LoginStatus","CharacterCount","CharacterDetail","CreateEntity","CreateBasePlayer",
  "EnterAoI","EnterAoIOnVehicle","LeaveAoI","LeaveAoIBatch","SpaceData","SpaceDataTod",
  "SpaceDataRemoveEntry","ServerTime","CellPlayerHeaderV","UpdateEntity","ForcedPosition",
  "ForcedPosition srv","DetailedPosition","AvatarUpdateRel","ClientInterface",
  "ClientInterfaceFixed a5=0","ClientInterfaceFixed a5!=0","EntityClientMethod",
  "EntityClientMethodSub","EntityProperty") if n not in hexmap]
if missing:
    sys.exit(f"FATAL: missing golden names: {missing}")
print("ALL GOLDEN NAMES PRESENT")
