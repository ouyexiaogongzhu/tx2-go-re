// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package store
import (
	"database/sql"
	"sync"
)
import (
	"tx2/internal/randprop"
)
type ActCodeRow struct {
    Code       string
    Batch      string
    CreatedAt  int64
    UsedAt     int64
    UsedBy     string
}

type BlobTypeRec struct {
    Base       string `json:"base"`
    Wire       string `json:"wire"`
    Bytes      int `json:"bytes"`
    SQL        string `json:"sql"`
    Strength   string `json:"strength"`
}

type Character struct {
    ID         int64
    Account    string
    Slot       int
    Name       string
    NameHex    string
    Level      int
    Appearance string
    Physique   string
    Birthplace int
    BirthBP    int
    AvatarDbid int64
    HasAvatar  bool
    CreatedAt  string
    PosX       float64
    PosY       float64
    PosZ       float64
    YawB       int8
    SpaceID    uint32
    SavedAt    string
    HasSaved   bool
    Quests     []int
    QuestFlags []uint32
    Cash       int
    Exp        int
    Inventory  []InvSlot
    Equipment  []EquipSlot
    QuestProgress map[int]map[int]int
    Skills     []int
    SkillData  SkillData
    SkillDataLoadErr string
    Souls      SoulsData
    SoulsLoadErr string
    Friends    FriendsData
    FriendsLoadErr string
    Shortcut   []uint8
    VehicleID  int
    PP         int
    School     int
    Dead       bool
    HP         int
    SP         int
    AttribPoint int
    AttribAdd  [6]int
    AttribSpent int
    StoneRebind *StoneRebind
    StoneBackAt int64
}

type ClientProp struct {
    I          uint8 `json:"i"`
    Name       string `json:"name"`
    Flags      string `json:"flags"`
    Owner      string `json:"owner"`
    Type       TypeExpr `json:"type"`
}

type ColumnDef struct {
    Name       string
    PropName   string
    SQLType    string
}

type ConsignRec struct {
    ID         int64
    DbID       string
    OwnerTag   string
    OwnerName  string
    OwnerDBID  int64
    ItemInfo   []uint8
    Price      int
    Vendee     string
    Interval   int
    StartT     int64
    EndT       int64
    State      int
    BuyerName  string
    BuyerDBID  int64
}

type DakBidRec struct {
    Num        int
    Slot       int
    Outset     int64
    BidderTag  string
    BidderName string
    BidderDBID int64
    Offer      int
    FeePaid    int
    Price      int
    Income     int
    IncomePaid bool
}

type DakEscrowRec struct {
    RoleName   string
    RoleDBID   int64
    Num        int
    Slot       int
    Outset     int64
    Amount     int
}

type Db struct {
    file       string
    schemaSQL  string
    log        Logger
    db         *sql.DB
    remote     string
    tables     map[string]*TableMeta
    tableNames map[string]bool
    charCols   []string
    schoolBackfilled int
    schoolMismatch int
    shortcutMirrored int
    mu         sync.Mutex
}

type EntityProps struct {
    Impl       []string `json:"impl"`
    NAll       int `json:"nAll"`
    Indexes    []ClientProp `json:"indexes"`
}

type EquipSlot struct {
    Part       int `json:"part"`
    ID         int `json:"id"`
    Count      int `json:"cnt"`
    Dur        int `json:"dur,omitempty"`
    Star       int `json:"star,omitempty"`
    Props      []randprop.Prop `json:"props,omitempty"`
    MaxDur     int `json:"mdur,omitempty"`
    Broken     bool `json:"broken,omitempty"`
    WearMilli  int `json:"wearMilli,omitempty"`
}

type FriendRow struct {
    Name       string `json:"name"`
    DBID       int64 `json:"dbid,omitempty"`
    School     int `json:"school"`
    Sex        int `json:"sex"`
    Head       int `json:"head,omitempty"`
    HeadStar   int `json:"headstar,omitempty"`
    Face       int `json:"face"`
    Level      int `json:"level"`
    Hair       int `json:"hair"`
    HairColor  int `json:"haircolor"`
    Pally      int `json:"pally"`
}

type FriendsData struct {
    List       []FriendRow `json:"list"`
}

type InvSlot struct {
    Page       int `json:"page"`
    Pos        int `json:"pos"`
    ID         int `json:"id"`
    Count      int `json:"cnt"`
    Star       int `json:"star,omitempty"`
    Props      []randprop.Prop `json:"props,omitempty"`
    Dur        int `json:"dur,omitempty"`
    MaxDur     int `json:"mdur,omitempty"`
    Broken     bool `json:"broken,omitempty"`
}

