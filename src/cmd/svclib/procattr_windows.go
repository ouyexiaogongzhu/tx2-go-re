//go:build windows

package svclib

import "syscall"

func spawnProcAttr() *syscall.SysProcAttr { return &syscall.SysProcAttr{} }
