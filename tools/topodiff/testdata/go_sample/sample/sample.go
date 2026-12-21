// Golden sample (Go side): exactly 3 functions.
//
//	Alpha -> Beta, Alpha -> Gamma, Beta -> Gamma
//
// See main_test.go TestGoldenDiff for the expected difference vs
// testdata/orig_edges_sample.tsv.
package sample

func Alpha() {
	Beta()
	Gamma()
}

func Beta() {
	Gamma()
}

func Gamma() {}
