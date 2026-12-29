// rolelist_inject.js — T2 Step 2 world-scene capture probe (read-only).
// why: attach happens at the charlist (verified safe point — login-period
// attach is the excluded stall path, GC1). The probe only READS winsock
// buffers and reports datagrams with a probe_ channel tag; it never writes
// traffic. UDP path needs the *To/*From variants — plain send/recv is TCP.
'use strict';

var MAX_DUMP = 16384; // why: world/AOI datagrams reach several KB; cap dump size
var sockets = {};     // SOCKET handle -> last seen remote port (recv has no addr arg)

function sockaddrPort(p) {
  if (p.isNull()) return 0;
  try { return (p.add(2).readU8() << 8) | p.add(3).readU8(); } // sin_port BE, AF_INET only
  catch (e) { return 0; }
}

function dump(buf, len) {
  var n = Math.min(len, MAX_DUMP);
  var bytes = [];
  for (var i = 0; i < n; i++) bytes.push(('0' + Memory.readU8(buf.add(i)).toString(16)).slice(-2));
  return bytes.join('');
}

function tx(ev, buf, len, rport) {
  if (len < 1) return;
  send({ ev: ev, dir: 'c2s', len: len, rport: rport, hex: dump(buf, len) });
}

var ws2 = 'ws2_32.dll';

// TCP (present for completeness; tw2 gate traffic is UDP)
Interceptor.attach(Module.getExportByName(ws2, 'send'), {
  onEnter: function (a) { tx('probe_tx', a[1], a[2].toInt32(), sockets[a[0]] || 0); }
});
Interceptor.attach(Module.getExportByName(ws2, 'recv'), {
  onEnter: function (a) { this.buf = a[1]; this.cap = a[2].toInt32(); },
  onLeave: function (r) {
    var n = r.toInt32();
    if (n > 0) send({ ev: 'probe_rx', dir: 's2c', len: n, rport: sockets[this.buf] || 0, hex: dump(this.buf, n) });
  }
});

// UDP send: sendto(s, buf, len, flags, to, tolen)
Interceptor.attach(Module.getExportByName(ws2, 'sendto'), {
  onEnter: function (a) {
    var port = sockaddrPort(a[4]);
    sockets[a[0]] = port;
    tx('probe_tx', a[1], a[2].toInt32(), port);
  }
});
Interceptor.attach(Module.getExportByName(ws2, 'WSASendTo'), {
  onEnter: function (a) {
    var port = sockaddrPort(a[4]);
    sockets[a[0]] = port;
    // LPWSABUF: {u32 len; char FAR* buf;}
    var n = a[3].toInt32();
    for (var i = 0; i < n; i++) {
      var wb = a[1].add(i * 8);
      var len = wb.readU32();
      tx('probe_tx', wb.add(4).readPointer(), len, port);
    }
  }
});

// UDP recv: recvfrom(s, buf, len, flags, from, fromlen) — from filled on return
Interceptor.attach(Module.getExportByName(ws2, 'recvfrom'), {
  onEnter: function (a) { this.buf = a[1]; this.from = a[4]; },
  onLeave: function (r) {
    var n = r.toInt32();
    if (n > 0) {
      var port = sockaddrPort(this.from);
      sockets[this.buf] = port;
      send({ ev: 'probe_rx', dir: 's2c', len: n, rport: port, hex: dump(this.buf, n) });
    }
  }
});
// WSARecvFrom(SOCKET, LPWSABUF, cnt, lpBytesRecvd, lpFlags, from, fromlen, ...)
Interceptor.attach(Module.getExportByName(ws2, 'WSARecvFrom'), {
  onEnter: function (a) {
    this.wsa = a[1]; this.cnt = a[2].toInt32();
    this.nread = a[3]; this.from = a[5];
  },
  onLeave: function (r) {
    if (r.toInt32() !== 0) return; // pending overlapped — bytes not valid yet
    var n = this.nread.isNull() ? 0 : this.nread.readU32();
    if (n < 1) return;
    var port = sockaddrPort(this.from);
    for (var i = 0; i < this.cnt; i++) {
      var wb = this.wsa.add(i * 8);
      var len = wb.readU32();
      if (len > n) len = n;
      send({ ev: 'probe_rx', dir: 's2c', len: len, rport: port, hex: dump(wb.add(4).readPointer(), len) });
      n -= len;
      if (n <= 0) break;
    }
  }
});
// WSARecv (no addr arg; port remembered from the same socket's earlier traffic)
Interceptor.attach(Module.getExportByName(ws2, 'WSARecv'), {
  onEnter: function (a) { this.wsa = a[1]; this.cnt = a[2].toInt32(); this.nread = a[3]; this.sock = a[0]; },
  onLeave: function (r) {
    if (r.toInt32() !== 0) return;
    var n = this.nread.isNull() ? 0 : this.nread.readU32();
    if (n < 1) return;
    var port = sockets[this.wsa.readPointer()] || 0;
    for (var i = 0; i < this.cnt; i++) {
      var wb = this.wsa.add(i * 8);
      var len = wb.readU32();
      if (len > n) len = n;
      send({ ev: 'probe_rx', dir: 's2c', len: len, rport: port, hex: dump(wb.add(4).readPointer(), len) });
      n -= len;
      if (n <= 0) break;
    }
  }
});
// WSASend (no addr; port remembered)
Interceptor.attach(Module.getExportByName(ws2, 'WSASend'), {
  onEnter: function (a) {
    var port = sockets[a[0]] || 0;
    var n = a[2].toInt32();
    for (var i = 0; i < n; i++) {
      var wb = a[1].add(i * 8);
      tx('probe_tx', wb.add(4).readPointer(), wb.readU32(), port);
    }
  }
});
