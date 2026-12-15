// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package itemdata
type Combat struct {
    PhyAtkMin  int
    PhyAtkMax  int
    MagAtkMin  int
    MagAtkMax  int
    PhyDef     int
    MagDef     int
    Hit        int
    Avoid      int
    Cri        int
    HpRegen    int
    SpRegen    int
    MaxHP      int
    MaxSP      int
}

type Entry struct {
    ID         int `json:"id"`
    Name       string `json:"name"`
    Type       int `json:"type"`
    TypeName   string `json:"typeName"`
    Kind       string `json:"kind"`
    Stype      int `json:"stype"`
    Lv         int `json:"lv"`
    ReqLv      int `json:"reqLv"`
    Wt         int `json:"wt"`
    Mwrap      int `json:"mwrap"`
    Pr         int `json:"pr"`
    Rpr        int `json:"rpr"`
    Sch        int `json:"sch"`
    SchName    string `json:"schName"`
    Icon       int `json:"icon"`
    Model      string `json:"model"`
    Visual     bool `json:"visual"`
}

type Item struct {
    ID         int `json:"id"`
    Name       string `json:"name"`
    Type       int `json:"type"`
    Stype      int `json:"stype"`
    Pr         int `json:"pr"`
    Rpr        int `json:"rpr"`
    Wt         int `json:"wt"`
    Lv         int `json:"lv"`
    Mwrap      int `json:"mwrap"`
    ReqLv      int `json:"reqlv"`
    Atype      int `json:"atype"`
    Pmin       int `json:"pmin"`
    Pmax       int `json:"pmax"`
    Mdur       int `json:"mdur"`
    Sch        int `json:"sch"`
    Hgt        int `json:"hgt"`
    Rng        int `json:"range"`
    Spd        int `json:"atspd"`
    Mmin       int `json:"mmin"`
    Mmax       int `json:"mmax"`
    Pdef       int `json:"pdef"`
    Mdef       int `json:"mdef"`
    Avoid      int `json:"avoid"`
    Hit        int `json:"hit"`
    Cri        int `json:"cri"`
    Rhp        int `json:"rhp"`
    Rsp        int `json:"rsp"`
    Mhp        int `json:"mhp"`
    Msp        int `json:"msp"`
    LearnSkill int `json:"learn_skill"`
    UseSch     int `json:"use_sch"`
    UseLv      int `json:"use_lv"`
    Intro      string `json:"intro"`
    Horse      int `json:"horse"`
    Power      int `json:"power"`
    Shape      int `json:"shape"`
    NeedTarget int `json:"need_target"`
    Prototype  int `json:"prototype"`
    Hp         int `json:"hp"`
    Sp         int `json:"sp"`
    UseMaxLv   int `json:"use_max_lv"`
    SelfCooldown int `json:"self_cooldown"`
    CommonCooldown int `json:"common_cooldown"`
    FoodTime   int `json:"food_time"`
    Dst        int `json:"dst"`
    PP         int `json:"pp"`
    Utime      int `json:"utime"`
    Str        int `json:"str"`
    Con        int `json:"con"`
    Int        int `json:"int"`
    Mind       int `json:"mind"`
    Dex        int `json:"dex"`
    Dog        int `json:"dog"`
    Ntr        int `json:"ntr"`
    Nconsign   int `json:"nconsign"`
    Tricks     map[int]int `json:"-"`
    Extra      map[string]int `json:"-"`
}

type LevelRef struct {
    AtkMin     int
    AtkMax     int
    PhyDef     int
    MagDef     int
    SrcLv      int
    DefSrcLv   int
    Weapons    int
    Armors     int
}

type Visual struct {
    Name       string `json:"name"`
    Icon       int `json:"icon"`
    Model      string `json:"model"`
    Src        string `json:"src"`
    Male       map[string]interface {} `json:"male"`
    Female     map[string]interface {} `json:"female"`
}

type WeaponAlias struct {
    To         int `json:"to"`
    Kind       string `json:"kind"`
    Why        string `json:"why"`
}

type bucket struct {
    pmin       []int
    pmax       []int
    pdef       []int
    mdef       []int
}

type filled struct {
    lv         int
    r          LevelRef
}

