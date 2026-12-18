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
<label class="f">con <input name="str" name="con" type="number" style="width:60px" oninput="modPreview()"></label>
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

</main>
<div id="msg"></div>
<script>
"use strict";
var PAGES=[["online","Online 線上"],["accounts","Accounts 帳號"],["chars","Characters 角色"],["tele","Teleport 傳送"],["modify","Modify 改屬"],["skills","Skills 技能"],["dak","Dak 拍賣"],["item","Item-attr 裝備"],["server","Server 伺服器"]];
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
function flash(m,cls){var e=document.getElementById("msg");e.textContent=m;e.className=cls||"ok";clearTimeout(e._t);e._t=setTimeout(function(){e.className=""},4200)}
function okerr(r){if(r&&r.ok){flash(r.msg||"ok","ok")}else{flash((r&&(r.msg||r.error))||JSON.stringify(r),"err")}return r}
function esc(s){return String(s==null?"":s).replace(/[&<>"]/g,function(c){return{"&":"&amp;","<":"&lt;",">":"&gt;",'"':"&quot;"}[c]})}
function gv(form,name){var f=document.forms[name]||document.getElementById(name);return f?(f.elements[name]?f.elements[name].value.trim():""):""}
function fv(form,name){var f=(typeof form==="string")?(document.forms[form]||document.getElementById(form)):form;return f&&f.elements[name]?f.elements[name].value.trim():""}
// nav
var nav=document.getElementById("nav");
PAGES.forEach(function(p,i){var b=document.createElement("button");b.textContent=p[1];b.dataset.pg=p[0];b.onclick=function(){show(p[0])};nav.appendChild(b)});
function show(pg){document.querySelectorAll("nav button").forEach(function(b){b.classList.toggle("on",b.dataset.pg===pg)});document.querySelectorAll("main section").forEach(function(s){s.classList.toggle("on",s.id==="pg-"+pg)});location.hash=pg;
  if(pg==="online")loadOnline();if(pg==="accounts")loadAccounts();if(pg==="tele")loadTele();if(pg==="skills")loadSkillCat();if(pg==="dak")loadDak();if(pg==="server")loadAudit();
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
    "<td><button class='b' onclick=\"accLock('"+esc(a.account)+"',"+(a.locked?"0":"1")+")\">"+(a.locked?"unlock":"lock")+"</button> "+
    "<button class='b d' onclick=\"accDeleteName('"+esc(a.account)+"')\">delete</button></td>";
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
      "<td><button class='b d' onclick=\"teleDel('"+esc(p.name)+"')\">del</button></td>";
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
// srvinfo
api("/healthz",{}).then(function(){document.getElementById("srvinfo").textContent=location.host}).catch(function(){document.getElementById("srvinfo").textContent=location.host});
</script>
</body></html>`