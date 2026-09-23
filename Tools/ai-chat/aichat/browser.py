"""浏览器生命周期：启动、模式选择、标签页管理、窗口显示/隐藏。

两种模式：
- headless：无窗口（--headless=new + 正常 UA，防 Cloudflare 误判）
- window：真实窗口（Hyprland 下直接开在隐藏 special 工作区，不弹窗、不抢焦点）

模式只升级不降级（headless → window），且升级后本次运行内不再切换，
避免对话中途反复重启浏览器导致"中间断开"。
无论哪种模式，收发消息全部走 CDP，**不需要窗口被激活或聚焦**。
"""

import contextlib
import json
import os
import re
import shutil
import signal
import subprocess
import time
import urllib.parse
import urllib.request

from . import config
from . import wm as wm_mod
from .cdp import CdpConnection, CdpError, Tab

_BIN_CANDIDATES = [
    "google-chrome-stable",
    "google-chrome",
    "chromium",
    "chromium-browser",
    "microsoft-edge",
    "brave-browser",
]

WM_CLASS = wm_mod.WM_CLASS


class Browser:
    def __init__(self):
        self.conn = None
        self.port = None
        self.pid = None
        self.mode = None          # 当前浏览器实际模式: headless / window
        self._floor = "headless"  # 本次运行的模式下限（只升不降）
        self._tabs = {}
        self._user_shown = False  # 用户是否主动 /open 显示了窗口
        self.wm = wm_mod.detect()

    # ---------- 模式 ----------

    def desired_mode(self, site: dict = None) -> str:
        pref = config.mode_pref()
        if pref == "window" or self._floor == "window":
            return "window"
        if pref == "headless":
            return "headless"
        if site and not site.get("headless_ok", True):
            return "window"
        return "headless"

    def force_window(self):
        """升级到真实窗口模式（无头模式不够用时由 CLI 调用）。"""
        self._floor = "window"
        if self.mode == "headless":
            self._restart("window")

    # ---------- 进程与端口 ----------

    def _running_on(self, port: int) -> bool:
        try:
            with urllib.request.urlopen(
                f"http://127.0.0.1:{port}/json/version", timeout=2
            ) as r:
                json.loads(r.read())
            return True
        except Exception:
            return False

    def _pid_alive(self, pid) -> bool:
        if not pid:
            return False
        try:
            os.kill(int(pid), 0)
            return True
        except (OSError, ValueError):
            return False

    def _pid_mode(self, pid: int) -> str:
        try:
            with open(f"/proc/{pid}/cmdline", "rb") as f:
                raw = f.read()
            return "headless" if b"--headless" in raw else "window"
        except OSError:
            return "unknown"

    def _find_binary(self) -> str:
        env = os.environ.get("CHROME_BIN")
        if env and os.path.isfile(env):
            return env
        for name in _BIN_CANDIDATES:
            path = shutil.which(name)
            if path:
                return path
        raise CdpError("未找到 Chrome/Chromium，请安装或设置 CHROME_BIN")

    def _chrome_version(self, binary: str) -> str:
        try:
            out = subprocess.check_output([binary, "--version"], text=True, timeout=5)
            m = re.search(r"(\d+\.\d+\.\d+\.\d+)", out)
            if m:
                return m.group(1)
        except Exception:
            pass
        return "152.0.7977.64"

    def _launch(self, port: int, mode: str) -> int:
        binary = self._find_binary()
        args = [
            binary,
            f"--remote-debugging-port={port}",
            f"--user-data-dir={config.profile_dir()}",
            "--remote-allow-origins=*",
            "--no-first-run",
            "--no-default-browser-check",
            "--disable-session-crashed-bubble",
            "--disable-features=Translate,MediaRouter",
            f"--class={WM_CLASS}",
            "about:blank",
        ]
        if mode == "headless":
            ver = self._chrome_version(binary)
            args.insert(1, "--headless=new")
            args.insert(
                2,
                "--user-agent=Mozilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 "
                f"(KHTML, like Gecko) Chrome/{ver} Safari/537.36",
            )
        elif config.is_x11() and config.park_enabled():
            args.insert(1, "--window-position=-32000,-32000")
            args.insert(2, "--window-size=1280,800")

        self.wm.before_launch()
        log_fd = os.open(
            config.base_dir() / "chrome.log", os.O_WRONLY | os.O_CREAT | os.O_APPEND
        )
        proc = subprocess.Popen(
            args,
            stdout=log_fd,
            stderr=log_fd,
            stdin=subprocess.DEVNULL,
            start_new_session=True,
        )
        os.close(log_fd)
        deadline = time.time() + 30
        while time.time() < deadline:
            if self._running_on(port):
                if mode == "window":
                    self.wm.after_launch(proc.pid)
                return proc.pid
            if proc.poll() is not None:
                break
            time.sleep(0.3)
        raise CdpError("Chrome 启动失败（调试端口未就绪）")

    def _terminate(self, pid):
        try:
            os.kill(int(pid), signal.SIGTERM)
        except OSError:
            pass
        port = self.port or config.get_port()
        deadline = time.time() + 15
        while time.time() < deadline and self._running_on(port):
            time.sleep(0.3)

    # ---------- 启动/连接 ----------

    def ensure(self, site: dict = None) -> CdpConnection:
        want = self.desired_mode(site)
        if self.conn is not None and self.mode == want:
            return self.conn
        if self.conn is not None and self.mode == "window" and want == "headless":
            return self.conn  # 只升不降：窗口模式的浏览器继续服务，避免中途重启
        self._start(want)
        return self.conn

    def _start(self, mode: str):
        self.reset()
        self._user_shown = False
        st = config.load_state()
        port = int(st.get("port") or config.get_port())
        pid = st.get("pid")
        if not (self._pid_alive(pid) and self._running_on(port)):
            pid = None
        if pid and self._pid_mode(pid) != mode:
            self.port = port
            self._terminate(pid)
            pid = None
        if pid:
            self.pid, self.port, self.mode = int(pid), port, mode
        else:
            self.pid = self._launch(port, mode)
            self.port, self.mode = port, mode
        save = config.load_state()
        save.update({"pid": self.pid, "port": self.port, "mode": mode})
        config.save_state(save)
        self.conn = CdpConnection(self.port)
        if mode == "window":
            self._x11_hide()

    def _restart(self, mode: str):
        st = config.load_state()
        pid = self.pid or st.get("pid")
        self.reset()
        if self._pid_alive(pid):
            self.port = self.port or int(st.get("port") or config.get_port())
            self._terminate(pid)
        self._start(mode)

    def reset(self):
        if self.conn:
            try:
                self.conn.close()
            except Exception:
                pass
        self.conn = None
        self._tabs.clear()

    def kill(self):
        self.reset()
        st = config.load_state()
        pid = self.pid or st.get("pid")
        if self._pid_alive(pid):
            try:
                os.kill(int(pid), signal.SIGTERM)
            except OSError:
                pass

    def is_alive(self) -> bool:
        st = config.load_state()
        pid = self.pid or st.get("pid")
        port = self.port or int(st.get("port") or config.get_port())
        return self._pid_alive(pid) and self._running_on(port)

    def _quietly(self, fn):
        """执行可能让浏览器窗口冒出来抢焦点的操作，结束后把焦点还回去。

        例如 CDP 的 Target.createTarget 新建标签页时，Chrome 会请求激活
        窗口——即使窗口被收在 Hyprland 的 special 工作区。这里记住原焦点
        窗口，操作完若发现焦点被抢走，就还回去并把窗口重新收好。
        """
        if self.mode != "window":
            return fn()
        prev = self.wm.get_active()
        try:
            return fn()
        finally:
            # 激活请求可能是异步到达的，观察一小段时间并把焦点还回去
            try:
                me = self.wm.find_window(self.pid) if self.pid else None
                deadline = time.time() + 2.5
                while time.time() < deadline:
                    now = self.wm.get_active()
                    if me and now == me and now != prev:
                        if prev:
                            self.wm.focus(prev)
                        if config.park_enabled() and not self._user_shown:
                            self.wm.hide(self.pid)
                    elif now == prev:
                        break
                    time.sleep(0.4)
            except Exception:
                pass

    # ---------- 标签页 ----------

    def _ws_targets(self) -> list:
        for _ in range(10):
            try:
                with urllib.request.urlopen(
                    f"http://127.0.0.1:{self.port}/json/list", timeout=3
                ) as r:
                    targets = json.loads(r.read())
                return [t for t in targets if t.get("type") == "page"]
            except Exception:
                time.sleep(0.5)
        return []

    def _attach(self, target_id: str, url: str) -> Tab:
        self.conn.attach(target_id)
        return Tab(self.conn, target_id, url=url)

    def _settle(self, tab: Tab, url: str, timeout: float = 60) -> Tab:
        """确保标签页停在目标站点上（必要时重新导航）。"""
        host = urllib.parse.urlparse(url).netloc
        deadline = time.time() + timeout
        last_nav = 0.0
        bad = 0
        while time.time() < deadline:
            href = None
            try:
                href = tab.evaluate("location.href", timeout=5)
            except CdpError:
                pass
            if (
                href
                and urllib.parse.urlparse(href).netloc == host
                and href.startswith(("https", "http"))
            ):
                bad = 0
                try:
                    if tab.evaluate("document.readyState", timeout=5) == "complete":
                        return tab
                except CdpError:
                    pass
            else:
                bad += 1
            if bad >= 2 and time.time() - last_nav > 3:
                last_nav = time.time()
                try:
                    tab.call("Page.navigate", {"url": url}, timeout=10)
                except CdpError:
                    pass
            time.sleep(0.5)
        return tab

    def tab_for(self, site: dict) -> Tab:
        url = site["url"]
        host = urllib.parse.urlparse(url).netloc
        self.ensure(site)
        cached = self._tabs.get(url)
        if cached:
            try:
                href = cached.evaluate("location.href", timeout=5)
                if href and urllib.parse.urlparse(href).netloc == host:
                    return self._settle(cached, url)
            except CdpError:
                pass
            self.conn.detach(cached.target_id)
        for t in self._ws_targets():
            if urllib.parse.urlparse(t.get("url", "")).netloc == host:
                tab = self._attach(t["id"], t.get("url", ""))
                self._tabs[url] = tab
                return self._settle(tab, url)
        r = self._quietly(lambda: self.conn.call("Target.createTarget", {"url": url}))
        time.sleep(1.0)
        tab = self._attach(r["targetId"], url)
        self._tabs[url] = tab
        return self._settle(tab, url, timeout=300)

    # ---------- 窗口显示/隐藏（仅影响外观，不影响收发） ----------

    def show(self, site: dict = None):
        """把浏览器窗口带到当前工作区并聚焦（/open 用）。"""
        if self.conn is None:
            self.ensure(site)
        self._user_shown = True
        if config.is_x11():
            self._x11_show()
        else:
            self.wm.show(self.pid)
        self.activate_tab()

    def hide(self):
        """把浏览器窗口收起来（/hide 用）。"""
        self._user_shown = False
        if config.is_x11():
            self._x11_hide()
        else:
            self.wm.hide(self.pid)

    @contextlib.contextmanager
    def visible_during(self, tab: Tab = None):
        """收发消息期间保证页面可见，结束后收回 special（不抢焦点）。

        背景知识：网页的流式渲染（rAF 驱动）在 visibilityState=hidden 时挂起——
        窗口停在 Hyprland 的 special 工作区、或标签不是活动页时都是 hidden，
        回复文本不会写进 DOM，看起来就是"发得出去、等不到回复"。
        所以等待回复时把窗口临时移到当前工作区（follow=false）并把标签激活为
        活动页（渲染可见），OS 焦点还给用户原来的窗口；回复完成后窗口自动
        收回 special:aichat 继续隐身。无头模式与用户 /open 显示时无需处理。
        """
        if self.mode != "window" or self._user_shown:
            yield
            return
        prev = self.wm.get_active()
        try:
            if config.is_x11():
                self._x11_show()
            else:
                self.wm.move_visible(self.pid)
            self.activate_tab(tab)
            me = self.wm.find_window(self.pid) if self.pid else None
            if prev and prev != me:
                self.wm.focus(prev)  # 焦点还给用户原来的窗口
        except Exception:
            pass
        try:
            yield
        finally:
            try:
                if config.park_enabled() and not self._user_shown:
                    self.hide()
            except Exception:
                pass

    def activate_tab(self, tab: Tab = None):
        if self.conn is None:
            return
        try:
            tid = tab.target_id if tab else None
            if not tid:
                for t in self.conn.call("Target.getTargets", {}).get("targetInfos", []):
                    if t.get("type") == "page":
                        tid = t["targetId"]
                        break
            if tid:
                self.conn.call("Target.activateTarget", {"targetId": tid}, timeout=10)
        except CdpError:
            pass

    def _window_id(self):
        if self.conn is None:
            return None
        try:
            tid = None
            for t in self.conn.call("Target.getTargets", {}).get("targetInfos", []):
                if t.get("type") == "page":
                    tid = t["targetId"]
                    break
            if not tid:
                return None
            info = self.conn.call("Browser.getWindowForTarget", {"targetId": tid})
            return info.get("windowId"), info.get("bounds", {})
        except CdpError:
            return None

    def _x11_hide(self):
        if not config.is_x11() or not config.park_enabled() or self.conn is None:
            return
        got = self._window_id()
        if not got:
            return
        wid, bounds = got
        try:
            self.conn.call(
                "Browser.setWindowBounds",
                {
                    "windowId": wid,
                    "bounds": {
                        "windowState": "normal",
                        "left": -32000,
                        "top": -32000,
                        "width": int(bounds.get("width") or 1280),
                        "height": int(bounds.get("height") or 800),
                    },
                },
                timeout=10,
            )
        except CdpError:
            pass

    def _x11_show(self):
        if self.conn is None:
            return
        got = self._window_id()
        if not got:
            return
        wid, _ = got
        try:
            self.conn.call(
                "Browser.setWindowBounds",
                {
                    "windowId": wid,
                    "bounds": {
                        "windowState": "normal",
                        "left": 40,
                        "top": 40,
                        "width": 1280,
                        "height": 800,
                    },
                },
                timeout=10,
            )
        except CdpError:
            pass
