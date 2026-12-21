// Command topodiff — W3 topology diff gate (replan-20261221.md §7).
//
// Builds a function-level caller→callee call graph from the Go rewrite source
// (go/ast, static), loads ORIG call edges (unstrip-xrefs / Ghidra-derived,
// goresym symbol names) and prints the set difference both ways:
//
//	ORIG-only = ORIG edges missing from the Go rewrite
//	Go-only   = Go rewrite edges absent from ORIG
//
// Join key is the fully-qualified Go symbol name, identical on both sides:
//
//	tx2/internal/console.Enable
//	tx2/internal/server.(*Session).onMove
//	tx2/internal/console.Enable.func2   (closure suffix; see --strip-func-suffix)
//
// Go-side extraction notes (v1, documented limitations):
//   - plain calls resolve to <pkgpath>.<Func>
//   - package-selector calls resolve via the file's imports: <importpath>.<Func>
//   - method calls resolve when the receiver type is locally inferable
//     (receiver/param/var decl, := with &T{} / T{} literal) AND the method is
//     declared in the scanned source; pointer/value receiver form is picked
//     from the declaration. Calls through interfaces, chained expressions,
//     func-typed variables and methods of external (stdlib) types are counted
//     as unresolved and skipped.
//   - closure bodies are attributed to the enclosing top-level function;
//     pair with --strip-func-suffix (default on) which drops ORIG's
//     ".funcN[.funcM]*" suffixes so both sides normalize the same way.
//   - *_test.go files and testdata/ dirs are skipped (ORIG binary has no tests).
//
// ORIG edge file format (one edge per line):
//
//	<caller> -> <callee>
//	tx2/internal/console.Enable -> syscall.(*LazyProc).Call
//
// '#' comments and blank lines are ignored. The shipped ORIG data source is
// the unstrip xrefs call graph of tw2server.exe v1.1:
//
//	~/rea-work/zword-rescue-scout/out/tw2server-v1.1-unstrip-xrefs.txt
//	(61,747 edges total; 22,757 with a tx2/ caller prefix)
//
// Usage:
//
//	go build -o topodiff .
//	./topodiff --src ../../src \
//	  --orig-edges ~/rea-work/zword-rescue-scout/out/tw2server-v1.1-unstrip-xrefs.txt \
//	  --filter tx2/ --out /tmp/topodiff-report.txt
//
// Exit code is 1 only with --fail-on-diff and a non-empty difference.
package main

import (
	"bufio"
	"flag"
	"fmt"
	"go/ast"
	"go/parser"
	"go/token"
	"os"
	"path/filepath"
	"regexp"
	"sort"
	"strings"
)

type edge struct{ caller, callee string }

func (e edge) String() string { return e.caller + " -> " + e.callee }

var builtins = map[string]bool{
	"append": true, "cap": true, "clear": true, "close": true, "complex": true,
	"copy": true, "delete": true, "imag": true, "len": true, "make": true,
	"max": true, "min": true, "new": true, "panic": true, "print": true,
	"println": true, "real": true, "recover": true,
}

// funcLitRe matches GoReSym/unstrip closure suffixes: .func1, .func2.1, ...
var funcLitRe = regexp.MustCompile(`(\.func\d+)+$`)

// varType is a locally inferred named type of a variable.
type varType struct{ pkg, name string } // pkg = package/import path

// fileCtx carries per-file resolution state.
type fileCtx struct {
	pkgPath string
	aliases map[string]string // local name -> import path
}

type extractor struct {
	module     string
	moduleRoot string
	files      map[string]*fileCtx // filename -> per-file resolution state
	// methods: fully qualified declared method names, both receiver forms.
	methods map[string]bool
	edges   map[edge]bool
}

