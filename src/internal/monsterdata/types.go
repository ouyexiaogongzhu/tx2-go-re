// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package monsterdata
type DocSkillRow struct {
    Bead       string `json:"bead"`
    Skills     []int `json:"skills"`
    Passives   []string `json:"passives"`
    Src        string `json:"src"`
    KinFrom    string `json:"kinFrom,omitempty"`
    KinWhy     string `json:"kinWhy,omitempty"`
}

type Kind int;

type Monster struct {
    ID         int `json:"id"`
    Name       string `json:"name"`
    Lv         int `json:"lv"`
    Prototype  int `json:"prototype"`
    StrongMark int `json:"strong_mark"`
    Star       int `json:"star"`
    CType      int `json:"ctype"`
    ActByDamage int `json:"act_by_damage"`
    ActBySignal int `json:"act_by_signal"`
    ActByTrigger int `json:"act_by_trigger"`
    StrArg     int `json:"str_arg"`
    DexArg     int `json:"dex_arg"`
    IntArg     int `json:"int_arg"`
    ConArg     int `json:"con_arg"`
    MindArg    int `json:"mind_arg"`
    DogArg     int `json:"dog_arg"`
    BodySize   float64 `json:"body_size"`
    SsCost     int `json:"sscost"`
    Ttl        int `json:"ttl"`
    AttackType int `json:"attack_type"`
    AttackMode int `json:"attack_mode"`
    SoulBall   int `json:"soul_ball"`
    Expf       float64 `json:"expf"`
    Dropf      float64 `json:"dropf"`
}

type ProtoSkillRow struct {
    Skills     []int `json:"skills"`
    PSkills    []int `json:"pskills"`
}

// --- placeholders (defs lost in reconstruction) ---
type ActByDamage int // placeholder: monsterdata.ActByDamage def missing (empty reconstruction)
type ActBySignal int // placeholder: monsterdata.ActBySignal def missing (empty reconstruction)
type ActByTrigger int // placeholder: monsterdata.ActByTrigger def missing (empty reconstruction)
type AttackMode int // placeholder: monsterdata.AttackMode def missing (empty reconstruction)
type AttackType int // placeholder: monsterdata.AttackType def missing (empty reconstruction)
type Bead int // placeholder: monsterdata.Bead def missing (empty reconstruction)
type BodySize int // placeholder: monsterdata.BodySize def missing (empty reconstruction)
type CType int // placeholder: monsterdata.CType def missing (empty reconstruction)
type ConArg int // placeholder: monsterdata.ConArg def missing (empty reconstruction)
type DexArg int // placeholder: monsterdata.DexArg def missing (empty reconstruction)
type DogArg int // placeholder: monsterdata.DogArg def missing (empty reconstruction)
type Dropf int // placeholder: monsterdata.Dropf def missing (empty reconstruction)
type Expf int // placeholder: monsterdata.Expf def missing (empty reconstruction)
type ID int // placeholder: monsterdata.ID def missing (empty reconstruction)
type IntArg int // placeholder: monsterdata.IntArg def missing (empty reconstruction)
type KinFrom int // placeholder: monsterdata.KinFrom def missing (empty reconstruction)
type KinWhy int // placeholder: monsterdata.KinWhy def missing (empty reconstruction)
type Lv int // placeholder: monsterdata.Lv def missing (empty reconstruction)
type MindArg int // placeholder: monsterdata.MindArg def missing (empty reconstruction)
type Name int // placeholder: monsterdata.Name def missing (empty reconstruction)
type PSkills int // placeholder: monsterdata.PSkills def missing (empty reconstruction)
type Passives int // placeholder: monsterdata.Passives def missing (empty reconstruction)
type Prototype int // placeholder: monsterdata.Prototype def missing (empty reconstruction)
type Skills int // placeholder: monsterdata.Skills def missing (empty reconstruction)
type SoulBall int // placeholder: monsterdata.SoulBall def missing (empty reconstruction)
type Src int // placeholder: monsterdata.Src def missing (empty reconstruction)
type SsCost int // placeholder: monsterdata.SsCost def missing (empty reconstruction)
type Star int // placeholder: monsterdata.Star def missing (empty reconstruction)
type StrArg int // placeholder: monsterdata.StrArg def missing (empty reconstruction)
type StrongMark int // placeholder: monsterdata.StrongMark def missing (empty reconstruction)
type Ttl int // placeholder: monsterdata.Ttl def missing (empty reconstruction)
