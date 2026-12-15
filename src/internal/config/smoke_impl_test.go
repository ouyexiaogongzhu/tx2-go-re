package config

import "testing"

func TestSmokeConfig(t *testing.T) {
	t.Setenv("TX2_LISTEN_PORT", "9999")
	if EnvInt("TX2_LISTEN_PORT", 0) != 9999 { t.Fatal("envint") }
	if EnvBool("TX2_X", false) != false { t.Fatal("envbool default") }
	if EnvBool("TX2_X", true) != true { t.Fatal("envbool default2") }
	ip, err := ValidateListenIP("0.0.0.0")
	if err != nil || ip != "0.0.0.0" { t.Fatal(ip, err) }
	if _, err := ValidateExternalIP("127.0.0.1"); err == nil { t.Fatal("loopback should fail") }
	ext, err := ValidateExternalIP("1.2.3.4")
	if err != nil || ext != "1.2.3.4" { t.Fatal(ext, err) }
	b, err := ParseByteList("0x0C, 13, ff")
	if err != nil || len(b) != 3 || b[0] != 0x0C || b[2] != 0xff { t.Fatal(b, err) }
	if NormalizeAggroMode("MARK") != "mark" { t.Fatal("aggro") }
	if Team().Max != 5 { t.Fatal("team") }
	w := DakWindow{Start: 600, End: 900}
	tm := DakRunAt(DakNow(), "10:30")
	if !DakInWindow(tm, w) { t.Fatal("dak window") }
	if AttrAddSum([6]int{1,2,3,4,5,6}) != 21 { t.Fatal("attrsum") }
}
