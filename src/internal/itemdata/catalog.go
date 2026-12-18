// itemdata loads the client item catalog (item_attr.json exports).
package itemdata

import (
	"encoding/json"
	"fmt"
	"os"
	"path/filepath"
	"sort"
	"strings"
	"sync"

	"tx2/internal/textenc"
)

var (
	mu       sync.RWMutex
	items    = map[int]*Item{}
	catalog  map[int]Entry
	visuals  = map[int]Visual{}
	aliases  = map[int]WeaponAlias{}
	refs     = map[int]LevelRef{}
	loaded   bool
	visErr   string
	aliasErr string
)

func init() { load() }

// Reload forces a full data reload (tests repoint TW2_ROOT after package
// init already ran with an empty environment).
func Reload() {
	mu.Lock()
	loaded = false
	items = map[int]*Item{}
	catalog = nil
	visuals = map[int]Visual{}
	aliases = map[int]WeaponAlias{}
	refs = map[int]LevelRef{}
	loaded = false
	mu.Unlock()
	load()
}

func dataRoot() string {
	if r := os.Getenv("TW2_ROOT"); r != "" {
		return r
	}
	return "."
}

func load() {
	mu.Lock()
	defer mu.Unlock()
	if loaded {
		return
	}
	loaded = true
	root := dataRoot()
	// item_attr.json: {"items": {...}} or array; tolerate several shapes.
	for _, p := range []string{
		filepath.Join(root, "item_attr.json"),
		filepath.Join(root, "exports", "item_attr.json"),
		filepath.Join(root, "data", "item_attr.json"),
		"exports/item_attr.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		parseItemAttr(b)
		if len(items) > 0 {
			break
		}
	}
	loadVisual()
	loadWeaponAlias()
	buildCatalog()
	buildLevelRefs()
}

func parseItemAttr(b []byte) {
	var doc struct {
		Items map[string]json.RawMessage `json:"items"`
	}
	if json.Unmarshal(b, &doc) == nil && len(doc.Items) > 0 {
		for k, raw := range doc.Items {
			// Real item_attr.json shape (bwpack eval_module_data fold):
			// "4001": [{"key":"hp","value":200,"label":"生命恢复值"}, ...]
			var kvs []struct {
				Key   string          `json:"key"`
				Value json.RawMessage `json:"value"`
			}
			if json.Unmarshal(raw, &kvs) == nil && len(kvs) > 0 {
				if it := itemFromKV(k, kvs); it != nil {
					items[it.ID] = it
				}
				continue
			}
			var it Item
			if json.Unmarshal(raw, &it) == nil {
				items[it.ID] = &it
			}
		}
		return
	}
	var rows []Item
	if json.Unmarshal(b, &rows) == nil {
		for i := range rows {
			it := rows[i]
			items[it.ID] = &it
		}
	}
}

// itemFromKV converts the [{"key":..,"value":..}] cdata fold shape into an
// Item. Keys mirror the Item struct json tags.
func itemFromKV(idKey string, kvs []struct {
	Key   string          `json:"key"`
	Value json.RawMessage `json:"value"`
}) *Item {
	it := &Item{}
	ints := map[string]*int{
		"id": &it.ID, "type": &it.Type, "stype": &it.Stype, "pr": &it.Pr,
		"rpr": &it.Rpr, "wt": &it.Wt, "lv": &it.Lv, "mwrap": &it.Mwrap,
		"reqlv": &it.ReqLv, "atype": &it.Atype, "pmin": &it.Pmin,
		"pmax": &it.Pmax, "mdur": &it.Mdur, "sch": &it.Sch, "hgt": &it.Hgt,
		"range": &it.Rng, "atspd": &it.Spd, "mmin": &it.Mmin, "mmax": &it.Mmax,
		"pdef": &it.Pdef, "mdef": &it.Mdef, "avoid": &it.Avoid, "hit": &it.Hit,
		"cri": &it.Cri, "rhp": &it.Rhp, "rsp": &it.Rsp, "mhp": &it.Mhp,
		"msp": &it.Msp, "learn_skill": &it.LearnSkill, "use_sch": &it.UseSch,
		"use_lv": &it.UseLv, "horse": &it.Horse, "power": &it.Power,
		"shape": &it.Shape, "need_target": &it.NeedTarget,
		"prototype": &it.Prototype, "hp": &it.Hp, "sp": &it.Sp,
		"use_max_lv": &it.UseMaxLv, "self_cooldown": &it.SelfCooldown,
		"common_cooldown": &it.CommonCooldown, "food_time": &it.FoodTime,
		"dst": &it.Dst, "pp": &it.PP, "utime": &it.Utime, "str": &it.Str,
		"con": &it.Con, "int": &it.Int, "mind": &it.Mind, "dex": &it.Dex,
		"dog": &it.Dog, "ntr": &it.Ntr, "nconsign": &it.Nconsign,
	}
	strs := map[string]*string{"name": &it.Name, "intro": &it.Intro}
	for _, kv := range kvs {
		if p, ok := ints[kv.Key]; ok {
			var v int
			if json.Unmarshal(kv.Value, &v) == nil {
				*p = v
			}
			continue
		}
		if p, ok := strs[kv.Key]; ok {
			var v string
			if json.Unmarshal(kv.Value, &v) == nil {
				*p = v
			}
		}
	}
	if it.ID == 0 {
		fmt.Sscanf(idKey, "%d", &it.ID)
	}
	if it.ID == 0 {
		return nil
	}
	return it
}

