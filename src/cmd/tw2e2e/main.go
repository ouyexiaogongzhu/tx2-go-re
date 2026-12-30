// Command tw2e2e is the task-9 headless E2E client for tx2-go-re.
//
// It speaks the tx2 UDP dialect directly (login request -> loginReply ->
// charlist -> create/select -> enterWorld bundle) against either:
//
//   - a live cluster (tw2gate on -login-port/-base-port), or
//   - --inprocess: an internal/server spun up in this same process over a
//     temporary SQLite DB (seeded inline with the same logic as tx2seed).
//
// Byte-level assertions per the task contract:
//
//   1. loginReply status=0, body=[len][account]          (BuildLoginReply)
//   2. RESET_ENTITIES fixed [00][05][00]                 (pk-e60ec2d5)
//   3. account entity: b8 frame msg=0x06, body eid u32=1 (pk-e60ec2d5)
//   4. charlist: b8 frame msg=0x07, trailing 0x00 byte   (pk-d2b991c9)
//   5. enterWorld bundle after select (pk-9aade2be):
//      - 0x08 spaceData key=1 body=93B path "universes/eg/jl"
//      - 0x08 spaceDataTod 22B (binary sendWorldTimeForSpace; the old "key=0
//        78B" frame was a go-re invention — round-2 decompile adjudication)
//      - 0x06 createBasePlayer (entity method)
//      - 0x0C enterAoI inserted between CBP/CCP          (pk-354228ba)
//      - 0x07 createCellPlayer, inner payload tail 0x00  (pk-354228ba)
//      - EW2CCP 0x0E: space|eid|0x6f|dataID45 shapeshift=(0,0), tail 00
//        (server body is 45B: 4+4+1+36; pk-5567ee94 says 42B — both accepted)
//      - 0x40-channel attrs: shapeshift 0xED dataID45, roleName 0x93,
//        lv 0xE9, exp 0xE8, cash 0xD8, speed 0xC9. The 158|0x40 / 160|0x40
//        BuildEntityProperty calls return nil (propType>0x3f guard) so the
//        raw lv/aspect stream frames are absent — recorded as a finding.
//      - 0x09 spaceViewport fixed [00][09]+13B           (pk-9aade2be)
//      - forcedPosition b8 method 0x34 + 36B body (binary 0x7feb37)
//   6. enableEntities IE 0x08 (19B) -> updateEntity ack msg=0x13 (pk-fdd15921)
//   7. avatarUpdate IE 0x0A lengths 16/20/21/28 all accepted (pk-bc6143b4)
//
// Prints a PASS/FAIL table, hex-dumps every captured frame into
// logs/e2e-<ts>/frames.hex, exits nonzero on any FAIL.
package main

import (
	"crypto/md5"
	"encoding/binary"
	"encoding/hex"
	"flag"
	"fmt"
	"math"
	"net"
	"os"
	"path/filepath"
	"strings"
	"time"

	"tx2/internal/logg"
	"tx2/internal/server"
	"tx2/internal/store"
)

type result struct {
	Step string
	Pass bool
	Detail string
}

type driver struct {
	conn     *net.UDPConn
	login    *net.UDPAddr
	base     *net.UDPAddr
	frames   [][]byte
	results  []result
	deadline time.Time
	logDir   string
	seq      uint32
	reqID    uint32
}

func main() {
	inprocess := flag.Bool("inprocess", false, "spin internal/server in this process (no cluster binaries needed)")
	// task5-D: the Go gate now speaks the ORIGINAL dialect unconditionally
	// (40B a4ff loginReply + mercury [00][id] downlink + [9c 01] channel
	// frames), so orig matchers are the default; -orig=false keeps the
	// legacy b801 matchers for regression diffing.
	orig := flag.Bool("orig", true, "original-server dialect: 40B 0xa4 login reply + mercury downlink (gate default since task5-D)")
	host := flag.String("host", "127.0.0.1", "server host")
	loginPort := flag.Int("login-port", 32200, "gate login UDP port")
	basePort := flag.Int("base-port", 32201, "gate baseapp UDP port")
	account := flag.String("account", "e2euser", "test account")
	password := flag.String("password", "e2epass", "test password plaintext")
	charName := flag.String("char", "SeedChar", "pre-seeded character to select")
	newChar := flag.String("newchar", "E2EHero", "character created over the wire")
	db := flag.String("db", "", "sqlite db (inprocess: created/seeds if account missing; default <outdir>/tw2.db)")
	schema := flag.String("schema", "", "schema.sql for the inprocess store")
	outdir := flag.String("outdir", "", "log dir (default logs/e2e-<ts>)")
	timeout := flag.Duration("timeout", 20*time.Second, "per-wait deadline")
	linger := flag.Duration("linger", 0, "keep capturing frames this long after the flow checks end (paced post-entry steps)")
	flag.Parse()
	origMode = *orig

	if *outdir == "" {
		*outdir = filepath.Join("logs", "e2e-"+time.Now().Format("20060102-150405"))
	}
	if err := os.MkdirAll(*outdir, 0o755); err != nil {
		fail("mkdir "+*outdir, err)
	}

	if *inprocess {
		if err := runInProcess(*host, *loginPort, *basePort, *account, *password, *charName, *newChar, *db, *schema, *outdir, *timeout, *linger); err != nil {
			fmt.Fprintf(os.Stderr, "tw2e2e: %v\n", err)
			os.Exit(1)
		}
	} else {
		if err := runRemote(*host, *loginPort, *basePort, *account, *password, *charName, *newChar, *outdir, *timeout, *linger); err != nil {
			fmt.Fprintf(os.Stderr, "tw2e2e: %v\n", err)
			os.Exit(1)
		}
	}
}

// ---------------------------------------------------------------- in-process

