package remotedb

import (
	"math"
	"testing"
)

// putVal(float64) must ride IEEE-754 bits: the receiver decodes tagFloat with
// Float64frombits, so a uint64(v) encode turned posX=1582.0 into the denormal
// 7.816e-321 on disk (characters id=11 pos-reset defect, 2026-12-26).
func TestFloat64EncodeDecodeRoundTrip(t *testing.T) {
	vals := []float64{1582.0, 1.0, -302.5, 0.5}
	args := make([]interface{}, len(vals))
	for i, v := range vals {
		args[i] = v
	}
	const q = "UPDATE characters SET posX=?, posY=?, posZ=?, yawB=?"
	frame := encodeStmt(q, args)
	gotQ, got, err := decodeStmt(frame)
	if err != nil {
		t.Fatalf("decodeStmt: %v", err)
	}
	if gotQ != q {
		t.Fatalf("query %q", gotQ)
	}
	for i, want := range vals {
		v, ok := got[i].(float64)
		if !ok {
			t.Fatalf("arg %d is %T, want float64", i, got[i])
		}
		if math.Float64bits(v) != math.Float64bits(want) {
			t.Errorf("arg %d round-trip: got %v bits=%#x, want %v bits=%#x",
				i, v, math.Float64bits(v), want, math.Float64bits(want))
		}
	}
}
