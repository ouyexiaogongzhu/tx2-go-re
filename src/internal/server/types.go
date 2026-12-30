// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package server

import (
	"encoding/xml"
	"net"
	"net/http"
	"os"
	"sync"
	"sync/atomic"
	"time"
	"tx2/internal/navgrid"
)
import (
	"tx2/internal/actcode"
	"tx2/internal/aoi"
	"tx2/internal/cellmap"
	"tx2/internal/cluster"
	"tx2/internal/guidenpc"
	"tx2/internal/itemrepair"
	"tx2/internal/logg"
	"tx2/internal/monsterdata"
	"tx2/internal/obs"
	"tx2/internal/protocol"
	"tx2/internal/randprop"
	"tx2/internal/session"
	"tx2/internal/store"
)

type AttackGateSmoke struct {
	Name string
	OK   bool
	Got  string
	Want string
}

type BotSmoke struct {
	Name string
	OK   bool
	Got  string
	Want string
}

type BoundaryStation struct {
	Num      int
	Name     string
	X        float64
	Y        float64
	Z        float64
	X2       float64
	Z2       float64
	ToClient int
}

type CharListSmoke struct {
	Name string
	OK   bool
	Got  string
	Want string
}

type ChatSmoke struct {
	Name string
	OK   bool
	Got  string
	Want string
}

type FoodVerdict int

type GeoBounds struct {
	MinX float64
	MaxX float64
	MinZ float64
	MaxZ float64
}

type GmKickRow struct {
	Name    string `json:"name"`
	CharDB  int64  `json:"charId"`
	EID     int    `json:"eid"`
	InWorld bool   `json:"inWorld"`
	TagIP   string `json:"tagIp"`
}

type KillCreditSmoke struct {
	Name string
	OK   bool
	Got  string
	Want string
}

type LoadTier int

type LootAttrsSmoke struct {
	Name string
	OK   bool
	Got  string
	Want string
}

type NoticeSmoke struct {
	Name string
	OK   bool
	Got  string
	Want string
}

type NpcRepushSmoke struct {
	Name string
	OK   bool
	Got  string
	Want string
}

type PPVerdict int

type PortalDef struct {
	Name           string
	FromSpace      int
	X              float64
	Y              float64
	Z              float64
	ToSpace        int
	TX             float64
	TY             float64
	TZ             float64
	SkipRelogin    bool
	Handoff        bool
	KeepBirthplace bool
	LifeGhost      bool
	LifeAlive      bool
	Alt            []PortalPoint
	SkipMeasured   bool
}

type PortalPoint struct {
	X   float64
	Y   float64
	Z   float64
	Src string
}

type PorterTalismanKind int

type RateMulSmoke struct {
	Name string
	OK   bool
	Got  string
	Want string
}

type RestoreVerdict int

type Role uint8

type RoleSaveSmoke struct {
	Name string
	OK   bool
	Got  string
	Want string
}

type c3DedupeSlot struct {
	charID     int64
	at         time.Time
	suppressed int
}

type Server struct {
	// golden entry-replay window: suppress geometry AOI pushes that would
	// duplicate the verbatim replay stream (byte parity round 5, 2026-12-24).
	replayQuiet sync.Map // map[int32 eid]time.Time (quiet until)
	Log         *logg.Logger
	// frame-fields (log/frame-fields 2026-12-25): TW2_FRAMELOG=1 splits the
	// per-frame trace into this dedicated logg (nil = legacy main-log form).
	frameLog *logg.Logger
	// lane #92 rx-hex-log (20261230): op 級收包觀測日誌的連續重複去重
	// 記帳（見 rx_oplog.go；純觀測，無 dispatch 行為影響）。
	rxLogMu    sync.Mutex
	rxLogKey   string
	rxLogOp    byte
	rxLogLn    int
	rxLogCount int
	// obs-l1 (2026-12-26): boot-window event aggregation and the wire-gate
	// mode stamped onto frame prefix lines.
	bootAgg  map[string]*bootCell
	muBoot   sync.Mutex
	booted   bool
	wireMode string
	// lane obs2 (20261230): P1 per-peer frame ring + P2 wire-gate family
	// counters (flag path only — no hot-path lock).
	bbMu    sync.Mutex
	bbRings map[*session.Session]*peerFrames
	wgMu    sync.Mutex
	wgFam   map[string]int64
	// obs-l2: fact emission handles; nil in unit tests (EnableFacts opts in).
	tracker          *obs.Tracker
	facts            *obs.Facts
	Store            *store.Store
	bootAt           time.Time
	actCode          *actcode.Manager
	actCodeLogFile   string
	mu               tracedMutex
	sessions         map[string]*session.Session
	recvClock        recvClockT
	onSessionCreated func(string, net.IP, int, uint32, string, uint32)
	teamApplyMu      sync.Mutex
	teamMu           sync.RWMutex
	team             teamMirror
	teamVitalFP      map[string]teamVitalStamp
	friendPend       map[string]map[string]friendAsk
	friendTPWaits    map[uint32]*friendTPWait
	friendTPSeq      uint32
	onFriendTP       func(cluster.FriendTP) error
	onTeamAsk        func(uint8, cluster.TeamPeer, string, uint32) error
	onCharOnline     func(string, []int64, string)
	onChatFwd        func(cluster.ChatFwd) error
	onSessionMigrate func(cluster.SessionMigrate) error
	ownSpaces        []uint32
	cellLayouts      map[uint32]cellmap.Layout
	lastVisPairs     int
	grid             *playerGrid
	tradeMu          sync.Mutex
	trades           map[int32]*tradeSession
	worldMu          sync.RWMutex
	loginSock        *net.UDPConn
	baseSock         *net.UDPConn
	httpSrv          *http.Server
	gmSrv            *http.Server
	stopOnce         sync.Once
	stopCh           chan (struct{})
	wg               sync.WaitGroup
	world            map[string]*aoiEntry
	// spacePlayers: census of world entries with Sess != nil per space, kept
	// by worldSet/worldDelete under worldMu. monsterAggroScan skips its
	// O(world) scan when the monster space has zero counted entries (R351).
	spacePlayers       map[uint32]int
	worldOrder         []string
	fixMu              sync.Mutex
	fixPend            []fixPendItem
	npcSeen            map[string]map[int32]int32
	dakBooted          sync.Map
	bc01LogSeen        sync.Map // sessTag -> {}; bc01Envelope log once per session
	geoEntry           geoEntryTracker
	npcAliases         map[int32]int
	npcAliasSpace      map[int32]uint32
	npcAliasRefs       map[int32]int
	npcAliasLastSeen   map[int32]time.Time
	npcAliasDist       map[int32]float64
	aliasMu            sync.RWMutex // C2-r2: ORIG alias/repush guard @ s+0x1a0
	npcAliasWarnAt     time.Time
	npcRepush          map[string]*npcRepushState
	aoiR2              float64
	monNav             *navgrid.Nav
	npcSpawned         map[uint32]bool
	npcSpawnMu         sync.Mutex
	consigns           map[string][]protocol.ConsignItemRec
	consignMu          sync.Mutex
	npcRepushTotal     int
	npcRepushExhausted int
	npcStatAt          time.Time
	// C2-r2: boat seen-set guard (ORIG tracedMutex @ s+0x370)
	boatSeenMu sync.Mutex
	// chanHBAt: last 9801 b801-channel heartbeat tick (ORIG live
	// orig_replay.log 2026-12-18: a 9801 [98 01][key][ctr][00 00] push on
	// every established b801 channel every readProbeEvery (~5s), ctr drawn
	// from the shared B801ChanCtr). readProbeTick runs off the 200ms main
	// loop, so it is throttled to readProbeEvery here.
	chanHBAt time.Time
	// roleScanAt: last worldValues() role-save scan. TW2_ROLE_SAVE_MS was
	// parsed+logged but never gated the scan (ran every 200ms tick).
	roleScanAt     time.Time
	npcUseTotal    int
	npcUseSeenMiss int
	npcUseEIDStale int
	npcProbeLast   npcProbeRec
	stoneSeen      map[string]map[int32]int32
	dakSeen        map[string]map[int32]int32
	boatSeen       map[string]map[int32]int32
	avatarIDsInUse map[int]bool
	// B8 TW2_C3_DEDUPE: per-session last accepted select char id + timestamp
	// (pk-b6fb6cf2: real client 5× C3 in 0.3s — defensive dedupe, default off).
	c3DedupeMu            sync.Mutex
	c3Dedupe              map[string]c3DedupeSlot
	playerEidSeq          int // T10: ORIG-parity player wire eid (account=1, first player=2)
	avatarIDNext          int
	avatarWireHigh        int
	avatarWireNext        int
	avatarEIDSeen         map[int]bool
	botMu                 sync.Mutex
	bots                  map[string]*botRec
	botSeq                int
	leaveScanIdx          int
	ieCounts              map[uint8]int
	unknownIeSeen         int
	lastUnknownIeID       uint8
	reqEntityUpdateSeen   int
	routineCount          map[string]int
	unknownIeLogAt        map[string]time.Time
	unknownIeCount        map[uint8]int
	unknownIeVariants     map[string]*variantRec
	unknownIeVariantsByID map[uint8]int
	unknownIeLastAt       map[uint8]time.Time
	moveVariants          map[uint8]int
	forcedPosID           int
	fposScan              *fposScanState
	fposDeadStreak        int
	fposLastAliveID       int
	leaveWatch            *leaveWatchState
	leaveScan             *leaveScanState
	enterProbeSeen        int64
	enterProbeIdx         int
	enterProbeSent        bool
	enterProbeBase        int64
	enterProbeCur         int
	enterProbeWaitEnd     time.Time
	enterProbeDone        bool
	enterProbeArmAt       time.Time
	enterProbeHits        []string
	aoiT0                 time.Time
	aoiDpIdx              int
	aoiDpInit             bool
	aoiDpFrames           int64
	aoiKeepFrames         int64
	aoiSightFrames        int64
	avupMu                sync.Mutex
	avup                  map[string][3]float64
	aoiAvupDelta          int64
	aoiAvupReanchor       int64
	aoiDpSeen             bool
	aoiKeepLastMS         int64
	fposScanIdx           int
	fposScanSeen          bool
	fposScanIDs           []int
	fposScanT0            time.Time
	fposScanLast          int
	portalTrigOn          bool
	portalGapMS           int
	portals               map[uint32][]PortalDef
	chatScanBusy          int32
	enterResendT0         time.Time
	enterResendAt         time.Time
	enterResendSeen       int
	consoleMu             sync.Mutex
	tickStats             tickStats
	diagStat              diagState
	quitTimeout           time.Duration
}

