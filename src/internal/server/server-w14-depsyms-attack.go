package server

// W14 dep-syms：ORIG (*attackRoll).missPermille（真缺漏，coverage-miss.tsv）。
// 照 master attackRoll 現形（server_gameplay.go:3787 attackRoll_missPermille
// 同一公式面），以 method 形補 ORIG 物件面。

// attackRoll：ORIG 攻擊判定物件（master 現形只有 free function 面所未還原 struct；
// 欄位照 master free function 讀取面：forced/dodge）。
type attackRoll struct {
	forced bool
	dodge  int
}

// missPermille 對應 ORIG (*attackRoll).missPermille @0xa1e740：
// forced=false → dodge-based miss（config.MissPerMilleOfDodge）；
// forced=true → env TW2_COMBAT_SLIP * 10 permille，clamp [0,800]。
func (r attackRoll) missPermille() int {
	return attackRoll_missPermille(r.forced, r.dodge)
}
