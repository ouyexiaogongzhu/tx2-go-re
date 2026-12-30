// team implements party registration: invite/apply/accept/kick/rename/roster.
package team

import (
	"errors"
	"sort"
	"strings"
)

var (
	errNoTeam    = errors.New("team: no such team")
	errFull      = errors.New("team: full")
	errNotLeader = errors.New("team: not leader")
	errNoApply   = errors.New("team: no pending apply")
)

// NewRegistry builds a team registry. max = members per team (default 6),
// dist = max spread in meters for cross-space membership display, nameLen =
// max team name length.
func NewRegistry(max int, dist float64, nameLen int) *Registry {
	if max <= 0 {
		max = 6
	}
	if nameLen <= 0 {
		nameLen = 12
	}
	return &Registry{
		max:     max,
		dist:    dist,
		nameLen: nameLen,
		teams:   map[uint32]*Team{},
		byKey:   map[string]uint32{},
		prof:    map[string]Profile{},
		byName:  map[string]string{},
		// apply 的 value 為 ORIG apply map 的字串形（PickApply.c:125-135 對 value 做
		// cmpstring 取最小；int64 teamID 形無偽碼依據）。
		apply: map[string]map[string]string{},
	}
}

func (r *Registry) keyOfLocked(name string) string { return strings.ToLower(name) }

func (r *Registry) putProfLocked(p Profile) {
	k := r.keyOfLocked(p.Name)
	r.prof[k] = p
	r.byName[p.Name] = k
}

func (r *Registry) refOfLocked(name string) (Profile, bool) {
	k := r.keyOfLocked(name)
	p, ok := r.prof[k]
	return p, ok
}

func (r *Registry) newTeamLocked(leader Profile) *Team {
	r.next++
	t := &Team{ID: r.next, Leader: leader.Name, LeaderDBID: leader.CharDBID, Members: []Profile{leader}}
	r.teams[t.ID] = t
	r.putProfLocked(leader)
	// ORIG Accept.c:256 隊長鍵在成隊時即寫入 byKey；缺此行 Accept 對新建隊回 errNoTeam。
	r.byKey[r.keyOfLocked(leader.Name)] = t.ID
	return t
}

// TeamOf returns the team a character belongs to.
func (r *Registry) TeamOf(name string) (Team, bool) {
	r.mu.Lock()
	defer r.mu.Unlock()
	id, ok := r.byKey[r.keyOfLocked(name)]
	if !ok {
		return Team{}, false
	}
	t, ok := r.teams[id]
	if !ok {
		return Team{}, false
	}
	return *t, true
}

// Profile returns the stored profile for a character.
func (r *Registry) Profile(name string) (Profile, bool) {
	r.mu.Lock()
	defer r.mu.Unlock()
	return r.refOfLocked(name)
}

// RosterOf returns member profiles of a team.
func (r *Registry) RosterOf(id uint32) []Profile {
	r.mu.Lock()
	defer r.mu.Unlock()
	t, ok := r.teams[id]
	if !ok {
		return nil
	}
	return append([]Profile(nil), t.Members...)
}

// Invite asks a target to join the caller's team.
func (r *Registry) Invite(from, to string) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	fk := r.keyOfLocked(from)
	tid, ok := r.byKey[fk]
	if !ok {
		return errNoTeam
	}
	t := r.teams[tid]
	if len(t.Members) >= r.max {
		return errFull
	}
	tk := r.keyOfLocked(to)
	// ORIG Invite.c:215-227/280-292 兩分支皆寫 apply[隊長][申請者] 字串 pair。
	r.apply[tk] = map[string]string{fk: fk}
	r.seq++
	return nil
}