type Logger interface {Error(string, error)
Info(string)

}

type Member struct {
    Name       string `json:"name"`
    Type       TypeExpr `json:"type"`
    Bytes      int `json:"bytes"`
}

type Resolved struct {
    Kind       string `json:"kind"`
    Base       string `json:"base,omitempty"`
    Name       string `json:"name,omitempty"`
    Wire       string `json:"wire,omitempty"`
    Bytes      int `json:"bytes"`
    SQL        string `json:"sql,omitempty"`
    Hex        string `json:"hex,omitempty"`
    Of         TypeExpr `json:"of,omitempty"`
    Why        string `json:"why,omitempty"`
    Strength   string `json:"strength,omitempty"`
    BytesSource string `json:"bytesSource,omitempty"`
    Unresolved bool `json:"unresolved"`
    SqlCertain bool `json:"sqlCertain"`
    FixedSize  bool `json:"fixedSize"`
    Size       int `json:"size"`
    ImplementedBy string `json:"implementedBy,omitempty"`
    Members    []Member `json:"members,omitempty"`
    Inner      *Resolved `json:"-"`
}

type SkillData struct {
    Memory     [6][2][2]int `json:"memory"`
    States     map[int]SkillState `json:"states"`
}

type SkillState struct {
    Level      int `json:"level"`
    Power      []int `json:"power"`
    Exp        []int `json:"exp"`
}

type Soul struct {
    Slot       int `json:"slot"`
    Prototype  int `json:"prototype"`
    Power      int `json:"power"`
    MaxSsLv    int `json:"maxsslv,omitempty"`
    Skills     string `json:"skills,omitempty"`
    PSkills    string `json:"pskills,omitempty"`
    SsCost     int `json:"sscost"`
    TTL        int `json:"ttl"`
}

type SoulsData struct {
    List       []Soul `json:"list"`
}

type StoneRebind struct {
    Num        int `json:"num"`
    Name       string `json:"name"`
    Space      uint32 `json:"space"`
    Pos        [3]float64 `json:"pos"`
}

type Store struct {
    log        Logger
    db         *Db
    dbFile     string
    schemaSQL  string
    // W14 dep-syms: store--primitive 稿依賴欄（ORIG g_197e620/g_197e628 map，未還原）；
    // nil-safe：讀 nil map 回零值，唔影響現有路徑。
    primitiveLimits map[string]int
    primitives      map[string]string
}

type TableMeta struct {
    Entity     string
    Table      string
    Columns    []ColumnDef
    NPersistent int
}

type TypeExpr struct {
    Kind       uint8 `json:"k,omitempty"`
    Name       string `json:"n,omitempty"`
    Hex        string `json:"h,omitempty"`
    Len        int `json:"l,omitempty"`
}

type legacyAccount struct {
    Account    string `json:"account"`
    Key        string `json:"key"`
}

type legacyCharacter struct {
    Account    string `json:"account"`
    Slot       int `json:"slot"`
    Name       string `json:"name"`
    NameHex    string `json:"nameHex"`
    Level      int `json:"level"`
    Appearance string `json:"appearance"`
    Physique   string `json:"physique"`
    Birthplace int `json:"birthplace"`
}

type nopLogger struct {
}

type row struct {
    id         int64
    phys       string
    school     sql.NullInt64
}

type rowExp struct {
    id         int64
    level      int
    exp        int
}

