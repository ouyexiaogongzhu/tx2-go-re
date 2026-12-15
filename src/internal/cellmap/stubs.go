// cellmap splits a space into cells along X/Z for AOI grid bucketing.
package cellmap

import (
	"fmt"
	"sort"
)

// New builds a Layout for space with split coordinates (world units).
func New(space uint32, splits []float64) *Layout {
	s := append([]float64(nil), splits...)
	sort.Float64s(s)
	return &Layout{Space: space, Splits: s}
}

// CellOf returns the cell index containing x (binary search over splits).
func (l *Layout) CellOf(x float64) int {
	// behavior-inferred: cell index = number of splits <= x.
	i := sort.SearchFloat64s(l.Splits, x)
	return i
}

// Describe renders the layout for logs / selfcheck.
func (l *Layout) Describe() string {
	return fmt.Sprintf("cellmap space=%d cells=%d splits=%v", l.Space, len(l.Splits)+1, l.Splits)
}