type SpawnRoutePoint struct {
	X float64 `json:"x"`
	Y float64 `json:"y"`
	Z float64 `json:"z"`
}

type SpawnedMonster struct {
	EID          int32             `json:"eid"`
	Space        uint32            `json:"space"`
	X            float64           `json:"x"`
	Y            float64           `json:"y"`
	Z            float64           `json:"z"`
	MonsterNo    int               `json:"monsterNo"`
	Name         string            `json:"name"`
	Lv           int               `json:"lv"`
	Prototype    int               `json:"prototype"`
	Persist      bool              `json:"persist"`
	CreatedAt    string            `json:"createdAt"`
	Creator      string            `json:"creator"`
	Patrol       float64           `json:"patrol"`
	AnchorX      float64           `json:"anchorX"`
	AnchorZ      float64           `json:"anchorZ"`
	HeightManual bool              `json:"heightManual"`
	Yaw          float64           `json:"yaw"`
	HasYaw       bool              `json:"hasYaw"`
	RestWindow   bool              `json:"restWindow"`
	RestFrom     int               `json:"restFrom"`
	RestTo       int               `json:"restTo"`
	Route        []SpawnRoutePoint `json:"route,omitempty"`
	Temp         bool
	QuestID      int
	ExpireAt     time.Time
	ptTx         float64
	ptTz         float64
	ptHasTgt     bool
	ptLeg        int
	ptRestUntil  float64
	ptLastT      float64
	ptYaw        float64
	rtIdx        int
	chasing      bool
	lastSyncX    float64
	lastSyncZ    float64
	lastSyncY    float64
	hasSync      bool
	wireYAt      float64
	homeRet      bool
	faceYaw      float64
	Dead         bool `json:"-"`
	Dying        bool `json:"-"`
	corpseAt     float64
	moveGen      uint32
}

type TeamSmoke struct {
	Name string
	OK   bool
	Got  string
	Want string
}

type TickStatRow struct {
	Label string
	Every time.Duration
	Last  time.Duration
	Max   time.Duration
	Total time.Duration
	N     int64
}

type aoiEntry struct {
	Key           string
	Sess          *session.Session
	EID           int
	Alias         int
	WireEID       int
	LeftOnce      bool
	idleSavedAt   time.Time
	LastRotateAt  int64
	ArmIdx        int
	Order         int
	Name          string
	NameHex       string
	AppearanceHex string
	PhysiqueHex   string
	SpaceID       uint32
	Pos           [3]float64
	Home          [3]float64
	combatMsgSec  int64
	combatMsgCnt  int
	PetEID        int32
	Quests        []int
	QuestFlags    []uint32
	QuestProgress map[int]map[int]int
	StoneRebind   *store.StoneRebind
	BirthplaceIdx int
	BirthBP       int
	StoneBackAt   int64
	RoleLoaded    bool
	roleSavedFP   uint64
	roleSavedN    int
	// obs-l2: pending purchase action_ids the next persist snapshot covers.
	factActs []string
	// D5 (fix-w1/stall-dedup): last accepted 0x84 buy attempt id — an
	// identical re-send is refused regardless of timing.
	lastBuyAtt string
	// A112 (fix/a112-emote): ORIG entry+0x448/+0x450 last emote (id,param);
	// dedup gate read when TW2_EMOTE_ALWAYS=='0' (onDoEmote 0xa7bec0).
	lastEmoteID   int64
	lastEmoteParam int64
	Cash          int
	PP            int
	HP            int
	SP            int
	Souls         []protocol.SoulVal
	SoulShift     *soulShiftState
	ItemCoolUntil map[int]int64
	// TPActAt — ORIG entry+0x520 time.Time: last friend-TP act stamp, read
	// by friendTPCoolLeft against TW2_FRIEND_TP_CD (fix/friendparse).
	TPActAt            time.Time
	CommonCoolUntil    map[[2]int]int64
	ProgressUntil      int64
	ProgressToken      int
	ProgressAnchor     [3]float64
	ProgressAnchorOK   bool
	StoneBackCoolHeld  bool
	StoneBackCoolToken int
	StoneBackCoolPrev  int64
	Dead               bool
	DeadAt             time.Time
	CombatOn           bool
	CombatTarget       int32
	ReliveOfferBy      int32
	ReliveOfferAt      time.Time
	ReliveOfferRealm   int
	HellReturnValid    bool
	HellReturnPos      [3]float64
	HellReturnYaw      int8
	HellReturnSpace    uint32
	HellArrivalIdx     int
	AttribPoint        int
	AttribAdd          [6]int
	AttribSpent        int
	LoadCur            int
	LoadMax            int
	LoadInited         bool
	LoadTier           LoadTier
	SpeedMoveSent      int
	SpeedAttackSent    int
	LoadDirty          bool
	LoadDirtyArmed     bool
	School             int
	Level              int
	Exp                int
	Inventory          []store.InvSlot
	InvPending         bool
	Equipment          []store.EquipSlot
	EquipPending       bool
	Signal             uint32
	Skills             []int
	SkillPending       bool
	TeamPending        bool
	SkillData          store.SkillData
	Shortcut           []uint8
	ShortcutPending    bool
	Friends            store.FriendsData
	FriendPending      bool
	VehicleID          int32
	Emote              [2]int
	Sitz               bool
	SitHangWeapon      bool
	SitSignalSaved     uint32
	Henshin            int
	HenshinUntil       int64
	HenshinQuest       int
	SitEchoSignal      bool
	SitRotateAt        time.Time
	SitRotateBlocked   int
	FoodTicksLeft      int
	FoodHpPerTick      int
	FoodSpPerTick      int
	FoodSpace          uint32
	Type               uint16
	// D10: ORIG-capture storm overrides (data/statics/space1.json, generated
	// by tools/gen_statics_d10.py from the ORIG shop world-entry capture).
	// StormFam > 0 classifies the entry into that wire family during the AoI
	// storm; StormRuns replays the ORIG 0x0a run region verbatim (real GBK
	// name/look blobs) instead of stormBlob d3 padding.
	StormFam  uint32
	StormU6   uint16
	StormU20  uint32
	StormRid  uint16
	StormRuns []byte
	// D10: true = part of the space's ORIG live population (the 223-entity
	// storm set: ensureNPCsSpawned ledger spawns + applySpaceStatics static/
	// monster spawns). The world ledger also holds duplicate/derived rows
	// (dialog/boat clones sharing npcdata nameHex) that ORIG never stormed —
	// those keep StormIn=false and are skipped by the world-entry storm.
	StormIn            bool
	EnteredAt          time.Time
	PortalAt           time.Time
	PortalLandAt       time.Time
	PortalLand         [3]float64
	FriendTPAt         time.Time
	FriendTPRead       *friendTPRead
	FriendTPAsk        *friendTPAsk
	FriendTPOut        *friendTPOut
	LastPosSentAt      time.Time
	LastPosSent        [3]float64
	HasLastPos         bool
	SentCount          int
	SightCarrierLastMS int64
	Yaw                float64
	Pitch              float64
	HasDir             bool
	YawB               int8
	PitchB             int8
	HasPoseDir         bool
	LastYawSentB       int8
	HasYawSent         bool
	TurnDeg            float64
	TurnOnly           bool
	RateAt             time.Time
	RateCount          int
	BurstUntil         time.Time
	Seen               map[string]int
	Pushed             map[uint32]bool
	RestoredUntil      time.Time
	PosAtEnter         [3]float64
	RestorePending     bool
	DakTravelPending   bool
	DakTravelTo        [3]float64
	DakTravelUntil     time.Time
	DakStoryUntil      time.Time
	DakStoryShown      bool
	DakStoryGen        uint64
	DakStorySite       int
}

type aoiProbeReport struct {
	Reported   []int32
	Expected   map[int32]string
	OnlyClient []int32
	OnlyServer []int32
	Cat        map[string]int
	IECount    int
	Rest       int
}

type botRec struct {
	Key         string
	Sess        *session.Session
	Entry       *aoiEntry
	School      int
	Level       int
	Space       uint32
	Home        [3]float64
	Target      [3]float64
	HasTarget   bool
	RestUntil   time.Time
	NextChatAt  time.Time
	ChatIdx     int
	Recent      []string
	EngageEID   int32
	EngageUntil time.Time
	SkillList   []int
	SkillIdx    int
	NextSkillAt time.Time
	ReviveAt    time.Time
	LastReplyAt time.Time
	Following   bool
	FollowPos   [3]float64
	State       string
	BornAt      time.Time
}

type botReplyRule struct {
	keys  []string
	lines []string
}

type cancel struct {
	a   int32
	b   int32
	why string
}

type cand struct {
	sess  *session.Session
	name  string
	eid   int
	since time.Duration
}

type chatScope int

type combatStateT struct {
	InCombat  bool
	Target    int32
	LastHitAt time.Time
}

type corpseLoot struct {
	Item  int
	Count int
	Star  int
	Props []randprop.Prop
	Route string
}

type dakBidErr int

type dakBidKey struct {
	Num    int
	Slot   int
	Outset int64
}

type dakBidSlot struct {
	BidderTag  string
	BidderName string
	BidderDBID int64
	Offer      int
	FeePaid    int
	Price      int
	Income     int
	IncomePaid bool
}

type dakCorpus struct {
	Key   dakBidKey
	Money int
}

type dakIncomeCell struct {
	Interval int
	Days     int
	Income   int
	Outset   int64
}

type dakLogger interface {
	Error(string, error)
	Info(string)
}

type dakSink interface {
	DeleteDakBid(int, int, int64) error
	DeleteDakEscrow(string, int, int, int64) error
	SaveDakBid(store.DakBidRec) error
	SaveDakEscrow(store.DakEscrowRec) error
}

type diagState struct {
	mu   sync.Mutex
	prev map[string]int64
}

type dropHit struct {
	Route string
	Item  int
	Star  int
	Props []randprop.Prop
}

type due struct {
	e    *aoiEntry
	sess *session.Session
	snap *aoiEntry
	fp   uint64
}

