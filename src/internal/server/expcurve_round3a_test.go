package server

import "testing"

func TestExpCurveRound3A(t *testing.T) {
	// table A verified against tw2server.exe .data VA 0x13f5380
	if expCurveCum[0] != 0 || expCurveCum[1] != 0 || expCurveCum[2] != 40 || expCurveCum[3] != 160 || expCurveCum[100] != 4220611491 {
		t.Fatalf("expCurveCum mismatch: %d %d %d %d %d", expCurveCum[0], expCurveCum[1], expCurveCum[2], expCurveCum[3], expCurveCum[100])
	}
	if expCurveDelta[0] != 0 || expCurveDelta[99] != 407852830 {
		t.Fatalf("expCurveDelta mismatch")
	}
	// ExpNOfLv: base 40 growth 2 -> lv1=40, lv2=40, lv11=40*100=4000
	if got := ExpNOfLv(1); got != 40 {
		t.Errorf("ExpNOfLv(1)=%d want 40", got)
	}
	if got := ExpNOfLv(11); got != 4000 {
		t.Errorf("ExpNOfLv(11)=%d want 4000", got)
	}
	// KillMonsterExp: lv=10 expf=1 -> 10*1/ExpNOfLv(10)*1*1+0.5; ExpNOfLv(10)=40*81=3240 -> 0.003+0.5 -> 0 -> min 1
	if got := KillMonsterExp(10, 1.0); got != 1 {
		t.Errorf("KillMonsterExp(10,1)=%d want 1", got)
	}
	// big expf scales: lv=50 expf=1000 -> 50*1000/(40*49^2)=50000/96040=0.52+0.5=1.02 -> 1
	if got := KillMonsterExp(50, 1000.0); got < 1 {
		t.Errorf("KillMonsterExp(50,1000)=%d", got)
	}
	if got := KillMonsterExp(0, 1.0); got != 0 {
		t.Errorf("KillMonsterExp(0,1)=%d want 0", got)
	}
	// dropChanceBpsWithDropf: 4000bps dropf=1 mult=1 -> 0.4; cap 0.8
	if got := dropChanceBpsWithDropf(4000, 1.0); got != 0.4 {
		t.Errorf("dropChanceBpsWithDropf(4000,1)=%v want 0.4", got)
	}
	if got := dropChanceBpsWithDropf(10000, 1.0); got != 0.8 {
		t.Errorf("cap fail: %v want 0.8", got)
	}
	// levelDeltaFactor: mon>=player -> 1.0; player 10 vs mon 5 -> delta 5 <10 -> (10-5)/100=0.05
	if got := levelDeltaFactor(5, 10); got != 1.0 {
		t.Errorf("ldf(5,10)=%v want 1", got)
	}
	if got := levelDeltaFactor(10, 5); got != 0.05 {
		t.Errorf("ldf(10,5)=%v want 0.05", got)
	}
	if got := levelDeltaFactor(30, 5); got != 0 {
		t.Errorf("ldf(30,5)=%v want 0", got)
	}
	// RollSoulBall star gating
	if RollSoulBall(0, 1.0) {
		t.Errorf("star 0 should never drop")
	}
}