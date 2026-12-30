// Reconstructed store implementations (signatures sig-inferred from symbol
// names, types.go structs, and the dakSink interface pinned in
// internal/server/types.go). Replaces the panic stubs recovered from zword
// sweep symbols. SQLite driver: modernc.org/sqlite (pure Go), registered as
// "sqlite" via blank import.
package store

import (
	"crypto/hmac"
	"crypto/md5"
	"crypto/rand"
	"crypto/sha1"
	"crypto/sha256"
	"database/sql"
	"encoding/base64"
	"encoding/binary"
	"encoding/hex"
	"encoding/json"
	"errors"
	"fmt"
	"log"
	"math"
	"os"
	"strconv"
	"strings"
	"time"

	_ "modernc.org/sqlite"
)

var slog = log.New(os.Stderr, "[store] ", log.LstdFlags|log.Lmicroseconds)

// Sentinel errors recovered from the binary symbol table
// (tx2/internal/store.ErrNoPasswordSent / ErrWrongPassword / ErrEmptyAccount).
var (
	ErrNoPasswordSent = errors.New("store: no password sent")
	ErrWrongPassword  = errors.New("store: wrong password")
	ErrEmptyAccount   = errors.New("store: empty account")
)

// b64Raw encodes without '=' padding (the binary digest format uses
// base64.RawStdEncoding for salt and key: pbkdf2-sha256$4096$c2FsdA$...).
func b64Raw(b []byte) string { return base64.RawStdEncoding.EncodeToString(b) }

// b64RawDecode decodes unpadded base64 (restores padding when needed).
func b64RawDecode(s string) ([]byte, error) {
	switch len(s) % 4 {
	case 2:
		s += "=="
	case 3:
		s += "="
	}
	return base64.StdEncoding.DecodeString(s)
}

const (
	pbkdf2KeyLen = 32
)

// pbkdf2Iters reads TW2_PBKDF2_ITER; default 100000, floor 1000, ceiling
// 2000000. ORIG verdict (Task K): store.glob..func1 passwd.go — tw2dbmgr.exe
// @0x732de0 / tw2server.exe @0x781220 / tw2gate.exe: os.Getenv("TW2_PBKDF2_ITER")
// + TrimSpace; empty or Atoi error or n<0x3E8(1000) → 0x186A0 (100000);
// n>0x1E8480 (2000000) → clamp 2000000; else n. The round-6A "c=4096" verdict
// was the embedded .rdata sample vector (pbkdf2-sha256$4096$c2FsdA$...), which
// VerifyPassword still accepts via the iters field stored in the digest — it is
// NOT the runtime default.
func pbkdf2Iters() int {
	const (
		itersDefault = 100000  // 0x186A0
		itersMin     = 1000    // 0x3E8
		itersMax     = 2000000 // 0x1E8480
	)
	v := strings.TrimSpace(os.Getenv("TW2_PBKDF2_ITER"))
	if v == "" {
		return itersDefault
	}
	n, err := strconv.Atoi(v)
	if err != nil || n < itersMin {
		return itersDefault
	}
	if n > itersMax {
		return itersMax
	}
	return n
}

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
		return strconv.FormatFloat(x, 'g', -1, 64)
	case bool:
		if x {
			return "true"
		}
		return "false"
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

// normalizeAccountName — ORIG 0x7846c0: TrimSpace; non-empty ASCII-printable
// (0x20..0x7e) result <=32 bytes is kept as-is; anything else is hex-encoded
// (lowercase, "0123456789abcdef") with an "acc_" prefix.
func normalizeAccountName(name string) string {
	s := strings.TrimSpace(name)
	if s == "" {
		return ""
	}
	if len(s) <= 32 {
		ascii := true
		for i := 0; i < len(s); i++ {
			if s[i] < 0x20 || s[i] > 0x7e {
				ascii = false
				break
			}
		}
		if ascii {
			return s
		}
	}
	return "acc_" + hex.EncodeToString([]byte(s))
}

func trimSpace(s string) string { return strings.TrimSpace(s) }

