// obs-l1 (task-518cfe28): startup manifest — one structured JSON line per
// service start, fixed key set, deterministic values. LOG ONLY: nothing here
// touches wire bytes, the store, or the golden assets. Sensitive values have
// no input channel: callers pass ids and file contents; the line carries
// digests only.
package obs

import (
	"bytes"
	"crypto/sha256"
	"encoding/hex"
	"encoding/json"
	"fmt"
	"io"
	"os"
	"path/filepath"
	"runtime/debug"
	"sort"

	"tx2/internal/logg"
)

// buildID is overridable at link time (-ldflags "-X tx2/internal/obs.buildID=…");
// empty falls back to a deterministic digest of the VCS identity.
var buildID string

// BuildCommit/BuildDirty are stamped at link time (-ldflags
// "-X tx2/internal/obs.BuildCommit=<sha12> -X tx2/internal/obs.BuildDirty=true|false").
// buildvcs can't stamp here: git worktrees have a .git file, not a .git dir,
// so the build script supplies the VCS identity instead. Empty values fall
// back to debug.ReadBuildInfo() vcs settings.
var (
	BuildCommit string
	BuildDirty  string
)

// Input carries everything the builder needs; paths are resolved by the
// caller (svclib) so the builder stays testable and cwd-independent.
type Input struct {
	Service       string
	StoreBackend  string   // "remotedb" | "sqlite" | "none" ("" → "none")
	SchemaContent string   // digest only; the raw SQL never reaches the line
	ConfFiles     []string // small config files (cluster.ini, ports.xml)
	DBFile        string   // big file: sampled digest (head+tail+size)
	WireDir       string   // data/wire: per-file digest, big files sampled
}

// Manifest: key order = struct order = the stable line format.
type Manifest struct {
	RunID                string `json:"run_id"`
	BuildID              string `json:"build_id"`
	GitCommit            string `json:"git_commit"`
	DirtyState           string `json:"dirty_state"`
	ServiceName          string `json:"service_name"`
	InstanceID           string `json:"instance_id"`
	ConfigDigest         string `json:"config_digest"`
	ProtocolDigest       string `json:"protocol_digest"`
	DataRevision         string `json:"data_revision"`
	StoreBackend         string `json:"store_backend"`
	Schema               string `json:"schema"`
	WireGateEnabled      bool   `json:"wire_gate_enabled"`
	WireGateRulesVersion string `json:"wire_gate_rules_version"`
}

// Build fills the manifest. Startup cost is bounded: small files are hashed
// whole, the DB and the ~6MB shape library only contribute head+tail+size.
func Build(in Input) *Manifest {
	m := &Manifest{
		RunID:          envOr("TW2_RUN_ID", "unknown"),
		BuildID:        buildIDOrFallback(),
		GitCommit:      vcsRev(),
		DirtyState:     vcsDirty(),
		ServiceName:    in.Service,
		InstanceID:     instanceID(),
		ConfigDigest:   digestFiles(in.ConfFiles),
		ProtocolDigest: digestWireDir(in.WireDir),
		DataRevision:   sampledDigest(in.DBFile, 12),
		StoreBackend:   orNone(in.StoreBackend),
		Schema:         schemaTag(in.SchemaContent),
	}
	shapes := filepath.Join(in.WireDir, "golden_shapes.json")
	if st, err := os.Stat(shapes); err == nil && !st.IsDir() {
		m.WireGateEnabled = true
		m.WireGateRulesVersion = sampledDigest(shapes, 8)
	} else {
		m.WireGateRulesVersion = "none"
	}
	return m
}

// JSON renders the single manifest line payload (compact, fixed key order).
func (m *Manifest) JSON() string {
	b, _ := json.Marshal(m)
	return string(b)
}

// Emit logs the one startup manifest line.
func Emit(lg *logg.Logger, in Input) {
	if lg == nil {
		return
	}
	lg.Infof("manifest %s", Build(in).JSON())
}

func envOr(key, def string) string {
	if v := os.Getenv(key); v != "" {
		return v
	}
	return def
}

func orNone(v string) string {
	if v == "" {
		return "none"
	}
	return v
}

