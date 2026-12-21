package server

import "fmt"

// spaceCheckItem mirrors the ORIG report row (72B: name/ok/detail/hint + 16B
// always-nil trailing field, dropped here).
type spaceCheckItem struct {
	name   string
	ok     bool
	detail string
	hint   string
}

// checkSpace appends one row per space probe to out.
// spaceProbeCount: ORIG hardcodes 5 probes; bump only if the probe set grows.
func checkSpace(out *[]spaceCheckItem, spaceProbeCount int) {
	for i := 0; i < spaceProbeCount; i++ {
		res := probeSpace(i) // ORIG: server.R357SmokeForTest(i)
		if res.err != nil || res.count < 5 {
			*out = append(*out, spaceCheckItem{
				name:   "space probe " + fmt.Sprintf("%d", i),
				ok:     false,
				detail: fmt.Sprintf("space probe %d: %v", i, res.err),
				hint:   "check space",
			})
			return
		}
		ok := true
		for _, f := range res.fields {
			ok = ok && f == res.want
		}
		*out = append(*out, spaceCheckItem{
			name:   "space probe " + fmt.Sprintf("%d", i),
			ok:     ok,
			detail: fmt.Sprintf("space probe %d: %d fields", i, res.count),
			hint:   "verify",
		})
	}
}

// --- TODO-orphan（單檔 vet 用，合併時刪） ---
// 真 checkSpace 係 (*Report) 方法：tx2/internal/selfcheck/checks.go:226；ORIG 探針係
// server.R357SmokeForTest（tx2/internal/server/server_gm.go:892）。本 draft 獨立函數形，
// probeSpace 真體未還原，殼只令本檔可 vet。
type spaceProbeRes struct {
	err    error
	count  int
	fields []uint64
	want   uint64
}

func probeSpace(i int) spaceProbeRes {
	_ = i
	return spaceProbeRes{count: 5, fields: []uint64{1, 1, 1, 1, 1}, want: 1}
}
