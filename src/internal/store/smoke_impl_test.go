package store

import "testing"

func TestSmokeOpenSave(t *testing.T) {
	s, err := New(nil, t.TempDir()+"/test.db", "")
	if err != nil { t.Fatal(err) }
	defer s.Close()
	c := &Character{Account: "TestAcct", Slot: 0, Name: "SmokeChar", Level: 10, Physique: "00000001"}
	if err := s.AddCharacter(c); err != nil { t.Fatal(err) }
	if c.ID == 0 { t.Fatal("no id") }
	if err := s.SaveCharacterCash(c); err != nil { t.Fatal(err) }
	if err := s.SaveCharacterAttrib(c); err != nil { t.Fatal(err) }
	if err := s.SaveDakBid(DakBidRec{Num: 1, Slot: 2, Outset: 3, BidderName: "b", Offer: 9}); err != nil { t.Fatal(err) }
	h, err := HashPassword("secret")
	if err != nil { t.Fatal(err) }
	ok, err := VerifyPassword(h, "secret")
	if err != nil || !ok { t.Fatal("verify", ok, err) }
	if SchoolOfPhysiqueHex(c.Physique) != 1 { t.Fatal("school") }
	rows, err := s.ListCharacters("TestAcct")
	if err != nil || len(rows) != 1 { t.Fatal("list", err) }
	found, err := s.FindCharacterByNameGlobal("SmokeChar")
	if err != nil || found == nil { t.Fatal("find", err) }
	bids, err := s.db.LoadDakBids()
	if err != nil || len(bids) != 1 { t.Fatal("bids", err) }
	t.Log("smoke ok", c.ID, h[:20])
}
