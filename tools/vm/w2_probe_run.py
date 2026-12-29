# -*- coding: utf-8 -*-
# w2_probe_run.py — frida driver for rolelist_inject.js (read-only capture).
# Writes one jsonl row per datagram: {ts, t_ms, ev, dir, rport, len, hex}.
# Stops on STOP file (graceful detach) or --dur seconds.
import argparse, io, json, os, sys, time

sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8", errors="replace")

ap = argparse.ArgumentParser()
ap.add_argument("--run", required=True)
ap.add_argument("--dur", type=int, default=0)
ap.add_argument("--target", default="tw2.exe")
a = ap.parse_args()

OUT_DIR = r"C:\tools\w2"
STOP = os.path.join(OUT_DIR, "STOP")
frames_path = os.path.join(OUT_DIR, "frames_run%s.jsonl" % a.run)
if os.path.exists(frames_path):
    os.remove(frames_path)
for f in (STOP,):
    if os.path.exists(f):
        os.remove(f)

import frida

session = frida.attach(a.target)
js = open(r"C:\tools\w2\rolelist_inject.js", "r", encoding="utf-8").read()
script = session.create_script(js)

count = [0, 0]  # tx, rx
t0 = time.time()
fh = open(frames_path, "a", buffering=1)


def on_message(msg, data):
    if msg.get("type") != "send":
        return
    p = msg.get("payload", {})
    t_ms = int((time.time() - t0) * 1000)
    row = {"ts": time.strftime("%Y-%m-%dT%H:%M:%S", time.localtime()) + ".%03d" % (t_ms % 1000),
           "t_ms": t_ms}
    row.update(p)
    fh.write(json.dumps(row) + "\n")
    if p.get("dir") == "c2s":
        count[0] += 1
    else:
        count[1] += 1


script.on_message = on_message
script.load()
print("ATTACHED pid=%s" % session._pid, flush=True)

try:
    while True:
        time.sleep(1.0)
        if os.path.exists(STOP):
            print("STOP-FILE", flush=True)
            break
        if a.dur and (time.time() - t0) > a.dur:
            print("DUR-EXPIRED", flush=True)
            break
finally:
    fh.flush()
    fh.close()
    session.detach()
    print("tx=%d rx=%d" % (count[0], count[1]), flush=True)
