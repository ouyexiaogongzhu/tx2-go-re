# -*- coding: utf-8 -*-
# w2_capture.py — T2 Step 3 world-scene driver (schtasks /it, session 1).
# run9-derived harness: launch -> login v/v -> charlist -> MARKER -> wait GO ->
# world entry -> MARKER -> 60s movement -> DONE. Markers feed capture-joiner.
import io, json, os, sys, time
import numpy as np

sys.stdout = io.TextIOWrapper(sys.stdout.buffer, encoding="utf-8", errors="replace")
OUT = r"C:\tools\w2"
os.makedirs(OUT, exist_ok=True)
RUN = open(os.path.join(OUT, "run.txt")).read().strip()
RESULT = os.path.join(OUT, "result_run%s.txt" % RUN)
MARKERS = os.path.join(OUT, "markers_run%s.json" % RUN)
GO = os.path.join(OUT, "GO")
USER, PASS = "v", "v"
T0 = time.time()
actions = []  # [{action, t_ms}]


def mark(action):
    actions.append({"action": action, "t_ms": int((time.time() - T0) * 1000)})
    with open(MARKERS, "w") as f:
        json.dump({"run": RUN, "t0_epoch": int(T0), "actions": actions}, f, indent=1)


def flush(state):
    with open(RESULT, "w", encoding="utf-8") as f:
        for k, v in state.items():
            f.write("%s => %s\n" % (k, json.dumps(v, ensure_ascii=False)))
        f.write("markers => %s\n" % json.dumps(actions))
        f.write("t=%.1fs\nRUN%s-DONE\n" % (time.time() - T0, RUN))


def rect():
    import win32gui
    r = [0, 0, 0, 0]

    def cb(h, _):
        t = win32gui.GetWindowText(h)
        if "天下" in t and win32gui.IsWindowVisible(h):
            r[:] = win32gui.GetWindowRect(h)
    win32gui.EnumWindows(cb, None)
    return r if r[2] > r[0] else [400, 250, 840, 560]


from rapidocr_onnxruntime import RapidOCR
OCR = RapidOCR()


def grab_ocr():
    import mss
    L, T, R, B = rect()
    with mss.mss() as s:
        raw = s.grab({"left": L, "top": T, "width": R - L, "height": B - T})
    img = np.asarray(raw)[:, :, :3][:, :, ::-1]
    res, _ = OCR(img)
    return [(r[1], L + int((r[0][0][0] + r[0][2][0]) / 2), T + int((r[0][0][1] + r[0][2][1]) / 2)) for r in (res or [])]


def find(kws, boxes, exact=False):
    for k in kws:
        for t, x, y in boxes:
            if (t.strip() == k) if exact else (k in t):
                return (t, x, y)
    return None


def click(x, y):
    import pydirectinput
    pydirectinput.FAILSAFE = False
    pydirectinput.moveTo(x, y, duration=0.15)
    pydirectinput.click(x, y)


state = {"run": RUN}
LOGINW = ["帐号", "帳號", "账号", "密码", "密碼"]
SLOT = ["角色创建", "創建角色"]
NAMEW = ["名字", "昵称", "姓名", "名称", "角色名"]
WORLDW = ["背包", "任务", "任務", "聊天", "地图", "地圖", "技能"]
import pydirectinput
pydirectinput.FAILSAFE = False

import subprocess
subprocess.run("taskkill /f /im tw2.exe", shell=True, capture_output=True)
time.sleep(2)
subprocess.Popen(r"C:\game\tw2.exe", cwd=r"C:\game")
time.sleep(20)
mark("launch")

# phase A: ENTER fast-forward to login screen
seq = []
state_a = None
for i in range(6):
    pydirectinput.press("enter")
    seq.append(("enter", i))
    time.sleep(2.0)
    b = grab_ocr()
    if find(LOGINW, b):
        state_a = "login"
        break
    if find(SLOT, b, exact=True):
        state_a = "charlist"
        break
