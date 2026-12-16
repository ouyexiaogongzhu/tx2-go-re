//go:build windows

package svclib

import "syscall"

// pidAlive on Windows: OpenProcess + GetExitCodeProcess == STILL_ACTIVE.
// os.Process.Signal(0) is not a reliable existence check here.
func pidAlive(pid int) bool {
	const processQueryLimitedInformation = 0x1000
	h, err := syscall.OpenProcess(processQueryLimitedInformation, false, uint32(pid))
	if err != nil || h == 0 {
		return false
	}
	defer syscall.CloseHandle(h)
	var code uint32
	if err := syscall.GetExitCodeProcess(h, &code); err != nil {
		return false
	}
	return code == 259 // STILL_ACTIVE
}
