#!/usr/bin/env python3
"""W5/T5 synthetic prober — offline steps (schemas, roundtrip gate, probe plan).

Evidence sources (⑮): wire layouts from re/CLIENT-WIRE-CHEATSHEET.md (tw2.exe dump)
+ protocol.json samples + capture/golden frames. status=inferred until Task 6.

Subcommands:
  schema-gen    write tools/probe/schemas/*.ksy from FAMILIES spec
  cases-gen     write tools/probe/probe_cases/*.json (probe plan, hold=true)
  schema-check  ksc-compile every .ksy + roundtrip samples (decode->re-encode->bytes)
                hard gate: failed>0 -> exit 1, blocks Step 2
  probe         encode requests from golden templates + log plan (dry) or
                send over socket (live; double-gated, see LIVE gate below)
  list          print family/case tables

Kaitai toolchain (Step 0): ksc 0.10 via java, classpath file at
~/tools-kaitai/classpath.txt (Maven Central assembly; Docker Hub has no kaitai
image). Override with env KSC_CLASSPATH. Missing classpath => hard error, no
silent fallback.
"""
import json
import os
import socket
import struct
import subprocess
import sys
import tempfile
import time
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]
PROBE_DIR = REPO / "tools" / "probe"
SCHEMA_DIR = PROBE_DIR / "schemas"
CASE_DIR = PROBE_DIR / "probe_cases"
PROTOCOL = REPO / "protocol.json"
GOLDEN_DIR = REPO / "capture" / "golden"
REPORT_DATE = "20261229"
REPORT_DIR = REPO / "reports" / ("w5-" + REPORT_DATE)

FMT = {"u1": "<B", "u2": "<H", "u2be": ">H", "u4": "<I", "u8": "<Q", "f4": "<f"}