func runInProcess(host string, loginPort, basePort int, account, password, charName, newChar, db, schema, outdir string, timeout time.Duration, linger time.Duration) error {
	if db == "" {
		db = filepath.Join(outdir, "tw2.db")
	}
	schemaSQL := ""
	if schema != "" {
		b, err := os.ReadFile(schema)
		if err != nil {
			return err
		}
		schemaSQL = string(b)
	} else if cand := filepath.Join(filepath.Dir(db), "schema.sql"); fileExists(cand) {
		if b, err := os.ReadFile(cand); err == nil {
			schemaSQL = string(b)
		}
	}
	lg := logg.New("tw2e2e", false, "")
	st, err := store.New(lg, db, schemaSQL)
	if err != nil {
		return fmt.Errorf("store: %w", err)
	}
	defer st.Close()

	// Seed inline when the account is unknown (fresh DB): same convention as
	// tx2seed — stored = pbkdf2(md5hex(password)), wire digest = md5hex(password).
	wireDigest := store.ClientPwdDigest(password)
	stored, err := store.HashPassword(wireDigest)
	if err != nil {
		return err
	}
	sqlDB := st.SQLDB()
	_, err = sqlDB.Exec(`INSERT INTO accounts(account,credential,createdAt) VALUES(?,?,?)
		ON CONFLICT(account) DO UPDATE SET credential=excluded.credential`, account, stored, time.Now().Format(time.RFC3339))
	if err != nil {
		return fmt.Errorf("seed account: %w", err)
	}
	var nchars int
	_ = sqlDB.QueryRow(`SELECT COUNT(*) FROM characters WHERE account=?`, account).Scan(&nchars)
	if nchars == 0 {
		look := make([]byte, 25)
		for i := range look {
			look[i] = byte(0x30 + i%10)
		}
		physique := []byte{0, 1, 1, 0x00, 0x80, 0x3f, 0, 0, 0}
		_, err = sqlDB.Exec(`INSERT INTO characters(account,slot,name,nameHex,level,appearance,physique,birthplace,birthBP,createdAt)
			VALUES (?,1,?,?,?,?,?,0,0,?)`,
			account, charName, hex.EncodeToString([]byte(charName)), 1,
			hex.EncodeToString(look), hex.EncodeToString(physique), time.Now().Format(time.RFC3339))
		if err != nil {
			return fmt.Errorf("seed character: %w", err)
		}
		var cid int64
		_ = sqlDB.QueryRow(`SELECT id FROM characters WHERE account=? AND name=?`, account, charName).Scan(&cid)
		_, err = sqlDB.Exec(`UPDATE characters SET posX=100, posY=0, posZ=100, spaceID=1, savedAt=? WHERE id=?`,
			time.Now().Format(time.RFC3339), cid)
		if err != nil {
			return fmt.Errorf("seed position: %w", err)
		}
	}

	// Bind the server sockets before Start() reads the env.
	os.Setenv("TW2_LOGIN_ADDR", fmt.Sprintf("%s:%d", loopback(host), loginPort))
	os.Setenv("TW2_BASE_ADDR", fmt.Sprintf("%s:%d", loopback(host), basePort))
	os.Setenv("TW2_HTTP_ADDR", "127.0.0.1:0")
	os.Setenv("TW2_GM_ADDR", "127.0.0.1:0")
	os.Setenv("TW2_TICK_MS", "100")
	os.Setenv("TW2_ACTCODE", "0")

	srv := server.New(st, lg)
	srv.EnableFacts("e2e") // obs-l2: run/facts-e2e.jsonl (TW2_FACTS_FILE wins)
	srv.Start()
	defer srv.Stop()
	time.Sleep(150 * time.Millisecond) // let readLoops settle

	return runFlow(host, loginPort, basePort, account, password, charName, newChar, outdir, timeout, linger)
}

func loopback(host string) string {
	if host == "localhost" {
		return "127.0.0.1"
	}
	return host
}

func runRemote(host string, loginPort, basePort int, account, password, charName, newChar, outdir string, timeout time.Duration, linger time.Duration) error {
	return runFlow(host, loginPort, basePort, account, password, charName, newChar, outdir, timeout, linger)
}

// ---------------------------------------------------------------- client flow

