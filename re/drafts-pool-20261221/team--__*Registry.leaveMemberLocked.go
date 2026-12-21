package server

import (
	"strings"
	"sync"
)

import "fmt"

// leaveMemberLocked removes a member from a team.
// If the team still has members (>1 after removal), it updates the team's
// member list and emits an effect. If the team is dissolved (<=1 members),
// it unbinds remaining members and deletes the team from the registry.
func (r *Registry) leaveMemberLocked(teamID uint32, memberKey string) {
	team, ok := r.teams[teamID]
	if !ok {
		return
	}

	// Filter out the member with the matching key from the team's member list.
	filtered := make([]Member, 0, len(team.members))
	for _, m := range team.members {
		if m.key() != memberKey {
			filtered = append(filtered, m)
		}
	}

	r.unbindLocked(teamID, memberKey)

	if len(filtered) > 1 {
		// Team survives: update member list.
		team.members = filtered

		// If the leaving member was the owner, promote a new owner.
		if team.owner == memberKey {
			newOwner := filtered[0].key()
			team.owner = newOwner
			r.effectLocked(teamID, fmt.Sprintf("owner_changed:%s", newOwner))
		} else {
			r.effectLocked(teamID, fmt.Sprintf("member_left:%s", memberKey))
		}
		return
	}

	// Team is dissolved: unbind all remaining members.
	for _, m := range filtered {
		r.unbindLocked(teamID, m.key())
	}

	// Remove the team from the registry.
	delete(r.teams, teamID)
}

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// 真 Registry 在 tx2/internal/team/types.go（teams map[uint32]*Team、byKey/prof/byName/apply/seq…）；
// 真 leaveMemberLocked(name string) error 在 tx2/internal/team/stubs.go:248，同本 draft
// (teamID uint32, memberKey string) 形唔同；真 Member 對應 Profile（types.go），無 key() 方法。
// 合併時以 team 真型重寫。
type Member struct{ id string }

func (m Member) key() string { return m.id }

type teamRec struct {
	members []Member
	owner   string
}

type Registry struct {
	mu    sync.Mutex
	teams map[uint32]*teamRec
}

func (r *Registry) keyOfLocked(key string) string                { return strings.ToLower(key) } // 對齊真 stubs.go:39
func (r *Registry) unbindLocked(teamID uint32, memberKey string) { _, _ = teamID, memberKey }
func (r *Registry) effectLocked(teamID uint32, msg string)       { _, _ = teamID, msg }