// --- placeholders (defs lost in reconstruction) ---
type Armors int // placeholder: itemdata.Armors def missing (empty reconstruction)
type AtkMax int // placeholder: itemdata.AtkMax def missing (empty reconstruction)
type AtkMin int // placeholder: itemdata.AtkMin def missing (empty reconstruction)
type Atype int // placeholder: itemdata.Atype def missing (empty reconstruction)
type Avoid int // placeholder: itemdata.Avoid def missing (empty reconstruction)
type CommonCooldown int // placeholder: itemdata.CommonCooldown def missing (empty reconstruction)
type Con int // placeholder: itemdata.Con def missing (empty reconstruction)
type Cri int // placeholder: itemdata.Cri def missing (empty reconstruction)
type DefSrcLv int // placeholder: itemdata.DefSrcLv def missing (empty reconstruction)
type Dex int // placeholder: itemdata.Dex def missing (empty reconstruction)
type Dog int // placeholder: itemdata.Dog def missing (empty reconstruction)
type Dst int // placeholder: itemdata.Dst def missing (empty reconstruction)
type Extra int // placeholder: itemdata.Extra def missing (empty reconstruction)
type Female int // placeholder: itemdata.Female def missing (empty reconstruction)
type FoodTime int // placeholder: itemdata.FoodTime def missing (empty reconstruction)
type Hgt int // placeholder: itemdata.Hgt def missing (empty reconstruction)
type Hit int // placeholder: itemdata.Hit def missing (empty reconstruction)
type Horse int // placeholder: itemdata.Horse def missing (empty reconstruction)
type Hp int // placeholder: itemdata.Hp def missing (empty reconstruction)
type HpRegen int // placeholder: itemdata.HpRegen def missing (empty reconstruction)
type ID int // placeholder: itemdata.ID def missing (empty reconstruction)
type Icon int // placeholder: itemdata.Icon def missing (empty reconstruction)
type Int int // placeholder: itemdata.Int def missing (empty reconstruction)
type Intro int // placeholder: itemdata.Intro def missing (empty reconstruction)
type Kind int // placeholder: itemdata.Kind def missing (empty reconstruction)
type LearnSkill int // placeholder: itemdata.LearnSkill def missing (empty reconstruction)
type Lv int // placeholder: itemdata.Lv def missing (empty reconstruction)
type MagAtkMax int // placeholder: itemdata.MagAtkMax def missing (empty reconstruction)
type MagAtkMin int // placeholder: itemdata.MagAtkMin def missing (empty reconstruction)
type MagDef int // placeholder: itemdata.MagDef def missing (empty reconstruction)
type Male int // placeholder: itemdata.Male def missing (empty reconstruction)
type MaxHP int // placeholder: itemdata.MaxHP def missing (empty reconstruction)
type MaxSP int // placeholder: itemdata.MaxSP def missing (empty reconstruction)
type Mdef int // placeholder: itemdata.Mdef def missing (empty reconstruction)
type Mdur int // placeholder: itemdata.Mdur def missing (empty reconstruction)
type Mhp int // placeholder: itemdata.Mhp def missing (empty reconstruction)
type Mind int // placeholder: itemdata.Mind def missing (empty reconstruction)
type Mmax int // placeholder: itemdata.Mmax def missing (empty reconstruction)
type Mmin int // placeholder: itemdata.Mmin def missing (empty reconstruction)
type Model int // placeholder: itemdata.Model def missing (empty reconstruction)
type Msp int // placeholder: itemdata.Msp def missing (empty reconstruction)
type Mwrap int // placeholder: itemdata.Mwrap def missing (empty reconstruction)
type Name int // placeholder: itemdata.Name def missing (empty reconstruction)
type Nconsign int // placeholder: itemdata.Nconsign def missing (empty reconstruction)
type NeedTarget int // placeholder: itemdata.NeedTarget def missing (empty reconstruction)
type Ntr int // placeholder: itemdata.Ntr def missing (empty reconstruction)
type PP int // placeholder: itemdata.PP def missing (empty reconstruction)
type Pdef int // placeholder: itemdata.Pdef def missing (empty reconstruction)
type PhyAtkMax int // placeholder: itemdata.PhyAtkMax def missing (empty reconstruction)
type PhyAtkMin int // placeholder: itemdata.PhyAtkMin def missing (empty reconstruction)
type PhyDef int // placeholder: itemdata.PhyDef def missing (empty reconstruction)
type Pmax int // placeholder: itemdata.Pmax def missing (empty reconstruction)
type Pmin int // placeholder: itemdata.Pmin def missing (empty reconstruction)
type Power int // placeholder: itemdata.Power def missing (empty reconstruction)
type Pr int // placeholder: itemdata.Pr def missing (empty reconstruction)
type Prototype int // placeholder: itemdata.Prototype def missing (empty reconstruction)
type ReqLv int // placeholder: itemdata.ReqLv def missing (empty reconstruction)
type Rhp int // placeholder: itemdata.Rhp def missing (empty reconstruction)
type Rng int // placeholder: itemdata.Rng def missing (empty reconstruction)
type Rpr int // placeholder: itemdata.Rpr def missing (empty reconstruction)
type Rsp int // placeholder: itemdata.Rsp def missing (empty reconstruction)
type Sch int // placeholder: itemdata.Sch def missing (empty reconstruction)
type SchName int // placeholder: itemdata.SchName def missing (empty reconstruction)
type SelfCooldown int // placeholder: itemdata.SelfCooldown def missing (empty reconstruction)
type Shape int // placeholder: itemdata.Shape def missing (empty reconstruction)
type Sp int // placeholder: itemdata.Sp def missing (empty reconstruction)
type SpRegen int // placeholder: itemdata.SpRegen def missing (empty reconstruction)
type Spd int // placeholder: itemdata.Spd def missing (empty reconstruction)
type Src int // placeholder: itemdata.Src def missing (empty reconstruction)
type SrcLv int // placeholder: itemdata.SrcLv def missing (empty reconstruction)
type Str int // placeholder: itemdata.Str def missing (empty reconstruction)
type Stype int // placeholder: itemdata.Stype def missing (empty reconstruction)
type To int // placeholder: itemdata.To def missing (empty reconstruction)
type Tricks int // placeholder: itemdata.Tricks def missing (empty reconstruction)
type Type int // placeholder: itemdata.Type def missing (empty reconstruction)
type TypeName int // placeholder: itemdata.TypeName def missing (empty reconstruction)
type UseLv int // placeholder: itemdata.UseLv def missing (empty reconstruction)
type UseMaxLv int // placeholder: itemdata.UseMaxLv def missing (empty reconstruction)
type UseSch int // placeholder: itemdata.UseSch def missing (empty reconstruction)
type Utime int // placeholder: itemdata.Utime def missing (empty reconstruction)
type Weapons int // placeholder: itemdata.Weapons def missing (empty reconstruction)
type Why int // placeholder: itemdata.Why def missing (empty reconstruction)
type Wt int // placeholder: itemdata.Wt def missing (empty reconstruction)
