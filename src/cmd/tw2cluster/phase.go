// phase is the supervised service/node lifecycle state, ported from
// tw2cluster main.(*phase).String @0x52b880 (tw2cluster.exe, binary
// 0186d91f…). The original String() switches on the phase value:
//
//	0 -> "down"      1 -> "starting"  2 -> "up"
//	3 -> "unhealthy" 4 -> "FATAL"     default -> "?"
//
// The receiver is a pointer (nil deref panics, matching runtime_panicwrap on
// a nil receiver in the binary).
package main

type phase int

const (
	phaseDown phase = iota
	phaseStarting
	phaseUp
	phaseUnhealthy
	phaseFatal
)

// String renders the phase name (main.(*phase).String @0x52b880).
func (p *phase) String() string {
	switch *p {
	case phaseDown:
		return "down"
	case phaseStarting:
		return "starting"
	case phaseUp:
		return "up"
	case phaseUnhealthy:
		return "unhealthy"
	case phaseFatal:
		return "FATAL"
	default:
		return "?"
	}
}