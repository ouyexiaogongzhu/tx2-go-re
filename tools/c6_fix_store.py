#!/usr/bin/env python3
"""Apply C6 store semantic fixes (ORIG-parity) to src/internal/store/store_impl.go.
Each replacement must match exactly once."""
import io, sys

P = '/home/vincent/rea-work/tx2-go-re-c6/src/internal/store/store_impl.go'
s = io.open(P, encoding='utf-8').read()
n0 = s

REPL = []

# 1. normalizeAccountName -> ORIG 0x7846c0
REPL.append((
"""func normalizeAccountName(name string) string {
	return strings.ToLower(strings.TrimSpace(name))
}""",
"""// normalizeAccountName — ORIG 0x7846c0: TrimSpace; non-empty ASCII-printable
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
}"""))

# 2. nowISO -> ORIG 0x7898a0: local wall clock + .000 millis + literal Z
REPL.append((
"""func nowISO() string {
	return time.Now().UTC().Format("2006-01-02T15:04:05Z")
}""",
"""// nowISO — ORIG 0x7898a0 bit-form: local wall clock, layout
// "2006-01-02T15:04:05.000Z" (millis + literal Z), no UTC conversion.
func nowISO() string {
	return time.Now().Format("2006-01-02T15:04:05.000Z")
}"""))

# 3. asString bool/float -> ORIG 0x77c420: bool true/false, float 'g' -1
REPL.append((
"""	case float64:
		return strconv.FormatFloat(x, 'f', -1, 64)""",
"""	case float64:
		return strconv.FormatFloat(x, 'g', -1, 64)"""))
REPL.append((
"""	case bool:
		if x {
			return "1"
		}
		return "0"
	default:
		return fmt.Sprint(x)
	}
}""",
"""	case bool:
		if x {
			return "true"
		}
		return "false"
	default:
		return fmt.Sprint(x)
	}
}"""))

# 4. ShapeOfPwdSlot -> ORIG 0x7856e0 labels/detection
REPL.append((
"""func ShapeOfPwdSlot(stored string) string {
	stored = strings.TrimSpace(stored)
	switch len(stored) {
	case 14:
		return "serverhash"
	case 32:
		return "md5hex"
	default:
		return fmt.Sprintf("plaintext(%d 字符)", len(stored))
	}
}""",
"""// ShapeOfPwdSlot — ORIG 0x7856e0 bit-form: "" -> "空"; prefix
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
}"""))

# 5. CountActCodes -> ORIG 0x76dbe0: batch != "" gates WHERE usedAt IS NULL
REPL.append((
"""func (s *Db) CountActCodes(batch string) (int, error) {
	var n int
	err := s.db.QueryRow(`SELECT COUNT(*) AS n FROM act_codes WHERE (usedAt IS NULL OR usedAt=0)`).Scan(&n)
	return n, err
}""",
"""func (s *Db) CountActCodes(batch string) (int, error) {
	// ORIG 0x76dbe0: non-empty batch gates `WHERE usedAt IS NULL`; empty
	// batch counts the whole table.
	q := `SELECT COUNT(*) AS n FROM act_codes`
	if batch != "" {
		q += ` WHERE usedAt IS NULL`
	}
	var n int
	err := s.db.QueryRow(q).Scan(&n)
	return n, err
}"""))

# 6. ReplaceActCodes empty-guard (ORIG: 拒绝把库存清成 0)
REPL.append((
"""func (s *Db) ReplaceActCodes(rowsIn []ActCodeRow) error {
	return s.Tx(func(tx *sql.Tx) error {""",
"""func (s *Db) ReplaceActCodes(rowsIn []ActCodeRow) error {
	if len(rowsIn) == 0 {
		// ORIG 0x76d0a0 guard: refuse to wipe the code table.
		return fmt.Errorf("ReplaceActCodes: 码表为空（拒绝把库存清成 0 —— 那会让注册停摆）")
	}
	return s.Tx(func(tx *sql.Tx) error {"""))

# 7. SetAccountActCode empty-account guard (ORIG 0x76dd60)
REPL.append((
"""func (s *Db) SetAccountActCode(account, code, createdAt string) error {
	_, err := s.db.Exec(`INSERT INTO accounts(account,actCode,createdAt) VALUES(?,?,?) ON CONFLICT(account) DO UPDATE SET actCode=excluded.actCode`,
		normalizeAccountName(account), code, createdAt)
	return err
}""",
"""func (s *Db) SetAccountActCode(account, code, createdAt string) error {
	acct := normalizeAccountName(account)
	if acct == "" {
		// ORIG 0x76dd60 guard: 拒绝写出一行无主激活记录.
		return fmt.Errorf("SetAccountActCode: 账号名为空（拒绝写出一行无主激活记录）")
	}
	_, err := s.db.Exec(`INSERT INTO accounts(account,actCode,createdAt) VALUES(?,?,?) ON CONFLICT(account) DO UPDATE SET actCode=excluded.actCode`,
		acct, code, createdAt)
	return err
}"""))

