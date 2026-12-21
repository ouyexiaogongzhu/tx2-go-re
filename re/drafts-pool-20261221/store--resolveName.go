package server

import (
	"strings"
	"testing"
)

// resolveName 對應 tx2/internal/store.resolveName：alias map → 黑名單 prefix → 執行期 name map 三層解析。
// 黑名單命中時用 prefix+name 砌 key 查 alias，再對查返嘅字串做保留字比對。
func (s *Store) resolveName(name string) string {
	if v, ok := s.nameAlias[strings.ToLower(name)]; ok {
		return s.primitive(name, v, "alias")
	}
	if s.nameBanned[name] {
		v := s.nameAlias[namePrefix+name]
		switch v {
		case "unresolved", "missing", "blottype":
			return v
		}
		return v
	}
	if v, ok := s.runtimeName[name]; ok && v != "" {
		return v
	}
	return s.nameAlias[namePrefix+name]
}

func TestResolveName(t *testing.T) {
	s := &Store{
		nameAlias:   map[string]string{"bob": "robert"},
		nameBanned:  map[string]bool{"admin": true},
		runtimeName: map[string]string{"live": ""},
	}
	if got := s.resolveName("BOB"); got != "robert" {
		t.Fatalf("alias: %q", got)
	}
	if got := s.resolveName("live"); got != "" {
		t.Fatalf("runtime empty must stay empty: %q", got)
	}
	if got := s.resolveName("admin"); got != "" {
		t.Fatalf("banned: %q", got)
	}
}

// --- TODO-orphan 殼（單檔 vet 用，合併時刪） ---
// 真 Store 在 tx2/internal/store/types.go:257；真 resolveName(name) (Resolved, bool) 在
// store_impl.go:658，簽名同本 draft 方法形唔同。nameAlias／nameBanned／runtimeName 對應
// ORIG alias 表／黑名單／執行期 name 表，真欄位未還原；namePrefix 黑名單 prefix 字面量未還原。
type Store struct {
	nameAlias   map[string]string
	nameBanned  map[string]bool
	runtimeName map[string]string
}

func (s *Store) primitive(a, b, key string) string { _, _, _ = a, b, key; return "" }

const namePrefix = "name:"