type enterProbeCand struct {
	ID   int
	Kind string
	Note string
}

type equipDurState struct {
	Part int
	Cur  int
	Max  int
	Rpr  int
	ID   int
}

type expiredSess struct {
	sess *session.Session
	tag  string
}

type fixPendItem struct {
	DueMS  int64
	Tag    string
	Key    string
	LateID int
	IsLate bool
}

type flashOutcome struct {
	Flash        bool
	EffectRealm  int
	Comprehended int
	Chance       float64
	Roll         float64
	ExpBefore    int
	ExpAfter     int
	Thresh       int
	Reason       string
	SkipWhy      string
}

type fposScanState struct {
	Tag string
	Pos [3]float64
	IDs []int
	Idx int
}

type friendAsk struct {
	From  string
	Pally int
	At    int64
}

type friendTPAsk struct {
	from  string
	space uint32
	at    time.Time
}

type friendTPOut struct {
	to    string
	space uint32
	at    time.Time
}

type friendTPRead struct {
	token  int
	target string
	lead   bool
}

type friendTPWait struct {
	seq    uint32
	who    string
	target string
	verb   string
	lead   bool
	prev   time.Time
	item   int
}

type geoEntryTracker struct {
	mu      sync.Mutex
	seq     uint32
	bySpace map[int32]uint32
}

type gmAreaSpawnResult struct {
	OK         bool    `json:"ok"`
	Msg        string  `json:"msg"`
	Spawned    int     `json:"spawned"`
	Failed     int     `json:"failed"`
	RestFailed int     `json:"restFailed,omitempty"`
	EIDs       []int32 `json:"eids,omitempty"`
}

type gmBatchOpResult struct {
	OK     bool     `json:"ok"`
	Msg    string   `json:"msg"`
	Action string   `json:"action"`
	Total  int      `json:"total"`
	Done   int      `json:"done"`
	FailN  int      `json:"failN,omitempty"`
	Failed []string `json:"failed,omitempty"`
	Count  int      `json:"count,omitempty"`
}

type gmBotResult struct {
	OK      bool       `json:"ok"`
	Msg     string     `json:"msg"`
	Spawned int        `json:"spawned,omitempty"`
	Failed  int        `json:"failed,omitempty"`
	Cleared int        `json:"cleared,omitempty"`
	Count   int        `json:"count"`
	Bots    []gmBotRow `json:"bots,omitempty"`
}

type gmBotRow struct {
	Key        string  `json:"key"`
	EID        int     `json:"eid"`
	Name       string  `json:"name"`
	School     int     `json:"school"`
	SchoolName string  `json:"schoolName"`
	Level      int     `json:"level"`
	Space      uint32  `json:"space"`
	SpaceName  string  `json:"spaceName"`
	X          float64 `json:"x"`
	Y          float64 `json:"y"`
	Z          float64 `json:"z"`
	State      string  `json:"state"`
	Equip      int     `json:"equip"`
	BornAt     string  `json:"bornAt"`
}

type gmCharRow struct {
	Name       string  `json:"name"`
	Level      int     `json:"level"`
	Exp        int     `json:"exp"`
	Need       int     `json:"need"`
	Cash       int     `json:"cash"`
	School     int     `json:"school"`
	SchoolName string  `json:"schoolName"`
	Hp         int     `json:"hp"`
	Mhp        int     `json:"mhp"`
	Sp         int     `json:"sp"`
	Msp        int     `json:"msp"`
	PP         int     `json:"pp"`
	AttribLeft int     `json:"attribPoint"`
	Space      uint32  `json:"space"`
	SpaceName  string  `json:"spaceName"`
	X          float64 `json:"x"`
	Y          float64 `json:"y"`
	Z          float64 `json:"z"`
	Yaw        float64 `json:"yaw"`
	HasYaw     bool    `json:"hasYaw"`
}

type gmGiveResult struct {
	OK     bool     `json:"ok"`
	Msg    string   `json:"msg"`
	Item   string   `json:"item,omitempty"`
	ItemID int      `json:"itemId,omitempty"`
	Target string   `json:"target,omitempty"`
	Count  int      `json:"count,omitempty"`
	Slots  int      `json:"slots,omitempty"`
	Online []string `json:"online,omitempty"`
}

type gmKickDeps struct {
	kick func(func(*session.Session) bool, string) ([]GmKickRow, int)
	live func() int
}

type gmMonsterRow struct {
	ID        int    `json:"id"`
	Name      string `json:"name"`
	Lv        int    `json:"lv"`
	Prototype int    `json:"prototype"`
}

type gmNpcApplyResult struct {
	OK      bool      `json:"ok"`
	Msg     string    `json:"msg"`
	Row     *gmNpcRow `json:"row,omitempty"`
	Refresh int       `json:"refresh"`
	File    string    `json:"file"`
	Warns   []string  `json:"warns,omitempty"`
}

type gmNpcRow struct {
	PlaceID     int                 `json:"placeId"`
	Space       uint32              `json:"space"`
	SpaceName   string              `json:"spaceName"`
	Map         string              `json:"map"`
	Place       string              `json:"place"`
	Function    string              `json:"function"`
	RoleName    string              `json:"roleName"`
	EntityType  string              `json:"entityType"`
	TypeNo      int                 `json:"typeNo"`
	Model       int                 `json:"model"`
	ModelTable  string              `json:"modelTable"`
	ModelSource string              `json:"modelSource"`
	X           float64             `json:"x"`
	Y           float64             `json:"y"`
	Z           float64             `json:"z"`
	DirDeg      float64             `json:"dirDeg"`
	DirSrc      string              `json:"dirSrc"`
	Overridden  bool                `json:"overridden"`
	Caps        guidenpc.FamilyCaps `json:"caps"`
	Live        int32               `json:"live"`
}

type gmScene struct {
	Space uint32 `json:"space"`
	Key   string `json:"key"`
	Name  string `json:"name"`
}

type gmSkillCatalogRow struct {
	ID     int    `json:"id"`
	Name   string `json:"name"`
	School int    `json:"school"`
	Diff   int    `json:"diff"`
	Row    int    `json:"row"`
	Levels int    `json:"levels"`
	Apper  []int  `json:"apper"`
}

type gmSkillStateRow struct {
	ID       int    `json:"id"`
	Name     string `json:"name"`
	School   int    `json:"school"`
	Level    int    `json:"level"`
	Powers   []int  `json:"powers"`
	Exps     []int  `json:"exps"`
	Apper    []int  `json:"apper"`
	MaxRealm int    `json:"maxRealm"`
	MemText  string `json:"memText"`
}

type gmSpawnResult struct {
	OK         bool    `json:"ok"`
	Msg        string  `json:"msg"`
	Error      string  `json:"error,omitempty"`
	EID        int32   `json:"eid,omitempty"`
	Name       string  `json:"name,omitempty"`
	Lv         int     `json:"lv,omitempty"`
	Space      uint32  `json:"space,omitempty"`
	Persist    bool    `json:"persist,omitempty"`
	Patrol     float64 `json:"patrol,omitempty"`
	Count      int     `json:"count,omitempty"`
	RestWindow bool    `json:"restWindow"`
	RestFrom   int     `json:"restFrom"`
	RestTo     int     `json:"restTo"`
}

type gmSpawnedRow struct {
	EID          int32             `json:"eid"`
	Space        uint32            `json:"space"`
	SpaceName    string            `json:"spaceName"`
	X            float64           `json:"x"`
	Y            float64           `json:"y"`
	Z            float64           `json:"z"`
	AnchorX      float64           `json:"anchorX"`
	AnchorZ      float64           `json:"anchorZ"`
	Patrol       float64           `json:"patrol"`
	MonsterNo    int               `json:"monsterNo"`
	Name         string            `json:"name"`
	Lv           int               `json:"lv"`
	Prototype    int               `json:"prototype"`
	Persist      bool              `json:"persist"`
	CreatedAt    string            `json:"createdAt"`
	Creator      string            `json:"creator"`
	RestWindow   bool              `json:"restWindow"`
	RestFrom     int               `json:"restFrom"`
	RestTo       int               `json:"restTo"`
	Route        []SpawnRoutePoint `json:"route,omitempty"`
	HeightManual bool              `json:"heightManual"`
	TerrainY     float64           `json:"terrainY"`
	HeightSrc    string            `json:"heightSrc"`
	AutoY        float64           `json:"autoY"`
	Yaw          float64           `json:"yaw"`
	YawDeg       float64           `json:"yawDeg"`
	HasYaw       bool              `json:"hasYaw"`
}

type gridEvent struct {
	obs   uint32
	tgt   uint32
	enter bool
}

type gridKeep struct {
	acc        float64
	idx        int
	lastCreate map[uint32]int64
	lastPos    map[uint32]int64
}

type job struct {
	tmp  string
	from uint32
}

type keepAlivePkt struct {
	peer *net.UDPAddr
	pkt  []uint8
	seq  uint32
}

type keepPick struct {
	tid     uint32
	rebuild bool
}

type killCredit struct {
	EID   int32
	Name  string
	Dmg   float64
	Total float64
	Last  int32
	Why   string
	Top   []string
}

type leaveAnswer struct {
	ID    string
	OK    bool
	Hits  int
	Any09 bool
}

type leaveScanState struct {
	EID     int
	Name    string
	Note    string
	IDs     []int
	Idx     int
	Targets []*session.Session
	Answers []leaveAnswer
}

type leaveWatchState struct {
	EID      int
	Cand     int
	Hits     int
	Until    time.Time
	Logged   int
	SeenBase int
}

type mapImageEntry struct {
	Orig   string          `json:"orig"`
	W      int             `json:"w"`
	H      int             `json:"h"`
	Levels []mapImageLevel `json:"levels"`
}

type mapImageIndexJSON struct {
	Source string                   `json:"source"`
	Images map[string]mapImageEntry `json:"images"`
}

type mapImageInfo struct {
	Key    string          `json:"key"`
	Orig   string          `json:"orig"`
	W      int             `json:"w"`
	H      int             `json:"h"`
	Levels []mapImageLevel `json:"levels"`
}

type mapImageLevel struct {
	Idx  int    `json:"idx"`
	File string `json:"file"`
	W    int    `json:"w"`
	H    int    `json:"h"`
	URL  string `json:"url"`
}

