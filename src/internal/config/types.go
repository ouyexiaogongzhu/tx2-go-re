// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package config
import (
	"encoding/xml"
)
type AOICfgT struct {
    Enabled    bool
    PosMS      int
    SyncHz     int
    MinMove    float64
    AliasBase  int
    PosLogEvery int
    POSMode    string
    NoAlias    bool
    CellSplit  int
    CellSplitX float64
    TurnMS     int
    MoveEdgeMS int
    BurstMS    int
    BurstPosMS int
    SyncTick   bool
    SyncTickMS int
    AVUPAnchor string
    AVUPAdvance bool
    RelPosRef  bool
    RefNumOff  int
    EnterAoIBodyLen int
    WireIDOnEnter bool
    RotateReusedWireID bool
    WireIDBase int
    EnterProbe bool
    EnterProbeGapMS int
    EnterProbeDelayMS int
    O2Yaw      bool
    Radius     float64
    EnterAtReport bool
    MaxPlayers int
    VehicleEnter bool
    VisTickMS  int
    VisExitMargin float64
    DistOnly   bool
    GridOn     bool
    GridKeepMS int
    GridKeepIdleMS int
    GridTickMS int
    GridCreateMS int
    ReentryEID bool
    RotateMinMS int
    LeaveScan  bool
    LeaveScanStepMS int
    PosRestore bool
    PosRestoreResend int
    PosRestoreHoldMS int
    DIR        bool
    YawSrc     string
    YawFlip    bool
    TurnMinDeg float64
    CHAN       bool
    CHANFlags  int
    AckPiggy   bool
    ENTERResendMS int
    ENTERResendFor int
    ENTERScan  bool
    FPOSScan   bool
    FPOSScanMS int
    FPOSScanRepeat int
    FPOSSend   bool
    SpaceBoot  bool
    BootSpaceID uint32
    PUSHUpdate bool
    UpdateSkipModel bool
    ENTERArmIDs []int
    EnterSeq   []int
    IdleTickMS int
    ENTERGraceMS int
    LEAVEResend int
    LEAVEResendMS int
    LeaveReset bool
    LEAVEScan  bool
    LEAVEScanWindowMS int
    LEAVEScanGapMS int
    ENTERIDs   []int
    ENTERScanMS int
    ENTERScanSendMS int
    DPIDs      []int
    DPWindowMS int
    KeepCreate bool
    CreateFix033MS int
    EnterLateID int
    EnterLateMS int
    AVUP       bool
    AVUPRangeM float64
    SightPos   bool
    SightCarrierMS int
    ChatRelay  bool
    ChatCarrier string
    ChatEcho   bool
    ChatDisplay bool
    ChatTarget string
    ChatWorldRelay bool
    ChatProbeAll bool
    ChatChannelSet bool
    ChatChannelSetDelayMs int
    ChatProbe  bool
    ChatScan   bool
    ChatScanIDs []uint8
    ChatScanGapMS int
    Move15     bool
    SCAN       bool
    SCANHome   []float64
    SCANMoveMS int
    SCANGapMS  int
    SCANDist   float64
    SCANStepMS int
    SCANPaths  []SCANPath
}

type AccountFile struct {
    XMLName    xml.Name `xml:"account"`
    ActCode    *int `xml:"actcode,attr"`
    Daily      *int `xml:"daily,attr"`
    Hour       *int `xml:"hour,attr"`
    Length     *int `xml:"length,attr"`
    QueryPwd   *string `xml:"querypwd,attr"`
    QueryPort  *int `xml:"queryport,attr"`
    Write      *int `xml:"write,attr"`
}

type AoiRadiusFile struct {
    XMLName    xml.Name `xml:"aoi"`
    Player     *float64 `xml:"player,attr"`
    Monster    *float64 `xml:"monster,attr"`
    NPC        *float64 `xml:"npc,attr"`
    MaxPlayers *int `xml:"maxPlayers,attr"`
}

type DakWindow struct {
    Start      int
    End        int
}

type DerivedStats struct {
    PhyMagic   [6]int
    HitAvoidCri [3]int
    AttDef     [8]int
    Heavy      [8]int
    Resolve    [8]int
}