func main() {
	src := flag.String("src", ".", "Go rewrite source root (dir containing go.mod)")
	origPath := flag.String("orig-edges", "", "ORIG call edges file (format: 'caller -> callee' per line)")
	filter := flag.String("filter", "", "keep only edges whose caller starts with this prefix (applied to both sides)")
	out := flag.String("out", "-", "report path ('-' = stdout)")
	strip := flag.Bool("strip-func-suffix", true, "strip ORIG '.funcN[.funcM]*' closure suffixes before diffing")
	failOnDiff := flag.Bool("fail-on-diff", false, "exit 1 when the difference is non-empty")
	flag.Parse()

	if *origPath == "" {
		fmt.Fprintln(os.Stderr, "topodiff: --orig-edges is required")
		flag.Usage()
		os.Exit(2)
	}

	goEdges, goStats, err := extractGoEdges(*src)
	if err != nil {
		fmt.Fprintf(os.Stderr, "topodiff: extract go call graph: %v\n", err)
		os.Exit(2)
	}
	origEdges, err := loadOrigEdges(*origPath, *strip)
	if err != nil {
		fmt.Fprintf(os.Stderr, "topodiff: load orig edges: %v\n", err)
		os.Exit(2)
	}
	if *filter != "" {
		goEdges = filterEdges(goEdges, *filter)
		origEdges = filterEdges(origEdges, *filter)
	}
	matched, origOnly, goOnly := diffEdges(goEdges, origEdges)

	report := renderReport(*src, *origPath, *filter, *strip, goEdges, origEdges,
		matched, origOnly, goOnly, goStats)
	if *out == "-" {
		fmt.Print(report)
	} else if err := os.WriteFile(*out, []byte(report), 0o644); err != nil {
		fmt.Fprintf(os.Stderr, "topodiff: write report: %v\n", err)
		os.Exit(2)
	}
	if *failOnDiff && (len(origOnly) > 0 || len(goOnly) > 0) {
		os.Exit(1)
	}
}

func filterEdges(in map[edge]bool, prefix string) map[edge]bool {
	out := make(map[edge]bool, len(in))
	for e := range in {
		if strings.HasPrefix(e.caller, prefix) {
			out[e] = true
		}
	}
	return out
}

func diffEdges(goSet, origSet map[edge]bool) (matched, origOnly, goOnly []edge) {
	for e := range origSet {
		if goSet[e] {
			matched = append(matched, e)
		} else {
			origOnly = append(origOnly, e)
		}
	}
	for e := range goSet {
		if !origSet[e] {
			goOnly = append(goOnly, e)
		}
	}
	sortEdges(matched)
	sortEdges(origOnly)
	sortEdges(goOnly)
	return
}

func sortEdges(es []edge) {
	sort.Slice(es, func(i, j int) bool {
		if es[i].caller != es[j].caller {
			return es[i].caller < es[j].caller
		}
		return es[i].callee < es[j].callee
	})
}

func renderReport(src, orig, filter string, strip bool, goSet, origSet map[edge]bool,
	matched, origOnly, goOnly []edge, gs goStats) string {
	var b strings.Builder
	callers := map[string]bool{}
	for e := range goSet {
		callers[e.caller] = true
	}
	fmt.Fprintf(&b, "# topodiff report\n")
	fmt.Fprintf(&b, "src=%s\norig-edges=%s\nfilter=%q strip-func-suffix=%v\n", src, orig, filter, strip)
	fmt.Fprintf(&b, "go-funcs=%d go-edges=%d orig-edges=%d matched=%d ORIG-only=%d Go-only=%d\n",
		len(callers), len(goSet), len(origSet), len(matched), len(origOnly), len(goOnly))
	fmt.Fprintf(&b, "go-extraction: unresolved-method-calls=%d unresolved-other=%d\n",
		gs.unresolvMethod, gs.unresolvOther)
	fmt.Fprintf(&b, "--- ORIG-only (%d) ---\n", len(origOnly))
	for _, e := range origOnly {
		fmt.Fprintf(&b, "%s\n", e)
	}
	fmt.Fprintf(&b, "--- Go-only (%d) ---\n", len(goOnly))
	for _, e := range goOnly {
		fmt.Fprintf(&b, "%s\n", e)
	}
	return b.String()
}

// ---------- Go side (go/ast) ----------

type goStats struct {
	unresolvMethod int
	unresolvOther  int
}

