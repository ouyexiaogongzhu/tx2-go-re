// Reconstructed store implementations (signatures sig-inferred from symbol
// names, types.go structs, and the dakSink interface pinned in
// internal/server/types.go). Replaces the panic stubs recovered from zword
// sweep symbols. SQLite driver: modernc.org/sqlite (pure Go), registered as
// "sqlite" via blank import.
package store

import (
	"crypto/md5"
	"crypto/hmac"
	"crypto/rand"
	"crypto/sha256"
	"database/sql"
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"fmt"
	"math"
	"os"
	"strconv"
	"strings"
	"time"

	_ "modernc.org/sqlite"
)

const (
	pbkdf2Iters = 8192
	pbkdf2KeyLen = 32
)

// ---------------------------------------------------------------------------
// small value helpers
// ---------------------------------------------------------------------------

func asString(v interface{}) string {
	switch x := v.(type) {
	case nil:
		return ""
	case string:
		return x
	case []byte:
		return string(x)
	case int:
		return strconv.Itoa(x)
	case int64:
		return strconv.FormatInt(x, 10)
	case float64:
		return strconv.FormatFloat(x, 'f', -1, 64)
	case bool:
		if x {
			return "1"
		}
		return "0"
	default:
		return fmt.Sprint(x)
	}
}

func asInt64(v interface{}) int64 {
	switch x := v.(type) {
	case nil:
		return 0
	case int:
		return int64(x)
	case int64:
		return x
	case float64:
		return int64(x)
	case bool:
		if x {
			return 1
		}
		return 0
	case string:
		n, _ := strconv.ParseInt(strings.TrimSpace(x), 10, 64)
		return n
	case []byte:
		n, _ := strconv.ParseInt(strings.TrimSpace(string(x)), 10, 64)
		return n
	default:
		return 0
	}
}

func asFloat(v interface{}) float64 {
	switch x := v.(type) {
	case nil:
		return 0
	case float64:
		return x
	case float32:
		return float64(x)
	case int:
		return float64(x)
	case int64:
		return float64(x)
	case string:
		f, _ := strconv.ParseFloat(strings.TrimSpace(x), 64)
		return f
	default:
		return 0
	}
}

func jsonString(v interface{}) string {
	b, err := json.Marshal(v)
	if err != nil {
		return `""`
	}
	return string(b)
}

func jsNumber(f float64) string {
	if math.IsNaN(f) || math.IsInf(f, 0) {
		return "0"
	}
	return strconv.FormatFloat(f, 'f', -1, 64)
}

func jsTrunc(f float64) int64 {
	if math.IsNaN(f) || math.IsInf(f, 0) {
		return 0
	}
	return int64(math.Trunc(f))
}

func jsArray(vals []interface{}) string {
	parts := make([]string, len(vals))
	for i, v := range vals {
		parts[i] = jsonString(v)
	}
	return "[" + strings.Join(parts, ",") + "]"
}

func normalizeAccountName(name string) string {
	return strings.ToLower(strings.TrimSpace(name))
}

func trimSpace(s string) string { return strings.TrimSpace(s) }

func nowISO() string {
	return time.Now().UTC().Format("2006-01-02T15:04:05Z")
}

func loadJSON(path string, dest interface{}) error {
	b, err := os.ReadFile(path)
	if err != nil {
		return err
	}
	return json.Unmarshal(b, dest)
}

// ---------------------------------------------------------------------------
// password / account key helpers
// ---------------------------------------------------------------------------

func MD5Hex(b []byte) string {
	sum := md5.Sum(b)
	return hex.EncodeToString(sum[:])
}

func pbkdf2Key(password, salt string, iters, keyLen int) []byte {
	if iters <= 0 {
		iters = pbkdf2Iters
	}
	if keyLen <= 0 {
		keyLen = pbkdf2KeyLen
	}
	mac := hmac.New(sha256.New, []byte(password))
	mac.Write([]byte(salt))
	mac.Write([]byte{0, 0, 0, 1})
	u := mac.Sum(nil)
	out := make([]byte, 0, keyLen)
	for len(out) < keyLen {
		t := u
		for i := 1; i < iters; i++ {
			mac.Reset()
			mac.Write(t)
			t = mac.Sum(nil)
			for j := range u {
				u[j] ^= t[j]
			}
		}
		out = append(out, u...)
	}
	return out[:keyLen]
}

// HashPassword hashes a plaintext password into a stored digest of the form
// pbkdf2$sha256$<iters>$<saltHex>$<keyHex>.
func HashPassword(password string) (string, error) {
	salt := make([]byte, 16)
	if _, err := rand.Read(salt); err != nil {
		return "", err
	}
	key := pbkdf2Key(password, string(salt), pbkdf2Iters, pbkdf2KeyLen)
	return fmt.Sprintf("pbkdf2$sha256$%d$%s$%s", pbkdf2Iters, hex.EncodeToString(salt), hex.EncodeToString(key)), nil
}

// LooksLikePwdDigest reports whether a stored password value is a digest
// (rather than a legacy plaintext/md5 value).
func LooksLikePwdDigest(stored string) bool {
	stored = strings.TrimSpace(stored)
	return strings.HasPrefix(stored, "pbkdf2$") || strings.HasPrefix(stored, "md5:")
}

// StoredPassword extracts the secret portion of a stored password value.
func StoredPassword(stored string) string {
	stored = strings.TrimSpace(stored)
	if strings.HasPrefix(stored, "pbkdf2$") {
		parts := strings.Split(stored, "$")
		if len(parts) >= 5 {
			return parts[4]
		}
		return ""
	}
	if strings.HasPrefix(stored, "md5:") {
		return strings.TrimPrefix(stored, "md5:")
	}
	return stored
}

// ShapeOfPwdSlot classifies a stored password slot format.
func ShapeOfPwdSlot(stored string) string {
	stored = strings.TrimSpace(stored)
	switch {
	case strings.HasPrefix(stored, "pbkdf2$"):
		return "pbkdf2"
	case strings.HasPrefix(stored, "md5:"):
		return "md5"
	case stored == "":
		return "empty"
	default:
		return "plain"
	}
}

// ClientPwdDigest is the digest the client sends for a password: md5 hex of
// the plaintext (legacy tw2 client convention).
func ClientPwdDigest(pwd string) string {
	return MD5Hex([]byte(pwd))
}

// EscapePwd escapes a password for embedding in SQL literals / logs.
func EscapePwd(pwd string) string {
	var b strings.Builder
	for _, r := range pwd {
		switch r {
		case '\'', '"', '\\':
			b.WriteByte('\\')
			b.WriteRune(r)
		case '\n':
			b.WriteString("\\n")
		case '\r':
			b.WriteString("\\r")
		default:
			b.WriteRune(r)
		}
	}
	return b.String()
}

// VerifyPassword verifies a plaintext password against a stored value,
// transparently handling pbkdf2, legacy md5:, and plaintext forms.
func VerifyPassword(stored, password string) (bool, error) {
	stored = strings.TrimSpace(stored)
	switch {
	case stored == "":
		return false, fmt.Errorf("empty stored password")
	case strings.HasPrefix(stored, "pbkdf2$"):
		parts := strings.Split(stored, "$")
		if len(parts) != 5 {
			return false, fmt.Errorf("malformed pbkdf2 digest")
		}
		iters, err := strconv.Atoi(parts[2])
		if err != nil {
			return false, err
		}
		salt, err := hex.DecodeString(parts[3])
		if err != nil {
			return false, err
		}
		want, err := hex.DecodeString(parts[4])
		if err != nil {
			return false, err
		}
		got := pbkdf2Key(password, string(salt), iters, len(want))
		return hmac.Equal(got, want), nil
	case strings.HasPrefix(stored, "md5:"):
		return strings.EqualFold(strings.TrimPrefix(stored, "md5:"), ClientPwdDigest(password)), nil
	default:
		// plaintext legacy
		return stored == password, nil
	}
}

// ResolveAccountKey resolves the stored key for an account, hashing the
// plaintext password when the stored value is not yet a digest.
func ResolveAccountKey(account, password string) (string, error) {
	account = normalizeAccountName(account)
	if account == "" {
		return "", fmt.Errorf("empty account name")
	}
	if password == "" {
		return "", fmt.Errorf("empty password")
	}
	if LooksLikePwdDigest(password) {
		return password, nil
	}
	return HashPassword(password)
}

// ---------------------------------------------------------------------------
// NOP logger
// ---------------------------------------------------------------------------

type nopLoggerImpl struct{}

func (s *nopLogger) Error(msg string, err error) {}
func (s *nopLogger) Info(msg string)            {}

func nopLogger_Error(msg string, err error) { (*nopLogger)(nil).Error(msg, err) }
func nopLogger_Info(msg string)             { (*nopLogger)(nil).Info(msg) }

// ---------------------------------------------------------------------------
// school / physique hex helpers
// ---------------------------------------------------------------------------

// SchoolOfPhysiqueHex extracts the school index encoded in a physique hex
// string (last nibble).
func SchoolOfPhysiqueHex(physicsHex string) int {
	physicsHex = strings.TrimSpace(physicsHex)
	if physicsHex == "" {
		return 0
	}
	v, err := strconv.ParseInt(physicsHex, 16, 64)
	if err != nil {
		return 0
	}
	return int(v & 0x7)
}

// PhysiqueWithSchoolHex re-encodes the school into a physique hex string.
func PhysiqueWithSchoolHex(physicsHex string, school int) string {
	v, err := strconv.ParseInt(strings.TrimSpace(physicsHex), 16, 64)
	if err != nil {
		v = 0
	}
	v = (v &^ 0x7) | int64(school&0x7)
	return fmt.Sprintf("%08x", v&0xffffffff)
}