type MonCfgT struct {
    StarHPPct  []int
    LayerHPPct []int
    KindAtkPct []int
    KindDefPct []int
    StarAtkPct []int
    StarDefPct []int
    ExpGain    bool
    ExpN       int
    ExpNGrowth float64
    ExpDeltaPct []int
    ExpDeltaZeroLv int
    ExpFloor   bool
    ExpMul     float64
    AtkHardLo  int
    DropEquip  bool
    DropBandWidth int
    DropSoul   bool
    DropQuestItem bool
    DropMisc   bool
    DropTrickEquip bool
    DropQuestRewardEquip bool
    DropBoundEquip bool
    DropMul    float64
    AtkMul     float64
    HpMul      float64
    DodgeMul   float64
    Spawn      bool
    Radius     float64
    TickMS     int
    MaxTotal   int
    PersistFile string
    PatrolSpeedMPS float64
    PatrolTickMS int
    PatrolSyncM float64
    PatrolMaxR float64
    AutoYLift  float64
    GroundFixSec int
    GroundFixEps float64
    StaticAvoidSec int
    StaticAvoidRadius int
    WireYFromTerrain bool
    CreateEntityYaw bool
    RangedAtkM float64
    PatrolFace bool
    RestMinSec float64
    RestMaxSec float64
    AITickMS   int
    ChaseSpeedMPS float64
    AtkSec     float64
    SkillOn    bool
    SkillPct   int
    SkillGapSec int
    SkillCastMS int
    AtkBase    int
    AtkPerLv   int
    DefPct     float64
    MinDmgFrac float64
    LeashMul   float64
    LeashM     float64
    AggroR     float64
    AggroMarks []int
    AggroAll   bool
    AggroPet   bool
    CallR      float64
    CallMax    int
    CallPct    float64
    FleePct    int
    FleeMarks  []int
    FleeSec    float64
    FleeSpeedMul float64
    AggroMode  string
    CallOnce   bool
    CallSigOnly bool
    CallAggroOnly bool
    RespawnSec int
    CorpseMinSec float64
    CorpseMaxSec float64
    RespawnMinSec float64
    RespawnMaxSec float64
}

type PortsFile struct {
    XMLName    xml.Name `xml:"server"`
    Public     PortsPublic `xml:"public"`
    Ports      PortsPortSet `xml:"ports"`
    Registry   PortsHostPort `xml:"registry"`
    DB         PortsHostPort `xml:"db"`
    Maps       []PortsMap `xml:"maps>map"`
}

type PortsHostPort struct {
    Host       string `xml:"host,attr"`
    Port       int `xml:"port,attr"`
}

type PortsMap struct {
    Space      uint32 `xml:"space,attr"`
    Name       string `xml:"name,attr"`
    Port       int `xml:"port,attr"`
}

type PortsPortSet struct {
    Login      int `xml:"login,attr"`
    BaseApp    int `xml:"baseapp,attr"`
    Update     *int `xml:"update,attr"`
    GM         int `xml:"gm,attr"`
}

type PortsPublic struct {
    IP         string `xml:"ip,attr"`
}

type SCANPath struct {
    Kind       string
    Dir        [3]float64
    R          float64
    Turns      float64
    CW         bool
    Label      string
}

type TeamCfgT struct {
    On         bool
    Max        int
    Dist       float64
    ExpOn      bool
    ExpStep    float64
    ExpFloor   int
    ExpRatio   float64
    ExpBase    string
    Motion     bool
    HardHi     int
    PanelMS    int
}

type hpSchoolParams struct {
    BaseHP60   float64
    CBlood     float64
}