// CancelApply withdraws the pending pair between two characters.
// ORIG CancelApply.c:66-108 刪 apply[from][to]；111-157 對稱刪 apply[to][from]；
// 158-163 兩方向皆無 → errNoApply。
func (r *Registry) CancelApply(from, to string) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	fk := r.keyOfLocked(from)
	tk := r.keyOfLocked(to)
	found := false
	for _, pair := range [][2]string{{fk, tk}, {tk, fk}} {
		inner, ok := r.apply[pair[0]]
		if !ok {
			continue
		}
		if _, ok := inner[pair[1]]; ok {
			delete(inner, pair[1])
			if len(inner) == 0 {
				delete(r.apply, pair[0])
			}
			found = true
		}
	}
	if !found {
		return errNoApply
	}
	return nil
}

// Apply requests to join a team (target = team leader name).
func (r *Registry) Apply(from, target string) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	tk := r.keyOfLocked(target)
	tid, ok := r.byKey[tk]
	if !ok {
		return errNoTeam
	}
	t := r.teams[tid]
	if len(t.Members) >= r.max {
		return errFull
	}
	p, ok := r.refOfLocked(from)
	if !ok {
		p = Profile{Name: from}
		r.putProfLocked(p)
	}
	if r.apply[tk] == nil {
		r.apply[tk] = map[string]string{}
	}
	r.apply[tk][r.keyOfLocked(from)] = r.keyOfLocked(from)
	r.seq++
	return nil
}

// PickApply resolves which pending applicant a leader lands on: ORIG
// PickApply.c:62-72 pending 空 → errNoApply；:102 候選須 prof 存在；:125-135
// cmpstring 取最小；:171 無候選 → errNoApply。唯讀，不入隊（入隊在 Accept）。
func (r *Registry) PickApply(applicant string) (string, error) {
	r.mu.Lock()
	defer r.mu.Unlock()
	pending, ok := r.apply[r.keyOfLocked(applicant)]
	if !ok || len(pending) == 0 {
		return "", errNoApply
	}
	best := ""
	found := false
	for k := range pending {
		if _, ok := r.prof[k]; !ok {
			continue
		}
		if !found || strings.Compare(pending[k], pending[best]) < 0 {
			best = k
			found = true
		}
	}
	if !found {
		return "", errNoApply
	}
	return r.prof[best].Name, nil
}

// ApplyCount returns pending applications targeting a team's leader.
// ORIG ApplyCount.c 只迭代 apply map 頂層（0x48），逐窗語義證據不足（報告
// UNKNOWN 欄）；此處取 AppliesOf 同型的 leader 鍵控讀法（AppliesOf.c:64）。
func (r *Registry) ApplyCount(teamID uint32) int {
	r.mu.Lock()
	defer r.mu.Unlock()
	t, ok := r.teams[teamID]
	if !ok {
		return 0
	}
	return len(r.apply[r.keyOfLocked(t.Leader)])
}

// AppliesOf returns applicant keys pending on a leader.
// ORIG AppliesOf.c:63-64 mapaccess1(apply, keyOfLocked(leader)) 後迭代 inner keys。
func (r *Registry) AppliesOf(leader string) []string {
	r.mu.Lock()
	defer r.mu.Unlock()
	pending, ok := r.apply[r.keyOfLocked(leader)]
	if !ok {
		return nil
	}
	out := make([]string, 0, len(pending))
	for k := range pending {
		out = append(out, k)
	}
	sort.Strings(out)
	return out
}

// Accept joins the applicant into the leader's team (invite flow).
// ORIG Accept.c:99-120 命中 apply[leader][applicant] 後只刪該 pair。
func (r *Registry) Accept(applicant, leader string) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	lk := r.keyOfLocked(leader)
	tid, ok := r.byKey[lk]
	if !ok {
		return errNoTeam
	}
	ak := r.keyOfLocked(applicant)
	inner, ok := r.apply[lk]
	if !ok {
		return errNoApply
	}
	if _, ok := inner[ak]; !ok {
		return errNoApply
	}
	delete(inner, ak)
	if len(inner) == 0 {
		delete(r.apply, lk)
	}
	t, ok := r.teams[tid]
	if !ok {
		return errNoTeam
	}
	if len(t.Members) >= r.max {
		return errFull
	}
	p, ok := r.refOfLocked(applicant)
	if !ok {
		p = Profile{Name: applicant}
	}
	t.Members = append(t.Members, p)
	r.byKey[ak] = tid
	r.rseq++
	return nil
}

