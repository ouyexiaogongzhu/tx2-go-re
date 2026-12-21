"""warnloop stats — summarize result.tsv."""

from __future__ import annotations

import csv
from collections import Counter
from pathlib import Path


def read_results(path: Path) -> list[tuple[str, str, str, str]]:
    rows: list[tuple[str, str, str, str]] = []
    with path.open(encoding="utf-8", newline="") as f:
        reader = csv.reader(f, delimiter="\t")
        for row in reader:
            if not row or all(not c.strip() for c in row):
                continue
            if row[0].strip().lower() == "file":
                continue
            while len(row) < 4:
                row.append("")
            rows.append((row[0], row[1], row[2], row[3]))
    return rows


def run_stats(result_path: Path) -> int:
    rows = read_results(result_path)
    by_category = Counter()
    by_action = Counter()
    by_cat_action: Counter[tuple[str, str]] = Counter()
    for _, cat, action, _ in rows:
        by_category[cat] += 1
        by_action[action] += 1
        by_cat_action[(cat, action)] += 1

    print(f"total\t{len(rows)}")
    print("by_category")
    for cat in sorted(by_category):
        print(f"  {cat}\t{by_category[cat]}")
    print("by_action")
    for act in sorted(by_action):
        print(f"  {act}\t{by_action[act]}")
    print("by_category_action")
    for (cat, act) in sorted(by_cat_action):
        print(f"  {cat}\t{act}\t{by_cat_action[(cat, act)]}")
    return 0