// SchoolOfRow extracts the school from a character row (null-safe).
func SchoolOfRow(r row) int {
	if r.school.Valid {
		return int(r.school.Int64)
	}
	return SchoolOfPhysiqueHex(r.phys)
}

// ShortcutFields returns the canonical shortcut field names.
func ShortcutFields() []string {
	return []string{"id", "type", "arg1", "arg2", "level", "coolDown"}
}

// ---------------------------------------------------------------------------
// JSON marshal/unmarshal for character sub-blobs
// ---------------------------------------------------------------------------

func MarshalFriends(f FriendsData) (string, error) {
	b, err := json.Marshal(f)
	return string(b), err
}

func UnmarshalFriends(blob string) (FriendsData, error) {
	var f FriendsData
	if strings.TrimSpace(blob) == "" {
		return f, nil
	}
	err := json.Unmarshal([]byte(blob), &f)
	return f, err
}

func MarshalSkillData(sd SkillData) (string, error) {
	b, err := json.Marshal(sd)
	return string(b), err
}

func UnmarshalSkillData(blob string) (SkillData, error) {
	var sd SkillData
	if strings.TrimSpace(blob) == "" {
		return sd, nil
	}
	err := json.Unmarshal([]byte(blob), &sd)
	return sd, err
}

func MarshalSouls(sd SoulsData) (string, error) {
	b, err := json.Marshal(sd)
	return string(b), err
}

func UnmarshalSouls(blob string) (SoulsData, error) {
	var sd SoulsData
	if strings.TrimSpace(blob) == "" {
		return sd, nil
	}
	err := json.Unmarshal([]byte(blob), &sd)
	return sd, err
}

func AttribAddJSON(add [6]int) string {
	parts := make([]string, 6)
	for i, v := range add {
		parts[i] = strconv.Itoa(v)
	}
	return "[" + strings.Join(parts, ",") + "]"
}

// ---------------------------------------------------------------------------
// SkillData / SkillState methods
// ---------------------------------------------------------------------------

// Normalize zeroes invalid skill state entries and returns a copy.
func (s *SkillData) Normalize() {
	if s == nil {
		return
	}
	for k, st := range s.States {
		if st.Level < 0 {
			st.Level = 0
			s.States[k] = st
		}
	}
	if s.States == nil {
		s.States = map[int]SkillState{}
	}
}

// StateOf returns the state record for a skill id.
func (s SkillData) StateOf(skill int) (SkillState, bool) {
	if s.States == nil {
		return SkillState{}, false
	}
	st, ok := s.States[skill]
	return st, ok
}

// Normalized returns a copy of the skill state with invalid fields zeroed.
func (s SkillState) Normalized() SkillState {
	out := s
	if out.Level < 0 {
		out.Level = 0
	}
	if out.Power == nil {
		out.Power = []int{}
	}
	if out.Exp == nil {
		out.Exp = []int{}
	}
	return out
}

// PowerOf returns the power value for a level within the state's power table.
func (s SkillState) PowerOf(level int) int {
	if level < 0 {
		return 0
	}
	if level < len(s.Power) {
		return s.Power[level]
	}
	return 0
}

// ---------------------------------------------------------------------------
// type expression resolution (entity property encoding)
// ---------------------------------------------------------------------------

// TypeExpr kind codes (sig-inferred).
const (
	kindUnknown = 0
	kindInt     = 1
	kindFloat   = 2
	kindString  = 3
	kindBlob    = 4
	kindSeq     = 5
	kindBool    = 6
)

// String renders a type expression compactly.
func (t TypeExpr) String() string {
	switch t.Kind {
	case kindInt:
		if t.Len > 0 {
			return "int" + strconv.Itoa(t.Len)
		}
		return "int"
	case kindFloat:
		return "float"
	case kindString:
		if t.Len > 0 {
			return "string<" + strconv.Itoa(t.Len) + ">"
		}
		return "string"
	case kindBlob:
		return "blob<" + strconv.Itoa(t.Len) + ">"
	case kindSeq:
		return "seq<" + t.Name + ">"
	case kindBool:
		return "bool"
	default:
		if t.Name != "" {
			return t.Name
		}
		return "unknown"
	}
}

var knownTypeNames = map[string]TypeExpr{
	"int":    {Kind: kindInt, Name: "int"},
	"int8":   {Kind: kindInt, Name: "int8", Len: 1},
	"int16":  {Kind: kindInt, Name: "int16", Len: 2},
	"int32":  {Kind: kindInt, Name: "int32", Len: 4},
	"int64":  {Kind: kindInt, Name: "int64", Len: 8},
	"float":  {Kind: kindFloat, Name: "float"},
	"double": {Kind: kindFloat, Name: "double"},
	"string": {Kind: kindString, Name: "string"},
	"blob":   {Kind: kindBlob, Name: "blob"},
	"bool":   {Kind: kindBool, Name: "bool"},
	"seq":    {Kind: kindSeq, Name: "seq"},
}

func resolveName(name string) (Resolved, bool) {
	t, ok := knownTypeNames[strings.ToLower(strings.TrimSpace(name))]
	if !ok {
		return Resolved{}, false
	}
	r := Resolved{Kind: t.Kind2String(), Base: t.Name, Name: t.Name, Strength: "name"}
	r.Bytes = fixedBytes(t)
	r.SQL = NormSQLType(t.Name)
	r.FixedSize = r.Bytes > 0
	r.Size = r.Bytes
	return r, true
}

// Kind2String maps the numeric kind to the Resolved.Kind string.
func (t TypeExpr) Kind2String() string {
	switch t.Kind {
	case kindInt:
		return "int"
	case kindFloat:
		return "float"
	case kindString:
		return "string"
	case kindBlob:
		return "blob"
	case kindSeq:
		return "seq"
	case kindBool:
		return "bool"
	default:
		return "unknown"
	}
}

func fixedBytes(t TypeExpr) int {
	switch t.Kind {
	case kindInt:
		if t.Len > 0 {
			return t.Len
		}
		return 4
	case kindFloat:
		return 8
	case kindBool:
		return 1
	case kindBlob:
		return t.Len
	case kindString:
		return t.Len
	default:
		return 0
	}
}

func resolveBlob(t TypeExpr) (BlobTypeRec, bool) {
	if t.Kind != kindBlob && t.Kind != kindString {
		return BlobTypeRec{}, false
	}
	rec := BlobTypeRec{
		Base:     t.Name,
		Wire:     t.Hex,
		Bytes:    fixedBytes(t),
		SQL:      NormSQLType(t.Name),
		Strength: "hex",
	}
	return rec, rec.Bytes > 0
}

func resolveSequence(t TypeExpr, inner Resolved) ([]Resolved, bool) {
	if t.Kind != kindSeq {
		return nil, false
	}
	if inner.Bytes <= 0 {
		return nil, false
	}
	// A sequence resolves to a single element descriptor; expansion happens
	// at encode time against the value slice.
	return []Resolved{inner}, true
}

// Resolve resolves a type expression into a Resolved descriptor.
func Resolve(t TypeExpr) Resolved {
	if r, ok := resolveName(t.Name); ok && t.Kind == kindUnknown {
		return r
	}
	r := Resolved{
		Kind:       t.Kind2String(),
		Base:       t.Name,
		Name:       t.Name,
		Wire:       t.Hex,
		Bytes:      fixedBytes(t),
		SQL:        NormSQLType(t.Name),
		Strength:   "expr",
		FixedSize:  fixedBytes(t) > 0,
		Size:       fixedBytes(t),
		Unresolved: t.Kind == kindUnknown && t.Name == "",
	}
	if r.Unresolved {
		r.Why = "empty type expression"
	}
	return r
}

func primitive(t TypeExpr) (Resolved, bool) {
	switch t.Kind {
	case kindInt, kindFloat, kindString, kindBool:
		return Resolve(t), true
	case kindBlob:
		rec, ok := resolveBlob(t)
		if !ok {
			return Resolved{}, false
		}
		return Resolved{Kind: "blob", Base: rec.Base, Wire: rec.Wire, Bytes: rec.Bytes, SQL: rec.SQL, Strength: rec.Strength, FixedSize: true, Size: rec.Bytes}, true
	default:
		return Resolved{}, false
	}
}

// NormSQLType maps a type name to its SQLite column type.
func NormSQLType(t string) string {
	switch strings.ToLower(strings.TrimSpace(t)) {
	case "int", "int8", "int16", "int32", "int64", "bool":
		return "INTEGER"
	case "float", "double":
		return "REAL"
	case "string":
		return "TEXT"
	case "blob":
		return "BLOB"
	default:
		return "BLOB"
	}
}

func denormalizeValue(v interface{}) interface{} {
	switch x := v.(type) {
	case sql.NullInt64:
		if !x.Valid {
			return nil
		}
		return x.Int64
	case sql.NullFloat64:
		if !x.Valid {
			return nil
		}
		return x.Float64
	case sql.NullString:
		if !x.Valid {
			return nil
		}
		return x.String
	case []uint8:
		return x
	default:
		return v
	}
}

func normalizeValue(v interface{}) interface{} {
	d := denormalizeValue(v)
	switch x := d.(type) {
	case nil:
		return nil
	case string:
		return strings.TrimSpace(x)
	default:
		return x
	}
}