// RejectAsk denies the pending pair applicant→target.
// ORIG RejectAsk.c:77-88 pair 不存在 → errNoApply；:90-96 只刪該 pair。
func (r *Registry) RejectAsk(applicant, target string) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	ak := r.keyOfLocked(applicant)
	tk := r.keyOfLocked(target)
	inner, ok := r.apply[ak]
	if !ok {
		return errNoApply
	}
	if _, ok := inner[tk]; !ok {
		return errNoApply
	}
	delete(inner, tk)
	if len(inner) == 0 {
		delete(r.apply, ak)
	}
	return nil
}

// Exit removes the caller from their team.
func (r *Registry) Exit(name string) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	return r.leaveMemberLocked(name)
}

// Kick removes a member at the leader's order.
func (r *Registry) Kick(leader, member string) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	lk := r.keyOfLocked(leader)
	tid, ok := r.byKey[lk]
	if !ok {
		return errNoTeam
	}
	t := r.teams[tid]
	if t.Leader != leader {
		return errNotLeader
	}
	return r.leaveMemberLocked(member)
}

func (r *Registry) leaveMemberLocked(name string) error {
	k := r.keyOfLocked(name)
	tid, ok := r.byKey[k]
	if !ok {
		return errNoTeam
	}
	t, ok := r.teams[tid]
	if !ok {
		return errNoTeam
	}
	for i, m := range t.Members {
		if r.keyOfLocked(m.Name) == k {
			t.Members = append(t.Members[:i], t.Members[i+1:]...)
			break
		}
	}
	delete(r.byKey, k)
	delete(r.apply, k)
	r.rseq++
	if len(t.Members) == 0 {
		delete(r.teams, tid)
	}
	return nil
}

// leaveLocked dissolves a team entirely.
func (r *Registry) leaveLocked(id uint32) {
	t, ok := r.teams[id]
	if !ok {
		return
	}
	for _, m := range t.Members {
		delete(r.byKey, r.keyOfLocked(m.Name))
	}
	delete(r.teams, id)
}

// Disband dissolves a team (leader only).
func (r *Registry) Disband(leader string, teamID uint32) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	t, ok := r.teams[teamID]
	if !ok {
		return errNoTeam
	}
	if t.Leader != leader {
		return errNotLeader
	}
	r.leaveLocked(teamID)
	return nil
}

// Forget drops all cached state for a character (logout).
func (r *Registry) Forget(name string) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	err := r.leaveMemberLocked(name)
	delete(r.prof, r.keyOfLocked(name))
	delete(r.byName, name)
	return err
}

// Rename changes a team name (leader only).
func (r *Registry) Rename(leader string, teamID uint32, name string) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	t, ok := r.teams[teamID]
	if !ok {
		return errNoTeam
	}
	if t.Leader != leader {
		return errNotLeader
	}
	if len([]rune(name)) > r.nameLen {
		name = string([]rune(name)[:r.nameLen])
	}
	t.Name = name
	r.rseq++
	return nil
}

// SetAssign sets the team assign (loot distribution) mode.
func (r *Registry) SetAssign(teamID uint32, assign int) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	t, ok := r.teams[teamID]
	if !ok {
		return errNoTeam
	}
	t.Assign = assign
	r.rseq++
	return nil
}

// Retreat pulls the team out of combat grouping.
func (r *Registry) Retreat(teamID uint32) error {
	r.mu.Lock()
	defer r.mu.Unlock()
	if _, ok := r.teams[teamID]; !ok {
		return errNoTeam
	}
	r.rseq++
	return nil
}

// Do executes an arbitrary team op callback under the registry lock.
func (r *Registry) Do(fn func(r *Registry)) {
	r.mu.Lock()
	fn(r)
	r.mu.Unlock()
}