func loadVisual() {
	root := dataRoot()
	for _, p := range []string{
		filepath.Join(root, "item_visual.json"),
		filepath.Join(root, "exports", "item_visual.json"),
		"exports/item_visual.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var doc map[string]Visual
		if json.Unmarshal(b, &doc) != nil {
			visErr = p + ": parse"
			continue
		}
		for k, v := range doc {
			var id int
			for _, c := range k {
				if c < '0' || c > '9' {
					id = -1
					break
				}
				id = id*10 + int(c-'0')
			}
			if id >= 0 {
				visuals[id] = v
			}
		}
		break
	}
}

func loadWeaponAlias() {
	root := dataRoot()
	for _, p := range []string{
		filepath.Join(root, "weapon_alias.json"),
		filepath.Join(root, "exports", "weapon_alias.json"),
		"exports/weapon_alias.json",
	} {
		b, err := os.ReadFile(p)
		if err != nil {
			continue
		}
		var doc map[string]WeaponAlias
		if json.Unmarshal(b, &doc) != nil {
			aliasErr = p + ": parse"
			continue
		}
		for k, v := range doc {
			var id int
			for _, c := range k {
				if c < '0' || c > '9' {
					id = -1
					break
				}
				id = id*10 + int(c-'0')
			}
			if id >= 0 {
				aliases[id] = v
			}
		}
		break
	}
}

func buildCatalog() {
	catalog = map[int]Entry{}
	for id, it := range items {
		catalog[id] = Entry{
			ID:    id,
			Name:  it.Name,
			Type:  it.Type,
			Kind:  it.Kind(),
			Stype: it.Stype,
			Lv:    it.Lv,
			ReqLv: it.ReqLv,
			Wt:    it.Wt,
			Mwrap: it.Mwrap,
			Pr:    it.Pr,
			Rpr:   it.Rpr,
			Sch:   it.Sch,
			Model: it.ModelString(),
		}
		if v, ok := visuals[id]; ok {
			e := catalog[id]
			e.Visual = true
			e.Icon = v.Icon
			e.Model = v.Model
			catalog[id] = e
		}
	}
}

// Kind classifies the item (weapon/armor/food/...). behavior-inferred from
// the type/stype columns of item_attr.
func (it *Item) Kind() string {
	switch {
	case it.IsEquip():
		return "equip"
	case it.IsFood():
		return "food"
	case it.Horse > 0:
		return "mount"
	default:
		return "misc"
	}
}

func (it *Item) ModelString() string { return "" }

func buildLevelRefs() {
	refs = map[int]LevelRef{}
	// behavior-inferred: per-level reference attack/def from equip pool medians.
	weaps := equipsAscending(true)
	armors := equipsAscending(false)
	for lv := 1; lv <= 99; lv += 5 {
		r := LevelRef{SrcLv: lv}
		if len(weaps) > 0 {
			r.AtkMin, r.AtkMax = medianAtk(weaps, lv)
			r.Weapons = len(weaps)
		}
		if len(armors) > 0 {
			r.PhyDef, r.MagDef = medianDef(armors, lv)
			r.Armors = len(armors)
		}
		refs[lv] = r
	}
}

