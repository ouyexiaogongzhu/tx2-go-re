package server

// server_ratemul.go — G10: data/rate_mul.xml port (zword rate multiplier system).
//
// zword decompile-verified structure:
//   - server--ExpMultiplier    @ mutex-guarded float64 global (g_19d7708)
//   - server--atkMulSnapshot   @ mutex-guarded globals g_19d7ed0/g_19d7ed8
//   - server--dodgeMulSnapshot @ mutex-guarded globals g_19d7ef0/g_19d7ef8
//   - server--chaAtkMulDamage  @ dmg*ChaAtkMultiplier() truncated to int, min 1;
//                               mult<=1 -> passthrough
//   - selfcheck--checkRateMul  @ compares Exp/Drop/Atk/Hp/Dodge/ChaAtk
//     multipliers against loaded expectations (rate_mul.xml driven)
//   - server--__*Server.applyMonHpMulToAll @ rescales every monster Mhp by
//     monsterHpMulMax then pushMonsterMaxHp
//
// XML shape = rateMulDoc (types.go): <ratemul version="1"> with
// exp/drop/atk/hp/dodge/cha_atk + per-tier atk_/hp_/dodge_ {normal,elite,boss}
// + <at> timestamp. Loaded once at Start; getters read under RWMutex like the
// zword mutex-guarded globals.

import (
	"encoding/xml"
	"math"
	"net/http"
	"os"
	"strconv"
	"sync"

	"tx2/internal/config"
)

type rateMulState struct {
	mu     sync.RWMutex
	loaded bool
	path   string
	exp    float64
	drop   float64
	atk    float64
	hp     float64
	dodge  float64
	chaAtk float64
	// tier-normalized (fall back to base when the tier tag is absent)
	atkNormal, atkElite, atkBoss       float64
	hpNormal, hpElite, hpBoss          float64
	dodgeNormal, dodgeElite, dodgeBoss float64
}

// gRateMul defaults to 1.0 multipliers (zword: globals initialized to 1.0
// before rate_mul.xml load); LoadRateMul overwrites from the file.
var gRateMul = rateMulState{
	exp: 1.0, drop: 1.0, atk: 1.0, hp: 1.0, dodge: 1.0, chaAtk: 1.0,
	atkNormal: 1.0, atkElite: 1.0, atkBoss: 1.0,
	hpNormal: 1.0, hpElite: 1.0, hpBoss: 1.0,
	dodgeNormal: 1.0, dodgeElite: 1.0, dodgeBoss: 1.0,
}

// ratemulVal: file value when set (>0), else default.
func ratemulVal(v *float64, def float64) float64 {
	if v != nil && *v > 0 {
		return *v
	}
	return def
}

// LoadRateMul parses data/rate_mul.xml (env TW2_RATE_MUL_XML) into gRateMul
// and returns the exp multiplier. Missing/invalid file keeps 1.0 defaults
// (zword: getters read mutex-guarded globals initialized to 1.0).
func LoadRateMul() float64 {
	p := config.EnvStr("TW2_RATE_MUL_XML", "data/rate_mul.xml")
	b, err := os.ReadFile(p)
	if err != nil {
		slog.Printf("LoadRateMul: %s: %v (defaults 1.0)", p, err)
		return 1.0
	}
	var doc rateMulDoc
	if err := xml.Unmarshal(b, &doc); err != nil {
		slog.Printf("LoadRateMul: parse %s: %v (defaults 1.0)", p, err)
		return 1.0
	}
	st := &gRateMul
	st.mu.Lock()
	defer st.mu.Unlock()
	st.loaded = true
	st.path = p
	st.exp = ratemulVal(doc.Exp, 1.0)
	st.drop = ratemulVal(doc.Drop, 1.0)
	st.atk = ratemulVal(doc.Atk, 1.0)
	st.hp = ratemulVal(doc.Hp, 1.0)
	st.dodge = ratemulVal(doc.Dodge, 1.0)
	st.chaAtk = ratemulVal(doc.ChaAtk, 1.0)
	st.atkNormal = ratemulVal(doc.AtkNormal, st.atk)
	st.atkElite = ratemulVal(doc.AtkElite, st.atk)
	st.atkBoss = ratemulVal(doc.AtkBoss, st.atk)
	st.hpNormal = ratemulVal(doc.HpNormal, st.hp)
	st.hpElite = ratemulVal(doc.HpElite, st.hp)
	st.hpBoss = ratemulVal(doc.HpBoss, st.hp)
	st.dodgeNormal = ratemulVal(doc.DodgeNormal, st.dodge)
	st.dodgeElite = ratemulVal(doc.DodgeElite, st.dodge)
	st.dodgeBoss = ratemulVal(doc.DodgeBoss, st.dodge)
	slog.Printf("LoadRateMul: loaded %s exp=%g drop=%g atk=%g hp=%g dodge=%g cha_atk=%g (tiers atk %g/%g/%g hp %g/%g/%g dodge %g/%g/%g)",
		p, st.exp, st.drop, st.atk, st.hp, st.dodge, st.chaAtk,
		st.atkNormal, st.atkElite, st.atkBoss, st.hpNormal, st.hpElite, st.hpBoss,
		st.dodgeNormal, st.dodgeElite, st.dodgeBoss)
	return st.exp
}

