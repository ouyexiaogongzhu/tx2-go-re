// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package session
import (
	"net"
	"time"
)
import (
	"tx2/internal/logg"
)
type Session struct {
    Log        *logg.Logger
    RequestID  uint32
    State      State
    LoginPeer  *net.UDPAddr
    BasePeer   *net.UDPAddr
    LoginSessionKey uint32
    BaseSessionKey uint32
    ChannelKey    uint32 // task5-D: miniclient channel key = 15B 00ff reply newSkey
    Account    string
    PwdDigest  string // md5-hex client digest from a1/base.login (0xC0 re-ensure)
    Selected   string
    C3AcceptedID int64 // D16: wipe-proof same-char dedupe key (0xC0-token keepalive wipes Selected every ~60ms)
    ServerSeq  uint32
    LastAckedClientSeq int64
    // frame-fields (log/frame-fields 2026-12-25, log-only): per-connection
    // frame accounting for the framelog prefixes and the 5s summaries.
    // Written from the rawSend/handleDatagram choke points the same way as
    // LastSeen — no extra locking beyond the existing choke discipline.
    RxN      uint64 // frames received on this connection
    TxN      uint64 // frames sent to this connection
    DupTotal uint64 // total duplicate detections (rx+tx)
    // fnv1a-64(dir-tagged frame) -> times seen; bounded at 8192 keys.
    FrameDup      map[uint64]int
    LastClientSeq int64 // latest client b8 inner tail seq seen (unacked=)
    CreatedAt  time.Time
    LastSeen   time.Time
    EnterPos   [3]float64
    HasEnterPos bool
    AvatarID   int
    Tag        string
    // obs-l2: process-wide session ordinal from obs.Tracker.BeginSession, set
    // only at session creation; log-only correlation, business never reads it.
    ObsEpoch   int64
    CharDBID   int64
    Rejected   bool
    ActCodeRejected bool
    ActCodeOK  bool
    PwdOK      bool
    PwdGateDeferred bool
    PwdGateAtMs int64
    InWorldAt  time.Time
    SentAccountEntity bool
    SentCharList bool
    // ORIG b801/bc01 reliable-channel accounting: ONE contiguous u32 counter
    // (ORIG onBaseApp 0x876780 + origF 697-frame capture: counter 0x00->0x14
    // no gap in orig_replay; 0x00->673 in origF). Every 9c01/9801 S>C channel
    // frame consumes one slot. The counter appears as:
    //   - 9c01 ACK ieId byte = counter mod 256
    //   - 9801 AUTH/heartbeat/create-burst kind byte = counter mod 256
    //   - 0x33/0xed storm seq field = full u32 counter
    //   - 0xe5/e6/e7 entID = full u32 counter
    //   - 0x0c/0x0a seq = u16 counter (truncated)
    // chanSeqSend increments this after each frame; nextSeq() (storm) also
    // uses it. Previously Go had TWO counters (B801ChanCtr + AoiChanSeq) that
    // diverged because the AoI storm only bumped AoiChanSeq.
    B801ChanCtr uint32
    B801First   bool
    // D11: last 4 bytes of the client's latest b801 inner frame tail.
    // ORIG echoes this verbatim in the d9/da/c9/e7 load-tier frames
    // (live capture 2026-12-21: every one carried 2e01d204 = the client's
    // tail counter), not its own sequence.
    B8EchoTail [4]byte
    SentLoginStatus2 bool
    SentAvatar bool
    SentAttrs  bool
    ChatChannelSetSent bool
    ChatChannelSetArmed bool
    ChatChannelSetArmAt time.Time
    LoadRepushArmed bool
    PreEntryDone bool
    // F1 (inworld-fix-audit.md §4): d1ReentryReconcile is once-per-session —
    // its Unsee clears seen for already-delivered pairs and dispatch stamps
    // no direct[] dedup key, so a second call would re-send their
    // createEntity. The sticky flag turns any future second call site into
    // a no-op.
    D1ReconcileDone bool
    // B9 (audit/b9-2122): cold C3 select already fired the immediate 0005
    // RESET; autoEnterAfterCreate consumes this to skip its create-ack-paced
    // (+1.17s) duplicate 0005 (re/b9-out/report.md §4 double-0005 divergence).
    ColdEntryResetSent bool
    // H3 (crash 0x491533): onSelectCharWrapped sends the 0x82 characterDetail
    // row BEFORE the immediate 0005 RESET; selectCharacterImpl consumes this
    // to skip its own would-be duplicate row.
    C3DetailRowSent bool
    AvatarDbid int64
    BundleSeen int
    PoseUpdates int
    AvatarUpdates int
    ReqEntityUpdates int
    // D5 entity-report reconciliation (ORIG id=0x07 对账): eids the client
    // reported in its entity-table bursts + debounce timer for the 补现
    // re-push (map-1.log orv4: "补现 64、剔除 0").
    EntityReportSeen  map[uint32]bool
    EntityReportTimer *time.Timer
    FirstPoseAt time.Time
    LastPoseLogAt time.Time
    PlayerPos  [3]float64
    HasPlayerPos bool
    RefPos     [256][3]float64
    RefValid   [256]bool
    RefSeq     uint8
    RefHave    bool
    RefMonoOK  int
    RefMonoNG  int
    AoiReenterAt time.Time
    C0LogoutAt time.Time
    EnterArmAt time.Time
    EnterArmID int
    EnterResendUntil time.Time
    LastEnterSentAt time.Time
    FPOSScanUntil time.Time
    FPOSScanSent int
    DPSentAt   map[int]time.Time
    LeaveScannedAt time.Time
}

