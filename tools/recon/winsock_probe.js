// winsock_probe.js — T1 Step 3 smoke probe (read-only tap on ws2_32.send).
// status: NOT_RUN in T1. why: the 60s attach smoke needs the parking +
// world-scene channel built in T2 Steps 1-3; attaching outside that channel
// risks the excluded login-period stall path (GC1 iron rule). T2 decides
// whether to run this probe or keep the framelog capture path.
'use strict';

// why: tx2 client frames carry a 1-byte (or 2-byte) length prefix; the smoke
// only READS the first bytes of each outgoing buffer — it never modifies
// traffic (Global Constraint 1: observation only).
var MAX_DUMP = 16;

Interceptor.attach(Module.getExportByName('ws2_32.dll', 'send'), {
  onEnter: function (args) {
    var buf = args[1];
    var len = args[2].toInt32();
    if (len < 1) return;
    var head = [];
    for (var i = 0; i < Math.min(len, MAX_DUMP); i++) {
      var b = Memory.readU8(buf.add(i));
      head.push(('0' + b.toString(16)).slice(-2));
    }
    // why: send() may be called from any socket; the framelog path already
    // owns session semantics — this probe only reports wire bytes + size.
    send({ ev: 'ws2_32.send', len: len, head: head.join('') });
  }
});
