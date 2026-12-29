// Command tw2actcodeq is the activation-code management client.
//
// Ported from zword tw2actcodeq--*.c (53 files: main.c, createWindow.c,
// wndProc.c, layout.c, lvAddColumn/lvFillBegin/lvFillEnd/lvInsertRow/
// lvSetText.c listview, comboFill.c, equipSchoolNames.c, fetch.c,
// fetchChars.c, filterEquip.c, matchKw.c, mApplyAct/mApplyChars/
// mFinishAct/mPickChar/mPickItem/mRefreshItems/mStartFetchChars/mStartGive/
// mStartSetChar/mTakeBusy.c, manageProc.c, openManage.c, postJSON.c,
// sharedTarget.c, startFetch.c, subEditProc.c, subManageEditProc.c,
// setClipboard.c, getText.c/setText.c, messageBox.c, prettyCode.c,
// normalizeBase.c, newFont.c).
//
// The original is a Win32 GUI (listview + combos + edit boxes). The Go
// port is the terminal equivalent: it talks to the tw2actcode admin API
// (POST /admin/give, /admin/chars, /admin/char, /admin/status) with the
// same command surface:
//
//	tw2actcodeq status                  — free-code count (mTakeBusy parity)
//	tw2actcodeq list [-kw X]            — fetchChars + filterEquip/matchKw
//	tw2actcodeq give <account> [code]   — mStartGive → POST /admin/give
//	tw2actcodeq setchar <account> <code>— mStartSetChar → POST /admin/char
//	tw2actcodeq fetch                   — startFetch → batch dump
//
// env: TW2_ACTCODE_Q_ADDR (admin API, default 127.0.0.1:32233),
// TW2_ACTCODE_Q_PWD (querypwd auth).
package main

import (
	"bytes"
	"context"
	"encoding/json"
	"flag"
	"fmt"
	"io"
	"net/http"
	"os"
	"strings"
	"time"

	"tx2/internal/actcode"
	"tx2/internal/console"
	"tx2/internal/obstrace"
)

// bootTrace emits the one process-lifetime span so the actcodeq client is
// visible in Jaeger; obstrace lazy-inits from env (TW2_OTEL_ENDPOINT unset →
// no-op), matching svclib-enrolled services.
func bootTrace() {
	_, span := obstrace.StartSpan(context.Background(), "svc.boot")
	span.End()
}

func main() {
	console.Enable("actcodeq")
	// OBS-L5 (T10 Step 4): actcodeq doesn't go through svclib — bootstrap
	// tracing here and flush on exit like svclib.WaitSignal does.
	defer obstrace.Shutdown()
	bootTrace()
	addr := envOr("TW2_ACTCODE_Q_ADDR", "127.0.0.1:32233")
	pwd := os.Getenv("TW2_ACTCODE_Q_PWD")
	client := &http.Client{Timeout: 10 * time.Second}

	kw := flag.String("kw", "", "filter keyword (matchKw.c)")
	flag.Parse()
	args := flag.Args()
	cmd := "status"
	if len(args) > 0 {
		cmd = args[0]
		args = args[1:]
	}

	switch cmd {
	case "status":
		var out resp
		getJSON(client, addr, "/admin/status", &out)
		fmt.Printf("free codes: %d (addr=%s)\n", out.Free, addr)
	case "list", "fetch", "fetchchars":
		var out charsResp
		getJSON(client, addr, "/admin/chars", &out)
		n := 0
		for _, c := range out.Chars {
			if *kw != "" && !strings.Contains(strings.ToUpper(c.Code), strings.ToUpper(*kw)) {
				continue // matchKw/filterEquip parity
			}
			fmt.Printf("%s\tbatch=%s\n", prettyCode(c.Code), c.Batch)
			n++
		}
		fmt.Printf("shown=%d free=%d\n", n, out.Free)
	case "give":
		if len(args) < 1 {
			usage()
			os.Exit(2)
		}
		body := map[string]string{"account": args[0], "pwd": pwd}
		if len(args) > 1 {
			body["code"] = actcode.Normalize(args[1])
		}
		postJSON(client, addr, "/admin/give", body)
	case "setchar", "set":
		if len(args) < 2 {
			usage()
			os.Exit(2)
		}
		postJSON(client, addr, "/admin/char", map[string]string{"account": args[0], "code": actcode.Normalize(args[1]), "pwd": pwd})
	case "apply":
		// mApplyAct/mApplyChars parity: grant every free code batch to the
		// given account list (one code per account).
		if len(args) < 1 {
			usage()
			os.Exit(2)
		}
		var chars charsResp
		getJSON(client, addr, "/admin/chars", &chars)
		i := 0
		for _, acct := range args {
			if i >= len(chars.Chars) {
				fmt.Printf("no free codes left at %d\n", i)
				break
			}
			postJSON(client, addr, "/admin/give", map[string]string{"account": acct, "code": chars.Chars[i].Code, "pwd": pwd})
			fmt.Printf("gave %s -> %s\n", prettyCode(chars.Chars[i].Code), acct)
			i++
		}
	default:
		usage()
		os.Exit(2)
	}
}

func usage() {
	fmt.Fprintln(os.Stderr, `usage:
  tw2actcodeq status
  tw2actcodeq list [-kw KEEYWORD]
  tw2actcodeq give <account> [code]
  tw2actcodeq setchar <account> <code>
  tw2actcodeq apply <account>...`)
}

type resp struct {
	OK    bool `json:"ok"`
	Free  int  `json:"free"`
	Err   string `json:"err"`
	Code  string `json:"code"`
	Msg   string `json:"msg"`
}

type charsResp struct {
	OK    bool   `json:"ok"`
	Free  int    `json:"free"`
	Chars []struct {
		Code  string `json:"code"`
		Batch string `json:"batch"`
	} `json:"chars"`
	Err string `json:"err"`
}

func getJSON(c *http.Client, addr, path string, out any) {
	r, err := c.Get("http://" + addr + path)
	if err != nil {
		fmt.Fprintf(os.Stderr, "GET %s: %v\n", path, err)
		os.Exit(1)
	}
	defer r.Body.Close()
	b, _ := io.ReadAll(r.Body)
	if err := json.Unmarshal(b, out); err != nil {
		fmt.Fprintf(os.Stderr, "bad json from %s: %v\n%s\n", path, err, string(b))
		os.Exit(1)
	}
}

func postJSON(c *http.Client, addr, path string, body map[string]string) {
	b, _ := json.Marshal(body)
	r, err := c.Post("http://"+addr+path, "application/json", bytes.NewReader(b))
	if err != nil {
		fmt.Fprintf(os.Stderr, "POST %s: %v\n", path, err)
		os.Exit(1)
	}
	defer r.Body.Close()
	rb, _ := io.ReadAll(r.Body)
	var out resp
	_ = json.Unmarshal(rb, &out)
	if !out.OK {
		fmt.Fprintf(os.Stderr, "%s failed: %s %s\n", path, out.Err, out.Msg)
		os.Exit(1)
	}
	if out.Code != "" {
		fmt.Printf("ok: code=%s\n", out.Code)
	} else {
		fmt.Printf("ok: %s\n", path)
	}
}

func envOr(k, def string) string {
	if v := strings.TrimSpace(os.Getenv(k)); v != "" {
		return v
	}
	return def
}

func prettyCode(code string) string {
	n := actcode.Normalize(code)
	if len(n) <= 8 {
		return n
	}
	var b strings.Builder
	for i, c := range n {
		if i > 0 && i%4 == 0 {
			b.WriteByte('-')
		}
		b.WriteRune(c)
	}
	return b.String()
}