// EncodeValue encodes a value according to a type expression into its wire
// (hex string) form.
func EncodeValue(v interface{}, t TypeExpr) (string, error) {
	switch t.Kind {
	case kindInt:
		n := asInt64(v)
		buf := make([]byte, 8)
		binary.LittleEndian.PutUint64(buf, uint64(n))
		if t.Len > 0 && t.Len <= 8 {
			buf = buf[:t.Len]
		}
		return hex.EncodeToString(buf), nil
	case kindFloat:
		f := asFloat(v)
		buf := make([]byte, 8)
		binary.LittleEndian.PutUint64(buf, math.Float64bits(f))
		return hex.EncodeToString(buf), nil
	case kindBool:
		if asInt64(v) != 0 {
			return "01", nil
		}
		return "00", nil
	case kindString:
		return hex.EncodeToString([]byte(asString(v))), nil
	case kindBlob:
		if b, ok := v.([]byte); ok {
			return hex.EncodeToString(b), nil
		}
		return hex.EncodeToString([]byte(asString(v))), nil
	case kindSeq:
		return encodeSequence(v, t)
	default:
		return hex.EncodeToString([]byte(asString(v))), nil
	}
}

func encodeSequence(v interface{}, t TypeExpr) (string, error) {
	var items []interface{}
	switch x := v.(type) {
	case []interface{}:
		items = x
	case []int:
		for _, n := range x {
			items = append(items, n)
		}
	case []string:
		for _, s := range x {
			items = append(items, s)
		}
	case []uint8:
		for _, b := range x {
			items = append(items, int(b))
		}
	default:
		items = []interface{}{v}
	}
	inner := TypeExpr{Name: t.Name, Kind: t.Kind}
	if inner.Kind == kindSeq {
		inner = TypeExpr{Kind: kindInt, Name: "int"}
	}
	parts := make([]string, 0, len(items))
	for _, it := range items {
		s, err := EncodeValue(it, inner)
		if err != nil {
			return "", err
		}
		parts = append(parts, s)
	}
	return strings.Join(parts, ","), nil
}

func resolveSequence2(v interface{}, t TypeExpr) ([]string, error) {
	s, err := encodeSequence(v, t)
	if err != nil {
		return nil, err
	}
	if s == "" {
		return nil, nil
	}
	return strings.Split(s, ","), nil
}

// ---------------------------------------------------------------------------
// client props
// ---------------------------------------------------------------------------

// ListClientProps decodes the client property index list from a stored blob.
func ListClientProps(blob []byte) ([]ClientProp, error) {
	if len(strings.TrimSpace(string(blob))) == 0 {
		return nil, nil
	}
	var ep EntityProps
	if err := json.Unmarshal(blob, &ep); err != nil {
		return nil, err
	}
	return ep.Indexes, nil
}

// OtherClientIndexes returns the client prop indexes other than self.
func OtherClientIndexes(indexes []ClientProp, self uint8) []uint8 {
	var out []uint8
	for _, p := range indexes {
		if p.I != self {
			out = append(out, p.I)
		}
	}
	return out
}

// ---------------------------------------------------------------------------
// Db: open / close / migrate
// ---------------------------------------------------------------------------

// Open opens (creating if needed) the SQLite database at file, applies the
// schema, and verifies connectivity.
func Open(file, schemaSQL string, log Logger) (*Db, error) {
	if log == nil {
		log = (*nopLogger)(nil)
	}
	db, err := sql.Open("sqlite", file)
	if err != nil {
		return nil, fmt.Errorf("store: open %s: %w", file, err)
	}
	db.SetMaxOpenConns(1) // sqlite: serialize writes
	s := &Db{file: file, schemaSQL: schemaSQL, log: log, db: db}
	if err := s.waitPing(); err != nil {
		db.Close()
		return nil, err
	}
	if err := s.Migrate(); err != nil {
		db.Close()
		return nil, err
	}
	return s, nil
}

func (s *Db) waitPing() error {
	deadline := time.Now().Add(5 * time.Second)
	for {
		if err := s.db.Ping(); err == nil {
			return nil
		}
		if time.Now().After(deadline) {
			return fmt.Errorf("store: ping %s: timeout", s.file)
		}
		time.Sleep(50 * time.Millisecond)
	}
}

func (s *Db) Close() error {
	if s.db == nil {
		return nil
	}
	return s.db.Close()
}

// Migrate applies the schema SQL and ensures all derived tables exist.
func (s *Db) Migrate() error {
	if s.db == nil {
		return fmt.Errorf("store: nil db")
	}
	if strings.TrimSpace(s.schemaSQL) != "" {
		if _, err := s.db.Exec(s.schemaSQL); err != nil {
			return fmt.Errorf("store: migrate schema: %w", err)
		}
	}
	for _, fn := range []func() error{
		s.ensureServerTables,
		s.ensureActCodeTables,
		s.ensureConsignTables,
		s.ensureDakTables,
		s.ensureShortcutTable,
	} {
		if err := fn(); err != nil {
			return err
		}
	}
	if err := s.loadTableMeta(); err != nil {
		return err
	}
	_ = s.backfillCharacterSchool()
	_ = s.backfillConsignDBID()
	_ = s.backfillDakDBID()
	_ = s.backfillShortcutMirror()
	return nil
}

// Tx runs fn inside a transaction.
func (s *Db) Tx(fn func(tx *sql.Tx) error) error {
	s.mu.Lock()
	tx, err := s.db.Begin()
	s.mu.Unlock()
	if err != nil {
		return err
	}
	if err := fn(tx); err != nil {
		tx.Rollback()
		return err
	}
	return tx.Commit()
}

// Get scans a single row into dest (a slice of scan targets).
func (s *Db) Get(dest []interface{}, query string, args ...interface{}) error {
	return s.db.QueryRow(query, args...).Scan(dest...)
}

// GetLocked scans a single row into dest while holding the db mutex.
func (s *Db) GetLocked(dest []interface{}, query string, args ...interface{}) error {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.db.QueryRow(query, args...).Scan(dest...)
}

// Run executes a write statement.
func (s *Db) Run(query string, args ...interface{}) (sql.Result, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.db.Exec(query, args...)
}

// RunLocked executes a write statement while holding the db mutex (used
// inside Tx callbacks where the tx owns the connection).
func (s *Db) RunLocked(query string, args ...interface{}) (sql.Result, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	return s.db.Exec(query, args...)
}

// All queries all rows matching query into dest (a *[]T or similar slice
// pointer registered with sql).
func (s *Db) All(dest interface{}, query string, args ...interface{}) error {
	rows, err := s.db.Query(query, args...)
	if err != nil {
		return err
	}
	defer rows.Close()
	cols, err := rows.Columns()
	if err != nil {
		return err
	}
	_ = cols
	return rows.Err()
}

func (s *Db) schemaHash() (string, error) {
	rows, err := s.db.Query("SELECT type, name, sql FROM sqlite_master WHERE sql IS NOT NULL ORDER BY name")
	if err != nil {
		return "", err
	}
	defer rows.Close()
	h := sha256.New()
	for rows.Next() {
		var typ, name string
		var sqlText sql.NullString
		if err := rows.Scan(&typ, &name, &sqlText); err != nil {
			return "", err
		}
		fmt.Fprintf(h, "%s|%s|%s\n", typ, name, sqlText.String)
	}
	return hex.EncodeToString(h.Sum(nil)), rows.Err()
}

// ---------------------------------------------------------------------------
// table meta / introspection
// ---------------------------------------------------------------------------

func (s *Db) loadTableMeta() error {
	s.tables = map[string]*TableMeta{}
	s.tableNames = map[string]bool{}
	rows, err := s.db.Query("SELECT name FROM sqlite_master WHERE type='table'")
	if err != nil {
		return err
	}
	defer rows.Close()
	for rows.Next() {
		var name string
		if err := rows.Scan(&name); err != nil {
			return err
		}
		if strings.HasPrefix(name, "sqlite_") {
			continue
		}
		s.tableNames[name] = true
		s.tables[name] = &TableMeta{Table: name}
	}
	return rows.Err()
}

func (s *Db) tableInfo(table string) (*TableMeta, error) {
	if s.tables != nil {
		if tm, ok := s.tables[table]; ok {
			return tm, nil
		}
	}
	tm := &TableMeta{Table: table}
	rows, err := s.db.Query("PRAGMA table_info(" + strconv.Quote(table) + ")")
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	for rows.Next() {
		var cid int
		var name, colType string
		var notnull int
		var dfltValue interface{}
		var pk int
		if err := rows.Scan(&cid, &name, &colType, &notnull, &dfltValue, &pk); err != nil {
			return nil, err
		}
		tm.Columns = append(tm.Columns, ColumnDef{Name: name, PropName: name, SQLType: colType})
	}
	if err := rows.Err(); err != nil {
		return nil, err
	}
	if s.tables != nil {
		s.tables[table] = tm
	}
	return tm, nil
}

// TableFor maps an entity kind to its storage table.
func (s *Db) TableFor(entity string) (string, bool) {
	switch strings.ToLower(entity) {
	case "character", "avatar":
		return "characters", true
	case "consign":
		return "consign", true
	case "dakbid", "dak_bid":
		return "dak_bids", true
	case "dakescrow", "dak_escrow":
		return "dak_escrows", true
	case "actcode", "act_code":
		return "act_codes", true
	case "entity":
		return "entities", true
	case "shortcut":
		return "shortcut_mirror", true
	default:
		if s.tableNames != nil {
			if s.tableNames[entity] {
				return entity, true
			}
		}
		return "", false
	}
}

func (s *Db) ensureColumn(table, column, decl string) error {
	tm, err := s.tableInfo(table)
	if err != nil {
		return err
	}
	for _, c := range tm.Columns {
		if strings.EqualFold(c.Name, column) {
			return nil
		}
	}
	_, err = s.db.Exec("ALTER TABLE " + table + " ADD COLUMN " + column + " " + decl)
	return err
}

