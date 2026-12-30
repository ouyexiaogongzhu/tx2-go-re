// looks maps birthplaces and physique creation choices.
package looks

import (
	"os"
	"strconv"
	"strings"
	"sync"
)

var (
	mu          sync.RWMutex
	birthplaces []Birthplace
	loaded      bool
)

func init() {
	loadBirthplaces()
}

func loadBirthplaces() {
	mu.Lock()
	defer mu.Unlock()
	if loaded {
		return
	}
	loaded = true
	// TW2_BIRTHPLACES may override with JSON-ish "key,name,x,y,z,spaceNo,clientSpaceNo" lines.
	// Keys follow the client spaceDict (tx2/exports/space_names.json, pk-3ed5c7c6:
	// 燕丘=zb(3) 雷泽=zz(5)) — supersedes the round-6A z/zb guess. Coords for
	// jn/zy/bs are the entryDict(44470ff7.py:174) spawn rows (tx2/exports/spawn_points.json,
	// merchant-centroid cross-check; jn y lifted 3.4→4.4 per pk-0b00c79d);
	// spaces without an export row keep behavior-inferred placeholders.
	defaults := []Birthplace{
		{Key: "jn", Name: "江南", Pos: [3]float64{1409, 4.4, -257}, SpaceNo: 1, ClientSpaceNo: 1},
		{Key: "zy", Name: "中原", Pos: [3]float64{849, -8, 266}, SpaceNo: 2, ClientSpaceNo: 2},
		{Key: "zb", Name: "燕丘", Pos: [3]float64{300, 10, 300}, SpaceNo: 3, ClientSpaceNo: 3},
		{Key: "bs", Name: "巴蜀", Pos: [3]float64{273, 100, -1535}, SpaceNo: 4, ClientSpaceNo: 4},
		{Key: "zz", Name: "雷泽", Pos: [3]float64{300, 10, 300}, SpaceNo: 5, ClientSpaceNo: 5},
		{Key: "jl", Name: "九黎", Pos: [3]float64{300, 10, 300}, SpaceNo: 6, ClientSpaceNo: 6},
		{Key: "hq", Name: "黄泉幽境", Pos: [3]float64{300, 10, 300}, SpaceNo: 14, ClientSpaceNo: 14},
		{Key: "yl", Name: "云麓仙居", Pos: [3]float64{300, 10, 300}, SpaceNo: 16, ClientSpaceNo: 16},
		{Key: "tl", Name: "天牢", Pos: [3]float64{300, 10, 300}, SpaceNo: 17, ClientSpaceNo: 17},
	}
	birthplaces = defaults
	if p := os.Getenv("TW2_BIRTHPLACES"); p != "" {
		b, err := os.ReadFile(p)
		if err == nil {
			var out []Birthplace
			for _, line := range strings.Split(string(b), "\n") {
				line = strings.TrimSpace(line)
				if line == "" || strings.HasPrefix(line, "#") {
					continue
				}
				f := strings.Split(line, ",")
				if len(f) < 7 {
					continue
				}
				var bp Birthplace
				bp.Key = strings.TrimSpace(f[0])
				bp.Name = strings.TrimSpace(f[1])
				for i := 0; i < 3; i++ {
					bp.Pos[i], _ = strconv.ParseFloat(strings.TrimSpace(f[2+i]), 64)
				}
				bp.SpaceNo, _ = strconv.Atoi(strings.TrimSpace(f[5]))
				bp.ClientSpaceNo, _ = strconv.Atoi(strings.TrimSpace(f[6]))
				out = append(out, bp)
			}
			if len(out) > 0 {
				birthplaces = out
			}
		}
	}
}

// Birthplaces returns the full birthplace table (copy).
func Birthplaces() []Birthplace {
	mu.RLock()
	defer mu.RUnlock()
	out := make([]Birthplace, len(birthplaces))
	copy(out, birthplaces)
	return out
}

// BirthplaceByKey resolves a birthplace by its map code (jn/zy/bs/...).
func BirthplaceByKey(key string) (Birthplace, bool) {
	mu.RLock()
	defer mu.RUnlock()
	for _, b := range birthplaces {
		if b.Key == key {
			return b, true
		}
	}
	return Birthplace{}, false
}

// BirthplaceByClientSpaceNo resolves the birthplace for a client space number.
func BirthplaceByClientSpaceNo(csn int) (Birthplace, bool) {
	mu.RLock()
	defer mu.RUnlock()
	for _, b := range birthplaces {
		if b.ClientSpaceNo == csn {
			return b, true
		}
	}
	return Birthplace{}, false
}

// PhysiqueFromCreate derives the physique hex string from character creation
// choices (sex, face, hair, head...). behavior-inferred: encodes choices as
// the 4-byte hex physique blob the client expects in create packets.
func PhysiqueFromCreate(sex, face, hair, head int) string {
	b := []byte{byte(sex & 0xff), byte(face & 0xff), byte(hair & 0xff), byte(head & 0xff)}
	const hexd = "0123456789abcdef"
	var sb strings.Builder
	for _, c := range b {
		sb.WriteByte(hexd[c>>4])
		sb.WriteByte(hexd[c&0xf])
	}
	return sb.String()
}
