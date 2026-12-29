# v8 marker migration registry — the single source of marker truth for W8.
# Why: migrate_check (plan T8 Step2) reconciles v7->v8 per marker_id against
# exactly this list; census rules are documented in reports/w8-2026-12-29/.
# Census of v7 original /home/vincent/tx2-map-v7.html (sha256 236c60a97011ab07):
#   legend/historical symbols excluded: subtitle "✅⚠️❌＝實測覆蓋",
#   fig1/fig2 header "❓＝未證", note "v5 原標❓" (correction history, not a status).
#   Semantic markers: ❓7 / ❌14 / ⚠️10 = 31 occurrences over 31 entries
#   below (m07 edge annotation n=0; w-map anchor carries 2 ⚠️ symbols).
#   Raw char counts in v7 (❓10/❌15/⚠️11) include those 5 excluded symbols.
# Note: plan T8 Step2 quoted ❓12/❌7/⚠️8=27 from an earlier planning census;
# it does not reconcile 1:1 with the located original — per plan instruction
# the located original's actual census (31) is authoritative.

# Each entry: one anchor substring, asserted count==1 in v7.
# kind: mermaid (fig1/fig2 labels, HTML allowed) | html (canvas <div class=meta>/note)
#       | js (text inside JS string) — only affects the 查證中 suffix shape.
# resolved=True entries MUST have a row "resolved" in evidence/SUMMARY.md and an
# evidence/mX-*.md file, else build_v8 aborts (hard gate: no evidence -> no green).
# "new" = exact replacement for anchor in v8. "suffix" = appended after anchor for
# unresolved entries. n = marker symbols carried by the anchor (default 1).

MARKERS = [
    # ---- resolved (W7 evidence, SUMMARY.md) ----
    {"id": "m01-spawn-order", "kind": "mermaid", "resolved": True,
     "anchor": "順序❓未證",
     "new": "順序✅已證<br/>✅ src/cmd/tw2cluster/supervisor.go:151"},
    {"id": "m01-spawn-order", "kind": "mermaid", "resolved": True,
     "anchor": "spawn→全14類（順序❓）",
     "new": "spawn→全14類（順序✅）<br/>✅ src/cmd/tw2cluster/supervisor.go:151"},
    {"id": "m02-dialog-open-timing", "kind": "mermaid", "resolved": True,
     "anchor": "開啟時機❓",
     "new": "開啟時機✅已證<br/>✅ src/internal/dialogdb/dialogdb.go:62"},
    {"id": "m03-gm-server-construct", "kind": "mermaid", "resolved": True,
     "anchor": "有冇構建 Server❓",
     "new": "✅已證有構建 Server<br/>✅ src/cmd/tw2gm/main.go:46"},
    {"id": "m04-world-persist-knob", "kind": "mermaid", "resolved": True,
     "anchor": "⚠️TW2_WORLD_PERSIST",
     "new": "✅真knob＝TW2_WORLD_CLOCK_FILE/ClockFile<br/>✅ src/internal/worldclock/clock.go:75"},
    {"id": "m05-s1-variant-file", "kind": "html", "resolved": True,
     "anchor": "→存疑❓",
     "new": "→✅已證存在 ports-s1.xml(736B) <span class=\"ev\" title=\"evidence/m05-s1-variant-file.md\">src/cmd/svclib/svclib.go:75</span>"},
    {"id": "m06-gm-forward-write", "kind": "mermaid", "resolved": True,
     "anchor": "轉發未證❓",
     "new": "轉發✅已證<br/>✅ src/cmd/tw2gm/main.go:15"},
    {"id": "m07-teamask-direction", "kind": "mermaid", "resolved": True, "n": 0,
     # n=0: the edge annotation carries no census symbol (the historical
     # "v5 原標❓" note text is excluded from the census); still annotated green.
     "anchor": "TeamAsk envelope",
     "new": "TeamAsk 0x42 ✅map→cluster src/internal/cluster/impl.go:54"},
    {"id": "m08-actcode-not-in-roster", "kind": "mermaid", "resolved": True,
     "anchor": "啟動碼 ❌未啟動",
     "new": "啟動碼 ✅已證 roster不含（事實：未啟動不變）<br/>✅ src/cmd/tw2cluster/supervisor.go:91"},
    {"id": "m09-gjson-silent-load", "kind": "html", "resolved": True,
     "anchor": "<span class=\"b b-err\">❌</span>零載入日誌",
     "new": "<span class=\"b b-ok\">✅</span>載入靜默＝已證 <span class=\"ev\" title=\"evidence/m09-gjson-silent-load.md\">src/internal/itemdata/catalog.go:28</span>"},
    {"id": "m10-tlnavg-header-only", "kind": "html", "resolved": True,
     "anchor": "<span class=\"b b-warn\">⚠️</span>tl.navg僅24B疑空圖",
     "new": "<span class=\"b b-ok\">✅</span>tl.navg＝header-only已證 <span class=\"ev\" title=\"evidence/m10-tlnavg-header-only.md\">src/internal/navgrid/navgrid_test.go:66</span>"},

    # ---- unresolved: keep original marker + 查證中 note (T10/OBS lane) ----
    {"id": "q-dorm-no-edges", "kind": "mermaid", "resolved": False,
     "anchor": "無已證調用邊❓"},
    {"id": "x-cluster-zero-span", "kind": "html", "resolved": False,
     "anchor": "<span class=\"b b-err\">❌</span>零span"},
    {"id": "x-game-zero-span", "kind": "html", "resolved": False,
     "anchor": ">tw2game</div><div class=\"meta\">×1<br>📄live<br>❌零span</div>"},
    {"id": "x-chat-zero-span", "kind": "html", "resolved": False,
     "anchor": ">tw2chat</div><div class=\"meta\">×1<br>⚠️靜默<br>❌零span</div>"},
    {"id": "x-team-zero-span", "kind": "html", "resolved": False,
     "anchor": ">tw2team</div><div class=\"meta\">×1<br>⚠️靜默<br>❌零span</div>"},
    {"id": "x-actcode-log", "kind": "html", "resolved": False,
     "anchor": "P3加·❌log"},
    {"id": "x-dbmgr-archive-span", "kind": "html", "resolved": False,
     "anchor": "❌</span>存檔路徑零span"},
    {"id": "x-blackbox-no-dir", "kind": "html", "resolved": False,
     "anchor": "❌</span>目錄無存在＝無落地"},
    {"id": "x-archive-chain-span", "kind": "js", "resolved": False,
     "anchor": "存檔鏈⇒P2＋P4主修 ❌零span"},
    {"id": "x-tw2server-on-demand", "kind": "mermaid", "resolved": False,
     "anchor": "tw2server monolith ❌按需"},
    {"id": "x-actcodeq-off", "kind": "mermaid", "resolved": False,
     "anchor": "tw2actcodeq GUI ❌未啟動"},
    {"id": "x-mini-off", "kind": "mermaid", "resolved": False,
     "anchor": "tw2mini ❌未啟動"},
    {"id": "x-native-off", "kind": "mermaid", "resolved": False,
     "anchor": "tw2native ❌未啟動"},
    {"id": "w-map-silent", "kind": "html", "resolved": False, "n": 2,
     "anchor": ">tw2map</div><div class=\"meta\">⚠️靜默<br>⚠️零span發出</div>"},
    {"id": "w-chat-silent", "kind": "html", "resolved": False,
     "anchor": ">tw2chat</div><div class=\"meta\">×1<br>⚠️靜默<br>❌零span</div>",
     # same anchor as x-chat-zero-span: one annotation serves both symbols of the node
     "skip": "annotated by x-chat-zero-span"},
    {"id": "w-team-silent", "kind": "html", "resolved": False,
     "anchor": ">tw2team</div><div class=\"meta\">×1<br>⚠️靜默<br>❌零span</div>",
     "skip": "annotated by x-team-zero-span"},
    {"id": "w-dbmgr-log-silent", "kind": "html", "resolved": False,
     "anchor": "⚠️</span>log靜默（2874行全conn類）"},
    {"id": "w-wal-orphan", "kind": "html", "resolved": False,
     "anchor": "⚠️</span>孤兒WAL現場 · fd deleted"},
    {"id": "w-ini-bak", "kind": "html", "resolved": False,
     "anchor": "⚠️.bak殘留"},
    {"id": "w-otlp-map-zero-send", "kind": "html", "resolved": False,
     "anchor": "gate✓ map⚠️零發出 dbmgr(僅query)"},
]