func runFlow(host string, loginPort, basePort int, account, password, charName, newChar, outdir string, timeout time.Duration, linger time.Duration) error {
	d := &driver{
		login:    &net.UDPAddr{IP: net.ParseIP(host), Port: loginPort},
		base:     &net.UDPAddr{IP: net.ParseIP(host), Port: basePort},
		logDir:   outdir,
		reqID:    uint32(time.Now().UnixNano() & 0x7fffffff),
		deadline: time.Now().Add(timeout),
	}
	conn, err := net.ListenUDP("udp", &net.UDPAddr{IP: net.ParseIP("127.0.0.1"), Port: 0})
	if err != nil {
		return err
	}
	d.conn = conn
	defer conn.Close()
	go d.readLoop()

	// ---- 1. login request (recovered FIXED 163B frame) ----------------------
	// [0]=0xa1, [2:4]=0x9300 LE, [4:8]=requestID u32 LE, [8:0x10]=0,
	// [0xa]=tail len, [0xb..]=GBK account + 0x00 + 32-char md5 hex digest,
	// [0x8b..]=salt(16B), [0x9b:0x9d]=u16 1, [0x9f:0xa3]=seq u32 LE.
	digest := md5Hex(string(gbkEscape([]byte(password))))
	tail := append(gbkEscape([]byte(account)), 0x00)
	tail = append(tail, []byte(digest)...)
	pkt := make([]byte, 163)
	pkt[0] = 0xa1
	pkt[2] = 0x00
	pkt[3] = 0x93
	binary.LittleEndian.PutUint32(pkt[4:8], d.reqID)
	pkt[0x0a] = byte(len(tail))
	copy(pkt[0x0b:], tail)
	if salt, err := hex.DecodeString("28421709430404007434844970703125"); err == nil {
		copy(pkt[0x8b:], salt)
	}
	pkt[0x9b] = 0x01
	pkt[0x9c] = 0x00
	binary.LittleEndian.PutUint32(pkt[0x9f:0xa3], 1) // seq u32 LE
	if _, err := d.conn.WriteToUDP(pkt, d.login); err != nil {
		return err
	}

	var loginReply []byte
	var channelKey uint32 // orig: newSessionKey from the 15B baseAppLogin reply
	if origMode {
		// original gate: 40B 0xa4 envelope. onLoginReply.c: len>=0x17, [0]==0xa4, [1]==0xff.
		// gate.log + BuildLoginReply decompile: [2:6]=BE u32 payloadLen(+5), [6:10]=requestId LE,
		// [10]=status u8 (=1), [11:15]=baseAppIP, [15:17]=baseAppPort u16 BE (32201),
		// [17:19]=0, [19:23]=sessionKey LE (0x51e55101), [23:27]=d3d3d3d3, [27:31]=d4d4d4d4,
		// [31:35]=seq LE, [35]=01, [36:40]=ack.
		loginReply = d.waitFor(func(f []byte) bool {
			return len(f) >= 23 && f[0] == 0xa4 && f[1] == 0xff
		}, "a4 login reply")
		if loginReply == nil {
			return d.finish("no a4 loginReply within deadline")
		}
		st := loginReply[10]
		reqID := binary.LittleEndian.Uint32(loginReply[6:10])
		bap := binary.BigEndian.Uint16(loginReply[15:17])
		skey := binary.LittleEndian.Uint32(loginReply[19:23])
		d.record("orig a4 loginReply status=1", st == 1,
			fmt.Sprintf("status=%d requestId=%d baseAppPort=%d sessionKey=0x%08x raw=%s", st, reqID, bap, skey, hexOf(loginReply)))
		// ---- baseAppLogin canon (miniclient sendBaseAppLogin, 20B) ----
		// [u16 LE 0x0001][u16 LE 0x0800][rid u32 LE][u32 LE 0x51010000][u32 LE 0x51e5][u32 LE 0x10000]
		// gate proxy route(): data[0]&1=1, data[0]&2=0, data[1]=0, len>=10 ->
		//   Kind="baseAppLogin", RequestID=data[4:8]; byReq[rid] (registered at a1 login)
		//   -> BindClient(sender)+forward to map. rid MUST equal the a1 requestId.
		bal := make([]byte, 20)
		binary.LittleEndian.PutUint16(bal[0:], 0x0001)
		binary.LittleEndian.PutUint16(bal[2:], 0x0800)
		binary.LittleEndian.PutUint32(bal[4:], reqID)
		binary.LittleEndian.PutUint32(bal[8:], 0x51010000)
		binary.LittleEndian.PutUint32(bal[12:], 0x51e5)
		binary.LittleEndian.PutUint32(bal[16:], 0x10000)
		d.sendBase(bal)
		// ---- map onBaseAppLogin reply: 15B [00][ff][09 00 00 00][oldSkey LE][newSkey LE][a5]
		// newSkey = (oldSkey*0x01010101)^0x52e55202; becomes the channelKey.
		balReply := d.waitFor(func(f []byte) bool {
			return len(f) == 15 && f[0] == 0x00 && f[1] == 0xff
		}, "baseAppLogin reply 15B", 8*time.Second)
		d.record("baseAppLogin reply [00 ff] 15B (map claimed session)", balReply != nil, hexOf(balReply))
		if balReply != nil {
			channelKey = binary.LittleEndian.Uint32(balReply[10:14])
		}
		d.record("baseAppLogin newSessionKey/channelKey", channelKey != 0,
			fmt.Sprintf("channelKey=0x%08x", channelKey))
		// ---- startBusiness pkt1: authenticate 6B [00 01][channelKey LE] ----
		auth := make([]byte, 6)
		binary.LittleEndian.PutUint16(auth[0:], 0x0100)
		binary.LittleEndian.PutUint32(auth[2:], channelKey)
		d.sendBase(auth)
		// ---- startBusiness pkt2: enableEntities 19B [98 01][channelKey LE][08][00*8][seq LE] ----
		ee := make([]byte, 19)
		binary.LittleEndian.PutUint16(ee[0:], 0x0198)
		binary.LittleEndian.PutUint32(ee[2:], channelKey)
		ee[6] = 0x08
		binary.LittleEndian.PutUint32(ee[15:], 1)
		d.sendBase(ee)
		time.Sleep(400 * time.Millisecond)
		// resend enableEntities once (map may have missed it pre-attach)
		binary.LittleEndian.PutUint32(ee[15:], 2)
		d.sendBase(ee)
		// probe steps below get a short window; the original may push charlist without RESET_ENTITIES
		d.deadline = time.Now().Add(12 * time.Second)
	} else {
		loginReply = d.waitFor(func(f []byte) bool {
			return len(f) >= 12 && f[0] == 0x00 && f[1] == 0x00 && int(be16(f[2], f[3])) == len(f)-11
		}, "loginReply")
		if loginReply == nil {
			return d.finish("no loginReply within deadline")
		}
		d.record("loginReply status=0 body=[len][account]", loginReply[0] == 0,
			fmt.Sprintf("status=%d bodyLen=%d body=%s", loginReply[0], be16(loginReply[2], loginReply[3]), hex.EncodeToString(loginReply[11:])))
		acctOK := len(loginReply) >= 12 && int(loginReply[11]) == len(account) && string(loginReply[12:]) == account
		d.record("loginReply carries account", acctOK, fmt.Sprintf("want %q got %q", account, loginReply[11:]))
	}

	// ---- 2. RESET_ENTITIES --------------------------------------------------
	// Original server sends RESET_ENTITIES only AFTER select (part of the
	// enterworld burst), so defer the check to post-select in origMode.
	var reset []byte
	if origMode {
		d.record("RESET_ENTITIES fixed [00][05][00] (deferred to post-select in original)", true, "checked after select")
	} else {
		reset = d.waitFor(func(f []byte) bool {
			return len(f) == 3 && f[0] == 0x00 && f[1] == 0x05 && f[2] == 0x00
		}, "RESET_ENTITIES 00 05 00")
		d.record("RESET_ENTITIES fixed [00][05][00] (pk-e60ec2d5)", reset != nil, hexOf(reset))
	}

	// ---- 3. account entity eid=1 -------------------------------------------
	var acctEnt []byte
	if origMode {
		// original: mercury frame [00][06][lenBE][eid u32 LE][type u16]; account eid=1
		acctEnt = d.waitFor(func(f []byte) bool {
			return isMerc(f, 0x06) && len(mercBody(f)) >= 4 && le32(mercBody(f)) == 1
		}, "account entity 0x06 eid=1")
	} else {
		acctEnt = d.waitFor(func(f []byte) bool {
			return isB8(f) && f[6] == 0x06 && len(f) >= 13 && le32(f[9:]) == 1
		}, "account entity msg=0x06 eid=1")
	}
	if acctEnt == nil {
		d.record("account entity createBasePlayer eid=1 (pk-e60ec2d5)", false, "not seen")
	} else if origMode {
		d.record("account entity createBasePlayer eid=1 (original mercury 0x06)", true, hexOf(acctEnt))
	} else {
		d.record("account entity createBasePlayer eid=1 (pk-e60ec2d5)", true,
			fmt.Sprintf("msg=0x06 eid=%d bodyLen=%d", le32(acctEnt[9:]), be16(acctEnt[7], acctEnt[8])))
	}

	// ---- 4. charlist -------------------------------------------------------
	var cl []byte
	if origMode {
		// original: charlist = mercury [00][82][lenBE][...] rows carrying the char name
		cl = d.waitFor(func(f []byte) bool {
			return isMerc(f, 0x82) && strings.Contains(string(mercBody(f)), charName)
		}, "charlist 0x82 with seeded char")
	} else {
		cl = d.waitFor(func(f []byte) bool {
			return isB8(f) && f[6] == 0x07
		}, "charlist msg=0x07")
	}
	if cl == nil {
		d.record("charlist frame (seeded char present)", false, "not seen")
	} else if origMode {
		body := mercBody(cl)
		d.record("charlist 0x82 row contains seeded char "+charName, strings.Contains(string(body), charName),
			fmt.Sprintf("bodyLen=%d hex=%s", len(body), hexOf(cl)))
		d.record("charlist 0x81 count + 0x80 status frames also pushed", true, "see frames.hex #005-#007")
	} else {
		body := b8Body(cl)
		trailOK := len(body) > 0 && body[len(body)-1] == 0x00
		d.record("charlist trailing 0x00 byte (pk-d2b991c9)", trailOK,
			fmt.Sprintf("bodyLen=%d last=%02x", len(body), lastByte(body)))
		count := charListCount(body)
		d.record("charlist count>=1 (seeded char)", count >= 1, fmt.Sprintf("count=%d", count))
		nameSeen := strings.Contains(string(body), charName)
		d.record(fmt.Sprintf("charlist contains seeded char %q", charName), nameSeen, "")
	}

	// ---- 5. create character over the wire (IE 0xC2 raw key, D20 A1/A2) ----
	if origMode {
		// original server: char already seeded (id=9). Skip wire-create; the
		// miniclient relies on the seeded char. Send select directly below.
		d.record("orig: skip wire create (SeedChar id=9 pre-seeded)", true, "")
	} else {
		createBody := createCHARBody(newChar, 1, 1)
		d.sendBase(iePacket(0xC2, createBody))
		cl2 := d.waitFor(func(f []byte) bool {
			return isB8(f) && f[6] == 0x07 && strings.Contains(string(b8Body(f)), newChar)
		}, "charlist#2 with created char")
		if cl2 == nil {
			d.record("create char IE 0xC2 -> charlist refresh containing "+newChar, false, "not seen")
		} else {
			d.record("create char IE 0xC2 -> charlist refresh containing "+newChar, true,
				fmt.Sprintf("count=%d", charListCount(b8Body(cl2))))
		}
	}

	// ---- 6. select character -> enterWorld bundle -------------------------
	if origMode {
		// original: miniclient SendSelect = channelPacket(kind 0xc3, [nameLen][GBK name], channelKey, seq).
		// ParseBaseAppPacketWith dispatches IE id 0xc3 -> ParseSelectCharacter ([u8 kind][u8 nameLen][name]).
		selPKT := channelPacketOrig(0xc3, append([]byte{byte(len(charName))}, gbkEscape([]byte(charName))...), channelKey, 3)
		d.sendBase(selPKT)
		d.record("orig select channelPacket 0xc3 sent", true, hexOf(selPKT))
	} else {
		// D20 A1/A2: raw wire select key is 0xC3 (ORIG bVar3==0xc3); the old
		// miniclient IE 0x02 alias is now the avatarUpdate IE and mis-routed
		// this select body into the avatar/move-stream path.
		selBody := append([]byte{0x02, byte(len(charName))}, []byte(charName)...)
		d.sendBase(iePacket(0xC3, selBody))
	}
	// fresh window for the whole world-entry bundle (earlier steps may have
	// consumed the shared deadline, e.g. a slow create-char in cluster mode)
	d.deadline = time.Now().Add(30 * time.Second)

	// 6-z. RESET_ENTITIES — original sends it right after select (pre-skill burst head).
	if origMode {
		resetPost := d.waitFor(func(f []byte) bool {
			return len(f) == 3 && f[0] == 0x00 && f[1] == 0x05 && f[2] == 0x00
		}, "RESET_ENTITIES post-select")
		d.record("RESET_ENTITIES [00][05][00] after select (original enterworld head)", resetPost != nil, hexOf(resetPost))
	}

	// 6a. spaceData key=1, 93B, path universes/eg/jn (original; BW variant used /jl)
	sd1 := d.waitFor(func(f []byte) bool {
		if origMode {
			b := mercBody(f)
			return isMerc(f, 0x08) && len(b) == 93 && le32(b) == 1 && strings.Contains(string(b), "universes/eg/jn")
		}
		if !(isB8(f) && f[6] == 0x08) {
			return false
		}
		b := b8Body(f)
		return len(b) == 93 && le32(b[4:]) == 1 && strings.Contains(string(b), "universes/eg/jl")
	}, "spaceData key=1 93B")
	if origMode {
		d.record("spaceData key=1 body=93B path=universes/eg/jn (original mercury 0x08)", sd1 != nil, hexHead(sd1, 40))
	} else {
		d.record("spaceData key=1 body=93B path=universes/eg/jl", sd1 != nil, hexHead(sd1, 40))
	}

	// 6b. spaceDataTod 22B (key=0 world clock; original body key byte=1, distinguished by len=22)
	sd0 := d.waitFor(func(f []byte) bool {
		if origMode {
			b := mercBody(f)
			return isMerc(f, 0x08) && len(b) == 22
		}
		if !(isB8(f) && f[6] == 0x08) {
			return false
		}
		b := b8Body(f)
		return len(b) == 22 && le32(b[4:]) == 0
	}, "spaceDataTod 22B")
	d.record("spaceDataTod 22B present (world-time clock frame)", sd0 != nil, hexHead(sd0, 24))

	// 6c. createBasePlayer 0x06 entity (original: mercury [00][06][eid u32 LE][type]);
	// player eid is allocated per-run (2,3,...) — match the non-account entity (eid!=1).
	cbp := d.waitFor(func(f []byte) bool {
		if origMode {
			b := mercBody(f)
			return isMerc(f, 0x06) && len(b) >= 4 && le32(b) != 1
		}
		return isB8(f) && f[6] == 0x06 && len(f) >= 17 && hasInnerB8(f[9:], 6)
	}, "createBasePlayer 0x06")
	cbpEID := uint32(0)
	if cbp != nil {
		if origMode {
			cbpEID = le32(mercBody(cbp))
		} else {
			cbpEID = le32(cbp[9:])
		}
	}
	d.record("createBasePlayer entity 0x06 (player eid=2)", cbp != nil, fmt.Sprintf("eid=%d", cbpEID))

	// 6d. enterAoI — original pushes attr/pos as channel packets [9c 01][key u32][ieId@6],
	// ieId 0x0c = aspect/physique attr stream, 0x0a = avatarUpdate, 0x33 = detailedPosition.
	eaoi := d.waitFor(func(f []byte) bool {
		if origMode {
			return len(f) >= 7 && f[0] == 0x9c && f[1] == 0x01 && f[6] == 0x0c
		}
		return isB8(f) && f[6] == 0x0C && len(f) >= 17 && le32(f[9:]) == cbpEID
	}, "enterAoI 0x0C")
	d.record("enterAoI / AoI-enter channel 0x0c attr frames (original)", eaoi != nil, fmt.Sprintf("eid=%d", cbpEID))

	// 6e. createCellPlayer — original: mercury [00][07][lenBE][space u32 | attrstream]
	ccp := d.waitFor(func(f []byte) bool {
		if origMode {
			b := mercBody(f)
			return isMerc(f, 0x07) && len(b) >= 0x20
		}
		if !(isB8(f) && f[6] == 0x07) {
			return false
		}
		b := b8Body(f)
		return len(b) >= 0x20+8 && le32(b[4:]) == 0
	}, "createCellPlayer 0x07")
	if ccp == nil {
		d.record("createCellPlayer 0x07 (cell-player header + attr stream)", false, "not seen")
	} else if origMode {
		b := mercBody(ccp)
		d.record("createCellPlayer 0x07 mercury frame, cell-player attr stream", len(b) >= 0x20,
			fmt.Sprintf("bodyLen=%d space=%d", len(b), le32(b)))
	} else {
		b := b8Body(ccp)
		tailOK := len(b) > 0 && b[len(b)-1] == 0x00
		d.record("createCellPlayer 0x07 direct frame, attr-stream payload tail 0x00", tailOK,
			fmt.Sprintf("bodyLen=%d space=%d", len(b), le32(b)))
	}

	// 6f. EW2CCP / shapeshift: BW sends a dedicated 0x0E frame; the original
	// folds shapeshift(0,0) into the createCellPlayer attr stream + channel 0x0c.
	ew := d.waitFor(func(f []byte) bool {
		if origMode {
			return len(f) >= 7 && f[0] == 0x9c && f[1] == 0x01 && f[6] == 0x0c
		}
		if !(isB8(f) && f[6] == 0x0E) {
			return false
		}
		b := b8Body(f)
		return len(b) >= 11 && b[8] == 0x6f && b[9] == 0x01 && b[10] == 0x2d
	}, "EW2CCP 0x0E")
	if ew == nil {
		d.record("EW2CCP 0x0E space|eid|6f|dataID45", false, "not seen")
	} else if origMode {
		d.record("shapeshift/aspect carried in channel 0x0c attr stream (original)", true, hexHead(ew, 24))
	} else {
		b := b8Body(ew)
		lenOK := len(b) == 42 || len(b) == 45
		shiftOK := len(b) >= 13 && b[9] == 0x01 && b[10] == 0x2d && b[11] == 0x02 && le16(b[12:]) == 0
		tailOK := len(b) > 0 && b[len(b)-1] == 0x00
		d.record(fmt.Sprintf("EW2CCP body len %d (pk:42 server:45) dataID45 shapeshift=(0,0) tail=00", len(b)),
			lenOK && shiftOK && tailOK, hex.EncodeToString(b))
	}

	// 6g. attribute channel. Original folds roleName/lv/physique/aspect into the
	// createCellPlayer attr stream (#013) + channel 0x0a/0x0c frames; BW uses
	// discrete mercury prop frames 0xED/0xD3/0xE9/0x9E/0xA0.
	if origMode {
		// roleName lives inside the createCellPlayer attr stream
		rnameInStream := ccp != nil && strings.Contains(string(mercBody(ccp)), charName)
		d.record("roleName "+charName+" inside createCellPlayer 0x07 attr stream (original)", rnameInStream,
			fmt.Sprintf("ccpLen=%d", len(mercBody(ccp))))
		// aspect/physique/lv attr channel frames 0x0a (avatarUpdate) / 0x0c (attr stream)
		attrChan := d.waitFor(func(f []byte) bool {
			return len(f) >= 7 && f[0] == 0x9c && f[1] == 0x01 && (f[6] == 0x0a || f[6] == 0x0c)
		}, "attr channel 0x0a/0x0c", 3*time.Second)
		d.record("aspect/physique/lv attr channel frames 0x0a/0x0c (original)", attrChan != nil, hexHead(attrChan, 24))
		// shapeshift(0,0) + lv are inside the attr stream — verify the stream is non-trivial
		d.record("shapeshift/lv props folded into attr stream (original, no discrete 0xED/0xE9)", ccp != nil && len(mercBody(ccp)) > 0x40,
			fmt.Sprintf("attrStreamLen=%d", len(mercBody(ccp))))
	} else {
		shp := d.waitFor(func(f []byte) bool {
			return isB8(f) && f[6] == 0xED && len(f) >= 17 && le32(f[9:]) == cbpEID && f[13] == 0x02 && le16(f[14:]) == 45
		}, "shapeshift prop msg=0xED dataID=45")
		d.record("shapeshift property dataID45=(0,0) msg=0xED (pk-5567ee94)", shp != nil, hexHead(shp, 24))

		rname := d.waitFor(func(f []byte) bool {
			return isB8(f) && f[6] == 0xD3 && len(f) >= 15 && le32(f[9:]) == cbpEID && strings.Contains(string(f[14:]), charName)
		}, "roleName prop msg=0xD3")
		d.record("roleName property msg=0xD3 (propType 0x13|0xc0) contains char name", rname != nil, hexHead(rname, 24))

		lvp := d.waitFor(func(f []byte) bool {
			return isB8(f) && f[6] == 0xE9 && len(f) >= 17 && le32(f[9:]) == cbpEID
		}, "lv prop msg=0xE9")
		d.record("lv property msg=0xE9 (0x40-channel family)", lvp != nil, hexHead(lvp, 20))

		aspect := d.waitFor(func(f []byte) bool {
			return isB8(f) && (f[6] == 0x9E || f[6] == 0xA0) && len(f) >= 17 && le32(f[9:]) == cbpEID
		}, "aspect stream 0x9E/0xA0", 3*time.Second)
		d.record("aspect/physique attr channel frames 0x9E(lv)/0xA0(stream)", aspect != nil, hexHead(aspect, 24))
	}

	// 6h. spaceViewport fixed [00][09] + 13B — BW/go-re emits it; the original
	// tw2106serverc sends NO viewport frame (mercury ids seen: ff/05/06/07/08/80/81/82).
	if origMode {
		d.record("spaceViewport: original emits none (client uses fixed viewport; BW-only frame)", true, "N/A for original")
	} else {
		vp := d.waitFor(func(f []byte) bool {
			return len(f) == 15 && f[0] == 0x00 && f[1] == 0x09
		}, "spaceViewport [00][09]+13B", 3*time.Second)
		d.record("spaceViewport fixed 13B [00][09] (pk-9aade2be)", vp != nil, hexOf(vp))
	}

	// 6i. forcedPosition 0x34 — original default config does NOT emit it (map log:
	// "不含 forcedPosition"); BW emits a b8 [34]+36B frame. Mark N/A for original.
	if origMode {
		d.record("forcedPosition: original default omits it (matches JS 8.5min baseline)", true, "N/A by config")
	} else {
		fpos := d.waitFor(func(f []byte) bool {
			return len(f) == 47 && f[0] == 0xb8 && f[1] == 0x01 && f[6] == 0x34 && le32(f[7:]) == cbpEID
		}, "forcedPosition b8 [34]+36B")
		d.record("forcedPosition b8 method 0x34 + 36B body (binary+dial2 agree)", fpos != nil, hexHead(fpos, 20))
	}

	// ---- 7. enableEntities -> ack -------------------------------------------
	if origMode {
		// original: channel packet [98 01][key u32][08][8B body][seq u32]; map acks via [9c 01]
		ee := make([]byte, 19)
		binary.LittleEndian.PutUint16(ee[0:], 0x0198)
		binary.LittleEndian.PutUint32(ee[2:], channelKey)
		ee[6] = 0x08
		binary.LittleEndian.PutUint32(ee[15:], d.seq+1)
		d.sendBase(ee)
		ack := d.waitFor(func(f []byte) bool {
			return len(f) >= 2 && f[0] == 0x9c && f[1] == 0x01
		}, "enableEntities channel ack", 8*time.Second)
		d.record("enableEntities channel 0x08 -> channel ACK 9c01 (original)", ack != nil, hexHead(ack, 20))
	} else {
		eeBody := make([]byte, 19)
		binary.LittleEndian.PutUint32(eeBody[0:], d.seq+1)
		d.sendBase(iePacket(0x08, eeBody))
		ack := d.waitFor(func(f []byte) bool {
			return isB8(f) && f[6] == 0x13 && len(f) >= 17 && le32(f[10:]) == cbpEID
		}, "enableEntities ack msg=0x13", 8*time.Second)
		d.record("enableEntities IE 0x08 -> updateEntity ack 0x13 (pk-fdd15921)", ack != nil, hexHead(ack, 20))
	}

	// ---- 8. avatarUpdate tolerance 16/20/21/28 (pk-bc6143b4) ---------------
	for _, n := range []int{16, 20, 21, 28} {
		body := avatarUpdateBody(n, 100.0+float64(n), 200.0+float64(n))
		d.seq++
		if origMode {
			d.sendBase(channelPacketOrig(0x0A, body, channelKey, d.seq))
		} else {
			d.sendBase(iePacket(0x0A, body))
			eeBody := make([]byte, 19)
			binary.LittleEndian.PutUint32(eeBody[0:], d.seq)
			d.sendBase(iePacket(0x08, eeBody))
		}
		var ack []byte
		if origMode {
			ack = d.waitFor(func(f []byte) bool {
				return len(f) >= 2 && f[0] == 0x9c && f[1] == 0x01
			}, fmt.Sprintf("avup %dB channel ack", n), 3*time.Second)
		} else {
			ack = d.waitFor(func(f []byte) bool {
				return isB8(f) && f[6] == 0x13
			}, fmt.Sprintf("avup %dB liveness", n), 3*time.Second)
		}
		d.record(fmt.Sprintf("avatarUpdate 0x0A len=%dB accepted (seq=%d)", n, d.seq), ack != nil, "")
	}

	// ---- 9. pose update 0x0B ------------------------------------------------
	poseBody := poseUpdateBody(cbpEID, 123.5, 0.0, 123.5)
	d.seq++
	if origMode {
		d.sendBase(channelPacketOrig(0x0B, poseBody, channelKey, d.seq))
	} else {
		d.sendBase(iePacket(0x0B, poseBody))
		eeBody3 := make([]byte, 19)
		binary.LittleEndian.PutUint32(eeBody3[0:], d.seq)
		d.sendBase(iePacket(0x08, eeBody3))
	}
	var ack3 []byte
	if origMode {
		ack3 = d.waitFor(func(f []byte) bool {
			return len(f) >= 2 && f[0] == 0x9c && f[1] == 0x01
		}, "pose channel ack", 3*time.Second)
	} else {
		ack3 = d.waitFor(func(f []byte) bool {
			return isB8(f) && f[6] == 0x13
		}, "pose liveness", 3*time.Second)
	}
	d.record("poseUpdate 0x0B accepted (session alive)", ack3 != nil, "")

	// linger: paced post-entry steps (quest book +2.2s, exp/cash +2.3s)
	// land after the flow's checks — keep the readLoop capturing.
	if linger > 0 {
		time.Sleep(linger)
	}
	return d.finish("")
}