type memWatchState struct {
	lastHeap uint64
	lastAt   time.Time
	lastDump time.Time
}

type mfRec struct {
	EID      int32
	OwnerEID int32
	OwnerKey string
	SkillNo  int
	Realm    int
	Fid      int
	Pos      [3]float64
	Space    uint32
	ExpireAt time.Time
	Seq      int64
	Peers    []*session.Session
	Alias    int
}

type monsterRec struct {
	EID         int32
	Space       uint32 // G12: owning space (zword per-space monsters; monolith hosts 1-5)
	Name        string
	Lv          int
	MonsterNo   int
	Prototype   uint16
	Star        int
	StrongMark  int
	Kind        monsterdata.Kind
	Expf        float64
	Dropf       float64
	Hp          uint32
	Mhp         uint32
	HpBase      uint32
	Sp          uint32
	Msp         uint32
	Pos         [3]float64
	QuestID     int
	OwnerTag    string
	OwnerEID    uint32
	Dead        bool
	CombatOn    bool
	CombatAt    time.Time
	HealAt      time.Time
	Spawned     bool
	Loot        []*corpseLoot
	LootOwner   string
	ProtectID   int32
	ProtectTeam uint64
	KillerEID   int32
	Credit      *killCredit
	ExpGiven    bool
	BelongTo    int32
	BelongTeam  uint32
	Aggro       map[int32]float64
	TargetEID   int32
	LastAtkAt   time.Time
	SkillNextAt time.Time
	SkillIdx    int
	SkillSeen   bool
	HomeX       float64
	HomeZ       float64
	LeashM      float64
	// gm-mon server slice: GM-set state surfaced by /gm/api/spawned.
	Persist    bool
	CreatedAt  time.Time
	Creator    string
	RestWindow bool
	RestFrom   int
	RestTo     int
	Route      []SpawnRoutePoint
	Def        int
	MagDef     int
	AtkLo      int
	AtkHi      int
	FleeUntil  time.Time
	FleeDX     float64
	FleeDZ     float64
	CalledAt   time.Time
	Called     bool
	ActDmg     int
	ActSig     int
	ActTrg     int
	AggroMark  int
}

type nopDakLog struct {
}

type npcCand struct {
	idx int
	d2  float64
}

type npcProbeRec struct {
	At    time.Time
	Who   string
	Who2  string
	Tag   string
	Canon int32
	EID   int32
	Live  int32
	Miss  bool
}

type npcRepushState struct {
	pushedOnce map[int32]bool
	nonce      map[int32]int
	exhausted  int
}

type pendSpec struct {
	ms     int
	late   bool
	lateID int
}

type pending struct {
	eid      int32
	name     string
	spawned  bool
	ownerTag string
}

type pendingQiXingCastT struct {
	stop       chan (struct{})
	victim     int32
	realm      int
	castMS     int
	started    time.Time
	flash      *flashOutcome
	flashRealm int
	skillNo    int
}

type petOwnerMute struct {
	Until  time.Time
	Target int32
}

type petRec struct {
	EID          int32
	OwnerEID     int32
	OwnerKey     string
	SkillNo      int
	Realm        int
	PetNO        int
	Pos          [3]float64
	Yaw          float64
	Space        uint32
	ExpireAt     time.Time
	Peers        []*session.Session
	Alias        int
	HP           uint32
	Mhp          uint32
	SP           uint32
	Msp          uint32
	Lv           int
	PetName      string
	Title        string
	Mode         int
	TargetEID    int32
	LastAtk      time.Time
	LastRegen    time.Time
	LastCombatAt time.Time
	MoveGen      uint32
}

type pick struct {
	sk    int
	realm int
}

type placed struct {
	hit dropHit
	pg  []string
}

type playerGrid struct {
	s         *Server
	sp        *aoi.Space
	ents      map[uint32]*aoi.Entity
	mu        sync.Mutex
	byEID     map[uint32]*aoiEntry
	spc       map[uint32]uint32
	ev        []gridEvent
	direct    map[uint64]int64
	keep      map[uint32]*gridKeep
	tickN     int
	teamDirty int32
	ghost     map[uint32]map[uint32]bool
}

type propUpd struct {
	idx int
	val []uint8
	nm  string
}

type rateMulDoc struct {
	XMLName     xml.Name `xml:"ratemul"          json:"-"`
	Version     int      `xml:"version,attr"     json:"version"`
	Exp         *float64 `xml:"exp"              json:"exp"`
	Drop        *float64 `xml:"drop"             json:"drop"`
	Atk         *float64 `xml:"atk"               json:"atk"`
	Hp          *float64 `xml:"hp"                json:"hp"`
	Dodge       *float64 `xml:"dodge"             json:"dodge"`
	ChaAtk      *float64 `xml:"cha_atk,omitempty"  json:"chaAtk,omitempty"`
	AtkNormal   *float64 `xml:"atk_normal,omitempty"   json:"atkNormal,omitempty"`
	AtkElite    *float64 `xml:"atk_elite,omitempty"    json:"atkElite,omitempty"`
	AtkBoss     *float64 `xml:"atk_boss,omitempty"     json:"atkBoss,omitempty"`
	HpNormal    *float64 `xml:"hp_normal,omitempty"    json:"hpNormal,omitempty"`
	HpElite     *float64 `xml:"hp_elite,omitempty"     json:"hpElite,omitempty"`
	HpBoss      *float64 `xml:"hp_boss,omitempty"      json:"hpBoss,omitempty"`
	DodgeNormal *float64 `xml:"dodge_normal,omitempty" json:"dodgeNormal,omitempty"`
	DodgeElite  *float64 `xml:"dodge_elite,omitempty"  json:"dodgeElite,omitempty"`
	DodgeBoss   *float64 `xml:"dodge_boss,omitempty"   json:"dodgeBoss,omitempty"`
	At          string   `xml:"at,omitempty"     json:"at,omitempty"`
}

type recvClockT struct {
	mu        sync.Mutex
	m         map[string]int64
	lastSweep int64
}

type repairJob struct {
	idx     int
	part    int
	bagPage int
	id      int
	cur     int
	max     int
	res     itemrepair.Result
}

type row struct {
	eid   int32
	space uint32
	x     float64
	z     float64
}

type sceneBounds struct {
	MinX float64 `json:"minX"`
	MaxX float64 `json:"maxX"`
	MinZ float64 `json:"minZ"`
	MaxZ float64 `json:"maxZ"`
}

type sceneMap struct {
	Space    uint32        `json:"space"`
	Name     string        `json:"name"`
	Key      string        `json:"key"`
	Bounds   sceneBounds   `json:"bounds"`
	Markers  []sceneMarker `json:"markers"`
	NpcCount int           `json:"npcCount"`
	MonCount int           `json:"monCount"`
	Note     string        `json:"note"`
	Image    *mapImageInfo `json:"image,omitempty"`
	Players  []scenePlayer `json:"players,omitempty"`
}

type sceneMarker struct {
	X       float64 `json:"x"`
	Y       float64 `json:"y"`
	Z       float64 `json:"z"`
	Name    string  `json:"name"`
	Lv      int     `json:"lv,omitempty"`
	EID     int32   `json:"eid,omitempty"`
	Kind    string  `json:"kind"`
	AnchorX float64 `json:"anchorX,omitempty"`
	AnchorZ float64 `json:"anchorZ,omitempty"`
	Patrol  float64 `json:"patrol,omitempty"`
}

type scenePlayer struct {
	Name   string  `json:"name"`
	X      float64 `json:"x"`
	Y      float64 `json:"y"`
	Z      float64 `json:"z"`
	EID    int     `json:"eid"`
	Lv     int     `json:"lv"`
	Yaw    float64 `json:"yaw"`
	HasYaw bool    `json:"hasYaw"`
}

type skillAuraT struct {
	stop chan (struct{})
}

type skillBuffT struct {
	SkillNo int
	Realm   int
	Until   time.Time
}

type skillDotT struct {
	stop      chan (struct{})
	casterEID int32
	targetEID int32
	skillNo   int
	might     int
	dmgType   int
	left      int
}

type skillHoTt struct {
	stop    chan (struct{})
	targetK string
	hpPct   int
	spTick  int
	left    int
}

type soulShiftState struct {
	Slot       int
	Proto      int
	EndAt      int64
	SavedHP    int
	SavedSP    int
	SavedMaxHP int
	SavedMaxSP int
	HunSettled bool
}

type spaceStat struct {
	NPC   int
	Guide int
	Dak   int
	Stone int
	Boat  int
	Span  float64
}

type spawnCand struct {
	sm *SpawnedMonster
	d2 float64
}

type spawnedPersistDoc struct {
	Version  int                 `json:"version"`
	SavedAt  string              `json:"savedAt"`
	Space    uint32              `json:"space,omitempty"`
	Count    int                 `json:"count"`
	Monsters []spawnedPersistRow `json:"monsters"`
	Renumber string              `json:"renumber,omitempty"`
}

type spawnedPersistRow struct {
	Space        uint32            `json:"space"`
	EID          int32             `json:"eid,omitempty"`
	X            float64           `json:"x"`
	Y            float64           `json:"y"`
	Z            float64           `json:"z"`
	AnchorX      float64           `json:"anchorX"`
	AnchorZ      float64           `json:"anchorZ"`
	Patrol       float64           `json:"patrol"`
	MonsterNo    int               `json:"monsterNo"`
	Name         string            `json:"name"`
	Lv           int               `json:"lv"`
	Prototype    int               `json:"prototype"`
	CreatedAt    string            `json:"createdAt"`
	Creator      string            `json:"creator"`
	RestWindow   bool              `json:"restWindow"`
	RestFrom     int               `json:"restFrom"`
	RestTo       int               `json:"restTo"`
	Route        []SpawnRoutePoint `json:"route,omitempty"`
	HeightManual bool              `json:"heightManual,omitempty"`
	Yaw          float64           `json:"yaw,omitempty"`
	HasYaw       bool              `json:"hasYaw,omitempty"`
}

type stateFxEntry struct {
	ID     int
	Lv     int
	Expire time.Time
	Magic  bool
}

type staticRadius struct {
	Name    string
	R       float64
	FullMap bool
}

type sweepPkt struct {
	label   string
	variant string
	raw     []uint8
}

type swingLoopT struct {
	stop   chan (struct{})
	target int32
}