# fig1 mermaid q-class nodes: all four carry resolved markers -> recolor to green.
CLASS_RECOLORS = [
    ("class a4 q", "class a4 res"),
    ("class g4 q", "class g4 res"),
    ("class h2 q", "class h2 res"),
    ("class e3 q", "class e3 res"),
]
CLASSDEF_Q = "classDef q fill:#ffebee,stroke:#c62828,color:#b71c1c"
CLASSDEF_RES = "  classDef res fill:#e8f5e9,stroke:#2e7d32,color:#1b5e20"

SUFFIX = {"mermaid": "<br/>⏳查證中", "html": "<span class=\"todo\">⏳查證中</span>",
          "js": "（查證中）"}

TITLE_OLD = "<title>tx2 服務拓撲 v7（v5＋Mermaid）</title>"
TITLE_NEW = "<title>tx2 服務拓撲 v8（v7＋證據驅動標記遷移）</title>"
SUBTITLE_OLD = "✅⚠️❌＝實測覆蓋</div>"
SUBTITLE_NEW = ("✅⚠️❌＝實測覆蓋 · <b>v8 標記遷移</b>：✅＋file:line＝證據檔已證"
                "（evidence/*.md）· ⏳查證中＝未解（T10/OBS lane）</div>")
CSS_INJECT = "<style>.ev{color:#2e7d32;font-size:10px}.todo{color:#e65100;font-size:10px;opacity:.85}</style>"

def summary_resolved(summary_text):
    """Parse evidence/SUMMARY.md marker table -> {id: (verdict, anchor file:line)}."""
    out = {}
    for line in summary_text.splitlines():
        if line.startswith("| m") and not line.startswith("| marker_id"):
            cols = [c.strip() for c in line.strip("|").split("|")]
            if len(cols) >= 3:
                out[cols[0]] = (cols[1], cols[2].strip("`"))
    return out
