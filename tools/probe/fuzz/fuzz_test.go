// Package fuzz: W5/T5 fuzz targets over the ksc-generated family decoders
// (tools/probe/fuzzgen). One -fuzz entry (FuzzDecode) drives every decoder via
// the decoders table; per-schema decoders stay individually addressable there.
// Seeds: capture/golden + protocol.json samples + frames.json slices (read-only).
package fuzz

import (
	"bytes"
	"encoding/hex"
	"testing"

	kaitai "github.com/kaitai-io/kaitai_struct_go_runtime/kaitai"
	"w5probe/fuzzgen"
)

func dec(b []byte, rd func(s *kaitai.Stream) error) error { return rd(kaitai.NewStream(bytes.NewReader(b))) }

var decoders = []func([]byte) error{
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsgB801Uplink().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0004SetGameTime().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0005ResetEntities().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0006CreateBasePlayer().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0007CreateCellPlayer().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0008SpaceData().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0009SpaceViewportInfo().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg000aCreateEntity().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg000cEnterAoi().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg000dEnterAoiThruViewport().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0036VoiceData().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0037RestoreClient().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0038RestoreBaseapp().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0035ControlEntity().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0039VersionPointIdentity().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg003aVersionPointSummary().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg003bResourceFragment().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg0040PropertyChannel().Read(s, nil, nil) }) },
	func(b []byte) error { return dec(b, func(s *kaitai.Stream) error { return fuzzgen.NewMsg00ffReplyEnvelope().Read(s, nil, nil) }) },
}

// FuzzDecode feeds the input to every generated family decoder; a panic
// (not a returned parse error) fails the fuzz run.
func FuzzDecode(f *testing.F) {
	for _, s := range SeedsHex {
		if b, err := hex.DecodeString(s); err == nil {
			f.Add(b)
		}
	}
	f.Fuzz(func(t *testing.T, data []byte) {
		for i, d := range decoders {
			func() {
				defer func() {
					if r := recover(); r != nil {
						t.Fatalf("decoder %d panicked: %v (input=%x)", i, r, data)
					}
				}()
				_ = d(data) // parse errors are expected for garbage input
			}()
		}
	})
}
