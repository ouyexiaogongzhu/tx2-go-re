package server

import (
	"fmt"
	"net/http/httptest"
	"strings"
	"sync"
	"testing"
)

// Race probes pinning auditgmf2b §3 findings F-A/F-B. Both are red on base
// 4c2d4c0 under -race and must stay green after the lock-snapshot fix —
// they exist so a regression of the unlocked reads fails CI.

// TestGmRaceProbeRestReadUnlocked — F-A: gmSetSpawnedRestQuery wrote
// m.RestWindow under monstersMu but returned it after Unlock; concurrent
// rest handlers tripped DATA RACE (auditgmf2b §3).
func TestGmRaceProbeRestReadUnlocked(t *testing.T) {
	s := gmStubServer()
	dir := strings.ToLower(t.TempDir())
	t.Setenv("TW2_SPAWNED_DIR", dir)
	sp := s.gmSpawnMonsterEx(200105, 1, 7, 4, 0, 5, true, false, false, "gm")
	if !sp.OK {
		t.Fatalf("seed: %+v", sp)
	}
	var wg sync.WaitGroup
	for i := 0; i < 8; i++ {
		wg.Add(1)
		go func(v int) {
			defer wg.Done()
			for j := 0; j < 300; j++ {
				s.gmSetSpawnedRestQuery(httptest.NewRequest("GET",
					fmt.Sprintf("/?eid=%d&from=%d&to=%d&space=7", sp.EID, v, v+10), nil))
			}
		}(i)
	}
	wg.Wait()
}

// TestGmRaceProbeListReadUnlocked — F-B: gmSpawnedRowsJSON copied fields
// (Patrol: m.LeashM, Persist, RestWindow…) after RUnlock while patrol
// handlers write m.LeashM under Lock (auditgmf2b §3).
func TestGmRaceProbeListReadUnlocked(t *testing.T) {
	s := gmStubServer()
	dir := strings.ToLower(t.TempDir())
	t.Setenv("TW2_SPAWNED_DIR", dir)
	sp := s.gmSpawnMonsterEx(200105, 1, 7, 4, 0, 5, true, false, false, "gm")
	if !sp.OK {
		t.Fatalf("seed: %+v", sp)
	}
	var wg sync.WaitGroup
	for i := 0; i < 6; i++ {
		wg.Add(1)
		go func(v float64) {
			defer wg.Done()
			for j := 0; j < 300; j++ {
				s.gmSetSpawnedPatrolQuery(httptest.NewRequest("GET",
					fmt.Sprintf("/?eid=%d&patrol=%v&space=7", sp.EID, v+float64(j)), nil))
			}
		}(float64(i + 1))
	}
	for i := 0; i < 4; i++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			for j := 0; j < 300; j++ {
				_ = s.gmSpawnedRowsJSON()
			}
		}()
	}
	wg.Wait()
}
