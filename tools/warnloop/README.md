# warnloop

Mechanical revision of batch draft Go files using reviewer **WARN** lines (TSV). No LLM calls—only deterministic fixes for six fixed categories; everything else is **DEFER** for human follow-up.

## WARN categories

| Category | Action |
|----------|--------|
| `GOFMT` | Run `gofmt -w` on the draft |
| `PKGNAME` | Set `package` to the name in **note** (e.g. `main`) |
| `NOIMPORT` | Add `fmt` / `strings` / `strconv` if **note** implies one; otherwise DEFER |
| `DEADCODE` | Remove the single statement immediately after a `return` (conservative) |
| `TYPECAST` | Replace once using **note** `old => new` (or `->`) |
| `COMPLEX` | Always DEFER |

Input TSV columns: `file`, `category`, `note` (tab-separated). **file** is relative to `--drafts` unless absolute.

## CLI

From this directory (`tools/warnloop/`):

```bash
python3 -m warnloop apply --warns warns.tsv --drafts /path/to/drafts --dry-run --result result.tsv
python3 -m warnloop apply --warns warns.tsv --drafts /path/to/drafts --write --result result.tsv
python3 -m warnloop stats --result result.tsv
```

- **`--write`**: copies each changed file to `<file>.bak` before editing; runs `gofmt -w`, then checks `gofmt -l` (restores backup on failure).
- **`--dry-run`**: reports **APPLIED** / **DEFER** / **FAIL** without writing (GOFMT uses `gofmt` on stdin only).

Output **result.tsv**: `file`, `category`, `action` (`APPLIED` | `DEFER` | `FAIL`), `detail`.

## Tests

Requires `go`’s `gofmt` on `PATH` for GOFMT integration tests.

```bash
cd tools/warnloop
python3 -m pytest -q
```

## Layout

- `warnloop/` — package (`apply`, `stats`, `handlers`, `cli`)
- `tests/` — pytest (one case per category, plus DEFER and post-gofmt validation)