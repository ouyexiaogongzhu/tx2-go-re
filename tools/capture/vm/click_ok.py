# click_ok.py — click 确定 on the charlist to enter the world (T2 capture drive).
# why: probe must be attached before world entry; this script only minimizes
# consoles (client must be topmost for the click to land) and clicks once.
import ctypes
import time

import pydirectinput

pydirectinput.FAILSAFE = False
user32 = ctypes.windll.user32
WNDENUMPROC = ctypes.WINFUNCTYPE(ctypes.c_int, ctypes.c_void_p, ctypes.c_void_p)


def minimize_others():
    def cb(h, _):
        if not user32.IsWindowVisible(h):
            return 1
        n = user32.GetWindowTextLengthW(h)
        if not n:
            return 1
        b = ctypes.create_unicode_buffer(n + 1)
        user32.GetWindowTextW(h, b, n + 1)
        if b.value.startswith("天下"):
            return 1
        cls = ctypes.create_unicode_buffer(256)
        user32.GetClassNameW(h, cls, 256)
        if cls.value in ("Progman", "WorkerW", "Shell_TrayWnd"):
            return 1
        user32.ShowWindow(h, 6)  # SW_MINIMIZE
        return 1
    user32.EnumWindows(WNDENUMPROC(cb), 0)


minimize_others()
time.sleep(1.5)
pydirectinput.moveTo(1030, 748, duration=0.2)
pydirectinput.click(1030, 748)
print("clicked")
