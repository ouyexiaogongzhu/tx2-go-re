package server

// auditgmthird2 D2: esc() inside onclick JS strings was never safe — HTML
// decodes entities before compiling inline handlers, so `&#39;` restored to
// `'` and character names could escape and run JS. Fix: names ride in data-*
// attributes (esc is correct for attribute context) and clicks are delegated.
//
// Test 1 pins the source shape (no onclick JS-string name embedding anywhere).
// Test 2 runs node (v22 present on the build host) against the real console
// HTML: it extracts the production esc() and the production row templates
// verbatim, builds rows for a malicious name, and proves the payload can only
// land inside a data-* attribute value (no onclick, exact round-trip).
// jsdom is not installed, so the DOM-event click itself is covered by
// asserting the delegation handlers read dataset, not compiled JS strings.

import (
	"os"
	"os/exec"
	"path/filepath"
	"strings"
	"testing"
)

func TestGMD2NoOnclickNameEmbedding(t *testing.T) {
	html := GMConsoleHTML()
	forbidden := []struct {
		name string
		pat  string
	}{
		{"accLock onclick JS-string", "accLock('\"+esc(a.account)"},
		{"accDeleteName onclick JS-string", "accDeleteName('\"+esc(a.account)"},
		{"teleDel onclick JS-string", "teleDel('\"+esc(p.name)"},
		{"give pick onclick JS-string", "f.elements.name.value='\"+esc(c.name)"},
	}
	for _, c := range forbidden {
		if strings.Contains(html, c.pat) {
			t.Errorf("D2: %s pattern still present — name embedded in onclick JS string", c.name)
		}
	}
	required := []struct {
		name string
		pat  string
	}{
		{"acc lock data attr", "data-act='acclock' data-acc='"},
		{"acc delete data attr", "data-act='accdel' data-acc='"},
		{"tele del data attr", "data-act='teledel' data-tele='"},
		{"give pick data attr", "data-act='givepick' data-name='"},
		{"acc delegation", "closest(\"button[data-acc]\")"},
		{"tele delegation", "closest(\"button[data-tele]\")"},
		{"give delegation", "closest(\"button[data-name]\")"},
	}
	for _, c := range required {
		if !strings.Contains(html, c.pat) {
			t.Errorf("D2: missing %s (%q)", c.name, c.pat)
		}
	}
}

const gmD2NodeScript = `
const fs = require("fs");
const html = fs.readFileSync(process.argv[2], "utf8");
function extractFn(mark) {
  const i = html.indexOf(mark);
  if (i < 0) throw new Error("marker not found: " + mark);
  let d = 0;
  for (let j = i; j < html.length; j++) {
    if (html[j] === "{") d++;
    else if (html[j] === "}") { d--; if (!d) return html.slice(i, j + 1); }
  }
  throw new Error("unbalanced esc fn");
}
const esc = new Function(extractFn("function esc(s){") + "\nreturn esc;")();
function expr(start, end) {
  const i = html.indexOf(start);
  if (i < 0) throw new Error("row start not found: " + start);
  const j = html.indexOf(end, i);
  if (j < 0) throw new Error("row end not found: " + end);
  return html.slice(i, j + end.length);
}
function decode(s) {
  return s.replace(/&#39;/g, "'").replace(/&quot;/g, '"')
    .replace(/&lt;/g, "<").replace(/&gt;/g, ">").replace(/&amp;/g, "&");
}
const bad = "x';window.__inj=1;//";
const rows = [
  ["give pick", expr("\"<tr><td>\"+esc(c.name)+\"</td><td>\"+c.level+\"</td><td><button class='b' data-act='givepick'", "</td></tr>\""), "c", { name: bad, level: 7 }, ["data-name"]],
  ["acc lock (open)", expr("\"<td><button class='b' data-act='acclock'", "delete</button></td>\""), "a", { account: bad, locked: false }, ["data-acc", "data-v"]],
  ["acc lock (locked)", expr("\"<td><button class='b' data-act='acclock'", "delete</button></td>\""), "a", { account: bad, locked: true }, ["data-acc", "data-v"]],
  ["tele del", expr("\"<td><button class='b d' data-act='teledel'", "del</button></td>\""), "p", { name: bad }, ["data-tele"]],
];
let fail = 0;
for (const [label, src, param, data, attrs] of rows) {
  const row = new Function("esc", param, "return (" + src + ")")(esc, data);
  if (row.includes("onclick=")) { console.log("FAIL %s: row contains onclick", label); fail++; }
  if (row.includes(bad)) { console.log("FAIL %s: raw payload in html (unescaped)", label); fail++; }
  for (const a of attrs) {
    const m = row.match(new RegExp(a + "='([^']*)'"));
    if (!m) { console.log("FAIL %s: attr %s not found", label, a); fail++; continue; }
    const got = decode(m[1]);
    const want = a === "data-v" ? (data.locked ? "0" : "1") : bad; // locked -> send "0" (unlock), same as pre-D2 code
    if (got !== want) { console.log("FAIL %s: %s decode %j != %j", label, a, got, want); fail++; }
    else console.log("ok %s %s -> %j", label, a, got);
  }
}
for (const dep of ['closest("button[data-name]")', 'closest("button[data-acc]")', 'closest("button[data-tele]")',
  "dataset.name", "dataset.acc", "dataset.tele"]) {
  if (!html.includes(dep)) { console.log("FAIL delegation missing: %s", dep); fail++; }
}
if (fail) { console.log("D2 node behavioral test: %d failure(s)", fail); process.exit(1); }
console.log("D2 node behavioral test: PASS (production esc + row templates, payload stays in data-* attrs)");
`

func TestGMD2AttributeEscapeBehavior(t *testing.T) {
	node, err := exec.LookPath("node")
	if err != nil {
		t.Skipf("node not available on this host; source-shape test (TestGMD2NoOnclickNameEmbedding) still ran: %v", err)
	}
	dir := t.TempDir()
	p := filepath.Join(dir, "console.html")
	if err := os.WriteFile(p, []byte(GMConsoleHTML()), 0o644); err != nil {
		t.Fatal(err)
	}
	script := filepath.Join(dir, "d2check.js")
	if err := os.WriteFile(script, []byte(gmD2NodeScript), 0o644); err != nil {
		t.Fatal(err)
	}
	out, err := exec.Command(node, script, p).CombinedOutput()
	t.Logf("node output:\n%s", out)
	if err != nil {
		t.Fatalf("node behavioral check failed: %v\n%s", err, out)
	}
}