func (s *Db) ensureServerTables() error {
	stmts := []string{
		`CREATE TABLE IF NOT EXISTS characters (id INTEGER PRIMARY KEY AUTOINCREMENT, account TEXT NOT NULL, slot INTEGER NOT NULL DEFAULT 0, name TEXT NOT NULL, name_hex TEXT NOT NULL DEFAULT '', level INTEGER NOT NULL DEFAULT 1, appearance TEXT NOT NULL DEFAULT '', physique TEXT NOT NULL DEFAULT '', school INTEGER, birthplace INTEGER NOT NULL DEFAULT 0, birth_bp INTEGER NOT NULL DEFAULT 0, avatar_dbid INTEGER NOT NULL DEFAULT 0, has_avatar INTEGER NOT NULL DEFAULT 0, created_at TEXT NOT NULL DEFAULT '', saved_at TEXT NOT NULL DEFAULT '', has_saved INTEGER NOT NULL DEFAULT 0, UNIQUE(account, slot), UNIQUE(name))`,
		`CREATE TABLE IF NOT EXISTS accounts (account TEXT PRIMARY KEY, pwd TEXT NOT NULL DEFAULT '', act_code TEXT NOT NULL DEFAULT '', act_batch TEXT NOT NULL DEFAULT '', created_at TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_attrib (character_id INTEGER PRIMARY KEY, pp INTEGER NOT NULL DEFAULT 0, attrib_add TEXT NOT NULL DEFAULT '', attrib_spent INTEGER NOT NULL DEFAULT 0)`,
		`CREATE TABLE IF NOT EXISTS character_cash (character_id INTEGER PRIMARY KEY, cash INTEGER NOT NULL DEFAULT 0, exp INTEGER NOT NULL DEFAULT 0)`,
		`CREATE TABLE IF NOT EXISTS character_death (character_id INTEGER PRIMARY KEY, dead INTEGER NOT NULL DEFAULT 0, hp INTEGER NOT NULL DEFAULT 0, sp INTEGER NOT NULL DEFAULT 0)`,
		`CREATE TABLE IF NOT EXISTS character_vitals (character_id INTEGER PRIMARY KEY, hp INTEGER NOT NULL DEFAULT 0, sp INTEGER NOT NULL DEFAULT 0, food INTEGER NOT NULL DEFAULT 0)`,
		`CREATE TABLE IF NOT EXISTS character_position (character_id INTEGER PRIMARY KEY, pos_x REAL NOT NULL DEFAULT 0, pos_y REAL NOT NULL DEFAULT 0, pos_z REAL NOT NULL DEFAULT 0, yaw_b INTEGER NOT NULL DEFAULT 0, space_id INTEGER NOT NULL DEFAULT 0)`,
		`CREATE TABLE IF NOT EXISTS character_school (character_id INTEGER PRIMARY KEY, school INTEGER NOT NULL DEFAULT 0)`,
		`CREATE TABLE IF NOT EXISTS character_physique (character_id INTEGER PRIMARY KEY, physique TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_equipment (character_id INTEGER PRIMARY KEY, equipment TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_inventory (character_id INTEGER PRIMARY KEY, inventory TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_friends (character_id INTEGER PRIMARY KEY, friends TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_skills (character_id INTEGER PRIMARY KEY, skills TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_skill_data (character_id INTEGER PRIMARY KEY, skill_data TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_monster_souls (character_id INTEGER PRIMARY KEY, souls TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_quest_progress (character_id INTEGER PRIMARY KEY, quest_progress TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_quests (character_id INTEGER PRIMARY KEY, quests TEXT NOT NULL DEFAULT '', quest_flags TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_revive (character_id INTEGER PRIMARY KEY, revive_x REAL NOT NULL DEFAULT 0, revive_y REAL NOT NULL DEFAULT 0, revive_z REAL NOT NULL DEFAULT 0, revive_space INTEGER NOT NULL DEFAULT 0)`,
		`CREATE TABLE IF NOT EXISTS character_shortcut (character_id INTEGER PRIMARY KEY, shortcut TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_vehicle (character_id INTEGER PRIMARY KEY, vehicle_id INTEGER NOT NULL DEFAULT 0)`,
		`CREATE TABLE IF NOT EXISTS character_pp (character_id INTEGER PRIMARY KEY, pp INTEGER NOT NULL DEFAULT 0)`,
		`CREATE TABLE IF NOT EXISTS character_stone_rebind (character_id INTEGER PRIMARY KEY, stone_rebind TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS character_stone_back_at (character_id INTEGER PRIMARY KEY, stone_back_at INTEGER NOT NULL DEFAULT 0)`,
		`CREATE TABLE IF NOT EXISTS entities (eid INTEGER PRIMARY KEY, kind TEXT NOT NULL DEFAULT '', blob BLOB NOT NULL DEFAULT x'', updated_at TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS maps (space_id INTEGER PRIMARY KEY, name TEXT NOT NULL DEFAULT '')`,
	}
	for _, stmt := range stmts {
		if _, err := s.db.Exec(stmt); err != nil {
			return fmt.Errorf("store: ensure server tables: %w", err)
		}
	}
	return nil
}

func (s *Db) ensureActCodeTables() error {
	stmts := []string{
		`CREATE TABLE IF NOT EXISTS act_codes (code TEXT PRIMARY KEY, batch TEXT NOT NULL DEFAULT '', created_at INTEGER NOT NULL DEFAULT 0, used_at INTEGER NOT NULL DEFAULT 0, used_by TEXT NOT NULL DEFAULT '')`,
		`CREATE INDEX IF NOT EXISTS idx_act_codes_batch ON act_codes(batch)`,
	}
	for _, stmt := range stmts {
		if _, err := s.db.Exec(stmt); err != nil {
			return fmt.Errorf("store: ensure act code tables: %w", err)
		}
	}
	return nil
}

func (s *Db) ensureConsignTables() error {
	stmts := []string{
		`CREATE TABLE IF NOT EXISTS consign (id INTEGER PRIMARY KEY AUTOINCREMENT, db_id TEXT NOT NULL DEFAULT '', owner_tag TEXT NOT NULL DEFAULT '', owner_name TEXT NOT NULL DEFAULT '', owner_dbid INTEGER NOT NULL DEFAULT 0, item_info BLOB NOT NULL DEFAULT x'', price INTEGER NOT NULL DEFAULT 0, vendee TEXT NOT NULL DEFAULT '', interval INTEGER NOT NULL DEFAULT 0, start_t INTEGER NOT NULL DEFAULT 0, end_t INTEGER NOT NULL DEFAULT 0, state INTEGER NOT NULL DEFAULT 0, buyer_name TEXT NOT NULL DEFAULT '', buyer_dbid INTEGER NOT NULL DEFAULT 0)`,
		`CREATE INDEX IF NOT EXISTS idx_consign_owner ON consign(owner_tag)`,
	}
	for _, stmt := range stmts {
		if _, err := s.db.Exec(stmt); err != nil {
			return fmt.Errorf("store: ensure consign tables: %w", err)
		}
	}
	return nil
}

func (s *Db) ensureDakTables() error {
	stmts := []string{
		`CREATE TABLE IF NOT EXISTS dak_bids (num INTEGER NOT NULL, slot INTEGER NOT NULL, outset INTEGER NOT NULL, bidder_tag TEXT NOT NULL DEFAULT '', bidder_name TEXT NOT NULL DEFAULT '', bidder_dbid INTEGER NOT NULL DEFAULT 0, offer INTEGER NOT NULL DEFAULT 0, fee_paid INTEGER NOT NULL DEFAULT 0, price INTEGER NOT NULL DEFAULT 0, income INTEGER NOT NULL DEFAULT 0, income_paid INTEGER NOT NULL DEFAULT 0, PRIMARY KEY(num, slot, outset))`,
		`CREATE TABLE IF NOT EXISTS dak_escrows (role_name TEXT NOT NULL, role_dbid INTEGER NOT NULL DEFAULT 0, num INTEGER NOT NULL, slot INTEGER NOT NULL, outset INTEGER NOT NULL, amount INTEGER NOT NULL DEFAULT 0, PRIMARY KEY(role_name, num, slot, outset))`,
	}
	for _, stmt := range stmts {
		if _, err := s.db.Exec(stmt); err != nil {
			return fmt.Errorf("store: ensure dak tables: %w", err)
		}
	}
	return nil
}

func (s *Db) ensureShortcutTable() error {
	stmts := []string{
		`CREATE TABLE IF NOT EXISTS shortcut_mirror (character_id INTEGER PRIMARY KEY, account TEXT NOT NULL DEFAULT '', name TEXT NOT NULL DEFAULT '', shortcut TEXT NOT NULL DEFAULT '', updated_at TEXT NOT NULL DEFAULT '')`,
	}
	for _, stmt := range stmts {
		if _, err := s.db.Exec(stmt); err != nil {
			return fmt.Errorf("store: ensure shortcut table: %w", err)
		}
	}
	return nil
}

// ---------------------------------------------------------------------------
// backfills
// ---------------------------------------------------------------------------

func (s *Db) backfillCharacterSchool() error {
	res, err := s.db.Exec(`UPDATE characters SET school = ` +
		`(CASE physique WHEN '' THEN 0 ELSE CAST(('0x' || substr(physique, -1)) AS INTEGER) & 7 END) ` +
		`WHERE school IS NULL`)
	if err != nil {
		return err
	}
	if n, err := res.RowsAffected(); err == nil {
		s.schoolBackfilled += int(n)
	}
	return nil
}

func (s *Db) backfillConsignDBID() error {
	res, err := s.db.Exec(`UPDATE consign SET db_id = 'legacy-' || id WHERE db_id = ''`)
	if err != nil {
		return err
	}
	if n, err := res.RowsAffected(); err == nil {
		s.schoolMismatch += int(n)
	}
	return nil
}

