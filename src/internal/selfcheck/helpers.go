// helpers.go — selfcheck helper bodies ported from zword decompiles (Task D).
package selfcheck

import (
	"encoding/hex"
	"math"
	"os"
	"strings"

	"tx2/internal/guidenpc"
	"tx2/internal/monsterdata"
	"tx2/internal/npcdata"
	"tx2/internal/protocol"
	"tx2/internal/worldclock"
)

// mustHex mirrors selfcheck.mustHex @0xb74da0: hex-decode a string to raw
// bytes; panic with the ORIG message shape ("...: <err>") on bad input.
// (The port's old manual hex-encoder was wrong — ORIG uses encoding/hex.Decode.)
func mustHex(s string) string {
	b, err := hex.DecodeString(s)
	if err != nil {
		panic("selfcheck: hex decode failed: " + err.Error())
	}
	return string(b)
}

// describeIEs mirrors selfcheck.describeIEs @0xb74ea0: join IE names with
// ","; empty slice -> empty string (ORIG returns the pre-packed empty string
// constant g_cd1946 when len == 0).
func describeIEs(ies []string) string {
	if len(ies) == 0 {
		return ""
	}
	return strings.Join(ies, ",")
}

// capStatusByte is the ORIG g_1974360 capture slot: the BuildEnterAoI
// callback (legacyEnterAoI.func1 @0xb67f00) stores rdx[8] there and returns
// it; legacyEnterAoI saves/restores it around the build.
var capStatusByte uint8

// legacyEnterAoICapture mirrors selfcheck.legacyEnterAoI.func1 @0xb67f00:
// capture byte 8 of the callback payload into the global slot.
func legacyEnterAoICapture(payload []byte) uint8 {
	if len(payload) > 8 {
		capStatusByte = payload[8]
	}
	return capStatusByte
}

// legacyEnterAoI mirrors selfcheck.legacyEnterAoI @0xb67de0: build the legacy
// enterAoI packet with the status-byte capture callback installed, restoring
// the previous slot value afterwards (ORIG: g_1974360 save/set-0/restore).
func legacyEnterAoI(eid uint32) []byte {
	saved := capStatusByte
	capStatusByte = 0
	b := protocol.BuildEnterAoI(eid, 0, 0, 0)
	legacyEnterAoICapture(b)
	capStatusByte = saved
	return b
}

// legacyEnterAoIVehicle mirrors selfcheck.legacyEnterAoIVehicle @0xb67f20
// (func1 @0xb68020: same capture-slot callback for the on-vehicle variant).
func legacyEnterAoIVehicle(eid, veh uint32, seat uint8) []byte {
	saved := capStatusByte
	capStatusByte = 0
	b := protocol.BuildEnterAoIOnVehicle(eid, veh, seat, 0, 0)
	legacyEnterAoICapture(b)
	capStatusByte = saved
	return b
}

// defaultArmR219 mirrors selfcheck.defaultArmR219 @0xc08180: armed (1) by
// default; disarmed (0) when ANY of three env keys is exactly "1":
//
//	envA (7 chars)  == "1" -> 0
//	envB (17 chars) == "1" -> 0
//	envC (13 chars): set and =="1" -> 0, else 1
//
// C5-r2: ORIG key names resolved from the binary string blob (PE .rdata via
// the zword input.bin, VAs 0xcd3a98/0xce0878/0xcda364 = the decompile's
// getenv labels): TW2_TOD (7) / TW2_TIME_TOD_ONLY (17) / TW2_TIME_SYNC (13).
// The previous length-matched guesses (TW2_ARM/TW2_ARM_R219_FORCE/
// TW2_R219_DISARM) were wrong.
func defaultArmR219() int {
	if os.Getenv("TW2_TOD") == "1" {
		return 0
	}
	if os.Getenv("TW2_TIME_TOD_ONLY") == "1" {
		return 0
	}
	if v := os.Getenv("TW2_TIME_SYNC"); len(v) == 1 {
		if v[0] != '1' {
			return 1
		}
		return 0
	}
	return 1
}

// pt3 is one 24-byte point record (x, y, z float64) as used by
// maxHorizSpanSelf / the static*PerSpace family.
type pt3 struct{ x, y, z float64 }

// maxHorizSpanSelf mirrors selfcheck.maxHorizSpanSelf @0xc06d00: maximum
// horizontal (x/z) euclidean distance over all point pairs — ORIG walks the
// 24-byte records, reads f0 (x) and f0x10 (z), sqrt(dx*dx + dz*dz), keeps the
// max (unordered compare: NaN-safe via the OR-flags branch).
func maxHorizSpanSelf(pts []pt3) float64 {
	best := 0.0
	for i := 0; i < len(pts); i++ {
		for j := i + 1; j < len(pts); j++ {
			dx := pts[i].x - pts[j].x
			dz := pts[i].z - pts[j].z
			if d := math.Sqrt(dx*dx + dz*dz); !(d <= best) {
				best = d
			}
		}
	}
	return best
}

func monsterTotal() int { return monsterdata.Total() }

func worldclockSetStartMs() { worldclock.SetStartMs(worldclock.StartMs()) }

// staticCountPerSpace mirrors selfcheck.staticCountPerSpace @0xc074c0:
// per-space static entity counts summed over npcdata.Spaces() (map
// space->[]spawn ids) and guidenpc.Spaces() (distinct guide spaces).
func staticCountPerSpace() map[uint32]int {
	counts := map[uint32]int{}
	for sp, ids := range npcdata.Spaces() {
		counts[sp] += len(ids)
	}
	for _, sp := range guidenpc.Spaces() {
		counts[uint32(sp)] += 1
	}
	return counts
}

// staticPointsPerSpace mirrors selfcheck.staticPointsPerSpace @0xc06da0:
// per-space point counts — ORIG iterates the same npcdata/guidenpc space
// maps counting point records per space.
func staticPointsPerSpace() map[uint32]int {
	pts := map[uint32]int{}
	for sp, ids := range npcdata.Spaces() {
		pts[sp] += len(ids)
	}
	return pts
}

// staticSpanMaxPerSpace mirrors selfcheck.staticSpanMaxPerSpace @0xc073c0:
// max horizontal span of each space's static points (maxHorizSpanSelf over
// the space's point set).
func staticSpanMaxPerSpace(points map[uint32][]pt3) map[uint32]float64 {
	out := map[uint32]float64{}
	for sp, pts := range points {
		out[sp] = maxHorizSpanSelf(pts)
	}
	return out
}

// staticWorstViewportPerSpace mirrors selfcheck.staticWorstViewportPerSpace
// @0xc077e0: worst (max) per-space viewport demand — ORIG walks
// npcdata/guidenpc spaces and reduces each space's span to the worst
// viewport case. TODO: exact viewport formula unconfirmed (7.3KB closure
// family); span-max proxy kept.
func staticWorstViewportPerSpace(spans map[uint32]float64) map[uint32]float64 {
	out := map[uint32]float64{}
	for sp, v := range spans {
		out[sp] = v
	}
	return out
}