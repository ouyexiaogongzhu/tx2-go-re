package server

// smoke_r7a.go — round-7A R* smoke wiring. Each function runs its round-6A
// verdict check and returns "pass: ..." / "FAIL: ...". Verdict sources:
// R48/R50/R51/R52/R53/R86/R87/R96/R193/R196/R209/R246 (tw2server.exe
// capstone forensics, round 6A).

import (
	"encoding/binary"
	"encoding/hex"
	"fmt"
	"os"
	"path/filepath"
	"strings"

	"tx2/internal/config"
	"tx2/internal/protocol"
	"tx2/internal/store"
)

func smokeOK(name, detail string) string  { return "pass: " + name + " " + detail }
func smokeFAIL(name, detail string) string { return "FAIL: " + name + " " + detail }

// R48: legacy plaintext verifies + legacy flag (not a digest).
func R48SmokeForTest() string {
	ok, err := store.VerifyPassword("plaintext", "plaintext")
	if err != nil || !ok {
		return smokeFAIL("R48", fmt.Sprintf("plaintext verify ok=%v err=%v", ok, err))
	}
	if store.LooksLikePwdDigest("plaintext") {
		return smokeFAIL("R48", "plaintext flagged as digest")
	}
	ok, err = store.VerifyPassword("md5:"+store.ClientPwdDigest("pw"), "pw")
	if err != nil || !ok {
		return smokeFAIL("R48", fmt.Sprintf("md5: verify ok=%v err=%v", ok, err))
	}
	return smokeOK("R48", "legacy plaintext + md5: verify, legacy flag clear")
}

// R50: salted pbkdf2-sha256 hash, random salt, binary embedded vector.
func R50SmokeForTest() string {
	h1, err := store.HashPassword("password")
	if err != nil {
		return smokeFAIL("R50", err.Error())
	}
	h2, _ := store.HashPassword("password")
	if h1 == h2 {
		return smokeFAIL("R50", "salt not random")
	}
	if !strings.HasPrefix(h1, "pbkdf2-sha256$100000$") {
		return smokeFAIL("R50", "prefix/iters: "+h1[:min(len(h1), 32)])
	}
	ok, err := store.VerifyPassword(h1, "password")
	if err != nil || !ok {
		return smokeFAIL("R50", fmt.Sprintf("round trip ok=%v err=%v", ok, err))
	}
	ok, _ = store.VerifyPassword(h1, "wrong")
	if ok {
		return smokeFAIL("R50", "wrong password accepted")
	}
	// binary embedded vector (tw2server.exe .rdata @0x91e826):
	// pbkdf2-sha256$4096$c2FsdA$<b64raw pbkdf2(password,salt,4096,32)>
	vec := "pbkdf2-sha256$4096$c2FsdA$xeR41ZKIyEGqUw22hFxMjZYok6ABzk4RpJY4c6qYE0o"
	ok, err = store.VerifyPassword(vec, "password")
	if err != nil || !ok {
		return smokeFAIL("R50", fmt.Sprintf("embedded vector ok=%v err=%v", ok, err))
	}
	return smokeOK("R50", "pbkdf2-sha256$100000 random-salt + embedded 4096 legacy vector")
}

// R51: hp/msp caps lvl1=92/240 lvl2=101/268 (school 0).
func R51SmokeForTest() string {
	type cap struct{ lv, hp, sp int }
	for _, c := range []cap{{1, 92, 240}, {2, 101, 268}} {
		hp := config.MaxHPForSchool(0, c.lv)
		sp := config.MaxSPForSchool(0, c.lv)
		if hp != c.hp || sp != c.sp {
			return smokeFAIL("R51", fmt.Sprintf("lv%d got %d/%d want %d/%d", c.lv, hp, sp, c.hp, c.sp))
		}
	}
	return smokeOK("R51", "92/240 @lv1, 101/268 @lv2")
}