func equipsAscending(weapon bool) []*Item {
	var out []*Item
	for _, it := range items {
		if !it.IsEquip() {
			continue
		}
		if weapon == (it.Type >= 1 && it.Type <= 9) {
			out = append(out, it)
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i].Pmin < out[j].Pmin })
	return out
}

func medianAtk(es []*Item, lv int) (int, int) {
	var mins, maxs []int
	for _, e := range es {
		if e.ReqLv <= lv {
			mins = append(mins, e.Pmin)
			maxs = append(maxs, e.Pmax)
		}
	}
	return median(mins), median(maxs)
}

func medianDef(es []*Item, lv int) (int, int) {
	var pd, md []int
	for _, e := range es {
		if e.ReqLv <= lv {
			pd = append(pd, e.Pdef)
			md = append(md, e.Mdef)
		}
	}
	return median(pd), median(md)
}

func median(v []int) int {
	if len(v) == 0 {
		return 0
	}
	s := append([]int(nil), v...)
	sort.Ints(s)
	return s[len(s)/2]
}

// Get returns the item row.
func Get(id int) (*Item, bool) {
	mu.RLock()
	defer mu.RUnlock()
	it, ok := items[id]
	return it, ok
}

// All returns every loaded item.
func All() []*Item {
	mu.RLock()
	defer mu.RUnlock()
	out := make([]*Item, 0, len(items))
	for _, it := range items {
		out = append(out, it)
	}
	sort.Slice(out, func(i, j int) bool { return out[i].ID < out[j].ID })
	return out
}

// Equipments returns all equip items.
func Equipments() []*Item {
	var out []*Item
	for _, it := range All() {
		if it.IsEquip() {
			out = append(out, it)
		}
	}
	return out
}

// EquipPool returns equip ids sorted ascending (weapon=true filters weapons).
func EquipPool(weapon bool) []int {
	var out []int
	for _, it := range Equipments() {
		if weapon == (it.Type >= 1 && it.Type <= 9) {
			out = append(out, it.ID)
		}
	}
	sort.Ints(out)
	return out
}

// Props returns the prop-bearing items (items with attr rows).
func Props() map[int]map[string]int {
	mu.RLock()
	defer mu.RUnlock()
	out := map[int]map[string]int{}
	for id, it := range items {
		if len(it.Extra) > 0 || len(it.Tricks) > 0 {
			m := map[string]int{}
			for k, v := range it.Extra {
				m[k] = v
			}
			out[id] = m
		}
	}
	return out
}

// NameCN returns the UTF-8 name of an item.
func NameCN(id int) string {
	it, ok := Get(id)
	if !ok {
		return ""
	}
	return it.Name
}

// NameGBK returns the GBK wire name of an item.
func NameGBK(id int) []byte {
	name := NameCN(id)
	if name == "" {
		return nil
	}
	b, err := textenc.EncodeGBK(name)
	if err != nil {
		return []byte(name)
	}
	return b
}

// EntryOf returns the catalog entry.
func EntryOf(id int) (Entry, bool) {
	mu.RLock()
	defer mu.RUnlock()
	e, ok := catalog[id]
	return e, ok
}

// CombatOf returns the combat stats block of an item.
func CombatOf(id int) (Combat, bool) {
	it, ok := Get(id)
	if !ok {
		return Combat{}, false
	}
	return Combat{
		PhyAtkMin: it.Pmin, PhyAtkMax: it.Pmax,
		MagAtkMin: it.Mmin, MagAtkMax: it.Mmax,
		PhyDef: it.Pdef, MagDef: it.Mdef,
		Hit: it.Hit, Avoid: it.Avoid, Cri: it.Cri,
		HpRegen: it.Rhp, SpRegen: it.Rsp,
		MaxHP: it.Mhp, MaxSP: it.Msp,
	}, true
}

