#!/usr/bin/env python3
"""GP-04/GP-08 golden family census — R2 v1.1 (golden-rules-v1.1.md).

Reads capture/golden-session-1222/analysis/frames.json (L1 derivative,
sha256-locked), groups frames into protocol families under the R2 v1.1
keying, classifies each family per the 1b9819c code rules, writes the
census JSON + the W2 stats MD. The census JSON is the direct input for
the protocol.json families.* build (tools/golden_protocol_build.py).

Keying (R2 v1.1 §2, supersedes the W1 R2 literal):
  up    prefix4|len                       -> 36 (inner0 kept as refine stat)
  down  9c01|ack (15B trailer 01)         -> 1
        9c01|<op>|<len>                   -> 119 (50 ops)
        9801|<len>                        -> 2
        plain/mercury msg-id (prefix4)    -> 23 (len_variants[])
                                        = 145
count_recorded = frames.json rows; count_logical = (t,dir,hex) dedup
(proxy 32201<->56519 mirrors phase1/phase2 byte-for-byte — flow is not
a family dimension, golden-rules-v1.1.md §1).

Stdlib only; deterministic output (no timestamps, fixed sort order).
Per R6 this never reads our server output — golden capture only.
"""

import hashlib
import json
import os
import struct
import sys

EXPECT_SHA = "d8c16d73686a41b97b656434cdbac51528784f4ca982284ea2ca7d145aaa47ad"
EXPECT_TOTAL, EXPECT_UP, EXPECT_DOWN = 72054, 31087, 40967
# R2 v1.1 canon (golden-rules-v1.1.md §2): up 36; down 145 = 9c01 120
# (ack 1 + 50 ops x 119 forms) + 9801 2 + plain/mercury msg-id 23.
EXPECT_FAM_UP, EXPECT_FAM_DOWN = 36, 145
EXPECT_FAM_DOWN_9C01, EXPECT_FAM_DOWN_9801, EXPECT_FAM_DOWN_ID = 120, 2, 23
# §1 mirror dedup: proxy 32201<->56519 mirrors phase1/phase2 byte-for-byte.
EXPECT_LOGICAL_UP, EXPECT_LOGICAL_DOWN = 21209, 22863
SRC_REF = "capture/golden-session-1222/analysis/frames.json"
OUT_JSON = "/home/vincent/rea-work/tx2/reports/golden-census-families.json"
OUT_MD = "/home/vincent/rea-work/tx2/reports/golden-w2-census.md"

SL = "src/internal/server/server_login.go"
# handler anchors verified against 1b9819c working tree (grep -n "func ...")
# — except enableEnt: it is the case-0x08 branch inside onB8Channel (D11),
# not a func, pinned at its switch-case line.
# R6 rework: dispatchIE (:1027) call sites = onBaseAppPacket :309 + onBaseAppPacketLocked :892 (audit listed only its snapshot's :1065).
HANDLER = {
    "onLoginPacket": f"{SL}:28",
    "onBaseAppPacket": f"{SL}:221",
    "chan98Frame": f"{SL}:358",
    "b8AckFrame": f"{SL}:521",
    "manifestBurstWalk": f"{SL}:542",
    "onB8Channel": f"{SL}:598",
    "onLoginPacketLocked": f"{SL}:51",
    "onAccountLogin": f"{SL}:1630",
    "enableEnt": f"{SL}:886",
    "onCreateRoleWrapped": f"{SL}:3738",
    "onSelectCharWrapped": f"{SL}:3968",
}

# framelog.go:31 frameNames — the 1b9819c mercury msg-id registry (truth for
# downlink head-byte naming; no invented labels per clientOpNames comment).
FRAME_NAMES = {
    0x05: "resetEntities", 0x06: "createBasePlayer", 0x07: "createCellPlayer",
    0x08: "spaceData", 0x09: "spaceViewport", 0x0A: "createEntity",
    0x0C: "enterAoI", 0x33: "detailedPosition", 0x80: "loginReply",
    0x81: "characterCount", 0x82: "characterDetail",
}


def die(msg):
    print("golden_census: FATAL: " + msg, file=sys.stderr)
    sys.exit(1)


def b8_inner(p):
    # mirror framelog.go b8Inner ([b8 01][key][inner], long-variant strip)
    if len(p) < 7 or p[0] not in (0xB8, 0xBC) or p[1] != 0x01:
        return None
    key = struct.unpack_from("<I", p, 2)[0]
    inner = p[6:]
    if len(p) >= 15 and len(inner) > 5 and inner[0] == 0x01 \
            and struct.unpack_from("<I", inner, 1)[0] == key:
        inner = inner[5:]
    return inner


