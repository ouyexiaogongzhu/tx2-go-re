// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package selfcheck
type Report struct {
    Results    []Result
    Notes      []string
}

type Result struct {
    Name       string
    OK         bool
    Got        string
    Want       string
    Note       string
}

type bsd struct {
    n          int
    name       string
    d          float64
}

type pt struct {
    x          float64
    z          float64
}

// --- placeholders (defs lost in reconstruction) ---
type Got int // placeholder: selfcheck.Got def missing (empty reconstruction)
type Name int // placeholder: selfcheck.Name def missing (empty reconstruction)
type Note int // placeholder: selfcheck.Note def missing (empty reconstruction)
type Notes int // placeholder: selfcheck.Notes def missing (empty reconstruction)
type OK int // placeholder: selfcheck.OK def missing (empty reconstruction)
type Results int // placeholder: selfcheck.Results def missing (empty reconstruction)
type Want int // placeholder: selfcheck.Want def missing (empty reconstruction)
