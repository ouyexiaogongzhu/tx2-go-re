// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package protocol
import (
	"tx2/internal/randprop"
)
type AccountLoginIE struct {
    Blobs      []PackedBlob
}

type BaseAppPacket struct {
    Kind       string
    Flags      uint8
    MsgID      uint8
    HasSeq     bool
    Seq        uint32
    AckCount   int
    Acks       []uint32
    BodyEnd    int
    RequestID  uint32
    HasReqID   bool
    Key        uint32
    IEs        []*IE
    IE         *IE
    Rest       int
    Choked     bool
    IECount    int
    More       []IEMore
    Error      string
}

type BoatLeg struct {
    DestCityNo int
    ShowCityNo int
    Money      int
    War        int
}

type CreateCharacterIE struct {
    Kind       string
    NameHex    string
    Name       string
    Sex        int
    Face       int
    Rate       float64
    Hair       int
    HairColor  int
    Birthplace int
    Error      string
}

type DakBidRow struct {
    Slot       int
    Status     int
    Name       string
    Money      int
}

type DakIncomeEntry struct {
    Days       int
    Interval   int
    Income     int
    Outset     int
}

type EffectState struct {
    ID         int
    Lv         int
}

type IE struct {
    ID         uint8
    Fixed      bool
    Len        int
    Body       []uint8
    Offset     int
    End        int
    Truncated  bool
    Overrun    bool
    Choked     bool
    Moving     bool
    BundleMoving bool
    AccountLogin *AccountLoginIE
    CreateChar *CreateCharacterIE
    SelectChar *SelectCharacterIE
    Pose       *PoseUpdate
    Rest       int
    IECount    int
    More       []IEMore
}

type IEMore struct {
    ID         uint8
    Len        int
}

type LoginRequest struct {
    Flags      uint8
    MsgID      uint8
    Declared   int
    RequestID  uint32
    HasRequestID bool
    NextOffset int
    HasSeq     bool
    Seq        uint32
    AckCount   int
    Acks       []uint32
    AccountWidth int
    Account    string
    AccountHex string
    PwdDigest  string // task9: client password digest (md5 hex) after account\0 in the login tail
    Error      string
    Tail       []uint8
    tailOff    int // ORIG field_88：tail 喺 wire body 起始偏移（W14 dep-syms，TailSegments 用）
    ErrCode    int // +0x78 recovered from ParseLoginRequest pseudocode
}

type LootItemRef struct {
    ID         int
    Count      int
    Star       int
    Props      []randprop.Prop
}

type MoveStream struct {
    SubID      uint8
    Pos        [3]float64
    HasPos     bool
}

type NpcOption struct {
    Value      int
    Text       string
    Flag       int
    Confirm    string
}

type PackedBlob struct {
    N          int
    Hex        string
    Text       string
    Error      string
}

type PoseUpdate struct {
    Kind       string
    EID        int32
    Lead       int32
    Pos        [3]float64
    Tail       [2]float64
    TailRaw    [2]uint32
    YawB       int8
    PitchB     int8
}

type SelectCharacterIE struct {
    Kind       string
    NameHex    string
    Name       string
    Error      string
}

type ShopPageSlot struct {
    Pos        int
    ID         uint16
    CWrap      uint16
}

type SkillHitPair struct {
    TargetEID  int32
    Direct     []int
    Brood      []int
    Die        bool
    Fx         bool
}

type SkillQueryEntry struct {
    SkillID    int
    Realm      int
}

type SoulVal struct {
    Index      int
    Prototype  int
    Power      int
    MaxSsLv    int
    Skills     []uint8
    PSkills    []uint8
    SsTime     float32
    SsCost     int
    TTL        int
}

type pyItemAttr struct {
    Key        string
    Value      int
}

