package server

import (
	"encoding/json"
	"fmt"
	"testing"
)

// shopFile = 內嵌 JSON 商店表；Shops 對應 ORIG 偏移 +0x18 嗰個 map，
// Revision/Count 對應 +0x08/+0x10（原函數尾段寫返入全域嗰兩隻）。
type shopFile struct {
	Revision uint64             `json:"revision"`
	Count    uint64             `json:"count"`
	Shops    map[uint64]shopDef `json:"shops"`
}

type shopDef struct {
	ID uint64 `json:"id"`
}

type Shop shopDef

// loadShops 解析商店 JSON，重建 shopID -> *Shop。data 係原本嘅 g_19666b0/b8/c0。
func loadShops(data []byte) (map[uint64]*Shop, uint64, uint64, error) {
	var f shopFile
	if err := json.Unmarshal(data, &f); err != nil {
		return nil, 0, 0, fmt.Errorf("guidenpc: load shop table: %w", err)
	}
	shops := make(map[uint64]*Shop, len(f.Shops))
	for _, def := range f.Shops {
		s := new(Shop)
		*s = Shop(def)
		shops[s.ID] = s
	}
	return shops, f.Revision, f.Count, nil
}

func TestLoadShops(t *testing.T) {
	m, rev, cnt, err := loadShops([]byte(`{"revision":7,"count":2,"shops":{"11":{"id":11},"22":{"id":22}}}`))
	if err != nil || rev != 7 || cnt != 2 || len(m) != 2 || m[11] == nil || m[22] == nil {
		t.Fatalf("got %v %d %d %v", m, rev, cnt, err)
	}
	if _, _, _, err := loadShops([]byte(`{`)); err == nil {
		t.Fatal("bad json must error")
	}
}
