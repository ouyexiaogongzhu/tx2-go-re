// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package skilldata
type PetBeast struct {
    Name       string `json:"name"`
    Model      int `json:"model"`
    Icon       string `json:"icon"`
    Scale      float64 `json:"scale"`
    Proto      int `json:"proto"`
    ProtoName  string `json:"proto_name"`
}

type Skill struct {
    ID         int `json:"id"`
    Name       string `json:"name"`
    School     int `json:"school"`
    Diff       int `json:"diff"`
    Hard       int `json:"hard"`
    Row        int `json:"row"`
    Type       int `json:"type"`
    IsPk       int `json:"ispk"`
    Apper      []int `json:"apper"`
    Levels     []SkillLevel `json:"levels"`
}

type SkillLevel struct {
    CastMS     int `json:"cast_ms"`
    RangeM     int `json:"range_m"`
    RecoverMS  int `json:"recover_ms"`
    CoolMS     int `json:"cool_ms"`
    SP         int `json:"sp"`
    Might      string `json:"might"`
    DmgType    int `json:"dmgtp"`
    TargType   int `json:"targ_type"`
    TargCamp   int `json:"targ_camp"`
    TargSwitch int `json:"targ_switch"`
    CtmSec     int `json:"ctm_sec"`
    Clv        int `json:"clv"`
    Etp        int `json:"etp"`
    Estp       int `json:"estp"`
    NeedFace   int `json:"need_face"`
    CreateType int `json:"create_type"`
    CreateID   int `json:"create_id"`
    State      int `json:"state"`
    StateNeed  int `json:"state_need"`
    AcoMS      int `json:"aco_ms"`
    Hgt        int `json:"hgt"`
    HP         int `json:"hp"`
}

// --- placeholders (defs lost in reconstruction) ---
type AcoMS int // placeholder: skilldata.AcoMS def missing (empty reconstruction)
type Apper int // placeholder: skilldata.Apper def missing (empty reconstruction)
type CastMS int // placeholder: skilldata.CastMS def missing (empty reconstruction)
type Clv int // placeholder: skilldata.Clv def missing (empty reconstruction)
type CoolMS int // placeholder: skilldata.CoolMS def missing (empty reconstruction)
type CreateID int // placeholder: skilldata.CreateID def missing (empty reconstruction)
type CreateType int // placeholder: skilldata.CreateType def missing (empty reconstruction)
type CtmSec int // placeholder: skilldata.CtmSec def missing (empty reconstruction)
type Diff int // placeholder: skilldata.Diff def missing (empty reconstruction)
type DmgType int // placeholder: skilldata.DmgType def missing (empty reconstruction)
type Estp int // placeholder: skilldata.Estp def missing (empty reconstruction)
type Etp int // placeholder: skilldata.Etp def missing (empty reconstruction)
type HP int // placeholder: skilldata.HP def missing (empty reconstruction)
type Hard int // placeholder: skilldata.Hard def missing (empty reconstruction)
type Hgt int // placeholder: skilldata.Hgt def missing (empty reconstruction)
type ID int // placeholder: skilldata.ID def missing (empty reconstruction)
type Icon int // placeholder: skilldata.Icon def missing (empty reconstruction)
type IsPk int // placeholder: skilldata.IsPk def missing (empty reconstruction)
type Levels int // placeholder: skilldata.Levels def missing (empty reconstruction)
type Might int // placeholder: skilldata.Might def missing (empty reconstruction)
type Model int // placeholder: skilldata.Model def missing (empty reconstruction)
type Name int // placeholder: skilldata.Name def missing (empty reconstruction)
type NeedFace int // placeholder: skilldata.NeedFace def missing (empty reconstruction)
type Proto int // placeholder: skilldata.Proto def missing (empty reconstruction)
type ProtoName int // placeholder: skilldata.ProtoName def missing (empty reconstruction)
type RangeM int // placeholder: skilldata.RangeM def missing (empty reconstruction)
type RecoverMS int // placeholder: skilldata.RecoverMS def missing (empty reconstruction)
type Row int // placeholder: skilldata.Row def missing (empty reconstruction)
type SP int // placeholder: skilldata.SP def missing (empty reconstruction)
type Scale int // placeholder: skilldata.Scale def missing (empty reconstruction)
type School int // placeholder: skilldata.School def missing (empty reconstruction)
type State int // placeholder: skilldata.State def missing (empty reconstruction)
type StateNeed int // placeholder: skilldata.StateNeed def missing (empty reconstruction)
type TargCamp int // placeholder: skilldata.TargCamp def missing (empty reconstruction)
type TargSwitch int // placeholder: skilldata.TargSwitch def missing (empty reconstruction)
type TargType int // placeholder: skilldata.TargType def missing (empty reconstruction)
type Type int // placeholder: skilldata.Type def missing (empty reconstruction)
type errStateTableT int // placeholder: skilldata.errStateTableT def missing (empty reconstruction)