// rateMulLoaded reports whether a rate_mul.xml was parsed.
func rateMulLoaded() bool {
	gRateMul.mu.RLock()
	defer gRateMul.mu.RUnlock()
	return gRateMul.loaded
}

// gmRateMulQuery — GM rate tab backend: GET returns the current multipliers;
// exp/drop/atk/hp/dodge/cha_atk query params set them at runtime under the
// same mutex the gameplay getters read. Setting atk/hp/dodge also resets the
// three tiers to the new base (LoadRateMul semantics for a tag-less XML).
// Bad, non-positive, NaN or Inf values return ok:false — no silent no-op.
func gmRateMulQuery(r *http.Request) map[string]any {
	q := r.URL.Query()
	sets := map[string]float64{}
	for _, k := range []string{"exp", "drop", "atk", "hp", "dodge", "cha_atk"} {
		if v := q.Get(k); v != "" {
			f, err := strconv.ParseFloat(v, 64)
			if err != nil || f <= 0 || math.IsNaN(f) || math.IsInf(f, 0) {
				return map[string]any{"ok": false, "error": "bad " + k + ": " + v}
			}
			sets[k] = f
		}
	}
	st := &gRateMul
	st.mu.Lock()
	for k, f := range sets {
		switch k {
		case "exp":
			st.exp = f
		case "drop":
			st.drop = f
		case "atk":
			st.atk, st.atkNormal, st.atkElite, st.atkBoss = f, f, f, f
		case "hp":
			st.hp, st.hpNormal, st.hpElite, st.hpBoss = f, f, f, f
		case "dodge":
			st.dodge, st.dodgeNormal, st.dodgeElite, st.dodgeBoss = f, f, f, f
		case "cha_atk":
			st.chaAtk = f
		}
	}
	out := map[string]any{"ok": true, "ratemul": st.exp,
		"exp": st.exp, "drop": st.drop, "atk": st.atk, "hp": st.hp,
		"dodge": st.dodge, "chaAtk": st.chaAtk}
	st.mu.Unlock()
	if len(sets) > 0 {
		slog.Printf("gm ratemul set: %v", sets)
	}
	return out
}

// monTier — 0 normal, 1 elite, 2 boss.
// behavior-inferred (no tier table in the zword decompile corpus): StrongMark>0
// or Star>=4 -> elite; StrongMark>=2 or Star>=6 -> boss.
func monTierOf(m *monsterRec) int {
	if m == nil {
		return 0
	}
	if m.StrongMark >= 2 || m.Star >= 6 {
		return 2
	}
	if m.StrongMark > 0 || m.Star >= 4 {
		return 1
	}
	return 0
}

func atkMulForMon(m *monsterRec) float64 {
	gRateMul.mu.RLock()
	defer gRateMul.mu.RUnlock()
	switch monTierOf(m) {
	case 2:
		return gRateMul.atkBoss
	case 1:
		return gRateMul.atkElite
	}
	return gRateMul.atkNormal
}

func hpMulForMon(m *monsterRec) float64 {
	gRateMul.mu.RLock()
	defer gRateMul.mu.RUnlock()
	switch monTierOf(m) {
	case 2:
		return gRateMul.hpBoss
	case 1:
		return gRateMul.hpElite
	}
	return gRateMul.hpNormal
}

func dodgeMulForMon(m *monsterRec) float64 {
	gRateMul.mu.RLock()
	defer gRateMul.mu.RUnlock()
	switch monTierOf(m) {
	case 2:
		return gRateMul.dodgeBoss
	case 1:
		return gRateMul.dodgeElite
	}
	return gRateMul.dodgeNormal
}

// monHpBaseTier — monHpBase(lv) scaled by the monster's rate_mul hp tier
// multiplier, minimum 1. G10 wiring for loadSpawnedOnce/gmSpawnMonster.
func monHpBaseTier(lv int, m *monsterRec) uint32 {
	base := monHpBase(lv)
	mul := hpMulForMon(m)
	if mul <= 0 {
		return base
	}
	v := int64(math.Round(float64(base) * mul))
	if v < 1 {
		v = 1
	}
	return uint32(v)
}

// rateMulExpGrowth — the <exp> value used as the ExpNOfLv growth exponent
// (server_core.go comment: "Defaults base=40, growth=2.0 (rate_mul.xml
// <exp>2</exp>)"). Falls back to 2.0 when no file is loaded.
func rateMulExpGrowth() float64 {
	gRateMul.mu.RLock()
	defer gRateMul.mu.RUnlock()
	if gRateMul.loaded && gRateMul.exp > 0 {
		return gRateMul.exp
	}
	return 2.0
}

// chaAtkMulDamage — port of zword server--chaAtkMulDamage: when
// ChaAtkMultiplier() > 1, dmg *= mul truncated to int, minimum 1; else the
// damage passes through unchanged.
func chaAtkMulDamage(dmg int) int {
	mul := ChaAtkMultiplier()
	if mul <= 1.0 {
		return dmg
	}
	v := int(float64(dmg) * mul)
	if v < 1 {
		return 1
	}
	return v
}