def is_opaque_movement(ie):
    # mirror server_login.go:584 isOpaqueMovementBundle (ack-only, no dispatch)
    if len(ie) < 2:
        return False
    if ie[0] in (0x02, 0x03, 0x05):
        return True
    return len(ie) >= 3 and ie[0] == 0xBD and ie[1] == 0x00 and ie[2] == 0x10


def classify_up(p):
    """R3 closed set from the 1b9819c consumer paths (proposal column, R5)."""
    env = p[:2].hex()
    if env == "f754":
        return "unknown", ""  # ORIG-internal W2RDP beat; no Go-side handler
    if env == "0001":
        # [00 01][channelKey] startBusiness pkt1 (server_login.go:443 comment)
        return "other:onBaseAppPacket", HANDLER["onBaseAppPacket"]
    if env == "a100":
        return "dispatch:onLoginPacket", HANDLER["onLoginPacket"]
    if env in ("0100", "0401"):
        return "unknown", ""  # login-flow shapes with no verified handler
    inner = b8_inner(p)
    if inner is None or not inner:
        return "unknown", ""
    if len(p) == 10 and len(inner) == 4:
        # inner is exactly the reliable-seq tail: inner0 = seq LSB, not an op;
        # consumed by the generic b8 ack path
        return "other:onB8Channel", HANDLER["onB8Channel"]
    h = inner[0]
    if h == 0xC0:
        return "dispatch:onAccountLogin", HANDLER["onAccountLogin"]
    if h == 0xC2:
        return "dispatch:onCreateRoleWrapped", HANDLER["onCreateRoleWrapped"]
    if h == 0xC3:
        return "dispatch:onSelectCharWrapped", HANDLER["onSelectCharWrapped"]
    if h == 0x07 and len(inner) >= 3 and inner[1] == 0x00 and inner[2] == 0x04:
        return "dispatch:manifestBurstWalk", HANDLER["manifestBurstWalk"]
    ie = inner[:-4] if len(inner) >= 4 else b""
    if is_opaque_movement(ie):
        return "opaque-ack", HANDLER["onB8Channel"]
    if h == 0x08:
        # D11 rework: b801-wrapped enableEntities routes through the b801
        # bundle walk — onB8Channel case 0x08 sets enableEnt (server_login.go:886)
        # → chan98 + gated charlist (:899); onC2SSubSlot:3426 is only reached
        # from the 0001-channel kind-0x08 path (server_login.go:446)
        return "dispatch:enableEnt", HANDLER["enableEnt"]
    return "other:onB8Channel", HANDLER["onB8Channel"]  # generic IE-split path


def classify_down(p):
    if p[0] == 0x9C and p[1] == 0x01:
        if len(p) == 15 and p[14] == 0x01:  # framelog.go isAck9c01
            return "opaque-ack", HANDLER["b8AckFrame"]
        if len(p) >= 7:  # nested mercury op at pkt[6] (framelog.go frameOp)
            op = p[6]
            if op == 0x80:
                # 0x80 is three-way in golden-1222 (shop-frames-verify.md S2):
                # 9c01-wrapped varlen [80][len BE16] frames split by body len —
                # body12 = stall_open, body15 = intonate_start (ORIG-log
                # verified shapes); true loginReply only rides the plain 0080
                # channel, so any other body len keeps the legacy label.
                body = struct.unpack_from(">H", p, 7)[0] if len(p) >= 9 else 0
                if body == 12:
                    return "dispatch:stall_open", ""
                if body == 15:
                    return "dispatch:intonate_start", ""
            if op == 0x82:
                # same-table collision (shop-replay-verify.md §3): the
                # 9c01-wrapped varlen 0x82 bodies seen in golden-1222
                # (33/64/94/164/204) are stall_send_semi shop frames; true
                # characterDetail only rides the plain 0082 channel, so any
                # other body len keeps the legacy label. 9c01-wrapped 0x81
                # needs no demux: every such frame is 15B trailer-01 and
                # already keys to 9c01|ack.
                if len(p) >= 9 and struct.unpack_from(">H", p, 7)[0] in \
                        (33, 64, 94, 164, 204):
                    return "dispatch:stall_send_semi", ""
            cls = "dispatch:" + FRAME_NAMES[op] if op in FRAME_NAMES else "unknown"
            return cls, ""
        return "unknown", ""
    if p[0] == 0x98 and p[1] == 0x01:
        if len(p) == 10:  # chan98Frame 10B builder shape
            return "dispatch:chan98Frame", HANDLER["chan98Frame"]
        return "unknown", ""
    if p[0] == 0xA4:
        # a4ff loginReply echoes the a1 requestId (server_login.go:44)
        return "dispatch:onLoginPacketLocked", HANDLER["onLoginPacketLocked"]
    if p[0] == 0x00:
        if p[1] in FRAME_NAMES:
            return "dispatch:" + FRAME_NAMES[p[1]], ""
        return "unknown", ""
    return "unknown", ""


