package store

// C6 semantic-audit slice tests: each case pins an ORIG-parity fix found in
// the audit (audit/c6, 2026-12-21). Bit-form anchors from decompiled ORIG.

import (
	"os"
	"regexp"
	"strings"
	"testing"
)

func newC6Store(t *testing.T) *Store {
	t.Helper()
	s, err := New(nil, t.TempDir()+"/c6.db", "")
	if err != nil {
		t.Fatalf("New: %v", err)
	}
	t.Cleanup(func() { _ = s.Close() })
	return s
}

// ORIG 0x7846c0: ASCII-printable trimmed names pass through; non-ASCII hex
// encodes under "acc_"; >32 bytes hex-encode too.
func TestNormalizeAccountNameORIG(t *testing.T) {
	cases := []struct{ in, want string }{
		{"  vincent  ", "vincent"},
		{"文", "acc_e69687"},
		{"user_1-A", "user_1-A"},
		{strings.Repeat("a", 33), "acc_" + strings.Repeat("61", 33)},
		{"", ""},
	}
	for _, c := range cases {
		if got := normalizeAccountName(c.in); got != c.want {
			t.Errorf("normalizeAccountName(%q)=%q want %q", c.in, got, c.want)
		}
	}
}

// ORIG 0x7898a0: layout 2006-01-02T15:04:05.000Z, local wall clock.
func TestNowISOFormat(t *testing.T) {
	re := regexp.MustCompile(`^\d{4}-\d{2}-\d{2}T\d{2}:\d{2}:\d{2}\.\d{3}Z$`)
	got := nowISO()
	if !re.MatchString(got) {
		t.Fatalf("nowISO()=%q does not match ORIG layout", got)
	}
}

// ORIG 0x77c420: bool true/false, float 'g' -1.
func TestAsStringORIG(t *testing.T) {
	if asString(true) != "true" || asString(false) != "false" {
		t.Fatalf("bool form: %q %q", asString(true), asString(false))
	}
	if asString(float64(120)) != "120" {
		t.Fatalf("float form %q", asString(float64(120)))
	}
	if asString(float64(0.5)) != "0.5" {
		t.Fatalf("float g-form %q", asString(float64(0.5)))
	}
}

// ORIG 0x7856e0 labels.
func TestShapeOfPwdSlotORIG(t *testing.T) {
	md5hex := strings.Repeat("0123456789abcdef", 2)
	cases := []struct{ in, want string }{
		{"", "空"},
		{md5hex, "md5(32 位小写 hex)"},
		{"short", "非 md5 明文/其它（5 字符）"},
		{strings.Repeat("g", 32), "非 md5 明文/其它（32 字符）"},
		{"pbkdf2-sha256$600000$x$y", "本服务端哈希（不该出现在上行里）"},
	}
	for _, c := range cases {
		if got := ShapeOfPwdSlot(c.in); got != c.want {
			t.Errorf("ShapeOfPwdSlot(%q)=%q want %q", c.in, got, c.want)
		}
	}
}

// ORIG 0x76d0a0: refuse to wipe the act_codes table.
func TestReplaceActCodesEmptyGuard(t *testing.T) {
	s := newC6Store(t)
	if err := s.db.ReplaceActCodes(nil); err == nil || !strings.Contains(err.Error(), "码表为空") {
		t.Fatalf("empty ReplaceActCodes err=%v", err)
	}
}

// ORIG 0x76dd60: refuse owner-less actcode rows.
func TestSetAccountActCodeEmptyGuard(t *testing.T) {
	s := newC6Store(t)
	if err := s.db.SetAccountActCode("   ", "CODE1", nowISO()); err == nil || !strings.Contains(err.Error(), "账号名为空") {
		t.Fatalf("empty SetAccountActCode err=%v", err)
	}
	if err := s.db.SetAccountActCode(" v ", "CODE1", nowISO()); err != nil {
		t.Fatalf("SetAccountActCode v: %v", err)
	}
}

