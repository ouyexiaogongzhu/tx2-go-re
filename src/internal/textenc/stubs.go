// textenc provides GBK encode/decode for client wire text.
package textenc

import (
	"strings"

	"golang.org/x/text/encoding/simplifiedchinese"
)

// DecodeGBK converts GBK bytes to a UTF-8 Go string.
func DecodeGBK(b []byte) string {
	if len(b) == 0 {
		return ""
	}
	// strip NUL padding common in fixed-width wire fields
	b = trimNUL(b)
	s, err := simplifiedchinese.GBK.NewDecoder().Bytes(b)
	if err != nil {
		return string(b) // best effort
	}
	return strings.TrimRight(string(s), "\x00 ")
}

// EncodeGBK converts a UTF-8 Go string to GBK bytes.
func EncodeGBK(s string) ([]byte, error) {
	return simplifiedchinese.GBK.NewEncoder().Bytes([]byte(s))
}

// CanEncodeGBK reports whether s survives a GBK round trip losslessly.
func CanEncodeGBK(s string) bool {
	b, err := EncodeGBK(s)
	if err != nil {
		return false
	}
	return strings.TrimSpace(DecodeGBK(b)) == strings.TrimSpace(s)
}

func encodeBestEffort(s string) []byte {
	b, err := EncodeGBK(s)
	if err != nil {
		return []byte(s)
	}
	return b
}

func decodeWith(b []byte, enc string) string {
	if strings.EqualFold(enc, "gbk") || enc == "" {
		return DecodeGBK(b)
	}
	return string(b)
}

func trimNUL(b []byte) []byte {
	end := len(b)
	for end > 0 && b[end-1] == 0 {
		end--
	}
	start := 0
	for start < end && b[start] == 0 {
		start++
	}
	return b[start:end]
}
