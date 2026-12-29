#!/usr/bin/env python3
"""ORIG 復刻台帳生成器：protocol.json 族 × docs/orig-parity-domains.json → docs/orig-parity-ledger.md。"""
import argparse
import json
import re
import sys
from pathlib import Path

DOMAINS = ("world", "move_mount", "combat_monster", "npc_quest", "skill_attr",
           "item_shop", "land_house", "auction_social", "unknown")
EVIDENCE_RE = re.compile(r"^(aoci:|decomp:|golden:|src:|run:)")
SCHEMA = "orig-parity-domains-v1"


def load_families(repo):
    proto = json.loads((Path(repo) / "protocol.json").read_text())
    fams = proto["families"]
    return list(fams["uplink"]) + list(fams["downlink"])


def load_domains(path):
    path = Path(path)
    if not path.exists():
        return {"families": {}}
    doms = json.loads(path.read_text())
    if doms.get("schema") != SCHEMA:
        raise SystemExit(f"bad schema {doms.get('schema')!r} in {path}")
    return doms


def build_rows(families, domains):
    known = domains.get("families", {})
    rows = []
    for f in families:
        d = known.get(f["key"], {})
        rows.append({
            "key": f["key"], "dir": f["dir"], "recorded": f.get("count_recorded"),
            "class": f.get("class", ""), "handler": f.get("handler", ""),
            "status": f.get("status", ""),
            "domain": d.get("domain", "unclassified"),
            "feature": d.get("feature", ""), "evidence": d.get("evidence", ""),
        })
    return rows


def validate(rows, families, domains):
    probs = []
    keys = [f["key"] for f in families]
    seen = set()
    for k in keys:
        if k in seen:
            probs.append(f"DUP_KEY {k}")
        seen.add(k)
    fam_keys = set(keys)
    for r in rows:
        if r["domain"] == "unclassified":
            probs.append(f"UNCLASSIFIED {r['key']}")
        elif r["domain"] not in DOMAINS:
            probs.append(f"BAD_DOMAIN {r['key']} {r['domain']}")
        if r["domain"] == "unknown" and (not r["feature"] or not r["evidence"]):
            probs.append(f"UNKNOWN_NO_EVIDENCE {r['key']}")
        if r["evidence"] and not EVIDENCE_RE.match(r["evidence"]):
            probs.append(f"BAD_EVIDENCE {r['key']}")
    for k in sorted(domains.get("families", {})):
        if k not in fam_keys:
            probs.append(f"STALE_KEY {k}")
    return probs


def render_markdown(rows):
    up = sum(1 for r in rows if r["dir"] == "up")
    uncls = sum(1 for r in rows if r["domain"] == "unclassified")
    lines = [
        "# ORIG 復刻台帳",
        "",
        f"total={len(rows)} up={up} down={len(rows) - up} unclassified={uncls} "
        f"verified={sum(1 for r in rows if r['status'] == 'verified')} "
        f"inferred={sum(1 for r in rows if r['status'] == 'inferred')}",
        "",
    ]
    present = {r["domain"] for r in rows}
    ordered = [d for d in DOMAINS if d in present] + sorted(present - set(DOMAINS))
    for dom in ordered:
        lines += [f"## {dom}", "",
                  "| key | dir | recorded | class | handler | status | feature | evidence |",
                  "|---|---|---|---|---|---|---|---|"]
        for r in rows:
            if r["domain"] != dom:
                continue
            lines.append(
                f"| {r['key']} | {r['dir']} | {r['recorded']} | {r['class']} "
                f"| {r['handler'] or '—'} | {r['status']} | {r['feature']} | {r['evidence']} |")
        lines.append("")
    return "\n".join(lines)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--repo", type=Path, default=Path(__file__).resolve().parent.parent)
    ap.add_argument("--domains", type=Path, default=None)
    ap.add_argument("--out", type=Path, default=None)
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args(argv)
    domains_path = args.domains or args.repo / "docs" / "orig-parity-domains.json"
    out_path = args.out or args.repo / "docs" / "orig-parity-ledger.md"
    fams = load_families(args.repo)
    doms = load_domains(domains_path)
    rows = build_rows(fams, doms)
    probs = validate(rows, fams, doms)
    if args.check:
        for p in probs:
            print(p, file=sys.stderr)
        return 1 if probs else 0
    out_path.write_text(render_markdown(rows))
    print(f"wrote {out_path} rows={len(rows)} problems={len(probs)}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
