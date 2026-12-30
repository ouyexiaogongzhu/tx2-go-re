package server

// A110 sweep: ORIG gates character creation on namefilter.Check
// (server--__*Server.onCreateCharacter.c:176; ==0 falls into the func1
// 0x965200 BuildLoginStatus(1, code, GBK msg) reject reply — the same
// body mercCreateFail already emits for the duplicate/store-error paths).
// Go had the namefilter bodies (internal/namefilter/stubs.go) but no
// caller: a 1-rune or 13+-rune name went straight into Store.AddCharacter.
// The client sends GBK on the wire (ParseCreateCharacter DecodeGBK), so
// the test encodes names through textenc.EncodeGBK like the real client.
import (
	"path/filepath"
	"testing"

	"tx2/internal/logg"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
	"tx2/internal/textenc"
)

// gbkCreateBody mirrors d20CreateBody with GBK name bytes (C5: data[0] IS
// nameLen, tail [sex][face][rate f32][hair][hairColor][birthplace]).
func gbkCreateBody(nameGBK []byte) []byte {
	b := []byte{byte(len(nameGBK))}
	b = append(b, nameGBK...)
	b = append(b, 1) // sex
	b = append(b, 0) // face
	b = append(b, 0, 0, 0x80, 0x3f) // rate 1.0f
	b = append(b, 0) // hair
	b = append(b, 0) // hairColor
	b = append(b, 1) // birthplace
	return b
}

func TestA110CreateCharNameFilter(t *testing.T) {
	st, err := store.New(nil, filepath.Join(t.TempDir(), "a110.db"), "")
	if err != nil {
		t.Fatalf("store: %v", err)
	}
	defer st.Close()
	s := New(st, &logg.Logger{})

	creator := session.New(&logg.Logger{}, 1)
	creator.Account = "a110acct"

	// ORIG Check.c:47 — <2 runes rejects.
	w, _ := textenc.EncodeGBK("王")
	bad1 := gbkCreateBody(w)
	s.dispatchIE(creator, &protocol.IE{ID: 0xC2, Body: bad1, Len: len(bad1)})

	// ORIG Check.c:75 — >12 runes rejects.
	long := "這是一個超過十二個字的玩家名字測試"
	lg, _ := textenc.EncodeGBK(long)
	bad2 := gbkCreateBody(lg)
	s.dispatchIE(creator, &protocol.IE{ID: 0xC2, Body: bad2, Len: len(bad2)})

	// Valid name still creates (wire behavior unchanged for clean names).
	ok := d20CreateBody("A110Valid")
	s.dispatchIE(creator, &protocol.IE{ID: 0xC2, Body: ok, Len: len(ok)})

	chars, err := st.ListCharacters("a110acct")
	if err != nil {
		t.Fatalf("list: %v", err)
	}
	if len(chars) != 1 || chars[0].Name != "A110Valid" {
		names := make([]string, 0, len(chars))
		for _, c := range chars {
			names = append(names, c.Name)
		}
		t.Fatalf("ORIG rejects <2/>12-rune names via namefilter.Check (onCreateCharacter.c:176/:75); store has %d chars: %q", len(chars), names)
	}
}
