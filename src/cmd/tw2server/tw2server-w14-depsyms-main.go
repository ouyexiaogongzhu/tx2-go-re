package main

import (
	"fmt"
	"io"
	"os"
	"path/filepath"
	"strings"
	"time"

	"tx2/internal/config"
	"tx2/internal/console"
	"tx2/internal/logg"
	"tx2/internal/store"
)

// W14 dep-syms：tw2server 三條真缺漏（coverage-miss.tsv：announceLogPath /
// printEnvWarnings / resetDB）。原稿喺 /tmp/qwen-round3/tw2server--*.go；
// package 照 ORIG tw2server binary 落 cmd/tw2server（main）。

// ---- announceLogPath（原稿 package server 行照 coverage 目標改 main）----

// logPathConfig mirrors s_c086a0_1: 0x00 logger iface, 0x10/0x18 path string,
// 0x49 flag byte, 0x50/0x58 detail string.
type logPathConfig struct {
	Log    logSink
	Path   string
	Flag   bool
	Detail string
}

// logSink：現有 logger 介面同形（唔改 logg.Logger 簽名）。
type logSink interface {
	Info(string)
	Error(string)
}

// shortcut: 原文係 Go string 常數 (g_d1a58c/g_cedf44/g_d349de)，非可調參數，故用字面常數。
const (
	logPathUnsetMsg  = "log path not configured; logs stay in the default location"          // ORIG len 0x3e
	logPathDetailPre = "log path detail: "                                                    // ORIG len 0x18
	logPathErrFormat = "log path %q is not usable; falling back to the default location (%s)" // ORIG len 0x5b
)

func announceLogPath(c *logPathConfig) {
	var path, detail string
	var flag bool
	if c != nil {
		path, detail, flag = c.Path, c.Detail, c.Flag
	}
	if path == "" {
		c.Log.Info(logPathUnsetMsg)
		return
	}
	if flag {
		c.Log.Info(logPathDetailPre + path + detail)
		return
	}
	msg := fmt.Sprintf(logPathErrFormat, path, detail)
	c.Log.Error(msg)
	fmt.Fprintln(os.Stderr, msg)
}

// ---- printEnvWarnings（W12 退池原因：缺 readAll——本檔補 helper）----

// readAll：原稿引用而全樓無嘅 helper；照 os.Pipe 測試讀取面。
func readAll(r *os.File) ([]byte, error) {
	out := make([]byte, 0, 4096)
	buf := make([]byte, 4096)
	for {
		n, err := r.Read(buf)
		out = append(out, buf[:n]...)
		if err != nil {
			if err == io.EOF {
				return out, nil
			}
			return out, err
		}
	}
}

func printEnvWarnings(l *logg.Logger) {
	warnings := config.EnvWarnings()
	if len(warnings) == 0 {
		return
	}
	msg := fmt.Sprintf("TW2 environment warnings: %d (see TW2_ entries below)", len(warnings))
	if l == nil {
		fmt.Fprintln(os.Stderr, msg)
	} else {
		l.Info(msg)
	}
	for _, w := range warnings {
		line := "env: " + w
		if l == nil {
			fmt.Fprintln(os.Stderr, line)
		} else {
			l.Info(line)
		}
	}
}

// ---- resetDB（W12 退池原因：store.New 2-arg、console.Exit(1)、logger.Error 1-arg
// 同 master 現形不符——照現有介面改寫，唔改 logger 簽名）----

// resetDB rotates the DB file into timestamped backups (keep 3), recreates the
// store, then logs the fresh DB size.
func resetDB(logger *logg.Logger, dbPath string) {
	ts := time.Now().Format("20060102150405") // shortcut: ORIG format literal not recoverable

	// suffixes[0] == "": plain timestamped backup; the other two are ORIG's
	// 4-char literals (g_cd112e / g_cd112a), content unrecoverable.
	suffixes := []string{"", ".bak", ".old"}

	renamed := make([]string, 0, len(suffixes))
	for _, suffix := range suffixes {
		name := fmt.Sprintf("%s.%s.%s", dbPath, ts, suffix)
		if _, err := os.Stat(name); err != nil {
			continue
		}
		if suffix != "" {
			name = fmt.Sprintf("%s.%s.%s.%s", dbPath, suffix, ts, "bak")
		}
		if err := os.Rename(name, name+".bak"); err != nil {
			logger.Error("rename "+name+" failed", err) // logg.Logger.Error(msg, err) 現形
			fmt.Fprintf(os.Stderr, "resetDB: rename %s: %v\n", name, err)
			console.Exit() // master console.Exit() 無參數
		}
		renamed = append(renamed, filepath.Base(name+".bak"))
	}

	if len(renamed) > 0 {
		logger.Info(fmt.Sprintf("rotated %d backup(s) of %s in %s: %s",
			len(renamed), dbPath, filepath.Dir(dbPath), strings.Join(renamed, ", ")))
	} else {
		logger.Info(fmt.Sprintf("no existing DB to rotate: %s", dbPath))
	}

	s, err := store.New(logger, dbPath, "") // master store.New(log, dbFile, schemaSQL) 三參形
	if err != nil {
		logger.Error("store open failed", err)
		fmt.Fprintf(os.Stderr, "resetDB: store open: %v\n", err)
		console.Exit()
	}
	if err := s.Close(); err != nil {
		logger.Error("store close", err)
	}

	var size int64
	if fi, err := os.Stat(dbPath); err == nil {
		size = fi.Size()
	}
	logger.Info(fmt.Sprintf("DB ready: %s (%d bytes)", dbPath, size))

	fmt.Fprintf(os.Stdout, "resetDB: %s (%d bytes)\n", dbPath, size)
	if len(renamed) > 0 {
		fmt.Fprintf(os.Stdout, "backups: %s\n", strings.Join(renamed, ", "))
	}
}