// --- placeholders (defs lost in reconstruction) ---
type Account int // placeholder: store.Account def missing (empty reconstruction)
type Amount int // placeholder: store.Amount def missing (empty reconstruction)
type Appearance int // placeholder: store.Appearance def missing (empty reconstruction)
type AttribAdd int // placeholder: store.AttribAdd def missing (empty reconstruction)
type AttribPoint int // placeholder: store.AttribPoint def missing (empty reconstruction)
type AttribSpent int // placeholder: store.AttribSpent def missing (empty reconstruction)
type AvatarDbid int // placeholder: store.AvatarDbid def missing (empty reconstruction)
type Base int // placeholder: store.Base def missing (empty reconstruction)
type Batch int // placeholder: store.Batch def missing (empty reconstruction)
type BidderDBID int // placeholder: store.BidderDBID def missing (empty reconstruction)
type BidderName int // placeholder: store.BidderName def missing (empty reconstruction)
type BidderTag int // placeholder: store.BidderTag def missing (empty reconstruction)
type BirthBP int // placeholder: store.BirthBP def missing (empty reconstruction)
type Birthplace int // placeholder: store.Birthplace def missing (empty reconstruction)
type Broken int // placeholder: store.Broken def missing (empty reconstruction)
type BuyerDBID int // placeholder: store.BuyerDBID def missing (empty reconstruction)
type BuyerName int // placeholder: store.BuyerName def missing (empty reconstruction)
type Bytes int // placeholder: store.Bytes def missing (empty reconstruction)
type BytesSource int // placeholder: store.BytesSource def missing (empty reconstruction)
type Cash int // placeholder: store.Cash def missing (empty reconstruction)
type Code int // placeholder: store.Code def missing (empty reconstruction)
type Columns int // placeholder: store.Columns def missing (empty reconstruction)
type Count int // placeholder: store.Count def missing (empty reconstruction)
type CreatedAt int // placeholder: store.CreatedAt def missing (empty reconstruction)
type DB int // placeholder: store.DB def missing (empty reconstruction)
type DBID int // placeholder: store.DBID def missing (empty reconstruction)
type DbID int // placeholder: store.DbID def missing (empty reconstruction)
type Dead int // placeholder: store.Dead def missing (empty reconstruction)
type Dur int // placeholder: store.Dur def missing (empty reconstruction)
type EndT int // placeholder: store.EndT def missing (empty reconstruction)
type Entity int // placeholder: store.Entity def missing (empty reconstruction)
type Equipment int // placeholder: store.Equipment def missing (empty reconstruction)
type Exp int // placeholder: store.Exp def missing (empty reconstruction)
type Face int // placeholder: store.Face def missing (empty reconstruction)
type FeePaid int // placeholder: store.FeePaid def missing (empty reconstruction)
type FixedSize int // placeholder: store.FixedSize def missing (empty reconstruction)
type Flags int // placeholder: store.Flags def missing (empty reconstruction)
type Friends int // placeholder: store.Friends def missing (empty reconstruction)
type FriendsLoadErr int // placeholder: store.FriendsLoadErr def missing (empty reconstruction)
type HP int // placeholder: store.HP def missing (empty reconstruction)
type Hair int // placeholder: store.Hair def missing (empty reconstruction)
type HairColor int // placeholder: store.HairColor def missing (empty reconstruction)
type HasAvatar int // placeholder: store.HasAvatar def missing (empty reconstruction)
type HasSaved int // placeholder: store.HasSaved def missing (empty reconstruction)
type Head int // placeholder: store.Head def missing (empty reconstruction)
type HeadStar int // placeholder: store.HeadStar def missing (empty reconstruction)
type Hex int // placeholder: store.Hex def missing (empty reconstruction)
type I int // placeholder: store.I def missing (empty reconstruction)
type ID int // placeholder: store.ID def missing (empty reconstruction)
type Impl int // placeholder: store.Impl def missing (empty reconstruction)
type ImplementedBy int // placeholder: store.ImplementedBy def missing (empty reconstruction)
type Income int // placeholder: store.Income def missing (empty reconstruction)
type IncomePaid int // placeholder: store.IncomePaid def missing (empty reconstruction)
type Indexes int // placeholder: store.Indexes def missing (empty reconstruction)
type Info int // placeholder: store.Info def missing (empty reconstruction)
type Inner int // placeholder: store.Inner def missing (empty reconstruction)
type Interval int // placeholder: store.Interval def missing (empty reconstruction)
type Inventory int // placeholder: store.Inventory def missing (empty reconstruction)
type ItemInfo int // placeholder: store.ItemInfo def missing (empty reconstruction)
type Key int // placeholder: store.Key def missing (empty reconstruction)
type Kind int // placeholder: store.Kind def missing (empty reconstruction)
type Len int // placeholder: store.Len def missing (empty reconstruction)
type Level int // placeholder: store.Level def missing (empty reconstruction)
type List int // placeholder: store.List def missing (empty reconstruction)
type MaxDur int // placeholder: store.MaxDur def missing (empty reconstruction)
type MaxSsLv int // placeholder: store.MaxSsLv def missing (empty reconstruction)
type Members int // placeholder: store.Members def missing (empty reconstruction)
type Memory int // placeholder: store.Memory def missing (empty reconstruction)
type NAll int // placeholder: store.NAll def missing (empty reconstruction)
type NPersistent int // placeholder: store.NPersistent def missing (empty reconstruction)
type Name int // placeholder: store.Name def missing (empty reconstruction)
type NameHex int // placeholder: store.NameHex def missing (empty reconstruction)
type NullInt64 int // placeholder: store.NullInt64 def missing (empty reconstruction)
type Num int // placeholder: store.Num def missing (empty reconstruction)
type Of int // placeholder: store.Of def missing (empty reconstruction)
type Offer int // placeholder: store.Offer def missing (empty reconstruction)
type Outset int // placeholder: store.Outset def missing (empty reconstruction)
type Owner int // placeholder: store.Owner def missing (empty reconstruction)
type OwnerDBID int // placeholder: store.OwnerDBID def missing (empty reconstruction)
type OwnerName int // placeholder: store.OwnerName def missing (empty reconstruction)
type OwnerTag int // placeholder: store.OwnerTag def missing (empty reconstruction)
type PP int // placeholder: store.PP def missing (empty reconstruction)
type PSkills int // placeholder: store.PSkills def missing (empty reconstruction)
type Page int // placeholder: store.Page def missing (empty reconstruction)
type Pally int // placeholder: store.Pally def missing (empty reconstruction)
type Part int // placeholder: store.Part def missing (empty reconstruction)
type Physique int // placeholder: store.Physique def missing (empty reconstruction)
type Pos int // placeholder: store.Pos def missing (empty reconstruction)
type PosX int // placeholder: store.PosX def missing (empty reconstruction)
type PosY int // placeholder: store.PosY def missing (empty reconstruction)
type PosZ int // placeholder: store.PosZ def missing (empty reconstruction)
type Power int // placeholder: store.Power def missing (empty reconstruction)
type Price int // placeholder: store.Price def missing (empty reconstruction)
type Prop int // placeholder: store.Prop def missing (empty reconstruction)
type PropName int // placeholder: store.PropName def missing (empty reconstruction)
type Props int // placeholder: store.Props def missing (empty reconstruction)
type Prototype int // placeholder: store.Prototype def missing (empty reconstruction)
type QuestFlags int // placeholder: store.QuestFlags def missing (empty reconstruction)
type QuestProgress int // placeholder: store.QuestProgress def missing (empty reconstruction)
type Quests int // placeholder: store.Quests def missing (empty reconstruction)
type RoleDBID int // placeholder: store.RoleDBID def missing (empty reconstruction)
type RoleName int // placeholder: store.RoleName def missing (empty reconstruction)
type SP int // placeholder: store.SP def missing (empty reconstruction)
type SQL int // placeholder: store.SQL def missing (empty reconstruction)
type SQLType int // placeholder: store.SQLType def missing (empty reconstruction)
type SavedAt int // placeholder: store.SavedAt def missing (empty reconstruction)
type School int // placeholder: store.School def missing (empty reconstruction)
type Sex int // placeholder: store.Sex def missing (empty reconstruction)
type Shortcut int // placeholder: store.Shortcut def missing (empty reconstruction)
type Size int // placeholder: store.Size def missing (empty reconstruction)
type SkillDataLoadErr int // placeholder: store.SkillDataLoadErr def missing (empty reconstruction)
type Skills int // placeholder: store.Skills def missing (empty reconstruction)
type Slot int // placeholder: store.Slot def missing (empty reconstruction)
type Souls int // placeholder: store.Souls def missing (empty reconstruction)
type SoulsLoadErr int // placeholder: store.SoulsLoadErr def missing (empty reconstruction)
type Space int // placeholder: store.Space def missing (empty reconstruction)
type SpaceID int // placeholder: store.SpaceID def missing (empty reconstruction)
type SqlCertain int // placeholder: store.SqlCertain def missing (empty reconstruction)
type SsCost int // placeholder: store.SsCost def missing (empty reconstruction)
type Star int // placeholder: store.Star def missing (empty reconstruction)
type StartT int // placeholder: store.StartT def missing (empty reconstruction)
type State int // placeholder: store.State def missing (empty reconstruction)
type States int // placeholder: store.States def missing (empty reconstruction)
type StoneBackAt int // placeholder: store.StoneBackAt def missing (empty reconstruction)
type Strength int // placeholder: store.Strength def missing (empty reconstruction)
type TTL int // placeholder: store.TTL def missing (empty reconstruction)
type Table int // placeholder: store.Table def missing (empty reconstruction)
type Type int // placeholder: store.Type def missing (empty reconstruction)
type Unresolved int // placeholder: store.Unresolved def missing (empty reconstruction)
type UsedAt int // placeholder: store.UsedAt def missing (empty reconstruction)
type UsedBy int // placeholder: store.UsedBy def missing (empty reconstruction)
type VehicleID int // placeholder: store.VehicleID def missing (empty reconstruction)
type Vendee int // placeholder: store.Vendee def missing (empty reconstruction)
type WearMilli int // placeholder: store.WearMilli def missing (empty reconstruction)
type Why int // placeholder: store.Why def missing (empty reconstruction)
type Wire int // placeholder: store.Wire def missing (empty reconstruction)
type YawB int // placeholder: store.YawB def missing (empty reconstruction)
