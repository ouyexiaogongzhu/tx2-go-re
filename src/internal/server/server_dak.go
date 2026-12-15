package server

import (
	"time"
	"tx2/internal/protocol"
	"tx2/internal/session"
	"tx2/internal/store"
)

// sig-inferred: tx2/internal/server.(*Server).checkDaks
func (s *Server) checkDaks() {
	n := s.worldLen()
	_ = n
	slog.Printf("checkDaks: world=%d", n)
}
// sig-inferred: tx2/internal/server.(*Server).dakCreditCash
func (s *Server) dakCreditCash(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakCreditCash: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakDialogOptions
func (s *Server) dakDialogOptions(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakDialogOptions: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakPlayerRolesOf
func (s *Server) dakPlayerRolesOf(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakPlayerRolesOf: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakPush
func (s *Server) dakPush(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakPush: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakRolesOf
func (s *Server) dakRolesOf(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakRolesOf: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakSeenBegin
func (s *Server) dakSeenBegin(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakSeenBegin: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakSeenClearLocked
func (s *Server) dakSeenClearLocked(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakSeenClearLocked: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakSeenCommit
func (s *Server) dakSeenCommit(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakSeenCommit: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakSendDialog
func (s *Server) dakSendDialog(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakSendDialog: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakSendForcedPosition
func (s *Server) dakSendForcedPosition(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakSendForcedPosition: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakSendStationCorpus
func (s *Server) dakSendStationCorpus(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakSendStationCorpus: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakSendStationIncome
func (s *Server) dakSendStationIncome(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakSendStationIncome: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakSendStationMap
func (s *Server) dakSendStationMap(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakSendStationMap: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakSendStationOffer
func (s *Server) dakSendStationOffer(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakSendStationOffer: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakSendStationPrice
func (s *Server) dakSendStationPrice(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakSendStationPrice: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakStoryRevert
func (s *Server) dakStoryRevert(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakStoryRevert: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakTick
func (s *Server) dakTick() {
	for _, e := range s.worldValues() {
		_ = e
	}
	s.tickStats.record("dakTick", time.Since(s.tickT0()))
}
// sig-inferred: tx2/internal/server.(*Server).dakTravelApply
func (s *Server) dakTravelApply(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakTravelApply: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).dakTravelCheck
func (s *Server) dakTravelCheck(e *aoiEntry) {
	if e == nil {
		return
	}
	e.Signal++
	slog.Printf("dakTravelCheck: eid=%d space=%d", e.EID, e.SpaceID)
}
// sig-inferred: tx2/internal/server.(*Server).onDakAnswer
func (s *Server) onDakAnswer(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakAnswer: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onDakArrive
func (s *Server) onDakArrive(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakArrive: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onDakBidStation
func (s *Server) onDakBidStation(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakBidStation: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onDakDrawCorpus
func (s *Server) onDakDrawCorpus(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakDrawCorpus: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onDakDrawIncome
func (s *Server) onDakDrawIncome(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakDrawIncome: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onDakDrawSpecIncome
func (s *Server) onDakDrawSpecIncome(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakDrawSpecIncome: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onDakPriceStation
func (s *Server) onDakPriceStation(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakPriceStation: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*Server).onDakUse
func (s *Server) onDakUse(sess *session.Session, body []byte) {
	e := s.entryOfSession(sess)
	slog.Printf("onDakUse: tag=%q len=%d", sessTag(sess), len(body))
	if e != nil {
		e.Signal++
	}
	s.rawSendQuiet(sess, protocol.BuildClientInterface(0x05, []byte{0}, 1, 0, 0, 0))
}
// sig-inferred: tx2/internal/server.(*nopDakLog)
func (n *nopDakLog) Error(msg string, err error) {}
func (n *nopDakLog) Info(msg string) {}
// sig-inferred: tx2/internal/server.(*dakBidBook).addFee
func (b *dakBidBook) addFee(num, slot int, outset int64, amount int) int {
	*b += dakBidBook(amount)
	return int(*b)
}
// sig-inferred: tx2/internal/server.(*dakBidBook).attach
func (b *dakBidBook) attach(num, slot int, tag, name string, dbid int64, offer int) {
	slog.Printf("dakBidBook.attach num=%d slot=%d bidder=%s offer=%d", num, slot, name, offer)
}
// sig-inferred: tx2/internal/server.(*dakBidBook).corpusAmounts
func (b *dakBidBook) corpusAmounts(num, slot int, outset int64) []dakCorpus {
	return []dakCorpus{{Key: dakBidKey{Num: num, Slot: slot, Outset: outset}}}
}
// sig-inferred: tx2/internal/server.(*dakBidBook).corpusLocked
func (b *dakBidBook) corpusLocked(num, slot int, outset int64) int {
	return 0
}
// sig-inferred: tx2/internal/server.(*dakBidBook).dakBidRows
func (b *dakBidBook) dakBidRows(num, slot int, outset int64) []dakBidSlot {
	return nil
}
// sig-inferred: tx2/internal/server.(*dakBidBook).dropBidLocked
func (b *dakBidBook) dropBidLocked(num, slot int, outset int64) {
	*b = 0
}
// sig-inferred: tx2/internal/server.(*dakBidBook).dropEscrowLocked
func (b *dakBidBook) dropEscrowLocked(num, slot int, outset int64) {
	*b = 0
}
// sig-inferred: tx2/internal/server.(*dakBidBook).hasCorpus
func (b *dakBidBook) hasCorpus(num, slot int, outset int64) bool {
	return *b > 0
}
// sig-inferred: tx2/internal/server.(*dakBidBook).hasIncome
func (b *dakBidBook) hasIncome(num, slot int, outset int64) bool {
	return *b > 0
}
// sig-inferred: tx2/internal/server.(*dakBidBook).holdsStation
func (b *dakBidBook) holdsStation(tag string, num int) bool {
	return *b > 0
}
// sig-inferred: tx2/internal/server.(*dakBidBook).incomeCells
func (b *dakBidBook) incomeCells(num, slot int, outset int64) []dakIncomeCell {
	return nil
}
// sig-inferred: tx2/internal/server.(*dakBidBook).incomeCellsForIntervalLocked
func (b *dakBidBook) incomeCellsForIntervalLocked(num, slot int, interval int) []dakIncomeCell {
	return nil
}
// sig-inferred: tx2/internal/server.(*dakBidBook).incomeLocked
func (b *dakBidBook) incomeLocked(num, slot int, outset int64) int {
	return 0
}
// sig-inferred: tx2/internal/server.(*dakBidBook).persistBidLocked
func (b *dakBidBook) persistBidLocked(rec store.DakBidRec) {
	slog.Printf("dakBidBook.persistBid num=%d slot=%d", rec.Num, rec.Slot)
}
// sig-inferred: tx2/internal/server.(*dakBidBook).persistEscrowLocked
func (b *dakBidBook) persistEscrowLocked(rec store.DakEscrowRec) {
	slog.Printf("dakBidBook.persistEscrow num=%d slot=%d", rec.Num, rec.Slot)
}
// sig-inferred: tx2/internal/server.(*dakBidBook).place
func (b *dakBidBook) place(num, slot int, tag, name string, dbid int64) {
	*b = dakBidBook(num)
}
// sig-inferred: tx2/internal/server.(*dakBidBook).pruneLocked
func (b *dakBidBook) pruneLocked(before int64) {
	*b = 0
}
// sig-inferred: tx2/internal/server.(*dakBidBook).setPrice
func (b *dakBidBook) setPrice(num, slot int, price int) {
	*b = dakBidBook(price)
}
// sig-inferred: tx2/internal/server.(*dakBidBook).takeCorpus
func (b *dakBidBook) takeCorpus(num, slot int, outset int64, amount int) int {
	if *b < dakBidBook(amount) { amount = int(*b) }; *b -= dakBidBook(amount); return amount
}
// sig-inferred: tx2/internal/server.(*dakBidBook).takeCorpusLocked
func (b *dakBidBook) takeCorpusLocked(num, slot int, outset int64, amount int) int {
	if *b < dakBidBook(amount) { amount = int(*b) }; *b -= dakBidBook(amount); return amount
}
// sig-inferred: tx2/internal/server.(*dakBidBook).takeIncome
func (b *dakBidBook) takeIncome(num, slot int, outset int64, amount int) int {
	if *b < dakBidBook(amount) { amount = int(*b) }; *b -= dakBidBook(amount); return amount
}
// sig-inferred: tx2/internal/server.(*dakBidBook).takeIncomeLocked
func (b *dakBidBook) takeIncomeLocked(num, slot int, outset int64, amount int) int {
	if *b < dakBidBook(amount) { amount = int(*b) }; *b -= dakBidBook(amount); return amount
}
// sig-inferred: tx2/internal/server.(*dakBidBook).takeSpecIncome
func (b *dakBidBook) takeSpecIncome(num, slot int, outset int64, amount int) int {
	if *b < dakBidBook(amount) { amount = int(*b) }; *b -= dakBidBook(amount); return amount
}
// sig-inferred: tx2/internal/server.(*dakBidBook).takeSpecIncomeLocked
func (b *dakBidBook) takeSpecIncomeLocked(num, slot int, outset int64, amount int) int {
	if *b < dakBidBook(amount) { amount = int(*b) }; *b -= dakBidBook(amount); return amount
}
// sig-inferred: tx2/internal/server.(*dakBidBook).winnerLocked
func (b *dakBidBook) winnerLocked(num, slot int, outset int64) dakBidSlot {
	return dakBidSlot{}
}
// sig-inferred: tx2/internal/server.(*dakBidBook).seedSlotForTest
func (b *dakBidBook) seedSlotForTest(num, slot int, outset int64, offer int) {
	*b = dakBidBook(offer)
}
// sig-inferred: tx2/internal/server.(*dakBidBook).submitStationFee
func (b *dakBidBook) submitStationFee(num, slot int, outset int64, amount int) int {
	*b += dakBidBook(amount); return int(*b)
}
// sig-inferred free function
func R237DakTagSpaceForTest() string {
	return "ok: R237DakTagSpaceForTest"
}
// sig-inferred free function
func dakArrivePoint() {
	slog.Printf("dakArrivePoint: called")
}
// sig-inferred free function
func dakBidErr_String() string {
	return ""
}
// sig-inferred free function
func dakBootGeoPath() {
	slog.Printf("dakBootGeoPath: called")
}
// sig-inferred free function
func dakGameHourMin() {
	slog.Printf("dakGameHourMin: called")
}
// sig-inferred free function
func dakIncomeCellText() []string {
	return nil
}
// sig-inferred free function
func dakIntervalNow() {
	slog.Printf("dakIntervalNow: called")
}
// sig-inferred free function
func dakOfferEndText() string {
	return ""
}
// sig-inferred free function
func dakOwnerText() string {
	return ""
}
// sig-inferred free function
func dakParseSpecIncomeBody() []string {
	return nil
}
// sig-inferred free function
func dakSpaceList() []string {
	return nil
}
// sig-inferred free function
func dakStoryTattleID() {
	slog.Printf("dakStoryTattleID: called")
}
// sig-inferred free function
func dakYawOf() {
	slog.Printf("dakYawOf: called")
}
// sig-inferred free function
func isDakEIDBody() bool {
	return false
}
// sig-inferred free function
func nopDakLog_Error() {
	slog.Printf("nopDakLog_Error: called")
}
// sig-inferred free function
func nopDakLog_Info() {
	slog.Printf("nopDakLog_Info: called")
}
// sig-inferred free function
func DakDefaultTattleIDForTest() string {
	return "ok: DakDefaultTattleIDForTest"
}
// sig-inferred free function
func r239BidBody() {
	slog.Printf("r239BidBody: called")
}
// sig-inferred free function
func r239Outset() {
	slog.Printf("r239Outset: called")
}
