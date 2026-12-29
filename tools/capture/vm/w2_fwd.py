# -*- coding: utf-8 -*-
# w2_fwd.py — guest UDP forwarder 127.0.0.1:{32200,32201} -> 192.168.100.235.
# why: server.lst pins the client to guest loopback (untouchable per GC3);
# the forwarder makes that traffic egress via slirp so the host-side pcap
# (capture_path=host, W1 Step 6) can see it. Runtime-only file (C:\\tools).
import select, socket, sys, time

REMOTE_IP = "192.168.100.235"
PORTS = [32200, 32201]

log = open(r"C:\tools\w2\fwd.log", "a", buffering=1)
log.write("start %s\n" % time.strftime("%Y-%m-%dT%H:%M:%S"))


def bind(port):
    s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
    s.bind(("127.0.0.1", port))
    return s


listens = {p: bind(p) for p in PORTS}
uplinks = {}      # uplink sock -> (port, client_addr)
rev = {}          # (port, client_addr) -> uplink sock

try:
    while True:
        rl, _, _ = select.select(list(listens) + list(uplinks), [], [], 5.0)
        for s in rl:
            if s in listens:
                port = s.getsockname()[1]
                data, addr = s.recvfrom(65535)
                key = (port, addr)
                up = rev.get(key)
                if up is None:
                    up = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
                    rev[key] = up
                    uplinks[up] = key
                try:
                    up.sendto(data, (REMOTE_IP, port))
                except OSError as e:
                    log.write("uplink err %s\n" % e)
            else:
                port, client = uplinks[s]
                data, _ = s.recvfrom(65535)
                listens[port].sendto(data, client)
except KeyboardInterrupt:
    pass
finally:
    log.write("stop\n")
