#!/usr/bin/env python3
import sys, json, os
sys.path.insert(0, '/home/vincent/rea-work/tx2-go-re-c6/tools')
from c6_audit_engine import cstr
pairs = [
    (0xcff7db, 0x23, "countact-prefix"),
    (0xce7c8e, 0x15, "countact-suffix"),
    (0xcd072b, 1, "countact-mapkey"),
    (0xd24027, 0x4a, "findname-SQL"),
    (0xd5584c, 0xa4, "consign-SQL"),
    (0xd02152, 0x25, "delconsign-SQL"),
]
for va, ln, tag in pairs:
    s = cstr(va)
    print(tag, repr(s[:ln] if s else None))