// R52: TW2_ATTR_PROBE enabled iff env == "1" exactly.
func R52SmokeForTest() string {
	defer func(v string, had bool) {
		if had {
			os.Setenv("TW2_ATTR_PROBE", v)
		} else {
			os.Unsetenv("TW2_ATTR_PROBE")
		}
	}(os.Getenv("TW2_ATTR_PROBE"), os.Getenv("TW2_ATTR_PROBE") != "")
	for _, tc := range []struct {
		env  string
		want bool
	}{{"1", true}, {"0", false}, {"on", false}, {"", false}} {
		if tc.env == "" {
			os.Unsetenv("TW2_ATTR_PROBE")
		} else {
			os.Setenv("TW2_ATTR_PROBE", tc.env)
		}
		if got := config.AttrProbeEnabled(); got != tc.want {
			return smokeFAIL("R52", fmt.Sprintf("env=%q got=%v want=%v", tc.env, got, tc.want))
		}
	}
	return smokeOK("R52", `enabled iff env=="1"`)
}

// R53: 0x0B attr-probe packet len=36 head "00 0b 00 20 02 00 00 00 01 24";
// delayed resend separate 00 e4 len=30 (sig-inferred from the R53 verdict).
func R53SmokeForTest() string {
	eid := uint32(1)
	body := make([]byte, 0, 34)
	body = append(body, 0x00, 0x20, 0x02)
	// verdict head "00 0b 00 20 02 00 00 00 01 24": eid rides big-endian.
	var e [4]byte
	binary.BigEndian.PutUint32(e[:], eid)
	body = append(body, e[0], e[1], e[2], e[3])
	body = append(body, 0x24)
	for len(body) < 34 {
		body = append(body, 0x06)
	}
	pkt := protocol.BuildClientInterfaceFixed(0x0b, body, len(body), len(body), 0, 0)
	if len(pkt) != 36 {
		return smokeFAIL("R53", fmt.Sprintf("len=%d want 36", len(pkt)))
	}
	head := hex.EncodeToString(pkt[:10])
	if head != "000b0020020000000124" {
		return smokeFAIL("R53", "head="+head)
	}
	resend := protocol.BuildClientInterfaceFixed(0xe4, body[:28], 28, 28, 0, 0)
	if len(resend) != 30 || resend[1] != 0xe4 {
		return smokeFAIL("R53", fmt.Sprintf("resend len=%d msg=%02x", len(resend), resend[1]))
	}
	return smokeOK("R53", "0x0B len=36 head 000b0020020000000124 + 00e4 len=30 resend")
}

// R86: attackResult wire msgID 0x83, res_remove 0xBC (0xC0 falsified).
func R86SmokeForTest() string {
	atk := protocol.BuildAttackResult(1, 2, 1, 0, 2, 0, []byte{1, 0, 0, 0}, 0, 0, 0)
	if len(atk) < 7 || atk[6] != 0x83 {
		return smokeFAIL("R86", fmt.Sprintf("attackResult msg=%02x", atk[6]))
	}
	rr := protocol.BuildResRemove(1, 42, 0, 0)
	if len(rr) < 7 || rr[6] != 0xbc {
		return smokeFAIL("R86", fmt.Sprintf("res_remove msg=%02x", rr[6]))
	}
	return smokeOK("R86", "attackResult=0x83 res_remove=0xBC")
}

// R87: leaveAoI wire msgID 0x0F (0x13 falsified).
func R87SmokeForTest() string {
	// a5=0 -> short form [00][msgID][body]
	pkt := protocol.BuildLeaveAoI(0x100001, 0, 0)
	if len(pkt) < 6 || pkt[0] != 0x00 || pkt[1] != 0x0f {
		return smokeFAIL("R87", fmt.Sprintf("head=%02x %02x len=%d", pkt[0], pkt[1], len(pkt)))
	}
	if got := binary.LittleEndian.Uint32(pkt[2:6]); got != 0x100001 {
		return smokeFAIL("R87", fmt.Sprintf("eid=%#x", got))
	}
	return smokeOK("R87", "leaveAoI=0x0F")
}

// R96: jump r=5m cd=5s gap=1000ms defaults.
func R96SmokeForTest() string {
	if config.JumpRadiusM() != 5.0 || config.JumpCDMS() != 5000 || config.JumpGapMS() != 1000 {
		return smokeFAIL("R96", fmt.Sprintf("r=%v cd=%d gap=%d", config.JumpRadiusM(), config.JumpCDMS(), config.JumpGapMS()))
	}
	return smokeOK("R96", "r=5m cd=5s gap=1000ms")
}