func readModuleName(root string) (string, error) {
	b, err := os.ReadFile(filepath.Join(root, "go.mod"))
	if err != nil {
		return "", err
	}
	for _, ln := range strings.Split(string(b), "\n") {
		ln = strings.TrimSpace(ln)
		if strings.HasPrefix(ln, "module ") {
			return strings.TrimSpace(strings.TrimPrefix(ln, "module ")), nil
		}
	}
	return "", fmt.Errorf("no module directive in %s/go.mod", root)
}

func extractGoEdges(root string) (map[edge]bool, goStats, error) {
	st := goStats{}
	module, err := readModuleName(root)
	if err != nil {
		return nil, st, err
	}
	x := &extractor{
		module:     module,
		moduleRoot: root,
		files:      map[string]*fileCtx{},
		methods:    map[string]bool{},
		edges:      map[edge]bool{},
	}
	fset := token.NewFileSet()
	var pfs []*ast.File
	err = filepath.WalkDir(root, func(path string, d os.DirEntry, err error) error {
		if err != nil {
			return err
		}
		name := d.Name()
		if d.IsDir() {
			switch name {
			case ".git", "testdata", "vendor", "node_modules":
				if path != root {
					return filepath.SkipDir
				}
			}
			return nil
		}
		if !strings.HasSuffix(name, ".go") || strings.HasSuffix(name, "_test.go") {
			return nil
		}
		pf, perr := parser.ParseFile(fset, path, nil, parser.SkipObjectResolution)
		if perr != nil {
			fmt.Fprintf(os.Stderr, "topodiff: skip %s: %v\n", path, perr)
			return nil
		}
		pfs = append(pfs, pf)
		rel, rerr := filepath.Rel(root, filepath.Dir(path))
		if rerr != nil {
			return rerr
		}
		pkgPath := module
		if rel != "." {
			pkgPath = module + "/" + filepath.ToSlash(rel)
		}
		fc := newFileCtx(pkgPath, pf)
		x.files[fset.Position(pf.Pos()).Filename] = fc
		return nil
	})
	if err != nil {
		return nil, st, err
	}
	if len(x.files) == 0 {
		return nil, st, fmt.Errorf("no Go files under %s", root)
	}

	// Pass 1: declared methods registry (both receiver forms).
	for _, pf := range pfs {
		fc := x.fileCtxOf(fset, pf)
		for _, d := range pf.Decls {
			fd, ok := d.(*ast.FuncDecl)
			if !ok || fd.Recv == nil || len(fd.Recv.List) == 0 {
				continue
			}
			tName := recvTypeBase(fd.Recv.List[0].Type)
			if tName == "" {
				continue
			}
			star := fc.pkgPath + ".(*" + tName + ")." + fd.Name.Name
			plain := fc.pkgPath + ".(" + tName + ")." + fd.Name.Name
			if isPointerRecv(fd.Recv.List[0].Type) {
				x.methods[star] = true
			} else {
				x.methods[plain] = true
			}
		}
	}

	// Pass 2: call edges per declared function.
	for _, pf := range pfs {
		fc := x.fileCtxOf(fset, pf)
		for _, d := range pf.Decls {
			fd, ok := d.(*ast.FuncDecl)
			if !ok || fd.Body == nil {
				continue
			}
			caller := fc.pkgPath + "." + fd.Name.Name
			if fd.Recv != nil && len(fd.Recv.List) > 0 {
				if tName := recvTypeBase(fd.Recv.List[0].Type); tName != "" {
					if isPointerRecv(fd.Recv.List[0].Type) {
						caller = fc.pkgPath + ".(*" + tName + ")." + fd.Name.Name
					} else {
						caller = fc.pkgPath + ".(" + tName + ")." + fd.Name.Name
					}
				}
			}
			envNames := map[string]bool{}
			envVars := map[string]varType{}
			seedEnv(fc, fd, envNames, envVars)
			ast.Inspect(fd.Body, func(n ast.Node) bool {
				switch v := n.(type) {
				case *ast.ValueSpec:
					for _, nm := range v.Names {
						envNames[nm.Name] = true
						if vt, ok := x.typeOf(fc, v.Type); ok {
							envVars[nm.Name] = vt
						}
					}
				case *ast.AssignStmt:
					if v.Tok != token.DEFINE {
						return true
					}
					for i, lhs := range v.Lhs {
						id, ok := lhs.(*ast.Ident)
						if !ok || i >= len(v.Rhs) {
							continue
						}
						envNames[id.Name] = true
						if vt, ok := x.typeOfRHS(fc, v.Rhs[i]); ok {
							envVars[id.Name] = vt
						}
					}
				case *ast.RangeStmt:
					for _, ex := range []ast.Expr{v.Key, v.Value} {
						if id, ok := ex.(*ast.Ident); ok {
							envNames[id.Name] = true
						}
					}
				case *ast.CallExpr:
					x.recordCall(fc, caller, v, envNames, envVars, &st)
				}
				return true
			})
		}
	}
	return x.edges, st, nil
}

