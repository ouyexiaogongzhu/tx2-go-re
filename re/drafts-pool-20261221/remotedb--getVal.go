package server

import "encoding/binary"

import "time"

// getVal 對應 tx2/internal/remotedb.getVal：由 decoder 剝一個 type tag，再按 tag 解一個 value。
// tag 常數 0..6 係 wire 協定，保持字面。
func getVal(d *decoder) any {
	b, ok := d.need(1)
	if !ok {
		return nil
	}
	switch b[0] { // draft 語義修正：need(1) 回 []byte，switch 首字節
	case 0:
		return nil
	case 1:
		return d.u64()
	case 2:
		return d.u64()
	case 3:
		if _, ok := d.need(1); !ok {
			return nil
		}
		return d.bool()
	case 4:
		return d.raw()
	case 5:
		return d.str()
	case 6:
		nsec := d.u64()
		sec := nsec / 1e9
		nsec %= 1e9
		loc := d.u32() // 位置索引；ORIG 直接塞入 time.Time.loc，未對表
		return time.Unix(int64(sec), int64(int32(nsec))).In(locOf(loc))
	}
	return nil
}

func locOf(idx uint32) *time.Location { return time.Local } // shortcut: ORIG 用索引直插 loc 指標，未還原位置表；有跨時區/UTC 存檔前升级为查表

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// decoder 本體未還原：真 remotedb wire 解碼在 tx2/internal/remotedb/wire.go 內聯，無 decoder 型。
// 殼只提供本 draft 用到嘅方法組（need/u64/u32/bool/raw/str），wire 格式照 getVal tag 常數 0..6。
type decoder struct {
	buf []byte
	off int
}

func (d *decoder) need(n int) ([]byte, bool) {
	if d.off+n > len(d.buf) {
		return nil, false
	}
	b := d.buf[d.off : d.off+n]
	d.off += n
	return b, true
}

func (d *decoder) u64() uint64 {
	b, ok := d.need(8)
	if !ok {
		return 0
	}
	return binary.BigEndian.Uint64(b)
}

func (d *decoder) u32() uint32 {
	b, ok := d.need(4)
	if !ok {
		return 0
	}
	return binary.BigEndian.Uint32(b)
}

func (d *decoder) bool() bool {
	b, ok := d.need(1)
	return ok && b[0] != 0
}

func (d *decoder) raw() []byte {
	b, ok := d.need(4)
	if !ok {
		return nil
	}
	n := int(binary.BigEndian.Uint32(b))
	out, _ := d.need(n)
	return out
}

func (d *decoder) str() string { return string(d.raw()) }
