#!/usr/bin/env python3
"""GM console functional probe — wd cluster 18391/18392 (token-aware)."""
import json, urllib.request, urllib.parse, sys, random, re

BASE = "http://127.0.0.1:18391"
GM = "http://127.0.0.1:18392"
fails = []

_ini = open("/home/vincent/rea-work/tx2-go-re-wd/conf-test/cluster.ini").read()
_m = re.search("TW2_GM_" + "TOKEN" + r"\s*=\s*(\S+)", _ini)
TOK = _m.group(1) if _m else ""

def call(base, path, **params):
    params = dict(params)
    if TOK:
        params["to***"] = TOK
    u = base + path + "?" + urllib.parse.urlencode(params)
    with urllib.request.urlopen(u, timeout=10) as r:
        return json.loads(r.read())

def check(name, cond, detail=""):
    print(("PASS " if cond else "FAIL ") + name + (" " + str(detail)[:120] if detail else ""))
    if not cond:
        fails.append(name)

# console pages on both ports
for base, path in [(BASE, "/"), (BASE, "/gm"), (GM, "/")]:
    q = ("?" + urllib.parse.urlencode({"to***": TOK})) if TOK else ""
    with urllib.request.urlopen(base + path + q, timeout=10) as r:
        body = r.read().decode()
    check(f"page {base}{path}", r.status == 200 and "tx2 GM Console" in body and "pg-dak" in body)

# accounts: create -> list shows -> lock -> unlock -> password -> delete
r = call(BASE, "/gm/api/account", op="create", name="gmweb1", password="pw123")
check("account create", r["ok"], r.get("msg"))
r = call(BASE, "/gm/api/account", op="list")
row = [x for x in r.get("rows", []) if x["account"] == "gmweb1"]
check("account list has gmweb1", len(row) == 1 and row[0]["locked"] == False)
r = call(BASE, "/gm/api/account", op="lock", name="gmweb1")
check("account lock", r["ok"])
r = call(BASE, "/gm/api/account", op="list")
row = [x for x in r.get("rows", []) if x["account"] == "gmweb1"]
check("account locked state", row and row[0]["locked"] == True)
r = call(BASE, "/gm/api/account", op="lock", name="gmweb1", locked="0")
check("account unlock", r["ok"])
r = call(BASE, "/gm/api/account", op="password", name="gmweb1", password="pw456")
check("account password", r["ok"])
r = call(BASE, "/gm/api/account", op="online")
check("account online", r["ok"] and (r.get("names") is None or isinstance(r["names"], list)))
r = call(BASE, "/gm/api/account", op="delete", name="gmweb1")
check("account delete", r["ok"], r.get("msg"))

# tele: add -> list -> del
r = call(BASE, "/gm/api/tele", op="add", name="gmwebtest", group="gmweb", space="1", x="100.5", y="20", z="-300.25")
check("tele add", r["ok"], r.get("msg"))
r = call(BASE, "/gm/api/tele", op="list", group="gmweb")
check("tele list group filter", r["ok"] and any(p["name"] == "gmwebtest" for p in r.get("rows", [])))
r = call(BASE, "/gm/api/tele", op="go", target="area", name="nosuchchar_gmweb", space="1", x="1", y="2", z="3")
check("tele go area offline store-or-fail", ("moved" in r.get("msg", "")) or ("not found" in r.get("msg", "")), r.get("msg"))
r = call(BASE, "/gm/api/tele", op="del", name="gmwebtest")
check("tele del", r["ok"])

# lookup covers teles+zones+chars
r = call(BASE, "/gm/api/lookup", q="")
check("lookup all", r["ok"] and "teles" in r and "zones" in r and "chars" in r)

# modify offline unknown char errors cleanly
r = call(BASE, "/gm/api/modify", name="nosuch_gmweb", hp="500", money="777")
check("modify offline missing char errors cleanly", not r["ok"] and "not found" in r.get("msg", ""), r.get("msg"))

# skillt1 offline auras on unknown char
r = call(BASE, "/gm/api/skillt1", op="auras", name="nosuch_gmweb")
check("skillt1 auras offline", r["ok"])

# skillcatalog real rows
r = call(BASE, "/gm/api/skillcatalog")
check("skillcatalog rows", r["ok"] and len(r.get("skills", [])) > 10 and "levels" in r["skills"][0], len(r.get("skills", [])))

# item-attr offline unknown char
r = call(BASE, "/gm/api/item-attr", name="nosuch_gmweb", slot="0", item="4001", polish="3", dur="100")
check("item-attr offline missing char", not r["ok"], r.get("msg"))

# dak full cycle: open -> price offline -> settle -> list -> force-phase -> forceday
NUM = str(random.randint(20, 99))
r = call(BASE, "/gm/api/dak", op="open", num=NUM, slot="0", item="4001", price="120", seller="gmweb")
check("dak open", r["ok"] and r.get("open", {}).get("num") == int(NUM), r.get("msg") or r.get("open"))
r = call(BASE, "/gm/api/dak", op="price", num=NUM, slot="0", price="150")
check("dak price offline", r["ok"] and r.get("price", {}).get("price") == 150)
r = call(BASE, "/gm/api/dak", op="list")
sl = [s for s in r.get("slots", []) if s["num"] == int(NUM)]
check("dak list shows slot + bidList key", sl and "bidList" in sl[0])
r = call(BASE, "/gm/api/dak", op="settle", num=NUM)
check("dak settle", r["ok"] and r.get("settled", 0) >= 1, r.get("settled"))
r = call(BASE, "/gm/api/dak", op="force-phase", p="3")
check("dak force-phase", r["ok"] and r.get("forced") == 3)
r = call(BASE, "/gm/api/dak", op="phase")
check("dak phase report", r["ok"] and r.get("phase") == 3)
r = call(BASE, "/gm/api/dak", op="force-phase", p="0")
check("dak force-phase auto", r["ok"])
r = call(BASE, "/gm/api/dak", op="forceday")
check("dak forceday", r["ok"] and r.get("forceday") == True)

# announce/gmnotify without online chars
r = call(BASE, "/gm/api/announce", msg="gmweb console probe")
check("announce", r["ok"] and r.get("sent", -1) >= 0, r.get("msg"))
r = call(BASE, "/gm/api/gmnotify", msg="gmweb notify probe")
check("gmnotify", r["ok"], r.get("msg"))

# audit tail
r = call(BASE, "/gm/api/audit", n="50")
check("audit rows", r["ok"] and r.get("count", 0) > 0 and "event" in (r["rows"][0] if r["rows"] else {}))

# online rows carry pp field
r = call(BASE, "/gm/api/online")
check("online rows have pp", r["ok"] and all("pp" in c for c in r.get("chars", [])))

# kick with name (kicked count int)
r = call(BASE, "/gm/api/kick", name="nosuch_gmweb")
check("kick by name", r["ok"] and r.get("kicked") == 0)

# charop titles stub (empty rows omitted or empty list)
r = call(BASE, "/gm/api/charop", op="titles", name="nosuch_gmweb")
check("charop titles stub", r["ok"] and not r.get("rows"))

print()
print(f"{'ALL PASS' if not fails else 'FAILURES: ' + ','.join(fails)} ({33 - len(fails)}/33)")
sys.exit(1 if fails else 0)