# Wire families. fields: (name, type) decoded LE; "rest" = remainder bytes.
# samples: ("protocol", key) | ("golden", file) | ("hex", hex, ref)
FAMILIES = [
    dict(fid="msg_b801_uplink", title="b801 reliable uplink (login/select)", wire="b801",
         cand_id=66, status="verified", probe_seq=None, port=32201,
         prefix="b801", fields=[("key", "u4"), ("ies", "rest")],
         samples=[("golden", "d16-c3-select-v.json", "hex")]),
    dict(fid="msg_0004_set_game_time", title="setGameTime (0x04) u32 gameTime", wire="0x04",
         cand_id=5, status="inferred", probe_seq=6, port=32201,
         prefix="0004", fields=[("game_time", "u4")], samples=[]),
    dict(fid="msg_0005_reset_entities", title="resetEntities (0x05) u8 keepPlayerOnBase", wire="0x05",
         cand_id=None, status="verified", probe_seq=None, port=32201,
         prefix="0005", fields=[("keep_player_on_base", "u1"), ("rest", "rest")],
         samples=[("protocol", "0005")]),
    dict(fid="msg_0006_create_base_player", title="createBasePlayer (0x06) u16be len + u32 id + u16 typeID + props", wire="0x06",
         cand_id=None, status="verified", probe_seq=None, port=32201,
         prefix="0006", fields=[("length", "u2be"), ("id", "u4"), ("type_id", "u2"), ("props", "rest")],
         samples=[("protocol", "0006")]),
    dict(fid="msg_0007_create_cell_player", title="createCellPlayer (0x07) u16be len + u32 id u32 spaceID pos[3] dir[3] props", wire="0x07",
         cand_id=None, status="verified", probe_seq=None, port=32201,
         prefix="0007", fields=[("length", "u2be"), ("id", "u4"), ("space_id", "u4"), ("pos_x", "f4"),
                                ("pos_y", "f4"), ("pos_z", "f4"), ("dir_x", "f4"),
                                ("dir_y", "f4"), ("dir_z", "f4"), ("props", "rest")],
         samples=[("protocol", "0007")]),
    dict(fid="msg_0008_space_data", title="spaceData (0x08) u16be len + u32 spaceID u64 entryID u16 key + value", wire="0x08",
         cand_id=8, status="verified", probe_seq=12, port=32201,
         prefix="0008", fields=[("length", "u2be"), ("space_id", "u4"), ("entry_id", "u8"), ("key", "u2"), ("value", "rest")],
         samples=[("protocol", "0008")]),
    dict(fid="msg_0009_space_viewport_info", title="spaceViewportInfo (0x09) fixed 13B", wire="0x09",
         cand_id=10, status="inferred", probe_seq=13, port=32201,
         prefix="0009", fields=[("id", "u4"), ("space_id", "u4"), ("viewport_id", "u4"), ("flag", "u1")],
         samples=[]),
    dict(fid="msg_000a_create_entity", title="createEntity (0x0a) in 9c01 dispatch envelope", wire="0x0a",
         cand_id=11, status="verified", probe_seq=11, port=32201,
         prefix="9c01", mid="0a", fields=[("session_key", "u4"), ("op", "u1"), ("body", "rest")],
         samples=[("protocol", "9c01|0a|48")]),
    dict(fid="msg_000c_enter_aoi", title="enterAoI (0x0c) in 9c01 dispatch envelope", wire="0x0c",
         cand_id=13, status="inferred", probe_seq=14, port=32201,
         prefix="9c01", mid="0c", fields=[("session_key", "u4"), ("op", "u1"), ("body", "rest")],
         samples=[("protocol", "9c01|0c|21")]),
    dict(fid="msg_000d_enter_aoi_thru_viewport", title="enterAoIThruViewport (0x0d) u32 id + u16", wire="0x0d",
         cand_id=14, status="inferred", probe_seq=15, port=32201,
         prefix="000d", fields=[("rest", "rest")],
         samples=[("hex", "000d000602000000ff00", "re/CLIENT-WIRE-CHEATSHEET.md §5.2 (pk-41533699)")]),
    dict(fid="msg_0036_voice_data", title="voiceData (0x36) VARLEN(addr-prefixed)", wire="0x36",
         cand_id=55, status="inferred", probe_seq=8, port=32201,
         prefix="0036", fields=[("rest", "rest")], samples=[]),
    dict(fid="msg_0035_control_entity", title="controlEntity (0x35) u32 id + u8 on", wire="0x35",
         cand_id=54, status="inferred", probe_seq=7, port=32201,
         prefix="0035", fields=[("id", "u4"), ("on", "u1")], samples=[]),
    dict(fid="msg_0037_restore_client", title="restoreClient (0x37) VARLEN u32 id u32 spaceID u32 vehicleID pos[3] dir[3] + rest", wire="0x37",
         cand_id=56, status="inferred", probe_seq=9, port=32201,
         prefix="0037", fields=[("rest", "rest")], samples=[]),
    dict(fid="msg_0038_restore_baseapp", title="restoreBaseApp/switchBaseApp(likely) (0x38) VARLEN unverified", wire="0x38",
         cand_id=57, status="inferred", probe_seq=10, port=32201,
         prefix="0038", fields=[("rest", "rest")], samples=[]),
    dict(fid="msg_0039_version_point_identity", title="versionPointIdentity (0x39) u32 + u32", wire="0x39",
         cand_id=58, status="inferred", probe_seq=3, port=32201,
         prefix="0039", fields=[("a", "u4"), ("b", "u4")], samples=[]),
    dict(fid="msg_003a_version_point_summary", title="versionPointSummary (0x3a) fixed 34B", wire="0x3a",
         cand_id=59, status="inferred", probe_seq=4, port=32201,
         prefix="003a", fields=[("rest", "rest")], samples=[]),
    dict(fid="msg_003b_resource_fragment", title="resourceFragment (0x3b) u16 rid u8 seq u8 flags + data", wire="0x3b",
         cand_id=60, status="inferred", probe_seq=5, port=32201,
         prefix="003b", fields=[("rid", "u2"), ("seq", "u1"), ("flags", "u1"), ("data", "rest")], samples=[]),
    dict(fid="msg_0040_property_channel", title="propertyChannel (0x40|dataID) u8 msg u32 eid + value", wire="0x40",
         cand_id=63, status="inferred", probe_seq=1, port=32201,
         prefix=None, fields=[("msg", "u1"), ("eid", "u4"), ("value", "rest")], samples=[]),
    dict(fid="msg_00ff_reply_envelope", title="replyEnvelope (0xFF) observed 15B", wire="0xFF",
         cand_id=70, status="inferred", probe_seq=2, port=32201,
         prefix="00ff", fields=[("rest", "rest")],
         samples=[("protocol", "00ff")]),
    dict(fid='msg_bc01_uplink', title='bc01 reliable uplink (seq mid-frame)', wire='bc01',
         cand_id=None, status='inferred', probe_seq=None, port=32201,
         prefix='bc01', fields=[('key', 'u4'), ('inner', 'rest')],
         samples=[("hex", 'bc01f0d462d5560000000000000001',
                     'src/internal/server/bc01_seq_ack_golden_test.go bc01Seq86Hex (live sid=45535)'),
                   ("hex", 'bc01f0d462d55900000000000000000000000000000003',
                     'src/internal/server/bc01_seq_ack_golden_test.go bc01Seq89Hex (live sid=45535)')]),
    dict(fid='msg_b801_move02', title='b801 inner op 0x02 mouse-move 31B (body 20B no eid)', wire='b801',
         cand_id=None, status='inferred', probe_seq=None, port=32201,
         prefix='b801', fields=[('key', 'u4'), ('op', 'u1'), ('x', 'f4'), ('y', 'f4'), ('z', 'f4'), ('tail', 'rest')],
         samples=[("protocol", 'b801|31')]),
    dict(fid='msg_b801_move03', title='b801 inner op 0x03 keyboard-move 39B (body 28B eid+pad)', wire='b801',
         cand_id=None, status='inferred', probe_seq=None, port=32201,
         prefix='b801', fields=[('key', 'u4'), ('op', 'u1'), ('eid', 'u4'), ('pad', 'u4'), ('x', 'f4'), ('y', 'f4'), ('z', 'f4'), ('tail', 'rest')],
         samples=[("protocol", 'b801|39')]),
    dict(fid='msg_b801_83_summoncast', title='b801 inner op 0x83 summon cast (payload 11B UNKNOWN)', wire='b801',
         cand_id=None, status='inferred', probe_seq=None, port=32201,
         prefix='b801', fields=[('key', 'u4'), ('op', 'u1'), ('zero', 'u4'), ('pair', 'u4'), ('tail', 'rest')],
         samples=[("hex", 'b801ba853d8a8300000000b900000400000052000000',
                     'SYNTHETIC: real payload 00000000b9000004 000000 (movecap.pcap t=496.1s) + golden key + placeholder seq')]),
    dict(fid='msg_b801_bd_petcmd', title='b801 inner op 0xbd pet command [u32 0][8a][eid u32]', wire='b801',
         cand_id=None, status='inferred', probe_seq=None, port=32201,
         prefix='b801', fields=[('key', 'u4'), ('op', 'u1'), ('zero', 'u4'), ('sub', 'u1'), ('arg', 'rest')],
         samples=[("hex", 'b801ba853d8abd000000008aec0c500053000000',
                     'SYNTHETIC: real attack payload 000000008aec0c5000 eid=0x00500cec (movecap.pcap x5) + golden key + placeholder seq')]),
    dict(fid='msg_b801_bd_emote', title='b801 inner op 0xbd emote candidate [u32 0][cmd u8]', wire='b801',
         cand_id=None, status='inferred', probe_seq=None, port=32201,
         prefix='b801', fields=[('key', 'u4'), ('op', 'u1'), ('zero', 'u4'), ('cmd', 'u1'), ('tail_seq', 'u4')],
         samples=[("hex", 'b801ba853d8abd000000007854000000',
                     'SYNTHETIC: real emote payload 0000000078 (movecap.pcap 435.5s sit/stand toggle candidate) + golden key + placeholder seq')]),
    dict(fid='msg_ch9c01_33_position', title='9c01 mid 0x33 detailedPosition 44B (eid+pos f32x3+dir u32x3+ctr+seq+01, NO len field)', wire='9c01',
         cand_id=None, status='inferred', probe_seq=None, port=None,
         prefix='9c01', fields=[('key', 'u4'), ('mid', 'u1'), ('eid', 'u4'), ('x', 'f4'), ('y', 'f4'), ('z', 'f4'), ('d0', 'u4'), ('d1', 'u4'), ('d2', 'u4'), ('ctr', 'u4'), ('seq', 'u4'), ('flag', 'u1')],
         samples=[("protocol", '9c01|33|44')]),
    dict(fid='msg_ch9c01_props_bd', title='ch9c01-data props op 0xbd propUpdate — ⑭ 14-form library', wire='9c01',
         cand_id=None, status='inferred', probe_seq=None, port=None,
         prefix='9c01', fields=[('key', 'u4'), ('mid', 'u1'), ('length', 'u2be'), ('eid', 'u4'), ('lead', 'u1'), ('form', 'rest')],
         samples=[("protocol", '9c01|bd|32'),
                   ("protocol", '9c01|bd|57'),
                   ("protocol", '9c01|bd|60'),
                   ("protocol", '9c01|bd|27'),
                   ("protocol", '9c01|bd|33'),
                   ("protocol", '9c01|bd|24'),
                   ("protocol", '9c01|bd|23'),
                   ("protocol", '9c01|bd|55'),
                   ("hex", '9c01ba853d8abd00090200000007d40f0000240700003004000001',
                     'SYNTHETIC: content from props-deep bd_samples.csv bd_07_9 (real eid/lead/rest columns) + envelope tail borrowed from protocol.json:9c01|bd|23'),
                   ("hex", '9c01ba853d8abd00050200000021240700003004000001',
                     'SYNTHETIC: content from props-deep bd_samples.csv bd_21_5 (real eid/lead/rest columns) + envelope tail borrowed from protocol.json:9c01|bd|23'),
                   ("hex", '9c01ba853d8abd0005020000005a240700003004000001',
                     'SYNTHETIC: content from props-deep bd_samples.csv bd_5a_5 (real eid/lead/rest columns) + envelope tail borrowed from protocol.json:9c01|bd|23'),
                   ("hex", '9c01ba853d8abd0005020000005b240700003004000001',
                     'SYNTHETIC: content from props-deep bd_samples.csv bd_5b_5 (real eid/lead/rest columns) + envelope tail borrowed from protocol.json:9c01|bd|23'),
                   ("hex", '9c01ba853d8abd0025020000005e1505000000000000000000000000000000000000000000000000000000000000240700003004000001',
                     'SYNTHETIC: content from props-deep bd_samples.csv bd_5e_37 (real eid/lead/rest columns) + envelope tail borrowed from protocol.json:9c01|bd|23'),
                   ("hex", '9c01ba853d8abd0009020000006c2c010000240700003004000001',
                     'SYNTHETIC: content from props-deep bd_samples.csv bd_6c_9 (real eid/lead/rest columns) + envelope tail borrowed from protocol.json:9c01|bd|23')]),
    dict(fid='msg_ch9c01_props_bb', title='ch9c01-data props op 0xbb resInsert (Role item card)', wire='9c01',
         cand_id=None, status='inferred', probe_seq=None, port=None,
         prefix='9c01', fields=[('key', 'u4'), ('mid', 'u1'), ('length', 'u2be'), ('eid', 'u4'), ('rest', 'rest')],
         samples=[("protocol", '9c01|bb|85')]),
    dict(fid='msg_ch9c01_props_c7', title='ch9c01-data props op 0xc7 attackRange [eid u32][f32]', wire='9c01',
         cand_id=None, status='inferred', probe_seq=None, port=None,
         prefix='9c01', fields=[('key', 'u4'), ('mid', 'u1'), ('length', 'u2be'), ('eid', 'u4'), ('val', 'f4'), ('ctr', 'u4'), ('seq', 'u4'), ('flag', 'u1')],
         samples=[("protocol", '9c01|c7|26')]),
    dict(fid='msg_ch9c01_props_c1', title='ch9c01-data props op 0xc1 prop flag [eid u32][u8]', wire='9c01',
         cand_id=None, status='inferred', probe_seq=None, port=None,
         prefix='9c01', fields=[('key', 'u4'), ('mid', 'u1'), ('length', 'u2be'), ('eid', 'u4'), ('val', 'u1'), ('ctr', 'u4'), ('seq', 'u4'), ('flag', 'u1')],
         samples=[("protocol", '9c01|c1|23')]),
]

