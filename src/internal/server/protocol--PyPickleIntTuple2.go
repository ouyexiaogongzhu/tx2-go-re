package server

// pickleInt appends v as pickle BININT1('K')/BININT2('M')/BININT('J'), LE.
func pickleInt(b []byte, v uint64) []byte {
	switch {
	case v > 0xffff:
		return append(b, 0x4a, byte(v), byte(v>>8), byte(v>>16), byte(v>>24))
	case v > 0xff:
		return append(b, 0x4d, byte(v), byte(v>>8))
	default:
		return append(b, 0x4b, byte(v))
	}
}

// PyPickleIntTuple2 -> \x80\x02 <int a> <int b> \x86 q\x01 .
func PyPickleIntTuple2(a, b uint64) []byte {
	buf := make([]byte, 0, 2)
	buf = append(buf, 0x80, 0x02)
	buf = pickleInt(buf, a)
	buf = pickleInt(buf, b)
	return append(buf, 0x86, 0x71, 0x01, 0x2e)
}