// --- placeholders (defs lost in reconstruction) ---
type AITickMS int // placeholder: config.AITickMS def missing (empty reconstruction)
type AVUP int // placeholder: config.AVUP def missing (empty reconstruction)
type AVUPAdvance int // placeholder: config.AVUPAdvance def missing (empty reconstruction)
type AVUPAnchor int // placeholder: config.AVUPAnchor def missing (empty reconstruction)
type AVUPRangeM int // placeholder: config.AVUPRangeM def missing (empty reconstruction)
type AckPiggy int // placeholder: config.AckPiggy def missing (empty reconstruction)
type ActCode int // placeholder: config.ActCode def missing (empty reconstruction)
type AggroAll int // placeholder: config.AggroAll def missing (empty reconstruction)
type AggroMarks int // placeholder: config.AggroMarks def missing (empty reconstruction)
type AggroMode int // placeholder: config.AggroMode def missing (empty reconstruction)
type AggroPet int // placeholder: config.AggroPet def missing (empty reconstruction)
type AggroR int // placeholder: config.AggroR def missing (empty reconstruction)
type AliasBase int // placeholder: config.AliasBase def missing (empty reconstruction)
type AtkBase int // placeholder: config.AtkBase def missing (empty reconstruction)
type AtkHardLo int // placeholder: config.AtkHardLo def missing (empty reconstruction)
type AtkMul int // placeholder: config.AtkMul def missing (empty reconstruction)
type AtkPerLv int // placeholder: config.AtkPerLv def missing (empty reconstruction)
type AtkSec int // placeholder: config.AtkSec def missing (empty reconstruction)
type AttDef int // placeholder: config.AttDef def missing (empty reconstruction)
type AutoYLift int // placeholder: config.AutoYLift def missing (empty reconstruction)
type BaseApp int // placeholder: config.BaseApp def missing (empty reconstruction)
type BaseHP60 int // placeholder: config.BaseHP60 def missing (empty reconstruction)
type BootSpaceID int // placeholder: config.BootSpaceID def missing (empty reconstruction)
type BurstMS int // placeholder: config.BurstMS def missing (empty reconstruction)
type BurstPosMS int // placeholder: config.BurstPosMS def missing (empty reconstruction)
type CBlood int // placeholder: config.CBlood def missing (empty reconstruction)
type CHAN int // placeholder: config.CHAN def missing (empty reconstruction)
type CHANFlags int // placeholder: config.CHANFlags def missing (empty reconstruction)
type CW int // placeholder: config.CW def missing (empty reconstruction)
type CallAggroOnly int // placeholder: config.CallAggroOnly def missing (empty reconstruction)
type CallMax int // placeholder: config.CallMax def missing (empty reconstruction)
type CallOnce int // placeholder: config.CallOnce def missing (empty reconstruction)
type CallPct int // placeholder: config.CallPct def missing (empty reconstruction)
type CallR int // placeholder: config.CallR def missing (empty reconstruction)
type CallSigOnly int // placeholder: config.CallSigOnly def missing (empty reconstruction)
type CellSplit int // placeholder: config.CellSplit def missing (empty reconstruction)
type CellSplitX int // placeholder: config.CellSplitX def missing (empty reconstruction)
type ChaseSpeedMPS int // placeholder: config.ChaseSpeedMPS def missing (empty reconstruction)
type ChatCarrier int // placeholder: config.ChatCarrier def missing (empty reconstruction)
type ChatChannelSet int // placeholder: config.ChatChannelSet def missing (empty reconstruction)
type ChatChannelSetDelayMs int // placeholder: config.ChatChannelSetDelayMs def missing (empty reconstruction)
type ChatDisplay int // placeholder: config.ChatDisplay def missing (empty reconstruction)
type ChatEcho int // placeholder: config.ChatEcho def missing (empty reconstruction)
type ChatProbe int // placeholder: config.ChatProbe def missing (empty reconstruction)
type ChatProbeAll int // placeholder: config.ChatProbeAll def missing (empty reconstruction)
type ChatRelay int // placeholder: config.ChatRelay def missing (empty reconstruction)
type ChatScan int // placeholder: config.ChatScan def missing (empty reconstruction)
type ChatScanGapMS int // placeholder: config.ChatScanGapMS def missing (empty reconstruction)
type ChatScanIDs int // placeholder: config.ChatScanIDs def missing (empty reconstruction)
type ChatTarget int // placeholder: config.ChatTarget def missing (empty reconstruction)
type ChatWorldRelay int // placeholder: config.ChatWorldRelay def missing (empty reconstruction)
type CorpseMaxSec int // placeholder: config.CorpseMaxSec def missing (empty reconstruction)
type CorpseMinSec int // placeholder: config.CorpseMinSec def missing (empty reconstruction)
type CreateEntityYaw int // placeholder: config.CreateEntityYaw def missing (empty reconstruction)
type CreateFix033MS int // placeholder: config.CreateFix033MS def missing (empty reconstruction)
type DB int // placeholder: config.DB def missing (empty reconstruction)
type DIR int // placeholder: config.DIR def missing (empty reconstruction)
type DPIDs int // placeholder: config.DPIDs def missing (empty reconstruction)
type DPWindowMS int // placeholder: config.DPWindowMS def missing (empty reconstruction)
type Daily int // placeholder: config.Daily def missing (empty reconstruction)
type DefPct int // placeholder: config.DefPct def missing (empty reconstruction)
type Dir int // placeholder: config.Dir def missing (empty reconstruction)
type Dist int // placeholder: config.Dist def missing (empty reconstruction)
type DistOnly int // placeholder: config.DistOnly def missing (empty reconstruction)
type DodgeMul int // placeholder: config.DodgeMul def missing (empty reconstruction)
type DropBandWidth int // placeholder: config.DropBandWidth def missing (empty reconstruction)
type DropBoundEquip int // placeholder: config.DropBoundEquip def missing (empty reconstruction)
type DropEquip int // placeholder: config.DropEquip def missing (empty reconstruction)
type DropMisc int // placeholder: config.DropMisc def missing (empty reconstruction)
type DropMul int // placeholder: config.DropMul def missing (empty reconstruction)
type DropQuestItem int // placeholder: config.DropQuestItem def missing (empty reconstruction)
type DropQuestRewardEquip int // placeholder: config.DropQuestRewardEquip def missing (empty reconstruction)
type DropSoul int // placeholder: config.DropSoul def missing (empty reconstruction)
type DropTrickEquip int // placeholder: config.DropTrickEquip def missing (empty reconstruction)
type ENTERArmIDs int // placeholder: config.ENTERArmIDs def missing (empty reconstruction)
type ENTERGraceMS int // placeholder: config.ENTERGraceMS def missing (empty reconstruction)
type ENTERIDs int // placeholder: config.ENTERIDs def missing (empty reconstruction)
type ENTERResendFor int // placeholder: config.ENTERResendFor def missing (empty reconstruction)
type ENTERResendMS int // placeholder: config.ENTERResendMS def missing (empty reconstruction)
type ENTERScan int // placeholder: config.ENTERScan def missing (empty reconstruction)
type ENTERScanMS int // placeholder: config.ENTERScanMS def missing (empty reconstruction)
type ENTERScanSendMS int // placeholder: config.ENTERScanSendMS def missing (empty reconstruction)
type Enabled int // placeholder: config.Enabled def missing (empty reconstruction)
type End int // placeholder: config.End def missing (empty reconstruction)
type EnterAoIBodyLen int // placeholder: config.EnterAoIBodyLen def missing (empty reconstruction)
type EnterAtReport int // placeholder: config.EnterAtReport def missing (empty reconstruction)
type EnterLateID int // placeholder: config.EnterLateID def missing (empty reconstruction)
type EnterLateMS int // placeholder: config.EnterLateMS def missing (empty reconstruction)
type EnterProbe int // placeholder: config.EnterProbe def missing (empty reconstruction)
type EnterProbeDelayMS int // placeholder: config.EnterProbeDelayMS def missing (empty reconstruction)
type EnterProbeGapMS int // placeholder: config.EnterProbeGapMS def missing (empty reconstruction)
type EnterSeq int // placeholder: config.EnterSeq def missing (empty reconstruction)
type ExpBase int // placeholder: config.ExpBase def missing (empty reconstruction)
type ExpDeltaPct int // placeholder: config.ExpDeltaPct def missing (empty reconstruction)
type ExpDeltaZeroLv int // placeholder: config.ExpDeltaZeroLv def missing (empty reconstruction)
type ExpFloor int // placeholder: config.ExpFloor def missing (empty reconstruction)
type ExpGain int // placeholder: config.ExpGain def missing (empty reconstruction)
type ExpMul int // placeholder: config.ExpMul def missing (empty reconstruction)
type ExpN int // placeholder: config.ExpN def missing (empty reconstruction)
type ExpNGrowth int // placeholder: config.ExpNGrowth def missing (empty reconstruction)
type ExpOn int // placeholder: config.ExpOn def missing (empty reconstruction)
type ExpRatio int // placeholder: config.ExpRatio def missing (empty reconstruction)
type ExpStep int // placeholder: config.ExpStep def missing (empty reconstruction)
type FPOSScan int // placeholder: config.FPOSScan def missing (empty reconstruction)
type FPOSScanMS int // placeholder: config.FPOSScanMS def missing (empty reconstruction)
type FPOSScanRepeat int // placeholder: config.FPOSScanRepeat def missing (empty reconstruction)
type FPOSSend int // placeholder: config.FPOSSend def missing (empty reconstruction)
type FleeMarks int // placeholder: config.FleeMarks def missing (empty reconstruction)
type FleePct int // placeholder: config.FleePct def missing (empty reconstruction)
type FleeSec int // placeholder: config.FleeSec def missing (empty reconstruction)
type FleeSpeedMul int // placeholder: config.FleeSpeedMul def missing (empty reconstruction)
type GM int // placeholder: config.GM def missing (empty reconstruction)
type GridCreateMS int // placeholder: config.GridCreateMS def missing (empty reconstruction)
type GridKeepIdleMS int // placeholder: config.GridKeepIdleMS def missing (empty reconstruction)
type GridKeepMS int // placeholder: config.GridKeepMS def missing (empty reconstruction)
type GridOn int // placeholder: config.GridOn def missing (empty reconstruction)
type GridTickMS int // placeholder: config.GridTickMS def missing (empty reconstruction)
type GroundFixEps int // placeholder: config.GroundFixEps def missing (empty reconstruction)
type GroundFixSec int // placeholder: config.GroundFixSec def missing (empty reconstruction)
type HardHi int // placeholder: config.HardHi def missing (empty reconstruction)
type Heavy int // placeholder: config.Heavy def missing (empty reconstruction)
type HitAvoidCri int // placeholder: config.HitAvoidCri def missing (empty reconstruction)
type Host int // placeholder: config.Host def missing (empty reconstruction)
type Hour int // placeholder: config.Hour def missing (empty reconstruction)
type HpMul int // placeholder: config.HpMul def missing (empty reconstruction)
type IdleTickMS int // placeholder: config.IdleTickMS def missing (empty reconstruction)
type KeepCreate int // placeholder: config.KeepCreate def missing (empty reconstruction)
type Kind int // placeholder: config.Kind def missing (empty reconstruction)
type KindAtkPct int // placeholder: config.KindAtkPct def missing (empty reconstruction)
type KindDefPct int // placeholder: config.KindDefPct def missing (empty reconstruction)
type LEAVEResend int // placeholder: config.LEAVEResend def missing (empty reconstruction)
type LEAVEResendMS int // placeholder: config.LEAVEResendMS def missing (empty reconstruction)
type LEAVEScan int // placeholder: config.LEAVEScan def missing (empty reconstruction)
type LEAVEScanGapMS int // placeholder: config.LEAVEScanGapMS def missing (empty reconstruction)
type LEAVEScanWindowMS int // placeholder: config.LEAVEScanWindowMS def missing (empty reconstruction)
type Label int // placeholder: config.Label def missing (empty reconstruction)
type LayerHPPct int // placeholder: config.LayerHPPct def missing (empty reconstruction)
type LeashM int // placeholder: config.LeashM def missing (empty reconstruction)
type LeashMul int // placeholder: config.LeashMul def missing (empty reconstruction)
type LeaveReset int // placeholder: config.LeaveReset def missing (empty reconstruction)
type LeaveScan int // placeholder: config.LeaveScan def missing (empty reconstruction)
type LeaveScanStepMS int // placeholder: config.LeaveScanStepMS def missing (empty reconstruction)
type Length int // placeholder: config.Length def missing (empty reconstruction)
type Login int // placeholder: config.Login def missing (empty reconstruction)
type Maps int // placeholder: config.Maps def missing (empty reconstruction)
type Max int // placeholder: config.Max def missing (empty reconstruction)
type MaxPlayers int // placeholder: config.MaxPlayers def missing (empty reconstruction)
type MaxTotal int // placeholder: config.MaxTotal def missing (empty reconstruction)
type MinDmgFrac int // placeholder: config.MinDmgFrac def missing (empty reconstruction)
type MinMove int // placeholder: config.MinMove def missing (empty reconstruction)
type Monster int // placeholder: config.Monster def missing (empty reconstruction)
type Motion int // placeholder: config.Motion def missing (empty reconstruction)
type Move15 int // placeholder: config.Move15 def missing (empty reconstruction)
type MoveEdgeMS int // placeholder: config.MoveEdgeMS def missing (empty reconstruction)
type NPC int // placeholder: config.NPC def missing (empty reconstruction)
type Name int // placeholder: config.Name def missing (empty reconstruction)
type NoAlias int // placeholder: config.NoAlias def missing (empty reconstruction)
type O2Yaw int // placeholder: config.O2Yaw def missing (empty reconstruction)
type On int // placeholder: config.On def missing (empty reconstruction)
type POSMode int // placeholder: config.POSMode def missing (empty reconstruction)
type PUSHUpdate int // placeholder: config.PUSHUpdate def missing (empty reconstruction)
type PanelMS int // placeholder: config.PanelMS def missing (empty reconstruction)
type PatrolFace int // placeholder: config.PatrolFace def missing (empty reconstruction)
type PatrolMaxR int // placeholder: config.PatrolMaxR def missing (empty reconstruction)
type PatrolSpeedMPS int // placeholder: config.PatrolSpeedMPS def missing (empty reconstruction)
type PatrolSyncM int // placeholder: config.PatrolSyncM def missing (empty reconstruction)
type PatrolTickMS int // placeholder: config.PatrolTickMS def missing (empty reconstruction)
type PersistFile int // placeholder: config.PersistFile def missing (empty reconstruction)
type PhyMagic int // placeholder: config.PhyMagic def missing (empty reconstruction)
type Player int // placeholder: config.Player def missing (empty reconstruction)
type Port int // placeholder: config.Port def missing (empty reconstruction)
type Ports int // placeholder: config.Ports def missing (empty reconstruction)
type PosLogEvery int // placeholder: config.PosLogEvery def missing (empty reconstruction)
type PosMS int // placeholder: config.PosMS def missing (empty reconstruction)
type PosRestore int // placeholder: config.PosRestore def missing (empty reconstruction)
type PosRestoreHoldMS int // placeholder: config.PosRestoreHoldMS def missing (empty reconstruction)
type PosRestoreResend int // placeholder: config.PosRestoreResend def missing (empty reconstruction)
type Public int // placeholder: config.Public def missing (empty reconstruction)
type QueryPort int // placeholder: config.QueryPort def missing (empty reconstruction)
type QueryPwd int // placeholder: config.QueryPwd def missing (empty reconstruction)
type R int // placeholder: config.R def missing (empty reconstruction)
type Radius int // placeholder: config.Radius def missing (empty reconstruction)
type RangedAtkM int // placeholder: config.RangedAtkM def missing (empty reconstruction)
type ReentryEID int // placeholder: config.ReentryEID def missing (empty reconstruction)
type RefNumOff int // placeholder: config.RefNumOff def missing (empty reconstruction)
type Registry int // placeholder: config.Registry def missing (empty reconstruction)
type RelPosRef int // placeholder: config.RelPosRef def missing (empty reconstruction)
type Resolve int // placeholder: config.Resolve def missing (empty reconstruction)
type RespawnMaxSec int // placeholder: config.RespawnMaxSec def missing (empty reconstruction)
type RespawnMinSec int // placeholder: config.RespawnMinSec def missing (empty reconstruction)
type RespawnSec int // placeholder: config.RespawnSec def missing (empty reconstruction)
type RestMaxSec int // placeholder: config.RestMaxSec def missing (empty reconstruction)
type RestMinSec int // placeholder: config.RestMinSec def missing (empty reconstruction)
type RotateMinMS int // placeholder: config.RotateMinMS def missing (empty reconstruction)
type RotateReusedWireID int // placeholder: config.RotateReusedWireID def missing (empty reconstruction)
type SCAN int // placeholder: config.SCAN def missing (empty reconstruction)
type SCANDist int // placeholder: config.SCANDist def missing (empty reconstruction)
type SCANGapMS int // placeholder: config.SCANGapMS def missing (empty reconstruction)
type SCANHome int // placeholder: config.SCANHome def missing (empty reconstruction)
type SCANMoveMS int // placeholder: config.SCANMoveMS def missing (empty reconstruction)
type SCANPaths int // placeholder: config.SCANPaths def missing (empty reconstruction)
type SCANStepMS int // placeholder: config.SCANStepMS def missing (empty reconstruction)
type SightCarrierMS int // placeholder: config.SightCarrierMS def missing (empty reconstruction)
type SightPos int // placeholder: config.SightPos def missing (empty reconstruction)
type SkillCastMS int // placeholder: config.SkillCastMS def missing (empty reconstruction)
type SkillGapSec int // placeholder: config.SkillGapSec def missing (empty reconstruction)
type SkillOn int // placeholder: config.SkillOn def missing (empty reconstruction)
type SkillPct int // placeholder: config.SkillPct def missing (empty reconstruction)
type Space int // placeholder: config.Space def missing (empty reconstruction)
type SpaceBoot int // placeholder: config.SpaceBoot def missing (empty reconstruction)
type Spawn int // placeholder: config.Spawn def missing (empty reconstruction)
type StarAtkPct int // placeholder: config.StarAtkPct def missing (empty reconstruction)
type StarDefPct int // placeholder: config.StarDefPct def missing (empty reconstruction)
type StarHPPct int // placeholder: config.StarHPPct def missing (empty reconstruction)
type Start int // placeholder: config.Start def missing (empty reconstruction)
type StaticAvoidRadius int // placeholder: config.StaticAvoidRadius def missing (empty reconstruction)
type StaticAvoidSec int // placeholder: config.StaticAvoidSec def missing (empty reconstruction)
type SyncHz int // placeholder: config.SyncHz def missing (empty reconstruction)
type SyncTick int // placeholder: config.SyncTick def missing (empty reconstruction)
type SyncTickMS int // placeholder: config.SyncTickMS def missing (empty reconstruction)
type TickMS int // placeholder: config.TickMS def missing (empty reconstruction)
type TurnMS int // placeholder: config.TurnMS def missing (empty reconstruction)
type TurnMinDeg int // placeholder: config.TurnMinDeg def missing (empty reconstruction)
type Turns int // placeholder: config.Turns def missing (empty reconstruction)
type Update int // placeholder: config.Update def missing (empty reconstruction)
type UpdateSkipModel int // placeholder: config.UpdateSkipModel def missing (empty reconstruction)
type VehicleEnter int // placeholder: config.VehicleEnter def missing (empty reconstruction)
type VisExitMargin int // placeholder: config.VisExitMargin def missing (empty reconstruction)
type VisTickMS int // placeholder: config.VisTickMS def missing (empty reconstruction)
type WireIDBase int // placeholder: config.WireIDBase def missing (empty reconstruction)
type WireIDOnEnter int // placeholder: config.WireIDOnEnter def missing (empty reconstruction)
type WireYFromTerrain int // placeholder: config.WireYFromTerrain def missing (empty reconstruction)
type Write int // placeholder: config.Write def missing (empty reconstruction)
type XMLName int // placeholder: config.XMLName def missing (empty reconstruction)
type YawFlip int // placeholder: config.YawFlip def missing (empty reconstruction)
type YawSrc int // placeholder: config.YawSrc def missing (empty reconstruction)

