"""窗口管理器集成：让浏览器"用时可见、平时隐身"，且从不抢焦点。

核心保证：**发送消息完全走 CDP，不需要浏览器窗口被激活/聚焦/可见**。
窗口管理只是体验优化（不弹窗、不抢焦点、不占任务栏）。

- Hyprland（0.55+ Lua 与旧版 hyprlang 均支持）：
  启动前注册窗口规则，让浏览器窗口直接开在隐藏的 special:aichat 工作区，
  并禁用初始焦点（no_initial_focus）——窗口压根不露面、不抢焦点；
  /open 时把窗口拉回当前工作区并聚焦，/hide 时放回 special 工作区
- Sway/i3：scratchpad，同一思路
- X11：窗口移出屏幕（-32000），需要时移回并置前
- 其他环境：不做窗口管理（消息收发依然不依赖焦点）
"""

import json
import os
import shutil
import subprocess
import time

from . import config

WM_CLASS = "aichat-browser"      # Chrome --class 设置的 WM_CLASS / Wayland app_id
SPECIAL_WS = "special:aichat"    # 隐藏停放用的命名特殊工作区


def _run(cmd: list, timeout: float = 5.0) -> tuple:
    try:
        p = subprocess.run(cmd, capture_output=True, text=True, timeout=timeout)
        return p.returncode, (p.stdout or "") + (p.stderr or "")
    except Exception as e:
        return 1, str(e)


def _is_descendant(pid: int, ancestor: int) -> bool:
    """pid 是否为 ancestor 的后代（含自身）。"""
    seen = set()
    while pid and pid not in seen:
        if pid == ancestor:
            return True
        seen.add(pid)
        try:
            with open(f"/proc/{pid}/stat", "rb") as f:
                raw = f.read().decode("utf-8", "ignore")
            pid = int(raw.rsplit(")", 1)[1].split()[1])
        except Exception:
            return False
    return False


class Wm:
    """窗口管理器后端基类（无特殊支持时的空实现）。"""

    name = "generic"

    def before_launch(self):
        """浏览器启动前的准备（注册规则等）。"""

    def after_launch(self, pid: int):
        """浏览器窗口出现后的处理（停放等）。"""

    def find_window(self, pid: int):
        """返回窗口句柄（地址/id），找不到返回 None。"""
        return None

    def get_active(self):
        """当前获焦窗口句柄。"""
        return None

    def focus(self, handle):
        """把焦点交还给指定窗口。"""

    def show(self, pid: int):
        self.move_visible(pid)
        self.focus(self.find_window(pid))

    def move_visible(self, pid: int):
        """把窗口移到当前工作区（follow=false，不抢焦点），让页面渲染可见。

        流式渲染依赖 visibilityState=visible：窗口/标签 hidden 时
        rAF 被挂起，回复文本不会写进 DOM——收发期间必须可见。
        """

    def hide(self, pid: int):
        """把窗口收起来（不销毁、不影响收发消息）。"""