type teamMirror struct {
	boot  uint32
	seq   uint32
	teams []cluster.TeamSnapshot
	idx   map[string]int
}

type teamVitalStamp struct {
	Hp    int
	Mhp   int
	Sp    int
	Msp   int
	Alive int
}

type terrainChunk struct {
	h [676]float32
}

type terrainSample struct {
	X   float64
	Y   float64
	Z   float64
	Src string
}

type terrainWDF struct {
	path  string
	f     *os.File
	coord map[[2]int]wdfEntry
	mu    sync.Mutex
	cache map[[2]int]*terrainChunk
}

type tickStatCell struct {
	Last  time.Duration
	Max   time.Duration
	Total time.Duration
	N     int64
}

type tickStats struct {
	mu    sync.Mutex
	m     map[string]*tickStatCell
	every map[string]time.Duration
}

type tracedMutex struct {
	mu                sync.Mutex
	holdSince         int64
	holdSite          atomic.Value
	holds             int64
	slowWaits         int64
	maxWaitUs         int64
	slowHolds         int64
	maxHoldUs         int64
	slowSite          atomic.Value
	graceUntil        int64
	graceAnnounced    int64
	alarmFired        int32
	holderGoid        int64
	selfDeadlockFired int32
}

type tradeSession struct {
	AEID       int32
	BEID       int32
	ADBID      int64
	BDBID      int64
	AItems     []tradeSlot
	BItems     []tradeSlot
	ACash      int
	BCash      int
	ASerial    int
	BSerial    int
	AConfirmed bool
	BConfirmed bool
	AFinal     bool
	BFinal     bool
	StartedAt  time.Time
}

type tradeSlot struct {
	ItemID int
	Count  int
	Page   int
	Pos    int
	Star   int
	Props  []randprop.Prop
}

type trapRec struct {
	EID      int32
	OwnerEID int32
	OwnerKey string
	SkillNo  int
	Realm    int
	Tid      int
	Pos      [3]float64
	Space    uint32
	ExpireAt time.Time
	Seq      int64
	Peers    []*session.Session
	Alias    int
}

type variantRec struct {
	N       int
	FirstAt string
}

type wdfEntry struct {
	off  uint32
	size uint32
}

