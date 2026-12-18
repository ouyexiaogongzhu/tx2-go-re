// Command tw2cluster is the cluster supervisor (一键托管.bat → bin\tw2cluster.exe run).
// Recovered file layout: D:/tx2-go/cmd/tw2cluster/{main,conf,supervisor,loop,probe,health}.go
// decompile-verified round 6B against tw2cluster.exe (extract/decompiled/tw2cluster--*.c):
//   - main parses argv manually (no flag package): -h/--help/help → usage;
//     --conf <p> or --conf=<p>; --json; first bare arg = command.
//   - commands: run list stop status check probe; unknown → "未知命令: %s" exit 2.
//   - there is NO "version" command in the binary.
//   - `list --json` delegates to tw2ctl: exec tw2ctl list --json with stdout/stderr
//     attached, exit 1 on failure (main.c: os_exec_Command + ___Cmd__Run).
//   - findCtl locates tw2ctl next to the exe, else ../bin/tw2ctl (findCtl.c).
//   - console.Enable + console.StartDisclaimer run at startup (main.c head).
package main

import (
	"fmt"
	"os"
	"os/exec"
	"path/filepath"
	"strings"

	"tx2/internal/console"
)

func main() {
	console.Enable("tw2cluster")
	console.StartDisclaimer("tw2cluster")

	args := os.Args[1:]
	cmd := ""
	conf := ""
	portsArg := ""
	asJSON := false
	for i := 0; i < len(args); i++ {
		a := args[i]
		switch {
		case len(a) == 2 && a == "-h",
			len(a) == 6 && a == "--help",
			len(a) == 4 && a == "help":
			usage()
			return
		case len(a) >= 7 && a[:7] == "--conf=":
			conf = a[7:]
		case len(a) == 6 && a == "--conf":
			if i+1 < len(args) {
				i++
				conf = args[i]
			}
		case len(a) >= 8 && a[:8] == "--ports=":
			portsArg = a[8:]
		case len(a) == 7 && a == "--ports":
			// G12: the we-cluster lesson — --ports used to fall through
			// the parser and get silently ignored (workaround was copying
			// ports-we.xml over data/ports.xml). Honor it now.
			if i+1 < len(args) {
				i++
				portsArg = args[i]
			}
		case len(a) == 6 && a == "--json":
			asJSON = true
		case len(a) > 0 && a[0] == '-':
			// unknown flags fall through in the binary parser.
		default:
			if cmd == "" {
				cmd = a
			}
		}
	}
	if cmd == "" {
		usage()
		os.Exit(2)
	}

	ctl := findCtl()
	if ctl == "" {
		fmt.Fprintf(os.Stderr, "❌ 取不到自身路径: tw2ctl not found\n")
		os.Exit(1)
	}

	// G12: resolve the ports.xml path once — explicit --ports wins over the
	// --conf-sibling heuristic; children inherit it via TW2_PORTS_XML.
	portsPath := portsArg
	if portsPath == "" {
		portsPath = portsXMLFor(conf)
	}
	if portsPath != "" {
		_ = os.Setenv("TW2_PORTS_XML", portsPath)
	}

	if cmd == "list" {
		if asJSON {
			c := exec.Command(ctl, "list", "--json")
			if conf != "" {
				c.Args = append(c.Args, "--conf", conf)
			}
			c.Stdout = os.Stdout
			c.Stderr = os.Stderr
			if err := c.Run(); err != nil {
				os.Exit(1)
			}
			return
		}
		tpl := loadTopo(portsPath)
		if tpl == nil {
			tpl = topoOf(conf)
		}
		cmdList(tpl, conf)
		return
	}

	tp := loadTopo(portsPath)
	if tp == nil {
		fmt.Fprintf(os.Stderr, "❌ 拓扑失败：%v\n", tpErr)
		os.Exit(1)
	}
	if err := selfCheckTopo(tp); err != nil {
		fmt.Fprintf(os.Stderr, "❌ %v\n", err)
		os.Exit(1)
	}

	switch cmd {
	case "run":
		cmdRun(tp, conf)
	case "list":
		cmdList(tp, conf)
	case "stop":
		cmdStopAll(tp, conf)
	case "status":
		cmdStatus(tp, conf)
	case "check":
		cmdCheck(tp, conf)
	case "probe":
		cmdProbe(tp, conf)
	default:
		fmt.Fprintf(os.Stderr, "未知命令: %s\n", cmd)
		os.Exit(2)
	}
}

func usage() {
	fmt.Println(`tw2cluster — 群集监督器

用法:
  tw2cluster run    [--conf cluster.ini]   启动监督循环（拉起并看守全部服务）
  tw2cluster list   [--json]               列出启动顺序与依赖图
  tw2cluster stop                         停止全部子进程
  tw2cluster status                       显示各进程状态
  tw2cluster check                        体检（端口/注册表/数据库）
  tw2cluster probe                        探测各服务端点`)
}

// findCtl locates the tw2ctl binary: next to this exe, else ../bin/tw2ctl[.exe]
// (findCtl.c: os.Executable → filepath.Dir → stat tw2ctl.exe; fallback dir/../bin).
func findCtl() string {
	exe, err := os.Executable()
	if err != nil {
		return ""
	}
	dir := filepath.Dir(exe)
	cand := filepath.Join(dir, ctlExeName())
	if fi, err := os.Stat(cand); err == nil && !fi.IsDir() {
		return cand
	}
	cand = filepath.Join(dir, "..", "bin", ctlExeName())
	if fi, err := os.Stat(cand); err == nil && !fi.IsDir() {
		return cand
	}
	cand = filepath.Join(dir, "tw2ctl")
	if fi, err := os.Stat(cand); err == nil && !fi.IsDir() {
		return cand
	}
	return ""
}

func ctlExeName() string {
	if os.PathSeparator == '\\' {
		return "tw2ctl.exe"
	}
	return "tw2ctl"
}

// portsXMLFor resolves the ports.xml path: --conf's directory sibling data/ports.xml,
// else the svclib default (TW2_PORTS_XML / <root>/data/ports.xml).
func portsXMLFor(conf string) string {
	if conf != "" {
		d := filepath.Dir(filepath.Clean(conf))
		cand := filepath.Join(d, "..", "data", "ports.xml")
		if _, err := os.Stat(cand); err == nil {
			return cand
		}
		cand = filepath.Join(d, "ports.xml")
		if _, err := os.Stat(cand); err == nil {
			return cand
		}
	}
	return defaultPortsXML()
}

// topoOf builds the topology tolerating a missing ports.xml (list command).
func topoOf(conf string) *topo {
	tp := loadTopo(portsXMLFor(conf))
	if tp == nil {
		tp = &topo{}
		tp.defaults()
	}
	return tp
}

var _ = strings.TrimSpace