func buildIDOrFallback() string {
	if buildID != "" {
		return buildID
	}
	h := sha256.Sum256([]byte(vcsRev() + "|" + vcsDirty()))
	return hex.EncodeToString(h[:6])
}

func vcsRev() string {
	rev, _ := vcsInfo()
	return rev
}

func vcsDirty() string {
	_, dirty := vcsInfo()
	return dirty
}

func vcsInfo() (rev, dirty string) {
	rev, dirty = "unknown", "unknown"
	if BuildCommit != "" {
		rev = BuildCommit
		if BuildDirty != "" {
			dirty = BuildDirty
		}
		return rev, dirty
	}
	if bi, ok := debug.ReadBuildInfo(); ok {
		for _, kv := range bi.Settings {
			switch kv.Key {
			case "vcs.revision":
				rev = kv.Value
			case "vcs.modified":
				dirty = kv.Value
			}
		}
	}
	return rev, dirty
}

func instanceID() string {
	if v := os.Getenv("TW2_INSTANCE_ID"); v != "" {
		return v
	}
	h, err := os.Hostname()
	if err != nil {
		h = "host"
	}
	return fmt.Sprintf("%s-%d", h, os.Getpid())
}

func schemaTag(content string) string {
	if content == "" {
		return "none"
	}
	h := sha256.Sum256([]byte(content))
	return hex.EncodeToString(h[:6])
}

// digestFiles hashes basename+sampled-content of the given config files
// (sorted for determinism); missing files are skipped; none present → "none".
func digestFiles(paths []string) string {
	sorted := append([]string(nil), paths...)
	sort.Strings(sorted)
	h := sha256.New()
	n := 0
	for _, p := range sorted {
		b, ok := sampledContent(p)
		if !ok {
			continue
		}
		n++
		h.Write([]byte(filepath.Base(p)))
		h.Write([]byte{0})
		h.Write(b)
	}
	if n == 0 {
		return "none"
	}
	return hex.EncodeToString(h.Sum(nil)[:6])
}

// digestWireDir hashes every *.json in dir (sorted by name, name included in
// the digest); big files contribute head+tail only so the ~6MB shape library
// stays off the startup path. Empty/missing dir → "none".
func digestWireDir(dir string) string {
	entries, err := os.ReadDir(dir)
	if err != nil {
		return "none"
	}
	names := []string{}
	for _, e := range entries {
		if !e.IsDir() && filepath.Ext(e.Name()) == ".json" {
			names = append(names, e.Name())
		}
	}
	sort.Strings(names)
	h := sha256.New()
	n := 0
	for _, name := range names {
		b, ok := sampledContent(filepath.Join(dir, name))
		if !ok {
			continue
		}
		n++
		h.Write([]byte(name))
		h.Write([]byte{0})
		h.Write(b)
	}
	if n == 0 {
		return "none"
	}
	return hex.EncodeToString(h.Sum(nil)[:6])
}

// sampledContent returns size + head + tail bytes (4096 each) — a stable
// identity for big files without reading them whole at startup; ok=false
// when the file cannot be read.
func sampledContent(path string) ([]byte, bool) {
	st, err := os.Stat(path)
	if err != nil || st.IsDir() {
		return nil, false
	}
	const sample = 4096
	f, err := os.Open(path)
	if err != nil {
		return nil, false
	}
	defer f.Close()
	var buf bytes.Buffer
	fmt.Fprintf(&buf, "%d\x00", st.Size())
	head := make([]byte, sample)
	n, _ := io.ReadFull(f, head)
	buf.Write(head[:n])
	if st.Size() > int64(sample) {
		tail := make([]byte, sample)
		m, err := f.ReadAt(tail, st.Size()-int64(sample))
		if err == nil || err == io.EOF {
			buf.Write(tail[:m])
		}
	}
	return buf.Bytes(), true
}

// sampledDigest: hex sha256 prefix over sampledContent; missing → "none".
func sampledDigest(path string, n int) string {
	b, ok := sampledContent(path)
	if !ok {
		return "none"
	}
	h := sha256.Sum256(b)
	return hex.EncodeToString(h[:n/2])
}