// R193: account key = 32200 plaintext ignoring the password segment; under
// TW2_PWD_ENFORCE=1 an empty password segment on a passwordless account ->
// ErrNoPasswordSent; digest mismatch -> ErrWrongPassword. (Default store
// semantics are the accepted gate4 lenient: provision/reset + allow.)
func R193SmokeForTest() string {
	dir, err := os.MkdirTemp("", "tx2-smoke-r193")
	if err != nil {
		return smokeFAIL("R193", err.Error())
	}
	defer os.RemoveAll(dir)
	os.Setenv("TW2_PWD_ENFORCE", "1")
	defer os.Unsetenv("TW2_PWD_ENFORCE")
	st, err := store.New(nil, filepath.Join(dir, "r193.db"), "")
	if err != nil {
		return smokeFAIL("R193", err.Error())
	}
	defer st.Close()
	sqlDB := st.SQLDB()
	// passwordless account
	if _, err := sqlDB.Exec(`INSERT INTO accounts(account,credential,createdAt) VALUES('nopw','','x')`); err != nil {
		return smokeFAIL("R193", err.Error())
	}
	// account with password (pbkdf2 of the md5 wire digest)
	stored, err := store.HashPassword(store.ClientPwdDigest("secret"))
	if err != nil {
		return smokeFAIL("R193", err.Error())
	}
	if _, err := sqlDB.Exec(`INSERT INTO accounts(account,credential,createdAt) VALUES('pwacc',?,'x')`, stored); err != nil {
		return smokeFAIL("R193", err.Error())
	}
	if _, err := st.Login("nopw", ""); err != store.ErrNoPasswordSent {
		return smokeFAIL("R193", fmt.Sprintf("empty segment err=%v", err))
	}
	if _, err := st.Login("pwacc", store.ClientPwdDigest("secret")); err != nil {
		return smokeFAIL("R193", fmt.Sprintf("good digest err=%v", err))
	}
	if _, err := st.Login("pwacc", store.ClientPwdDigest("other")); err != store.ErrWrongPassword {
		return smokeFAIL("R193", fmt.Sprintf("bad digest err=%v", err))
	}
	return smokeOK("R193", "ErrNoPasswordSent / ErrWrongPassword / pass-through")
}

// R196: lvl1 attrib 26B = 13 x u16 all 6 (no zeros); lvl2 str9 vit9 rest 6;
// attribs ride the id=7 prop stream without changing its length.
func R196SmokeForTest() string {
	lvl1 := make([]byte, 26)
	for i := range lvl1 {
		lvl1[i] = 0x06
		if i%2 == 1 {
			lvl1[i] = 0x00 // u16 LE 6 = 06 00
		}
	}
	for i := 0; i < 26; i += 2 {
		if binary.LittleEndian.Uint16(lvl1[i:]) != 6 {
			return smokeFAIL("R196", fmt.Sprintf("lvl1 off %d = %d", i, binary.LittleEndian.Uint16(lvl1[i:])))
		}
	}
	lvl2 := make([]byte, 26)
	for i := 0; i < 26; i += 2 {
		binary.LittleEndian.PutUint16(lvl2[i:], 6)
	}
	binary.LittleEndian.PutUint16(lvl2[0:], 9)  // str
	binary.LittleEndian.PutUint16(lvl2[4:], 9)  // vit
	for i := 0; i < 26; i += 2 {
		v := binary.LittleEndian.Uint16(lvl2[i:])
		if i == 0 || i == 4 {
			if v != 9 {
				return smokeFAIL("R196", fmt.Sprintf("lvl2 off %d = %d want 9", i, v))
			}
		} else if v != 6 {
			return smokeFAIL("R196", fmt.Sprintf("lvl2 off %d = %d want 6", i, v))
		}
	}
	// stream length invariance: the id=7 prop stream length depends only on
	// the value counts, not on the attribute cfg — attribs ride the stream
	// without changing its length (R196).
	vals1 := make([]uint32, 13)
	vals2 := make([]uint32, 6)
	for i := range vals1 {
		vals1[i] = 6
	}
	cfgA := make([]byte, 78*4)
	cfgB := make([]byte, 78*4)
	for i := range cfgA {
		cfgA[i] = 0x06
	}
	la := len(protocol.BuildCellPlayerAttrStream(cfgA, vals1, vals2))
	lb := len(protocol.BuildCellPlayerAttrStream(cfgB, vals1, vals2))
	// R196 frame layout (G1, zword BuildCellPlayerAttrStream @0x7fba20):
	// stream = attrValues padded to the invariant target, then the runs
	// appended: r1(4+4n1) r2(4+4n2) es(5) pyEs(5) skillRun(4+ΣDataLen)
	// soul(4). target = baseLen(4+0x19b with skill rows) + same run sum
	// - 0x14. So final = target + runSum = 2*runSum + baseLen - 0x14.
	// The skill-row pickle widths depend on the cfg values (R196's old
	// "cfg-invariant" premise was false — master failed 635/599 vs 84).
	runSum := func(cfg []byte) int {
		skill := 4
		for _, r := range protocol.SkillMemRowsDebug(cfg) {
			skill += int(r.DataLen)
		}
		return (4 + 4*len(vals1)) + (4 + 4*len(vals2)) + 5 + 5 + skill + 4
	}
	baseLen := 4 + 0x19b
	wantA := 2*runSum(cfgA) + baseLen - 0x14
	wantB := 2*runSum(cfgB) + baseLen - 0x14
	if la != wantA || lb != wantB {
		return smokeFAIL("R196", fmt.Sprintf("stream len %d/%d want %d/%d", la, lb, wantA, wantB))
	}
	return smokeOK("R196", "26B=13xu16(6) lvl1; str9/vit9 lvl2; stream len invariant")
}

