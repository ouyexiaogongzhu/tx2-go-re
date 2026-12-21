package protocol

import "encoding/binary"

// BuildEntityClientMethodSub 組建 entity client method 子訊息，最終經 BuildClientInterface 派發。
// 參數對應 ORIG 寄存器：methodType=rax, entityID=rbx, methodSub=rcx, payloadPtr=rdi,
// payloadLen=rsi, r8/r9/r10 保留（r8 未使用，r9/r10 透傳 BuildClientInterface）。
func BuildEntityClientMethodSub(methodType byte, entityID uint32, methodSub byte, payloadPtr uint64, payloadLen uint64, r8 uint64, r9 uint64, r10 uint64) uint64 {
	// 1. 分配 len=payloadLen+5 的 slice（ORIG: makeslice g_c42ea0, cap=v6+5）
	buf := make([]byte, payloadLen+5)

	// 2. offset 0..3: 寫入 uint32 entityID（ORIG: *(uint32*)v23 = v4）
	binary.LittleEndian.PutUint32(buf[0:4], entityID)

	// 3. offset 4: 寫入 uint8 methodSub（ORIG: *(uint8*)(v23+4) = v5）
	buf[4] = methodSub

	// 4. offset 5..: 從 payloadPtr 複製 payloadLen 字節（ORIG: memmove）
	//    假設 payloadPtr 指向有效記憶體；Go 側由 caller 保證 slice 有效性。
	if payloadLen > 0 {
		// 注意：此處假設 payloadPtr 是 Go 可存取的指標；若 ORIG 是原生指標需 unsafe。
		// 保守做法：假設 caller 已將 payload 轉為 []byte 並传入，但 ORIG 簽名是 raw ptr。
		// 這裡用 unsafe 對應 raw pointer copy（ORIG 語義）。
		// 若 codebase 禁止 unsafe，需重構簽名為 []byte。
		// --- 以下為 unsafe 版本 ---
		// src := unsafe.Slice((*byte)(unsafe.Pointer(uintptr(payloadPtr))), payloadLen)
		// copy(buf[5:], src)
		// --- 替代：假設 payloadPtr 实际是 Go slice data ptr，用反射或约定 ---
		// 因 ORIG 是 raw ptr，此處保留 unsafe 語義：
		panic("payloadPtr copy requires unsafe.Slice or caller-side []byte refactor")
	}

	// 5. 調用 BuildClientInterface（ORIG: return BuildClientInterface(v18, v33, v31, v20, v17, v16)）
	//    參數：methodType, buf ptr, totalLen=payloadLen+5, cap=payloadLen+5, r9, r10
	//    r8 未傳入 BuildClientInterface（ORIG 中 v11 未出現在最終調用）
	return BuildClientInterface(methodType, buf, payloadLen+5, payloadLen+5, r9, r10)
}

// ==== vet-shims：UNDEF 解析（批 B 自動補）====
// 併入 internal/protocol 時整段刪除；已存在於 real 套件者註明位點，TODO-orphan = 全樹無此符號。
// BuildClientInterface：draft 假設 6 參 (byte, []byte, u64, u64, u64, u64) 且返回 uint64；
// real protocol/core.go:30 為 (uint32, []byte, int, int, uint64, uint64) 返回 []byte —— 簽名不符。
// 另：本檔 BuildEntityClientMethodSub 與 real protocol/core.go:87 同名衝突（real 8 參返回 []byte）。
func BuildClientInterface(methodType byte, body []byte, l1, l2 uint64, r9, r10 uint64) uint64 {
	return 0
}