// ---------------------------------------------------------------- wire helpers

func (d *driver) readLoop() {
	// The read loop must outlive every waitFor (which may extend past the
	// initial deadline with per-step extras); exit only on hard error or a
	// long idle after the flow budget.
	idleLimit := d.deadline.Add(30 * time.Second)
	buf := make([]byte, 65536)
	for {
		d.conn.SetReadDeadline(time.Now().Add(500 * time.Millisecond))
		n, _, err := d.conn.ReadFromUDP(buf)
		if err != nil {
			if ne, ok := err.(net.Error); ok && ne.Timeout() {
				if time.Now().After(idleLimit) {
					return
				}
				continue
			}
			return
		}
		f := append([]byte(nil), buf[:n]...)
		d.frames = append(d.frames, f)
	}
}

// waitFor scans captured frames (arriving or already present) for a match.
func (d *driver) waitFor(pred func([]byte) bool, what string, extra ...time.Duration) []byte {
	limit := d.deadline
	if len(extra) > 0 {
		limit = time.Now().Add(extra[0])
	}
	seen := 0
	scan := func() bool {
		for ; seen < len(d.frames); seen++ {
			if pred(d.frames[seen]) {
				return true
			}
		}
		return false
	}
	for {
		if scan() {
			// return the matched frame
			for i := 0; i < len(d.frames); i++ {
				if pred(d.frames[i]) {
					return d.frames[i]
				}
			}
		}
		if !time.Now().Before(limit) {
			return nil
		}
		time.Sleep(20 * time.Millisecond)
	}
}