# Probe cases (Step 2 plan). Live dialing is HOLD until Manager window (W2 capture).
# Template rule: request template derived from golden/observed hex, mutations at probe time.
CASES = [
    dict(case_id="w5p01_property_lv", cand_id=63, fid="msg_0040_property_channel", seq=1,
         dir="s2c->tolerance", port=32201,
         template_hex="4100000000", mutate={"eid": [1, 0xFFFFFFFF]},
         note="0x41=Avatar.lv(dataID1); value empty; watch for replyEnvelope 0xFF"),
    dict(case_id="w5p02_reply_envelope", cand_id=70, fid="msg_00ff_reply_envelope", seq=2,
         dir="s2c->tolerance", port=32201,
         template_hex="ff00000000", mutate={},
         note="0xFF observed 15B `00ff00000009b81f0100ba853d8aa5`; probe echo/reject behavior"),
    dict(case_id="w5p03_version_point_identity", cand_id=58, fid="msg_0039_version_point_identity", seq=3,
         dir="s2c->tolerance", port=32201,
         template_hex="390000000000000000", mutate={"a": [0, 1]}),
    dict(case_id="w5p04_version_point_summary", cand_id=59, fid="msg_003a_version_point_summary", seq=4,
         dir="s2c->tolerance", port=32201,
         template_hex="3a" + "00" * 32, mutate={}),
    dict(case_id="w5p05_resource_fragment", cand_id=60, fid="msg_003b_resource_fragment", seq=5,
         dir="s2c->tolerance", port=32201,
         template_hex="3b00000000", mutate={"flags": [1, 2, 0x40, 0xFF]},
         note="flags 1=first 2=final 0x40=? per cheatsheet"),
    dict(case_id="w5p06_set_game_time", cand_id=5, fid="msg_0004_set_game_time", seq=6,
         dir="s2c->tolerance", port=32201,
         template_hex="0400000000", mutate={"game_time": [0, 86400]}),
    dict(case_id="w5p07_control_entity", cand_id=54, fid="msg_0035_control_entity", seq=7,
         dir="s2c->tolerance", port=32201,
         template_hex="350000000000", mutate={"on": [0, 1]}),
    dict(case_id="w5p08_voice_data", cand_id=55, fid="msg_0036_voice_data", seq=8,
         dir="addr", port=32201,
         template_hex="36", mutate={},
         note="VARLEN_ADDR (addr-prefixed); template body only, addr framing pending Task 6"),
    dict(case_id="w5p09_restore_client", cand_id=56, fid="msg_0037_restore_client", seq=9,
         dir="s2c->tolerance", port=32201,
         template_hex="37" + "00" * 12, mutate={}),
    dict(case_id="w5p10_restore_baseapp", cand_id=57, fid="msg_0038_restore_baseapp", seq=10,
         dir="s2c->tolerance", port=32201,
         template_hex="38" + "00" * 8, mutate={},
         note="0x38 switchBaseApp(likely) per cheatsheet; varlen layout unverified"),
    dict(case_id="w5e01_b801_token", cand_id=66, fid="msg_b801_uplink", seq=None,
         dir="c2s", port=32201,
         template_hex="b801ba853d8ac0" + "b81f0100ba853d8aa5" + "00000000",
         mutate={}, note="b801 [key][IE 0xc0 token][seq u32]; token from 00ff observation"),
    dict(case_id="w5e02_space_data", cand_id=8, fid="msg_0008_space_data", seq=None,
         dir="s2c", port=None, template_hex=None, mutate={},
         note="down-only; probe = record/synthesize for dial2 bundle compare, no uplink send"),
    dict(case_id="w5e03_create_entity", cand_id=11, fid="msg_000a_create_entity", seq=None,
         dir="s2c", port=None, template_hex=None, mutate={},
         note="down-only (9c01 dispatch); pos confirmed f32[3] at body offset 8"),
    dict(case_id="w5e04_enter_aoi", cand_id=13, fid="msg_000c_enter_aoi", seq=None,
         dir="s2c", port=None, template_hex=None, mutate={},
         note="down-only (9c01 dispatch); insert CBP/CCP order per cheatsheet §5.2"),
]

