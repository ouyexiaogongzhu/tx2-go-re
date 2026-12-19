// Code generated from GoReSym type recovery (tw2106serverc-v1.1), Event
// type restored from the ORIG emit decompile (0x874960): events are
// map[string]any packets, not an int code.
package miniclient

import (
	"net"
	"sync"
)

// Event is one emitted session packet: {"a": <type>, ...fields}.
// ORIG: map[string]interface{} emitted non-blockingly on s.events (chan cap
// 0x200, recovered at New 0x874680 makechan).
type Event map[string]any

type Session struct {
	host          string
	port          int
	conn          *net.UDPConn
	remote        *net.UDPAddr
	mu            sync.Mutex
	seq           uint32
	dead          bool
	loginKey      uint32 // +0x38: sessionKey echoed by the a4ff login reply
	baseKey       uint32 // +0x3c: channel key from the 15B 00ff baseapp claim
	basePort      int    // +0x40: base app UDP port from the a4ff reply
	baseIP        net.IP // +0x48/0x50/0x58: base app IP from the a4ff reply
	account       string // +0x60/+0x68
	stage         string // +0x70/+0x78
	requestID     uint32 // +0x80: a1 login request id
	baseRequestID uint32 // +0x84: 20B baseAppLogin request id
	ownEID        uint32 // +0x88: self entity id (IE 0x06)
	ownName       string // +0x90/+0x98: self name (prop op 0x13)
	inWorld       bool   // +0xa0
	lastPose      [3]float64
	lastYaw       float64
	poseTick      uint32 // +0xc8
	refNum        uint8  // +0xcc
	monEIDs       map[uint32]bool
	tagFail       int
	pwd           string
	diagN         int
	traceN        int
	chars         []charBrief
	canCreate     int // +0x108: IE 0x81 data[5]
	events        chan Event
	stopOnce      sync.Once
	stopped       chan struct{}
}

// --- placeholders (defs lost in reconstruction; kept for graph parity) ---
type Birth int
type Level int
type Name string
type School int
type Sex int
type UDPConn int

type charBrief struct {
	Name   string `json:"name"`
	School int    `json:"school"`
	Sex    int    `json:"sex"`
	Birth  int    `json:"birth"`
	Level  int    `json:"level"`
}
