package diffgate

import "testing"

func mkSend(b0, b1 byte, n int) Frame {
	buf := make([]byte, n)
	buf[0], buf[1] = b0, b1
	return Frame{Dir: DirSend, Bytes: buf, Label: "test"}
}

func TestAlign_duplicateOnOrig(t *testing.T) {
	orig := []Frame{mkSend(0x9c, 0x01, 4), mkSend(0x9c, 0x01, 4), mkSend(0x98, 0x01, 4)}
	goF := []Frame{mkSend(0x9c, 0x01, 4), mkSend(0x98, 0x01, 4)}
	pairs := Align(orig, goF)
	if len(pairs) != 3 {
		t.Fatalf("pairs %d", len(pairs))
	}
	if pairs[0].Status != StatusOK || pairs[1].Status != StatusMissing || pairs[2].Status != StatusOK {
		t.Fatalf("%+v", pairs)
	}
	if pairs[1].Orig == nil || pairs[1].Go != nil {
		t.Fatal("expected extra orig-only slot")
	}
}

func TestAlign_missingOnGo(t *testing.T) {
	orig := []Frame{mkSend(0x9c, 0x01, 4)}
	goF := []Frame{}
	pairs := Align(orig, goF)
	if len(pairs) != 1 || pairs[0].Status != StatusMissing || pairs[0].Go != nil {
		t.Fatalf("%+v", pairs)
	}
}

func TestAlign_bytesDiff(t *testing.T) {
	a := mkSend(0x9c, 0x01, 4)
	b := mkSend(0x9c, 0x01, 4)
	b.Bytes[3] = 0xff
	pairs := Align([]Frame{a}, []Frame{b})
	if pairs[0].Status != StatusDiff || pairs[0].DiffOff != 3 {
		t.Fatalf("%+v", pairs[0])
	}
}