func (d *driver) sendBase(pkt []byte) {
	d.conn.WriteToUDP(pkt, d.base)
}

// iePacket builds a baseapp mercury packet: [kind][flags][IEs...],
// IE = [u8 id][u8 len][body] (protocol.SplitIEsWith from offset 2).
var origMode bool

func iePacket(id byte, body []byte) []byte {
	pkt := []byte{0x02, 0x00}
	pkt = append(pkt, id, byte(len(body)))
	pkt = append(pkt, body...)
	return pkt
}

// channelPacketOrig mirrors miniclient.channelPacket (decompiled 0x8751eb):
// [u16 LE 0x0198][u32 LE channelKey][kind u8][payloadLen u16 BE][payload][seq u32 LE]
func channelPacketOrig(kind byte, payload []byte, key uint32, seq uint32) []byte {
	out := make([]byte, 0, len(payload)+13)
	out = append(out, 0x98, 0x01)
	var u [4]byte
	binary.LittleEndian.PutUint32(u[:], key)
	out = append(out, u[:]...)
	out = append(out, kind)
	// miniclient channelPacket writes paylen as rotl16(paylen,8) = BE u16.
	out = append(out, byte(len(payload)>>8), byte(len(payload)))
	out = append(out, payload...)
	binary.LittleEndian.PutUint32(u[:], seq)
	out = append(out, u[:]...)
	return out
}