# why: the 59 probe-expand cases (pk-357df1c6) live as evidence-locked JSON in
# probe_cases/ (sha256 golden refs); register by reference instead of duplicating
# content so the registry and `list` count the full 73-case library.
CASES.extend(json.loads(p.read_text(encoding="utf-8"))
             for p in sorted(CASE_DIR.glob("*_probe_expand.json")))

HOLD_NOTE = "HOLD: live probing disabled — W2 capture owns the cluster; probe loop waits for Manager window"


def load_protocol():
    with open(PROTOCOL) as f:
        return json.load(f)


def protocol_samples(prot):
    out = {}
    for dirn, items in prot["families"].items():
        for it in items:
            out.setdefault(it["key"], []).append((dirn, it))
    return out


def load_samples(fam, prot_by_key):
    hexes = []
    for s in fam["samples"]:
        if s[0] == "protocol":
            for _, it in prot_by_key.get(s[1], []):
                hexes.append((it.get("sample_hex", ""), "protocol.json:%s" % s[1]))
        elif s[0] == "golden":
            g = json.load(open(GOLDEN_DIR / s[1]))
            hexes.append((g[s[2]], "capture/golden/%s" % s[1]))
        elif s[0] == "hex":
            hexes.append((s[1], s[2]))
    return [(h, ref) for h, ref in hexes if h]


