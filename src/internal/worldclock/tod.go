// worldclock day/night helpers ported from zword worldclock--*.c
// (Authoritative/ElapsedGameSeconds/effectiveRate at 0x820b60-0x821960):
// the clock is a persisted start epoch + rate; seconds-within-day drive the
// client day/night cycle. hourOfDay/IsNight derive from ElapsedGameSeconds.
package worldclock

import "sync"

var rateMu sync.RWMutex

// Rate returns the configured time rate (1.0 = real time).
func Rate() float64 {
	rateMu.RLock()
	defer rateMu.RUnlock()
	return effectiveRate()
}

// SetRate overrides the clock rate. Rate is runtime-only in the original
// (savePersisted writes worldStartMs/startedAtLocal/note, not rate), so this
// just refreshes the persisted start-epoch file.
func SetRate(r float64) {
	if r <= 0 {
		r = 1.0
	}
	mu.Lock()
	rate = r
	savePersisted(startMs)
	mu.Unlock()
}

// HourOfDay returns the game hour [0,24) derived from seconds-within-day.
func HourOfDay() float64 {
	sec := ElapsedGameSeconds()
	return sec / 3600.0
}

// IsNight reports the day/night phase: night is [20,24) ∪ [0,6), matching the
// original client TOD gate (TW2_TOD=1 enables the cycle).
func IsNight() bool {
	h := HourOfDay()
	return h >= 20 || h < 6
}

// DayPhase renders a coarse phase name for logs/GM.
func DayPhase() string {
	h := HourOfDay()
	switch {
	case h < 6:
		return "night"
	case h < 10:
		return "dawn"
	case h < 17:
		return "day"
	case h < 20:
		return "dusk"
	default:
		return "night"
	}
}

// NowMS returns the wall-clock epoch ms the authoritative clock would report.
func NowMS() int64 {
	mu.Lock()
	defer mu.Unlock()
	return startMs + int64(float64(nowMs(0)-startMs)*effectiveRate())
}