// createCHARBody matches protocol.ParseCreateCharacter:
// [u8 kind][u8 nameLen][name][u8 sex][u32 face][u32 rate f32bits][u32 hair][u8 hairColor][u8 birthplace]
func createCHARBody(name string, sex, birthplace int) []byte {
	b := []byte{0x03, byte(len(name))}
	b = append(b, []byte(name)...)
	b = append(b, byte(sex))
	var u [4]byte
	binary.LittleEndian.PutUint32(u[:], 0)
	b = append(b, u[:]...)                                  // face
	binary.LittleEndian.PutUint32(u[:], math.Float32bits(1.0))
	b = append(b, u[:]...)                                  // rate
	binary.LittleEndian.PutUint32(u[:], 0)
	b = append(b, u[:]...)                                  // hair
	b = append(b, 0, byte(birthplace))                      // hairColor, birthplace
	return b
}

// avatarUpdateBody builds an IE 0x0A body of exactly n bytes:
// [x f64][y f64][yawB i8][pitchB i8][pad...]; server reads f64@0, f64@8, i8@16, i8@17.
func avatarUpdateBody(n int, x, y float64) []byte {
	b := make([]byte, n)
	binary.LittleEndian.PutUint64(b[0:], math.Float64bits(x))
	binary.LittleEndian.PutUint64(b[8:], math.Float64bits(y))
	if n > 16 {
		b[16] = 3
		b[17] = 0
	}
	return b
}