// --- placeholders (defs lost in reconstruction) ---
type ACash int              // placeholder: server.ACash def missing (empty reconstruction)
type AConfirmed int         // placeholder: server.AConfirmed def missing (empty reconstruction)
type ADBID int              // placeholder: server.ADBID def missing (empty reconstruction)
type AEID int               // placeholder: server.AEID def missing (empty reconstruction)
type AFinal int             // placeholder: server.AFinal def missing (empty reconstruction)
type AItems int             // placeholder: server.AItems def missing (empty reconstruction)
type ASerial int            // placeholder: server.ASerial def missing (empty reconstruction)
type ActDmg int             // placeholder: server.ActDmg def missing (empty reconstruction)
type ActSig int             // placeholder: server.ActSig def missing (empty reconstruction)
type ActTrg int             // placeholder: server.ActTrg def missing (empty reconstruction)
type Action int             // placeholder: server.Action def missing (empty reconstruction)
type Aggro int              // placeholder: server.Aggro def missing (empty reconstruction)
type AggroMark int          // placeholder: server.AggroMark def missing (empty reconstruction)
type Alias int              // placeholder: server.Alias def missing (empty reconstruction)
type Alive int              // placeholder: server.Alive def missing (empty reconstruction)
type Alt int                // placeholder: server.Alt def missing (empty reconstruction)
type AnchorX int            // placeholder: server.AnchorX def missing (empty reconstruction)
type AnchorZ int            // placeholder: server.AnchorZ def missing (empty reconstruction)
type Answers int            // placeholder: server.Answers def missing (empty reconstruction)
type Any09 int              // placeholder: server.Any09 def missing (empty reconstruction)
type AppearanceHex int      // placeholder: server.AppearanceHex def missing (empty reconstruction)
type Apper int              // placeholder: server.Apper def missing (empty reconstruction)
type ArmIdx int             // placeholder: server.ArmIdx def missing (empty reconstruction)
type At int                 // placeholder: server.At def missing (empty reconstruction)
type Atk int                // placeholder: server.Atk def missing (empty reconstruction)
type AtkBoss int            // placeholder: server.AtkBoss def missing (empty reconstruction)
type AtkElite int           // placeholder: server.AtkElite def missing (empty reconstruction)
type AtkHi int              // placeholder: server.AtkHi def missing (empty reconstruction)
type AtkLo int              // placeholder: server.AtkLo def missing (empty reconstruction)
type AtkNormal int          // placeholder: server.AtkNormal def missing (empty reconstruction)
type AttribAdd int          // placeholder: server.AttribAdd def missing (empty reconstruction)
type AttribLeft int         // placeholder: server.AttribLeft def missing (empty reconstruction)
type AttribPoint int        // placeholder: server.AttribPoint def missing (empty reconstruction)
type AttribSpent int        // placeholder: server.AttribSpent def missing (empty reconstruction)
type AutoY int              // placeholder: server.AutoY def missing (empty reconstruction)
type BCash int              // placeholder: server.BCash def missing (empty reconstruction)
type BConfirmed int         // placeholder: server.BConfirmed def missing (empty reconstruction)
type BDBID int              // placeholder: server.BDBID def missing (empty reconstruction)
type BEID int               // placeholder: server.BEID def missing (empty reconstruction)
type BFinal int             // placeholder: server.BFinal def missing (empty reconstruction)
type BItems int             // placeholder: server.BItems def missing (empty reconstruction)
type BSerial int            // placeholder: server.BSerial def missing (empty reconstruction)
type BelongTeam int         // placeholder: server.BelongTeam def missing (empty reconstruction)
type BelongTo int           // placeholder: server.BelongTo def missing (empty reconstruction)
type BidderDBID int         // placeholder: server.BidderDBID def missing (empty reconstruction)
type BidderName int         // placeholder: server.BidderName def missing (empty reconstruction)
type BidderTag int          // placeholder: server.BidderTag def missing (empty reconstruction)
type BirthBP int            // placeholder: server.BirthBP def missing (empty reconstruction)
type BirthplaceIdx int      // placeholder: server.BirthplaceIdx def missing (empty reconstruction)
type Boat int               // placeholder: server.Boat def missing (empty reconstruction)
type BornAt int             // placeholder: server.BornAt def missing (empty reconstruction)
type Bots int               // placeholder: server.Bots def missing (empty reconstruction)
type Bounds int             // placeholder: server.Bounds def missing (empty reconstruction)
type BurstUntil int         // placeholder: server.BurstUntil def missing (empty reconstruction)
type Called int             // placeholder: server.Called def missing (empty reconstruction)
type CalledAt int           // placeholder: server.CalledAt def missing (empty reconstruction)
type Cand int               // placeholder: server.Cand def missing (empty reconstruction)
type Canon int              // placeholder: server.Canon def missing (empty reconstruction)
type Caps int               // placeholder: server.Caps def missing (empty reconstruction)
type Cash int               // placeholder: server.Cash def missing (empty reconstruction)
type Cat int                // placeholder: server.Cat def missing (empty reconstruction)
type ChaAtk int             // placeholder: server.ChaAtk def missing (empty reconstruction)
type Chance int             // placeholder: server.Chance def missing (empty reconstruction)
type CharDB int             // placeholder: server.CharDB def missing (empty reconstruction)
type ChatFwd int            // placeholder: server.ChatFwd def missing (empty reconstruction)
type ChatIdx int            // placeholder: server.ChatIdx def missing (empty reconstruction)
type Cleared int            // placeholder: server.Cleared def missing (empty reconstruction)
type CombatAt int           // placeholder: server.CombatAt def missing (empty reconstruction)
type CombatOn int           // placeholder: server.CombatOn def missing (empty reconstruction)
type CommonCoolUntil int    // placeholder: server.CommonCoolUntil def missing (empty reconstruction)
type Comprehended int       // placeholder: server.Comprehended def missing (empty reconstruction)
type Count int              // placeholder: server.Count def missing (empty reconstruction)
type CreatedAt int          // placeholder: server.CreatedAt def missing (empty reconstruction)
type Creator int            // placeholder: server.Creator def missing (empty reconstruction)
type Credit int             // placeholder: server.Credit def missing (empty reconstruction)
type Cur int                // placeholder: server.Cur def missing (empty reconstruction)
type Dak int                // placeholder: server.Dak def missing (empty reconstruction)
type DakBidRec int          // placeholder: server.DakBidRec def missing (empty reconstruction)
type DakEscrowRec int       // placeholder: server.DakEscrowRec def missing (empty reconstruction)
type DakStoryGen int        // placeholder: server.DakStoryGen def missing (empty reconstruction)
type DakStoryShown int      // placeholder: server.DakStoryShown def missing (empty reconstruction)
type DakStorySite int       // placeholder: server.DakStorySite def missing (empty reconstruction)
type DakStoryUntil int      // placeholder: server.DakStoryUntil def missing (empty reconstruction)
type DakTravelPending int   // placeholder: server.DakTravelPending def missing (empty reconstruction)
type DakTravelTo int        // placeholder: server.DakTravelTo def missing (empty reconstruction)
type DakTravelUntil int     // placeholder: server.DakTravelUntil def missing (empty reconstruction)
type Days int               // placeholder: server.Days def missing (empty reconstruction)
type Dead int               // placeholder: server.Dead def missing (empty reconstruction)
type DeadAt int             // placeholder: server.DeadAt def missing (empty reconstruction)
type Def int                // placeholder: server.Def def missing (empty reconstruction)
type DeleteDakBid int       // placeholder: server.DeleteDakBid def missing (empty reconstruction)
type DeleteDakEscrow int    // placeholder: server.DeleteDakEscrow def missing (empty reconstruction)
type Diff int               // placeholder: server.Diff def missing (empty reconstruction)
type DirDeg int             // placeholder: server.DirDeg def missing (empty reconstruction)
type DirSrc int             // placeholder: server.DirSrc def missing (empty reconstruction)
type Dmg int                // placeholder: server.Dmg def missing (empty reconstruction)
type Dodge int              // placeholder: server.Dodge def missing (empty reconstruction)
type DodgeBoss int          // placeholder: server.DodgeBoss def missing (empty reconstruction)
type DodgeElite int         // placeholder: server.DodgeElite def missing (empty reconstruction)
type DodgeNormal int        // placeholder: server.DodgeNormal def missing (empty reconstruction)
type Done int               // placeholder: server.Done def missing (empty reconstruction)
type Drop int               // placeholder: server.Drop def missing (empty reconstruction)
type Dropf int              // placeholder: server.Dropf def missing (empty reconstruction)
type DueMS int              // placeholder: server.DueMS def missing (empty reconstruction)
type Dying int              // placeholder: server.Dying def missing (empty reconstruction)
type EID int                // placeholder: server.EID def missing (empty reconstruction)
type EIDs int               // placeholder: server.EIDs def missing (empty reconstruction)
type EffectRealm int        // placeholder: server.EffectRealm def missing (empty reconstruction)
type Emote int              // placeholder: server.Emote def missing (empty reconstruction)
type EndAt int              // placeholder: server.EndAt def missing (empty reconstruction)
type EngageEID int          // placeholder: server.EngageEID def missing (empty reconstruction)
type EngageUntil int        // placeholder: server.EngageUntil def missing (empty reconstruction)
type EnteredAt int          // placeholder: server.EnteredAt def missing (empty reconstruction)
type EntityType int         // placeholder: server.EntityType def missing (empty reconstruction)
type Entry int              // placeholder: server.Entry def missing (empty reconstruction)
type Equip int              // placeholder: server.Equip def missing (empty reconstruction)
type EquipPending int       // placeholder: server.EquipPending def missing (empty reconstruction)
type EquipSlot int          // placeholder: server.EquipSlot def missing (empty reconstruction)
type Equipment int          // placeholder: server.Equipment def missing (empty reconstruction)
type Every int              // placeholder: server.Every def missing (empty reconstruction)
type Exp int                // placeholder: server.Exp def missing (empty reconstruction)
type ExpAfter int           // placeholder: server.ExpAfter def missing (empty reconstruction)
type ExpBefore int          // placeholder: server.ExpBefore def missing (empty reconstruction)
type ExpGiven int           // placeholder: server.ExpGiven def missing (empty reconstruction)
type Expected int           // placeholder: server.Expected def missing (empty reconstruction)
type Expf int               // placeholder: server.Expf def missing (empty reconstruction)
type Expire int             // placeholder: server.Expire def missing (empty reconstruction)
type ExpireAt int           // placeholder: server.ExpireAt def missing (empty reconstruction)
type Exps int               // placeholder: server.Exps def missing (empty reconstruction)
type FailN int              // placeholder: server.FailN def missing (empty reconstruction)
type Failed int             // placeholder: server.Failed def missing (empty reconstruction)
type FamilyCaps int         // placeholder: server.FamilyCaps def missing (empty reconstruction)
type FeePaid int            // placeholder: server.FeePaid def missing (empty reconstruction)
type Fid int                // placeholder: server.Fid def missing (empty reconstruction)
type File int               // placeholder: server.File def missing (empty reconstruction)
type FirstAt int            // placeholder: server.FirstAt def missing (empty reconstruction)
type Flash int              // placeholder: server.Flash def missing (empty reconstruction)
type FleeDX int             // placeholder: server.FleeDX def missing (empty reconstruction)
type FleeDZ int             // placeholder: server.FleeDZ def missing (empty reconstruction)
type FleeUntil int          // placeholder: server.FleeUntil def missing (empty reconstruction)
type FollowPos int          // placeholder: server.FollowPos def missing (empty reconstruction)
type Following int          // placeholder: server.Following def missing (empty reconstruction)
type FoodHpPerTick int      // placeholder: server.FoodHpPerTick def missing (empty reconstruction)
type FoodSpPerTick int      // placeholder: server.FoodSpPerTick def missing (empty reconstruction)
type FoodSpace int          // placeholder: server.FoodSpace def missing (empty reconstruction)
type FoodTicksLeft int      // placeholder: server.FoodTicksLeft def missing (empty reconstruction)
type FriendPending int      // placeholder: server.FriendPending def missing (empty reconstruction)
type FriendTP int           // placeholder: server.FriendTP def missing (empty reconstruction)
type FriendTPAsk int        // placeholder: server.FriendTPAsk def missing (empty reconstruction)
type FriendTPAt int         // placeholder: server.FriendTPAt def missing (empty reconstruction)
type FriendTPOut int        // placeholder: server.FriendTPOut def missing (empty reconstruction)
type FriendTPRead int       // placeholder: server.FriendTPRead def missing (empty reconstruction)
type Friends int            // placeholder: server.Friends def missing (empty reconstruction)
type FriendsData int        // placeholder: server.FriendsData def missing (empty reconstruction)
type From int               // placeholder: server.From def missing (empty reconstruction)
type FromSpace int          // placeholder: server.FromSpace def missing (empty reconstruction)
type FullMap int            // placeholder: server.FullMap def missing (empty reconstruction)
type Function int           // placeholder: server.Function def missing (empty reconstruction)
type Got int                // placeholder: server.Got def missing (empty reconstruction)
type Guide int              // placeholder: server.Guide def missing (empty reconstruction)
type H int                  // placeholder: server.H def missing (empty reconstruction)
type HP int                 // placeholder: server.HP def missing (empty reconstruction)
type Handoff int            // placeholder: server.Handoff def missing (empty reconstruction)
type HasDir int             // placeholder: server.HasDir def missing (empty reconstruction)
type HasLastPos int         // placeholder: server.HasLastPos def missing (empty reconstruction)
type HasPoseDir int         // placeholder: server.HasPoseDir def missing (empty reconstruction)
type HasTarget int          // placeholder: server.HasTarget def missing (empty reconstruction)
type HasYaw int             // placeholder: server.HasYaw def missing (empty reconstruction)
type HasYawSent int         // placeholder: server.HasYawSent def missing (empty reconstruction)
type HealAt int             // placeholder: server.HealAt def missing (empty reconstruction)
type HeightManual int       // placeholder: server.HeightManual def missing (empty reconstruction)
type HeightSrc int          // placeholder: server.HeightSrc def missing (empty reconstruction)
type HellArrivalIdx int     // placeholder: server.HellArrivalIdx def missing (empty reconstruction)
type HellReturnPos int      // placeholder: server.HellReturnPos def missing (empty reconstruction)
type HellReturnSpace int    // placeholder: server.HellReturnSpace def missing (empty reconstruction)
type HellReturnValid int    // placeholder: server.HellReturnValid def missing (empty reconstruction)
type HellReturnYaw int      // placeholder: server.HellReturnYaw def missing (empty reconstruction)
type Henshin int            // placeholder: server.Henshin def missing (empty reconstruction)
type HenshinQuest int       // placeholder: server.HenshinQuest def missing (empty reconstruction)
type HenshinUntil int       // placeholder: server.HenshinUntil def missing (empty reconstruction)
type Hits int               // placeholder: server.Hits def missing (empty reconstruction)
type Home int               // placeholder: server.Home def missing (empty reconstruction)
type HomeX int              // placeholder: server.HomeX def missing (empty reconstruction)
type HomeZ int              // placeholder: server.HomeZ def missing (empty reconstruction)
type Hp int                 // placeholder: server.Hp def missing (empty reconstruction)
type HpBase int             // placeholder: server.HpBase def missing (empty reconstruction)
type HpBoss int             // placeholder: server.HpBoss def missing (empty reconstruction)
type HpElite int            // placeholder: server.HpElite def missing (empty reconstruction)
type HpNormal int           // placeholder: server.HpNormal def missing (empty reconstruction)
type HunSettled int         // placeholder: server.HunSettled def missing (empty reconstruction)
type ID int                 // placeholder: server.ID def missing (empty reconstruction)
type IDs int                // placeholder: server.IDs def missing (empty reconstruction)
type IECount int            // placeholder: server.IECount def missing (empty reconstruction)
type Idx int                // placeholder: server.Idx def missing (empty reconstruction)
type Image int              // placeholder: server.Image def missing (empty reconstruction)
type Images int             // placeholder: server.Images def missing (empty reconstruction)
type InCombat int           // placeholder: server.InCombat def missing (empty reconstruction)
type InWorld int            // placeholder: server.InWorld def missing (empty reconstruction)
type Income int             // placeholder: server.Income def missing (empty reconstruction)
type IncomePaid int         // placeholder: server.IncomePaid def missing (empty reconstruction)
type Info int               // placeholder: server.Info def missing (empty reconstruction)
type Interval int           // placeholder: server.Interval def missing (empty reconstruction)
type InvPending int         // placeholder: server.InvPending def missing (empty reconstruction)
type InvSlot int            // placeholder: server.InvSlot def missing (empty reconstruction)
type Inventory int          // placeholder: server.Inventory def missing (empty reconstruction)
type IsLate int             // placeholder: server.IsLate def missing (empty reconstruction)
type Item int               // placeholder: server.Item def missing (empty reconstruction)
type ItemCoolUntil int      // placeholder: server.ItemCoolUntil def missing (empty reconstruction)
type ItemID int             // placeholder: server.ItemID def missing (empty reconstruction)
type KeepBirthplace int     // placeholder: server.KeepBirthplace def missing (empty reconstruction)
type Key int                // placeholder: server.Key def missing (empty reconstruction)
type KillerEID int          // placeholder: server.KillerEID def missing (empty reconstruction)
type Kind int               // placeholder: server.Kind def missing (empty reconstruction)
type Label int              // placeholder: server.Label def missing (empty reconstruction)
type Last int               // placeholder: server.Last def missing (empty reconstruction)
type LastAtk int            // placeholder: server.LastAtk def missing (empty reconstruction)
type LastAtkAt int          // placeholder: server.LastAtkAt def missing (empty reconstruction)
type LastCombatAt int       // placeholder: server.LastCombatAt def missing (empty reconstruction)
type LastHitAt int          // placeholder: server.LastHitAt def missing (empty reconstruction)
type LastPosSent int        // placeholder: server.LastPosSent def missing (empty reconstruction)
type LastPosSentAt int      // placeholder: server.LastPosSentAt def missing (empty reconstruction)
type LastRegen int          // placeholder: server.LastRegen def missing (empty reconstruction)
type LastRotateAt int       // placeholder: server.LastRotateAt def missing (empty reconstruction)
type LastYawSentB int       // placeholder: server.LastYawSentB def missing (empty reconstruction)
type LateID int             // placeholder: server.LateID def missing (empty reconstruction)
type Layout int             // placeholder: server.Layout def missing (empty reconstruction)
type LeashM int             // placeholder: server.LeashM def missing (empty reconstruction)
type LeftOnce int           // placeholder: server.LeftOnce def missing (empty reconstruction)
type Level int              // placeholder: server.Level def missing (empty reconstruction)
type Levels int             // placeholder: server.Levels def missing (empty reconstruction)
type LifeAlive int          // placeholder: server.LifeAlive def missing (empty reconstruction)
type LifeGhost int          // placeholder: server.LifeGhost def missing (empty reconstruction)
type Live int               // placeholder: server.Live def missing (empty reconstruction)
type LoadCur int            // placeholder: server.LoadCur def missing (empty reconstruction)
type LoadDirty int          // placeholder: server.LoadDirty def missing (empty reconstruction)
type LoadDirtyArmed int     // placeholder: server.LoadDirtyArmed def missing (empty reconstruction)
type LoadInited int         // placeholder: server.LoadInited def missing (empty reconstruction)
type LoadMax int            // placeholder: server.LoadMax def missing (empty reconstruction)
type Log int                // placeholder: server.Log def missing (empty reconstruction)
type Logged int             // placeholder: server.Logged def missing (empty reconstruction)
type Logger int             // placeholder: server.Logger def missing (empty reconstruction)
type Loot int               // placeholder: server.Loot def missing (empty reconstruction)
type LootOwner int          // placeholder: server.LootOwner def missing (empty reconstruction)
type Lv int                 // placeholder: server.Lv def missing (empty reconstruction)
type MagDef int             // placeholder: server.MagDef def missing (empty reconstruction)
type Magic int              // placeholder: server.Magic def missing (empty reconstruction)
type Manager int            // placeholder: server.Manager def missing (empty reconstruction)
type Map int                // placeholder: server.Map def missing (empty reconstruction)
type Markers int            // placeholder: server.Markers def missing (empty reconstruction)
type Max int                // placeholder: server.Max def missing (empty reconstruction)
type MaxRealm int           // placeholder: server.MaxRealm def missing (empty reconstruction)
type MaxX int               // placeholder: server.MaxX def missing (empty reconstruction)
type MaxZ int               // placeholder: server.MaxZ def missing (empty reconstruction)
type MemText int            // placeholder: server.MemText def missing (empty reconstruction)
type Mhp int                // placeholder: server.Mhp def missing (empty reconstruction)
type MinX int               // placeholder: server.MinX def missing (empty reconstruction)
type MinZ int               // placeholder: server.MinZ def missing (empty reconstruction)
type Miss int               // placeholder: server.Miss def missing (empty reconstruction)
type Mode int               // placeholder: server.Mode def missing (empty reconstruction)
type Model int              // placeholder: server.Model def missing (empty reconstruction)
type ModelSource int        // placeholder: server.ModelSource def missing (empty reconstruction)
type ModelTable int         // placeholder: server.ModelTable def missing (empty reconstruction)
type MonCount int           // placeholder: server.MonCount def missing (empty reconstruction)
type Money int              // placeholder: server.Money def missing (empty reconstruction)
type MonsterNo int          // placeholder: server.MonsterNo def missing (empty reconstruction)
type Monsters int           // placeholder: server.Monsters def missing (empty reconstruction)
type MoveGen int            // placeholder: server.MoveGen def missing (empty reconstruction)
type Msg int                // placeholder: server.Msg def missing (empty reconstruction)
type Msp int                // placeholder: server.Msp def missing (empty reconstruction)
type N int                  // placeholder: server.N def missing (empty reconstruction)
type NPC int                // placeholder: server.NPC def missing (empty reconstruction)
type Name int               // placeholder: server.Name def missing (empty reconstruction)
type NameHex int            // placeholder: server.NameHex def missing (empty reconstruction)
type Need int               // placeholder: server.Need def missing (empty reconstruction)
type NextChatAt int         // placeholder: server.NextChatAt def missing (empty reconstruction)
type NextSkillAt int        // placeholder: server.NextSkillAt def missing (empty reconstruction)
type Note int               // placeholder: server.Note def missing (empty reconstruction)
type NpcCount int           // placeholder: server.NpcCount def missing (empty reconstruction)
type Num int                // placeholder: server.Num def missing (empty reconstruction)
type OK int                 // placeholder: server.OK def missing (empty reconstruction)
type Offer int              // placeholder: server.Offer def missing (empty reconstruction)
type Online int             // placeholder: server.Online def missing (empty reconstruction)
type OnlyClient int         // placeholder: server.OnlyClient def missing (empty reconstruction)
type OnlyServer int         // placeholder: server.OnlyServer def missing (empty reconstruction)
type Order int              // placeholder: server.Order def missing (empty reconstruction)
type Orig int               // placeholder: server.Orig def missing (empty reconstruction)
type Outset int             // placeholder: server.Outset def missing (empty reconstruction)
type Overridden int         // placeholder: server.Overridden def missing (empty reconstruction)
type OwnerEID int           // placeholder: server.OwnerEID def missing (empty reconstruction)
type OwnerKey int           // placeholder: server.OwnerKey def missing (empty reconstruction)
type OwnerTag int           // placeholder: server.OwnerTag def missing (empty reconstruction)
type PP int                 // placeholder: server.PP def missing (empty reconstruction)
type Page int               // placeholder: server.Page def missing (empty reconstruction)
type Pally int              // placeholder: server.Pally def missing (empty reconstruction)
type Part int               // placeholder: server.Part def missing (empty reconstruction)
type Patrol int             // placeholder: server.Patrol def missing (empty reconstruction)
type Peers int              // placeholder: server.Peers def missing (empty reconstruction)
type Persist int            // placeholder: server.Persist def missing (empty reconstruction)
type PetEID int             // placeholder: server.PetEID def missing (empty reconstruction)
type PetNO int              // placeholder: server.PetNO def missing (empty reconstruction)
type PetName int            // placeholder: server.PetName def missing (empty reconstruction)
type PhysiqueHex int        // placeholder: server.PhysiqueHex def missing (empty reconstruction)
type Pitch int              // placeholder: server.Pitch def missing (empty reconstruction)
type PitchB int             // placeholder: server.PitchB def missing (empty reconstruction)
type Place int              // placeholder: server.Place def missing (empty reconstruction)
type PlaceID int            // placeholder: server.PlaceID def missing (empty reconstruction)
type Players int            // placeholder: server.Players def missing (empty reconstruction)
type PortalAt int           // placeholder: server.PortalAt def missing (empty reconstruction)
type PortalLand int         // placeholder: server.PortalLand def missing (empty reconstruction)
type PortalLandAt int       // placeholder: server.PortalLandAt def missing (empty reconstruction)
type Pos int                // placeholder: server.Pos def missing (empty reconstruction)
type PosAtEnter int         // placeholder: server.PosAtEnter def missing (empty reconstruction)
type Powers int             // placeholder: server.Powers def missing (empty reconstruction)
type Price int              // placeholder: server.Price def missing (empty reconstruction)
type ProgressAnchor int     // placeholder: server.ProgressAnchor def missing (empty reconstruction)
type ProgressAnchorOK int   // placeholder: server.ProgressAnchorOK def missing (empty reconstruction)
type ProgressToken int      // placeholder: server.ProgressToken def missing (empty reconstruction)
type ProgressUntil int      // placeholder: server.ProgressUntil def missing (empty reconstruction)
type Prop int               // placeholder: server.Prop def missing (empty reconstruction)
type Props int              // placeholder: server.Props def missing (empty reconstruction)
type ProtectID int          // placeholder: server.ProtectID def missing (empty reconstruction)
type ProtectTeam int        // placeholder: server.ProtectTeam def missing (empty reconstruction)
type Proto int              // placeholder: server.Proto def missing (empty reconstruction)
type Prototype int          // placeholder: server.Prototype def missing (empty reconstruction)
type Pushed int             // placeholder: server.Pushed def missing (empty reconstruction)
type QuestFlags int         // placeholder: server.QuestFlags def missing (empty reconstruction)
type QuestID int            // placeholder: server.QuestID def missing (empty reconstruction)
type Quests int             // placeholder: server.Quests def missing (empty reconstruction)
type R int                  // placeholder: server.R def missing (empty reconstruction)
type RateAt int             // placeholder: server.RateAt def missing (empty reconstruction)
type RateCount int          // placeholder: server.RateCount def missing (empty reconstruction)
type Realm int              // placeholder: server.Realm def missing (empty reconstruction)
type Reason int             // placeholder: server.Reason def missing (empty reconstruction)
type Recent int             // placeholder: server.Recent def missing (empty reconstruction)
type Refresh int            // placeholder: server.Refresh def missing (empty reconstruction)
type ReliveOfferAt int      // placeholder: server.ReliveOfferAt def missing (empty reconstruction)
type ReliveOfferBy int      // placeholder: server.ReliveOfferBy def missing (empty reconstruction)
type ReliveOfferRealm int   // placeholder: server.ReliveOfferRealm def missing (empty reconstruction)
type Renumber int           // placeholder: server.Renumber def missing (empty reconstruction)
type Reported int           // placeholder: server.Reported def missing (empty reconstruction)
type Rest int               // placeholder: server.Rest def missing (empty reconstruction)
type RestFailed int         // placeholder: server.RestFailed def missing (empty reconstruction)
type RestFrom int           // placeholder: server.RestFrom def missing (empty reconstruction)
type RestTo int             // placeholder: server.RestTo def missing (empty reconstruction)
type RestUntil int          // placeholder: server.RestUntil def missing (empty reconstruction)
type RestWindow int         // placeholder: server.RestWindow def missing (empty reconstruction)
type RestorePending int     // placeholder: server.RestorePending def missing (empty reconstruction)
type RestoredUntil int      // placeholder: server.RestoredUntil def missing (empty reconstruction)
type Result int             // placeholder: server.Result def missing (empty reconstruction)
type ReviveAt int           // placeholder: server.ReviveAt def missing (empty reconstruction)
type RoleLoaded int         // placeholder: server.RoleLoaded def missing (empty reconstruction)
type RoleName int           // placeholder: server.RoleName def missing (empty reconstruction)
type Roll int               // placeholder: server.Roll def missing (empty reconstruction)
type Route int              // placeholder: server.Route def missing (empty reconstruction)
type Row int                // placeholder: server.Row def missing (empty reconstruction)
type Rpr int                // placeholder: server.Rpr def missing (empty reconstruction)
type SP int                 // placeholder: server.SP def missing (empty reconstruction)
type SaveDakBid int         // placeholder: server.SaveDakBid def missing (empty reconstruction)
type SaveDakEscrow int      // placeholder: server.SaveDakEscrow def missing (empty reconstruction)
type SavedAt int            // placeholder: server.SavedAt def missing (empty reconstruction)
type SavedHP int            // placeholder: server.SavedHP def missing (empty reconstruction)
type SavedMaxHP int         // placeholder: server.SavedMaxHP def missing (empty reconstruction)
type SavedMaxSP int         // placeholder: server.SavedMaxSP def missing (empty reconstruction)
type SavedSP int            // placeholder: server.SavedSP def missing (empty reconstruction)
type School int             // placeholder: server.School def missing (empty reconstruction)
type SchoolName int         // placeholder: server.SchoolName def missing (empty reconstruction)
type Seen int               // placeholder: server.Seen def missing (empty reconstruction)
type SeenBase int           // placeholder: server.SeenBase def missing (empty reconstruction)
type SentCount int          // placeholder: server.SentCount def missing (empty reconstruction)
type Seq int                // placeholder: server.Seq def missing (empty reconstruction)
type Sess int               // placeholder: server.Sess def missing (empty reconstruction)
type Session int            // placeholder: server.Session def missing (empty reconstruction)
type SessionMigrate int     // placeholder: server.SessionMigrate def missing (empty reconstruction)
type Shortcut int           // placeholder: server.Shortcut def missing (empty reconstruction)
type ShortcutPending int    // placeholder: server.ShortcutPending def missing (empty reconstruction)
type SightCarrierLastMS int // placeholder: server.SightCarrierLastMS def missing (empty reconstruction)
type Signal int             // placeholder: server.Signal def missing (empty reconstruction)
type SitEchoSignal int      // placeholder: server.SitEchoSignal def missing (empty reconstruction)
type SitHangWeapon int      // placeholder: server.SitHangWeapon def missing (empty reconstruction)
type SitRotateAt int        // placeholder: server.SitRotateAt def missing (empty reconstruction)
type SitRotateBlocked int   // placeholder: server.SitRotateBlocked def missing (empty reconstruction)
type SitSignalSaved int     // placeholder: server.SitSignalSaved def missing (empty reconstruction)
type Sitz int               // placeholder: server.Sitz def missing (empty reconstruction)
type SkillData int          // placeholder: server.SkillData def missing (empty reconstruction)
type SkillIdx int           // placeholder: server.SkillIdx def missing (empty reconstruction)
type SkillList int          // placeholder: server.SkillList def missing (empty reconstruction)
type SkillNextAt int        // placeholder: server.SkillNextAt def missing (empty reconstruction)
type SkillNo int            // placeholder: server.SkillNo def missing (empty reconstruction)
type SkillPending int       // placeholder: server.SkillPending def missing (empty reconstruction)
type SkillSeen int          // placeholder: server.SkillSeen def missing (empty reconstruction)
type Skills int             // placeholder: server.Skills def missing (empty reconstruction)
type SkipMeasured int       // placeholder: server.SkipMeasured def missing (empty reconstruction)
type SkipRelogin int        // placeholder: server.SkipRelogin def missing (empty reconstruction)
type SkipWhy int            // placeholder: server.SkipWhy def missing (empty reconstruction)
type Slot int               // placeholder: server.Slot def missing (empty reconstruction)
type Slots int              // placeholder: server.Slots def missing (empty reconstruction)
type SoulShift int          // placeholder: server.SoulShift def missing (empty reconstruction)
type SoulVal int            // placeholder: server.SoulVal def missing (empty reconstruction)
type Souls int              // placeholder: server.Souls def missing (empty reconstruction)
type Source int             // placeholder: server.Source def missing (empty reconstruction)
type Sp int                 // placeholder: server.Sp def missing (empty reconstruction)
type Space int              // placeholder: server.Space def missing (empty reconstruction)
type SpaceID int            // placeholder: server.SpaceID def missing (empty reconstruction)
type SpaceName int          // placeholder: server.SpaceName def missing (empty reconstruction)
type Span int               // placeholder: server.Span def missing (empty reconstruction)
type Spawned int            // placeholder: server.Spawned def missing (empty reconstruction)
type SpeedAttackSent int    // placeholder: server.SpeedAttackSent def missing (empty reconstruction)
type SpeedMoveSent int      // placeholder: server.SpeedMoveSent def missing (empty reconstruction)
type Src int                // placeholder: server.Src def missing (empty reconstruction)
type Star int               // placeholder: server.Star def missing (empty reconstruction)
type StartedAt int          // placeholder: server.StartedAt def missing (empty reconstruction)
type State int              // placeholder: server.State def missing (empty reconstruction)
type Stone int              // placeholder: server.Stone def missing (empty reconstruction)
type StoneBackAt int        // placeholder: server.StoneBackAt def missing (empty reconstruction)
type StoneBackCoolHeld int  // placeholder: server.StoneBackCoolHeld def missing (empty reconstruction)
type StoneBackCoolPrev int  // placeholder: server.StoneBackCoolPrev def missing (empty reconstruction)
type StoneBackCoolToken int // placeholder: server.StoneBackCoolToken def missing (empty reconstruction)
type StoneRebind int        // placeholder: server.StoneRebind def missing (empty reconstruction)
type Store int              // placeholder: server.Store def missing (empty reconstruction)
type StrongMark int         // placeholder: server.StrongMark def missing (empty reconstruction)
type TX int                 // placeholder: server.TX def missing (empty reconstruction)
type TY int                 // placeholder: server.TY def missing (empty reconstruction)
type TZ int                 // placeholder: server.TZ def missing (empty reconstruction)
type Tag int                // placeholder: server.Tag def missing (empty reconstruction)
type TagIP int              // placeholder: server.TagIP def missing (empty reconstruction)
type Target int             // placeholder: server.Target def missing (empty reconstruction)
type TargetEID int          // placeholder: server.TargetEID def missing (empty reconstruction)
type Targets int            // placeholder: server.Targets def missing (empty reconstruction)
type TeamPeer int           // placeholder: server.TeamPeer def missing (empty reconstruction)
type TeamPending int        // placeholder: server.TeamPending def missing (empty reconstruction)
type TeamSnapshot int       // placeholder: server.TeamSnapshot def missing (empty reconstruction)
type Temp int               // placeholder: server.Temp def missing (empty reconstruction)
type TerrainY int           // placeholder: server.TerrainY def missing (empty reconstruction)
type Thresh int             // placeholder: server.Thresh def missing (empty reconstruction)
type Tid int                // placeholder: server.Tid def missing (empty reconstruction)
type Title int              // placeholder: server.Title def missing (empty reconstruction)
type ToClient int           // placeholder: server.ToClient def missing (empty reconstruction)
type ToSpace int            // placeholder: server.ToSpace def missing (empty reconstruction)
type Top int                // placeholder: server.Top def missing (empty reconstruction)
type Total int              // placeholder: server.Total def missing (empty reconstruction)
type TurnDeg int            // placeholder: server.TurnDeg def missing (empty reconstruction)
type TurnOnly int           // placeholder: server.TurnOnly def missing (empty reconstruction)
type Type int               // placeholder: server.Type def missing (empty reconstruction)
type TypeNo int             // placeholder: server.TypeNo def missing (empty reconstruction)
type UDPConn int            // placeholder: server.UDPConn def missing (empty reconstruction)
type URL int                // placeholder: server.URL def missing (empty reconstruction)
type Until int              // placeholder: server.Until def missing (empty reconstruction)
type Value int              // placeholder: server.Value def missing (empty reconstruction)
type VehicleID int          // placeholder: server.VehicleID def missing (empty reconstruction)
type Version int            // placeholder: server.Version def missing (empty reconstruction)
type W int                  // placeholder: server.W def missing (empty reconstruction)
type Want int               // placeholder: server.Want def missing (empty reconstruction)
type Warns int              // placeholder: server.Warns def missing (empty reconstruction)
type Who int                // placeholder: server.Who def missing (empty reconstruction)
type Who2 int               // placeholder: server.Who2 def missing (empty reconstruction)
type Why int                // placeholder: server.Why def missing (empty reconstruction)
type WireEID int            // placeholder: server.WireEID def missing (empty reconstruction)
type X int                  // placeholder: server.X def missing (empty reconstruction)
type X2 int                 // placeholder: server.X2 def missing (empty reconstruction)
type XMLName int            // placeholder: server.XMLName def missing (empty reconstruction)
type Y int                  // placeholder: server.Y def missing (empty reconstruction)
type Yaw int                // placeholder: server.Yaw def missing (empty reconstruction)
type YawB int               // placeholder: server.YawB def missing (empty reconstruction)
type YawDeg int             // placeholder: server.YawDeg def missing (empty reconstruction)
type Z int                  // placeholder: server.Z def missing (empty reconstruction)
type Z2 int                 // placeholder: server.Z2 def missing (empty reconstruction)
type dakBidBook struct {
	mu      sync.Mutex
	slots   map[dakBidKey]*dakSlot
	escrows map[string][]store.DakEscrowRec // roleName -> escrow claim rows (dak_escrow mirror)

	// W14 dep-syms：ORIG 側 corpus/bid ledger 欄（zword dakBidBook；欄位序未還原，
	// 名照 pool 稿讀取面）。zero value 可用（nil map 讀取安全）。
	id              uint64
	owner           []byte
	roundAnchorDays []int64
	claimed         map[string]struct{}
	corpus          []dakBidEntry
	corpuses        map[int64]map[int64]dakBidRecord
	bids            map[bidKey]dakBidEntry
	winners         map[int64]string // bidID→winner name（ORIG winnerLocked(bidID) 對映未還原）
}

// dakSlot is one auctioned listing: station num + slot within the round
// anchored at Outset (unix seconds of config.DakRoundAnchorOf).
type dakSlot struct {
	Num         int
	Slot        int
	Outset      int64
	ItemID      int
	Price       int
	SellerName  string
	Bids        []dakBidSlot
	Settled     bool
	WinnerName  string
	WinnerOffer int
}