// SlotOf returns the equip slot index for an item. behavior-inferred:
// derived from type ranges of the client item table.
func SlotOf(id int) int {
	it, ok := Get(id)
	if !ok || !it.IsEquip() {
		return -1
	}
	switch {
	case it.Type == 1:
		return 0 // weapon
	case it.Type == 2:
		return 1 // helmet
	case it.Type == 3:
		return 2 // armor
	case it.Type == 4:
		return 3 // boots
	case it.Type == 5:
		return 4 // belt
	case it.Type == 6:
		return 5 // necklace
	case it.Type == 7:
		return 6 // bracelet
	case it.Type == 8:
		return 7 // ring
	case it.Type == 9:
		return 8 // shield
	}
	return -1
}

// WeaponAliasOf resolves an alias target item id.
func WeaponAliasOf(id int) (WeaponAlias, bool) {
	mu.RLock()
	defer mu.RUnlock()
	a, ok := aliases[id]
	return a, ok
}

// RefForLevel returns the level reference stats bucket.
func RefForLevel(lv int) (LevelRef, bool) {
	mu.RLock()
	defer mu.RUnlock()
	r, ok := refs[(lv/5)*5]
	return r, ok
}

// RefForLevelSmooth interpolates between level reference buckets.
func RefForLevelSmooth(lv int) LevelRef {
	lo, ok1 := RefForLevel(lv - lv%5)
	hi, ok2 := RefForLevel(lv - lv%5 + 5)
	if !ok1 || !ok2 {
		return LevelRef{SrcLv: lv}
	}
	f := float64(lv%5) / 5.0
	lerp := func(a, b int) int { return a + int(float64(b-a)*f) }
	return LevelRef{
		AtkMin: lerp(lo.AtkMin, hi.AtkMin), AtkMax: lerp(lo.AtkMax, hi.AtkMax),
		PhyDef: lerp(lo.PhyDef, hi.PhyDef), MagDef: lerp(lo.MagDef, hi.MagDef),
		SrcLv: lv,
	}
}

// HasVisual reports whether the item has a visual row.
func HasVisual(id int) bool {
	mu.RLock()
	defer mu.RUnlock()
	_, ok := visuals[id]
	return ok
}

// VisualTotal returns the loaded visual row count.
func VisualTotal() int {
	mu.RLock()
	defer mu.RUnlock()
	return len(visuals)
}

// VisualErr returns the visual load error, if any.
func VisualErr() string { return visErr }

// WeaponAliasTotal returns the loaded alias count.
func WeaponAliasTotal() int {
	mu.RLock()
	defer mu.RUnlock()
	return len(aliases)
}

// WeaponAliasQuiverCount returns alias rows of kind quiver.
func WeaponAliasQuiverCount() int {
	mu.RLock()
	defer mu.RUnlock()
	n := 0
	for _, a := range aliases {
		if a.Kind == "quiver" {
			n++
		}
	}
	return n
}

// WeaponAliasErr returns the alias load error, if any.
func WeaponAliasErr() string { return aliasErr }

// EquipTotal returns the equip item count.
func EquipTotal() int {
	n := 0
	for _, it := range All() {
		if it.IsEquip() {
			n++
		}
	}
	return n
}

// PropTotal returns items carrying prop rows.
func PropTotal() int { return len(Props()) }

// Total returns the loaded item count.
func Total() int {
	mu.RLock()
	defer mu.RUnlock()
	return len(items)
}

func extraOf(id int) map[string]int {
	it, ok := Get(id)
	if !ok {
		return nil
	}
	return it.Extra
}

func tricksOf(id int) map[int]int {
	it, ok := Get(id)
	if !ok {
		return nil
	}
	return it.Tricks
}

// IsEquip reports whether the item is equippable. behavior-inferred: types
// 1..9 are the equip table ranges.
func (s *Item) IsEquip() bool { return s.Type >= 1 && s.Type <= 9 }

// IsFood reports whether the item is a consumable food.
func (s *Item) IsFood() bool { return s.Type == 20 || s.FoodTime > 0 }

// IsInstantRestore reports whether food restores HP/SP instantly.
func (s *Item) IsInstantRestore() bool { return s.IsFood() && s.FoodTime == 0 }

var _ = strings.TrimSpace
