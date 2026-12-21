package server

import (
	"encoding/json"
	"fmt"
	"os"
	"path/filepath"
	"sort"
	"strconv"
	"testing"
)

// ovSaveLocked 對應 tx2/internal/guidenpc.ovSaveLocked：把 npcs 以 key 排序後
// 轉成 map[string]... marshal 成 JSON，先寫 <path>.tmp 再 rename 到 path（原子替換）。
// dirty 對應 g_19d6c03（save 成功即清）。
func ovSaveLocked(path string, npcs map[uint64]guideNPC, dirty *bool) error {
	if path == "" {
		return fmt.Errorf("guidenpc: overlay save path is empty, nothing to save")
	}

	keys := make([]uint64, 0, len(npcs))
	for k := range npcs {
		keys = append(keys, k)
	}
	sort.Slice(keys, func(i, j int) bool { return keys[i] < keys[j] })

	out := make(map[string]guideNPC, len(keys))
	for _, k := range keys {
		out[strconv.FormatUint(k, 10)] = npcs[k]
	}

	b, err := json.MarshalIndent(out, "", "  ")
	if err != nil {
		return err
	}
	b = append(b, '\n')

	dir := filepath.Dir(path)
	if err := os.MkdirAll(dir, 0o755); err != nil {
		return fmt.Errorf("guidenpc: mkdir %s: %w", dir, err)
	}

	tmp := path + ".tmp"
	if err := os.WriteFile(tmp, b, 0o644); err != nil {
		return fmt.Errorf("guidenpc: write %s: %w", tmp, err)
	}
	if err := os.Rename(tmp, path); err != nil {
		return fmt.Errorf("guidenpc: rename %s: %w", path, err)
	}

	*dirty = false
	return nil
}

// self-check：key 排序 + JSON string key + 尾行 \n
func TestOvSaveLockedSortsKeys(t *testing.T) {
	dir := t.TempDir()
	p := filepath.Join(dir, "sub", "guide.json")
	npcs := map[uint64]guideNPC{30: {}, 10: {}, 20: {}}
	if err := ovSaveLocked(p, npcs, new(bool)); err != nil {
		t.Fatal(err)
	}
	b, _ := os.ReadFile(p)
	if string(b) != "{\n  \"10\": {},\n  \"20\": {},\n  \"30\": {}\n}\n" {
		t.Fatalf("got %q", b)
	}
	if err := ovSaveLocked("", npcs, new(bool)); err == nil {
		t.Fatal("empty path must error")
	}
}

// TODO-orphan: ORIG guideNPC；tx2/internal/guidenpc/types.go:17 係同名異體
// （已改名 Npc，欄位全集）；本 overlay draft 用零值 struct，合併時對返 Npc 或 ORIG 欄位
type guideNPC struct{}
