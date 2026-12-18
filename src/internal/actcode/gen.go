// actcode code generation ported from zword actcode--*.c (tw2server.exe,
// binary be8c7450…):
//
//	NewGen        @0x7d34a0  crypto/rand 32-byte key -> AES-256 cipher; Gen{block,seq=0}
//	(*Gen).Next   @0x7d3600  validate count>0 + length∈[8,32]; dedup batch via map
//	(*Gen).one    @0x7d3980  seq++; 16-byte block {nanotime_lo32,0,seq,rand4};
//	                          AES-ECB encrypt; each byte -> alphabet[b>>3]
//
// The alphabet (32 chars, no I/O/0/1) is the blob at 0xcfb115:
//
//	ABCDEFGHJKLMNPQRSTUVWXYZ23456789
//
// A code is `length` characters (rounded up to 16-byte cipher blocks,
// truncated to length). The rand-keyed Gen (NewGen) mixes a monotonic seq with
// the wall clock and 4 fresh crypto/rand bytes per code, so codes are unique
// per generation; Next() drops any intra-batch collisions.
//
// NewGenSeed (tx2seed reproducibility) builds a deterministic Gen: the
// per-code block is sha256(key‖seq), so the same seed yields the same sequence
// across runs.
package actcode

import (
	"crypto/aes"
	"crypto/cipher"
	crand "crypto/rand"
	"crypto/sha256"
	"encoding/binary"
	"strings"
	"time"
)

const alphabet = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789" // no I/O/0/1

// NewGen builds a generator with a fresh random AES-256 key (the original
// NewGen @0x7d34a0 reads 32 bytes from crypto/rand; codes are not reproducible
// across processes).
func NewGen() *Gen {
	var key [32]byte
	if _, err := crand.Read(key[:]); err != nil {
		return nil
	}
	return newGen(key[:], false)
}

// NewGenSeed builds a deterministic generator from sha256(seed). The same
// seed always yields the same code sequence (used by tx2seed).
func NewGenSeed(seed string) *Gen {
	sum := sha256.Sum256([]byte(seed))
	return newGen(sum[:], true)
}

func newGen(key []byte, det bool) *Gen {
	blk, err := aes.NewCipher(key)
	if err != nil {
		return nil
	}
	g := &Gen{block: blk, det: det}
	copy(g.key[:], key)
	return g
}

// Next @0x7d3600 returns a batch of n deduplicated codes, each `length`
// characters (clamped to the [8,32] window the original validates).
func (s *Gen) Next(n, length int) []string {
	if n <= 0 {
		return nil
	}
	if length < 8 {
		length = 8
	}
	if length > 32 {
		length = 32
	}
	out := make([]string, 0, n)
	seen := make(map[string]bool, n)
	for i := 0; i < n; i++ {
		c := s.one(length)
		if !seen[c] {
			seen[c] = true
			out = append(out, c)
		}
	}
	return out
}

// one @0x7d3980 builds a single code. Under the lock it bumps seq, then packs
// a 16-byte block and runs it through the AES block cipher (ECB, one block).
// Each ciphertext byte maps to alphabet[b>>3]; `length` characters are emitted
// (16 per block, truncated at length).
//
// Rand Gen block: low 32 bits of the wall-clock nanos, a zero word, seq, and 4
// crypto/rand bytes. Deterministic (seeded) Gen block: sha256(key‖seq)[:16].
func (s *Gen) one(length int) string {
	s.mu.Lock()
	s.seq++
	seq := s.seq
	s.mu.Unlock()

	if length <= 0 {
		length = 16
	}
	blocks := (length + 15) / 16

	var out strings.Builder
	out.Grow(blocks * 16)
	var block, enc [16]byte
	for b := 0; b < blocks; b++ {
		if s.det {
			var sb [8]byte
			binary.LittleEndian.PutUint64(sb[:], uint64(seq)^uint64(b))
			hh := sha256.Sum256(append(s.key[:], sb[:]...))
			copy(block[:], hh[:16])
		} else {
			binary.LittleEndian.PutUint32(block[0:4], uint32(time.Now().UnixNano()))
			binary.LittleEndian.PutUint32(block[4:8], 0)
			binary.LittleEndian.PutUint32(block[8:12], seq)
			var r [4]byte
			_, _ = crand.Read(r[:])
			copy(block[12:16], r[:])
		}

		if s.block != nil {
			s.block.Encrypt(enc[:], block[:])
		} else {
			enc = block
		}
		for i := 0; i < 16 && out.Len() < length; i++ {
			out.WriteByte(alphabet[enc[i]>>3])
		}
	}
	return out.String()
}

// group4 renders a raw byte slice as grouped alphabet chars (2 bytes -> 4
// chars, dash-separated); retained from the original helper set.
func group4(b []byte) string {
	var sb strings.Builder
	for i := 0; i+1 <= len(b); i += 2 {
		if i > 0 {
			sb.WriteByte('-')
		}
		v := uint32(b[i])<<8 | uint32(b[i+1])
		for j := 0; j < 4; j++ {
			sb.WriteByte(alphabet[(v>>uint(j*5))%uint32(len(alphabet))])
		}
	}
	return sb.String()
}

// ensure cipher import is used even if Gen.block type changes.
var _ cipher.Block