def decode(fam, data):
    """Spec-driven decode -> dict; raises on truncation/short buffer."""
    out = {}
    pos = 0
    prefix = fam.get("prefix")
    if prefix:
        pb = bytes.fromhex(prefix)
        if data[: len(pb)] != pb:
            raise ValueError("prefix mismatch: got %s want %s" % (data[: len(pb)].hex(), prefix))
        out["_prefix"] = prefix
        pos = len(pb)
    for name, typ in fam["fields"]:
        if typ == "rest":
            out[name] = data[pos:]
            pos = len(data)
            continue
        n = struct.calcsize(FMT[typ])
        chunk = data[pos: pos + n]
        if len(chunk) < n:
            raise ValueError("truncated field %s" % name)
        out[name] = struct.unpack(FMT[typ], chunk)[0]
        pos += n
    if pos != len(data):
        raise ValueError("trailing %d bytes unconsumed" % (len(data) - pos))
    return out


def encode(fam, vals):
    b = b""
    prefix = fam.get("prefix")
    if prefix:
        b += bytes.fromhex(prefix)
    for name, typ in fam["fields"]:
        v = vals[name]
        if typ == "rest":
            b += v
        else:
            b += struct.pack(FMT[typ], v)
    return b


def roundtrip(fam, hx):
    data = bytes.fromhex(hx)
    vals = decode(fam, data)
    back = encode(fam, vals)
    return back == data


