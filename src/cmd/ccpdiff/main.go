package main

import (
	"encoding/hex"
	"fmt"
	"tx2/internal/config"
	"tx2/internal/protocol"
)

func main() {
	a := config.AttrBaseForLevelSchool(1, 9)
	fmt.Println("AttrBaseForLevelSchool(1,9):", a)
	ch := protocol.CCPChar{
		SpaceID: 1, VehicleID: 0,
		Pos:   [6]float32{1582, 1, -302, 0, 0, 0},
		Level: 1, School: 9, HP: 92, SP: 240,
		Attrs: [8]uint32{uint32(a[0]), uint32(a[1]), uint32(a[2]), uint32(a[3]), uint32(a[4]), uint32(a[5]), 0, 0},
		MaxHP: 92, MaxSP: 240,
		Name: "\xbc\xd7\xd2\xd2",
	}
	copy(ch.Physique9[:], []byte{0x09, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x80})
	body := protocol.BuildCellPlayerFrame(protocol.CCPOrig155, ch)
	fmt.Println("bodylen", len(body))
	fmt.Println(hex.EncodeToString(body))
}
