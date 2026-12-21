package server

import "errors"

// Resolve 對應 ORIG tx2/internal/store.Resolve：先按 kind 首字節分派，
// 分派唔到就砌 composite key 再過同一組 reserved-name 檢查。
func Resolve(kind byte, name, arg string) (string, error) {
	switch kind {
	case 'O', 'h':
		return resolveBlob(name, arg)
	case 'o':
		return resolveSequence("s"+name, arg)
	case 's':
		return resolveName(name, arg)
	case 0:
		if err := checkReserved(name, arg); err != nil {
			return "", err
		}
	}

	key := ""
	switch kind {
	case 'O', 'h':
		key = "blob:" + name + ":"
	case 'o':
		key = "seq:" + name
	case 's':
		key = name
	default:
		key = ""
	}
	if err := checkReserved(key, arg); err != nil {
		return "", err
	}
	return key, nil
}

// checkReserved 對應 ORIG 兩份重複嘅 name 檢查（'unsolved' / 'missing' / 'blobtype'）。
func checkReserved(name, arg string) error {
	switch name {
	case "unsolved", "missing":
		return nil
	case "blobtype":
		if arg == "" || arg == "unsolved" {
			return nil
		}
	}
	return errReservedName
}

// resolveBlob / resolveSequence / resolveName / errReservedName stub。
// TODO-orphan：真版 tx2/internal/store/store_impl.go — resolveName(name) (Resolved, bool)(:658)、
// resolveBlob(TypeExpr) (BlobTypeRec, bool)(:711)、resolveSequence(TypeExpr, Resolved) ([]Resolved, bool)(:725) —
// 簽名同本 draft 嘅 (name, arg)(string, error) 形唔同；errReservedName 真體未還原。合併時對齊。
func resolveBlob(name, arg string) (string, error)    { _, _ = name, arg; return "", nil }
func resolveSequence(key, arg string) (string, error) { _, _ = key, arg; return "", nil }
func resolveName(name, arg string) (string, error)    { _, _ = name, arg; return "", nil }

var errReservedName = errors.New("reserved name")