// --- placeholders (defs lost in reconstruction) ---
type Account int // placeholder: session.Account def missing (empty reconstruction)
type ActCodeOK int // placeholder: session.ActCodeOK def missing (empty reconstruction)
type ActCodeRejected int // placeholder: session.ActCodeRejected def missing (empty reconstruction)
type AoiReenterAt int // placeholder: session.AoiReenterAt def missing (empty reconstruction)
type AvatarDbid int // placeholder: session.AvatarDbid def missing (empty reconstruction)
type AvatarID int // placeholder: session.AvatarID def missing (empty reconstruction)
type AvatarUpdates int // placeholder: session.AvatarUpdates def missing (empty reconstruction)
type BasePeer int // placeholder: session.BasePeer def missing (empty reconstruction)
type BaseSessionKey int // placeholder: session.BaseSessionKey def missing (empty reconstruction)
type BundleSeen int // placeholder: session.BundleSeen def missing (empty reconstruction)
type C0LogoutAt int // placeholder: session.C0LogoutAt def missing (empty reconstruction)
type CharDBID int // placeholder: session.CharDBID def missing (empty reconstruction)
type ChatChannelSetArmAt int // placeholder: session.ChatChannelSetArmAt def missing (empty reconstruction)
type ChatChannelSetArmed int // placeholder: session.ChatChannelSetArmed def missing (empty reconstruction)
type ChatChannelSetSent int // placeholder: session.ChatChannelSetSent def missing (empty reconstruction)
type CreatedAt int // placeholder: session.CreatedAt def missing (empty reconstruction)
type DPSentAt int // placeholder: session.DPSentAt def missing (empty reconstruction)
type EnterArmAt int // placeholder: session.EnterArmAt def missing (empty reconstruction)
type EnterArmID int // placeholder: session.EnterArmID def missing (empty reconstruction)
type EnterPos int // placeholder: session.EnterPos def missing (empty reconstruction)
type EnterResendUntil int // placeholder: session.EnterResendUntil def missing (empty reconstruction)
type FPOSScanSent int // placeholder: session.FPOSScanSent def missing (empty reconstruction)
type FPOSScanUntil int // placeholder: session.FPOSScanUntil def missing (empty reconstruction)
type FirstPoseAt int // placeholder: session.FirstPoseAt def missing (empty reconstruction)
type HasEnterPos int // placeholder: session.HasEnterPos def missing (empty reconstruction)
type HasPlayerPos int // placeholder: session.HasPlayerPos def missing (empty reconstruction)
type InWorldAt int // placeholder: session.InWorldAt def missing (empty reconstruction)
type LastAckedClientSeq int // placeholder: session.LastAckedClientSeq def missing (empty reconstruction)
type LastEnterSentAt int // placeholder: session.LastEnterSentAt def missing (empty reconstruction)
type LastPoseLogAt int // placeholder: session.LastPoseLogAt def missing (empty reconstruction)
type LastSeen int // placeholder: session.LastSeen def missing (empty reconstruction)
type LeaveScannedAt int // placeholder: session.LeaveScannedAt def missing (empty reconstruction)
type LoadRepushArmed int // placeholder: session.LoadRepushArmed def missing (empty reconstruction)
type Log int // placeholder: session.Log def missing (empty reconstruction)
type Logger int // placeholder: session.Logger def missing (empty reconstruction)
type LoginPeer int // placeholder: session.LoginPeer def missing (empty reconstruction)
type LoginSessionKey int // placeholder: session.LoginSessionKey def missing (empty reconstruction)
type PlayerPos int // placeholder: session.PlayerPos def missing (empty reconstruction)
type PoseUpdates int // placeholder: session.PoseUpdates def missing (empty reconstruction)
type PreEntryDone int // placeholder: session.PreEntryDone def missing (empty reconstruction)
type PwdGateAtMs int // placeholder: session.PwdGateAtMs def missing (empty reconstruction)
type PwdGateDeferred int // placeholder: session.PwdGateDeferred def missing (empty reconstruction)
type PwdOK int // placeholder: session.PwdOK def missing (empty reconstruction)
type RefHave int // placeholder: session.RefHave def missing (empty reconstruction)
type RefMonoNG int // placeholder: session.RefMonoNG def missing (empty reconstruction)
type RefMonoOK int // placeholder: session.RefMonoOK def missing (empty reconstruction)
type RefPos int // placeholder: session.RefPos def missing (empty reconstruction)
type RefSeq int // placeholder: session.RefSeq def missing (empty reconstruction)
type RefValid int // placeholder: session.RefValid def missing (empty reconstruction)
type Rejected int // placeholder: session.Rejected def missing (empty reconstruction)
type ReqEntityUpdates int // placeholder: session.ReqEntityUpdates def missing (empty reconstruction)
type RequestID int // placeholder: session.RequestID def missing (empty reconstruction)
type Selected int // placeholder: session.Selected def missing (empty reconstruction)
type SentAccountEntity int // placeholder: session.SentAccountEntity def missing (empty reconstruction)
type SentAttrs int // placeholder: session.SentAttrs def missing (empty reconstruction)
type SentAvatar int // placeholder: session.SentAvatar def missing (empty reconstruction)
type SentCharList int // placeholder: session.SentCharList def missing (empty reconstruction)
type SentLoginStatus2 int // placeholder: session.SentLoginStatus2 def missing (empty reconstruction)
type ServerSeq int // placeholder: session.ServerSeq def missing (empty reconstruction)
type State int // placeholder: session.State def missing (empty reconstruction)
type Tag int // placeholder: session.Tag def missing (empty reconstruction)