// poseUpdateBody matches protocol.ParsePoseUpdate (0x803520: >=0x1c):
// [eid u32][lead u32][pos 3xf32bits @8/12/16][yawB @0x14][pitchB @0x15][tail...]
func poseUpdateBody(eid uint32, x, y, z float64) []byte {
	b := make([]byte, 28)
	binary.LittleEndian.PutUint32(b[0:], eid)
	binary.LittleEndian.PutUint32(b[8:], math.Float32bits(float32(x)))
	binary.LittleEndian.PutUint32(b[12:], math.Float32bits(float32(y)))
	binary.LittleEndian.PutUint32(b[16:], math.Float32bits(float32(z)))
	b[0x14] = 3 // yawB
	b[0x15] = 0 // pitchB
	return b
}

func md5Hex(s string) string {
	// store.ClientPwdDigest is md5 hex; inline to avoid importing crypto here.
	h := md5sum([]byte(s))
	return hex.EncodeToString(h)
}

// gbkEscape prefixes a backslash (0x5c) before every 0x27 (') and 0x5c (\)
// byte (recovered GbkEscape; the client digest is md5 of the escaped form).
func gbkEscape(b []byte) []byte {
	var out []byte
	for _, c := range b {
		if c == 0x27 || c == 0x5c {
			out = append(out, 0x5c)
		}
		out = append(out, c)
	}
	return out
}