def ksc_classpath():
    cpf = os.environ.get("KSC_CLASSPATH", str(Path.home() / "tools-kaitai" / "classpath.txt"))
    if not Path(cpf).exists():
        sys.exit("Kaitai toolchain missing: no classpath file at %s "
                 "(assemble per reports/w5-%s/step0_ksc.log; no silent fallback)" % (cpf, REPORT_DATE))
    return Path(cpf).read_text().strip()


def ksc_compile(ksy, outdir):
    cp = ksc_classpath()
    r = subprocess.run(["java", "-cp", cp, "io.kaitai.struct.JavaMain",
                        "-t", "go", "--outdir", str(outdir), str(ksy)],
                       capture_output=True, text=True, timeout=120)
    return r.returncode, (r.stdout + r.stderr).strip()


def yaml_field(name, typ):
    if typ == "rest":
        return "  - id: %s\n    size-eos: true\n" % name
    if typ == "u2be":
        # why: body length u16 written big-endian on wire (BuildClientInterface.c:110-111);
        # ksc 0.10 has no per-field byte_sex, so use a be-endian subtype
        return "  - id: %s\n    type: be_u2\n" % name
    return "  - id: %s\n    type: %s\n" % (name, {"u1": "u1", "u2": "u2", "u4": "u4", "u8": "u8", "f4": "f4"}[typ])


def ksy_text(fam):
    lines = ["meta:",
             "  id: %s" % fam["fid"],
             "  title: %s" % fam["title"],
             "  endian: le",
             "doc: |",
             "  W5/T5 probe schema skeleton — status: %s (refine in Task 6)." % fam["status"],
             "  candidate: staging/matrix_serverimpl_candidates.json id=%s wire=%s." % (fam["cand_id"], fam["wire"]),
             "  Layout source: re/CLIENT-WIRE-CHEATSHEET.md + protocol.json sample.",
             "seq:"]
    if fam.get("prefix"):
        pb = bytes.fromhex(fam["prefix"])
        lines.append("  - id: prefix")
        lines.append("    contents: [%s]" % ", ".join("0x%02X" % b for b in pb))
    for name, typ in fam["fields"]:
        lines.append(yaml_field(name, typ).rstrip("\n"))
    if any(t == "u2be" for _, t in fam["fields"]):
        lines.append("types:")
        lines.append("  be_u2:")
        lines.append("    meta:")
        lines.append("      endian: be")
        lines.append("    seq:")
        lines.append("      - id: value")
        lines.append("        type: u2")
    return "\n".join(lines) + "\n"


def cmd_schema_gen(_args):
    SCHEMA_DIR.mkdir(parents=True, exist_ok=True)
    for fam in FAMILIES:
        p = SCHEMA_DIR / (fam["fid"] + ".ksy")
        p.write_text(ksy_text(fam))
        print("wrote %s" % p.relative_to(REPO))
    print("schemas=%d" % len(FAMILIES))


def cmd_cases_gen(_args):
    CASE_DIR.mkdir(parents=True, exist_ok=True)
    for c in CASES:
        c2 = dict(c)
        c2["hold"] = True
        c2["window"] = "manager-post-w2-capture"
        c2["channel_tag"] = "probe_" + c["fid"]
        p = CASE_DIR / (c["case_id"] + ".json")
        # byte-idempotent rerun: keep the epoch already on disk
        # (evidence-locked JSONs); only brand-new cases take REPORT_DATE.
        epoch = REPORT_DATE
        if p.exists():
            epoch = json.loads(p.read_text()).get("keys", {}).get("session_epoch", epoch)
        c2["keys"] = {"player": "v", "session_epoch": epoch,
                      "action_id": c["case_id"], "attempt_id": 1}
        p.write_text(json.dumps(c2, indent=2, ensure_ascii=False) + "\n")
        print("wrote %s" % p.relative_to(REPO))
    print("cases=%d (all hold=true)" % len(CASES))


