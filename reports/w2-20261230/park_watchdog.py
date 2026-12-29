#!/usr/bin/env python3
"""T2 Step 1 — watchdog parking state machine.

Runs on 235 (where the tx2 watchdog cron lives). The watchdog restarts the
cluster with default env when its probe fails, which silently corrupts a
capture round — so a capture round must run parked, and must restore on exit
(caller installs the trap; this tool only does park/restore/check).

Usage:
  park_watchdog.py check     # single line: parked=<bool> active=N ...
  park_watchdog.py park      # comment out active watchdog crontab lines
  park_watchdog.py restore   # restore lines saved by park
"""
import json, os, re, subprocess, sys, time

STATE = os.path.expanduser("~/rea-work/tx2-go-re/run/w2-park-state.json")
WATCHDOG_RE = re.compile(r"watchdog")


def crontab_lines():
    out = subprocess.run(["crontab", "-l"], capture_output=True, text=True)
    return out.stdout.splitlines()


def active_lines(lines):
    return [(i, l) for i, l in enumerate(lines)
            if WATCHDOG_RE.search(l) and not l.lstrip().startswith("#")]


def snapshot_cluster():
    pids = []
    try:
        out = subprocess.run(["ps", "-eo", "pid,comm,lstart"], capture_output=True, text=True).stdout
        for line in out.splitlines():
            parts = line.split()
            if len(parts) > 2 and parts[1].startswith("tw2"):
                pids.append({"pid": int(parts[0]), "comm": parts[1],
                             "lstart": " ".join(parts[2:])})
    except OSError:
        pass
    return pids


def main():
    cmd = sys.argv[1] if len(sys.argv) > 1 else "check"
    if cmd == "check":
        lines = crontab_lines()
        act = active_lines(lines)
        state = json.load(open(STATE)) if os.path.exists(STATE) else None
        print("parked=%s active_watchdog=%d cluster_procs=%d park_state=%s" % (
            act == [] and "true" or "false", len(act), len(snapshot_cluster()),
            "present" if state else "none"))
        return 0
    if cmd == "park":
        lines = crontab_lines()
        act = active_lines(lines)
        if act:
            with open(STATE, "w") as f:
                json.dump({"parked_at": time.strftime("%Y-%m-%dT%H:%M:%S"),
                           "lines": [l for _, l in act]}, f, indent=1)
            new = list(lines)
            for i, _ in act:
                new[i] = "#" + new[i]
            subprocess.run(["crontab", "-"], input="\n".join(new) + "\n", text=True)
        else:
            # nothing active — still record the parking event for the round log
            with open(STATE, "w") as f:
                json.dump({"parked_at": time.strftime("%Y-%m-%dT%H:%M:%S"),
                           "lines": [], "note": "no active watchdog lines"}, f, indent=1)
        print("parked=%d" % len(act))
        return 0
    if cmd == "restore":
        if not os.path.exists(STATE):
            print("restore=noop (no park state)")
            return 0
        saved = json.load(open(STATE))
        lines = crontab_lines()
        for l in saved.get("lines", []):
            if l not in lines:
                lines.append(l)
        subprocess.run(["crontab", "-"], input="\n".join(lines) + "\n", text=True)
        os.remove(STATE)
        print("restored=%d" % len(saved.get("lines", [])))
        return 0
    sys.exit("unknown cmd %s" % cmd)


if __name__ == "__main__":
    sys.exit(main())