// --- placeholders (defs lost in reconstruction) ---
type Account int // placeholder: protocol.Account def missing (empty reconstruction)
type AccountHex int // placeholder: protocol.AccountHex def missing (empty reconstruction)
type AccountLogin int // placeholder: protocol.AccountLogin def missing (empty reconstruction)
type AccountWidth int // placeholder: protocol.AccountWidth def missing (empty reconstruction)
type AckCount int // placeholder: protocol.AckCount def missing (empty reconstruction)
type Acks int // placeholder: protocol.Acks def missing (empty reconstruction)
type Birthplace int // placeholder: protocol.Birthplace def missing (empty reconstruction)
type Blobs int // placeholder: protocol.Blobs def missing (empty reconstruction)
type Body int // placeholder: protocol.Body def missing (empty reconstruction)
type BodyEnd int // placeholder: protocol.BodyEnd def missing (empty reconstruction)
type Brood int // placeholder: protocol.Brood def missing (empty reconstruction)
type BundleMoving int // placeholder: protocol.BundleMoving def missing (empty reconstruction)
type CWrap int // placeholder: protocol.CWrap def missing (empty reconstruction)
type Choked int // placeholder: protocol.Choked def missing (empty reconstruction)
type Confirm int // placeholder: protocol.Confirm def missing (empty reconstruction)
type Count int // placeholder: protocol.Count def missing (empty reconstruction)
type CreateChar int // placeholder: protocol.CreateChar def missing (empty reconstruction)
type Days int // placeholder: protocol.Days def missing (empty reconstruction)
type Declared int // placeholder: protocol.Declared def missing (empty reconstruction)
type DestCityNo int // placeholder: protocol.DestCityNo def missing (empty reconstruction)
type Die int // placeholder: protocol.Die def missing (empty reconstruction)
type Direct int // placeholder: protocol.Direct def missing (empty reconstruction)
type EID int // placeholder: protocol.EID def missing (empty reconstruction)
type End int // placeholder: protocol.End def missing (empty reconstruction)
type Face int // placeholder: protocol.Face def missing (empty reconstruction)
type Fixed int // placeholder: protocol.Fixed def missing (empty reconstruction)
type Flag int // placeholder: protocol.Flag def missing (empty reconstruction)
type Flags int // placeholder: protocol.Flags def missing (empty reconstruction)
type Fx int // placeholder: protocol.Fx def missing (empty reconstruction)
type Hair int // placeholder: protocol.Hair def missing (empty reconstruction)
type HairColor int // placeholder: protocol.HairColor def missing (empty reconstruction)
type HasPos int // placeholder: protocol.HasPos def missing (empty reconstruction)
type HasReqID int // placeholder: protocol.HasReqID def missing (empty reconstruction)
type HasRequestID int // placeholder: protocol.HasRequestID def missing (empty reconstruction)
type HasSeq int // placeholder: protocol.HasSeq def missing (empty reconstruction)
type Hex int // placeholder: protocol.Hex def missing (empty reconstruction)
type ID int // placeholder: protocol.ID def missing (empty reconstruction)
type IECount int // placeholder: protocol.IECount def missing (empty reconstruction)
type IEs int // placeholder: protocol.IEs def missing (empty reconstruction)
type Income int // placeholder: protocol.Income def missing (empty reconstruction)
type Index int // placeholder: protocol.Index def missing (empty reconstruction)
type Interval int // placeholder: protocol.Interval def missing (empty reconstruction)
type Key int // placeholder: protocol.Key def missing (empty reconstruction)
type Kind int // placeholder: protocol.Kind def missing (empty reconstruction)
type Lead int // placeholder: protocol.Lead def missing (empty reconstruction)
type Len int // placeholder: protocol.Len def missing (empty reconstruction)
type Lv int // placeholder: protocol.Lv def missing (empty reconstruction)
type MaxSsLv int // placeholder: protocol.MaxSsLv def missing (empty reconstruction)
type Money int // placeholder: protocol.Money def missing (empty reconstruction)
type More int // placeholder: protocol.More def missing (empty reconstruction)
type Moving int // placeholder: protocol.Moving def missing (empty reconstruction)
type MsgID int // placeholder: protocol.MsgID def missing (empty reconstruction)
type N int // placeholder: protocol.N def missing (empty reconstruction)
type Name int // placeholder: protocol.Name def missing (empty reconstruction)
type NameHex int // placeholder: protocol.NameHex def missing (empty reconstruction)
type NextOffset int // placeholder: protocol.NextOffset def missing (empty reconstruction)
type Offset int // placeholder: protocol.Offset def missing (empty reconstruction)
type Outset int // placeholder: protocol.Outset def missing (empty reconstruction)
type Overrun int // placeholder: protocol.Overrun def missing (empty reconstruction)
type PSkills int // placeholder: protocol.PSkills def missing (empty reconstruction)
type PitchB int // placeholder: protocol.PitchB def missing (empty reconstruction)
type Pos int // placeholder: protocol.Pos def missing (empty reconstruction)
type Pose int // placeholder: protocol.Pose def missing (empty reconstruction)
type Power int // placeholder: protocol.Power def missing (empty reconstruction)
type Prop int // placeholder: protocol.Prop def missing (empty reconstruction)
type Props int // placeholder: protocol.Props def missing (empty reconstruction)
type Prototype int // placeholder: protocol.Prototype def missing (empty reconstruction)
type Rate int // placeholder: protocol.Rate def missing (empty reconstruction)
type Realm int // placeholder: protocol.Realm def missing (empty reconstruction)
type RequestID int // placeholder: protocol.RequestID def missing (empty reconstruction)
type Rest int // placeholder: protocol.Rest def missing (empty reconstruction)
type SelectChar int // placeholder: protocol.SelectChar def missing (empty reconstruction)
type Seq int // placeholder: protocol.Seq def missing (empty reconstruction)
type Sex int // placeholder: protocol.Sex def missing (empty reconstruction)
type ShowCityNo int // placeholder: protocol.ShowCityNo def missing (empty reconstruction)
type SkillID int // placeholder: protocol.SkillID def missing (empty reconstruction)
type Skills int // placeholder: protocol.Skills def missing (empty reconstruction)
type Slot int // placeholder: protocol.Slot def missing (empty reconstruction)
type SsCost int // placeholder: protocol.SsCost def missing (empty reconstruction)
type SsTime int // placeholder: protocol.SsTime def missing (empty reconstruction)
type Star int // placeholder: protocol.Star def missing (empty reconstruction)
type Status int // placeholder: protocol.Status def missing (empty reconstruction)
type SubID int // placeholder: protocol.SubID def missing (empty reconstruction)
type TTL int // placeholder: protocol.TTL def missing (empty reconstruction)
type Tail int // placeholder: protocol.Tail def missing (empty reconstruction)
type TailRaw int // placeholder: protocol.TailRaw def missing (empty reconstruction)
type TargetEID int // placeholder: protocol.TargetEID def missing (empty reconstruction)
type Text int // placeholder: protocol.Text def missing (empty reconstruction)
type Truncated int // placeholder: protocol.Truncated def missing (empty reconstruction)
type Value int // placeholder: protocol.Value def missing (empty reconstruction)
type War int // placeholder: protocol.War def missing (empty reconstruction)
type YawB int // placeholder: protocol.YawB def missing (empty reconstruction)
