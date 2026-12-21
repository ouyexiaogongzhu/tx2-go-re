package config

import "testing"

func TestSmokeConfig(t *testing.T) {
	t.Setenv("TW2_LISTEN_PORT", "9999")
	if EnvInt("TW2_LISTEN_PORT", 0) != 9999 { t.Fatal("envint") }
	if EnvBool("TW2_X", false) != false { t.Fatal("envbool default") }
	if EnvBool("TW2_X", true) != true { t.Fatal("envbool default2") }
	// ORIG 0x51de80/0x51dce0 semantics: listen/external must be ""/built-in/loopback;
	// anything else is rejected with the R657 error.
	if err := ValidateListenIP("TW2_LISTEN_IP", "0.0.0.0"); err != nil { t.Fatal(err) }
	if err := ValidateListenIP("TW2_LISTEN_IP", "10.0.0.5"); err == nil { t.Fatal("listen ip should fail") }
	if err := ValidateExternalIP("TW2_EXTERNAL_IP", ""); err != nil { t.Fatal(err) }
	if err := ValidateExternalIP("TW2_EXTERNAL_IP", "127.0.0.1"); err != nil { t.Fatal(err) }
	if err := ValidateExternalIP("TW2_EXTERNAL_IP", "127.0.0.1:8080"); err != nil { t.Fatal(err) }
	if err := ValidateExternalIP("TW2_EXTERNAL_IP", "1.2.3.4"); err == nil { t.Fatal("external ip should fail") }
	b, err := ParseByteList("0x0C, 13, ff")
	if err != nil || len(b) != 3 || b[0] != 0x0C || b[2] != 0xff { t.Fatal(b, err) }
	if NormalizeAggroMode("MARK") != "mark" { t.Fatal("aggro") }
	if Team().Max != 5 { t.Fatal("team") }
	w := DakWindow{Start: 600, End: 900}
	tm := DakRunAt(DakNow(), "10:30")
	if !DakInWindow(tm, w) { t.Fatal("dak window") }
	if AttrAddSum([6]int{1,2,3,4,5,6}) != 21 { t.Fatal("attrsum") }
}