func newFileCtx(pkgPath string, pf *ast.File) *fileCtx {
	fc := &fileCtx{pkgPath: pkgPath, aliases: map[string]string{}}
	for _, imp := range pf.Imports {
		path := strings.Trim(imp.Path.Value, `"`)
		name := ""
		if imp.Name != nil {
			name = imp.Name.Name
		} else {
			name = path[strings.LastIndex(path, "/")+1:]
		}
		if name == "_" || name == "." || path == "" {
			continue // dotted/blank imports: unresolved by design (see doc)
		}
		// module-version suffix: .../foo/v2 → local name is foo
		if regexp.MustCompile(`^v\d+$`).MatchString(name) && strings.Contains(path[:len(path)-len(name)], "/") {
			trimmed := path[:len(path)-len(name)-1]
			name = trimmed[strings.LastIndex(trimmed, "/")+1:]
		}
		fc.aliases[name] = path
	}
	return fc
}

func (x *extractor) fileCtxOf(fset *token.FileSet, pf *ast.File) *fileCtx {
	if fc, ok := x.files[fset.Position(pf.Pos()).Filename]; ok {
		return fc
	}
	// Fallback for files not seen at parse time (tests): rebuild.
	return newFileCtx(x.pkgPathFor(fset, pf), pf)
}

func (x *extractor) pkgPathFor(fset *token.FileSet, pf *ast.File) string {
	dir := filepath.Dir(fset.Position(pf.Pos()).Filename)
	rel, err := filepath.Rel(x.moduleRoot, dir)
	if err != nil {
		return x.module
	}
	if rel == "." {
		return x.module
	}
	return x.module + "/" + filepath.ToSlash(rel)
}

func isPointerRecv(t ast.Expr) bool {
	_, ok := t.(*ast.StarExpr)
	return ok
}

func recvTypeBase(t ast.Expr) string {
	switch v := t.(type) {
	case *ast.StarExpr:
		return recvTypeBase(v.X)
	case *ast.Ident:
		return v.Name
	}
	return ""
}

func seedEnv(fc *fileCtx, fd *ast.FuncDecl, envNames map[string]bool, envVars map[string]varType) {
	reg := func(fl *ast.FieldList) {
		if fl == nil {
			return
		}
		for _, f := range fl.List {
			vt, ok := typeOfExpr(fc, f.Type)
			if !ok {
				continue
			}
			for _, nm := range f.Names {
				envNames[nm.Name] = true
				envVars[nm.Name] = vt
			}
		}
	}
	if fd.Recv != nil && len(fd.Recv.List) > 0 {
		if vt, ok := typeOfExpr(fc, fd.Recv.List[0].Type); ok {
			for _, nm := range fd.Recv.List[0].Names {
				envNames[nm.Name] = true
				envVars[nm.Name] = varType{pkg: vt.pkg, name: vt.name}
			}
		}
	}
	reg(fd.Type.Params)
	reg(fd.Type.Results)
}

// typeOf resolves a TYPE expression to a named type.
func (x *extractor) typeOf(fc *fileCtx, e ast.Expr) (varType, bool) { return typeOfExpr(fc, e) }

