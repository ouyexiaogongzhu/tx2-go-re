#!/usr/bin/env bash
# stage-data.sh — idempotently stage static data for the tx2-go-re *data loaders
# into <repo>/data/. Run from anywhere; resolves the repo root from its own path.
#
# Loader -> input mapping (from the implemented loaders' search paths):
#   itemdata    item_attr.json            (exports/item_attr.json)
#   skilldata   skills.json               (exports/skills.json)
#   monsterdata monsters.json             (conv-tables/monsters.json)
#               monster_skills.json       (conv-tables/exports/monster_skills.json)
#   dropdata    loot.json                 (exports/content/loot.json)
#   questdata   spawns.json               (exports/content/spawns.json)
#   npcdata     npc/*.json                (v1.1 distro data/npc/)
#   guidenpc    npc/*.json + npc_override.json (v1.1 distro data/npc/ + bin/conf/)
#   store       schema.sql                (v1.1 distro data/schema.sql)
#   config      ports.xml                 (v1.1 distro data/ports.xml)
#   tw2game     worldclock.json           (v1.1 distro data/)
#
# Missing upstream (no source exists anywhere yet — loaders tolerate absence):
#   item_visual.json weapon_alias.json quest_fixed.json quest_henshin.json
#   quest_bonus.json quest_bonus_exp.json quest_items.json skill_forms.json
#   skill_states.json skill_souls.json pet_beasts.json monster_protos.json
#   rate_model.json quest_need.json boats.json stones.json dak.json
#   shops.json itemtips.json
# leveldata/itemrepair are pure-function packages: no input files by design.
set -euo pipefail

HERE="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT="$(cd "$HERE/.." && pwd)"
DST="$ROOT/data"
EXPORTS="/home/vincent/rea-work/tx2/exports"
CONV="/home/vincent/rea-work/tx2/conv-tables"
V11="/home/vincent/code/tx2djserver/tw2106serverc-v1.1"

mkdir -p "$DST/npc" "$DST/content"

staged=0
missing=0

# stage <src> <dst...>: copy when src exists and differs; report otherwise.
stage() {
  local src="$1"; shift
  local dst="$1"
  if [[ ! -e "$src" ]]; then
    echo "MISSING  $dst  (want $src)"
    missing=$((missing+1))
    return 0
  fi
  if [[ -e "$dst" ]] && cmp -s "$src" "$dst"; then
    echo "ok       $dst (unchanged)"
    staged=$((staged+1))
    return 0
  fi
  cp -f "$src" "$dst"
  echo "staged   $dst  <- $src"
  staged=$((staged+1))
}

# ---- itemdata / skilldata / monsterdata / dropdata / questdata -------------
stage "$EXPORTS/item_attr.json"            "$DST/item_attr.json"
stage "$EXPORTS/skills.json"               "$DST/skills.json"
stage "$CONV/monsters.json"                "$DST/monsters.json"
stage "$CONV/exports/monster_skills.json"  "$DST/monster_skills.json"
stage "$EXPORTS/content/loot.json"         "$DST/loot.json"
stage "$EXPORTS/content/spawns.json"       "$DST/spawns.json"
stage "$EXPORTS/content/quest_chains.json" "$DST/quest_chains.json"
stage "$EXPORTS/content/quest_chain_graph.json" "$DST/quest_chain_graph.json"
stage "$EXPORTS/content/balance_warnings.json"  "$DST/balance_warnings.json"
stage "$EXPORTS/content/stats.json"        "$DST/stats.json"

# ---- npcdata / guidenpc -----------------------------------------------------
if [[ -d "$V11/data/npc" ]]; then
  for f in "$V11"/data/npc/*.json; do
    [[ -e "$f" ]] || continue
    cp -f "$f" "$DST/npc/$(basename "$f")"
  done
  echo "staged   $DST/npc/*.json  <- $V11/data/npc/"
  staged=$((staged+1))
else
  echo "MISSING  npc/*.json  (want $V11/data/npc/)"
  missing=$((missing+1))
fi
stage "$V11/bin/conf/npc_override.json" "$DST/npc_override.json"

# ---- round 3A: export_r4 definitions (authoritative when present) -----------
R4="$HOME/scratch/tx2dj/export_r4"
if [[ -d "$R4" ]]; then
  if [[ -e "$R4/drops_rate_model_r4.json" ]]; then
    cp -f "$R4/drops_rate_model_r4.json" "$DST/rate_model.json"
    echo "staged   $DST/rate_model.json <- export_r4"
  fi
  # skills.json / loot.json / quest_*.json merged by tools/stage_r4.py (idempotent);
  # re-run merge so the exports staging above never wins.
  if [[ -x /usr/bin/python3 ]]; then
    TX2GO_ROOT="$ROOT" python3 "$ROOT/tools/stage_r4.py" >/dev/null 2>&1 && echo "staged   $DST/{skills,loot,quest_*}.json <- export_r4 merge" || echo "WARN stage_r4 merge failed"
  fi
fi

# ---- store / config / worldclock --------------------------------------------
stage "$V11/data/schema.sql"      "$DST/schema.sql"
stage "$V11/data/ports.xml"       "$DST/ports.xml"
stage "$V11/data/worldclock.json" "$DST/worldclock.json"
stage "$V11/data/rate_mul.xml"    "$DST/rate_mul.xml"

# ---- spawned-monster persistence (server reads TW2_SPAWNED_DIR/spawned_N.json)
mkdir -p "$DST/spawned"
if compgen -G "$V11/data/spawned_monsters_*.json" > /dev/null; then
  for f in "$V11"/data/spawned_monsters_*.json; do
    n="$(basename "$f")"; n="${n#spawned_monsters_}"; n="${n%.json}"
    cp -f "$f" "$DST/spawned/spawned_${n}.json"
  done
  echo "staged   $DST/spawned/spawned_*.json  <- $V11/data/spawned_monsters_*.json"
  staged=$((staged+1))
fi

# ---- known-missing upstream inputs (loaders tolerate absence) ----------------
for m in item_visual.json weapon_alias.json quest_fixed.json quest_henshin.json \
         quest_bonus.json quest_bonus_exp.json quest_items.json skill_forms.json \
         skill_states.json skill_souls.json pet_beasts.json monster_protos.json \
         rate_model.json quest_need.json boats.json stones.json dak.json \
         shops.json itemtips.json; do
  echo "MISSING  $m  (no upstream source found; loader search paths documented in stage-data.sh header)"
  missing=$((missing+1))
done

echo "stage-data: staged=$staged missing=$missing root=$ROOT"