class Hyprland(Wm):
    name = "hyprland"

    def __init__(self):
        # 0.55+ 用 Lua（hyprctl eval），旧版用 hyprlang（keyword + dispatch）
        _, out = _run(["hyprctl", "eval", "return 1"])
        self.lua = out.strip() == "ok"

    def _eval(self, lua: str) -> bool:
        _, out = _run(["hyprctl", "eval", lua])
        return out.strip() == "ok"

    def _dispatch(self, lua: str, legacy: list) -> bool:
        # 注意：窗口类 dispatcher 必须走 hyprctl dispatch（内部包成 hl.dispatch(...)）；
        # 用 hyprctl eval 直接调 hl.dsp.window.move 会"ok"但静默无效
        if self.lua:
            _, out = _run(["hyprctl", "dispatch", lua])
            return "ok" in out.lower() and "error" not in out.lower()
        _, out = _run(["hyprctl", "dispatch"] + legacy)
        return "ok" in out.lower() and "error" not in out.lower()

    def _clients(self) -> list:
        _, out = _run(["hyprctl", "-j", "clients"])
        try:
            return json.loads(out)
        except Exception:
            return []

    def _special_visible(self) -> bool:
        _, out = _run(["hyprctl", "-j", "monitors"])
        try:
            monitors = json.loads(out)
        except Exception:
            return False
        for m in monitors:
            if (m.get("specialWorkspace") or {}).get("name") == SPECIAL_WS:
                return True
        return False

    def _toggle_special(self, show: bool):
        """确保 special:aichat 处于显示/隐藏状态。"""
        if self._special_visible() == show:
            return
        self._dispatch(
            'hl.dsp.workspace.toggle_special("aichat")',
            ["togglespecialworkspace", "aichat"],
        )

    def find_window(self, pid: int):
        """pid（含后代进程）精确优先；class 匹配仅作兜底——
        多个 aichat 实例并存时仅按 class 会认错别的实例的窗口。"""
        clients = self._clients()
        for c in clients:
            if _is_descendant(int(c.get("pid") or 0), pid):
                return c.get("address")
        if not pid:
            for c in clients:
                if (c.get("class") or "").lower() == WM_CLASS:
                    return c.get("address")
        return None

    def get_active(self):
        _, out = _run(["hyprctl", "-j", "activewindow"])
        try:
            return json.loads(out).get("address")
        except Exception:
            return None

    def focus(self, handle):
        if handle:
            self._dispatch(
                f'hl.dsp.focus({{ window = "address:{handle}" }})',
                ["focuswindow", f"address:{handle}"],
            )

    def before_launch(self):
        # 若上次运行把 special:aichat 留在显示状态，先藏起来，
        # 否则新窗口会开在可见处，就有抢焦点的可能
        if config.park_enabled():
            self._toggle_special(False)
        if config.park_enabled():
            effect = f'workspace = "{SPECIAL_WS} silent", no_initial_focus = true'
            legacy_rule = f"workspace {SPECIAL_WS} silent, class:^({WM_CLASS})$"
        else:
            effect = "no_initial_focus = true"
            legacy_rule = f"noinitialfocus, class:^({WM_CLASS})$"
        if self.lua:
            self._eval(
                'hl.window_rule({ name = "aichat-park", match = { class = "^'
                + WM_CLASS
                + '$" }, '
                + effect
                + " })"
            )
        else:
            _run(["hyprctl", "keyword", "windowrulev2", legacy_rule])
            if config.park_enabled():
                _run(
                    ["hyprctl", "keyword", "windowrulev2",
                     f"noinitialfocus, class:^({WM_CLASS})$"]
                )

    def after_launch(self, pid: int):
        if not config.park_enabled():
            return
        addr = self._wait_window(pid)
        if addr:
            self.hide(pid)

    def _wait_window(self, pid: int, timeout: float = 8.0):
        import time

        deadline = time.time() + timeout
        while time.time() < deadline:
            addr = self.find_window(pid)
            if addr:
                return addr
            time.sleep(0.4)
        return None

    def hide(self, pid: int):
        addr = self.find_window(pid)
        if not addr:
            return
        self._dispatch(
            f'hl.dsp.window.move({{ workspace = "{SPECIAL_WS}", '
            f'window = "address:{addr}", follow = false }})',
            ["movetoworkspacesilent", f"{SPECIAL_WS},address:{addr}"],
        )
        self._toggle_special(False)

    def move_visible(self, pid: int, follow: bool = False):
        addr = self.find_window(pid)
        if not addr:
            return
        _, out = _run(["hyprctl", "-j", "activeworkspace"])
        try:
            ws = json.loads(out)
        except Exception:
            ws = {}
        name = ws.get("name") or ""
        target = name if name.startswith("special:") else ws.get("id") or 1
        target_lua = f'"{target}"' if isinstance(target, str) else str(target)
        self._dispatch(
            f"hl.dsp.window.move({{ workspace = {target_lua}, "
            f'window = "address:{addr}", follow = {"true" if follow else "false"} }})',
            ["movetoworkspacesilent", f"{target},address:{addr}"],
        )

    def show(self, pid: int):
        # follow=true 的 move 自带跟焦（比单独 focus dispatcher 可靠）
        for _ in range(5):
            self.move_visible(pid, follow=True)
            addr = self.find_window(pid)
            if addr and self.get_active() == addr:
                return
            self.focus(addr)
            time.sleep(0.3)


class Sway(Wm):
    name = "sway"

    def _tree(self):
        _, out = _run(["swaymsg", "-t", "get_tree"])
        try:
            return json.loads(out)
        except Exception:
            return None

    def find_window(self, pid: int):
        def walk(node):
            if pid and _is_descendant(int(node.get("pid") or 0), pid):
                return node.get("id")
            app_id = node.get("app_id") or ""
            if not pid and app_id == WM_CLASS:
                return node.get("id")
            for ch in node.get("nodes") or []:
                found = walk(ch)
                if found:
                    return found
            return None

        tree = self._tree()
        return walk(tree) if tree else None

    def get_active(self):
        def walk(node):
            if node.get("focused"):
                return node.get("id")
            for ch in node.get("nodes") or []:
                found = walk(ch)
                if found:
                    return found
            return None

        tree = self._tree()
        return walk(tree) if tree else None

    def focus(self, handle):
        if handle:
            _run(["swaymsg", f"[con_id={handle}] focus"])

    def after_launch(self, pid: int):
        self.hide(pid)

    def hide(self, pid: int):
        wid = self.find_window(pid)
        if wid:
            _run(["swaymsg", f"[con_id={wid}] move to scratchpad"])

    def move_visible(self, pid: int):
        wid = self.find_window(pid)
        if wid:
            _run(["swaymsg", f"[con_id={wid}] scratchpad show"])

    def show(self, pid: int):
        self.move_visible(pid)


def detect() -> Wm:
    """根据环境选择窗口管理器后端。"""
    if config.is_x11():
        return Wm()  # X11 由 browser.py 用 CDP 移动窗口
    if os.environ.get("HYPRLAND_INSTANCE_SIGNATURE") and shutil.which("hyprctl"):
        return Hyprland()
    if os.environ.get("SWAYSOCK") and shutil.which("swaymsg"):
        return Sway()
    return Wm()
