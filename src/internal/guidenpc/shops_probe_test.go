package guidenpc

import (
	"os"
	"testing"
)

// G1 probe (orig-shop-goods-20261231): the extracted ORIG embedded shopDoc
// (259 shops / 2724 items) must load through the loadShops probe paths and
// land in the shops map (罗三 136 -> [2233,2236], 方玄 170 -> 18 items).
// Tests run with cwd = package dir, so chdir to the repo root and reload
// (load() is idempotent via the loaded flag; reset it for the probe).
func TestShopsEmbeddedTableLoaded(t *testing.T) {
	mu.Lock()
	prevRoot := os.Getenv("TW2_ROOT")
	prevLoaded, prevShops := loaded, shops
	os.Setenv("TW2_ROOT", "../..")
	loaded = false
	shops = map[int]Shop{}
	mu.Unlock()
	defer func() {
		mu.Lock()
		if prevRoot == "" {
			os.Unsetenv("TW2_ROOT")
		} else {
			os.Setenv("TW2_ROOT", prevRoot)
		}
		loaded = prevLoaded
		shops = prevShops
		mu.Unlock()
	}()
	load()
	mu.RLock()
	defer mu.RUnlock()
	goods := func(id int) []int {
		s, ok := shops[id]
		if !ok {
			return nil
		}
		return s.Items
	}
	g136 := goods(136)
	if len(g136) != 2 || g136[0] != 2233 || g136[1] != 2236 {
		t.Fatalf("罗三(136) goods=%v want [2233,2236]", g136)
	}
	if len(goods(170)) != 18 {
		t.Fatalf("方玄(170) goods len=%d want 18", len(goods(170)))
	}
	if len(shops) != 259 {
		t.Fatalf("shops loaded=%d want 259", len(shops))
	}
}
