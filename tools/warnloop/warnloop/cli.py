from __future__ import annotations

import argparse
import sys
from pathlib import Path


def main(argv: list[str] | None = None) -> int:
    argv = argv if argv is not None else sys.argv[1:]
    parser = argparse.ArgumentParser(prog="warnloop", description="Mechanical WARN revision for draft Go files")
    sub = parser.add_subparsers(dest="command", required=True)

    p_apply = sub.add_parser("apply", help="Apply WARN fixes to drafts")
    p_apply.add_argument("--warns", type=Path, required=True, help="WARN TSV (file, category, note)")
    p_apply.add_argument("--drafts", type=Path, required=True, help="Directory containing draft .go files")
    p_apply.add_argument("--result", type=Path, default=Path("result.tsv"), help="Output result TSV path")
    mode = p_apply.add_mutually_exclusive_group(required=True)
    mode.add_argument("--dry-run", action="store_true", help="Do not write files")
    mode.add_argument("--write", action="store_true", help="Write fixes and create .bak backups")

    p_stats = sub.add_parser("stats", help="Summarize result.tsv")
    p_stats.add_argument("--result", type=Path, required=True, help="result.tsv from apply")

    args = parser.parse_args(argv)

    if args.command == "apply":
        from .apply import run_apply

        if not args.warns.is_file():
            print(f"warns file not found: {args.warns}", file=sys.stderr)
            return 1
        if not args.drafts.is_dir():
            print(f"drafts dir not found: {args.drafts}", file=sys.stderr)
            return 1
        return run_apply(args.warns, args.drafts, args.result, write=args.write)

    if args.command == "stats":
        from .stats import run_stats

        if not args.result.is_file():
            print(f"result file not found: {args.result}", file=sys.stderr)
            return 1
        return run_stats(args.result)

    return 2


if __name__ == "__main__":
    raise SystemExit(main())