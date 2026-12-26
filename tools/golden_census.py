#!/usr/bin/env python3
"""GP-04 golden family census — W1 rules-book v1 (R2/R3/R5/R6/R7).

Reads capture/golden-session-1222/analysis/frames.json (L1 derivative,
sha256-locked), groups frames into protocol families, classifies each family
per the 1b9819c code rules, writes the census JSON + the GP-05 stats MD.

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
EXPECT_FAM_UP, EXPECT_FAM_DOWN = 36, 83  # golden-w1-baseline.json primary.families
SRC_REF = "capture/golden-session-1222/analysis/frames.json"
SRC_SHA16 = EXPECT_SHA[:16]  # R7: evidence sha is first 16 hex
OUT_JSON = "/home/vincent/rea-work/tx2/reports/golden-census-families.json"
OUT_MD = "/home/vincent/rea-work/tx2/reports/golden-w2-census.md"

SL = "src/internal/server/server_login.go"
# handler anchors verified against 1b9819c working tree (grep -n "func ...")
HANDLER = {
    "onLoginPacket": f"{SL}:28",
    "onBaseAppPacket": f"{SL}:221",
    "chan98Frame": f"{SL}:358",
    "b8AckFrame": f"{SL}:521",
    "manifestBurstWalk": f"{SL}:542",
    "onB8Channel": f"{SL}:598",
    "onLoginPacketLocked": f"{SL}:51",
    "onAccountLogin": f"{SL}:1630",
    "onC2SSubSlot": f"{SL}:3426",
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
        # enableEntities IE → same path as channel kind 0x08
        return "dispatch:onC2SSubSlot", HANDLER["onC2SSubSlot"]
    return "other:onB8Channel", HANDLER["onB8Channel"]  # generic IE-split path


def classify_down(p):
    if p[0] == 0x9C and p[1] == 0x01:
        if len(p) == 15 and p[14] == 0x01:  # framelog.go isAck9c01
            return "opaque-ack", HANDLER["b8AckFrame"], None
        if len(p) >= 7:  # nested mercury op at pkt[6] (framelog.go frameOp)
            op = p[6]
            cls = "dispatch:" + FRAME_NAMES[op] if op in FRAME_NAMES else "unknown"
            return cls, "", "%02x" % op
        return "unknown", "", ""
    if p[0] == 0x98 and p[1] == 0x01:
        if len(p) == 10:  # chan98Frame 10B builder shape
            return "dispatch:chan98Frame", HANDLER["chan98Frame"], None
        return "unknown", "", None
    if p[0] == 0xA4:
        # a4ff loginReply echoes the a1 requestId (server_login.go:44)
        return "dispatch:onLoginPacketLocked", HANDLER["onLoginPacketLocked"], None
    if p[0] == 0x00:
        if p[1] in FRAME_NAMES:
            return "dispatch:" + FRAME_NAMES[p[1]], "", None
        return "unknown", "", None
    return "unknown", "", None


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

    fams = {}  # group key -> record being accumulated
    mix = {}  # group key -> Counter of per-frame inner0 (up) / op (down 9c01)
    n_up = n_down = 0
    for idx, f in enumerate(frames):
        p = bytes.fromhex(f["hex"])
        d = f["dir"]
        if d == "up":
            n_up += 1
            env = p[:2].hex()
            inner = b8_inner(p)
            i0 = inner[0] if inner else (p[1] if len(p) > 1 else -1)
            gkey = (env, f["len"])  # baseline parity: up families = env x len
            key = "%s|%02x|%d" % (env, i0, f["len"])
            cls, handler = classify_up(p)
            op = None
            mix.setdefault(gkey, {})[i0] = mix.get(gkey, {}).get(i0, 0) + 1
        else:
            n_down += 1
            env = p[:2].hex()
            if p[0] == 0x00:
                gkey = (env,)  # mercury: msg id is the family; len is per-instance
                key = env
            else:
                gkey = (env, f["len"])
                key = "%s|%d" % (env, f["len"])
            cls, handler, op = classify_down(p)
            if op:  # 9c01 non-ack inner op histogram (acks/short frames skip)
                v = int(op, 16)
                mix.setdefault(gkey, {})[v] = mix.get(gkey, {}).get(v, 0) + 1
        r = fams.get(gkey)
        if r is None:
            r = fams[gkey] = {
                "key": key, "dir": d, "count": 0, "first_t": f["t"],
                "last_t": f["t"], "sample_hex": f["hex"],
                "inner_prefix": f["hex"][:16], "class": cls, "handler": handler,
                "status": "inferred", "sample_idx": idx,
            }
            if op is not None:
                r["op"] = op
            elif d == "down" and p[0] == 0x9C and p[1] == 0x01:
                r["op"] = ""  # ack family: op field present but empty
        r["count"] += 1
        r["last_t"] = f["t"]

    if n_up != EXPECT_UP or n_down != EXPECT_DOWN:
        die("up/down %d/%d != %d/%d" % (n_up, n_down, EXPECT_UP, EXPECT_DOWN))
    up_f = [r for r in fams.values() if r["dir"] == "up"]
    dn_f = [r for r in fams.values() if r["dir"] == "down"]
    if len(up_f) != EXPECT_FAM_UP or len(dn_f) != EXPECT_FAM_DOWN:
        die("family counts %d/%d != baseline %d/%d"
            % (len(up_f), len(dn_f), EXPECT_FAM_UP, EXPECT_FAM_DOWN))

    for r in sorted(fams.values(), key=lambda r: (r["dir"], r["key"])):
        r["evidence"] = [{
            "kind": "golden", "ref": "%s:frame%d" % (SRC_REF, r.pop("sample_idx")),
            "sha256": SRC_SHA16,
        }]
    families = sorted(fams.values(), key=lambda r: (r["dir"], r["key"]))
    out = {
        "meta": {
            "tool": "tools/golden_census.py",
            "repo": "tx2-go-re @ 1b9819c",
            "rules": "W1 rules-book v1 (golden-w1-20261226.md R2/R3/R5/R6/R7)",
            "source": SRC_REF, "source_sha256": EXPECT_SHA,
            "session": "golden-session-1222 (ORIG 1222, account v) — single "
                       "session, do not generalize (R6)",
            "frames_total": EXPECT_TOTAL, "up": n_up, "down": n_down,
            "families_up": len(up_f), "families_down": len(dn_f),
            "status_rule": "R4: golden-only source -> all inferred; promotion "
                           "is Manager+Qwen4 scope",
            "keying_note": "up: group (env,len), key=env|inner0(sample)|len; "
                           "down channel: (prefix4,len); down [00][id] mercury: "
                           "id-only key (len is per-instance). R2-literal "
                           "prefix4|len would give down 89 — the id merge (-6: "
                           "0008/0080/0081/0082 len variants) is required to "
                           "reproduce baseline families down=83; flagged for "
                           "rules-book amendment. 9c01 non-ack carries op=sample "
                           "pkt[6] (50 distinct ops in this session); 10B b801 "
                           "polls have inner0=seq LSB, not an op byte.",
        },
        "families": families,
    }
    with open(OUT_JSON, "w") as fh:
        json.dump(out, fh, ensure_ascii=False, indent=1)
        fh.write("\n")

    # GP-05 stats MD
    def top20(rows):
        rows = sorted(rows, key=lambda r: (-r["count"], r["key"]))[:20]
        lines = ["| key | count | first_t | last_t | class | handler |",
                 "|---|---|---|---|---|---|"]
        for r in rows:
            lines.append("| `%s` | %d | %s | %s | %s | %s |" % (
                r["key"], r["count"], r["first_t"], r["last_t"],
                r["class"], r["handler"] or "—"))
        return lines

    cls_rows = {}
    for r in families:
        c = cls_rows.setdefault(r["class"], [0, 0, 0])  # up_f, dn_f, frames
        c[0] += r["dir"] == "up"
        c[1] += r["dir"] == "down"
        c[2] += r["count"]
    md = []
    md.append("# Golden W2 Census（GP-04/GP-05）\n")
    md.append("- 產出：`tools/golden_census.py`（tx2-go-re @ `1b9819c`，worktree "
              "`tx2-go-re-wt-gp04` / `chore/golden-census`）；規則：W1 規則書 v1 "
              "（`golden-w1-20261226.md` R2/R3/R5/R6/R7）")
    md.append("- 來源：`%s` sha256 `%s`（已驗）" % (SRC_REF, EXPECT_SHA))
    md.append("- 驗證：frames 72054 ✓、up 31087 ✓、down 40967 ✓、len*2==len(hex) "
              "×72054 ✓、家族 up **36** ＋ down **83** ＝ 119 ✓（＝ "
              "`golden-w1-baseline.json` primary.families）\n")
    md.append("## 家族計數與分類分佈\n")
    md.append("| class | up 族 | down 族 | 幀數 |")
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
    md.append("## 混合族（族內 inner0/op 不唯一；key/class/op 取樣本幀，細化屬 GP-08）\n")
    md.append("| key | 族內分佈 |")
    md.append("|---|---|")
    mixed = []
    for gkey, c in mix.items():
        if len(c) > 1:
            r = fams[gkey]
            dist = " ".join("%s×%d" % (v, c[v]) for v in sorted(c, key=lambda v: (-c[v], v)))
            mixed.append((r["dir"], r["key"], dist))
    for d, k, dist in sorted(mixed, key=lambda t: (t[0], t[1])):
        md.append("| `%s` | %s |" % (k, dist))
    md.append("")
    md.append("## 口徑註記（R5/R6/R7）\n")
    md.append("- keying：見 JSON `meta.keying_note`；下行 mercury 以 msg-id 為族是"
              "重現 baseline 83 的唯一原則性口徑（R2 字面 `prefix4|len` 得 89），"
              "已列規則書待修條目，由 Manager 定奪。")
    md.append("- class＝R3 閉集；判別照 1b9819c：`isAck9c01`（framelog.go:355）、"
              "`b8Inner`（:336）、`isOpaqueMovementBundle`（server_login.go:584）、"
              "b8 switch（server_login.go:693）、`frameNames`（framelog.go:31）。"
              "handler＝已定位的 1b9819c 函數 file:line，未定位者空串（提案欄，R5）。")
    md.append("- status 全數 `inferred`（R4：單側 golden 來源）；evidence 按 R7 帶 "
              "frames.json 指紋（前 16 hex）與樣本幀號。")
    md.append("- 本票不改 protocol.json（GP-08 範圍）、不改 Go 碼、不碰 capture/**（R6）。")
    with open(OUT_MD, "w") as fh:
        fh.write("\n".join(md) + "\n")

    print("census OK: %d frames (up %d / down %d), families up %d + down %d = %d"
          % (len(frames), n_up, n_down, len(up_f), len(dn_f), len(families)))
    print("wrote %s" % OUT_JSON)
    print("wrote %s" % OUT_MD)


if __name__ == "__main__":
    main()
