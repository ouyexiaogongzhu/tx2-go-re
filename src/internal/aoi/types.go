// Code generated from GoReSym type recovery (tw2106serverc-v1.1).
package aoi
import (
	"sync"
)
type Entity struct {
    ID         uint32
    Kind       Kind
    Name       string
    SpaceID    uint32
    Pos        Vec3
    RangeXZ    float64
    RangeY     float64
    seen       map[uint32]*Entity
    observers  map[uint32]*Entity
    order      int
    orderIdx   int
    alive      bool
    forced     map[uint32]bool
}

type Hooks interface {OnEnter(*Entity, *Entity)
OnLeave(*Entity, *Entity)
OnUnwitnessed(*Entity, *Entity)
OnWitnessed(*Entity, *Entity)

}

type Kind uint8;

type Options struct {
    RadiusXZ   float64
    RadiusY    float64
    MarginXZ   float64
    Hooks      Hooks
}

type Space struct {
    mu         sync.Mutex
    id         uint32
    opt        Options
    cell       float64
    grid       map[cellKey][]*Entity
    byID       map[uint32]*Entity
    order      []*Entity
    nextNo     int
    maxBody    float64
    nearScanned int64
    near       []*Entity
    near2      []*Entity
}

type Vec3 struct {
    X          float64
    Y          float64
    Z          float64
}

type cellKey struct {
    x          int
    z          int
}

// --- placeholders (defs lost in reconstruction) ---
type ID int // placeholder: aoi.ID def missing (empty reconstruction)
type MarginXZ int // placeholder: aoi.MarginXZ def missing (empty reconstruction)
type Name int // placeholder: aoi.Name def missing (empty reconstruction)
type OnEnter int // placeholder: aoi.OnEnter def missing (empty reconstruction)
type OnLeave int // placeholder: aoi.OnLeave def missing (empty reconstruction)
type OnUnwitnessed int // placeholder: aoi.OnUnwitnessed def missing (empty reconstruction)
type OnWitnessed int // placeholder: aoi.OnWitnessed def missing (empty reconstruction)
type Pos int // placeholder: aoi.Pos def missing (empty reconstruction)
type RadiusXZ int // placeholder: aoi.RadiusXZ def missing (empty reconstruction)
type RadiusY int // placeholder: aoi.RadiusY def missing (empty reconstruction)
type RangeXZ int // placeholder: aoi.RangeXZ def missing (empty reconstruction)
type RangeY int // placeholder: aoi.RangeY def missing (empty reconstruction)
type SpaceID int // placeholder: aoi.SpaceID def missing (empty reconstruction)
type X int // placeholder: aoi.X def missing (empty reconstruction)
type Y int // placeholder: aoi.Y def missing (empty reconstruction)
type Z int // placeholder: aoi.Z def missing (empty reconstruction)