def down_group(p, flen):
    """R2 v1.1 §2 downlink family key: channel families carry len in the
    key; the remaining plain/mercury frames key by msg-id (prefix4) and
    list their length variants instead."""
    if p[0] == 0x9C and p[1] == 0x01:
        if len(p) == 15 and p[14] == 0x01:
            return "9c01|ack"
        if len(p) >= 7:
            return "9c01|%02x|%d" % (p[6], flen)
        return "9c01|%d" % flen  # sub-ack short frame (none in golden-1222)
    if p[0] == 0x98 and p[1] == 0x01:
        return "9801|%d" % flen
    return p[:2].hex()  # plain / mercury msg-id


def main():
    src = sys.argv[1] if len(sys.argv) > 1 else os.path.join(
        os.path.dirname(os.path.dirname(os.path.abspath(__file__))), SRC_REF)
    if not os.path.exists(src):
        die("frames.json not found: %s (capture/ is untracked — pass the "
            "canonical path, e.g. /home/vincent/rea-work/tx2-go-re/%s)"
            % (src, SRC_REF))
    raw = open(src, "rb").read()
    sha = hashlib.sha256(raw).hexdigest()
    if sha != EXPECT_SHA:
        die("sha256 mismatch: got %s want %s" % (sha, EXPECT_SHA))
    frames = json.loads(raw)
    if len(frames) != EXPECT_TOTAL:
        die("frame count %d != %d" % (len(frames), EXPECT_TOTAL))
    bad = [f for f in frames if len(f["hex"]) != 2 * f["len"]]
    if bad:
        die("len/hex mismatch on %d frames" % len(bad))

    fams = {}  # ("up"|"down", family key) -> record being accumulated
    logical = {"up": set(), "down": set()}
    n_up = n_down = 0
    for f in frames:
        p = bytes.fromhex(f["hex"])
        d = f["dir"]
        logical[d].add((f["t"], f["hex"]))
        i0 = -1
        if d == "up":
            n_up += 1
            env = p[:2].hex()
            inner = b8_inner(p)
            i0 = inner[0] if inner else (p[1] if len(p) > 1 else -1)
            key = "%s|%d" % (env, f["len"])  # R2 v1.1: prefix4|len, no inner0
            cls, handler = classify_up(p)
        else:
            n_down += 1
            key = down_group(p, f["len"])
            cls, handler = classify_down(p)
        r = fams.get((d, key))
        if r is None:
            r = fams[(d, key)] = {
                "key": key, "dir": d, "count_recorded": 0,
                "first_t": f["t"], "last_t": f["t"], "sample_hex": f["hex"],
                "class": cls, "handler": handler, "status": "inferred",
                "_seen": set(),
            }
            if d == "up":
                r["inner0"] = {}  # R2 v1.1: refine stat, not a key component
            elif r["key"] == p[:2].hex() and p[0] not in (0x9C, 0x98):
                r["len_variants"] = []  # plain/mercury msg-id family
        r["count_recorded"] += 1
        r["last_t"] = f["t"]
        r["_seen"].add((f["t"], f["hex"]))
        if d == "up":
            i0s = "%02x" % i0 if i0 >= 0 else str(i0)
            r["inner0"][i0s] = r["inner0"].get(i0s, 0) + 1
        elif "len_variants" in r and f["len"] not in r["len_variants"]:
            r["len_variants"].append(f["len"])

    if n_up != EXPECT_UP or n_down != EXPECT_DOWN:
        die("up/down %d/%d != %d/%d" % (n_up, n_down, EXPECT_UP, EXPECT_DOWN))
    log_up, log_down = len(logical["up"]), len(logical["down"])
    if log_up != EXPECT_LOGICAL_UP or log_down != EXPECT_LOGICAL_DOWN:
        die("logical dedup %d/%d != R2 v1.1 %d/%d"
            % (log_up, log_down, EXPECT_LOGICAL_UP, EXPECT_LOGICAL_DOWN))
    for r in fams.values():
        r["count_logical"] = len(r["_seen"])
        del r["_seen"]
        if "len_variants" in r:
            r["len_variants"].sort()
    up_f = [r for r in fams.values() if r["dir"] == "up"]
    dn_f = [r for r in fams.values() if r["dir"] == "down"]
    if len(up_f) != EXPECT_FAM_UP or len(dn_f) != EXPECT_FAM_DOWN:
        die("family counts %d/%d != R2 v1.1 %d/%d"
            % (len(up_f), len(dn_f), EXPECT_FAM_UP, EXPECT_FAM_DOWN))
    n9c01 = sum(1 for r in dn_f if r["key"].startswith("9c01"))
    n9801 = sum(1 for r in dn_f if r["key"].startswith("9801"))
    nid = len(dn_f) - n9c01 - n9801
    if (n9c01, n9801, nid) != (EXPECT_FAM_DOWN_9C01, EXPECT_FAM_DOWN_9801,
                               EXPECT_FAM_DOWN_ID):
        die("down composition %d/%d/%d (9c01/9801/msg-id) != R2 v1.1 %d/%d/%d"
            % (n9c01, n9801, nid, EXPECT_FAM_DOWN_9C01, EXPECT_FAM_DOWN_9801,
               EXPECT_FAM_DOWN_ID))

    for r in sorted(fams.values(), key=lambda r: (r["dir"], r["key"])):
        r["evidence"] = [{
            "kind": "golden", "ref": SRC_REF, "sha256": EXPECT_SHA,
        }]
    families = sorted(fams.values(), key=lambda r: (r["dir"], r["key"]))
    out = {
        "meta": {
            "tool": "tools/golden_census.py",
            "repo": "tx2-go-re @ 1b9819c",
            "rules": "R2 v1.1 (golden-rules-v1.1.md 2026-12-26; "
                     "golden-w1-20261226.md R1/R3-R8)",
            "source": SRC_REF, "source_sha256": EXPECT_SHA,
            "session": "golden-session-1222 (ORIG 1222, account v) — single "
                       "session, do not generalize (R6)",
            "frames_total": EXPECT_TOTAL, "up": n_up, "down": n_down,
            "logical_up": log_up, "logical_down": log_down,
            "families_up": len(up_f), "families_down": len(dn_f),
            "status_rule": "R4: golden-only source -> all inferred; promotion "
                           "is Manager+Qwen4 scope",
            "keying_note": "R2 v1.1 §2: up prefix4|len (36; inner0 kept as "
                           "refine stat — b8 envelopes share one envelope per "
                           "op set, keying by env|inner0|len would explode 36 "
                           "into 236). down 9c01|ack (15B trailer 01, 28928) + "
                           "9c01|<op>|<len> (50 ops, 119 forms, 11572) + "
                           "9801|<len> (10 x386, 39 x2) + plain/mercury "
                           "msg-id prefix4 (22 00xx ids + a4ff, 79 frames, "
                           "len_variants[]) = 145. count_logical = (t,dir,hex)"
                           " dedup — flow proxy 32201<->56519 mirrors "
                           "phase1/phase2 byte-for-byte; flow is NOT a family "
                           "dimension.",
        },
        "families": families,
    }
    with open(OUT_JSON, "w") as fh:
        json.dump(out, fh, ensure_ascii=False, indent=1)
        fh.write("\n")

    # W2 stats MD
    def top20(rows):
        rows = sorted(rows, key=lambda r: (-r["count_recorded"], r["key"]))[:20]
        lines = ["| key | count_recorded | count_logical | first_t | last_t | class | handler |",
                 "|---|---|---|---|---|---|---|"]
        for r in rows:
            lines.append("| `%s` | %d | %d | %s | %s | %s | %s |" % (
                r["key"], r["count_recorded"], r["count_logical"],
                r["first_t"], r["last_t"], r["class"], r["handler"] or "—"))
        return lines

    cls_rows = {}
    for r in families:
        c = cls_rows.setdefault(r["class"], [0, 0, 0])  # up_f, dn_f, frames
        c[0] += r["dir"] == "up"
        c[1] += r["dir"] == "down"
        c[2] += r["count_recorded"]
    md = []
    md.append("# Golden W2 Census（GP-04/GP-05，R2 v1.1 重算）\n")
    md.append("- 產出：`tools/golden_census.py`（tx2-go-re @ `1b9819c`，worktree "
              "`tx2-go-re-wt-gp04` / `chore/golden-census`）；規則：**R2 v1.1** "
              "（`golden-rules-v1.1.md` 2026-12-26 Manager 裁定，取代 W1 R2；"
              "其餘 R1/R3-R8 續用）")
    md.append("- 來源：`%s` sha256 `%s`（已驗）" % (SRC_REF, EXPECT_SHA))
    md.append("- 驗證：frames 72054 ✓、up 31087 ✓、down 40967 ✓、len*2==len(hex) "
              "×72054 ✓、logical（(t,dir,hex) 去重）up **21209** / down **22863** ✓"
              "（＝ R2 v1.1 §1 鏡像去重）、家族 up **36** ＋ down **145** ＝ 181 ✓"
              "（＝ R2 v1.1 正典；組成 9c01 120 ＋ 9801 2 ＋ plain/mercury msg-id 23）\n")
    md.append("## 家族計數與分類分佈\n")
    md.append("| class | up 族 | down 族 | 幀數(recorded) |")
    md.append("|---|---|---|---|")
    for c in sorted(cls_rows, key=lambda c: (-cls_rows[c][2], c)):
        u, d, n = cls_rows[c]
        md.append("| %s | %d | %d | %d |" % (c, u, d, n))
    md.append("")
    md.append("## 上行前 20 族\n")
    md += top20(up_f)
    md.append("")
    md.append("## 下行前 20 族\n")
    md += top20(dn_f)
    md.append("")
    md.append("## 上行族 inner0 分佈（R2 v1.1 refine 欄；>1 個 inner0 的族，"
              "每族顯示前 8 個）\n")
    md.append("| key | 族數 | inner0 分佈 |")
    md.append("|---|---|---|")
    for r in sorted(up_f, key=lambda r: r["key"]):
        if len(r["inner0"]) > 1:
            items = sorted(r["inner0"].items(),
                           key=lambda kv: (-kv[1], kv[0]))
            shown = " ".join("`%s`×%d" % (k, v) for k, v in items[:8])
            if len(items) > 8:
                shown += " …+%d more" % (len(items) - 8)
            md.append("| `%s` | %d | %s |" % (r["key"], len(items), shown))
    md.append("")
    md.append("## plain/mercury msg-id 族（len 變體不入 key，列 len_variants）\n")
    md.append("| key | count_recorded | count_logical | len_variants | class |")
    md.append("|---|---|---|---|---|")
    for r in sorted(dn_f, key=lambda r: r["key"]):
        if "len_variants" in r:
            md.append("| `%s` | %d | %d | %s | %s |" % (
                r["key"], r["count_recorded"], r["count_logical"],
                "/".join(str(v) for v in r["len_variants"]), r["class"]))
    md.append("")
    md.append("## 口徑註記（R5/R6/R7，R2 v1.1）\n")
    md.append("- keying：見 JSON `meta.keying_note`。R2 v1.1 下行三空間：9c01（ack "
              "與 op|len 分族）、9801（len 分族）、其餘 plain／mercury 以 msg-id 為族"
              "（len 變體列 `len_variants[]`，如 0082 有 37/38/47/49 四變體）；"
              "23 個 msg-id 含 a4ff。flow（proxy/phase1/phase2）不是分族維度。")
    md.append("- class＝R3 閉集；判別照 1b9819c：`isAck9c01`（framelog.go:355）、"
              "`b8Inner`（:336）、`isOpaqueMovementBundle`（server_login.go:584）、"
              "b8 switch（server_login.go:693）、`frameNames`（framelog.go:31）。"
              "handler＝已定位的 1b9819c 函數 file:line，未定位者空串（提案欄，R5）。")
    md.append("- status 全數 `inferred`（R4：單側 golden 來源）；evidence 帶 "
              "frames.json 完整 sha256（R7）。")
    md.append("- 本票不改 protocol.json 結構以外的 Go 碼／測試、不碰 capture/**（R6）；"
              "protocol.json v2 由 `tools/golden_protocol_build.py` 自本報告生成。")
    with open(OUT_MD, "w") as fh:
        fh.write("\n".join(md) + "\n")

    print("census OK: %d frames (up %d / down %d), logical up %d / down %d, "
          "families up %d + down %d = %d"
          % (len(frames), n_up, n_down, log_up, log_down,
             len(up_f), len(dn_f), len(families)))
    print("wrote %s" % OUT_JSON)
    print("wrote %s" % OUT_MD)


if __name__ == "__main__":
    main()