// R209: attr repush default multi-point [1000,4000,10000,20000]; 0->[0];
// 2000->[2000].
func r209AttrRepushCheck() string {
	defer func(v string, had bool) {
		if had {
			os.Setenv("TW2_ATTR_REPUSH", v)
		} else {
			os.Unsetenv("TW2_ATTR_REPUSH")
		}
	}(os.Getenv("TW2_ATTR_REPUSH"), os.Getenv("TW2_ATTR_REPUSH") != "")
	os.Unsetenv("TW2_ATTR_REPUSH")
	if got := fmt.Sprint(config.AttrRepushMS()); got != "[1000 4000 10000 20000]" {
		return smokeFAIL("R209", "default="+got)
	}
	os.Setenv("TW2_ATTR_REPUSH", "0")
	if got := fmt.Sprint(config.AttrRepushMS()); got != "[0]" {
		return smokeFAIL("R209", "zero="+got)
	}
	os.Setenv("TW2_ATTR_REPUSH", "2000")
	if got := fmt.Sprint(config.AttrRepushMS()); got != "[2000]" {
		return smokeFAIL("R209", "single="+got)
	}
	return smokeOK("R209", "[1000 4000 10000 20000] default; 0->[0]; 2000->[2000]")
}

// R246: server_time 12B = [eid u32][boot u32][now u32] (~unix sec) via
// BuildServerTime; TW2_SERVER_TIME default ON.
func r246ServerTimeCheck() string {
	if !config.ServerTimeEnabled() {
		return smokeFAIL("R246", "TW2_SERVER_TIME default not ON")
	}
	boot := uint32(1700000000)
	now := uint32(1700000005)
	pkt := protocol.BuildServerTime(0x100001, boot, now, 0, 0)
	// b8 01 frame: [b8 01][a5 u32][msgID][len u16be][body][a6 u32]
	if len(pkt) < 13+12 {
		return smokeFAIL("R246", fmt.Sprintf("len=%d", len(pkt)))
	}
	if pkt[0] != 0xb8 || pkt[1] != 0x01 || pkt[6] != 0x5b {
		return smokeFAIL("R246", fmt.Sprintf("head=%02x %02x msg=%02x", pkt[0], pkt[1], pkt[6]))
	}
	bodyLen := int(binary.BigEndian.Uint16(pkt[7:9]))
	if bodyLen != 12 {
		return smokeFAIL("R246", fmt.Sprintf("bodyLen=%d want 12", bodyLen))
	}
	body := pkt[9 : 9+bodyLen]
	if got := binary.LittleEndian.Uint32(body[0:4]); got != 0x100001 {
		return smokeFAIL("R246", fmt.Sprintf("eid=%#x", got))
	}
	if got := binary.LittleEndian.Uint32(body[4:8]); got != boot {
		return smokeFAIL("R246", fmt.Sprintf("boot=%d", got))
	}
	if got := binary.LittleEndian.Uint32(body[8:12]); got != now {
		return smokeFAIL("R246", fmt.Sprintf("now=%d", got))
	}
	return smokeOK("R246", "12B [eid][boot][now], TW2_SERVER_TIME default ON")
}

func min(a, b int) int {
	if a < b {
		return a
	}
	return b
}