// ORIG config globals for the summon-kobold (土地公公) reply and order
// cool-down push (config--init.c 0x5292e0; orig-kobold-evidence.md §1.5):
// reply 0xBD/sub20 kobold_summon (零參)，order_cool_down 0xBD/sub46，
// order 鍵 3 與返回神石鍵 1／斂財鬼鍵 4 共用 TW2_ORDER_CD 線（槽位不撞）。
const (
	AvatarKoboldSummonMsgID   byte  = 0xbd // @0x19d6b47
	AvatarKoboldSummonSubIdx  int64 = 20   // @0x19d7050
	AvatarOrderCoolDownMsgID  byte  = 0xbd // @0x19d6b4c
	AvatarOrderCoolDownSubIdx int64 = 46   // @0x19d7078
)

// ORIG config globals for the summon-mammon (斂財鬼) reply (config/init.c
// 936-937: g_19d6b49=0xBD、g_19d7060=sub21；R241SmokeForTest 斷言與 kobold
// 同形 builder、sub 相異 0x14/0x15)。order_cool_down 沿用 AvatarOrderCoolDown*，
// mammon 鍵 4（orig-kobold-evidence.md R241，與神石鍵1/土地公公鍵3 分槽）。
const (
	AvatarMammonSummonMsgID  byte  = 0xbd // @0x19d6b49
	AvatarMammonSummonSubIdx int64 = 21   // @0x19d7060
)

// ORIG config globals for the inventory AvatarRes exchange/move ack family
// (objdump init immediates @0x52abb7-52abe2; selfcheck @0xbb4fbe-0xbb4fda
// asserts 0xbd/sub1, 0xbd/sub2, 0xbd/sub3):
const (
	AvatarResExchangeMsgID   byte  = 0xbd // @0x19d6b52
	AvatarResExchangeSubIdx  int64 = 1    // @0x19d70a8
	AvatarResMoveWholeMsgID  byte  = 0xbd // @0x19d6b54
	AvatarResMoveWholeSubIdx int64 = 2    // @0x19d70c0
	AvatarResMovePartMsgID   byte  = 0xbd // @0x19d6b53
	AvatarResMovePartSubIdx  int64 = 3    // @0x19d70b8
)