func typeOfExpr(fc *fileCtx, e ast.Expr) (varType, bool) {
	switch v := e.(type) {
	case *ast.StarExpr:
		return typeOfExpr(fc, v.X)
	case *ast.Ident:
		return varType{pkg: fc.pkgPath, name: v.Name}, true
	case *ast.SelectorExpr:
		if xv, ok := v.X.(*ast.Ident); ok {
			if p, ok := fc.aliases[xv.Name]; ok {
				return varType{pkg: p, name: v.Sel.Name}, true
			}
		}
	}
	return varType{}, false
}

// typeOfRHS resolves a := rhs expression that is a composite literal.
func (x *extractor) typeOfRHS(fc *fileCtx, e ast.Expr) (varType, bool) {
	switch v := e.(type) {
	case *ast.CompositeLit:
		return typeOfExpr(fc, v.Type)
	case *ast.UnaryExpr:
		if v.Op == token.AND {
			if cl, ok := v.X.(*ast.CompositeLit); ok {
				return typeOfExpr(fc, cl.Type)
			}
		}
	}
	return varType{}, false
}

func (x *extractor) recordCall(fc *fileCtx, caller string, ce *ast.CallExpr,
	envNames map[string]bool, envVars map[string]varType, st *goStats) {
	switch fun := ce.Fun.(type) {
	case *ast.Ident:
		if builtins[fun.Name] || envNames[fun.Name] {
			return // builtin or func-typed local: indirect, unresolved
		}
		x.edges[edge{caller, fc.pkgPath + "." + fun.Name}] = true
	case *ast.SelectorExpr:
		if callee := x.resolveSelector(fc, fun, envNames, envVars, st); callee != "" {
			x.edges[edge{caller, callee}] = true
		}
	}
}

func (x *extractor) resolveSelector(fc *fileCtx, sel *ast.SelectorExpr,
	envNames map[string]bool, envVars map[string]varType, st *goStats) string {
	switch xv := sel.X.(type) {
	case *ast.Ident:
		if p, ok := fc.aliases[xv.Name]; ok {
			return p + "." + sel.Sel.Name
		}
		if vt, ok := envVars[xv.Name]; ok {
			return x.methodCallee(vt, sel.Sel.Name, st)
		}
		st.unresolvOther++
		return ""
	case *ast.CompositeLit:
		if vt, ok := typeOfExpr(fc, xv.Type); ok {
			return x.methodCallee(vt, sel.Sel.Name, st)
		}
	case *ast.UnaryExpr:
		if xv.Op == token.AND {
			if cl, ok := xv.X.(*ast.CompositeLit); ok {
				if vt, ok := typeOfExpr(fc, cl.Type); ok {
					return x.methodCallee(vt, sel.Sel.Name, st)
				}
			}
		}
	}
	st.unresolvOther++
	return ""
}

func (x *extractor) methodCallee(vt varType, m string, st *goStats) string {
	ptr := vt.pkg + ".(*" + vt.name + ")." + m
	plain := vt.pkg + ".(" + vt.name + ")." + m
	if x.methods[ptr] {
		return ptr
	}
	if x.methods[plain] {
		return plain
	}
	st.unresolvMethod++
	return ""
}

// ---------- ORIG side ----------

func loadOrigEdges(path string, stripFuncSuffix bool) (map[edge]bool, error) {
	f, err := os.Open(path)
	if err != nil {
		return nil, err
	}
	defer f.Close()
	out := map[edge]bool{}
	sc := bufio.NewScanner(f)
	sc.Buffer(make([]byte, 0, 64*1024), 1024*1024)
	n := 0
	for sc.Scan() {
		ln := strings.TrimSpace(sc.Text())
		if ln == "" || strings.HasPrefix(ln, "#") {
			continue
		}
		i := strings.Index(ln, "->")
		if i < 0 {
			continue
		}
		caller := strings.TrimSpace(ln[:i])
		callee := strings.TrimSpace(ln[i+2:])
		if caller == "" || callee == "" {
			continue
		}
		if stripFuncSuffix {
			caller = funcLitRe.ReplaceAllString(caller, "")
			callee = funcLitRe.ReplaceAllString(callee, "")
		}
		out[edge{caller, callee}] = true
		n++
	}
	if n == 0 {
		return nil, fmt.Errorf("no edges parsed from %s", path)
	}
	return out, sc.Err()
}