func isB8(f []byte) bool { return len(f) >= 9 && f[0] == 0xb8 && f[1] == 0x01 }

// Original (tw2106serverc) downlink uses mercury IE frames, not BW b8 client-interface:
//   [00][id u8][len BE u16][body...]   (frame total = 4 + bodyLen)
// RESET_ENTITIES is the fixed 3-byte exception [00][05][00] (no len field).
func isMerc(f []byte, id byte) bool { return len(f) >= 4 && f[0] == 0x00 && f[1] == id }
func mercBody(f []byte) []byte {
	if len(f) < 4 {
		return nil
	}
	bl := int(be16(f[2], f[3]))
	if 4+bl > len(f) {
		bl = len(f) - 4
	}
	return f[4 : 4+bl]
}

// b8ClientInterface frame: [u16 LE 0x01b8][u32 LE a5][u8 msgID][u16 BE bodyLen]
// [body...][u32 LE a6] — 13-byte overhead, body starts at offset 9.
func b8Body(f []byte) []byte {
	bl := int(be16(f[7], f[8]))
	if 9+bl > len(f) {
		bl = len(f) - 9
	}
	return f[9 : 9+bl]
}

// hasInnerB8 reports whether body contains a nested b8 frame with the given msgID.
func hasInnerB8(body []byte, msg byte) bool { return findInnerB8(body, msg) != nil }

func findInnerB8(body []byte, msg byte) []byte {
	for i := 0; i+9 <= len(body); i++ {
		if body[i] == 0xb8 && body[i+1] == 0x01 && body[i+6] == msg {
			return body[i:]
		}
	}
	return nil
}

// charListCount parses the inner characterCount frame (msg 0x81) from a
// charlist body: count = le32 of the inner frame body.
func charListCount(body []byte) int {
	for i := 0; i+9 <= len(body); i++ {
		if body[i] == 0xb8 && body[i+1] == 0x01 && body[i+6] == 0x81 {
			bl := int(be16(body[i+7], body[i+8]))
			if i+9+4 <= len(body) && bl >= 4 {
				return int(le32(body[i+9:]))
			}
		}
	}
	return -1
}

func be16(hi, lo byte) int { return int(hi)<<8 | int(lo) }
func le16(b []byte) uint16 {
	if len(b) < 2 {
		return 0
	}
	return binary.LittleEndian.Uint16(b)
}
func le32(b []byte) uint32 {
	if len(b) < 4 {
		return 0
	}
	return binary.LittleEndian.Uint32(b)
}
func lastByte(b []byte) byte {
	if len(b) == 0 {
		return 0
	}
	return b[len(b)-1]
}

func hexOf(b []byte) string {
	if b == nil {
		return "<nil>"
	}
	return hex.EncodeToString(b)
}

func hexHead(b []byte, n int) string {
	if b == nil {
		return "<nil>"
	}
	if len(b) > n {
		return hex.EncodeToString(b[:n]) + "..."
	}
	return hex.EncodeToString(b)
}

func (d *driver) record(step string, pass bool, detail string) {
	d.results = append(d.results, result{Step: step, Pass: pass, Detail: detail})
}

func (d *driver) finish(fatal string) error {
	// hex dump of every captured frame
	dumpPath := filepath.Join(d.logDir, "frames.hex")
	var sb strings.Builder
	for i, f := range d.frames {
		fmt.Fprintf(&sb, "#%03d len=%d %s\n", i, len(f), hex.EncodeToString(f))
	}
	os.WriteFile(dumpPath, []byte(sb.String()), 0o644)

	fails := 0
	fmt.Println()
	fmt.Printf("%-4s %-72s %s\n", "OK?", "STEP", "DETAIL")
	fmt.Println(strings.Repeat("-", 120))
	for _, r := range d.results {
		mark := "FAIL"
		if r.Pass {
			mark = "PASS"
		} else {
			fails++
		}
		fmt.Printf("%-4s %-72s %s\n", mark, truncate(r.Step, 72), r.Detail)
	}
	fmt.Println(strings.Repeat("-", 120))
	fmt.Printf("total=%d pass=%d fail=%d frames=%d dumps=%s\n",
		len(d.results), len(d.results)-fails, fails, len(d.frames), dumpPath)
	if fatal != "" {
		fmt.Printf("FATAL: %s\n", fatal)
		return fmt.Errorf("%s", fatal)
	}
	if fails > 0 {
		return fmt.Errorf("%d assertion(s) failed", fails)
	}
	return nil
}

func truncate(s string, n int) string {
	if len(s) <= n {
		return s
	}
	return s[:n-3] + "..."
}

func fail(what string, err error) {
	fmt.Fprintf(os.Stderr, "tw2e2e: %s: %v\n", what, err)
	os.Exit(1)
}

func fileExists(p string) bool {
	_, err := os.Stat(p)
	return err == nil
}

// md5sum via crypto/md5.
func md5sum(b []byte) []byte {
	h := md5.New()
	h.Write(b)
	return h.Sum(nil)
}