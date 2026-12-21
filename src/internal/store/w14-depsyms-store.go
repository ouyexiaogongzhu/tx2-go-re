package store

// W14 dep-syms：DakPersistBid 薄 facade（ORIG dakBidBook persist 面；
// submitStationFee 稿引用）。行 SaveDakBid 同一管道（store_impl.go:2623）。
func (s *Store) DakPersistBid(r DakBidRec) error { return s.SaveDakBid(r) }