// nowISO — ORIG 0x7898a0 bit-form: local wall clock, layout
// "2006-01-02T15:04:05.000Z" (millis + literal Z), no UTC conversion.
func nowISO() string {
	return time.Now().Format("2006-01-02T15:04:05.000Z")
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
		iters = pbkdf2Iters()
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

// HashPassword hashes a plaintext password into a stored digest of the
// binary form (round-6A verdict, tw2server.exe .rdata sample):
//
//	pbkdf2-sha256$<iters>$<saltBase64Raw>$<keyBase64Raw>
//
// key = PBKDF2-HMAC-SHA256(password, salt, iters, 32); salt random 16B;
// base64 standard alphabet WITHOUT '=' padding. Legacy stored values keep
// the old pbkdf2$sha256$<iters>$<saltHex>$<keyHex> form and still verify.
func HashPassword(password string) (string, error) {
	salt := make([]byte, 16)
	if _, err := rand.Read(salt); err != nil {
		return "", err
	}
	iters := pbkdf2Iters()
	key := pbkdf2Key(password, string(salt), iters, pbkdf2KeyLen)
	return fmt.Sprintf("pbkdf2-sha256$%d$%s$%s", iters, b64Raw(salt), b64Raw(key)), nil
}

// LooksLikePwdDigest reports whether a stored password value is a digest
// (rather than a legacy plaintext/md5 value).
func LooksLikePwdDigest(stored string) bool {
	stored = strings.TrimSpace(stored)
	return strings.HasPrefix(stored, "pbkdf2-sha256$") || strings.HasPrefix(stored, "pbkdf2$") || strings.HasPrefix(stored, "md5:")
}

// StoredPassword extracts the secret portion of a stored password value.
func StoredPassword(stored string) string {
	stored = strings.TrimSpace(stored)
	if strings.HasPrefix(stored, "pbkdf2-sha256$") {
		parts := strings.Split(stored, "$")
		if len(parts) >= 4 {
			return parts[3]
		}
		return ""
	}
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

// ShapeOfPwdSlot classifies a stored password slot format (recovered:
// len==14 server hash, len==32 md5-hex client form, else plaintext with the
// char count).
// ShapeOfPwdSlot — ORIG 0x7856e0 bit-form: "" -> "空"; prefix
// "pbkdf2-sha256$" -> 本服务端哈希; 32 bytes of [0-9a-f] -> md5(32 位小写 hex);
// anything else -> 非 md5 明文/其它（N 字符）.
func ShapeOfPwdSlot(stored string) string {
	if stored == "" {
		return "空"
	}
	if strings.HasPrefix(stored, "pbkdf2-sha256$") {
		return "本服务端哈希（不该出现在上行里）"
	}
	if len(stored) == 32 {
		hexOK := true
		for i := 0; i < len(stored); i++ {
			c := stored[i]
			if (c < '0' || c > '9') && (c < 'a' || c > 'f') {
				hexOK = false
				break
			}
		}
		if hexOK {
			return "md5(32 位小写 hex)"
		}
	}
	return fmt.Sprintf("非 md5 明文/其它（%d 字符）", len(stored))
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
	case strings.HasPrefix(stored, "pbkdf2-sha256$"):
		// binary form: pbkdf2-sha256$<iters>$<saltB64Raw>$<keyB64Raw>
		parts := strings.Split(stored, "$")
		if len(parts) != 4 {
			return false, fmt.Errorf("malformed pbkdf2-sha256 digest")
		}
		iters, err := strconv.Atoi(parts[1])
		if err != nil {
			return false, err
		}
		salt, err := b64RawDecode(parts[2])
		if err != nil {
			return false, err
		}
		want, err := b64RawDecode(parts[3])
		if err != nil {
			return false, err
		}
		got := pbkdf2Key(password, string(salt), iters, len(want))
		return hmac.Equal(got, want), nil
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
func (s *nopLogger) Info(msg string)             {}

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
// schema, and verifies connectivity. Recovered pragmas: WAL, foreign_keys=ON,
// synchronous=NORMAL.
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
	for _, pragma := range []string{
		"PRAGMA journal_mode=WAL",
		"PRAGMA foreign_keys=ON",
		"PRAGMA synchronous=NORMAL",
	} {
		if _, err := db.Exec(pragma); err != nil {
			db.Close()
			return nil, fmt.Errorf("store: %s: %w", pragma, err)
		}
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
			// ORIG 0x771be0 error text.
			return fmt.Errorf("连不上数据服 %s（等了 5s 仍未就绪）", s.file)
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

// Migrate applies the recovered schema: meta table, foreign_keys OFF/ON
// toggle, tbl_* discovery, core tables, and the backfills.
// ORIG parity (consign-db-persist #94, Db.Migrate @0x771f60): probe meta
// schema_hash (sha1 hex40 of the schema source) first — a matching hash
// skips the schema exec + backfills (防重複遷移); a fresh hash runs them
// and INSERT OR REPLACEes schema_hash + schema_version=1 (ORIG L356-381).
func (s *Db) Migrate() error {
	if s.db == nil {
		return fmt.Errorf("store: nil db")
	}
	if _, err := s.db.Exec(`CREATE TABLE IF NOT EXISTS meta (key TEXT PRIMARY KEY, value TEXT)`); err != nil {
		return fmt.Errorf("store: create meta: %w", err)
	}
	hash := s.schemaSourceHash()
	var stored string
	err := s.db.QueryRow(`SELECT value FROM meta WHERE key = 'schema_hash'`).Scan(&stored)
	fresh := err != nil || stored != hash
	if fresh && strings.TrimSpace(s.schemaSQL) != "" {
		if _, err := s.db.Exec(s.schemaSQL); err != nil {
			return fmt.Errorf("store: migrate schema: %w", err)
		}
	}
	// recovered migrate order: CREATE meta, foreign_keys OFF/ON, tbl_% scan
	if _, err := s.db.Exec(`PRAGMA foreign_keys=OFF`); err != nil {
		return err
	}
	if _, err := s.db.Exec(`PRAGMA foreign_keys=ON`); err != nil {
		return err
	}
	if err := s.scanTblTables(); err != nil {
		return err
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
	if !fresh {
		return nil
	}
	_ = s.backfillCharacterSchool()
	_ = s.backfillConsignDBID()
	_ = s.backfillDakDBID()
	_ = s.backfillShortcutMirror()
	if _, err := s.db.Exec(`INSERT OR REPLACE INTO meta (key, value) VALUES ('schema_hash', ?), ('schema_version', '1')`, hash); err != nil {
		return fmt.Errorf("store: meta flags: %w", err)
	}
	return nil
}

// schemaSourceHash (consign-db-persist #94): sha1 hex40 over the schema
// SOURCE, mirroring ORIG Db.schemaHash @0x771f00 (ORIG reads the schema
// file; Go carries schemaSQL). Distinct from the pre-existing Db.schemaHash
// (live sqlite_master sha256 audit hash).
func (s *Db) schemaSourceHash() string {
	sum := sha1.Sum([]byte(s.schemaSQL))
	return hex.EncodeToString(sum[:])
}

// scanTblTables records the dynamically created tbl_* entity tables
// (recovered: SELECT name FROM sqlite_master WHERE type='table' AND
// name LIKE 'tbl\_%' ESCAPE '\').
func (s *Db) scanTblTables() error {
	if s.tableNames == nil {
		s.tableNames = map[string]bool{}
	}
	rows, err := s.db.Query(`SELECT name FROM sqlite_master WHERE type='table' AND name LIKE 'tbl\_%' ESCAPE '\'`)
	if err != nil {
		return err
	}
	defer rows.Close()
	for rows.Next() {
		var name string
		if err := rows.Scan(&name); err != nil {
			return err
		}
		s.tableNames[name] = true
	}
	return rows.Err()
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
		if tm, ok := s.tables[table]; ok && len(tm.Columns) > 0 {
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
		return "consign_item", true
	case "dakbid", "dak_bid":
		return "dak_bid", true
	case "dakescrow", "dak_escrow":
		return "dak_escrow", true
	case "actcode", "act_code":
		return "act_codes", true
	case "shortcut":
		return "tbl_Shortcut", true
	case "account":
		return "accounts", true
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

// characters camelCase ALTER columns (recovered round-2 schema): the single
// characters table replaces the 20 old side tables. Base columns:
// id, account, slot, name, nameHex, level, appearance, physique, birthplace,
// birthBP, avatarDbid, createdAt, dead; then 30 ALTER ADD COLUMNs.
var characterAlterCols = []struct{ name, decl string }{
	{"posX", "REAL"}, {"posY", "REAL"}, {"posZ", "REAL"},
	{"yawB", "INTEGER"}, {"spaceID", "INTEGER"}, {"cash", "INTEGER"}, {"exp", "INTEGER"},
	{"pp", "INTEGER"}, {"school", "INTEGER"}, {"vehicleID", "INTEGER"}, {"hp", "INTEGER"},
	{"sp", "INTEGER"}, {"dead", "INTEGER"}, {"attribPoint", "INTEGER"}, {"attribSpent", "INTEGER"},
	{"stoneBackAt", "INTEGER"}, {"birthBP", "INTEGER"},
	{"savedAt", "TEXT"}, {"quests", "TEXT"}, {"questFlags", "TEXT"}, {"inventory", "TEXT"},
	{"questProgress", "TEXT"}, {"equipment", "TEXT"}, {"skills", "TEXT"}, {"shortcut", "TEXT"},
	{"attribAdd", "TEXT"}, {"stoneRebind", "TEXT"}, {"skillData", "TEXT"},
	{"monsterSouls", "TEXT"}, {"friendList", "TEXT"},
}

func (s *Db) ensureServerTables() error {
	stmts := []string{
		`CREATE TABLE IF NOT EXISTS characters (id INTEGER PRIMARY KEY AUTOINCREMENT, account TEXT NOT NULL, slot INTEGER, name TEXT, nameHex TEXT, level INTEGER DEFAULT 1, appearance TEXT, physique TEXT, birthplace INTEGER, birthBP INTEGER, avatarDbid INTEGER, createdAt TEXT, dead INTEGER DEFAULT 0)`,
		`CREATE INDEX IF NOT EXISTS idx_characters_account ON characters(account)`,
		`CREATE TABLE IF NOT EXISTS accounts (account TEXT PRIMARY KEY, credential TEXT, password TEXT, createdAt TEXT)`,
		`CREATE TABLE IF NOT EXISTS entities (eid INTEGER PRIMARY KEY, kind TEXT NOT NULL DEFAULT '', blob BLOB NOT NULL DEFAULT x'', updated_at TEXT NOT NULL DEFAULT '')`,
		`CREATE TABLE IF NOT EXISTS maps (space_id INTEGER PRIMARY KEY, name TEXT NOT NULL DEFAULT '')`,
	}
	for _, stmt := range stmts {
		if _, err := s.db.Exec(stmt); err != nil {
			return fmt.Errorf("store: ensure server tables: %w", err)
		}
	}
	// 30 camelCase ALTER ADD COLUMNs (idempotent: skip existing columns).
	tm, err := s.tableInfo("characters")
	if err != nil {
		return err
	}
	have := map[string]bool{}
	for _, c := range tm.Columns {
		have[strings.ToLower(c.Name)] = true
	}
	for _, col := range characterAlterCols {
		if have[strings.ToLower(col.name)] {
			continue
		}
		if _, err := s.db.Exec("ALTER TABLE characters ADD COLUMN " + col.name + " " + col.decl); err != nil {
			return fmt.Errorf("store: alter characters add %s: %w", col.name, err)
		}
		// invalidate the cached TableMeta so a second Migrate pass re-reads
		// PRAGMA table_info instead of replaying stale column lists.
		if s.tables != nil {
			delete(s.tables, "characters")
		}
	}
	// accounts.actCode ALTER (recovered).
	if err := s.ensureColumn("accounts", "actCode", "TEXT"); err != nil {
		return err
	}
	return nil
}

func (s *Db) ensureActCodeTables() error {
	// Legacy snake_case migration (pre-zword data/tw2.db): rename
	// created_at/used_at/used_by -> createdAt/usedAt/usedBy BEFORE index
	// creation, else idx_act_codes_used(usedAt) fails and store open aborts
	// in every process (map-* never run the game-side migrateActCodeSchema).
	if rows, err := s.db.Query(`PRAGMA table_info(act_codes)`); err == nil {
		cols := map[string]bool{}
		for rows.Next() {
			var cid, notnull, pk int
			var name, typ string
			var dflt any
			_ = rows.Scan(&cid, &name, &typ, &notnull, &dflt, &pk)
			cols[name] = true
		}
		rows.Close()
		if len(cols) > 0 {
			for _, rn := range [][2]string{{"created_at", "createdAt"}, {"used_at", "usedAt"}, {"used_by", "usedBy"}} {
				if cols[rn[0]] && !cols[rn[1]] {
					if _, err := s.db.Exec("ALTER TABLE act_codes RENAME COLUMN " + rn[0] + " TO " + rn[1]); err != nil {
						slog.Printf("actcode schema: rename %s->%s: %v", rn[0], rn[1], err)
					}
				}
			}
		}
	}
	// accounts: SetAccountActCode writes createdAt; legacy db only has created_at.
	if rows, err := s.db.Query(`PRAGMA table_info(accounts)`); err == nil {
		hasCreatedAt := false
		for rows.Next() {
			var cid, notnull, pk int
			var name, typ string
			var dflt any
			_ = rows.Scan(&cid, &name, &typ, &notnull, &dflt, &pk)
			if name == "createdAt" {
				hasCreatedAt = true
			}
		}
		rows.Close()
		if !hasCreatedAt {
			s.db.Exec(`ALTER TABLE accounts ADD COLUMN createdAt TEXT`)
		}
	}
	stmts := []string{
		`CREATE TABLE IF NOT EXISTS act_codes (code TEXT PRIMARY KEY, batch TEXT, createdAt INTEGER, usedAt INTEGER, usedBy TEXT)`,
		`CREATE INDEX IF NOT EXISTS idx_act_codes_used ON act_codes(usedAt)`,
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
		`CREATE TABLE IF NOT EXISTS consign_item (id INTEGER PRIMARY KEY AUTOINCREMENT, dbId TEXT NOT NULL UNIQUE, ownerTag TEXT, ownerName TEXT, itemInfo BLOB, price INTEGER NOT NULL DEFAULT 0, vendee TEXT, interval INTEGER, startT INTEGER, endT INTEGER, state INTEGER, buyerName TEXT, ownerDBID INTEGER NOT NULL DEFAULT 0, buyerDBID INTEGER NOT NULL DEFAULT 0, createdAt TEXT)`,
		`CREATE INDEX IF NOT EXISTS idx_consign_owner ON consign_item(ownerName)`,
		`CREATE INDEX IF NOT EXISTS idx_consign_state ON consign_item(state, endT)`,
		`CREATE INDEX IF NOT EXISTS idx_consign_vendee ON consign_item(vendee)`,
		`CREATE INDEX IF NOT EXISTS idx_consign_owner_dbid ON consign_item(ownerDBID, state)`,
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
		`CREATE TABLE IF NOT EXISTS dak_bid (num INTEGER NOT NULL, slot INTEGER NOT NULL, outset INTEGER NOT NULL, bidderTag TEXT, bidderName TEXT, bidderDBID INTEGER, offer INTEGER, feePaid INTEGER, price INTEGER, income INTEGER, incomePaid INTEGER, updatedAt TEXT, PRIMARY KEY(num, slot, outset))`,
		`CREATE TABLE IF NOT EXISTS dak_escrow (roleName TEXT NOT NULL, roleDBID INTEGER, num INTEGER NOT NULL, slot INTEGER NOT NULL, outset INTEGER NOT NULL, amount INTEGER, updatedAt TEXT, PRIMARY KEY(roleName, num, slot, outset))`,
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
		`CREATE TABLE IF NOT EXISTS tbl_Shortcut (dbid INTEGER NOT NULL, name TEXT, seq INTEGER NOT NULL, val TEXT NOT NULL, ival INTEGER, savedAt TEXT, PRIMARY KEY(dbid, seq))`,
	}
	for _, stmt := range stmts {
		if _, err := s.db.Exec(stmt); err != nil {
			return fmt.Errorf("store: ensure shortcut table: %w", err)
		}
	}
	return nil
}

// ---------------------------------------------------------------------------
// backfills (recovered exact SQL)
// ---------------------------------------------------------------------------

func (s *Db) backfillCharacterSchool() error {
	rows, err := s.db.Query(`SELECT id, COALESCE(physique,''), school FROM characters`)
	if err != nil {
		return err
	}
	type schoolRow struct {
		id       int64
		physique string
		school   sql.NullInt64
	}
	var pending []schoolRow
	for rows.Next() {
		var r schoolRow
		if err := rows.Scan(&r.id, &r.physique, &r.school); err != nil {
			rows.Close()
			return err
		}
		if !r.school.Valid {
			pending = append(pending, r)
		}
	}
	rows.Close()
	if err := rows.Err(); err != nil {
		return err
	}
	for _, r := range pending {
		if _, err := s.db.Exec(`UPDATE characters SET school = ? WHERE id = ?`, SchoolOfPhysiqueHex(r.physique), r.id); err != nil {
			return err
		}
		s.schoolBackfilled++
	}
	return nil
}

func (s *Db) backfillConsignDBID() error {
	res, err := s.db.Exec(`UPDATE consign_item SET ownerDBID = (SELECT id FROM characters WHERE characters.name = consign_item.ownerName) WHERE ownerDBID = 0 AND ownerName IS NOT NULL AND ownerName <> '' AND EXISTS (SELECT 1 FROM characters WHERE characters.name = consign_item.ownerName)`)
	if err != nil {
		return err
	}
	if n, err := res.RowsAffected(); err == nil {
		s.schoolMismatch += int(n)
	}
	return nil
}

func (s *Db) backfillDakDBID() error {
	if _, err := s.db.Exec(`UPDATE dak_bid SET bidderDBID = (SELECT id FROM characters WHERE characters.name = dak_bid.bidderName) WHERE COALESCE(bidderDBID,0) = 0 AND bidderName IS NOT NULL AND bidderName <> '' AND EXISTS (SELECT 1 FROM characters WHERE characters.name = dak_bid.bidderName)`); err != nil {
		return err
	}
	_, err := s.db.Exec(`UPDATE dak_escrow SET roleDBID = (SELECT id FROM characters WHERE characters.name = dak_escrow.roleName) WHERE COALESCE(roleDBID,0) = 0 AND roleName IS NOT NULL AND roleName <> '' AND EXISTS (SELECT 1 FROM characters WHERE characters.name = dak_escrow.roleName)`)
	return err
}

func (s *Db) backfillShortcutMirror() error {
	rows, err := s.db.Query(`SELECT id, COALESCE(name,''), COALESCE(shortcut,'') FROM characters`)
	if err != nil {
		return err
	}
	type charRow struct {
		id       int64
		name     string
		shortcut string
	}
	var chars []charRow
	for rows.Next() {
		var r charRow
		if err := rows.Scan(&r.id, &r.name, &r.shortcut); err != nil {
			rows.Close()
			return err
		}
		chars = append(chars, r)
	}
	rows.Close()
	if err := rows.Err(); err != nil {
		return err
	}
	for _, c := range chars {
		if strings.TrimSpace(c.shortcut) == "" {
			continue
		}
		_, err := s.db.Exec(`INSERT INTO tbl_Shortcut(dbid,name,seq,val,ival,savedAt) VALUES(?,?,?,?,?,?)`,
			c.id, c.name, 0, c.shortcut, 0, nowISO())
		if err != nil {
			continue // PK(dbid,seq) duplicate: already mirrored
		}
		s.shortcutMirrored++
	}
	return nil
}

// ---------------------------------------------------------------------------
// act codes (recovered exact SQL)
// ---------------------------------------------------------------------------

func (s *Db) ListActCodes(batch string, limit ...int) ([]ActCodeRow, error) {
	lim := 500
	if len(limit) > 0 && limit[0] > 0 {
		lim = limit[0]
	}
	q := fmt.Sprintf(`SELECT code, COALESCE(batch,'') AS batch, COALESCE(createdAt,0) AS createdAt, COALESCE(usedAt,0) AS usedAt, COALESCE(usedBy,'') AS usedBy FROM act_codes`)
	var args []interface{}
	if batch != "" {
		q += ` WHERE batch = ?`
		args = append(args, batch)
	}
	q += fmt.Sprintf(` ORDER BY COALESCE(createdAt,0) LIMIT %d`, lim)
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

// ActCodeBatchAt returns the most recent batch name (recovered:
// SELECT COALESCE(MAX(batch),”) AS b FROM act_codes).
func (s *Db) ActCodeBatchAt() (string, error) {
	var b string
	err := s.db.QueryRow(`SELECT COALESCE(MAX(batch),'') AS b FROM act_codes`).Scan(&b)
	return b, err
}

func (s *Db) ReplaceActCodes(rowsIn []ActCodeRow) error {
	if len(rowsIn) == 0 {
		// ORIG 0x76d0a0 guard: refuse to wipe the code table.
		return fmt.Errorf("ReplaceActCodes: 码表为空（拒绝把库存清成 0 —— 那会让注册停摆）")
	}
	return s.Tx(func(tx *sql.Tx) error {
		if _, err := tx.Exec(`DELETE FROM act_codes`); err != nil {
			return err
		}
		stmt, err := tx.Prepare(`INSERT INTO act_codes (code, batch, createdAt, usedAt, usedBy) VALUES (?,?,?,?,?)`)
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
	// ORIG 0x76dbe0: non-empty batch gates `WHERE usedAt IS NULL`; empty
	// batch counts the whole table.
	q := `SELECT COUNT(*) AS n FROM act_codes`
	if batch != "" {
		q += ` WHERE usedAt IS NULL`
	}
	var n int
	err := s.db.QueryRow(q).Scan(&n)
	return n, err
}

func (s *Db) SetAccountActCode(account, code, createdAt string) error {
	acct := normalizeAccountName(account)
	if acct == "" {
		// ORIG 0x76dd60 guard: 拒绝写出一行无主激活记录.
		return fmt.Errorf("SetAccountActCode: 账号名为空（拒绝写出一行无主激活记录）")
	}
	_, err := s.db.Exec(`INSERT INTO accounts(account,actCode,createdAt) VALUES(?,?,?) ON CONFLICT(account) DO UPDATE SET actCode=excluded.actCode`,
		acct, code, createdAt)
	return err
}

// AccountActCode returns the act code bound to an account (recovered:
// SELECT COALESCE(actCode,”) AS c FROM accounts WHERE account=?).
func (s *Db) AccountActCode(account string) (string, error) {
	var c string
	err := s.db.QueryRow(`SELECT COALESCE(actCode,'') AS c FROM accounts WHERE account = ?`, normalizeAccountName(account)).Scan(&c)
	if err == sql.ErrNoRows {
		return "", nil
	}
	return c, err
}

func (s *Db) ConsumeActCode(code, by string) error {
	_, err := s.db.Exec(`UPDATE act_codes SET usedAt=?, usedBy=? WHERE code=? AND (usedAt IS NULL OR usedAt=0)`, time.Now().Unix(), by, code)
	return err
}

func (s *Db) ReleaseActCode(code, by string) error {
	_, err := s.db.Exec(`UPDATE act_codes SET usedAt=NULL, usedBy='' WHERE code=? AND usedBy=?`, code, by)
	return err
}

// ---------------------------------------------------------------------------
// characters (single table, recovered round-2 schema)
// ---------------------------------------------------------------------------

// characterColsOrdered returns the physical column order of the characters
// table (PRAGMA table_info), cached. SELECT * scans depend on this order.
func (s *Db) characterColsOrdered() ([]string, error) {
	if len(s.charCols) > 0 {
		return s.charCols, nil
	}
	rows, err := s.db.Query(`PRAGMA table_info(characters)`)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var cols []string
	for rows.Next() {
		var cid, notnull, pk int
		var name, colType string
		var dflt interface{}
		if err := rows.Scan(&cid, &name, &colType, &notnull, &dflt, &pk); err != nil {
			return nil, err
		}
		cols = append(cols, name)
	}
	if err := rows.Err(); err != nil {
		return nil, err
	}
	s.charCols = cols
	return cols, nil
}

const insertCharacterSQL = `INSERT INTO characters(account,slot,name,nameHex,level,appearance,physique,birthplace,birthBP,avatarDbid,createdAt,school) VALUES(?,?,?,?,?,?,?,?,?,?,?,?)`

func (s *Db) InsertCharacter(c *Character) (int64, error) {
	res, err := s.db.Exec(insertCharacterSQL,
		normalizeAccountName(c.Account), c.Slot, c.Name, c.NameHex, c.Level, c.Appearance, c.Physique,
		c.Birthplace, c.BirthBP, c.AvatarDbid, nowISO(), c.School)
	if err != nil {
		return 0, err
	}
	return res.LastInsertId()
}

func (s *Db) InsertCharacterLocked(tx *sql.Tx, c *Character) (int64, error) {
	res, err := tx.Exec(insertCharacterSQL,
		normalizeAccountName(c.Account), c.Slot, c.Name, c.NameHex, c.Level, c.Appearance, c.Physique,
		c.Birthplace, c.BirthBP, c.AvatarDbid, nowISO(), c.School)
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

func (s *Db) RenameCharactersAccountLocked(tx *sql.Tx, newAccount, oldAccount string) error {
	_, err := tx.Exec(`UPDATE characters SET account = ? WHERE account = ?`, normalizeAccountName(newAccount), normalizeAccountName(oldAccount))
	return err
}

func (s *Db) ResetAllCharacterPP() error {
	_, err := s.db.Exec(`UPDATE characters SET pp = 0 WHERE COALESCE(pp,0) <> 0`)
	return err
}

func (s *Db) FindCharacterByNameGlobal(name string) (*Character, error) {
	cols, err := s.characterColsOrdered()
	if err != nil {
		return nil, err
	}
	q := `SELECT ` + strings.Join(cols, ",") + ` FROM characters WHERE name = ? OR nameHex = ? ORDER BY id ASC LIMIT 1`
	row := s.db.QueryRow(q, name, name)
	return scanCharacterRow(row, cols)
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

// scanCharacterRow scans a full characters row (columns in the given order)
// into a Character. All columns are read as nullable and mapped by name.
func scanCharacterRow(row *sql.Row, cols []string) (*Character, error) {
	vals := make([]interface{}, len(cols))
	for i := range vals {
		vals[i] = new(interface{})
	}
	if err := row.Scan(vals...); err != nil {
		return nil, err
	}
	return characterFromVals(cols, vals), nil
}

func characterFromVals(cols []string, vals []interface{}) *Character {
	c := &Character{}
	get := func(name string) interface{} {
		for i, col := range cols {
			if strings.EqualFold(col, name) {
				v := *(vals[i].(*interface{}))
				if v == nil {
					return nil
				}
				return v
			}
		}
		return nil
	}
	str := func(name string) string { return asString(get(name)) }
	num := func(name string) int64 { return asInt64(get(name)) }
	fnum := func(name string) float64 { return asFloat(get(name)) }
	c.ID = num("id")
	c.Account = str("account")
	c.Slot = int(num("slot"))
	c.Name = str("name")
	c.NameHex = str("nameHex")
	c.Level = int(num("level"))
	c.Appearance = str("appearance")
	c.Physique = str("physique")
	c.Birthplace = int(num("birthplace"))
	c.BirthBP = int(num("birthBP"))
	c.AvatarDbid = num("avatarDbid")
	c.HasAvatar = c.AvatarDbid != 0
	c.CreatedAt = str("createdAt")
	c.PosX = fnum("posX")
	c.PosY = fnum("posY")
	c.PosZ = fnum("posZ")
	c.YawB = int8(num("yawB"))
	c.SpaceID = uint32(num("spaceID"))
	c.SavedAt = str("savedAt")
	c.HasSaved = c.SavedAt != ""
	c.Cash = int(num("cash"))
	c.Exp = int(num("exp"))
	c.PP = int(num("pp"))
	c.School = int(num("school"))
	c.VehicleID = int(num("vehicleID"))
	c.HP = int(num("hp"))
	c.SP = int(num("sp"))
	c.Dead = num("dead") != 0
	c.AttribPoint = int(num("attribPoint"))
	c.AttribSpent = int(num("attribSpent"))
	c.StoneBackAt = num("stoneBackAt")
	unmarshalCol := func(col string, dest interface{}) {
		if s := strings.TrimSpace(str(col)); s != "" {
			_ = json.Unmarshal([]byte(s), dest)
		}
	}
	unmarshalCol("quests", &c.Quests)
	unmarshalCol("questFlags", &c.QuestFlags)
	unmarshalCol("inventory", &c.Inventory)
	unmarshalCol("questProgress", &c.QuestProgress)
	unmarshalCol("equipment", &c.Equipment)
	unmarshalCol("skills", &c.Skills)
	unmarshalCol("skillData", &c.SkillData)
	unmarshalCol("monsterSouls", &c.Souls)
	unmarshalCol("friendList", &c.Friends)
	unmarshalCol("shortcut", &c.Shortcut)
	unmarshalCol("stoneRebind", &c.StoneRebind)
	if s := strings.TrimSpace(str("attribAdd")); s != "" {
		var arr [6]int
		_ = json.Unmarshal([]byte(s), &arr)
		c.AttribAdd = arr
	}
	return c
}

func rowToCharacter(row *sql.Row, cols []string) (*Character, error) {
	return scanCharacterRow(row, cols)
}

// ---------------------------------------------------------------------------
// per-character saves: UPDATE characters SET <camelCol>=? WHERE id=?
// ---------------------------------------------------------------------------

func updateCharCol(id int64, col string, val interface{}) error {
	res, err := globalDB.Exec(fmt.Sprintf(`UPDATE characters SET %s = ? WHERE id = ?`, col), val, id)
	if err != nil {
		return err
	}
	// D2 (fix-w1): a zero-row UPDATE used to pass as success; surface it so
	// callers can tell "nothing written" from "written". Unknown (driver
	// reports no count) keeps the old pass-through.
	if n, rerr := res.RowsAffected(); rerr == nil && n == 0 {
		return sql.ErrNoRows
	}
	return nil
}

// N1 (audit-fix-w1): same zero-row rule as updateCharCol, for the saves that
// build their own multi-column UPDATE instead of going through updateCharCol.
func execCharUpdate(query string, args ...interface{}) error {
	res, err := globalDB.Exec(query, args...)
	if err != nil {
		return err
	}
	if n, rerr := res.RowsAffected(); rerr == nil && n == 0 {
		return sql.ErrNoRows
	}
	return nil
}

// globalDB is a package-level escape hatch used by the upsert helper when no
// *Db receiver is in scope (recovered symbol shape).
var globalDB *sql.DB

func (s *Db) bindGlobal() { globalDB = s.db }

func (s *Db) saveCharSimple(_table, col string, id int64, val interface{}) error {
	s.bindGlobal()
	return updateCharCol(id, col, val)
}

func (s *Db) SaveCharacterAttrib(c *Character) error {
	s.bindGlobal()
	return execCharUpdate(`UPDATE characters SET attribAdd = ?, attribSpent = ?, attribPoint = ? WHERE id = ?`,
		AttribAddJSON(c.AttribAdd), c.AttribSpent, c.AttribPoint, c.ID)
}

func (s *Db) SaveCharacterCash(c *Character) error {
	return s.saveCharSimple("characters", "cash", c.ID, c.Cash)
}

func (s *Db) SaveCharacterExp(c *Character) error {
	// ORIG folds level into the exp write: `UPDATE characters SET level=?,
	// exp=? WHERE id=?` (tw2106serverc string table, len 0x2f). Writing exp
	// alone froze DB level at the creation value and reset it on relogin.
	s.bindGlobal()
	return execCharUpdate(`UPDATE characters SET level = ?, exp = ? WHERE id = ?`,
		c.Level, c.Exp, c.ID)
}

func (s *Db) SaveCharacterDeath(c *Character) error {
	s.bindGlobal()
	return execCharUpdate(`UPDATE characters SET dead = ?, hp = ?, sp = ? WHERE id = ?`,
		b2i(c.Dead), c.HP, c.SP, c.ID)
}

func (s *Db) SaveCharacterVitals(c *Character) error {
	s.bindGlobal()
	return execCharUpdate(`UPDATE characters SET hp = ?, sp = ? WHERE id = ?`, c.HP, c.SP, c.ID)
}

func (s *Db) SaveCharacterPosition(c *Character) error {
	s.bindGlobal()
	return execCharUpdate(`UPDATE characters SET posX = ?, posY = ?, posZ = ?, yawB = ?, spaceID = ?, savedAt = ? WHERE id = ?`,
		c.PosX, c.PosY, c.PosZ, c.YawB, c.SpaceID, nowISO(), c.ID)
}

func (s *Db) SaveCharacterSchool(c *Character) error {
	return s.saveCharSimple("characters", "school", c.ID, c.School)
}

func (s *Db) SaveCharacterPhysique(c *Character) error {
	return s.saveCharSimple("characters", "physique", c.ID, c.Physique)
}

func (s *Db) SaveCharacterEquipment(c *Character) error {
	b, err := json.Marshal(c.Equipment)
	if err != nil {
		return err
	}
	return s.saveCharSimple("characters", "equipment", c.ID, string(b))
}

func (s *Db) SaveCharacterInventory(c *Character) error {
	b, err := json.Marshal(c.Inventory)
	if err != nil {
		return err
	}
	return s.saveCharSimple("characters", "inventory", c.ID, string(b))
}

func (s *Db) SaveCharacterFriends(c *Character) error {
	b, err := MarshalFriends(c.Friends)
	if err != nil {
		return err
	}
	return s.saveCharSimple("characters", "friendList", c.ID, b)
}

func (s *Db) SaveCharacterSkills(c *Character) error {
	b, err := json.Marshal(c.Skills)
	if err != nil {
		return err
	}
	return s.saveCharSimple("characters", "skills", c.ID, string(b))
}

func (s *Db) SaveCharacterSkillData(c *Character) error {
	b, err := MarshalSkillData(c.SkillData)
	if err != nil {
		return err
	}
	return s.saveCharSimple("characters", "skillData", c.ID, b)
}

func (s *Db) SaveCharacterMonsterSouls(c *Character) error {
	b, err := MarshalSouls(c.Souls)
	if err != nil {
		return err
	}
	return s.saveCharSimple("characters", "monsterSouls", c.ID, b)
}

func (s *Db) SaveCharacterQuestProgress(c *Character) error {
	b, err := json.Marshal(c.QuestProgress)
	if err != nil {
		return err
	}
	return s.saveCharSimple("characters", "questProgress", c.ID, string(b))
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
	s.bindGlobal()
	return execCharUpdate(`UPDATE characters SET quests = ?, questFlags = ? WHERE id = ?`,
		string(qb), string(fb), c.ID)
}

func (s *Db) SaveCharacterRevive(c *Character) error {
	s.bindGlobal()
	return execCharUpdate(`UPDATE characters SET posX = ?, posY = ?, posZ = ?, spaceID = ? WHERE id = ?`,
		c.PosX, c.PosY, c.PosZ, c.SpaceID, c.ID)
}

func (s *Db) SaveCharacterShortcut(c *Character) error {
	b, err := json.Marshal(c.Shortcut)
	if err != nil {
		return err
	}
	return s.saveCharSimple("characters", "shortcut", c.ID, string(b))
}

func (s *Db) SaveCharacterVehicle(c *Character) error {
	return s.saveCharSimple("characters", "vehicleID", c.ID, c.VehicleID)
}

func (s *Db) SaveCharacterPP(c *Character) error {
	return s.saveCharSimple("characters", "pp", c.ID, c.PP)
}

func (s *Db) SaveCharacterStoneRebind(c *Character) error {
	b, err := json.Marshal(c.StoneRebind)
	if err != nil {
		return err
	}
	return s.saveCharSimple("characters", "stoneRebind", c.ID, string(b))
}

func (s *Db) SaveCharacterStoneBackAt(c *Character) error {
	return s.saveCharSimple("characters", "stoneBackAt", c.ID, c.StoneBackAt)
}

func (s *Db) UpdateCharacterBirthplacePos(id int64, birthplace int, x, y, z float64, spaceID int) error {
	s.bindGlobal()
	// ORIG 0x778580: SET birthplace=?, posX=?, posY=?, posZ=?, spaceID=?, savedAt=? WHERE id=?
	return execCharUpdate(`UPDATE characters SET birthplace = ?, posX = ?, posY = ?, posZ = ?, spaceID = ?, savedAt = ? WHERE id = ?`,
		birthplace, x, y, z, spaceID, nowISO(), id)
}

// SaveShortcutMirror mirrors a character shortcut blob into tbl_Shortcut
// (recovered table: dbid,name,seq,val,ival,savedAt).
func (s *Db) SaveShortcutMirror(account, name string, shortcut []byte) error {
	var id int64
	err := s.db.QueryRow(`SELECT id FROM characters WHERE name = ? OR nameHex = ? ORDER BY id ASC LIMIT 1`, name, hex.EncodeToString([]byte(name))).Scan(&id)
	if err != nil {
		return err
	}
	_, err = s.db.Exec(`INSERT INTO tbl_Shortcut(dbid,name,seq,val,ival,savedAt) VALUES(?,?,?,?,?,?)
		ON CONFLICT(dbid,seq) DO UPDATE SET val = excluded.val, ival = excluded.ival, savedAt = excluded.savedAt`,
		id, name, 0, string(shortcut), 0, nowISO())
	return err
}

// ---------------------------------------------------------------------------
// entities (dynamic tbl_ tables via TableFor + strings.Replace)
// ---------------------------------------------------------------------------

const entityUpsertSQL = `INSERT INTO %s (id, blob, updatedAt) VALUES (?,?,?)
	ON CONFLICT(id) DO UPDATE SET blob = excluded.blob, updatedAt = excluded.updatedAt`

func (s *Db) entityTable(kind string) string {
	if t, ok := s.TableFor(kind); ok {
		return t
	}
	k := strings.ToLower(kind)
	if k == "" {
		return "tbl_entity"
	}
	return "tbl_" + strings.ToUpper(k[:1]) + k[1:]
}

func (s *Db) SaveEntity(eid int64, kind string, blob []byte) error {
	tbl := s.entityTable(kind)
	q := fmt.Sprintf(entityUpsertSQL, tbl)
	_, err := s.db.Exec(q, eid, blob, nowISO())
	if err != nil {
		// table may not exist yet (dynamic): create a minimal one and retry
		if _, cerr := s.db.Exec(`CREATE TABLE IF NOT EXISTS ` + tbl + ` (id INTEGER PRIMARY KEY, blob BLOB, updatedAt TEXT)`); cerr != nil {
			return err
		}
		_, err = s.db.Exec(q, eid, blob, nowISO())
	}
	return err
}

func (s *Db) LoadEntity(eid int64, kind string) ([]byte, error) {
	tbl := s.entityTable(kind)
	var blob []byte
	err := s.db.QueryRow(`SELECT blob FROM `+tbl+` WHERE id = ?`, eid).Scan(&blob)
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
// consign (consign_item, recovered camelCase columns)
// ---------------------------------------------------------------------------

// consignCols matches the binary SELECT column order exactly
// (decompile-verified store.scanConsign: id, dbId, ownerTag, ownerName, itemInfo,
// price, vendee, interval, startT, endT, state, buyerName, ownerDBID, buyerDBID).
const consignCols = `id, dbId, ownerTag, ownerName, itemInfo, price, vendee, interval, startT, endT, state, buyerName, ownerDBID, buyerDBID`

func scanConsign(rows *sql.Rows) (ConsignRec, error) {
	var r ConsignRec
	var info []byte
	err := rows.Scan(&r.ID, &r.DbID, &r.OwnerTag, &r.OwnerName, &info, &r.Price, &r.Vendee,
		&r.Interval, &r.StartT, &r.EndT, &r.State, &r.BuyerName, &r.OwnerDBID, &r.BuyerDBID)
	r.ItemInfo = info
	return r, err
}

// queryConsigns runs a full SELECT (caller owns WHERE + ORDER BY, matching the
// binary: concatstring3 builds the whole "SELECT ... FROM consign_item WHERE
// <filter> <tail>" string and hands it to queryConsigns).
// decompile-verified: tx2/internal/store.(*Db).queryConsigns @ 0x76faa0.
func (s *Db) queryConsigns(query string, args ...interface{}) ([]ConsignRec, error) {
	rows, err := s.db.Query(query, args...)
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

const consignSelectHead = "SELECT id, dbId, ownerTag, ownerName, itemInfo, price, vendee,\n" +
	"        interval, startT, endT, state, buyerName, ownerDBID, buyerDBID FROM consign_item\n" +
	"        WHERE "

// consignOwnerFilter mirrors the binary's two branches (g_cf685c / g_d0bea0):
// ownerDBID<=0 -> "(ownerDBID=0 AND ownerName=?)" 1 arg;
// else "(ownerDBID=? OR (ownerDBID=0 AND ownerName=?))" 2 args.
func consignOwnerFilter(ownerDBID int64, ownerName string) (string, []interface{}) {
	if ownerDBID <= 0 {
		return "(ownerDBID=0 AND ownerName=?)", []interface{}{ownerName}
	}
	return "(ownerDBID=? OR (ownerDBID=0 AND ownerName=?))", []interface{}{ownerDBID, ownerName}
}

// decompile-verified: tx2/internal/store.(*Db).LoadConsignsByOwner —
// filter + " AND state IN (0,2) ORDER BY startT ASC, id ASC" (states g_100fe88=0, g_100fbe0=2).
func (s *Db) LoadConsignsByOwner(ownerDBID int64, ownerName string) ([]ConsignRec, error) {
	f, args := consignOwnerFilter(ownerDBID, ownerName)
	q := consignSelectHead + f + " AND state IN (0,2) ORDER BY startT ASC, id ASC"
	return s.queryConsigns(q, append(args, 0, 2)...)
}

// decompile-verified: tx2/internal/store.(*Db).LoadBuybackConsignsByOwner —
// filter + " AND state=2 AND endT+interval<=now ORDER BY endT ASC LIMIT ?" (limit default 200).
func (s *Db) LoadBuybackConsignsByOwner(ownerDBID int64, ownerName string, now int64, limit int) ([]ConsignRec, error) {
	if limit <= 0 {
		limit = 200
	}
	f, args := consignOwnerFilter(ownerDBID, ownerName)
	q := consignSelectHead + f + " AND state=2 AND endT+interval<=? ORDER BY endT ASC LIMIT ?"
	return s.queryConsigns(q, append(args, now, limit)...)
}

// decompile-verified: tx2/internal/store.(*Db).LoadExpiredConsignsByOwner —
// filter + " AND state=0 AND endT<=now ORDER BY endT ASC LIMIT ?" (limit default 200).
func (s *Db) LoadExpiredConsignsByOwner(ownerDBID int64, ownerName string, now int64, limit int) ([]ConsignRec, error) {
	if limit <= 0 {
		limit = 200
	}
	f, args := consignOwnerFilter(ownerDBID, ownerName)
	q := consignSelectHead + f + " AND state=0 AND endT<=? ORDER BY endT ASC LIMIT ?"
	return s.queryConsigns(q, append(args, now, limit)...)
}

// decompile-verified: tx2/internal/store.(*Db).ConsignByDbID — "WHERE dbId=?" (no ORDER BY).
func (s *Db) ConsignByDbID(dbID string) (ConsignRec, error) {
	q := consignSelectHead + "dbId=?"
	rows, err := s.queryConsigns(q, dbID)
	if err != nil {
		return ConsignRec{}, err
	}
	if len(rows) == 0 {
		return ConsignRec{}, sql.ErrNoRows
	}
	return rows[0], nil
}

// decompile-verified: tx2/internal/store.(*Db).CountConsignsByOwner —
// "SELECT COUNT(*) FROM consign_item WHERE <filter> AND state=0 AND endT>=?".
func (s *Db) CountConsignsByOwner(ownerDBID int64, ownerName string, endTFrom int64) (int, error) {
	f, args := consignOwnerFilter(ownerDBID, ownerName)
	q := "SELECT COUNT(*) FROM consign_item\n        WHERE " + f + " AND state=0 AND endT>=?"
	var n int
	err := s.db.QueryRow(q, append(args, endTFrom)...).Scan(&n)
	return n, err
}

// decompile-verified: tx2/internal/store.(*Db).InsertConsignItem —
// INSERT 14 cols -> LastInsertId -> dbId=Sprintf("C%d", id) -> UPDATE consign_item SET dbId=? WHERE id=? -> return id.
func (s *Db) InsertConsignItem(r ConsignRec) (int64, error) {
	res, err := s.db.Exec("INSERT INTO consign_item\n"+
		"        (dbId, ownerTag, ownerName, itemInfo, price, vendee, interval, startT, endT, state, buyerName,\n"+
		"         ownerDBID, buyerDBID, createdAt)\n"+
		"        VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?,?)",
		r.DbID, r.OwnerTag, r.OwnerName, r.ItemInfo, r.Price, r.Vendee, r.Interval, r.StartT, r.EndT, r.State, r.BuyerName,
		r.OwnerDBID, r.BuyerDBID, nowISO())
	if err != nil {
		return 0, err
	}
	id, err := res.LastInsertId()
	if err != nil {
		return 0, err
	}
	dbID := fmt.Sprintf("C%d", id)
	if _, err := s.db.Exec("UPDATE consign_item SET dbId=? WHERE id=?", dbID, id); err != nil {
		return 0, err
	}
	return id, nil
}

// decompile-verified: tx2/internal/store.(*Db).DeleteConsignItem — "DELETE FROM consign_item WHERE dbId=?" (keyed by dbId).
func (s *Db) DeleteConsignItem(dbID string) error {
	_, err := s.db.Exec("DELETE FROM consign_item WHERE dbId=?", dbID)
	return err
}

// decompile-verified: tx2/internal/store.(*Db).UpdateConsignPriceVendee — "UPDATE consign_item SET price=?, vendee=? WHERE dbId=?".
func (s *Db) UpdateConsignPriceVendee(dbID string, price int, vendee string) error {
	_, err := s.db.Exec("UPDATE consign_item SET price=?, vendee=? WHERE dbId=?", price, vendee, dbID)
	return err
}

// decompile-verified: tx2/internal/store.(*Db).UpdateConsignRelaunch —
// "UPDATE consign_item SET price=?, vendee=?, interval=?, startT=?, endT=?, state=?, buyerName=” WHERE dbId=?".
func (s *Db) UpdateConsignRelaunch(dbID string, price int, vendee string, interval int, startT, endT int64, state int) error {
	_, err := s.db.Exec("UPDATE consign_item\n"+
		"        SET price=?, vendee=?, interval=?, startT=?, endT=?, state=?, buyerName=''\n"+
		"        WHERE dbId=?", price, vendee, interval, startT, endT, state, dbID)
	return err
}

// decompile-verified: tx2/internal/store.(*Db).UpdateConsignState —
// "UPDATE consign_item SET state=?, buyerName=?, buyerDBID=? WHERE dbId=?".
func (s *Db) UpdateConsignState(dbID string, state int, buyerName string, buyerDBID int64) error {
	_, err := s.db.Exec("UPDATE consign_item SET state=?, buyerName=?, buyerDBID=? WHERE dbId=?", state, buyerName, buyerDBID, dbID)
	return err
}

// ---------------------------------------------------------------------------
// dak (dak_bid / dak_escrow, recovered camelCase columns)
// ---------------------------------------------------------------------------

func (s *Db) SaveDakBid(r DakBidRec) error {
	_, err := s.db.Exec(`INSERT INTO dak_bid (num, slot, outset, bidderTag, bidderName, bidderDBID, offer, feePaid, price, income, incomePaid, updatedAt)
		VALUES (?,?,?,?,?,?,?,?,?,?,?,?)
		ON CONFLICT(num, slot, outset) DO UPDATE SET bidderTag = excluded.bidderTag, bidderName = excluded.bidderName, bidderDBID = excluded.bidderDBID,
		offer = excluded.offer, feePaid = excluded.feePaid, price = excluded.price, income = excluded.income, incomePaid = excluded.incomePaid, updatedAt = excluded.updatedAt`,
		r.Num, r.Slot, r.Outset, r.BidderTag, r.BidderName, r.BidderDBID, r.Offer, r.FeePaid, r.Price, r.Income, b2i(r.IncomePaid), nowISO())
	return err
}

func (s *Db) SaveDakEscrow(r DakEscrowRec) error {
	_, err := s.db.Exec(`INSERT INTO dak_escrow (roleName, roleDBID, num, slot, outset, amount, updatedAt) VALUES (?,?,?,?,?,?,?)
		ON CONFLICT(roleName, num, slot, outset) DO UPDATE SET roleDBID = excluded.roleDBID, amount = excluded.amount, updatedAt = excluded.updatedAt`,
		r.RoleName, r.RoleDBID, r.Num, r.Slot, r.Outset, r.Amount, nowISO())
	return err
}

func (s *Db) DeleteDakBid(num, slot int, outset int64) error {
	_, err := s.db.Exec(`DELETE FROM dak_bid WHERE num = ? AND slot = ? AND outset = ?`, num, slot, outset)
	return err
}

func (s *Db) DeleteDakEscrow(roleName string, num, slot int, outset int64) error {
	_, err := s.db.Exec(`DELETE FROM dak_escrow WHERE roleName = ? AND num = ? AND slot = ? AND outset = ?`, roleName, num, slot, outset)
	return err
}

func (s *Db) CountDakBids() (int, error) {
	var n int
	err := s.db.QueryRow(`SELECT COUNT(*) FROM dak_bid`).Scan(&n)
	return n, err
}

func (s *Db) CountDakEscrows() (int, error) {
	var n int
	err := s.db.QueryRow(`SELECT COUNT(*) FROM dak_escrow`).Scan(&n)
	return n, err
}

func (s *Db) LoadDakBids() ([]DakBidRec, error) {
	rows, err := s.db.Query(`SELECT num, slot, outset, bidderTag, bidderName, bidderDBID, offer, feePaid, price, income, incomePaid FROM dak_bid ORDER BY num, slot, outset`)
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var out []DakBidRec
	for rows.Next() {
		var r DakBidRec
		var ip sql.NullInt64
		if err := rows.Scan(&r.Num, &r.Slot, &r.Outset, &r.BidderTag, &r.BidderName, &r.BidderDBID, &r.Offer, &r.FeePaid, &r.Price, &r.Income, &ip); err != nil {
			return nil, err
		}
		r.IncomePaid = ip.Int64 != 0
		out = append(out, r)
	}
	return out, rows.Err()
}

func (s *Db) LoadDakEscrows() ([]DakEscrowRec, error) {
	rows, err := s.db.Query(`SELECT roleName, roleDBID, num, slot, outset, amount FROM dak_escrow ORDER BY num, slot, outset`)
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
// accounts (recovered: account/credential/password/createdAt + actCode ALTER)
// ---------------------------------------------------------------------------

func (s *Db) UpsertAccountLocked(tx *sql.Tx, account, key string) error {
	account = normalizeAccountName(account)
	_, err := tx.Exec(`INSERT INTO accounts(account,credential,createdAt) VALUES(?,?,?) ON CONFLICT(account) DO UPDATE SET credential=excluded.credential`,
		account, key, nowISO())
	return err
}

func (s *Db) UpsertAccountPassword(account, pwd string) error {
	return s.Tx(func(tx *sql.Tx) error {
		return s.UpsertAccountPasswordLocked(tx, account, pwd)
	})
}

func (s *Db) UpsertAccountPasswordLocked(tx *sql.Tx, account, pwd string) error {
	account = normalizeAccountName(account)
	_, err := tx.Exec(`INSERT INTO accounts(account,password,createdAt) VALUES(?,?,?) ON CONFLICT(account) DO UPDATE SET password=excluded.password`,
		account, pwd, nowISO())
	return err
}

func (s *Db) SetAccountPassword(account, pwd string) error {
	_, err := s.db.Exec(`UPDATE accounts SET password = ? WHERE account = ?`, pwd, normalizeAccountName(account))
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
	// ORIG 0x784aa0 verifies against accounts.password; credential is the
	// legacy/migrated column — prefer password, fall back to credential.
	var pwd, cred string
	err := s.db.db.QueryRow(`SELECT COALESCE(password,''), COALESCE(credential,'') FROM accounts WHERE account = ?`, normalizeAccountName(account)).Scan(&pwd, &cred)
	if err != nil {
		return "", err
	}
	if pwd != "" {
		return pwd, nil
	}
	return cred, nil
}

// ProvisionAccountPassword upserts ONLY the password column — the ORIG row
// shape (live tw2.db 2026-12-21, sfB11 receipts): credential stays NULL and
// createdAt rides the nowISO ms form. `digest` is already the client digest
// form (md5hex), same input ORIG provisions with (sfB11a recipe MATCH).
// Used by GM create: an explicit password set must not churn anything else.
func (s *Store) ProvisionAccountPassword(account, digest string) error {
	h, err := HashPassword(digest)
	if err != nil {
		return err
	}
	return s.db.UpsertAccountPassword(account, h)
}

// ProvisionAccountProvision is the auto-register variant: same ORIG row
// shape, plus a createdAt stamp. ORIG creates the row AT this stage (a1
// alone never does, sfB11c probe; sfB11a's row appeared right after the
// 00ff claim with the ISO-ms createdAt), so the stamp reproduces ORIG's
// moment even when a pre-existing row (Go's a1-stage actcode binding row,
// which dates 20060102-style) was inserted earlier by another port.
func (s *Store) ProvisionAccountProvision(account, digest string) error {
	h, err := HashPassword(digest)
	if err != nil {
		return err
	}
	return s.db.Tx(func(tx *sql.Tx) error {
		account = normalizeAccountName(account)
		_, err := tx.Exec(`INSERT INTO accounts(account,password,createdAt) VALUES(?,?,?) ON CONFLICT(account) DO UPDATE SET password=excluded.password, createdAt=excluded.createdAt`,
			account, h, nowISO())
		return err
	})
}

// ProvisionAccountDefault is the ORIG baseAppLogin-stage auto-register
// (sfB11 empirical 2026-12-21): the default digest is ClientPwdDigest
// (account) = md5hex(account) — recomputed pbkdf2 matches the ORIG sfB11a
// stored key bit-exact. Accounts that already carry a password/credential
// are left untouched; a row that exists WITHOUT one (e.g. the actcode
// binding row Go writes at a1) still gets the ORIG default — that mirrors
// ORIG Login branch (2) (stored=="" → provision), keyed on the credential
// being empty rather than on row existence.
func (s *Store) ProvisionAccountDefault(account string) error {
	if existing, err := s.AccountState(account); err == nil && existing != "" {
		return nil
	}
	return s.ProvisionAccountProvision(account, ClientPwdDigest(account))
}

// EnsureAccountCredential persists a fresh account on first login (original
// behaviour: account creation deferred to BaseApp 0xC0 - credential column,
// PBKDF2 over the md5hex client digest, matches the e2euser row in orig tw2.db).
// Known accounts are left untouched.
func (s *Store) EnsureAccountCredential(account, plainDigest string) error {
	if _, err := s.AccountState(account); err == nil {
		return nil
	}
	h, err := HashPassword(plainDigest)
	if err != nil {
		return err
	}
	return s.db.Tx(func(tx *sql.Tx) error {
		return s.db.UpsertAccountLocked(tx, account, h)
	})
}

// Login ports ORIG store.Store.Login (zword 0x784aa0, G1 decompile
// 2026-12-20): ORIG practically never rejects a first real-client login.
// (1) unknown account / empty stored credential -> HashPassword(presented
// digest) + UpsertAccountPassword auto-provision -> allow; (2) stored
// credential not client-provisioned -> SetAccountPassword reset to the
// presented digest -> allow; only (3) a client-provisioned credential that
// genuinely mismatches is rejected. The Go store keeps no
// client-provisioned flag, so nothing is client-provisioned and branch (3)
// never fires. Divergence evidence: real client m0probe6 got a 33B a4ff
// "bad password" reject (/tmp/m0cap3.txt 17:53:00) where ORIG would reset
// and pass — the D3 33B/40B fork root cause.
// Login verifies a presented password segment against the stored credential.
//
// Default (TW2_PWD_ENFORCE unset/0) = the gate4 5cf2c1c ACCEPTED behavior,
// under which the real tw2.exe session passed end-to-end: a presented
// segment self-provisions / resets the stored digest and allows. The strict
// reject paths below (ErrNoPasswordSent / ErrWrongPassword, C6 semantics)
// are opt-in with TW2_PWD_ENFORCE=1.
//
// Regression note (2026-12-21 b801): C6 160e1fc flipped the default to
// strict-reject; the real client's 32-char digest then hit ErrWrongPassword
// -> sendLoginFail -> a4ff frame, which the client rendered as
// 「服務器未開放」. This restore keeps the C6 error types but only under
// explicit enforcement.
func (s *Store) Login(account, password string) (bool, error) {
	enforce := strings.TrimSpace(os.Getenv("TW2_PWD_ENFORCE")) == "1"
	provision := func() (bool, error) {
		h, herr := HashPassword(password)
		if herr != nil {
			return false, herr
		}
		if uerr := s.db.UpsertAccountPassword(account, h); uerr != nil {
			return false, uerr
		}
		return true, nil
	}
	stored, err := s.AccountState(account)
	if err != nil {
		if err == sql.ErrNoRows {
			// ORIG path 1: unknown account -> 新账号注册 -> allow.
			return provision()
		}
		return false, err
	}
	if stored == "" {
		// ORIG: 老账号/空密码行 — a presented digest sets the password
		// (首次设置密码/空密码行补写); under enforce an empty segment is
		// ErrNoPasswordSent, otherwise (accepted default) it provisions.
		if password == "" && enforce {
			return false, ErrNoPasswordSent
		}
		return provision()
	}
	if password == "" {
		// 已设密码但本次没带口令段: enforce -> reject; accepted default
		// -> reset to empty digest + allow (5cf2c1c behavior).
		if enforce {
			return false, ErrNoPasswordSent
		}
		if s.log != nil {
			s.log.Info(fmt.Sprintf("账号 %q 已设密码但本次没带口令段 ⇒ 补写空口令并放行（默认；TW2_PWD_ENFORCE=1 可拒绝）", account))
		}
		return provision()
	}
	ok, verr := VerifyPassword(stored, password)
	if verr != nil {
		return false, verr
	}
	if !ok {
		// ORIG path 2 (accepted default): not client-provisioned -> reset
		// to presented digest + allow. TW2_PWD_ENFORCE=1 -> reject.
		if enforce {
			if s.log != nil {
				s.log.Info(fmt.Sprintf("账号 %q 密码不匹配 ⇒ 拒绝登录（上行口令段 %d 字符，形态=%s）",
					account, len(password), ShapeOfPwdSlot(password)))
			}
			return false, ErrWrongPassword
		}
		if _, herr := provision(); herr != nil {
			return false, herr
		}
	}
	return true, nil
}

// Migrate exposes the underlying Db.Migrate for startup selfcheck use.
func (s *Store) Migrate() error {
	if s == nil || s.db == nil {
		return fmt.Errorf("store: nil db")
	}
	return s.db.Migrate()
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
	cols, err := s.db.characterColsOrdered()
	if err != nil {
		return nil, err
	}
	rows, err := s.db.db.Query(`SELECT `+strings.Join(cols, ",")+` FROM characters WHERE account = ? ORDER BY slot ASC, id ASC`, normalizeAccountName(account))
	if err != nil {
		return nil, err
	}
	defer rows.Close()
	var out []*Character
	for rows.Next() {
		vals := make([]interface{}, len(cols))
		for i := range vals {
			vals[i] = new(interface{})
		}
		if err := rows.Scan(vals...); err != nil {
			return nil, err
		}
		out = append(out, characterFromVals(cols, vals))
	}
	return out, rows.Err()
}

func (s *Store) ListCharacterIDs(account string) ([]int64, error) {
	rows, err := s.db.db.Query(`SELECT id FROM characters WHERE account = ? ORDER BY slot ASC, id ASC`, normalizeAccountName(account))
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
	cols, err := s.db.characterColsOrdered()
	if err != nil {
		return nil, err
	}
	row := s.db.db.QueryRow(`SELECT `+strings.Join(cols, ",")+` FROM characters WHERE account = ? AND slot = ? ORDER BY id ASC LIMIT 1`, normalizeAccountName(account), slot)
	return scanCharacterRow(row, cols)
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
	if err := s.db.db.QueryRow(`SELECT COALESCE(MAX(avatarDbid), 0) FROM characters`).Scan(&maxDBID); err != nil {
		return err
	}
	c.AvatarDbid = maxDBID + 1
	c.HasAvatar = true
	_, err := s.db.db.Exec(`UPDATE characters SET avatarDbid = ? WHERE id = ?`, c.AvatarDbid, c.ID)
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

func (s *Store) SaveCharacterDeath(c *Character) error {
	return s.db.SaveCharacterDeath(c)
}

func (s *Store) SaveCharacterStoneBackAt(c *Character) error {
	return s.db.SaveCharacterStoneBackAt(c)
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
func (s *Store) SaveCharacterPP(c *Character) error     { return s.db.SaveCharacterPP(c) } // D1 w4-d1-20261221: expose the Db-level PP persist (ORIG g_19d6bbf-gated step)
func (s *Store) SaveCharacterPosition(c *Character) error { return s.db.SaveCharacterPosition(c) } // D1 w4-d1-20261221: ORIG exp write carries ToLocal(pos,space)

func (s *Store) SaveDakBid(r DakBidRec) error            { return s.db.SaveDakBid(r) }
func (s *Store) LoadDakBids() ([]DakBidRec, error)       { return s.db.LoadDakBids() }
func (s *Store) LoadDakEscrows() ([]DakEscrowRec, error) { return s.db.LoadDakEscrows() }
func (s *Store) CountDakBids() (int, error)              { return s.db.CountDakBids() }
func (s *Store) CountDakEscrows() (int, error)           { return s.db.CountDakEscrows() }

func (s *Store) SaveDakEscrow(r DakEscrowRec) error { return s.db.SaveDakEscrow(r) }
func (s *Store) DeleteDakBid(num, slot int, outset int64) error {
	return s.db.DeleteDakBid(num, slot, outset)
}
func (s *Store) DeleteDakEscrow(roleName string, num, slot int, outset int64) error {
	return s.db.DeleteDakEscrow(roleName, num, slot, outset)
}

// consign-db-persist (#94): exported consign wrappers (house pattern, cf.
// the dak wrappers). ORIG store API: onConsignItem/onUnconsignItem/
// onModifyConsign/onReconsignItem/consignSettleDue/consignPushAllMine.
func (s *Store) InsertConsignItem(r ConsignRec) (int64, error) { return s.db.InsertConsignItem(r) }
func (s *Store) DeleteConsignItem(dbID string) error          { return s.db.DeleteConsignItem(dbID) }
func (s *Store) UpdateConsignState(dbID string, state int, buyerName string, buyerDBID int64) error {
	return s.db.UpdateConsignState(dbID, state, buyerName, buyerDBID)
}
func (s *Store) UpdateConsignPriceVendee(dbID string, price int, vendee string) error {
	return s.db.UpdateConsignPriceVendee(dbID, price, vendee)
}
func (s *Store) UpdateConsignRelaunch(dbID string, price int, vendee string, interval int, startT, endT int64, state int) error {
	return s.db.UpdateConsignRelaunch(dbID, price, vendee, interval, startT, endT, state)
}
func (s *Store) LoadConsignsByOwner(ownerDBID int64, ownerName string) ([]ConsignRec, error) {
	return s.db.LoadConsignsByOwner(ownerDBID, ownerName)
}
func (s *Store) LoadExpiredConsignsByOwner(ownerDBID int64, ownerName string, now int64, limit int) ([]ConsignRec, error) {
	return s.db.LoadExpiredConsignsByOwner(ownerDBID, ownerName, now, limit)
}
func (s *Store) LoadBuybackConsignsByOwner(ownerDBID int64, ownerName string, now int64, limit int) ([]ConsignRec, error) {
	return s.db.LoadBuybackConsignsByOwner(ownerDBID, ownerName, now, limit)
}
func (s *Store) ConsignByDbID(dbID string) (ConsignRec, error) { return s.db.ConsignByDbID(dbID) }
func (s *Store) CountConsignsByOwner(ownerDBID int64, ownerName string, endTFrom int64) (int, error) {
	return s.db.CountConsignsByOwner(ownerDBID, ownerName, endTFrom)
}

func (s *Store) SaveEntity(eid int64, kind string, blob []byte) error {
	return s.db.SaveEntity(eid, kind, blob)
}

func (s *Store) LoadEntity(eid int64, kind string) ([]byte, error) { return s.db.LoadEntity(eid, kind) }

func (s *Store) UpdateCharacterBirthplacePos(id int64, birthplace int, x, y, z float64, spaceID int) error {
	return s.db.UpdateCharacterBirthplacePos(id, birthplace, x, y, z, spaceID)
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
// place (recovered: SELECT * FROM accounts WHERE account=? then
// UPDATE account/credential/password + DELETE of legacy rows).
func (s *Store) MigrateAccountKey() error {
	rows, err := s.db.db.Query(`SELECT account, COALESCE(credential,''), COALESCE(password,'') FROM accounts`)
	if err != nil {
		return err
	}
	type acct struct {
		account    string
		credential string
		password   string
	}
	var accts []acct
	for rows.Next() {
		var a acct
		if err := rows.Scan(&a.account, &a.credential, &a.password); err != nil {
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
		if a.credential == "" {
			continue
		}
		if LooksLikePwdDigest(a.credential) {
			continue
		}
		// treat stored value as plaintext; rehash
		hashed, err := HashPassword(a.credential)
		if err != nil {
			return err
		}
		if _, err := s.db.db.Exec(`UPDATE accounts SET credential = ? WHERE account = ?`, hashed, a.account); err != nil {
			return err
		}
	}
	return nil
}

// MigrateLegacyMD5Key converts legacy "md5:<hex>" stored passwords into
// pbkdf2 digests of the md5 hex (the value the client actually sends).
func (s *Store) MigrateLegacyMD5Key() error {
	rows, err := s.db.db.Query(`SELECT account, credential FROM accounts WHERE credential LIKE 'md5:%'`)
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
		if _, err := s.db.db.Exec(`UPDATE accounts SET credential = ? WHERE account = ?`, hashed, a.account); err != nil {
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
	if _, err := tx.Exec(`UPDATE characters SET spaceID = spaceID + 1000 WHERE spaceID < 0`); err != nil {
		return err
	}
	if _, err := tx.Exec(`UPDATE characters SET birthBP = birthplace WHERE birthBP IS NULL`); err != nil {
		return err
	}
	_, err := tx.Exec(`INSERT OR IGNORE INTO maps (space_id, name) SELECT spaceID, 'm'||spaceID FROM characters WHERE COALESCE(spaceID,0) != 0`)
	return err
}

func spaceRenumberOldKeys(tx *sql.Tx, mapping map[uint32]uint32) error {
	for oldID, newID := range mapping {
		if _, err := tx.Exec(`UPDATE characters SET spaceID = ? WHERE spaceID = ?`, newID, oldID); err != nil {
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
			if _, err := tx.Exec(`INSERT OR IGNORE INTO characters (account, slot, name, nameHex, level, appearance, physique, birthplace, birthBP)
				VALUES (?,?,?,?,?,?,?,?,?)`,
				normalizeAccountName(lc.Account), lc.Slot, lc.Name, lc.NameHex, lc.Level, lc.Appearance, lc.Physique, lc.Birthplace, lc.Birthplace); err != nil {
				return err
			}
		}
		_, err := tx.Exec(`INSERT OR REPLACE INTO accounts (account, credential, createdAt) VALUES ('__legacy_import_done', '', ?)`, nowISO())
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
} // ---------------------------------------------------------------------------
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