# 8. UpdateCharacterBirthplacePos -> ORIG 0x778580 SQL (spaceID + savedAt)
REPL.append((
"""func (s *Db) UpdateCharacterBirthplacePos(id int64, birthplace int, x, y, z float64) error {
	s.bindGlobal()
	_, err := globalDB.Exec(`UPDATE characters SET birthplace = ?, posX = ?, posY = ?, posZ = ? WHERE id = ?`,
		birthplace, x, y, z, id)
	return err
}""",
"""func (s *Db) UpdateCharacterBirthplacePos(id int64, birthplace int, x, y, z float64, spaceID int) error {
	s.bindGlobal()
	// ORIG 0x778580: SET birthplace=?, posX=?, posY=?, posZ=?, spaceID=?, savedAt=? WHERE id=?
	_, err := globalDB.Exec(`UPDATE characters SET birthplace = ?, posX = ?, posY = ?, posZ = ?, spaceID = ?, savedAt = ? WHERE id = ?`,
		birthplace, x, y, z, spaceID, nowISO(), id)
	return err
}"""))
REPL.append((
"""	return s.db.UpdateCharacterBirthplacePos(id, birthplace, x, y, z)""",
"""	return s.db.UpdateCharacterBirthplacePos(id, birthplace, x, y, z, spaceID)"""))
REPL.append((
"""func (s *Store) UpdateCharacterBirthplacePos(id int64, birthplace int, x, y, z float64) error {""",
"""func (s *Store) UpdateCharacterBirthplacePos(id int64, birthplace int, x, y, z float64, spaceID int) error {"""))

# 9. waitPing ORIG error text (0x771be0)
REPL.append((
"""		if time.Now().After(deadline) {
			return fmt.Errorf("store: ping %s: timeout", s.file)
		}""",
"""		if time.Now().After(deadline) {
			// ORIG 0x771be0 error text.
			return fmt.Errorf("连不上数据服 %s（等了 5s 仍未就绪）", s.file)
		}"""))

# 10. Login -> ORIG 0x784aa0 paths (enforcement gate / mismatch reject)
REPL.append((
"""	stored, err := s.AccountState(account)
	if err != nil {
		if err == sql.ErrNoRows {
			// ORIG path 1: unknown account -> auto-provision -> allow.
			return provision()
		}
		return false, err
	}
	if stored == "" {
		// ORIG path 1: empty stored credential = no credential.
		return provision()
	}
	ok, verr := VerifyPassword(stored, password)
	if verr != nil {
		return false, verr
	}
	if !ok {
		// ORIG path 2: not client-provisioned -> reset to presented digest.
		if _, herr := provision(); herr != nil {
			return false, herr
		}
	}
	return true, nil
}""",
"""	stored, err := s.AccountState(account)
	if err != nil {
		if err == sql.ErrNoRows {
			// ORIG path 1: unknown account -> 新账号注册 -> allow.
			return provision()
		}
		return false, err
	}
	if stored == "" {
		// ORIG: 老账号/空密码行 — a presented digest sets the password
		// (首次设置密码/空密码行补写); an empty segment is ErrNoPasswordSent.
		if password == "" {
			return false, ErrNoPasswordSent
		}
		return provision()
	}
	if password == "" {
		// ORIG: 已设密码但本次没带口令段 ⇒ 按策略拒绝登录;
		// TW2_PWD_ENFORCE=0 应急模式放行.
		if strings.TrimSpace(os.Getenv("TW2_PWD_ENFORCE")) == "0" {
			if s.log != nil {
				s.log.Info("账号 %q 已设密码但本次没带口令段 ⇒ 放行（TW2_PWD_ENFORCE=0 应急模式）")
			}
			return true, nil
		}
		return false, ErrNoPasswordSent
	}
	ok, verr := VerifyPassword(stored, password)
	if verr != nil {
		return false, verr
	}
	if !ok {
		// ORIG: 密码不匹配 ⇒ 拒绝登录.
		if s.log != nil {
			s.log.Info(fmt.Sprintf("账号 %q 密码不匹配 ⇒ 拒绝登录（上行口令段 %d 字符，形态=%s）",
				account, len(password), ShapeOfPwdSlot(password)))
		}
		return false, ErrWrongPassword
	}
	return true, nil
}"""))

applied = 0
for old, new in REPL:
    if s.count(old) != 1:
        print('PATCH FAIL (count=%d): %s...' % (s.count(old), old[:60].replace(chr(10), ' ')))
        sys.exit(1)
    s = s.replace(old, new)
    applied += 1

io.open(P, 'w', encoding='utf-8').write(s)
print('applied', applied, 'patches; size', len(n0), '->', len(s))
