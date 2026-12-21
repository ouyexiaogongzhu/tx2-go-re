#!/usr/bin/env python3
"""Compose final re/audit-status-c6.tsv from c6-grades.tsv (cols: pkg,orig,addr,c_file,go_loc,grade,pair,evidence,go_canon)."""
import csv, os

C6 = '/home/vincent/rea-work/tx2-go-re-c6/re'

FIXED = {  # ORIG addrs whose semantic diff was fixed+tested in this slice (audit/c6 2026-12-21)
    '0x784aa0',  # Store.Login — reject mismatch / ErrNoPasswordSent / TW2_PWD_ENFORCE=0
    '0x778580',  # UpdateCharacterBirthplacePos — +spaceID +savedAt (ORIG SQL)
    '0x76d0a0',  # ReplaceActCodes — empty-table guard
    '0x76dd60',  # SetAccountActCode — empty-account guard
    '0x76dbe0',  # CountActCodes — batch gates WHERE usedAt IS NULL
    '0x7856e0',  # ShapeOfPwdSlot — ORIG labels/detection
    '0x7846c0',  # normalizeAccountName — trim/ASCII/hex acc_
    '0x7898a0',  # nowISO — local + .000 millis + literal Z
    '0x77c420',  # asString — bool true/false, float 'g'
    '0x771be0',  # waitPing — ORIG error text
}
CLEARED = {  # deep-read confirmed SEM-MATCH (const-pool / helper-fold false positives)
    '0x76f100', '0x76fb00', '0x77b460', '0x76e360', '0x770140', '0x76f360',
    '0x76fe40', '0x7764a0', '0x773a00', '0x785820',
    '0x780aa0', '0x782ac0', '0x782de0', '0x780ba0', '0x782c20', '0x782ee0',
    '0x76c900',
}
DIFF_KEEP = {  # confirmed semantic diffs NOT yet fixed
    '0x779a00',  # SaveShortcutMirror: ORIG BeginTx+DELETE tbl_Shortcut+row write vs Go single-row upsert
    '0x780cc0',  # StripFriendFromCharacterName: ORIG has friend-ledger writeback, Go pure string trim
}
DEFER_NOTE = {
    '0x779460': 'hex-string vs JSON storage suspected — needs ORIG Db-layer dump',
    '0x7888c0': 'char-cap check (角色数已达上限) suspected missing — cap may live in login layer',
    '0x788ec0': 'ORIG writes full tbl_Avatar row (15 cols), Go bumps avatarDbid only — signature-level',
    '0x787300': 'unreviewed',
    '0x771f60': 'unreviewed', '0x776800': 'unreviewed', '0x77f400': 'unreviewed',
    '0x7812c0': 'unreviewed', '0x783a60': 'New/waitPing reviewed; rest unreviewed',
    '0x77c8e0': 'unreviewed', '0x783fc0': 'unreviewed', '0x783300': 'unreviewed',
    '0x772fc0': 'user_version details unreviewed', '0x77e3e0': 'unreviewed',
    '0x77d640': 'unreviewed', '0x77d0a0': 'unreviewed', '0x77dc60': 'unreviewed',
    '0x7ea4c0': 'unreviewed', '0x7e6c60': 'parent buildCatalog reviewed shallow',
    '0x7e7c80': 'unreviewed',
}

raw = open(os.path.join(C6, 'c6-grades.tsv'), 'rb').read().replace(b'\r', b' ').decode('utf-8')
lines = raw.splitlines()
# repair rows broken by bare-LF inside evidence: 2-field continuation ("\t<go_canon>")
fixed = []
for l in lines:
    f = l.split('\t')
    if len(f) == 2 and f[0] == '' and fixed and len(fixed[-1]) == 8:
        fixed[-1].append(f[1])  # continuation carries the go_canon field
    if len(f) >= 2:
        fixed.append(f)
rows = [dict(zip(['pkg', 'orig', 'addr', 'c_file', 'go_loc', 'grade', 'pair', 'evidence', 'go_canon'],
                 (r + [''] * 9)[:9])) for r in fixed if len(r) == 9]
rows = [r for r in rows if r['grade'] != 'grade']  # drop duplicated header rows
resolved = {}
for ln in open(os.path.join(C6, 'c6-missing-resolved.tsv')):
    f = ln.rstrip('\n').split('\t')
    if len(f) >= 3:
        resolved[f[1]] = f[2]

counts = {}
with open(os.path.join(C6, 'audit-status-c6.tsv'), 'w') as out:
    out.write('\t'.join(['pkg', 'orig', 'addr', 'c_file', 'go_loc', 'grade', 'pair', 'evidence', 'go_canon']) + '\n')
    for r in rows:
        addr, orig, grade, ev = r['addr'], r['orig'], r['grade'], r['evidence']
        if grade == 'DIFF-CAND':
            if addr in FIXED:
                grade = 'SEM-FIXED'
                ev += ' | fixed 2026-12-21 audit/c6, slice test green'
            elif addr in CLEARED:
                grade = 'SEM-MATCH'
                ev += ' | deep-read: FP cleared (const-pool/helper fold)'
            elif addr in DIFF_KEEP:
                grade = 'SEM-DIFF'
            else:
                grade = 'DEFER-CORPUS'
                ev += ' | deferred: ' + DEFER_NOTE.get(addr, 'unreviewed candidate')
        elif grade == 'MATCH-CAND':
            grade = 'SEM-MATCH'
        elif grade == 'STUB-CAND':
            grade = 'STUB'
            if 'Tunnel' in orig:
                grade = 'STUB-CONFIRMED'
                ev += ' | ORIG has time+logg.Error body; Go empty stub — real gap, needs port'
        elif grade == 'MISSING-CAND':
            if resolved.get(orig) == 'FOUND-ELSEWHERE':
                grade = 'SEM-MATCH'
                ev += ' | found elsewhere (resolved)'
            else:
                grade = 'MISSING'
        elif grade == 'MANUAL':
            grade = 'MANUAL'
        counts[grade] = counts.get(grade, 0) + 1
        ev = (ev or '')
        gc = r.get('go_canon') or ''
        addr_s = addr or ''
        fields = [r['pkg'] or '', orig or '', addr_s, r['c_file'] or '', r['go_loc'] or '',
                  grade or '', r['pair'] or '', ev, gc]
        out.write('\t'.join(x.replace('\t', ' ') for x in fields) + '\n')
print(counts)