// Report renders registry state for logs.
func (r *Registry) Report() string {
	r.mu.Lock()
	defer r.mu.Unlock()
	var sb strings.Builder
	sb.WriteString("teams=")
	ids := make([]uint32, 0, len(r.teams))
	for id := range r.teams {
		ids = append(ids, id)
	}
	sort.Slice(ids, func(i, j int) bool { return ids[i] < ids[j] })
	for _, id := range ids {
		t := r.teams[id]
		sb.WriteString(t.Name)
		sb.WriteString("(")
		for i, m := range t.Members {
			if i > 0 {
				sb.WriteString(",")
			}
			sb.WriteString(m.Name)
		}
		sb.WriteString(") ")
	}
	return sb.String()
}

// effectLocked computes the membership effect record for a character.
func (r *Registry) effectLocked(name string) Effect {
	k := r.keyOfLocked(name)
	tid, ok := r.byKey[k]
	if !ok {
		return Effect{Gone: true}
	}
	t, ok := r.teams[tid]
	if !ok {
		return Effect{Gone: true}
	}
	_ = name
	return Effect{
		TeamID: tid,
		Spaces: t.Spaces(),
		Team:   *t,
	}
}

// migrateLocked moves a member profile to a new space (cross-space team).
func (r *Registry) migrateLocked(name string, space uint32, pos [3]float64) {
	k := r.keyOfLocked(name)
	p, ok := r.prof[k]
	if !ok {
		return
	}
	p.Space = space
	p.Pos = pos
	r.prof[k] = p
}

func (r *Registry) moveApplyLocked(from, to string) {
	fk := r.keyOfLocked(from)
	pending := r.apply[fk]
	delete(r.apply, fk)
	if pending == nil {
		return
	}
	tk := r.keyOfLocked(to)
	if r.apply[tk] == nil {
		r.apply[tk] = map[string]string{}
	}
	for k, v := range pending {
		r.apply[tk][k] = v
	}
}

func (r *Registry) refreshMemberLocked(name string, p Profile) {
	r.putProfLocked(p)
}

func (r *Registry) unbindLocked(name string) {
	k := r.keyOfLocked(name)
	delete(r.byKey, k)
	delete(r.apply, k)
}

func (r *Registry) checkJoinable(t *Team) error {
	if t == nil {
		return errNoTeam
	}
	if len(t.Members) >= r.max {
		return errFull
	}
	return nil
}

// SnapshotOf returns the team snapshot for a character (cluster wire form).
func SnapshotOf(r *Registry, name string) (TeamSnapshotOut, bool) {
	r.mu.Lock()
	defer r.mu.Unlock()
	k := r.keyOfLocked(name)
	tid, ok := r.byKey[k]
	if !ok {
		return TeamSnapshotOut{}, false
	}
	t, ok := r.teams[tid]
	if !ok {
		return TeamSnapshotOut{}, false
	}
	return TeamSnapshotOut{ID: t.ID, Name: t.Name, Assign: t.Assign, Leader: t.Leader, Members: t.Members}, true
}

// TeamSnapshotOut mirrors cluster.TeamSnapshot for wire delivery.
type TeamSnapshotOut struct {
	ID      uint32
	Name    string
	Assign  int
	Leader  string
	Members []Profile
}

// Spaces returns the distinct spaces occupied by team members.
func (t Team) Spaces() []uint32 {
	seen := map[uint32]bool{}
	var out []uint32
	for _, m := range t.Members {
		if !seen[m.Space] {
			seen[m.Space] = true
			out = append(out, m.Space)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i] < out[j] })
	return out
}

// hasKey reports whether a member key is in the team.
func (t Team) hasKey(key string) bool {
	k := strings.ToLower(key)
	for _, m := range t.Members {
		if strings.ToLower(m.Name) == k {
			return true
		}
	}
	return false
}

// Team_hasKey is the free-function form recovered from symbols.
func Team_hasKey(t Team, key string) bool { return t.hasKey(key) }

func dedupSpaces(spaces []uint32) []uint32 {
	seen := map[uint32]bool{}
	var out []uint32
	for _, s := range spaces {
		if !seen[s] {
			seen[s] = true
			out = append(out, s)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i] < out[j] })
	return out
}
