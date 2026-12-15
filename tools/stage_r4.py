#!/usr/bin/env python3
# Stage export_r4 definitions into tx2-go-re/data/ (round 3A).
import csv, json, os, shutil, collections

ROOT = os.environ.get('TX2GO_ROOT', '/home/vincent/rea-work/tx2-go-re')
R4 = '/home/vincent/scratch/tx2dj/export_r4'
DATA = os.path.join(ROOT, 'data')
os.makedirs(DATA, exist_ok=True)

# --- 1. rate model ---
shutil.copy(os.path.join(R4, 'drops_rate_model_r4.json'), os.path.join(DATA, 'rate_model.json'))
print('rate_model.json staged')

# --- 2. skills: merge skills_r4.csv levels into data/skills.json ---
skills = {}
base_p = os.path.join(DATA, 'skills_base.json')
cur_p = os.path.join(DATA, 'skills.json')
if not os.path.exists(base_p):
    shutil.copy(cur_p, base_p)
with open(base_p, encoding='utf-8') as f:
    doc = json.load(f)
for s in doc.get('skills', []):
    skills[s['id']] = s

nlev = 0
with open(os.path.join(R4, 'skills_r4.csv'), encoding='utf-8-sig') as f:
    for row in csv.DictReader(f):
        sid = int(row['skill_id'])
        s = skills.setdefault(sid, {'id': sid, 'name': '', 'school': 0, 'diff': 0, 'hard': 0,
                                     'row': 0, 'type': 0, 'ispk': 0, 'apper': []})
        lv = {
            'cast_ms': int(row['cast_ms'] or 0),
            'range_m': int(row['range_m'] or 0),
            'recover_ms': int(row['aco_ms'] or 0),
            'cool_ms': int(row['cool_ms'] or 0),
            'sp': int(row['sp_cost'] or 0),
            'might': row['might'],
            'dmgtp': int(row['dmgtp'] or 0),
            'targ_type': int(row['targ_type'] or 0),
            'targ_camp': int(row['targ_camp'] or 0),
            'targ_switch': 0,
            'ctm_sec': int(row['state_time_sec'] or 0),
            'clv': int(row['level_idx'] or 0),
        }
        s.setdefault('levels', []).append(lv)
        nlev += 1

doc['skills'] = [skills[k] for k in sorted(skills)]
doc['meta'] = doc.get('meta', {})
doc['meta']['r4_staged'] = 'skills_r4.csv levels=%d skills=%d (round 3A)' % (nlev, len(skills))
with open(os.path.join(DATA, 'skills.json'), 'w', encoding='utf-8') as f:
    json.dump(doc, f, ensure_ascii=False, indent=1)
print('skills.json merged: %d skills, %d level rows' % (len(skills), nlev))

# --- 3. quests: quests_r4.csv -> quest_bonus/quest_bonus_exp/quest_items ---
bonus, bonus_exp, items = {}, {}, {}
def parse_items(spec):
    out = []
    for part in (spec or '').replace('，', ',').split(','):
        part = part.strip()
        if not part:
            continue
        if 'x' in part:
            a, b = part.split('x', 1)
        elif '*' in part:
            a, b = part.split('*', 1)
        else:
            a, b = part, '1'
        try:
            out.append({'ID': int(a), 'Count': int(b)})
        except ValueError:
            pass
    return out

nq = 0
with open(os.path.join(R4, 'quests_r4.csv'), encoding='utf-8-sig') as f:
    for row in csv.DictReader(f):
        qid = int(row['quest_id'])
        k = 'q%d' % qid
        nq += 1
        be = int(float(row['bonus_exp'] or 0))
        bm = int(float(row['bonus_money'] or 0))
        if be:
            bonus_exp[k] = be
        if bm:
            bonus[k] = {'money': bm}
        need = parse_items(row.get('need_items'))
        gain = parse_items(row.get('gain_items'))
        bonus_items = parse_items(row.get('bonus_items'))
        if need or gain or bonus_items:
            items[k] = {'need': need, 'gain': gain + bonus_items}

for name, obj in [('quest_bonus.json', bonus), ('quest_bonus_exp.json', bonus_exp), ('quest_items.json', items)]:
    with open(os.path.join(DATA, name), 'w', encoding='utf-8') as f:
        json.dump(obj, f, ensure_ascii=False)
print('quest defs staged: %d quests (bonus=%d exp=%d items=%d)' % (nq, len(bonus), len(bonus_exp), len(items)))

# --- 4. drops: drops_r4.csv merged into loot.json ---
loot = {}
lp = os.path.join(DATA, 'loot.json')
if os.path.exists(lp):
    with open(lp, encoding='utf-8') as f:
        loot = json.load(f)
nd = 0
kinds = collections.Counter()
with open(os.path.join(R4, 'drops_r4.csv'), encoding='utf-8-sig') as f:
    for row in csv.DictReader(f):
        mid = int(row['monster_id'])
        kind = (row['kind'] or 'drops').strip()
        kinds[kind] += 1
        src = {'soul': 'soul', 'quest': 'quest'}.get(kind, 'drops')
        entry = {
            'monster_id': mid,
            'item_id': int(row['item']),
            'prob': int(row['rate_bps'] or 0),
            'count': 1,
            'source': src,
        }
        rows = loot.setdefault(str(mid), [])
        # replace same item+source rows from r4
        rows = [r for r in rows if not (r['item_id'] == entry['item_id'] and r['source'] == src)]
        rows.append(entry)
        loot[str(mid)] = rows
        nd += 1
with open(lp, 'w', encoding='utf-8') as f:
    json.dump(loot, f, ensure_ascii=False)
print('loot.json merged: %d r4 rows into %d monsters, kinds=%s' % (nd, len(loot), dict(kinds)))