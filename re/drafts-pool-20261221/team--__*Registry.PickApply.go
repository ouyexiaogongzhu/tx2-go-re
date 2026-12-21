package server

import (
	"errors"
	"strings"
	"sync"
)

import "testing"

// errNoTeamMember: ORIG 直接 load 常數 0xa 當 error 代碼，無 message。
// 修正：Go return 需 error 型，常數 0xa 保留為 errNoTeamMemberCode，sentinel 轉 error。TODO-orphan
const errNoTeamMemberCode = 10

var errNoTeamMember = errors.New("no team member") // TODO-orphan：message 未還原，代碼 0xa

// PickApply 對應 tx2/internal/team.(*Registry).PickApply：
// 喺 locked 狀態下用 keyOfLocked 查 registry，冇 group 就回 errNoTeamMember；
// 然後喺 group 入面逐個 member 計候選名（alias 表命中優先，否則用 raw 名），
// 以 (len, 字典序) 最細為 best；冇候選同樣回 errNoTeamMember。
func (r *Registry) PickApply(key string) (string, error) {
	r.mu.Lock()
	defer r.mu.Unlock()

	g, ok := r.groups[r.keyOfLocked(key)]
	if !ok || g == nil {
		return "", errNoTeamMember
	}

	best := ""
	for name := range g.members {
		cand := name
		if a, ok := r.aliases[name]; ok && a != "" {
			cand = a
		}
		if best == "" || len(cand) < len(best) || (len(cand) == len(best) && cand < best) {
			best = cand
		}
	}
	if best == "" {
		return "", errNoTeamMember
	}
	return best, nil
}

func TestPickApply(t *testing.T) {
	r := &Registry{aliases: map[string]string{"bob": "bobby"}}
	r.groups["k"] = &TeamGroup{members: map[string]bool{"alice": true, "bob": true}}
	if got, err := r.PickApply("k"); err != nil || got != "alice" {
		t.Fatalf("got %q err %v", got, err)
	}
	if _, err := r.PickApply("nope"); err != errNoTeamMember {
		t.Fatalf("want errNoTeamMember")
	}
}

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// 真 Registry 在 tx2/internal/team/types.go；真 PickApply(teamID uint32, applicant string) error
// 在 tx2/internal/team/stubs.go:147，同本 draft PickApply(key string)(string, error) 形唔同；
// 真 TeamGroup 對應 team.Team（types.go），無 members map 形。合併時以 team 真型重寫。
type TeamGroup struct{ members map[string]bool }

type Registry struct {
	mu      sync.Mutex
	groups  map[string]*TeamGroup
	aliases map[string]string
}

func (r *Registry) keyOfLocked(key string) string { return strings.ToLower(key) } // 對齊真 stubs.go:39