def cmd_schema_check(args):
    prot = load_protocol()
    prot_by_key = protocol_samples(prot)
    REPORT_DIR.mkdir(parents=True, exist_ok=True)
    n_ok = n_fail = n_notrun = 0
    lines = []
    with tempfile.TemporaryDirectory(prefix="w5ksc") as td:
        for fam in FAMILIES:
            ksy = SCHEMA_DIR / (fam["fid"] + ".ksy")
            if not ksy.exists():
                lines.append("%s MISSING_KSY" % fam["fid"])
                n_fail += 1
                continue
            rc, msg = ksc_compile(ksy, td)
            if rc != 0:
                lines.append("%s KSC_FAIL rc=%d %s" % (fam["fid"], rc, msg[:120]))
                n_fail += 1
                continue
            samples = load_samples(fam, prot_by_key)
            if not samples:
                lines.append("%s ksc_ok roundtrip=NOT_RUN (no sample)" % fam["fid"])
                n_notrun += 1
                continue
            bad = []
            for hx, ref in samples:
                try:
                    if not roundtrip(fam, hx):
                        bad.append((ref, "bytes differ"))
                except Exception as e:
                    bad.append((ref, str(e)))
            if bad:
                for ref, why in bad:
                    lines.append("%s ksc_ok roundtrip=FAIL %s: %s" % (fam["fid"], ref, why))
                n_fail += len(bad)
            else:
                lines.append("%s ksc_ok roundtrip=OK n=%d (%s)" % (fam["fid"], len(samples), samples[0][1]))
                n_ok += 1
    total = len(FAMILIES)
    summary = "schemas=%d roundtrip_ok=%d failed=%d not_run=%d" % (total, n_ok, n_fail, n_notrun)
    lines.append(summary)
    out = "\n".join(lines) + "\n"
    (REPORT_DIR / "step1_schema_check.log").write_text(out)
    print(out, end="")
    if n_fail > 0:
        print("GATE: failed>0 — Step 2 blocked")
        sys.exit(1)
    print("GATE: failed=0 — pass")


def load_cases():
    cases = []
    for p in sorted(CASE_DIR.glob("*.json")):
        cases.append(json.load(open(p)))
    return cases


def encode_case(case, mutate_idx=None):
    fam = next(f for f in FAMILIES if f["fid"] == case["fid"])
    data = bytes.fromhex(case["template_hex"])
    if mutate_idx is None:
        return data, fam
    # apply first mutation value of each listed field
    for name, vals in case.get("mutate", {}).items():
        i = min(mutate_idx, len(vals) - 1)
        typ = dict(fam["fields"]).get(name)
        if typ is None:
            continue
        off = len(bytes.fromhex(fam["prefix"])) if fam.get("prefix") else 0
        for fn, ft in fam["fields"]:
            if fn == name:
                break
            off += struct.calcsize(FMT[ft]) if ft != "rest" else 0
        n = struct.calcsize(FMT[typ])
        data = data[:off] + struct.pack(FMT[typ], vals[i]) + data[off + n:]
    return data, fam


def cmd_probe(args):
    cases = load_cases()
    live = args.live
    results = []
    for c in cases:
        run_id = "%s-%s-a%d" % (c["case_id"], int(time.time()), c["keys"]["attempt_id"])
        if c["port"] is None or c["template_hex"] is None:
            print("%s SKIP plan-only (%s)" % (run_id, c["dir"]))
            results.append(dict(run_id=run_id, case_id=c["case_id"], status="plan_only"))
            continue
        req, fam = encode_case(c)
        rec = dict(run_id=run_id, case_id=c["case_id"], family=c["fid"],
                   channel=c["channel_tag"], port=c["port"],
                   request_hex=req.hex(),
                   keys=c["keys"], hold=c["hold"])
        if not live:
            print("%s DRY request=%s port=%d hold=%s" % (run_id, req.hex(), c["port"], c["hold"]))
            rec["status"] = "dry_run"
        elif c["hold"]:
            print("%s HOLD %s" % (run_id, HOLD_NOTE))
            rec["status"] = "hold"
        else:
            if os.environ.get("W5_LIVE_WINDOW") != "1":
                print("%s LIVE-BLOCKED: W5_LIVE_WINDOW env not set; refusing to dial" % run_id)
                rec["status"] = "live_blocked"
                results.append(rec)
                continue
            try:
                s = socket.create_connection(("127.0.0.1", c["port"]), timeout=5)
                s.settimeout(c.get("timeout_s", 5))
                s.sendall(req)
                resp = s.recv(4096)
                s.close()
                rec.update(status="sent", response_hex=resp.hex())
                print("%s LIVE sent=%dB recv=%dB" % (run_id, len(req), len(resp)))
            except Exception as e:
                rec.update(status="error", error=str(e))
                print("%s ERROR %s" % (run_id, e))
        results.append(rec)
    if args.live and os.environ.get("W5_LIVE_WINDOW") == "1":
        outdir = REPORT_DIR / "probe_results"
        outdir.mkdir(parents=True, exist_ok=True)
        for r in results:
            if r["status"] == "sent":
                (outdir / (r["run_id"] + ".json")).write_text(json.dumps(r, indent=2) + "\n")
    print("probe: cases=%d live=%s (%s)" % (len(cases), live, HOLD_NOTE if not live else ""))