if state_a is None:
    for i in range(10):
        b = grab_ocr()
        if find(LOGINW, b):
            state_a = "login"
            break
        if find(SLOT, b, exact=True):
            state_a = "charlist"
            break
        hit = find(["接受", "确定", "确认"], b)
        if hit:
            click(hit[1], hit[2]); seq.append(("acc", hit[0])); time.sleep(1.5); continue
        hit = find(["进入游戏"], b)
        if hit:
            click(hit[1], hit[2]); seq.append(("menu",)); time.sleep(2.5); continue
        pydirectinput.press("enter"); seq.append(("enter2", i)); time.sleep(2)
mark("login_screen")
state["phaseA"] = seq
state["stateA"] = state_a
flush(state)

# phase B: type v/v
if state_a == "login":
    b = grab_ocr()
    acct = find(["帐号", "帳號", "账号"], b)
    if acct:
        click(acct[1], acct[2] + 30)
    else:
        click(640, 420)
    time.sleep(0.8)
    pydirectinput.typewrite(USER, interval=0.05); time.sleep(0.8)
    pydirectinput.press("tab"); time.sleep(0.8)
    pydirectinput.typewrite(PASS, interval=0.05); time.sleep(0.8)
    pydirectinput.press("enter"); time.sleep(8)
    mark("login_typed")
    state_a = None

# drive to charlist
at_charlist = state_a == "charlist"
deadline = time.time() + 60
while not at_charlist and time.time() < deadline:
    b = grab_ocr()
    if find(SLOT, b, exact=True):
        at_charlist = True
        break
    hit = find(["接受", "确定", "确认"], b)
    if hit:
        click(hit[1], hit[2]); time.sleep(1.5); continue
    time.sleep(1.2)
if not at_charlist:
    mark("stuck_before_charlist")
    state["at_charlist"] = False
    flush(state)
    sys.exit(1)
mark("charlist")
state["at_charlist"] = True
flush(state)

# ---- HARD GATE: wait for GO (frida probe attached by the orchestrator) ----
state["waiting_go"] = True
flush(state)
for _ in range(600):  # up to 10 min
    if os.path.exists(GO):
        break
    time.sleep(1.0)
else:
    mark("go_timeout")
    state["go"] = False
    flush(state)
    sys.exit(2)
os.remove(GO)
mark("go")

# phase C: create char if the charlist has only empty slots
created = True
b = grab_ocr()
slots = sorted([bx for bx in b if bx[0].strip() in SLOT], key=lambda z: z[2])
state["slots_n"] = len(slots)
if slots:
    created = False
    click(slots[0][1], slots[0][2]); time.sleep(5)
    name_typed = False
    deadline = time.time() + 120
    while time.time() < deadline:
        b = grab_ocr()
        occ = [bx for bx in b if bx[0].strip() not in SLOT and bx[1] > 800 and 150 < bx[2] < 560 and len(bx[0].strip()) >= 2]
        if occ:
            created = True
            break
        nm = find(NAMEW, b)
        if nm and not name_typed:
            click(nm[1], nm[2] + 30); time.sleep(0.6)
            pydirectinput.typewrite("v", interval=0.05)
            name_typed = True; time.sleep(1); continue
        acc = find(["创建角色", "確認", "确认", "确定"], b)
        if acc and acc[0].strip() not in ("返回", "取消", "退出游戏"):
            click(acc[1], acc[2]); time.sleep(4); continue
        time.sleep(2)
    mark("create_done" if created else "create_failed")
state["created"] = created
flush(state)

# phase D: select char -> enter world
entered = False
if created:
    deadline = time.time() + 180
    while time.time() < deadline:
        b = grab_ocr()
        hit = find(["接受", "确定", "确认", "进入游戏", "進入遊戲"], b)
        if hit and hit[0].strip() != "退出游戏":
            click(hit[1], hit[2]); time.sleep(3); continue
        w = find(WORLDW, b)
        if w:
            entered = True
            break
        time.sleep(2)
mark("world" if entered else "world_failed")
state["entered_world"] = entered
flush(state)

# world capture window: 60s gentle movement (no Enter — it opens chat)
if entered:
    time.sleep(5)
    deadline = time.time() + 60
    keys = ["down", "down", "up", "up", "left", "left", "right", "right"]
    while time.time() < deadline:
        for k in keys[:4]:
            if time.time() >= deadline:
                break
            pydirectinput.press(k)
            time.sleep(1.0)
    mark("world_end")
    flush(state)

state["done"] = True
flush(state)
