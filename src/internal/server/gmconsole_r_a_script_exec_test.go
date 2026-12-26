package server

// auditgmd2 R-A: the con input carried a duplicate `name` attribute
// (`name="str" name="con"`). HTML parsing keeps only the first occurrence, so
// the element was a second "str" input and fa.elements["con"] was undefined —
// the top-level modPreview() call threw a TypeError and aborted the whole
// production script block, so the D2 delegation registrations (#acc-t /
// #tl-t / #give-online) never executed and all four buttons were dead.
// Fix: single name="con" (ATTR_NAMES and modApply key the payload by el.name,
// so "con" is the correct one).
//
// This test pins the fix at script-execution level: it dumps the real
// GMConsoleHTML() into a headless-Chrome harness that stubs fetch/confirm
// BEFORE the production script, feeds the account/tele/online lists a hostile
// name (same payload as the D2 audit), clicks the four delegated buttons, and
// asserts zero page errors, delegation API calls with the exact name, and no
// injection. Skips when Chrome is not on the host (source-shape assertion
// still runs first).

import (
	"context"
	"os"
	"os/exec"
	"path/filepath"
	"strings"
	"testing"
	"time"
)

func TestGMD2RAScriptExecDelegation(t *testing.T) {
	html := GMConsoleHTML()
	if strings.Contains(html, `name="str" name="con"`) {
		t.Fatal(`R-A: duplicate name attribute (name="str" name="con") still present in con input — top-level modPreview() will throw and kill the script block`)
	}
	chrome, err := exec.LookPath("google-chrome")
	if err != nil {
		t.Skipf("google-chrome not available on this host; source-shape assertion still ran: %v", err)
	}

	// Stub install must precede the production <script> (it fetches at top level).
	stub := `<script>
window.__errs=[];window.addEventListener("error",function(e){window.__errs.push(String(e.message||e.type))});
window.__calls=[];window.confirm=function(){return true};
var BAD="x';window.__inj=1;//";
window.fetch=function(u){
  window.__calls.push(String(u));
  var url=new URL(u,"http://gmtest"),p=url.pathname,q=url.searchParams,payload={ok:true};
  if(p==="/gm/api/online")payload={ok:true,chars:[{name:BAD,level:60,school:"w",hp:1,mhp:2,sp:3,pp:4,cash:5,space:1,x:1,y:2,z:3}]};
  else if(p==="/gm/api/account"&&q.get("op")==="list")payload={ok:true,rows:[{account:BAD,createdAt:"t",locked:false}]};
  else if(p==="/gm/api/tele"&&q.get("op")==="list")payload={ok:true,rows:[{name:BAD,group:"g",space:1,x:1,y:2,z:3}]};
  return Promise.resolve({json:function(){return Promise.resolve(payload)}});
};
</script>
<script>`
	// Driver runs after the production script; give the stubbed fetch chains
	// time to render rows, click the four delegated buttons, dump results.
	driver := `</script>
<script>
setTimeout(function(){loadAccounts();loadTele();giveOnline();
  setTimeout(function(){
    try{document.querySelector("#give-online button[data-name]").click()}catch(e){window.__errs.push("givepick:"+e)}
    try{document.querySelector("#acc-t button[data-act='acclock']").click()}catch(e){window.__errs.push("acclock:"+e)}
    try{document.querySelector("#acc-t button[data-act='accdel']").click()}catch(e){window.__errs.push("accdel:"+e)}
    try{document.querySelector("#tl-t button[data-act='teledel']").click()}catch(e){window.__errs.push("teledel:"+e)}
    var res={pageErrors:window.__errs.length,errors:window.__errs,calls:window.__calls};
    try{res.formName=document.querySelector("#pg-give form").elements.name.value}catch(e){res.formName="(err:"+e+")"}
    var d=document.createElement("pre");d.id="audit-result";d.textContent="AUDIT3RESULT::"+JSON.stringify(res);
    document.body.appendChild(d);
  },400);
},400);
</script>`
	harnessed := strings.Replace(html, "<script>", stub, 1)
	if harnessed == html {
		t.Fatal("R-A harness: production <script> block not found in GMConsoleHTML()")
	}
	harnessed = strings.Replace(harnessed, "</script>", driver, 1)

	dir := t.TempDir()
	page := filepath.Join(dir, "harness.html")
	if err := os.WriteFile(page, []byte(harnessed), 0644); err != nil {
		t.Fatalf("write harness: %v", err)
	}
	ctx, cancel := context.WithTimeout(context.Background(), 90*time.Second)
	defer cancel()
	out, err := exec.CommandContext(ctx, chrome, "--headless", "--disable-gpu", "--no-sandbox",
		"--virtual-time-budget=20000", "--dump-dom", "file://"+page).CombinedOutput()
	marker := "AUDIT3RESULT::"
	// LastIndex: dump-dom also contains the marker inside the driver's own
	// <script> source; the result element comes later in the document.
	i := strings.LastIndex(string(out), marker)
	if err != nil || i < 0 {
		t.Fatalf("chrome run failed or no result marker (err=%v); output tail:\n%s", err, tail(string(out), 2000))
	}
	res := string(out[i+len(marker):])
	if j := strings.IndexAny(res, "<\n"); j >= 0 {
		res = res[:j]
	}
	for _, c := range []struct{ name, want string }{
		{"pageErrors", `"pageErrors":0`},
		{"givepick form fill", `"formName":"x';window.__inj=1;//"`},
		{"acclock delegation call", "op=lock&amp;name=x%27"},
		{"accdel delegation call", "op=delete&amp;name=x%27"},
		{"teledel delegation call", "op=del&amp;name=x%27"},
	} {
		if !strings.Contains(res, c.want) {
			t.Errorf("R-A script-exec: %s missing (%q) in %s", c.name, c.want, res)
		}
	}
	if strings.Contains(res, `"inj"`) {
		t.Errorf("R-A script-exec: injection marker fired: %s", res)
	}
}

func tail(s string, n int) string {
	if len(s) > n {
		return s[len(s)-n:]
	}
	return s
}
