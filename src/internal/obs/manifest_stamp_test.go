package obs

import "testing"

// Lane 82 version-stamp-build: a link-time stamp must win over
// debug.ReadBuildInfo() (which reports no vcs settings in git worktrees),
// and empty vars must fall back cleanly.
func TestVCSInfoLdflagsOverride(t *testing.T) {
	origC, origD := BuildCommit, BuildDirty
	defer func() { BuildCommit, BuildDirty = origC, origD }()

	BuildCommit, BuildDirty = "b82a238ab123", "true"
	rev, dirty := vcsInfo()
	if rev != "b82a238ab123" || dirty != "true" {
		t.Fatalf("ldflags stamp not applied: rev=%q dirty=%q", rev, dirty)
	}

	BuildCommit, BuildDirty = "", ""
	rev, dirty = vcsInfo()
	if rev == "b82a238ab123" || dirty == "" {
		t.Fatalf("override leaked after unset: rev=%q dirty=%q", rev, dirty)
	}
}
