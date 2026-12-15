// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package team
import (
	"sync"
)
type Effect struct {
    TeamID     uint32
    Spaces     []uint32
    Gone       bool
    Team       Team
    Notice     string
}

type Event struct {
    To         string
    Kind       uint8
    Peer       Profile
}

type Profile struct {
    Name       string
    CharDBID   int64
    EID        int32
    Level      int
    School     int
    Sex        int
    Head       int
    HeadStar   int
    Face       int
    Hair       int
    HairColor  int
    Space      uint32
    Pos        [3]float64
}

type Registry struct {
    mu         sync.Mutex
    max        int
    dist       float64
    nameLen    int
    next       uint32
    teams      map[uint32]*Team
    byKey      map[string]uint32
    prof       map[string]Profile
    byName     map[string]string
    apply      map[string]map[string]int64
    seq        int64
    rseq       uint32
}

type Reject int;

type Team struct {
    ID         uint32
    Name       string
    Leader     string
    LeaderDBID int64
    Assign     int
    Members    []Profile
}

// --- placeholders (defs lost in reconstruction) ---
type Assign int // placeholder: team.Assign def missing (empty reconstruction)
type CharDBID int // placeholder: team.CharDBID def missing (empty reconstruction)
type EID int // placeholder: team.EID def missing (empty reconstruction)
type Face int // placeholder: team.Face def missing (empty reconstruction)
type Gone int // placeholder: team.Gone def missing (empty reconstruction)
type Hair int // placeholder: team.Hair def missing (empty reconstruction)
type HairColor int // placeholder: team.HairColor def missing (empty reconstruction)
type Head int // placeholder: team.Head def missing (empty reconstruction)
type HeadStar int // placeholder: team.HeadStar def missing (empty reconstruction)
type ID int // placeholder: team.ID def missing (empty reconstruction)
type Kind int // placeholder: team.Kind def missing (empty reconstruction)
type Leader int // placeholder: team.Leader def missing (empty reconstruction)
type LeaderDBID int // placeholder: team.LeaderDBID def missing (empty reconstruction)
type Level int // placeholder: team.Level def missing (empty reconstruction)
type Members int // placeholder: team.Members def missing (empty reconstruction)
type Name int // placeholder: team.Name def missing (empty reconstruction)
type Notice int // placeholder: team.Notice def missing (empty reconstruction)
type Peer int // placeholder: team.Peer def missing (empty reconstruction)
type Pos int // placeholder: team.Pos def missing (empty reconstruction)
type School int // placeholder: team.School def missing (empty reconstruction)
type Sex int // placeholder: team.Sex def missing (empty reconstruction)
type Space int // placeholder: team.Space def missing (empty reconstruction)
type Spaces int // placeholder: team.Spaces def missing (empty reconstruction)
type TeamID int // placeholder: team.TeamID def missing (empty reconstruction)
type To int // placeholder: team.To def missing (empty reconstruction)