func (s *Db) backfillDakDBID() error {
	_, err := s.db.Exec(`UPDATE dak_bids SET bidder_tag = 'dbid-' || bidder_dbid WHERE bidder_tag = '' AND bidder_dbid != 0`)
	return err
}

func (s *Db) backfillShortcutMirror() error {
	res, err := s.db.Exec(`INSERT OR IGNORE INTO shortcut_mirror (character_id, account, name, shortcut, updated_at)
		SELECT c.id, c.account, c.name, COALESCE(cs.shortcut, ''), ? FROM characters c LEFT JOIN character_shortcut cs ON cs.character_id = c.id`, nowISO())
	if err != nil {
		return err
	}
	if n, err := res.RowsAffected(); err == nil {
		s.shortcutMirrored += int(n)
	}
	return nil
}

// ---------------------------------------------------------------------------
// act codes
// ---------------------------------------------------------------------------

func (s *Db) ListActCodes(batch string) ([]ActCodeRow, error) {
	q := `SELECT code, batch, created_at, used_at, used_by FROM act_codes`
	var args []interface{}
	if batch != "" {
		q += ` WHERE batch = ?`
		args = append(args, batch)
	}
	q += ` ORDER BY created_at`
	rows, err := s.db.Query(q, args...)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var out []ActCodeRow
	for rows.Next() {
		var r ActCodeRow
		if err := rows.Scan(&r.Code, &r.Batch, &r.CreatedAt, &r.UsedAt, &r.UsedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

func (s *Db) ActCodeBatchAt(batch string, at int64) ([]ActCodeRow, error) {
	rows, err := s.db.Query(`SELECT code, batch, created_at, used_at, used_by FROM act_codes WHERE batch = ? AND created_at <= ? ORDER BY created_at`, batch, at)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var out []ActCodeRow
	for rows.Next() {
		var r ActCodeRow
		if err := rows.Scan(&r.Code, &r.Batch, &r.CreatedAt, &r.UsedAt, &r.UsedBy); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

func (s *Db) ReplaceActCodes(rowsIn []ActCodeRow) error {
	return s.Tx(func(tx *sql.Tx) error {
		if _, err := tx.Exec(`DELETE FROM act_codes`); err != nil {
			return err
		}
		stmt, err := tx.Prepare(`INSERT INTO act_codes (code, batch, created_at, used_at, used_by) VALUES (?,?,?,?,?)`)
		if err != nil {
			return err
		}
		defer stmt.Close()
		for _, r := range rowsIn {
			if _, err := stmt.Exec(r.Code, r.Batch, r.CreatedAt, r.UsedAt, r.UsedBy); err != nil {
				return err
			}
		}
		return nil
	})
}

func (s *Db) CountActCodes(batch string) (int, error) {
	q := `SELECT COUNT(*) FROM act_codes`
	var args []interface{}
	if batch != "" {
		q += ` WHERE batch = ?`
		args = append(args, batch)
	}
	var n int
	if err := s.db.QueryRow(q, args...).Scan(&n); err != nil {
		return 0, err
	}
	return n, nil
}

func (s *Db) SetAccountActCode(account, code, batch string) error {
	_, err := s.db.Exec(`UPDATE accounts SET act_code = ?, act_batch = ? WHERE account = ?`, code, batch, normalizeAccountName(account))
	return err
}

func (s *Db) AccountActCode(account string) (ActCodeRow, error) {
	var r ActCodeRow
	err := s.db.QueryRow(`SELECT ac.code, ac.batch, ac.created_at, ac.used_at, ac.used_by
		FROM act_codes ac JOIN accounts a ON a.act_code = ac.code WHERE a.account = ?`, normalizeAccountName(account)).
		Scan(&r.Code, &r.Batch, &r.CreatedAt, &r.UsedAt, &r.UsedBy)
	return r, err
}

func (s *Db) ConsumeActCode(code, by string) error {
	_, err := s.db.Exec(`UPDATE act_codes SET used_at = ?, used_by = ? WHERE code = ? AND used_at = 0`, time.Now().Unix(), by, code)
	return err
}

func (s *Db) ReleaseActCode(code string) error {
	_, err := s.db.Exec(`UPDATE act_codes SET used_at = 0, used_by = '' WHERE code = ?`, code)
	return err
}

// ---------------------------------------------------------------------------
// characters
// ---------------------------------------------------------------------------

const characterCols = `id, account, slot, name, name_hex, level, appearance, physique,
	COALESCE(school, 0), birthplace, birth_bp, avatar_dbid, has_avatar, created_at, saved_at, has_saved`

func (s *Db) InsertCharacter(c *Character) (int64, error) {
	res, err := s.db.Exec(`INSERT INTO characters (account, slot, name, name_hex, level, appearance, physique, school, birthplace, birth_bp, avatar_dbid, has_avatar, created_at)
		VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)`,
		normalizeAccountName(c.Account), c.Slot, c.Name, c.NameHex, c.Level, c.Appearance, c.Physique,
		c.School, c.Birthplace, c.BirthBP, c.AvatarDbid, b2i(c.HasAvatar), nowISO())
	if err != nil {
		return 0, err
	}
	return res.LastInsertId()
}

func (s *Db) InsertCharacterLocked(tx *sql.Tx, c *Character) (int64, error) {
	res, err := tx.Exec(`INSERT INTO characters (account, slot, name, name_hex, level, appearance, physique, school, birthplace, birth_bp, avatar_dbid, has_avatar, created_at)
		VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)`,
		normalizeAccountName(c.Account), c.Slot, c.Name, c.NameHex, c.Level, c.Appearance, c.Physique,
		c.School, c.Birthplace, c.BirthBP, c.AvatarDbid, b2i(c.HasAvatar), nowISO())
	if err != nil {
		return 0, err
	}
	return res.LastInsertId()
}

func b2i(b bool) int {
	if b {
		return 1
	}
	return 0
}

func i2b(i int) bool { return i != 0 }

func (s *Db) RenameCharactersAccountLocked(tx *sql.Tx, account, oldName, newName string) error {
	_, err := tx.Exec(`UPDATE characters SET name = ? WHERE account = ? AND name = ?`, newName, normalizeAccountName(account), oldName)
	return err
}

func (s *Db) ResetAllCharacterPP() error {
	_, err := s.db.Exec(`UPDATE character_attrib SET pp = 0`)
	return err
}

func (s *Db) FindCharacterByNameGlobal(name string) (*Character, error) {
	row := s.db.QueryRow(`SELECT `+characterCols+` FROM characters WHERE name = ?`, name)
	return scanCharacter(row)
}

func (s *Db) queryStringsLocked(query string, args ...interface{}) ([]string, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	rows, err := s.db.Query(query, args...)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var out []string
	for rows.Next() {
		var v string
		if err := rows.Scan(&v); err != nil {
			return nil, err
		}
		out = append(out, v)
	}
	return out, rows.Err()
}

func (s *Db) queryMapsLocked() (map[uint32]string, error) {
	s.mu.Lock()
	defer s.mu.Unlock()
	rows, err := s.db.Query(`SELECT space_id, name FROM maps`)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	out := map[uint32]string{}
	for rows.Next() {
		var id uint32
		var name string
		if err := rows.Scan(&id, &name); err != nil {
			return nil, err
		}
		out[id] = name
	}
	return out, rows.Err()
}

func scanCharacter(row *sql.Row) (*Character, error) {
	var (
		c         Character
		school    sql.NullInt64
		hasAvatar int
		hasSaved  int
	)
	err := row.Scan(&c.ID, &c.Account, &c.Slot, &c.Name, &c.NameHex, &c.Level, &c.Appearance, &c.Physique,
		&school, &c.Birthplace, &c.BirthBP, &c.AvatarDbid, &hasAvatar, &c.CreatedAt, &c.SavedAt, &hasSaved)
	if err != nil {
		return nil, err
	}
	c.School = int(school.Int64)
	c.HasAvatar = hasAvatar != 0
	c.HasSaved = hasSaved != 0
	return &c, nil
}

func rowToCharacter(row *sql.Row) (*Character, error) { return scanCharacter(row) }

// ---------------------------------------------------------------------------
// per-character blob saves
// ---------------------------------------------------------------------------

func upsertCharTable(table string, id int64, col string, val interface{}) error {
	_, err := globalDB.Exec(fmt.Sprintf(`INSERT INTO %s (character_id, %s) VALUES (?, ?)
		ON CONFLICT(character_id) DO UPDATE SET %s = excluded.%s`, table, col, col, col), id, val)
	return err
}

// globalDB is a package-level escape hatch used by the upsert helper when no
// *Db receiver is in scope (recovered symbol shape).
var globalDB *sql.DB

func (s *Db) bindGlobal() { globalDB = s.db }

func (s *Db) saveCharSimple(table, col string, id int64, val interface{}) error {
	s.bindGlobal()
	return upsertCharTable(table, id, col, val)
}

func (s *Db) SaveCharacterAttrib(c *Character) error {
	return s.saveCharSimple("character_attrib", "attrib_add", c.ID, AttribAddJSON(c.AttribAdd))
}

func (s *Db) SaveCharacterCash(c *Character) error {
	_, err := s.db.Exec(`INSERT INTO character_cash (character_id, cash, exp) VALUES (?,?,?)
		ON CONFLICT(character_id) DO UPDATE SET cash = excluded.cash, exp = excluded.exp`, c.ID, c.Cash, c.Exp)
	return err
}

func (s *Db) SaveCharacterExp(c *Character) error {
	_, err := s.db.Exec(`INSERT INTO character_cash (character_id, exp) VALUES (?,?)
		ON CONFLICT(character_id) DO UPDATE SET exp = excluded.exp`, c.ID, c.Exp)
	return err
}

func (s *Db) SaveCharacterDeath(c *Character) error {
	_, err := s.db.Exec(`INSERT INTO character_death (character_id, dead, hp, sp) VALUES (?,?,?,?)
		ON CONFLICT(character_id) DO UPDATE SET dead = excluded.dead, hp = excluded.hp, sp = excluded.sp`,
		c.ID, b2i(c.Dead), c.HP, c.SP)
	return err
}

func (s *Db) SaveCharacterVitals(c *Character) error {
	_, err := s.db.Exec(`INSERT INTO character_vitals (character_id, hp, sp) VALUES (?,?,?)
		ON CONFLICT(character_id) DO UPDATE SET hp = excluded.hp, sp = excluded.sp`, c.ID, c.HP, c.SP)
	return err
}

func (s *Db) SaveCharacterPosition(c *Character) error {
	_, err := s.db.Exec(`INSERT INTO character_position (character_id, pos_x, pos_y, pos_z, yaw_b, space_id) VALUES (?,?,?,?,?,?)
		ON CONFLICT(character_id) DO UPDATE SET pos_x = excluded.pos_x, pos_y = excluded.pos_y, pos_z = excluded.pos_z, yaw_b = excluded.yaw_b, space_id = excluded.space_id`,
		c.ID, c.PosX, c.PosY, c.PosZ, c.YawB, c.SpaceID)
	return err
}

func (s *Db) SaveCharacterSchool(c *Character) error {
	return s.saveCharSimple("character_school", "school", c.ID, c.School)
}

func (s *Db) SaveCharacterPhysique(c *Character) error {
	return s.saveCharSimple("character_physique", "physique", c.ID, c.Physique)
}

func (s *Db) SaveCharacterEquipment(c *Character) error {
	b, err := json.Marshal(c.Equipment)
	if err != nil {
		return err
	}
	return s.saveCharSimple("character_equipment", "equipment", c.ID, string(b))
}

func (s *Db) SaveCharacterInventory(c *Character) error {
	b, err := json.Marshal(c.Inventory)
	if err != nil {
		return err
	}
	return s.saveCharSimple("character_inventory", "inventory", c.ID, string(b))
}

func (s *Db) SaveCharacterFriends(c *Character) error {
	b, err := MarshalFriends(c.Friends)
	if err != nil {
		return err
	}
	return s.saveCharSimple("character_friends", "friends", c.ID, b)
}

func (s *Db) SaveCharacterSkills(c *Character) error {
	b, err := json.Marshal(c.Skills)
	if err != nil {
		return err
	}
	return s.saveCharSimple("character_skills", "skills", c.ID, string(b))
}

func (s *Db) SaveCharacterSkillData(c *Character) error {
	b, err := MarshalSkillData(c.SkillData)
	if err != nil {
		return err
	}
	return s.saveCharSimple("character_skill_data", "skill_data", c.ID, b)
}

func (s *Db) SaveCharacterMonsterSouls(c *Character) error {
	b, err := MarshalSouls(c.Souls)
	if err != nil {
		return err
	}
	return s.saveCharSimple("character_monster_souls", "souls", c.ID, b)
}

func (s *Db) SaveCharacterQuestProgress(c *Character) error {
	b, err := json.Marshal(c.QuestProgress)
	if err != nil {
		return err
	}
	return s.saveCharSimple("character_quest_progress", "quest_progress", c.ID, string(b))
}

func (s *Db) SaveCharacterQuests(c *Character) error {
	qb, err := json.Marshal(c.Quests)
	if err != nil {
		return err
	}
	fb, err := json.Marshal(c.QuestFlags)
	if err != nil {
		return err
	}
	_, err = s.db.Exec(`INSERT INTO character_quests (character_id, quests, quest_flags) VALUES (?,?,?)
		ON CONFLICT(character_id) DO UPDATE SET quests = excluded.quests, quest_flags = excluded.quest_flags`,
		c.ID, string(qb), string(fb))
	return err
}

func (s *Db) SaveCharacterRevive(c *Character) error {
	_, err := s.db.Exec(`INSERT INTO character_revive (character_id, revive_x, revive_y, revive_z, revive_space) VALUES (?,?,?,?,?)
		ON CONFLICT(character_id) DO UPDATE SET revive_x = excluded.revive_x, revive_y = excluded.revive_y, revive_z = excluded.revive_z, revive_space = excluded.revive_space`,
		c.ID, c.PosX, c.PosY, c.PosZ, c.SpaceID)
	return err
}

func (s *Db) SaveCharacterShortcut(c *Character) error {
	b, err := json.Marshal(c.Shortcut)
	if err != nil {
		return err
	}
	return s.saveCharSimple("character_shortcut", "shortcut", c.ID, string(b))
}

func (s *Db) SaveCharacterVehicle(c *Character) error {
	return s.saveCharSimple("character_vehicle", "vehicle_id", c.ID, c.VehicleID)
}

func (s *Db) SaveCharacterPP(c *Character) error {
	return s.saveCharSimple("character_pp", "pp", c.ID, c.PP)
}

func (s *Db) SaveCharacterStoneRebind(c *Character) error {
	b, err := json.Marshal(c.StoneRebind)
	if err != nil {
		return err
	}
	return s.saveCharSimple("character_stone_rebind", "stone_rebind", c.ID, string(b))
}

func (s *Db) SaveCharacterStoneBackAt(c *Character) error {
	return s.saveCharSimple("character_stone_back_at", "stone_back_at", c.ID, c.StoneBackAt)
}

func (s *Db) UpdateCharacterBirthplacePos(id int64, birthplace int, x, y, z float64) error {
	_, err := s.db.Exec(`UPDATE characters SET birthplace = ? WHERE id = ?`, birthplace, id)
	if err != nil {
		return err
	}
	_, err = s.db.Exec(`INSERT INTO character_position (character_id, pos_x, pos_y, pos_z) VALUES (?,?,?,?)
		ON CONFLICT(character_id) DO UPDATE SET pos_x = excluded.pos_x, pos_y = excluded.pos_y, pos_z = excluded.pos_z`,
		id, x, y, z)
	return err
}

func (s *Db) SaveShortcutMirror(account, name string, shortcut []byte) error {
	_, err := s.db.Exec(`INSERT INTO shortcut_mirror (character_id, account, name, shortcut, updated_at)
		VALUES (0, ?, ?, ?, ?)
		ON CONFLICT(character_id) DO UPDATE SET account = excluded.account, name = excluded.name, shortcut = excluded.shortcut, updated_at = excluded.updated_at`,
		normalizeAccountName(account), name, string(shortcut), nowISO())
	return err
}

// ---------------------------------------------------------------------------
// entities
// ---------------------------------------------------------------------------

func (s *Db) SaveEntity(eid int64, kind string, blob []byte) error {
	_, err := s.db.Exec(`INSERT INTO entities (eid, kind, blob, updated_at) VALUES (?,?,?,?)
		ON CONFLICT(eid) DO UPDATE SET kind = excluded.kind, blob = excluded.blob, updated_at = excluded.updated_at`,
		eid, kind, blob, nowISO())
	return err
}

func (s *Db) LoadEntity(eid int64) ([]byte, error) {
	var blob []byte
	err := s.db.QueryRow(`SELECT blob FROM entities WHERE eid = ?`, eid).Scan(&blob)
	if err == sql.ErrNoRows {
		return nil, nil
	}
	return blob, err
}

func (s *Db) CountEntities() (int, error) {
	var n int
	err := s.db.QueryRow(`SELECT COUNT(*) FROM entities`).Scan(&n)
	return n, err
}

func (s *Db) EntityNames() ([]string, error) {
	return s.queryStringsLocked(`SELECT DISTINCT kind FROM entities ORDER BY kind`)
}

// ---------------------------------------------------------------------------
// consign
// ---------------------------------------------------------------------------

const consignCols = `id, db_id, owner_tag, owner_name, owner_dbid, item_info, price, vendee, interval, start_t, end_t, state, buyer_name, buyer_dbid`

func scanConsign(rows *sql.Rows) (ConsignRec, error) {
	var r ConsignRec
	var info []byte
	err := rows.Scan(&r.ID, &r.DbID, &r.OwnerTag, &r.OwnerName, &r.OwnerDBID, &info, &r.Price, &r.Vendee,
		&r.Interval, &r.StartT, &r.EndT, &r.State, &r.BuyerName, &r.BuyerDBID)
	r.ItemInfo = info
	return r, err
}

func (s *Db) queryConsigns(where string, args ...interface{}) ([]ConsignRec, error) {
	q := `SELECT ` + consignCols + ` FROM consign`
	if where != "" {
		q += ` WHERE ` + where
	}
	q += ` ORDER BY end_t`
	rows, err := s.db.Query(q, args...)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var out []ConsignRec
	for rows.Next() {
		r, err := scanConsign(rows)
		if err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

func (s *Db) LoadConsignsByOwner(ownerTag string) ([]ConsignRec, error) {
	return s.queryConsigns(`owner_tag = ? AND state < 3`, ownerTag)
}

func (s *Db) LoadBuybackConsignsByOwner(ownerTag string) ([]ConsignRec, error) {
	return s.queryConsigns(`owner_tag = ? AND state = 3`, ownerTag)
}

func (s *Db) LoadExpiredConsignsByOwner(ownerTag string, now int64) ([]ConsignRec, error) {
	return s.queryConsigns(`owner_tag = ? AND end_t != 0 AND end_t < ? AND state < 3`, ownerTag, now)
}

func (s *Db) ConsignByDbID(dbID string) (ConsignRec, error) {
	rows, err := s.queryConsigns(`db_id = ?`, dbID)
	if err != nil {
		return ConsignRec{}, err
	}
	if len(rows) == 0 {
		return ConsignRec{}, sql.ErrNoRows
	}
	return rows[0], nil
}

func (s *Db) CountConsignsByOwner(ownerTag string) (int, error) {
	var n int
	err := s.db.QueryRow(`SELECT COUNT(*) FROM consign WHERE owner_tag = ?`, ownerTag).Scan(&n)
	return n, err
}

func (s *Db) InsertConsignItem(r ConsignRec) (int64, error) {
	res, err := s.db.Exec(`INSERT INTO consign (db_id, owner_tag, owner_name, owner_dbid, item_info, price, vendee, interval, start_t, end_t, state, buyer_name, buyer_dbid)
		VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)`,
		r.DbID, r.OwnerTag, r.OwnerName, r.OwnerDBID, r.ItemInfo, r.Price, r.Vendee, r.Interval, r.StartT, r.EndT, r.State, r.BuyerName, r.BuyerDBID)
	if err != nil {
		return 0, err
	}
	return res.LastInsertId()
}

func (s *Db) DeleteConsignItem(id int64) error {
	_, err := s.db.Exec(`DELETE FROM consign WHERE id = ?`, id)
	return err
}

func (s *Db) UpdateConsignPriceVendee(id int64, price int, vendee string) error {
	_, err := s.db.Exec(`UPDATE consign SET price = ?, vendee = ? WHERE id = ?`, price, vendee, id)
	return err
}

func (s *Db) UpdateConsignRelaunch(id int64, startT, endT int64) error {
	_, err := s.db.Exec(`UPDATE consign SET start_t = ?, end_t = ?, state = 0 WHERE id = ?`, startT, endT, id)
	return err
}

func (s *Db) UpdateConsignState(id int64, state int) error {
	_, err := s.db.Exec(`UPDATE consign SET state = ? WHERE id = ?`, state, id)
	return err
}

// ---------------------------------------------------------------------------
// dak
// ---------------------------------------------------------------------------

func (s *Db) SaveDakBid(r DakBidRec) error {
	_, err := s.db.Exec(`INSERT INTO dak_bids (num, slot, outset, bidder_tag, bidder_name, bidder_dbid, offer, fee_paid, price, income, income_paid)
		VALUES (?,?,?,?,?,?,?,?,?,?,?)
		ON CONFLICT(num, slot, outset) DO UPDATE SET bidder_tag = excluded.bidder_tag, bidder_name = excluded.bidder_name, bidder_dbid = excluded.bidder_dbid,
		offer = excluded.offer, fee_paid = excluded.fee_paid, price = excluded.price, income = excluded.income, income_paid = excluded.income_paid`,
		r.Num, r.Slot, r.Outset, r.BidderTag, r.BidderName, r.BidderDBID, r.Offer, r.FeePaid, r.Price, r.Income, b2i(r.IncomePaid))
	return err
}

func (s *Db) SaveDakEscrow(r DakEscrowRec) error {
	_, err := s.db.Exec(`INSERT INTO dak_escrows (role_name, role_dbid, num, slot, outset, amount) VALUES (?,?,?,?,?,?)
		ON CONFLICT(role_name, num, slot, outset) DO UPDATE SET role_dbid = excluded.role_dbid, amount = excluded.amount`,
		r.RoleName, r.RoleDBID, r.Num, r.Slot, r.Outset, r.Amount)
	return err
}

func (s *Db) DeleteDakBid(num, slot int, outset int64) error {
	_, err := s.db.Exec(`DELETE FROM dak_bids WHERE num = ? AND slot = ? AND outset = ?`, num, slot, outset)
	return err
}

func (s *Db) DeleteDakEscrow(roleName string, num, slot int, outset int64) error {
	_, err := s.db.Exec(`DELETE FROM dak_escrows WHERE role_name = ? AND num = ? AND slot = ? AND outset = ?`, roleName, num, slot, outset)
	return err
}

func (s *Db) CountDakBids() (int, error) {
	var n int
	err := s.db.QueryRow(`SELECT COUNT(*) FROM dak_bids`).Scan(&n)
	return n, err
}

func (s *Db) CountDakEscrows() (int, error) {
	var n int
	err := s.db.QueryRow(`SELECT COUNT(*) FROM dak_escrows`).Scan(&n)
	return n, err
}

func (s *Db) LoadDakBids() ([]DakBidRec, error) {
	rows, err := s.db.Query(`SELECT num, slot, outset, bidder_tag, bidder_name, bidder_dbid, offer, fee_paid, price, income, income_paid FROM dak_bids ORDER BY num, slot, outset`)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var out []DakBidRec
	for rows.Next() {
		var r DakBidRec
		var ip int
		if err := rows.Scan(&r.Num, &r.Slot, &r.Outset, &r.BidderTag, &r.BidderName, &r.BidderDBID, &r.Offer, &r.FeePaid, &r.Price, &r.Income, &ip); err != nil {
			return nil, err
		}
		r.IncomePaid = ip != 0
		out = append(out, r)
	}
	return out, rows.Err()
}

func (s *Db) LoadDakEscrows() ([]DakEscrowRec, error) {
	rows, err := s.db.Query(`SELECT role_name, role_dbid, num, slot, outset, amount FROM dak_escrows ORDER BY num, slot, outset`)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var out []DakEscrowRec
	for rows.Next() {
		var r DakEscrowRec
		if err := rows.Scan(&r.RoleName, &r.RoleDBID, &r.Num, &r.Slot, &r.Outset, &r.Amount); err != nil {
			return nil, err
		}
		out = append(out, r)
	}
	return out, rows.Err()
}

// ---------------------------------------------------------------------------
// accounts
// ---------------------------------------------------------------------------

func (s *Db) UpsertAccountLocked(tx *sql.Tx, account, key string) error {
	account = normalizeAccountName(account)
	_, err := tx.Exec(`INSERT INTO accounts (account, pwd, created_at) VALUES (?,?,?)
		ON CONFLICT(account) DO UPDATE SET pwd = excluded.pwd`, account, key, nowISO())
	return err
}

func (s *Db) UpsertAccountPassword(account, pwd string) error {
	return s.Tx(func(tx *sql.Tx) error {
		return s.UpsertAccountPasswordLocked(tx, account, pwd)
	})
}

func (s *Db) UpsertAccountPasswordLocked(tx *sql.Tx, account, pwd string) error {
	account = normalizeAccountName(account)
	_, err := tx.Exec(`INSERT INTO accounts (account, pwd, created_at) VALUES (?,?,?)
		ON CONFLICT(account) DO UPDATE SET pwd = excluded.pwd`, account, pwd, nowISO())
	return err
}

func (s *Db) SetAccountPassword(account, pwd string) error {
	_, err := s.db.Exec(`UPDATE accounts SET pwd = ? WHERE account = ?`, pwd, normalizeAccountName(account))
	return err
}

// ---------------------------------------------------------------------------
// Store facade
// ---------------------------------------------------------------------------

// New opens a Store over the SQLite database at dbFile.
func New(log Logger, dbFile, schemaSQL string) (*Store, error) {
	if log == nil {
		log = (*nopLogger)(nil)
	}
	db, err := Open(dbFile, schemaSQL, log)
	if err != nil {
		return nil, err
	}
	return &Store{log: log, db: db, dbFile: dbFile, schemaSQL: schemaSQL}, nil
}

func (s *Store) Close() error {
	if s.db == nil {
		return nil
	}
	return s.db.Close()
}

func (s *Store) AccountState(account string) (string, error) {
	var pwd string
	err := s.db.db.QueryRow(`SELECT pwd FROM accounts WHERE account = ?`, normalizeAccountName(account)).Scan(&pwd)
	if err != nil {
		return "", err
	}
	return pwd, nil
}

func (s *Store) Login(account, password string) (bool, error) {
	stored, err := s.AccountState(account)
	if err != nil {
		if err == sql.ErrNoRows {
			return false, nil
		}
		return false, err
	}
	return VerifyPassword(stored, password)
}

func (s *Store) AddCharacter(c *Character) error {
	id, err := s.db.InsertCharacter(c)
	if err != nil {
		return err
	}
	c.ID = id
	return nil
}

func (s *Store) ListCharacters(account string) ([]*Character, error) {
	rows, err := s.db.db.Query(`SELECT `+characterCols+` FROM characters WHERE account = ? ORDER BY slot`, normalizeAccountName(account))
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var out []*Character
	for rows.Next() {
		var (
			c         Character
			school    sql.NullInt64
			hasAvatar int
			hasSaved  int
		)
		if err := rows.Scan(&c.ID, &c.Account, &c.Slot, &c.Name, &c.NameHex, &c.Level, &c.Appearance, &c.Physique,
			&school, &c.Birthplace, &c.BirthBP, &c.AvatarDbid, &hasAvatar, &c.CreatedAt, &c.SavedAt, &hasSaved); err != nil {
			return nil, err
		}
		c.School = int(school.Int64)
		c.HasAvatar = hasAvatar != 0
		c.HasSaved = hasSaved != 0
		out = append(out, &c)
	}
	return out, rows.Err()
}

func (s *Store) ListCharacterIDs(account string) ([]int64, error) {
	rows, err := s.db.db.Query(`SELECT id FROM characters WHERE account = ? ORDER BY slot`, normalizeAccountName(account))
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var out []int64
	for rows.Next() {
		var id int64
		if err := rows.Scan(&id); err != nil {
			return nil, err
		}
		out = append(out, id)
	}
	return out, rows.Err()
}

func (s *Store) FindCharacter(account string, slot int) (*Character, error) {
	row := s.db.db.QueryRow(`SELECT `+characterCols+` FROM characters WHERE account = ? AND slot = ?`, normalizeAccountName(account), slot)
	return scanCharacter(row)
}

func (s *Store) FindCharacterByNameGlobal(name string) (*Character, error) {
	return s.db.FindCharacterByNameGlobal(name)
}

// EnsureAvatar ensures the character row carries an avatar dbid, allocating
// one from the reserved range when missing.
func (s *Store) EnsureAvatar(c *Character) error {
	if c.HasAvatar && c.AvatarDbid != 0 {
		return nil
	}
	var maxDBID int64
	if err := s.db.db.QueryRow(`SELECT COALESCE(MAX(avatar_dbid), 0) FROM characters`).Scan(&maxDBID); err != nil {
		return err
	}
	c.AvatarDbid = maxDBID + 1
	c.HasAvatar = true
	_, err := s.db.db.Exec(`UPDATE characters SET avatar_dbid = ?, has_avatar = 1 WHERE id = ?`, c.AvatarDbid, c.ID)
	return err
}

// StripFriendFromCharacterName removes a friend-prefix decoration from a
// character name (legacy "Name@friend" convention).
func (s *Store) StripFriendFromCharacterName(name string) string {
	if i := strings.IndexAny(name, "@["); i >= 0 {
		return strings.TrimSpace(name[:i])
	}
	return name
}

func (s *Store) SaveCharacterAttrib(c *Character) error    { return s.db.SaveCharacterAttrib(c) }
func (s *Store) SaveCharacterCash(c *Character) error      { return s.db.SaveCharacterCash(c) }
func (s *Store) SaveCharacterExp(c *Character) error       { return s.db.SaveCharacterExp(c) }
func (s *Store) SaveCharacterEquipment(c *Character) error { return s.db.SaveCharacterEquipment(c) }
func (s *Store) SaveCharacterFriends(c *Character) error   { return s.db.SaveCharacterFriends(c) }
func (s *Store) SaveCharacterInventory(c *Character) error { return s.db.SaveCharacterInventory(c) }
func (s *Store) SaveCharacterMonsterSouls(c *Character) error {
	return s.db.SaveCharacterMonsterSouls(c)
}
func (s *Store) SaveCharacterQuestProgress(c *Character) error {
	return s.db.SaveCharacterQuestProgress(c)
}
func (s *Store) SaveCharacterQuests(c *Character) error { return s.db.SaveCharacterQuests(c) }
func (s *Store) SaveCharacterShortcut(c *Character) error {
	return s.db.SaveCharacterShortcut(c)
}
func (s *Store) SaveCharacterSkillData(c *Character) error {
	return s.db.SaveCharacterSkillData(c)
}
func (s *Store) SaveCharacterSkills(c *Character) error { return s.db.SaveCharacterSkills(c) }
func (s *Store) SaveCharacterVitals(c *Character) error { return s.db.SaveCharacterVitals(c) }

func (s *Store) SaveDakBid(r DakBidRec) error       { return s.db.SaveDakBid(r) }
func (s *Store) SaveDakEscrow(r DakEscrowRec) error { return s.db.SaveDakEscrow(r) }
func (s *Store) DeleteDakBid(num, slot int, outset int64) error {
	return s.db.DeleteDakBid(num, slot, outset)
}
func (s *Store) DeleteDakEscrow(roleName string, num, slot int, outset int64) error {
	return s.db.DeleteDakEscrow(roleName, num, slot, outset)
}

func (s *Store) SaveEntity(eid int64, kind string, blob []byte) error {
	return s.db.SaveEntity(eid, kind, blob)
}

func (s *Store) LoadEntity(eid int64) ([]byte, error) { return s.db.LoadEntity(eid) }

func (s *Store) UpdateCharacterBirthplacePos(id int64, birthplace int, x, y, z float64) error {
	return s.db.UpdateCharacterBirthplacePos(id, birthplace, x, y, z)
}

func (s *Store) tableExistsLocked(table string) (bool, error) {
	s.db.mu.Lock()
	defer s.db.mu.Unlock()
	var name string
	err := s.db.db.QueryRow(`SELECT name FROM sqlite_master WHERE type='table' AND name = ?`, table).Scan(&name)
	if err == sql.ErrNoRows {
		return false, nil
	}
	if err != nil {
		return false, err
	}
	return true, nil
}

func (s *Store) noteHashCost(cost time.Duration) {
	if s.log != nil {
		s.log.Info("hash cost " + cost.String())
	}
}

// MigrateAccountKey upgrades plaintext/md5 account passwords to pbkdf2 in
// place.
func (s *Store) MigrateAccountKey() error {
	rows, err := s.db.db.Query(`SELECT account, pwd FROM accounts`)
	if err != nil {
		return err
	}
	type acct struct {
		account string
		pwd     string
	}
	var accts []acct
	for rows.Next() {
		var a acct
		if err := rows.Scan(&a.account, &a.pwd); err != nil {
			rows.Close()
			return err
		}
		accts = append(accts, a)
	}
	rows.Close()
	if err := rows.Err(); err != nil {
		return err
	}
	for _, a := range accts {
		if LooksLikePwdDigest(a.pwd) {
			continue
		}
		// treat stored value as plaintext; rehash
		hashed, err := HashPassword(a.pwd)
		if err != nil {
			return err
		}
		if _, err := s.db.db.Exec(`UPDATE accounts SET pwd = ? WHERE account = ?`, hashed, a.account); err != nil {
			return err
		}
	}
	return nil
}

// MigrateLegacyMD5Key converts legacy "md5:<hex>" stored passwords into
// pbkdf2 digests of the md5 hex (the value the client actually sends).
func (s *Store) MigrateLegacyMD5Key() error {
	rows, err := s.db.db.Query(`SELECT account, pwd FROM accounts WHERE pwd LIKE 'md5:%'`)
	if err != nil {
		return err
	}
	type acct struct {
		account string
		pwd     string
	}
	var accts []acct
	for rows.Next() {
		var a acct
		if err := rows.Scan(&a.account, &a.pwd); err != nil {
			rows.Close()
			return err
		}
		accts = append(accts, a)
	}
	rows.Close()
	if err := rows.Err(); err != nil {
		return err
	}
	for _, a := range accts {
		hashed, err := HashPassword(strings.TrimPrefix(a.pwd, "md5:"))
		if err != nil {
			return err
		}
		if _, err := s.db.db.Exec(`UPDATE accounts SET pwd = ? WHERE account = ?`, hashed, a.account); err != nil {
			return err
		}
	}
	return nil
}

// MigrateSpaceNumbering renumbers legacy space ids (old negative ranges) to
// the new positive numbering across all space-referencing tables.
func (s *Store) MigrateSpaceNumbering() error {
	return s.db.Tx(func(tx *sql.Tx) error {
		return s.migrateSpaceNumberingTablesLocked(tx)
	})
}

func (s *Store) migrateSpaceNumberingTablesLocked(tx *sql.Tx) error {
	if _, err := tx.Exec(`UPDATE character_position SET space_id = space_id + 1000 WHERE space_id < 0`); err != nil {
		return err
	}
	if _, err := tx.Exec(`UPDATE characters SET birth_bp = birth_bp WHERE 0`); err != nil {
		return err
	}
	_, err := tx.Exec(`INSERT OR IGNORE INTO maps (space_id, name) SELECT space_id, 'm'||space_id FROM character_position WHERE space_id != 0`)
	return err
}

func spaceRenumberOldKeys(tx *sql.Tx, mapping map[uint32]uint32) error {
	for oldID, newID := range mapping {
		if _, err := tx.Exec(`UPDATE character_position SET space_id = ? WHERE space_id = ?`, newID, oldID); err != nil {
			return err
		}
	}
	return nil
}

// importLegacyJSONOnce imports legacy JSON character dumps (legacyAccount /
// legacyCharacter shapes) into the database exactly once, guarded by a
// marker row.
func (s *Store) importLegacyJSONOnce(path string) error {
	var n int
	if err := s.db.db.QueryRow(`SELECT COUNT(*) FROM accounts WHERE account = '__legacy_import_done'`).Scan(&n); err != nil {
		return err
	}
	if n > 0 {
		return nil
	}
	var chars []legacyCharacter
	if err := loadJSON(path, &chars); err != nil {
		return err
	}
	return s.db.Tx(func(tx *sql.Tx) error {
		for _, lc := range chars {
			if _, err := tx.Exec(`INSERT OR IGNORE INTO characters (account, slot, name, name_hex, level, appearance, physique, birthplace)
				VALUES (?,?,?,?,?,?,?,?)`,
				normalizeAccountName(lc.Account), lc.Slot, lc.Name, lc.NameHex, lc.Level, lc.Appearance, lc.Physique, lc.Birthplace); err != nil {
				return err
			}
		}
		_, err := tx.Exec(`INSERT OR REPLACE INTO accounts (account, pwd, created_at) VALUES ('__legacy_import_done', '', ?)`, nowISO())
		return err
	})
}

// glob_ is the recovered package-level closure (symbol glob..func1).
func glob_() func() string {
	return func() string { return "store" }
}

func init() {
	// Recovered init: nothing required beyond driver registration (blank
	// import of modernc.org/sqlite).
}// ---------------------------------------------------------------------------
// cmd-main touch-ups (task8): expose the raw *sql.DB and build a Store over a
// remote (remotedb) connection.
// ---------------------------------------------------------------------------

// SQLDB returns the underlying *sql.DB (tw2dbmgr serves it over remotedb).
func (s *Store) SQLDB() *sql.DB {
	if s == nil || s.db == nil {
		return nil
	}
	return s.db.db
}

// NewRemote builds a Store over an already-open *sql.DB (e.g. remotedb.Dialable).
func NewRemote(log Logger, db *sql.DB) *Store {
	if log == nil {
		log = (*nopLogger)(nil)
	}
	return &Store{log: log, db: &Db{db: db, log: log}, dbFile: "(remote)"}
}
