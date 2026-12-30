package server

// GM web console — single-page embedded app covering the full GM HTTP
// surface (Task: GM Web Console, 2026-12-17). Served by:
//   - in-process startGM (TW2_GM_ADDR, wd 18392) at /
//   - in-process gmMux  (TW2_HTTP_ADDR, wd 18391) at /gm and /gm/
//   - tw2gm standalone (TW2_GM_WEB_ADDR) at /
// All data calls hit the same-origin /gm/api/* endpoints; no new wire
// protocol. Auth: optional TW2_GM_TOKEN — when set, every request must
// carry ?token=*** or Authorization: Bearer *** (the page keeps the
// token in localStorage and re-appends it to API calls).

// GMConsoleHTML returns the console page. The token placeholder %s is
// filled by the caller with the current server token so a page loaded
// with ?token=*** keeps working after reloads.
func GMConsoleHTML() string {
	return consoleHTML
}

const consoleHTML = `<!doctype html>
<html lang="zh-Hant"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>tx2 GM Console</title>
<style>
:root{--bg:#14161a;--panel:#1e2128;--panel2:#262a33;--fg:#d7dbe0;--dim:#8a919c;--acc:#4da3ff;--ok:#3fb969;--err:#e5534b;--warn:#d29922;--line:#31363f}
*{box-sizing:border-box}
body{margin:0;background:var(--bg);color:var(--fg);font:13px/1.45 "Segoe UI",system-ui,sans-serif}
header{display:flex;align-items:center;gap:12px;padding:8px 14px;background:var(--panel);border-bottom:1px solid var(--line);position:sticky;top:0;z-index:5}
header h1{font-size:15px;margin:0;color:var(--acc)}
header .sp{flex:1}
nav{display:flex;flex-wrap:wrap;gap:4px;padding:6px 14px;background:var(--panel);border-bottom:1px solid var(--line);position:sticky;top:37px;z-index:4}
nav button{background:var(--panel2);color:var(--fg);border:1px solid var(--line);border-radius:4px;padding:5px 10px;cursor:pointer;font-size:12px}
nav button.on{background:var(--acc);color:#0b0d10;border-color:var(--acc);font-weight:600}
main{padding:12px 14px;max-width:1280px;margin:0 auto}
section{display:none}section.on{display:block}
h2{font-size:14px;margin:4px 0 8px;color:var(--acc)}
h3{font-size:13px;margin:12px 0 6px}
.card{background:var(--panel);border:1px solid var(--line);border-radius:6px;padding:10px;margin-bottom:10px}
table{border-collapse:collapse;width:100%;font-size:12px}
th,td{border:1px solid var(--line);padding:3px 7px;text-align:left;vertical-align:top}
th{background:var(--panel2);color:var(--dim);font-weight:600;white-space:nowrap}
tr.click{cursor:pointer}tr.click:hover td{background:#2a3140}
tr.sel td{background:#31405a}
input,select,textarea{background:#12141a;color:var(--fg);border:1px solid var(--line);border-radius:4px;padding:4px 6px;font-size:12px}
input:focus,select:focus{outline:1px solid var(--acc)}
button.b{background:var(--panel2);color:var(--fg);border:1px solid var(--line);border-radius:4px;padding:4px 10px;cursor:pointer;font-size:12px}
button.b:hover{border-color:var(--acc)}
button.p{background:#1d4f80;border-color:#2a6db0}
button.d{background:#5a2320;border-color:#7a3a35}
form.inline{display:flex;flex-wrap:wrap;gap:6px;align-items:center;margin-bottom:8px}
label.f{color:var(--dim);font-size:11px}
.row{display:flex;gap:10px;flex-wrap:wrap}
.row>.card{flex:1;min-width:320px}
#msg{position:fixed;right:14px;bottom:14px;max-width:520px;padding:8px 12px;border-radius:6px;font-size:12px;display:none;z-index:9;white-space:pre-wrap}
#msg.ok{display:block;background:#12351f;border:1px solid var(--ok);color:#bfe8cd}
#msg.err{display:block;background:#3a1512;border:1px solid var(--err);color:#f0c3bf}
.badge{display:inline-block;padding:0 6px;border-radius:8px;font-size:11px;border:1px solid var(--line)}
.badge.ok{color:var(--ok);border-color:var(--ok)}
.badge.err{color:var(--err);border-color:var(--err)}
.badge.warn{color:var(--warn);border-color:var(--warn)}
.dim{color:var(--dim)}
.small{font-size:11px}
pre.json{background:#12141a;border:1px solid var(--line);border-radius:4px;padding:8px;overflow:auto;max-height:340px;font-size:11px}
.timeline{display:flex;gap:2px;margin:6px 0}
.timeline .ph{flex:1;text-align:center;padding:6px 2px;background:var(--panel2);border:1px solid var(--line);border-radius:4px;font-size:11px;color:var(--dim)}
.timeline .ph.cur{background:#1d4f80;color:#fff;border-color:var(--acc);font-weight:600}
.attrgrid{display:grid;grid-template-columns:repeat(6,1fr);gap:6px;margin:6px 0}
.attr{background:var(--panel2);border:1px solid var(--line);border-radius:4px;padding:6px;text-align:center}
.attr .n{color:var(--dim);font-size:11px}
.attr .v{font-size:15px;font-weight:600}
.attr .d{font-size:11px;color:var(--ok)}
</style></head><body>
<header>
<h1>tx2 GM Console</h1>
<span class="dim small" id="srvinfo"></span>
<span class="sp"></span>
<label class="f">token <input id="tok" type="password" placeholder="TW2_GM_TOKEN" style="width:130px"></label>
<button class="b" onclick="saveTok()">套用</button>
<span class="dim small" id="authstate"></span>
</header>
<nav id="nav"></nav>
<main>

<section id="pg-online">
<h2>線上玩家 Online</h2>
<div class="card">
<form class="inline" onsubmit="loadOnline();return false">
<button class="b p" type="submit">重新整理</button>
<span class="dim small">点一名玩家看詳情／踢線／傳送／改屬</span>
</form>
<table id="online-t"><thead><tr><th>名稱</th><th>Lv</th><th>門派</th><th>HP</th><th>SP</th><th>PP</th><th>Cash</th><th>Space</th><th>坐标 x,y,z</th><th> atrib</th></tr></thead><tbody></tbody></table>
</div>
<div class="card" id="online-detail" style="display:none">
<h3 id="od-name"></h3>
<div class="row">
<div class="card"><h3>詳細</h3><div id="od-fields"></div></div>
<div class="card"><h3>動作</h3>
<form class="inline" onsubmit="odKick();return false">角色 <input id="od-kickname" style="width:110px"><button class="b d" type="submit">Kick</button></form>
<form class="inline" onsubmit="odBan();return false">Ban 分鐘 <input id="od-banmin" type="number" style="width:70px" value="60" min="1"> <button class="b d" type="submit">Ban</button> <button class="b d" type="button" onclick="odBanPerm()">Ban 永久</button><span class="dim small">寫 data/gm_bans.json＋踢線＋登入拒（ch16 ban 同一 store）</span></form>
<form class="inline" onsubmit="odTeleGo();return false">
傳送到 area: space <input name="sp" type="number" style="width:70px" value="1">
x <input name="x" type="number" step="0.1" style="width:80px"> y <input name="y" type="number" step="0.1" style="width:80px"> z <input name="z" type="number" step="0.1" style="width:80px">
<button class="b" type="submit">go</button></form>
<form class="inline" onsubmit="odShowarea();return false"><button class="b" type="submit">Showarea（全圖）</button></form>
<form class="inline" onsubmit="gotoModify();return false"><button class="b" type="submit">到 Modify 頁改屬 →</button></form>
</div>
</div>
</div>
</section>

<section id="pg-accounts">
<h2>帳號 Accounts</h2>
<div class="card">
<form class="inline" onsubmit="loadAccounts();return false">
<button class="b p" type="submit">list</button>
<button class="b" type="button" onclick="accOnline()">online</button>
<span class="dim small">lock gate：locked 的帳號登會被拒（data/gm_locks.json）</span>
</form>
<table id="acc-t"><thead><tr><th>帳號</th><th>createdAt</th><th>locked</th><th>動作</th></tr></thead><tbody></tbody></table>
</div>
<div class="row">
<div class="card"><h3>建立帳號</h3>
<form class="inline" onsubmit="accCreate();return false">
name <input name="name" style="width:120px"> password <input name="password" style="width:120px">
<button class="b p" type="submit">create</button></form>
<h3>改密碼</h3>
<form class="inline" onsubmit="accPwd();return false">
name <input name="name" style="width:120px"> password <input name="password" style="width:120px">
<button class="b" type="submit">set password</button></form>
<h3>刪帳號（含角色，線上會踢）</h3>
<form class="inline" onsubmit="accDelete();return false">
name <input name="name" style="width:120px"><button class="b d" type="submit">delete</button></form>
</div>
<div class="card"><h3>線上帳號</h3><div id="acc-online" class="dim">按 online</div></div>
</div>
</section>

<section id="pg-chars">
<h2>角色 Characters</h2>
<div class="card">
<form class="inline" onsubmit="charBag();return false">
角色名 <input id="ch-name" style="width:130px" placeholder="角色名">
<button class="b p" type="submit">bag</button>
<button class="b" type="button" onclick="charTitles()">titles</button>
<button class="b" type="button" onclick="charRep()">reputation</button>
</form>
<h3>背包 Bag</h3>
<table id="ch-bag"><thead><tr><th>page</th><th>pos</th><th>item id</th><th>count</th><th>star</th><th>dur</th></tr></thead><tbody></tbody></table>
<div id="ch-bagmsg" class="dim small"></div>
</div>
<div class="row">
<div class="card"><h3>改名 rename</h3>
<form class="inline" onsubmit="charRename();return false">
旧名 <input name="name" style="width:110px"> 新名 <input name="new" style="width:110px"><button class="b" type="submit">rename</button></form>
<h3>轉帳 changeaccount</h3>
<form class="inline" onsubmit="charAcct();return false">
角色 <input name="name" style="width:110px"> 到新帳號 <input name="account" style="width:110px"><button class="b" type="submit">move</button></form>
</div>
<div class="card"><h3>砍角 erase</h3>
<form class="inline" onsubmit="charErase();return false">
角色 <input name="name" style="width:110px"><button class="b d" type="submit">erase（線上會踢）</button></form>
<div class="dim small">titles/reputation：recover 嘅 schema 無呢兩張表，回傳空係正常（TrinityCore parity stub）。</div>
</div>
</div>
</section>

<section id="pg-tele">
<h2>傳送 Teleport</h2>
<div class="card">
<h3>命名傳送點（data/gm_teleports.json）</h3>
<form class="inline" onsubmit="loadTele();return false">
<button class="b p" type="submit">list</button>
group filter <input id="tl-group" style="width:100px" placeholder="(all)">
</form>
<table id="tl-t"><thead><tr><th>name</th><th>group</th><th>space</th><th>x,y,z</th><th></th></tr></thead><tbody></tbody></table>
<h3>新增 / 編輯</h3>
<form class="inline" onsubmit="teleAdd();return false">
name <input name="name" style="width:110px"> group <input name="group" style="width:90px">
space <input name="space" type="number" style="width:60px" value="1">
x <input name="x" type="number" step="0.1" style="width:80px"> y <input name="y" type="number" step="0.1" style="width:80px"> z <input name="z" type="number" step="0.1" style="width:80px">
<button class="b p" type="submit">add</button></form>
</div>
<div class="row">
<div class="card"><h3>傳角色去命名點</h3>
<form class="inline" onsubmit="teleByName();return false">
角色 <input name="name" style="width:110px"> 點 <input name="to" style="width:110px" list="tl-names" placeholder="point name"><button class="b" type="submit">go name</button></form>
<datalist id="tl-names"></datalist>
<h3>homebind</h3>
<form class="inline" onsubmit="teleHome();return false">
角色 <input name="name" style="width:110px"> 離線點(可空) <input name="to" style="width:110px"><button class="b" type="submit">home</button></form>
<h3>appear（物體化喺座標，離線都得）</h3>
<form class="inline" onsubmit="teleAppear();return false">
角色 <input name="name" style="width:100px"> space <input name="space" type="number" style="width:55px" value="1">
x <input name="x" type="number" step="0.1" style="width:70px"> y <input name="y" type="number" step="0.1" style="width:70px"> z <input name="z" type="number" step="0.1" style="width:70px">
<button class="b" type="submit">appear</button></form>
</div>
<div class="card"><h3>go creature</h3>
<form class="inline" onsubmit="teleGoCreature();return false">
角色 <input name="name" style="width:100px">
guid <input name="guid" type="number" style="width:70px" placeholder="eid">
name <input name="creature" style="width:90px">
entry <input name="entry" type="number" style="width:70px" placeholder="no">
<button class="b" type="submit">go</button></form>
<h3>summon（拉埋上線中嘅 GM／指定錨點）</h3>
<form class="inline" onsubmit="teleSummon();return false">
角色 <input name="name" style="width:110px"> GM锚點(可空) <input name="gm" style="width:110px"><button class="b" type="submit">summon</button></form>
<h3>go area</h3>
<form class="inline" onsubmit="teleGoArea();return false">
角色 <input name="name" style="width:100px"> space <input name="space" type="number" style="width:55px" value="1">
x <input name="x" type="number" step="0.1" style="width:70px"> y <input name="y" type="number" step="0.1" style="width:70px"> z <input name="z" type="number" step="0.1" style="width:70px">
<button class="b" type="submit">go</button></form>
</div>
</div>
</section>

<section id="pg-modify">
<h2>改屬 Modify</h2>
<div class="card">
<form class="inline" onsubmit="modApply();return false">
角色 <input id="md-name" style="width:130px" oninput="modPreview()">
<span class="dim small">離線角色得 store 欄位；run/swim 0.1–50x；faction=school</span>
</form>
<div class="row">
<div class="card"><h3>數值</h3>
<form id="md-form" class="inline" onsubmit="modApply();return false">
<label class="f">hp <input name="hp" type="number" style="width:80px" oninput="modPreview()"></label>
<label class="f">sp <input name="sp" type="number" style="width:80px" oninput="modPreview()"></label>
<label class="f">pp <input name="pp" type="number" style="width:80px" oninput="modPreview()"></label>
<label class="f">money <input name="money" type="number" style="width:90px" oninput="modPreview()"></label>
<label class="f">run x <input name="run" type="number" step="0.1" style="width:70px"></label>
<label class="f">swim x <input name="swim" type="number" step="0.1" style="width:70px"></label>
<label class="f">faction <input name="faction" type="number" style="width:60px"></label>
</form>
<form id="md-attr" class="inline" onsubmit="modApply();return false">
<label class="f">str <input name="str" type="number" style="width:60px" oninput="modPreview()"></label>
<label class="f">con <input name="con" type="number" style="width:60px" oninput="modPreview()"></label>
<label class="f">dex <input name="dex" type="number" style="width:60px" oninput="modPreview()"></label>
<label class="f">iq <input name="iq" type="number" style="width:60px" oninput="modPreview()"></label>
<label class="f">vit <input name="vit" type="number" style="width:60px" oninput="modPreview()"></label>
<label class="f">pow <input name="pow" type="number" style="width:60px" oninput="modPreview()"></label>
<label class="f">level(for preview) <input id="md-lv" type="number" style="width:60px" value="1" oninput="modPreview()"></label>
</form>
<button class="b p" onclick="modApply()">Apply modify</button>
</div>
<div class="card"><h3>預覽 AttrBaseFinal + grow（str con dex iq vit pow）</h3>
<div class="attrgrid" id="md-preview"></div>
<div class="dim small">base=BaseAttributeBuf(lv)，grow=2.0/1.6/1.2/1.4/1.0/1.0，final=round(base+add+grow×lv)（config.AttrBaseFinal）。HP/SP/PP/Money 直接寫。</div>
<h3>結果</h3><div id="md-result" class="dim">未送出</div>
</div>
</div>
</div>
</section>

<section id="pg-skills">
<h2>技能 Skills</h2>
<div class="row">
<div class="card"><h3>技能目錄 skillcatalog</h3>
<form class="inline" onsubmit="loadSkillCat();return false"><button class="b p" type="submit">load</button><input id="sk-filter" placeholder="filter id/name" oninput="renderSkillCat()" style="width:140px"></form>
<table id="sk-cat"><thead><tr><th>id</th><th>name</th><th>school</th><th>diff</th><th>row</th><th>levels</th></tr></thead><tbody></tbody></table>
</div>
<div class="card"><h3>角色技能操作</h3>
<form class="inline">角色 <input id="sk-name" style="width:130px"></form>
<form class="inline" onsubmit="skSet();return false">
setskill: id <input name="id" type="number" style="width:80px"> level <input name="level" style="width:60px" placeholder="max"><button class="b p" type="submit">set</button></form>
<form class="inline" onsubmit="skOp('cooldown');return false"><button class="b" type="submit">cooldown clear</button></form>
<form class="inline" onsubmit="skOp('learnall');return false"><button class="b" type="submit">learnall</button></form>
<form class="inline" onsubmit="skOp('combatstop');return false"><button class="b" type="submit">combatstop</button></form>
<form class="inline" onsubmit="skAuras();return false"><button class="b" type="submit">auras（souls/states/flags）</button></form>
<h3>auras 結果</h3>
<table id="sk-auras"><thead><tr><th>kind</th><th>data</th></tr></thead><tbody></tbody></table>
<div id="sk-result" class="dim small"></div>
</div>
</div>
</section>

<section id="pg-dak">
<h2>拍賣 Dak auction</h2>
<div class="card">
<div class="timeline" id="dak-timeline"></div>
<form class="inline" onsubmit="loadDak();return false">
<button class="b p" type="submit">list / refresh</button>
<button class="b" type="button" onclick="dakPhase()">phase</button>
<button class="b" type="button" onclick="dakForceday()">forceday</button>
force-phase p <input id="dak-fp" type="number" min="0" max="6" style="width:50px" value="0">
<button class="b" type="button" onclick="dakForcePhase()">set（0=auto）</button>
<span class="dim small" id="dak-now"></span>
</form>
<h3>拍品 slots</h3>
<table id="dak-t"><thead><tr><th>num</th><th>slot</th><th>item</th><th>price</th><th>seller</th><th>bids</th><th>settled</th><th>winner</th><th>動作</th></tr></thead><tbody></tbody></table>
</div>
<div class="row">
<div class="card"><h3>開拍 open</h3>
<form class="inline" onsubmit="dakOpen();return false">
num <input name="num" type="number" style="width:55px" value="1"> slot <input name="slot" type="number" style="width:55px" value="0">
item <input name="item" type="number" style="width:70px" value="4001"> price <input name="price" type="number" style="width:70px" value="100">
seller <input name="seller" style="width:100px"><button class="b p" type="submit">open</button></form>
<h3>出價 bid（要_online_角色）</h3>
<form class="inline" onsubmit="dakBid();return false">
角色 <input name="name" style="width:100px"> num <input name="num" type="number" style="width:50px" value="1"> slot <input name="slot" type="number" style="width:50px" value="0">
offer <input name="offer" type="number" style="width:80px" value="500"><button class="b" type="submit">bid</button></form>
<h3>set price</h3>
<form class="inline" onsubmit="dakPrice();return false">
角色(可空) <input name="name" style="width:90px"> num <input name="num" type="number" style="width:50px" value="1"> slot <input name="slot" type="number" style="width:50px" value="0">
price <input name="price" type="number" style="width:80px"><button class="b" type="submit">price</button></form>
</div>
<div class="card"><h3>結算 / 領獎 / income</h3>
<form class="inline" onsubmit="dakSettle();return false">
settle num(空=all) <input name="num" type="number" style="width:70px"><button class="b p" type="submit">settle</button></form>
<form class="inline" onsubmit="dakClaim();return false">
claim 角色 <input name="name" style="width:100px"> num <input name="num" type="number" style="width:50px"> slot <input name="slot" type="number" style="width:50px"><button class="b" type="submit">claim</button></form>
<form class="inline" onsubmit="dakIncome();return false">
income 角色 <input name="name" style="width:100px"> num <input name="num" type="number" style="width:50px" value="1"> slot <input name="slot" type="number" style="width:50px" value="0"><button class="b" type="submit">income</button></form>
<form class="inline" onsubmit="dakCorpus();return false">
corpus 角色 <input name="name" style="width:100px"> num <input name="num" type="number" style="width:50px" value="1"> slot <input name="slot" type="number" style="width:50px" value="0"><button class="b" type="submit">corpus</button></form>
<h3>bid book</h3>
<div id="dak-bids" class="dim small">list 後撳 slot 嘅 bids 數展開</div>
</div>
</div>
</section>

<section id="pg-item">
<h2>裝備屬性 Item-attr</h2>
<div class="card">
<form class="inline" onsubmit="itemApply();return false">
角色 <input id="ia-name" style="width:130px">
slot(part) <input id="ia-slot" type="number" style="width:60px" value="0">
item id <input id="ia-item" type="number" style="width:80px">
polish(star) <input id="ia-polish" type="number" style="width:60px">
dur <input id="ia-dur" type="number" style="width:70px">
mdur <input id="ia-mdur" type="number" style="width:70px">
<button class="b p" type="submit">apply＋push 0xE0</button>
</form>
<form class="inline" onsubmit="itemAttrs();return false">
attr overrides:
str <input id="ia-str" type="number" style="width:55px"> con <input id="ia-con" type="number" style="width:55px">
dex <input id="ia-dex" type="number" style="width:55px"> iq <input id="ia-iq" type="number" style="width:55px">
vit <input id="ia-vit" type="number" style="width:55px"> pow <input id="ia-pow" type="number" style="width:55px">
<button class="b" type="submit">set attrs</button>
</form>
<div class="dim small">slot=equipment part 0-9（無呢個 part 會新增）；online 角即時 push 0xE0（BuildAvatarPropUpdate），offline 寫 store、下次進世界生效。pushed0xE0 欄位=影射位元組數。</div>
<h3>結果</h3><pre class="json" id="ia-result">—</pre>
</div>
</section>

<section id="pg-server">
<h2>伺服器 Server tools</h2>
<div class="row">
<div class="card"><h3>公告 announce（全線_mailNoticeFrame_【公告】）</h3>
<form class="inline" onsubmit="srvAnnounce();return false">
msg <input name="msg" style="width:340px"><button class="b p" type="submit">announce</button></form>
<h3>GM 通知 gmnotify（ch16 白名單 0x93）</h3>
<form class="inline" onsubmit="srvNotify();return false">
msg <input name="msg" style="width:340px"><button class="b" type="submit">gmnotify</button></form>
<h3>showarea（重送 SpaceData 開圖）</h3>
<form class="inline" onsubmit="srvShowarea();return false">
角色 <input name="name" style="width:130px"><button class="b" type="submit">showarea</button></form>
</div>
<div class="card"><h3>lookup</h3>
<form class="inline" onsubmit="srvLookup();return false">
q <input name="q" style="width:140px" placeholder="name/group/empty=all">
kind <select name="kind"><option value="">all</option><option>tele</option><option>zone</option><option>char</option></select>
<button class="b" type="submit">lookup</button></form>
<div id="lk-result"></div>
</div>
</div>
<div class="card"><h3>GM audit log（data/gm_audit.jsonl，尾 <input id="au-n" type="number" value="100" style="width:60px"> 行）
<button class="b" type="button" onclick="loadAudit()">reload</button></h3>
<table id="au-t"><thead><tr><th>ts</th><th>event</th><th>operator</th><th>lv</th><th>cmd</th><th>ok</th><th>via</th><th>result</th></tr></thead><tbody></tbody></table>
</div>
</section>

<section id="pg-mon">
<h2>場景怪物 Mon <span class="dim small">ORIG mon tab 復刻：scenemap canvas＋spawn/spawn_area/batch/route/patrol/rest/snap_y</span></h2>
<div class="row">
<div class="card" style="flex:2;min-width:520px">
<h3>場景地圖 <span class="dim small" id="mn-sceneinfo">滾輪縮放 · 拖拽平移 · 點圖取座標</span></h3>
<form class="inline" onsubmit="monScene();return false">
<label class="f">場景 <select id="mn-scene" style="min-width:170px"></select></label>
<button class="b" type="submit">刷新</button>
<label class="f">左鍵 <select id="mn-mode" onchange="monMode()">
<option value="pick">取座標</option>
<option value="spawn">點圖生成 1 隻</option>
<option value="area">框選批量生成</option>
<option value="route">點圖加路線點</option>
</select></label>
<span id="mn-areabox" style="display:none">
<label class="f">數量 <input id="mn-acount" type="number" value="10" min="1" max="200" style="width:60px"></label>
<label class="f">間距 <input id="mn-agap" type="number" value="5" min="0" style="width:56px"></label>
</span>
<button class="b" type="button" onclick="monZoom(1.35)">＋</button>
<button class="b" type="button" onclick="monZoom(1/1.35)">－</button>
<button class="b" type="button" onclick="monFit()">適應</button>
<label class="f"><input type="checkbox" id="mn-mark" checked>標記</label>
<span class="dim small" id="mn-cursor">光標：—</span>
</form>
<div style="position:relative;height:420px;background:#0a0e14;border:1px solid var(--line);overflow:hidden"><canvas id="mn-canvas" style="width:100%;height:100%;display:block;cursor:crosshair"></canvas></div>
<div class="small dim" id="mn-note"></div>
</div>
<div class="card" style="min-width:300px">
<h3>怪物目錄 <span class="dim small" id="mn-moncount"></span></h3>
<form class="inline" onsubmit="monRenderCat();return false"><input name="q" id="mn-q" placeholder="搜索怪物名 / 編號" style="flex:1"><button class="b" type="submit">篩選</button></form>
<div style="max-height:400px;overflow:auto"><table id="mn-cat"><thead><tr><th>no</th><th>名字</th><th>等級</th></tr></thead><tbody></tbody></table></div>
</div>
</div>
<div class="card">
<h3>生成 <span class="dim small" id="mn-picked">未選怪（先在右側目錄點選）</span></h3>
<form class="inline" id="f-spawn" onsubmit="monSpawn();return false">
no <input name="no" style="width:80px">
lv <input name="lv" value="1" style="width:52px">
x <input name="x" id="mn-x" style="width:90px">
y <input name="y" style="width:70px" placeholder="空=自動貼地">
z <input name="z" id="mn-z" style="width:90px">
space <input name="space" id="mn-space" style="width:70px">
<label class="f"><input type="checkbox" name="persist">永久</label>
<button class="b p" type="submit">spawn</button>
</form>
<form class="inline" id="f-area" onsubmit="monSpawnArea();return false">
x1 <input name="x1" style="width:80px"> z1 <input name="z1" style="width:80px">
x2 <input name="x2" style="width:80px"> z2 <input name="z2" style="width:80px">
count <input name="count" value="10" style="width:56px">
<button class="b" type="submit">spawn_area（框選或手填）</button>
</form>
</div>
<div class="card">
<h3>已生成怪 spawned <span class="dim small" id="mn-spawncount"></span></h3>
<form class="inline" onsubmit="monRenderSpawned();return false"><input name="q" id="mn-sq" placeholder="搜索 名字/eid/地圖" style="width:200px"><button class="b" type="submit">篩選</button></form>
<div class="row">
<form class="inline" id="f-route" onsubmit="monRoute(false);return false">
eid <input name="eid" style="width:80px"> space <input name="space" style="width:64px">
<span class="dim small" id="mn-routepts">路線點 0</span>
<button class="b p" type="submit">應用路線</button>
<button class="b d" type="button" onclick="monRoute(true)">清除路線</button>
</form>
<form class="inline" id="f-snap" onsubmit="monSnapY();return false">
space <input name="space" id="mn-snap-space" style="width:70px">
<button class="b" type="submit">snap_y 貼地（整圖）</button>
</form>
<form class="inline" id="f-batch" onsubmit="monBatch();return false">
動作 <select name="action"><option value="persist_on">設永久</option><option value="persist_off">設臨時</option><option value="del">刪除</option></select>
<button class="b d" type="submit">對勾選批量執行</button>
</form>
</div>
<table id="mn-spawn"><thead><tr><th></th><th>eid</th><th>名字</th><th>no</th><th>lv</th><th>space</th><th>x,z</th><th>patrol</th><th>rest</th><th>persist</th><th>route</th><th>操作</th></tr></thead><tbody></tbody></table>
</div>
</section>

<section id="pg-give">
<h2>Give 道具發放 <span class="dim small">ORIG give tab 復刻：/gm/api/give</span></h2>
<div class="card">
<form class="inline" onsubmit="giveSend();return false">
<label class="f">角色 <input name="name" required placeholder="線上角色名"></label>
<label class="f">item id <input name="item" placeholder="1"></label>
<label class="f">數量 <input name="count" value="1" style="width:60px"></label>
<button class="b p" type="submit">發放</button>
<button class="b" type="button" onclick="giveOnline()">線上清單</button>
</form>
<div id="give-online" style="display:none"></div>
<div id="give-out" class="dim small"></div>
</div>
</section>

<section id="pg-notice">
<h2>Notice 公告廣播 <span class="dim small">ORIG notice tab 復刻：/gm/api/notice（廣播給全部線上角色）</span></h2>
<div class="card">
<form class="inline" onsubmit="noticeSend();return false">
<label class="f">公告內容 <input name="msg" required style="width:420px" placeholder="【公告】…"></label>
<button class="b p" type="submit">廣播</button>
</form>
<div id="notice-out" class="dim small"></div>
</div>
</section>

<section id="pg-rate">
<h2>Rate 倍率 <span class="dim small">ORIG rate tab 復刻：/gm/api/ratemul（讀取＋運行時設定）</span></h2>
<div class="card">
<form class="inline" onsubmit="rateLoad();return false"><button class="b" type="submit">重新整理</button></form>
<form class="inline" onsubmit="rateSet();return false">
<label class="f">exp <input name="exp" style="width:70px"></label>
<label class="f">drop <input name="drop" style="width:70px"></label>
<label class="f">atk <input name="atk" style="width:70px"></label>
<label class="f">hp <input name="hp" style="width:70px"></label>
<label class="f">dodge <input name="dodge" style="width:70px"></label>
<label class="f">cha_atk <input name="cha_atk" style="width:70px"></label>
<button class="b p" type="submit">設定（留空=不變）</button>
</form>
<div id="rate-out" class="dim small"></div>
</div>
</section>

<section id="pg-act">
<h2>Act 激活碼 <span class="dim small">ORIG act tab 復刻：/gm/api/actcode 列表＋/gm/api/actcode/grant 發放</span></h2>
<div class="card">
<form class="inline" onsubmit="actLoad();return false"><button class="b" type="submit">重新整理清單</button></form>
<form class="inline" onsubmit="actGrant();return false">
<label class="f">帳號 <input name="name" required placeholder="account"></label>
<button class="b p" type="submit">發放一枚激活碼</button>
</form>
<div id="act-out"></div>
</div>
</section>

<section id="pg-kick">
<h2>Kick 強下線 <span class="dim small">ORIG kick tab 復刻：/gm/api/kick（?name= 單人；留空=全部已選角）</span></h2>
<div class="card">
<form class="inline" onsubmit="kickSend();return false">
<label class="f">角色名 <input name="name" placeholder="留空＝踢全部已選角"></label>
<button class="b d" type="submit">強制下線</button>
</form>
<div id="kick-out" class="dim small"></div>
</div>
</section>

<section id="pg-bot">
<h2>Bot 模擬玩家 <span class="dim small">ORIG bot tab 復刻：/gm/api/bots＋bot/spawn＋bot/clear</span></h2>
<div class="card">
<form class="inline" onsubmit="botLoad();return false"><button class="b" type="submit">重新整理</button></form>
<form class="inline" onsubmit="botSpawn();return false">
<label class="f">名字 <input name="name" placeholder="留空=隨機"></label>
<label class="f">Lv <input name="lv" style="width:60px"></label>
<label class="f">門派 <input name="school" style="width:60px" placeholder="0-8"></label>
<button class="b p" type="submit">生成</button>
<button class="b d" type="button" onclick="botClear()">全部清除</button>
</form>
<div id="bot-out"></div>
</div>
</section>

<section id="pg-npc">
<h2>NPC 外觀 <span class="dim small">ORIG npc tab 復刻：/gm/api/npcs＋npc/models＋npc/apply（運行時 override）</span></h2>
<div class="card">
<form class="inline" onsubmit="npcLoad();return false"><button class="b" type="submit">重新整理 NPC 清單</button>
<button class="b" type="button" onclick="npcModels()">模型目錄</button></form>
<form class="inline" onsubmit="npcApply();return false">
<label class="f">placeId <input name="placeId" required style="width:80px"></label>
<label class="f">model <input name="model" style="width:80px"></label>
<label class="f">typeNo <input name="typeNo" style="width:80px"></label>
<label class="f">dir <input name="dir" style="width:70px"></label>
<label class="f">x <input name="x" style="width:70px"></label>
<label class="f">y <input name="y" style="width:70px"></label>
<label class="f">z <input name="z" style="width:70px"></label>
<label class="f">entityType <input name="entityType" style="width:90px"></label>
<button class="b p" type="submit">套用外觀</button>
<button class="b d" type="button" onclick="npcClear()">清 override</button>
</form>
<div id="npc-models-out" class="dim small"></div>
<div id="npc-out"></div>
</div>
</section>

</main>
<div id="msg"></div>
<script>
"use strict";
var PAGES=[["online","Online 線上"],["accounts","Accounts 帳號"],["chars","Characters 角色"],["tele","Teleport 傳送"],["modify","Modify 改屬"],["skills","Skills 技能"],["dak","Dak 拍賣"],["item","Item-attr 裝備"],["server","Server 伺服器"],["mon","Mon 場景怪物"],["give","Give 發放"],["notice","Notice 公告"],["rate","Rate 倍率"],["act","Act 激活碼"],["kick","Kick 強下線"],["bot","Bot 模擬玩家"],["npc","NPC 外觀"]];
var tok=localStorage.getItem("gm_token")||new URLSearchParams(location.search).get("token")||"";
document.getElementById("tok").value=tok;
function saveTok(){tok=document.getElementById("tok").value.trim();localStorage.setItem("gm_token",tok);authState();flash("token saved","ok")}
function authState(){document.getElementById("authstate").textContent=tok?("token: "+tok.slice(0,4)+"…"):"(no token)"}
authState();
function api(path,params){
  var qs=new URLSearchParams(params||{});
  if(tok)qs.set("token",tok);
  var u=path+"?"+qs.toString();
  return fetch(u,{headers:tok?{"Authorization":"Bearer "+tok}:{}}).then(function(r){return r.json().catch(function(){return {ok:false,msg:"bad json http "+r.status}})});
}
function apiPost(path,params){
  var u=path+(tok?("?token="+encodeURIComponent(tok)):"");
  return fetch(u,{method:"POST",headers:{"Content-Type":"application/json"},body:JSON.stringify(params||{})}).then(function(r){return r.json().catch(function(){return {ok:false,msg:"bad json http "+r.status}})});
}
function flash(m,cls){var e=document.getElementById("msg");e.textContent=m;e.className=cls||"ok";clearTimeout(e._t);e._t=setTimeout(function(){e.className=""},4200)}
function okerr(r){if(r&&r.ok){flash(r.msg||"ok","ok")}else{flash((r&&(r.msg||r.error))||JSON.stringify(r),"err")}return r}
function esc(s){return String(s==null?"":s).replace(/[&<>"']/g,function(c){return{"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;","'":"&#39;"}[c]})}
function gv(form,name){var f=document.forms[name]||document.getElementById(name);return f?(f.elements[name]?f.elements[name].value.trim():""):""}
function fv(form,name){var f=(typeof form==="string")?(document.forms[form]||document.getElementById(form)):form;return f&&f.elements[name]?f.elements[name].value.trim():""}
// nav
var nav=document.getElementById("nav");
PAGES.forEach(function(p,i){var b=document.createElement("button");b.textContent=p[1];b.dataset.pg=p[0];b.onclick=function(){show(p[0])};nav.appendChild(b)});
function show(pg){document.querySelectorAll("nav button").forEach(function(b){b.classList.toggle("on",b.dataset.pg===pg)});document.querySelectorAll("main section").forEach(function(s){s.classList.toggle("on",s.id==="pg-"+pg)});location.hash=pg;
  if(pg==="online")loadOnline();if(pg==="accounts")loadAccounts();if(pg==="tele")loadTele();if(pg==="skills")loadSkillCat();if(pg==="dak")loadDak();if(pg==="server")loadAudit();if(pg==="mon")monLoad();if(pg==="rate")rateLoad();if(pg==="act")actLoad();if(pg==="bot")botLoad();if(pg==="npc")npcLoad();
}
show(location.hash.replace("#","")||"online");

// ---------- online ----------
var onlineRows=[];
function loadOnline(){api("/gm/api/online",{}).then(function(r){
  onlineRows=r.chars||[];
  var tb=document.querySelector("#online-t tbody");tb.innerHTML="";
  onlineRows.forEach(function(c,i){var tr=document.createElement("tr");tr.className="click";
    tr.innerHTML="<td>"+esc(c.name)+"</td><td>"+c.level+"</td><td>"+esc(c.schoolName||c.school)+"</td><td>"+c.hp+"/"+c.mhp+"</td><td>"+c.sp+"</td><td>"+(c.pp==null?"—":c.pp)+"</td><td>"+c.cash+"</td><td>"+c.space+"</td><td>"+fmtPos(c)+"</td><td>"+(c.attribPoint!=null?c.attribPoint:"")+"</td>";
    tr.onclick=function(){selOnline(i)};tb.appendChild(tr)});
  if(!onlineRows.length)tb.innerHTML="<tr><td colspan=10 class=dim>無線上角色</td></tr>";
})}
function fmtPos(c){return (c.x!=null?(+c.x).toFixed(1)+", "+(+c.y).toFixed(1)+", "+(+c.z).toFixed(1):"—")}
var selIdx=-1;
function selOnline(i){selIdx=i;var c=onlineRows[i];
  document.querySelectorAll("#online-t tbody tr").forEach(function(tr,j){tr.classList.toggle("sel",j===i)});
  var d=document.getElementById("online-detail");d.style.display="block";
  document.getElementById("od-name").textContent=c.name+"（Lv "+c.level+" "+esc(c.schoolName||"")+"）";
  document.getElementById("od-fields").innerHTML="<table>"+Object.keys(c).map(function(k){return "<tr><th>"+esc(k)+"</th><td>"+esc(typeof c[k]==="object"?JSON.stringify(c[k]):c[k])+"</td></tr>"}).join("")+"</table>";
  document.getElementById("od-kickname").value=c.name;
  var f=document.querySelector("#online-detail form:nth-of-type(3)");
  if(f){f.elements.sp.value=c.space||1;f.elements.x.value=(c.x!=null?(+c.x).toFixed(1):"");f.elements.y.value=(c.y!=null?(+c.y).toFixed(1):"");f.elements.z.value=(c.z!=null?(+c.z).toFixed(1):"")}
}
function odKick(){api("/gm/api/kick",{name:document.getElementById("od-kickname").value}).then(okerr).then(function(){loadOnline()})}
function odBan(){var n=document.getElementById("od-kickname").value;var m=document.getElementById("od-banmin").value||"60";
  api("/gm/api/ban",{name:n,minutes:m}).then(okerr).then(function(){loadOnline()})}
function odBanPerm(){var n=document.getElementById("od-kickname").value;
  api("/gm/api/ban",{name:n,minutes:"permanent"}).then(okerr).then(function(){loadOnline()})}
function odTeleGo(){var f=document.querySelector("#online-detail form:nth-of-type(3)");
  api("/gm/api/tele",{op:"go",target:"area",name:onlineRows[selIdx].name,space:fv(f,"sp"),x:fv(f,"x"),y:fv(f,"y"),z:fv(f,"z")}).then(okerr).then(loadOnline)}
function odShowarea(){api("/gm/api/showarea",{name:onlineRows[selIdx].name}).then(okerr)}
function gotoModify(){document.getElementById("md-name").value=onlineRows[selIdx].name;document.getElementById("md-lv").value=onlineRows[selIdx].level||1;modPreview();show("modify")}

// ---------- accounts ----------
function loadAccounts(){api("/gm/api/account",{op:"list"}).then(function(r){
  var tb=document.querySelector("#acc-t tbody");tb.innerHTML="";
  (r.rows||[]).forEach(function(a){var tr=document.createElement("tr");
    tr.innerHTML="<td>"+esc(a.account)+"</td><td>"+esc(a.createdAt)+"</td><td>"+(a.locked?'<span class="badge err">locked</span>':'<span class="badge ok">open</span>')+"</td>"+
    "<td><button class='b' data-act='acclock' data-acc='"+esc(a.account)+"' data-v='"+(a.locked?"0":"1")+"'>"+(a.locked?"unlock":"lock")+"</button> "+
    "<button class='b d' data-act='accdel' data-acc='"+esc(a.account)+"'>delete</button></td>";
    tb.appendChild(tr)});
  if(!(r.rows||[]).length)tb.innerHTML="<tr><td colspan=4 class=dim>"+esc(r.msg||"no accounts")+"</td></tr>";
})}
function accLock(name,v){api("/gm/api/account",{op:"lock",name:name,locked:v}).then(okerr).then(loadAccounts)}
function accDeleteName(name){if(!confirm("delete "+name+"?"))return;api("/gm/api/account",{op:"delete",name:name}).then(okerr).then(loadAccounts)}
function accForms(){return document.querySelectorAll("#pg-accounts form")}
function accCreate(){var fs=accForms();api("/gm/api/account",{op:"create",name:fv(fs[1],"name"),password:fv(fs[1],"password")}).then(okerr).then(loadAccounts);return false}
function accPwd(){var fs=accForms();api("/gm/api/account",{op:"password",name:fv(fs[2],"name"),password:fv(fs[2],"password")}).then(okerr)}
function accDelete(){var fs=accForms();accDeleteName(fv(fs[3],"name"))}
function accOnline(){api("/gm/api/account",{op:"online"}).then(function(r){document.getElementById("acc-online").textContent=(r.names||[]).join(", ")||"(none)";if(r.msg)flash(r.msg,"ok")})}

// ---------- characters ----------
function charName(){return document.getElementById("ch-name").value.trim()}
function charBag(){api("/gm/api/charop",{op:"bag",name:charName()}).then(function(r){
  var tb=document.querySelector("#ch-bag tbody");tb.innerHTML="";
  (r.rows||[]).forEach(function(it){var tr=document.createElement("tr");
    tr.innerHTML="<td>"+it.page+"</td><td>"+it.pos+"</td><td>"+it.id+"</td><td>"+it.count+"</td><td>"+(it.star||0)+"</td><td>"+(it.dur!=null?it.dur:"")+"</td>";tb.appendChild(tr)});
  if(!(r.rows||[]).length)tb.innerHTML="<tr><td colspan=6 class=dim>empty bag</td></tr>";
  document.getElementById("ch-bagmsg").textContent=r.msg||"";
})}
function charTitles(){charOpView("titles")}function charRep(){charOpView("reputation")}
function charOpView(op){api("/gm/api/charop",{op:op,name:charName()}).then(function(r){
  var tb=document.querySelector("#ch-bag tbody");tb.innerHTML="<tr><td colspan=6>"+esc(r.msg||"")+"</td></tr>";
  (r.rows||[]).forEach(function(row){var tr=document.createElement("tr");tr.innerHTML="<td colspan=6>"+esc(JSON.stringify(row))+"</td>";tb.appendChild(tr)})})}
function charRename(){var fs=document.querySelectorAll("#pg-chars form");api("/gm/api/charop",{op:"rename",name:fv(fs[1],"name"),new:fv(fs[1],"new")}).then(okerr).then(function(){if(onlineRows.length)loadOnline()})}
function charAcct(){var fs=document.querySelectorAll("#pg-chars form");api("/gm/api/charop",{op:"changeaccount",name:fv(fs[2],"name"),account:fv(fs[2],"account")}).then(okerr)}
function charErase(){var fs=document.querySelectorAll("#pg-chars form");var n=fv(fs[3],"name");if(!confirm("erase "+n+"?"))return;api("/gm/api/charop",{op:"erase",name:n}).then(okerr)}

// ---------- teleport ----------
function loadTele(){api("/gm/api/tele",{op:"list",group:document.getElementById("tl-group").value.trim()}).then(function(r){
  var tb=document.querySelector("#tl-t tbody");tb.innerHTML="";
  var dl=document.getElementById("tl-names");dl.innerHTML="";
  (r.rows||[]).forEach(function(p){
    var tr=document.createElement("tr");
    tr.innerHTML="<td>"+esc(p.name)+"</td><td>"+esc(p.group||"")+"</td><td>"+p.space+"</td><td>"+(+p.x).toFixed(1)+", "+(+p.y).toFixed(1)+", "+(+p.z).toFixed(1)+"</td>"+
      "<td><button class='b d' data-act='teledel' data-tele='"+esc(p.name)+"'>del</button></td>";
    tb.appendChild(tr);
    var o=document.createElement("option");o.value=p.name;dl.appendChild(o);
  });
  if(!(r.rows||[]).length)tb.innerHTML="<tr><td colspan=5 class=dim>no points</td></tr>";
})}
function teleDel(name){if(!confirm("del "+name+"?"))return;api("/gm/api/tele",{op:"del",name:name}).then(okerr).then(loadTele)}
function teleForms(){return document.querySelectorAll("#pg-tele form")}
function teleAdd(){var fs=teleForms();api("/gm/api/tele",{op:"add",name:fv(fs[1],"name"),group:fv(fs[1],"group"),space:fv(fs[1],"space"),x:fv(fs[1],"x"),y:fv(fs[1],"y"),z:fv(fs[1],"z")}).then(okerr).then(loadTele)}
function teleByName(){var fs=teleForms();api("/gm/api/tele",{op:"name",name:fv(fs[2],"name"),to:fv(fs[2],"to")}).then(okerr)}
function teleHome(){var fs=teleForms();api("/gm/api/tele",{op:"home",name:fv(fs[3],"name"),to:fv(fs[3],"to")}).then(okerr)}
function teleAppear(){var fs=teleForms();api("/gm/api/tele",{op:"appear",name:fv(fs[4],"name"),space:fv(fs[4],"space"),x:fv(fs[4],"x"),y:fv(fs[4],"y"),z:fv(fs[4],"z")}).then(okerr)}
function teleGoCreature(){var fs=teleForms();api("/gm/api/tele",{op:"go",target:"creature",name:fv(fs[5],"name"),guid:fv(fs[5],"guid"),creature:fv(fs[5],"creature"),entry:fv(fs[5],"entry")}).then(okerr)}
function teleSummon(){var fs=teleForms();api("/gm/api/tele",{op:"summon",name:fv(fs[6],"name"),gm:fv(fs[6],"gm")}).then(okerr)}
function teleGoArea(){var fs=teleForms();api("/gm/api/tele",{op:"go",target:"area",name:fv(fs[7],"name"),space:fv(fs[7],"space"),x:fv(fs[7],"x"),y:fv(fs[7],"y"),z:fv(fs[7],"z")}).then(okerr)}

// ---------- modify ----------
var ATTR_NAMES=["str","con","dex","iq","vit","pow"];
var GROW=[2.0,1.6,1.2,1.4,1.0,1.0];
function baseAttr(lv){if(lv<1)lv=1;return [10+Math.floor(lv/2),10+Math.floor(lv/2),10+Math.floor(lv/3),8+Math.floor(lv/3),8+Math.floor(lv/3),8+Math.floor(lv/4)]}
function bwRound(f){return Math.floor(f+0.5)}
function modPreview(){
  var fa=document.getElementById("md-attr");
  var lv=parseInt(document.getElementById("md-lv").value)||1;
  var base=baseAttr(lv),grid=document.getElementById("md-preview");grid.innerHTML="";
  for(var i=0;i<6;i++){
    var add=parseInt(fa.elements[ATTR_NAMES[i]].value)||0;
    var fin=bwRound(base[i]+add+GROW[i]*lv);
    var d=document.createElement("div");d.className="attr";
    d.innerHTML="<div class=n>"+ATTR_NAMES[i].toUpperCase()+"</div><div class=v>"+fin+"</div><div class=d>base "+base[i]+" +"+add+" +grow "+(GROW[i]*lv).toFixed(1)+"</div>";
    grid.appendChild(d);
  }
}
modPreview();
function modApply(){
  var name=document.getElementById("md-name").value.trim();
  if(!name){flash("missing name","err");return}
  var p={name:name};
  ["md-form","md-attr"].forEach(function(id){var f=document.getElementById(id);
    for(var k in f.elements){var el=f.elements[k];if(el.name&&el.value.trim()!=="")p[el.name]=el.value.trim()}});
  api("/gm/api/modify",p).then(function(r){document.getElementById("md-result").textContent=r.msg||JSON.stringify(r);okerr(r)});
}

// ---------- skills ----------
var skillCat=[];
function loadSkillCat(){api("/gm/api/skillcatalog",{}).then(function(r){skillCat=r.skills||[];renderSkillCat();if(!skillCat.length)flash("skillcatalog empty (backend rows)","err")})}
function renderSkillCat(){
  var q=document.getElementById("sk-filter").value.trim().toLowerCase();
  var tb=document.querySelector("#sk-cat tbody");tb.innerHTML="";
  skillCat.filter(function(s){return !q||String(s.id).includes(q)||(s.name||"").toLowerCase().includes(q)}).slice(0,400).forEach(function(s){
    var tr=document.createElement("tr");
    tr.innerHTML="<td>"+s.id+"</td><td>"+esc(s.name)+"</td><td>"+(s.school!=null?s.school:"")+"</td><td>"+(s.diff!=null?s.diff:"")+"</td><td>"+(s.row!=null?s.row:"")+"</td><td>"+(s.levels!=null?s.levels:(s.maxLevel!=null?s.maxLevel:""))+"</td>";
    tb.appendChild(tr)});
}
function skName(){return document.getElementById("sk-name").value.trim()}
function skSet(){var f=document.querySelector("#pg-skills form:nth-of-type(2)");api("/gm/api/skillt1",{op:"setskill",name:skName(),id:fv(f,"id"),level:fv(f,"level")}).then(function(r){document.getElementById("sk-result").textContent=r.msg||"";okerr(r)})}
function skOp(op){api("/gm/api/skillt1",{op:op,name:skName()}).then(function(r){document.getElementById("sk-result").textContent=r.msg||"";okerr(r)})}
function skAuras(){api("/gm/api/skillt1",{op:"auras",name:skName()}).then(function(r){
  var tb=document.querySelector("#sk-auras tbody");tb.innerHTML="";
  (r.rows||[]).forEach(function(a){var tr=document.createElement("tr");
    var data=Object.keys(a).filter(function(k){return k!=="kind"}).map(function(k){return k+"="+a[k]}).join(" ");
    tr.innerHTML="<td>"+esc(a.kind)+"</td><td>"+esc(data)+"</td>";tb.appendChild(tr)});
  document.getElementById("sk-result").textContent=r.msg||"";
})}

// ---------- dak ----------
var PHASE_NAMES={1:"OFFER",2:"PRICE",3:"RUN",4:"CORPUS",5:"INCOME",6:"OUTDATE"};
function dakForm(i){return document.querySelectorAll("#pg-dak form")[i]}
function loadDak(){api("/gm/api/dak",{op:"list"}).then(function(r){
  var tb=document.querySelector("#dak-t tbody");tb.innerHTML="";
  (r.slots||[]).forEach(function(s){
    var tr=document.createElement("tr");
    tr.innerHTML="<td>"+s.num+"</td><td>"+s.slot+"</td><td>"+s.item+"</td><td>"+s.price+"</td><td>"+esc(s.seller)+"</td>"+
      "<td><a href=# onclick=\"dakBids("+s.num+","+s.slot+");return false\">"+s.bids+"</a></td>"+
      "<td>"+(s.settled?'<span class="badge ok">settled</span>':'<span class="badge warn">open</span>')+"</td>"+
      "<td>"+esc(s.winner||"")+(s.winnerOffer?" ("+s.winnerOffer+")":"")+"</td>"+
      "<td><button class='b' onclick=\"dakSettleNum("+s.num+")\">settle</button> <button class='b' onclick=\"dakBidNum("+s.num+","+s.slot+")\">bid</button></td>";
    tb.appendChild(tr)});
  if(!(r.slots||[]).length)tb.innerHTML="<tr><td colspan=9 class=dim>no slots — open one</td></tr>";
  var tl=document.getElementById("dak-timeline");tl.innerHTML="";
  var wins=r.windows||{};
  for(var p=1;p<=6;p++){var d=document.createElement("div");d.className="ph"+(r.phase===p?" cur":"");
    d.textContent=PHASE_NAMES[p]+" "+(wins[PHASE_NAMES[p]]||"");tl.appendChild(d)}
  document.getElementById("dak-now").textContent="now "+(r.now||"")+" phase="+(r.phaseName||r.phase);
})}
function dakBids(num,slot){api("/gm/api/dak",{op:"list"}).then(function(r){
  var sl=(r.slots||[]).filter(function(s){return s.num===num&&s.slot===slot})[0];
  var d=document.getElementById("dak-bids");
  if(!sl){d.textContent="slot gone";return}
  var bids=sl.bidList||sl.bids||[];
  if(typeof bids==="number"){d.textContent="bids count="+bids+" (detail not in list payload)";return}
  d.innerHTML=bids.length?("<table><tr><th>bidder</th><th>offer</th><th>feePaid</th><th>price</th><th>income</th></tr>"+bids.map(function(b){return "<tr><td>"+esc(b.bidder||b.BidderName)+"</td><td>"+(b.offer!=null?b.offer:b.Offer)+"</td><td>"+(b.feePaid!=null?b.feePaid:b.FeePaid)+"</td><td>"+(b.price!=null?b.price:b.Price)+"</td><td>"+(b.income!=null?b.income:b.Income)+"</td></tr>"}).join("")+"</table>"):"(no bids)";
})}
function dakSettleNum(num){api("/gm/api/dak",{op:"settle",num:num}).then(okerr).then(loadDak)}
function dakBidNum(num,slot){var f=dakForm(2);f.elements.num.value=num;f.elements.slot.value=slot;f.elements.name.focus()}
function dakPhase(){api("/gm/api/dak",{op:"phase"}).then(function(r){flash("phase "+r.phaseName+" offerBidPhase="+r.offerBidPhase+" settled="+r.settled,"ok")})}
function dakForceday(){api("/gm/api/dak",{op:"forceday"}).then(okerr).then(loadDak)}
function dakForcePhase(){api("/gm/api/dak",{op:"force-phase",p:document.getElementById("dak-fp").value}).then(okerr).then(loadDak)}
function dakOpen(){var f=dakForm(1);api("/gm/api/dak",{op:"open",num:fv(f,"num"),slot:fv(f,"slot"),item:fv(f,"item"),price:fv(f,"price"),seller:fv(f,"seller")}).then(okerr).then(loadDak)}
function dakBid(){var f=dakForm(2);api("/gm/api/dak",{op:"bid",name:fv(f,"name"),num:fv(f,"num"),slot:fv(f,"slot"),offer:fv(f,"offer")}).then(okerr).then(loadDak)}
function dakPrice(){var f=dakForm(3);api("/gm/api/dak",{op:"price",name:fv(f,"name"),num:fv(f,"num"),slot:fv(f,"slot"),price:fv(f,"price")}).then(okerr).then(loadDak)}
function dakSettle(){var f=dakForm(4);api("/gm/api/dak",{op:"settle",num:fv(f,"num")}).then(okerr).then(loadDak)}
function dakClaim(){var f=dakForm(5);api("/gm/api/dak",{op:"claim",name:fv(f,"name"),num:fv(f,"num"),slot:fv(f,"slot")}).then(okerr).then(loadDak)}
function dakIncome(){var f=dakForm(6);api("/gm/api/dak",{op:"income",name:fv(f,"name"),num:fv(f,"num"),slot:fv(f,"slot")}).then(okerr).then(loadDak)}
function dakCorpus(){var f=dakForm(7);api("/gm/api/dak",{op:"corpus",name:fv(f,"name"),num:fv(f,"num"),slot:fv(f,"slot")}).then(okerr).then(loadDak)}

// ---------- item-attr ----------
function itemApply(){
  var p={name:document.getElementById("ia-name").value.trim(),slot:document.getElementById("ia-slot").value};
  [["ia-item","item"],["ia-polish","polish"],["ia-dur","dur"],["ia-mdur","mdur"]].forEach(function(pr){var v=document.getElementById(pr[0]).value;if(v!=="")p[pr[1]]=v});
  api("/gm/api/item-attr",p).then(function(r){document.getElementById("ia-result").textContent=JSON.stringify(r,null,1);okerr(r)});
}
function itemAttrs(){
  var p={name:document.getElementById("ia-name").value.trim(),slot:document.getElementById("ia-slot").value};
  ["str","con","dex","iq","vit","pow"].forEach(function(k){var v=document.getElementById("ia-"+k).value;if(v!=="")p[k]=v});
  api("/gm/api/item-attr",p).then(function(r){document.getElementById("ia-result").textContent=JSON.stringify(r,null,1);okerr(r)});
}

// ---------- server tools ----------
function srvAnnounce(){var f=document.querySelector("#pg-server form:nth-of-type(1)");api("/gm/api/announce",{msg:fv(f,"msg")}).then(okerr)}
function srvNotify(){var f=document.querySelector("#pg-server form:nth-of-type(2)");api("/gm/api/gmnotify",{msg:fv(f,"msg")}).then(okerr)}
function srvShowarea(){var f=document.querySelector("#pg-server form:nth-of-type(3)");api("/gm/api/showarea",{name:fv(f,"name")}).then(okerr)}
function srvLookup(){var f=document.querySelector("#pg-server form:nth-of-type(4)");
  api("/gm/api/lookup",{q:fv(f,"q"),kind:fv(f,"kind")}).then(function(r){
    var h="";
    if(r.teles&&r.teles.length){h+="<h3>teles ("+r.teleCount+")</h3><table><tr><th>name</th><th>group</th><th>space</th><th>pos</th></tr>"+r.teles.map(function(t){return "<tr><td>"+esc(t.name)+"</td><td>"+esc(t.group||"")+"</td><td>"+t.space+"</td><td>"+t.x+","+t.y+","+t.z+"</td></tr>"}).join("")+"</table>"}
    if(r.zones){h+="<h3>zones</h3><table><tr><th>no</th><th>name</th><th>space</th><th>addr</th></tr>"+(r.zones||[]).map(function(z){return "<tr><td>"+z.no+"</td><td>"+esc(z.name)+"</td><td>"+z.space+"</td><td>"+esc(z.addr)+"</td></tr>"}).join("")+"</table>"}
    if(r.chars){h+="<h3>chars</h3><table><tr><th>name</th><th>space</th><th>pos</th><th>lv</th></tr>"+r.chars.map(function(c){return "<tr><td>"+esc(c.name)+"</td><td>"+c.space+"</td><td>"+c.x+","+c.y+","+c.z+"</td><td>"+c.lv+"</td></tr>"}).join("")+"</table>"}
    document.getElementById("lk-result").innerHTML=h||"<div class=dim>no results</div>";
  })}
function loadAudit(){var n=document.getElementById("au-n").value||100;
  api("/gm/api/audit",{n:n}).then(function(r){
    var tb=document.querySelector("#au-t tbody");tb.innerHTML="";
    (r.rows||[]).forEach(function(a){var tr=document.createElement("tr");
      var ts=a.ts?new Date(a.ts*1000).toLocaleString():"";
      tr.innerHTML="<td>"+ts+"</td><td>"+esc(a.event)+"</td><td>"+esc(a.operator)+"</td><td>"+(a.level!=null?a.level:"")+"</td><td>"+esc(a.cmd||"")+"</td><td>"+(a.ok?'<span class="badge ok">ok</span>':'<span class="badge err">fail</span>')+"</td><td>"+esc(a.via||"")+"</td><td>"+esc(a.result||"")+"</td>";
      tb.appendChild(tr)});
    if(!(r.rows||[]).length)tb.innerHTML="<tr><td colspan=8 class=dim>"+esc(r.msg||"no audit rows")+"</td></tr>";
  })}
// ---------- mon 場景怪物（ORIG mon tab 復刻） ----------
// 座標口徑同 ORIG mon tab：底圖左上角=(minX,maxZ)，py 與 z 反相（圖上方 z 大）。
// bounds 正式來源是 scenemap 的 map.bounds；本後端 scenemap 目前只回 scenes，
// 沒有 map 欄 ⇒ fallback 用 mapimg index.json 尺寸×(100m/128px) 推算（ORIG
// 註冊常數 1 chunk=100m=128px，offset 未含，頁面會標明未配準）。
var MONSCENES=[],MONCAT=[],SPAWNED=[],monPicked=null,ROUTEPTS=[],monSel={};
var MN={k:0.16,cx:0,cz:0},MNB=null,MNIMG=null,MNIMGKEY="",MNIDX=null;
var mnDrag=null,mnRect=null,monFitDone=false;
function mon$(id){return document.getElementById(id)}
function monSp(){return parseInt(mon$("mn-scene").value,10)||0}
function monLoad(){
  api("/gm/api/scenemap",{}).then(function(r){
    MONSCENES=r.scenes||[];
    var sel=mon$("mn-scene");sel.innerHTML="";
    if(!MONSCENES.length)sel.innerHTML="<option value=\"\">（scenemap 無場景）</option>";
    MONSCENES.forEach(function(s){var o=document.createElement("option");o.value=s.space;
      o.textContent=s.space+" "+(s.name||s.key||"");sel.appendChild(o)});
    monLoadCat();monLoadSpawned();
    if(MONSCENES.length){monFitDone=false;monScene();}
    else mon$("mn-note").textContent="scenemap 未回任何場景（gmScenes 為空 stub）";
  }).catch(function(e){flash("scenemap 讀取失敗："+e,"err")});
}
function monLoadCat(){
  api("/gm/api/npc/models",{}).then(function(r){
    MONCAT=r.models||r.rows||[];
    if(!MONCAT.length)api("/gm/api/monsters",{}).then(function(r2){
      MONCAT=r2.monsters||[];monRenderCat();
      if(!MONCAT.length)mon$("mn-moncount").textContent="（目錄空：npc/models 與 monsters 皆無資料）";});
    else monRenderCat();
  }).catch(function(){api("/gm/api/monsters",{}).then(function(r){MONCAT=r.monsters||[];monRenderCat()})});
}
function monRenderCat(){
  var q=(mon$("mn-q").value||"").trim().toLowerCase();
  var tb=document.querySelector("#mn-cat tbody");tb.innerHTML="";
  var hit=MONCAT.filter(function(m){return !q||(""+m.name).toLowerCase().indexOf(q)>=0||(""+m.id).indexOf(q)>=0});
  hit.slice(0,400).forEach(function(m){var tr=document.createElement("tr");tr.className="click";
    if(monPicked&&monPicked.id===m.id)tr.className="click sel";
    tr.innerHTML="<td>"+m.id+"</td><td>"+esc(m.name)+"</td><td>"+(m.lv!=null?m.lv:"")+"</td>";
    tr.onclick=function(){monPick(m)};tb.appendChild(tr)});
  mon$("mn-moncount").textContent="共 "+MONCAT.length+" 種"+(hit.length>400?"（顯示前 400）":"");
}
function monPick(m){monPicked=m;mon$("mn-picked").textContent="已選 "+esc(m.name)+"（no "+m.id+"）";monRenderCat()}
// ---- canvas：視圖 (k,cx,cz)，世界(x,z) ⇄ CSS 像素 ----
function monCv(){return mon$("mn-canvas")}
function monW2S(wx,wz,cw,ch){return [cw/2+(wx-MN.cx)*MN.k,ch/2-(wz-MN.cz)*MN.k]}
function monS2W(sx,sy,cw,ch){return [MN.cx+(sx-cw/2)/MN.k,MN.cz-(sy-ch/2)/MN.k]}
function monFit(){if(!MNB)return;var c=monCv(),cw=c.clientWidth||800,ch=c.clientHeight||420;
  MN.k=Math.max(0.005,Math.min(6,Math.min(cw/Math.max(1,MNB.maxX-MNB.minX),ch/Math.max(1,MNB.maxZ-MNB.minZ))*0.95));
  MN.cx=(MNB.minX+MNB.maxX)/2;MN.cz=(MNB.minZ+MNB.maxZ)/2;monFitDone=true;monDraw()}
function monZoom(f,px,py){var c=monCv(),cw=c.clientWidth||800,ch=c.clientHeight||420;
  px=px==null?cw/2:px;py=py==null?ch/2:py;
  var b=monS2W(px,py,cw,ch);MN.k=Math.max(0.005,Math.min(6,MN.k*f));var a=monS2W(px,py,cw,ch);
  MN.cx+=b[0]-a[0];MN.cz+=b[1]-a[1];monDraw()}
function monScene(){
  var sp=monSp();MNIMG=null;MNB=null;ROUTEPTS=[];monFitDone=false;
  mon$("mn-routepts").textContent="路線點 0";
  mon$("mn-space").value=sp||"";mon$("mn-snap-space").value=sp||"";
  api("/gm/api/scenemap",{space:sp}).then(function(r){
    if(r.map&&r.map.bounds)monSetBounds(r.map.bounds,"bounds 由 scenemap 提供"+(r.map.image?" · 底圖 "+(r.map.image.key||""):""));
    else monBoundsFallback(sp);
    if(monFitDone||!MNB)monDraw();else monFit();
  }).catch(function(e){monBoundsFallback(sp);monDraw();flash("scenemap?space 讀取失敗："+e,"err")});
}
function monSetBounds(b,note){MNB={minX:+b.minX,maxX:+b.maxX,minZ:+b.minZ,maxZ:+b.maxZ};mon$("mn-note").textContent=note||""}
function monBoundsFallback(sp){
  var s=MONSCENES.filter(function(x){return parseInt(x.space,10)===sp})[0];
  var key=s?(s.key||"").toLowerCase():"";
  if(MNIDX)monApplyIdx(key);
  else api("/gm/mapimg/index.json",{}).then(function(ix){
    MNIDX=(ix&&ix.images)?ix:null;monApplyIdx(key);
  }).catch(function(){monDefaultBounds("mapimg index.json 不可用")});
}
function monApplyIdx(key){
  var hit=null,ks=MNIDX?Object.keys(MNIDX.images):[];
  ks.forEach(function(k){if(!hit&&(key.indexOf(k)>=0||k.indexOf(key)>=0&&!!key))hit=k});
  if(hit){var im=MNIDX.images[hit],M=100/128;
    monSetBounds({minX:0,maxX:im.w*M,minZ:0,maxZ:im.h*M},
      "scenemap 未提供 bounds ⇒ mapimg index 推算（"+hit+" "+im.w+"×"+im.h+"px，128px=1chunk=100m；未含圖界偏移，座標僅供取點）");
    MNIMGKEY=hit;monPickLevel();
  } else monDefaultBounds(key?"場景 key 無法對應 mapimg":"");
}
function monDefaultBounds(extra){monSetBounds({minX:0,maxX:6000,minZ:0,maxZ:6000},
  "scenemap 未提供 bounds"+(extra?"（"+extra+"）":"")+" ⇒ 預設 6km 圖界，座標僅供取點")}
function monPickLevel(){
  if(!MNIDX||!MNIMGKEY||!MNB)return;
  var need=(MNB.maxX-MNB.minX)*MN.k,best=null;
  (MNIDX.images[MNIMGKEY].levels||[]).forEach(function(l){
    if(!best||(l.w>=need&&best.w<need)||(l.w>=need&&l.w<best.w)||(l.w<need&&l.w>best.w))best=l});
  if(!best||(MNIMG&&MNIMGKEY===MNIMG._key&&MNIMG._lvl===best.idx))return;
  var im=new Image();im.onload=function(){im._key=MNIMGKEY;im._lvl=best.idx;MNIMG=im;monDraw()};
  im.onerror=function(){mon$("mn-note").textContent+=" · 底圖載入失敗";};
  im.src="/gm/mapimg/"+best.file;
}
function monDraw(){
  var c=monCv();if(!c)return;var dpr=window.devicePixelRatio||1;
  var cw=c.clientWidth||800,ch=c.clientHeight||420;
  if(c.width!==Math.round(cw*dpr)){c.width=Math.round(cw*dpr);c.height=Math.round(ch*dpr)}
  var ctx=c.getContext("2d");ctx.setTransform(dpr,0,0,dpr,0,0);
  ctx.fillStyle="#0a0e14";ctx.fillRect(0,0,cw,ch);
  if(!MNB)return;
  var tl=monW2S(MNB.minX,MNB.maxZ,cw,ch),br=monW2S(MNB.maxX,MNB.minZ,cw,ch);
  if(MNIMG)ctx.drawImage(MNIMG,tl[0],tl[1],br[0]-tl[0],br[1]-tl[1]);
  else{ctx.fillStyle="#131a24";ctx.fillRect(tl[0],tl[1],br[0]-tl[0],br[1]-tl[1]);
    ctx.fillStyle="#8a919c";ctx.font="12px sans-serif";ctx.fillText("無底圖",tl[0]+8,tl[1]+18)}
  // 網格 + 公尺標籤
  var raw=(MNB.maxX-MNB.minX)/8,step=Math.pow(10,Math.floor(Math.log10(raw)));
  [2,5,10].some(function(m){if(step*m>=raw){step*=m;return true}return false});
  ctx.strokeStyle="#26303c";ctx.fillStyle="#5a6570";ctx.font="10px sans-serif";
  for(var gx=Math.ceil(MNB.minX/step)*step;gx<=MNB.maxX;gx+=step){
    var p=monW2S(gx,MNB.maxZ,cw,ch);ctx.beginPath();ctx.moveTo(p[0],tl[1]);ctx.lineTo(p[0],br[1]);ctx.stroke();
    ctx.fillText(Math.round(gx),p[0]+2,tl[1]+10)}
  for(var gz=Math.ceil(MNB.minZ/step)*step;gz<=MNB.maxZ;gz+=step){
    var p2=monW2S(MNB.minX,gz,cw,ch);ctx.beginPath();ctx.moveTo(tl[0],p2[1]);ctx.lineTo(br[0],p2[1]);ctx.stroke();
    ctx.fillText(Math.round(gz),tl[0]+2,p2[1]-2)}
  var sp=monSp();
  // 已生成怪（紅點）＋巡邏圈（虛線，圓心=生成點）
  if(mon$("mn-mark").checked!==false)SPAWNED.forEach(function(m){
    if(sp&&m.space!==sp)return;
    var pt=monW2S(m.x,m.z,cw,ch);if(pt[0]<-20||pt[1]<-20||pt[0]>cw+20||pt[1]>ch+20)return;
    if(m.patrol>0){var an=monW2S(m.anchorX||m.x,m.anchorZ||m.z,cw,ch);
      ctx.strokeStyle="#e05a5a88";ctx.setLineDash([4,4]);ctx.beginPath();
      ctx.arc(an[0],an[1],Math.max(2,m.patrol*MN.k),0,6.284);ctx.stroke();ctx.setLineDash([])}
    ctx.fillStyle="#e05a5a";ctx.beginPath();ctx.arc(pt[0],pt[1],4,0,6.284);ctx.fill();
    ctx.fillStyle="#d7dbe0";ctx.fillText(m.name||m.eid,pt[0]+5,pt[1]-4)});
  // 路線草稿（綠點＋序號）
  ROUTEPTS.forEach(function(p,i){var pt=monW2S(p.x,p.z,cw,ch);
    ctx.fillStyle="#3fbf7f";ctx.beginPath();ctx.arc(pt[0],pt[1],5,0,6.284);ctx.fill();
    ctx.fillStyle="#0a0e14";ctx.fillText(""+(i+1),pt[0]-2,pt[1]+3)});
  // 框選矩形
  if(mnRect){var r1=monW2S(mnRect.x1,mnRect.z1,cw,ch),r2=monW2S(mnRect.x2,mnRect.z2,cw,ch);
    ctx.strokeStyle="#4da3ff";ctx.setLineDash([6,4]);ctx.strokeRect(Math.min(r1[0],r2[0]),Math.min(r1[1],r2[1]),
      Math.abs(r2[0]-r1[0]),Math.abs(r2[1]-r1[1]));ctx.setLineDash([])}
}
function monMode(){mon$("mn-areabox").style.display=mon$("mn-mode").value==="area"?"":"none"}
// 滑鼠：拖拽平移／框選／點擊
(function(){
  var c=monCv();
  c.addEventListener("wheel",function(e){e.preventDefault();
    monZoom(e.deltaY<0?1.35:1/1.35,e.offsetX,e.offsetY)},{passive:false});
  c.addEventListener("mousedown",function(e){var cw=c.clientWidth,ch=c.clientHeight;
    var w=monS2W(e.offsetX,e.offsetY,cw,ch);
    if(mon$("mn-mode").value==="area")mnRect={x1:w[0],z1:w[1],x2:w[0],z2:w[1]};
    else mnDrag={sx:e.offsetX,sy:e.offsetY,cx:MN.cx,cz:MN.cz,moved:false}});
  var mnXY=[0,0];
  c.addEventListener("mousemove",function(e){var cw=c.clientWidth,ch=c.clientHeight;
    mnXY=[e.offsetX,e.offsetY];
    var w=monS2W(e.offsetX,e.offsetY,cw,ch);
    mon$("mn-cursor").textContent="光標："+w[0].toFixed(1)+", "+w[1].toFixed(1);
    if(mnRect){mnRect.x2=w[0];mnRect.z2=w[1];monDraw();return}
    if(mnDrag){var dx=e.offsetX-mnDrag.sx,dy=e.offsetY-mnDrag.sy;
      if(Math.abs(dx)+Math.abs(dy)>3)mnDrag.moved=true;
      MN.cx=mnDrag.cx-dx/MN.k;MN.cz=mnDrag.cz+dy/MN.k;monDraw()}});
  window.addEventListener("mouseup",function(){
    if(mnDrag&&!mnDrag.moved)monClick();
    mnDrag=null;
    if(mnRect){var r=mnRect;mnRect=null;
      if(Math.abs(r.x2-r.x1)>1&&Math.abs(r.z2-r.z1)>1)monAreaDone(r);else monDraw()}});
  c.addEventListener("mouseleave",function(){mnDrag=null});
})();
function monClick(xy){
  var c=monCv(),xy=xy||[0,0],w=monS2W(xy[0],xy[1],c.clientWidth,c.clientHeight),mode=mon$("mn-mode").value;
  if(mode==="pick"){mon$("mn-x").value=w[0].toFixed(1);mon$("mn-z").value=w[1].toFixed(1);
    if(!mon$("mn-space").value)mon$("mn-space").value=monSp()||"";}
  else if(mode==="spawn"){mon$("mn-x").value=w[0].toFixed(1);mon$("mn-z").value=w[1].toFixed(1);
    mon$("mn-space").value=monSp()||"";monSpawn()}
  else if(mode==="route"){ROUTEPTS.push({x:+w[0].toFixed(1),z:+w[1].toFixed(1)});
    mon$("mn-routepts").textContent="路線點 "+ROUTEPTS.length;monDraw()}
}
function monAreaDone(r){
  var f=mon$("f-area");f.elements.x1.value=r.x1.toFixed(1);f.elements.z1.value=r.z1.toFixed(1);
  f.elements.x2.value=r.x2.toFixed(1);f.elements.z2.value=r.z2.toFixed(1);
  if(mon$("mn-mode").value==="area")monSpawnArea();
}
// ---- 表單：spawn / spawn_area ----
function monSpawn(){
  var f=mon$("f-spawn"),p={no:fv(f,"no"),lv:fv(f,"lv")||"1",space:fv(f,"space"),
    x:fv(f,"x"),y:fv(f,"y"),z:fv(f,"z")};
  if(!p.no){flash("spawn：先填怪物編號 no（或在怪物目錄點選）","err");return}
  if(f.elements.persist.checked)p.persist="1";
  api("/gm/api/spawn",p).then(okerr).then(monLoadSpawned);
}
function monSpawnArea(){
  var f=mon$("f-area"),p={x1:fv(f,"x1"),z1:fv(f,"z1"),x2:fv(f,"x2"),z2:fv(f,"z2"),
    count:fv(f,"count")||"10",space:monSp()||"",minGap:mon$("mn-agap")?mon$("mn-agap").value:"5",
    no:monPicked?monPicked.id:""};
  if(f.elements.count&&mon$("mn-mode").value==="area")p.count=mon$("mn-acount").value;
  if(!p.no){flash("spawn_area：先在怪物目錄點選一隻怪","err");return}
  api("/gm/api/spawn_area",p).then(okerr).then(function(r){if(r&&r.ok)flash("spawn_area：成功 "+(r.spawned||0)+" 隻，失敗 "+(r.failed||0),"ok");monLoadSpawned()});
}
// ---- 已生成怪清單＋單隻／批量操作 ----
function monLoadSpawned(){api("/gm/api/spawned",{}).then(function(r){
  SPAWNED=r.spawned||[];monRenderSpawned();monDraw()})}
function monRenderSpawned(){
  var q=(mon$("mn-sq").value||"").trim().toLowerCase();
  var tb=document.querySelector("#mn-spawn tbody");tb.innerHTML="";
  var rows=SPAWNED.filter(function(m){if(!q)return true;
    return (""+m.name).toLowerCase().indexOf(q)>=0||(""+m.eid).indexOf(q)>=0||(""+m.space).indexOf(q)>=0});
  rows.forEach(function(m){var tr=document.createElement("tr");
    var rest=m.restWindow?(m.restFrom+"-"+m.restTo):"—";
    tr.innerHTML="<td><input type=checkbox "+(monSel[m.space+":"+m.eid]?"checked":"")+
      " onchange=\"monSel['"+m.space+":"+m.eid+"']=this.checked\"></td><td>"+m.eid+"</td><td>"+esc(m.name)+
      "</td><td>"+m.monsterNo+"</td><td>"+m.lv+"</td><td>"+m.space+"</td><td>"+
      (+m.x).toFixed(1)+","+(+m.z).toFixed(1)+"</td><td>"+(m.patrol||0)+"</td><td>"+rest+"</td><td>"+
      (m.persist?"<span class=\"badge ok\">永久</span>":"<span class=\"badge\">臨時</span>")+"</td><td>"+
      ((m.route&&m.route.length)||"")+"</td><td>"+
      "<button class=\"b\" onclick=\"monPatrol("+m.eid+","+m.space+")\">patrol</button> "+
      "<button class=\"b\" onclick=\"monRest("+m.eid+","+m.space+")\">rest</button> "+
      "<button class=\"b\" onclick=\"monRouteOf("+m.eid+","+m.space+")\">route</button> "+
      "<button class=\"b\" onclick=\"monPersist("+m.eid+","+m.space+","+(m.persist?"0":"1")+","+m.monsterNo+","+m.lv+")\">persist</button> "+
      "<button class=\"b d\" onclick=\"monDel("+m.eid+","+m.space+")\">del</button></td>";
    tb.appendChild(tr)});
  mon$("mn-spawncount").textContent="共 "+SPAWNED.length+" 隻"+(q?"（篩選後 "+rows.length+"）":"");
}
function monPatrol(eid,space){var cur=SPAWNED.filter(function(m){return m.eid===eid})[0];
  var ans=prompt("eid="+eid+" 巡邏半徑（公尺）：0=站樁",cur?cur.patrol:0);
  if(ans===null)return;var p=parseFloat(ans);if(isNaN(p)||p<0){flash("巡邏半徑要 ≥0","err");return}
  api("/gm/api/spawned/patrol",{eid:eid,patrol:p,space:space}).then(okerr).then(monLoadSpawned)}
function monRest(eid,space){var cur=SPAWNED.filter(function(m){return m.eid===eid})[0];
  var ans=prompt("eid="+eid+" 休息時段（遊戲內小時）：all=全天候；例 22-6",
    cur&&cur.restWindow?(cur.restFrom+"-"+cur.restTo):"all");
  if(ans===null)return;var s=ans.trim().toLowerCase(),p;
  if(s==="all"||s===""){p={eid:eid,from:0,to:0,space:space}}
  else{var mm=s.match(/^(\d{1,2})\s*[-~]\s*(\d{1,2})$/);
    if(!mm){flash("格式應為 22-6 或 all","err");return}
    p={eid:eid,from:mm[1],to:mm[2],space:space}}
  api("/gm/api/spawned/rest",p).then(okerr).then(monLoadSpawned)}
function monRouteOf(eid,space){mon$("f-route").elements.eid.value=eid;
  mon$("f-route").elements.space.value=space;flash("已填入 eid="+eid+"，點圖加路線點後按「應用路線」","ok")}
function monPersist(eid,space,v,no,lv){
  api("/gm/api/spawned/persist",{eid:eid,persist:v?"1":"0",space:space,no:no||"",lv:lv||""}).then(okerr).then(monLoadSpawned)}
function monDel(eid,space){if(!confirm("刪除 eid="+eid+"？同屏玩家會立刻看不到它。"))return;
  api("/gm/api/spawned/delete",{eid:eid,space:space}).then(okerr).then(monLoadSpawned)}
function monRoute(clear){
  var f=mon$("f-route"),p={eid:fv(f,"eid"),space:fv(f,"space")};
  if(!p.eid){flash("route：先在清單按 route 填入 eid","err");return}
  if(!clear)p.points=JSON.stringify(ROUTEPTS);
  api("/gm/api/spawned/route",p).then(okerr).then(function(){
    if(clear){ROUTEPTS=[];mon$("mn-routepts").textContent="路線點 0"}
    monLoadSpawned();monDraw()})}
function monSnapY(){var sp=mon$("mn-snap-space").value||monSp()||"";
  api("/gm/api/spawned/snap_y",{space:sp}).then(okerr).then(monLoadSpawned)}
function monBatch(){
  var act=mon$("f-batch").elements.action.value,items=[];
  SPAWNED.forEach(function(m){if(monSel[m.space+":"+m.eid])items.push({eid:m.eid,space:m.space})});
  if(!items.length){flash("batch：先勾選要批量操作的怪","err");return}
  api("/gm/api/spawned/batch",{action:act,items:JSON.stringify(items)}).then(okerr).then(function(){
    if(act==="del")items.forEach(function(it){delete monSel[it.space+":"+it.eid]});
    monLoadSpawned()})}
monMode();

// ---------- give 道具發放 ----------
function giveSend(){
  var f=document.querySelector("#pg-give form");var e=f.elements;
  api("/gm/api/give",{name:e.name.value,item:e.item.value,count:e.count.value||"1"}).then(function(r){
    document.getElementById("give-out").textContent=esc(r.msg||(r.ok?"ok":JSON.stringify(r)));
    okerr(r)});
}
function giveOnline(){api("/gm/api/online",{}).then(function(r){
  var d=document.getElementById("give-online");d.style.display="block";
  d.innerHTML=(r.chars||[]).length?("<table><tr><th>名稱</th><th>Lv</th><th>動作</th></tr>"+r.chars.map(function(c){
    return "<tr><td>"+esc(c.name)+"</td><td>"+c.level+"</td><td><button class='b' data-act='givepick' data-name='"+esc(c.name)+"'>選</button></td></tr>"}).join("")+"</table>"):"(無線上角色)"})}
// D2 (auditgmthird2): names may contain quotes; HTML decodes entities before it
// compiles inline handlers, so names must never ride in onclick JS strings —
// carry them in data-* attrs (esc is correct there) and delegate clicks.
document.getElementById("acc-t").addEventListener("click",function(e){var b=e.target.closest("button[data-acc]");if(!b)return;
  if(b.dataset.act==="acclock")accLock(b.dataset.acc,b.dataset.v);else accDeleteName(b.dataset.acc)});
document.getElementById("tl-t").addEventListener("click",function(e){var b=e.target.closest("button[data-tele]");if(b)teleDel(b.dataset.tele)});
document.getElementById("give-online").addEventListener("click",function(e){var b=e.target.closest("button[data-name]");if(b)document.querySelector("#pg-give form").elements.name.value=b.dataset.name});

// ---------- notice 公告 ----------
function noticeSend(){
  var e=document.querySelector("#pg-notice form").elements;
  api("/gm/api/notice",{msg:e.msg.value}).then(function(r){
    document.getElementById("notice-out").textContent=esc(r.msg||(r.ok?"ok":JSON.stringify(r)));
    okerr(r)});
}

// ---------- rate 倍率 ----------
function rateShow(r){
  document.getElementById("rate-out").innerHTML="<table><tr><th>exp</th><th>drop</th><th>atk</th><th>hp</th><th>dodge</th><th>cha_atk</th></tr><tr><td>"+r.exp+"</td><td>"+r.drop+"</td><td>"+r.atk+"</td><td>"+r.hp+"</td><td>"+r.dodge+"</td><td>"+r.chaAtk+"</td></tr></table>";
}
function rateLoad(){api("/gm/api/ratemul",{}).then(function(r){
  if(!r||!r.ok){flash((r&&r.error)||"ratemul read failed","err");return}
  rateShow(r);var f=document.querySelector("#pg-rate form:nth-of-type(2)").elements;
  f.exp.value=r.exp;f.drop.value=r.drop;f.atk.value=r.atk;f.hp.value=r.hp;f.dodge.value=r.dodge;f.cha_atk.value=r.chaAtk})}
function rateSet(){
  var f=document.querySelector("#pg-rate form:nth-of-type(2)"),p={};
  ["exp","drop","atk","hp","dodge","charAtk"].forEach(function(k){var v=f.elements[k].value.trim();if(v)p[k]=v});
  if(!Object.keys(p).length){flash("rate：沒有要設定的倍率","err");return}
  apiPost("/gm/api/ratemul",p).then(function(r){
    if(!r||!r.ok){okerr(r);return}
    rateShow(r);flash("ratemul updated","ok")});
}

// ---------- act 激活碼 ----------
function actLoad(){api("/gm/api/actcode",{}).then(function(r){
  var cs=r.actcodes||[],tb=document.getElementById("act-out");
  tb.innerHTML=cs.length?("<table><tr><th>code</th><th>batch</th><th>free</th></tr>"+cs.map(function(c){
    return "<tr><td>"+esc(c.code)+"</td><td>"+esc(c.batch)+"</td><td>"+(c.free?"<span class='badge ok'>free</span>":"<span class='badge err'>used</span>")+"</td></tr>"}).join("")+"</table>"):("<span class='dim small'>無激活碼（r.ok="+(r&&r.ok)+"）</span>")})}
function actGrant(){
  var e=document.querySelector("#pg-act form:nth-of-type(2)").elements;
  apiPost("/gm/api/actcode/grant",{account:e.name.value}).then(okerr).then(actLoad);
}

// ---------- kick 強下線 ----------
function kickSend(){
  var e=document.querySelector("#pg-kick form").elements;
  var p={};if(e.name.value)p.name=e.name.value;
  api("/gm/api/kick",p).then(function(r){
    document.getElementById("kick-out").textContent=r&&r.ok?("kicked "+r.kicked+"： "+(r.rows||[]).map(function(x){return x.name||x.Name||JSON.stringify(x)}).join(", ")):"";
    okerr(r)});
}

// ---------- bot 模擬玩家 ----------
function botLoad(){api("/gm/api/bots",{}).then(function(r){
  var bs=r.bots||[],tb=document.getElementById("bot-out");
  tb.innerHTML="<h3>bots "+(r.count!=null?r.count:bs.length)+"</h3>"+(bs.length?("<table><tr><th>name</th><th>lv</th><th>school</th><th>space</th></tr>"+bs.map(function(b){
    return "<tr><td>"+esc(b.name||b.Name)+"</td><td>"+(b.lv||b.level||b.Lv||"")+"</td><td>"+esc(b.schoolName||b.school||b.School||"")+"</td><td>"+(b.space!=null?b.space:(b.Space!=null?b.Space:""))+"</td></tr>"}).join("")+"</table>"):("<span class='dim small'>無 bot（ok="+(r&&r.ok)+"）</span>"))})}
function botSpawn(){
  var e=document.querySelector("#pg-bot form:nth-of-type(2)").elements;
  api("/gm/api/bot/spawn",{name:e.name.value,lv:e.lv.value,school:e.school.value}).then(okerr).then(botLoad);
}
function botClear(){apiPost("/gm/api/bot/clear",{}).then(okerr).then(botLoad)}

// ---------- npc 外觀 ----------
function npcLoad(){api("/gm/api/npcs",{}).then(function(r){
  var ns=r.npcs||[],tb=document.getElementById("npc-out");
  tb.innerHTML=ns.length?("<table><tr><th>placeId</th><th>roleName</th><th>map</th><th>place</th><th>model</th><th>typeNo</th><th>dir</th><th>live</th><th>動作</th></tr>"+ns.map(function(n){
    return "<tr><td>"+n.placeId+"</td><td>"+esc(n.roleName)+"</td><td>"+esc(n.map||n.spaceName||"")+"</td><td>"+esc(n.place||"")+"</td><td>"+n.model+"</td><td>"+n.typeNo+"</td><td>"+n.dirDeg+"</td><td>"+(n.live||0)+"</td><td><button class='b' onclick='npcPick("+n.placeId+","+n.model+","+n.typeNo+","+n.dirDeg+")'>選</button>"+(n.overridden?" <span class='badge warn'>ovr</span>":"")+"</td></tr>"}).join("")+"</table>"):("<span class='dim small'>無 NPC（ok="+(r&&r.ok)+"）</span>")})}
function npcPick(pid,model,typeNo,dir){
  var f=document.querySelector("#pg-npc form:nth-of-type(2)"),e=f.elements;
  e.placeId.value=pid;e.model.value=model;e.typeNo.value=typeNo;e.dir.value=dir;
}
function npcModels(){api("/gm/api/npc/models",{}).then(function(r){
  var ms=r.models||[],d=document.getElementById("npc-models-out");
  d.innerHTML=ms.length?("模型目錄 "+ms.length+"：<table><tr><th>model</th><th>typeNo</th><th>table</th><th>source</th><th>NPC 數</th></tr>"+ms.map(function(m){
    return "<tr><td>"+m.model+"</td><td>"+m.typeNo+"</td><td>"+esc(m.modelTable)+"</td><td>"+esc(m.modelSource)+"</td><td>"+m.count+"</td></tr>"}).join("")+"</table>"):("<span class='dim small'>無模型目錄（ok="+(r&&r.ok)+"）</span>")})}
function npcApply(){
  var f=document.querySelector("#pg-npc form:nth-of-type(2)"),p={};
  ["placeId","model","typeNo","dir","x","y","z","entityType"].forEach(function(k){var v=f.elements[k].value.trim();if(v)p[k]=v});
  if(!p.placeId){flash("npc：placeId 必填","err");return}
  apiPost("/gm/api/npc/apply",p).then(okerr).then(npcLoad);
}
function npcClear(){
  var f=document.querySelector("#pg-npc form:nth-of-type(2)");
  var pid=f.elements.placeId.value.trim();
  if(!pid){flash("npc：先填 placeId 再清 override","err");return}
  apiPost("/gm/api/npc/apply",{placeId:pid,clear:"1"}).then(okerr).then(npcLoad);
}

// srvinfo
api("/healthz",{}).then(function(){document.getElementById("srvinfo").textContent=location.host}).catch(function(){document.getElementById("srvinfo").textContent=location.host});
</script>
</body></html>`