def collect_seeds():
    seeds = []
    prot = load_protocol()
    prot_by_key = protocol_samples(prot)
    for fam in FAMILIES:
        for hx, _ref in load_samples(fam, prot_by_key):
            seeds.append(hx)
    frames_path = Path.home() / "rea-work/tx2-go-re/capture/golden-session-1222/analysis/frames.json"
    if frames_path.exists():
        frames = json.load(open(frames_path))
        # deterministic subset + short prefixes (slice corpus per W5 spec)
        for fr in frames[::3000][:24]:
            hx = fr.get("hex", "")
            if hx:
                seeds.extend([hx, hx[:16], hx[:8]])
    else:
        print("note: frames seed source missing (%s); seeds = protocol/golden only" % frames_path)
    seen, out = set(), []
    for hx in seeds:
        if hx and hx not in seen:
            seen.add(hx)
            out.append(hx)
    return out


def cmd_fuzzgen_gen(_args):
    outdir = PROBE_DIR / "fuzzgen"
    outdir.mkdir(exist_ok=True)
    for old in outdir.glob("*.go"):
        old.unlink()
    for fam in FAMILIES:
        rc, msg = ksc_compile(SCHEMA_DIR / (fam["fid"] + ".ksy"), outdir)
        if rc != 0:
            sys.exit("fuzzgen: ksc failed for %s rc=%d: %s" % (fam["fid"], rc, msg[:200]))
    for g in sorted(outdir.glob("*.go")):
        t = g.read_text()
        if not t.startswith("package"):
            g.write_text("package fuzzgen\n\n" + t)
    (PROBE_DIR / "fuzz").mkdir(exist_ok=True)
    seeds = collect_seeds()
    lines = ["package fuzz", "",
             "// Code generated by orig_prober.py fuzzgen-gen. DO NOT EDIT.",
             "var SeedsHex = []string{"]
    lines += ['\t"%s",' % hx for hx in seeds]
    lines.append("}")
    (PROBE_DIR / "fuzz" / "seeds_gen.go").write_text("\n".join(lines) + "\n")
    print("fuzzgen: decoders=%d seeds=%d" % (len(FAMILIES), len(seeds)))


def cmd_list(_args):
    print("families (probe order):")
    for f in sorted(FAMILIES, key=lambda f: (f["probe_seq"] is None, f["probe_seq"] or 0, f["fid"])):
        print("  seq=%-4s id=%-3s wire=%-5s %s [%s]" % (f["probe_seq"], f["cand_id"], f["wire"], f["title"], f["status"]))
    print("cases: %d (hold=true, weakest-first seq 1..10 + entry chain)" % len(CASES))


def main():
    cmds = {"schema-gen": cmd_schema_gen, "cases-gen": cmd_cases_gen,
            "schema-check": cmd_schema_check, "probe": cmd_probe, "list": cmd_list,
            "fuzzgen-gen": cmd_fuzzgen_gen}
    if len(sys.argv) < 2 or sys.argv[1] not in cmds:
        print("usage: orig_prober.py {%s}" % "|".join(cmds))
        print("  probe [--live]   # --live still refuses unless case.hold=false AND W5_LIVE_WINDOW=1")
        sys.exit(2)
    args = sys.argv[2:]
    if sys.argv[1] == "probe":
        class A:
            live = "--live" in args
        cmds["probe"](A)
    else:
        cmds[sys.argv[1]](args)


if __name__ == "__main__":
    main()