// ORIG 0x76dbe0: batch != "" gates WHERE usedAt IS NULL.
func TestCountActCodesBatchGate(t *testing.T) {
	s := newC6Store(t)
	if _, err := s.SQLDB().Exec(`INSERT INTO act_codes(code,batch,createdAt,usedAt,usedBy) VALUES('A','b1','t',NULL,''),('B','b1','t','1','v'),('C','b1','t','0','')`); err != nil {
		if !strings.Contains(err.Error(), "no such table") {
			t.Fatalf("insert: %v", err)
		}
		if err := s.db.Migrate(); err != nil {
			t.Fatalf("migrate: %v", err)
		}
		if _, err := s.SQLDB().Exec(`INSERT INTO act_codes(code,batch,createdAt,usedAt,usedBy) VALUES('A','b1','t',NULL,''),('B','b1','t','1','v'),('C','b1','t','0','')`); err != nil {
			t.Fatalf("insert2: %v", err)
		}
	}
	n, err := s.db.CountActCodes("b1")
	if err != nil {
		t.Fatalf("CountActCodes: %v", err)
	}
	if n != 1 { // only usedAt IS NULL counts (ORIG bit-form)
		t.Fatalf("CountActCodes(b1)=%d want 1", n)
	}
	nall, err := s.db.CountActCodes("")
	if err != nil {
		t.Fatalf("CountActCodes empty: %v", err)
	}
	if nall != 3 {
		t.Fatalf("CountActCodes()=%d want 3", nall)
	}
}

// ORIG 0x784aa0 login paths. Accepted default (TW2_PWD_ENFORCE unset):
// self-provision/reset + allow (gate4 5cf2c1c real-client accepted
// behavior). Strict reject semantics (ErrNoPasswordSent / ErrWrongPassword)
// are opt-in with TW2_PWD_ENFORCE=1.
func TestLoginORIGPaths(t *testing.T) {
	s := newC6Store(t)
	// unknown account -> provision
	ok, err := s.Login("freshacct", ClientPwdDigest("pw"))
	if err != nil || !ok {
		t.Fatalf("fresh login: ok=%v err=%v", ok, err)
	}
	// accepted default: empty segment -> provision + allow
	if ok, err := s.Login("freshacct", ""); err != nil || !ok {
		t.Fatalf("default empty segment: ok=%v err=%v", ok, err)
	}
	// accepted default: wrong digest -> reset to presented digest + allow
	if ok, err := s.Login("freshacct", ClientPwdDigest("other")); err != nil || !ok {
		t.Fatalf("default bad digest: ok=%v err=%v", ok, err)
	}
	// right digest -> pass
	if ok, err := s.Login("freshacct", ClientPwdDigest("pw")); err != nil || !ok {
		t.Fatalf("good digest: ok=%v err=%v", ok, err)
	}
	// strict opt-in TW2_PWD_ENFORCE=1 -> C6 reject semantics
	os.Setenv("TW2_PWD_ENFORCE", "1")
	defer os.Unsetenv("TW2_PWD_ENFORCE")
	if _, err := s.Login("freshacct", ""); err != ErrNoPasswordSent {
		t.Fatalf("enforce=1 empty segment err=%v want ErrNoPasswordSent", err)
	}
	if _, err := s.Login("freshacct", ClientPwdDigest("other")); err != ErrWrongPassword {
		t.Fatalf("enforce=1 bad digest err=%v want ErrWrongPassword", err)
	}
	if ok, err := s.Login("freshacct", ClientPwdDigest("pw")); err != nil || !ok {
		t.Fatalf("enforce=1 good digest: ok=%v err=%v", ok, err)
	}
	os.Unsetenv("TW2_PWD_ENFORCE")
	// default again: after the enforce-mode failures above the stored
	// digest is still ClientPwdDigest("pw"); a bad digest resets + allows
	if ok, err := s.Login("freshacct", ClientPwdDigest("zzz")); err != nil || !ok {
		t.Fatalf("default after enforce: ok=%v err=%v", ok, err)
	}
}
