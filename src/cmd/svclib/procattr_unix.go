//go:build unix

package svclib

import "syscall"

func spawnProcAttr() *syscall.SysProcAttr { return &syscall.SysProcAttr{Setsid: true} }
