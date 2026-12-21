package tw2mini

import (
	"fmt"

	"strings"
)

// splitHostPort 對應 ORIG main.splitHostPort：取最後一個 ':' 之後嘅子字串，
// 餵 fmt.Sscanf 解析；冇 ':' 就原樣回傳。
func splitHostPort(s string) (string, int) {
	i := strings.LastIndex(s, ":")
	if i < 0 {
		return s, 0
	}
	var port int
	_, _ = fmt.Sscanf(s[i+1:], "%d", &port) // ORIG 丟棄 (n, err)；格式常數 "%d" 屬 wire 語義，唔可調
	return s, port
}
