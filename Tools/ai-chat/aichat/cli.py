import argparse
import os
import readline
import sys
import time
import unicodedata

from . import config
from . import driver
from . import sites
from .browser import Browser
from .cdp import CdpError

_CMDS = [
    "/new", "/site", "/sites", "/open", "/hide", "/mode",
    "/login", "/quit", "/exit", "/help",
]

HELP_TEXT = """REPL 命令:
  /new           开启新对话
  /site <名字>   切换网页 AI (chatgpt / deepseek / gemini)
  /sites         列出所有可用的网页 AI
  /open          显示浏览器窗口（登录、排查时用；无头模式下自动切换到真实窗口）
  /hide          把浏览器窗口收起（Hyprland 收进 special:aichat，收发不受影响）
  /mode          查看/切换浏览器模式 (auto / headless / window)
  /login         当前站点的登录提示
  /quit          退出 (Ctrl+C 也可)
其他输入将直接发送给当前 AI。
发消息全程走 CDP，浏览器窗口不需要保持激活/聚焦/可见。
支持 readline：↑/↓ 历史、Tab 补全、Ctrl-A/E 跳行首尾。"""


def _cmd_complete(text, state):
    """Tab 补全：/ 开头补全命令，否则不补全。"""
    if text.startswith("/"):
        opts = [c for c in _CMDS if c.startswith(text)]
    else:
        opts = []
    return opts[state] if state < len(opts) else None


def _print(s: str = ""):
    sys.stdout.write(s + "\n")
    sys.stdout.flush()


def _clean_reply(text: str) -> str:
    import re

    text = re.sub(r"\n{3,}", "\n\n", text)
    return text.strip()


def _char_w(ch: str) -> int:
    return 2 if unicodedata.east_asian_width(ch) in ("W", "F") else 1


def _wrap_line(line: str, width: int) -> list:
    if not line:
        return [""]
    lines, cur, w = [], "", 0
    for ch in line:
        cw = _char_w(ch)
        if cur and w + cw > width:
            lines.append(cur)
            cur, w = "", 0
        cur += ch
        w += cw
    lines.append(cur)
    return lines


def _key_fd():
    if sys.stdin.isatty():
        return sys.stdin.fileno(), False
    try:
        return os.open("/dev/tty", os.O_RDONLY), True
    except OSError:
        return None, False


def _wait_page_key(fd: int) -> str:
    import termios
    import tty

    try:
        old = termios.tcgetattr(fd)
    except termios.error:
        return "quit"
    try:
        tty.setraw(fd)
        while True:
            data = os.read(fd, 1)
            if not data:
                return "quit"
            ch = data.decode("utf-8", "ignore")
            if ch in (" ", "\r", "\n"):
                return "next"
            if ch in ("q", "Q") or ch == "\x03":
                return "quit"
    except OSError:
        return "quit"
    finally:
        termios.tcsetattr(fd, termios.TCSADRAIN, old)


def show_reply(text: str):
    if not text:
        return
    try:
        tty_out = sys.stdout.isatty()
    except Exception:
        tty_out = False
    if not tty_out:
        _print(text)
        return
    try:
        cols, rows = os.get_terminal_size(sys.stdout.fileno())
    except OSError:
        cols, rows = 100, 30
    cols = max(cols, 20)
    page_rows = max(rows - 3, 5)
    lines = []
    for ln in text.split("\n"):
        lines.extend(_wrap_line(ln, cols))
    if len(lines) <= page_rows:
        _print(text)
        return
    fd, opened = _key_fd()
    if fd is None:
        _print(text)
        return
    try:
        i = 0
        while i < len(lines):
            chunk = lines[i : i + page_rows]
            i += page_rows
            sys.stdout.write("\n".join(chunk) + "\n")
            sys.stdout.flush()
            if i >= len(lines):
                break
            pct = min(100, i * 100 // len(lines))
            sys.stdout.write(f"-- 更多 {pct}% · 空格 下一页 · q 退出 --\n")
            sys.stdout.flush()
            while True:
                k = _wait_page_key(fd)
                if k == "next":
                    break
                if k == "quit":
                    return
    finally:
        if opened:
            try:
                os.close(fd)
            except OSError:
                pass


def _pick_site(name: str | None) -> dict:
    state = config.load_state()
    if name:
        site = sites.get(name)
        state["site"] = site["name"]
        config.save_state(state)
        return site
    site_name = state.get("site") or sites.DEFAULT
    if site_name not in sites.keys():
        site_name = sites.DEFAULT
    return sites.get(site_name)


class Session:
    def __init__(self, site: dict):
        self.site = site
        self.browser = Browser()
        self.tab = None

    def ensure_tab(self):
        self.tab = self.browser.tab_for(self.site)
        return self.tab

    def prepare(self):
        """确保页面可对话；无头模式不够用时自动升级到真实窗口。"""
        tab = self.ensure_tab()
        if driver.wait_composer(tab, self.site, timeout=60):
            return tab
        # 落地页/空路由（如 MiMo 停在 #/）不渲染输入框：跳到站点聊天路由重试一次。
        # 会话页本身有输入框，不会走到这里，不会打断已有对话。
        try:
            tab.call("Page.navigate", {"url": self.site["url"]}, timeout=15)
        except CdpError:
            pass
        if driver.wait_composer(tab, self.site, timeout=60):
            return tab
        why = driver.diagnose_page(tab, self.site)
        if self.browser.mode == "headless":
            # 无头模式满足不了（登录墙 / 反爬 / 页面差异），自动开真实窗口重试。
            # 窗口不必保持激活：收发消息全程走 CDP。
            labels = {
                "login": "需要登录",
                "challenge": "站点拦截无头浏览器",
                "network": "网络不通",
                "unavailable": "地区不可用",
            }
            _print(
                f"无头模式下 {self.site['title']} 页面不可用"
                f"（{labels.get(why, '未检测到输入框')}），"
                "自动切换到真实浏览器窗口重试（窗口不必激活，照常收发）..."
            )
            self.browser.force_window()
            tab = self.ensure_tab()
            if driver.wait_composer(tab, self.site, timeout=60):
                return tab
            why = driver.diagnose_page(tab, self.site)
        if why == "network":
            raise CdpError(f"{self.site['title']} 当前无法访问（网络不通或被屏蔽）")
        if why == "unavailable":
            raise CdpError(f"{self.site['title']} 在当前地区不可用（站点自身限制）")
        if why in ("login", "challenge"):
            raise CdpError("LOGIN_WALL")
        raise CdpError(f"页面未就绪（未检测到输入框，诊断: {why}）")

    def ask(self, text: str, timeout_ms: int = 300000, state: dict = None) -> dict:
        self.ensure_tab()
        return driver.ask(self.tab, self.site, text, timeout_ms, state=state)

    def new_chat(self):
        self.ensure_tab()
        return driver.start_new_chat(self.tab, self.site)


def cmd_list():
    state = config.load_state()
    active = state.get("site") or sites.DEFAULT
    for s in sites.all_sites():
        mark = " *" if s["name"] == active else ""
        hl = "" if s.get("headless_ok", True) else "  (需真实窗口)"
        _print(f"{s['name']:<10} {s['title']:<10} {s['url']}{mark}{hl}")
    _print("")
    _print("当前站点用 * 标注，`aichat use <名字>` 切换。")


def cmd_use(name: str):
    site = sites.get(name)
    state = config.load_state()
    state["site"] = site["name"]
    config.save_state(state)
    _print(f"已切换当前站点: {site['title']} ({site['url']})")


def cmd_mode(arg: str = ""):
    if not arg:
        _print(f"当前浏览器模式偏好: {config.mode_pref()}（可用: auto / headless / window）")
        _print("auto = 站点能用无头就无头，否则开真实窗口；两种模式收发都不需要窗口激活。")
        return
    if arg not in config.MODES:
        _print(f"未知模式: {arg}，可用: {config.MODES}")
        return
    config.set_mode_pref(arg)
    _print(f"已设置浏览器模式偏好: {arg}（下次启动生效；本次运行内模式只升不降）")


def _show_result(session: Session, text: str, result: dict):
    _print(f"\n[{session.site['title']}] {text}\n")
    if result.get("ok"):
        show_reply(_clean_reply(result["text"]))
        _print("")
        return True
    if result.get("text"):
        show_reply(result["text"])
        _print("\n[警告] 回复可能未完整生成（超时）")
        return False
    if result.get("reason") == "watcher-lost":
        _print("[警告] 页面被刷新，未能取到回复（消息已发出，绝不重发）")
        return False
    # 选择器没匹配上：先用兜底提取把可能的回复正文捞出来
    fb = driver.fallback_reply_text(session.tab, session.site, text)
    if fb:
        show_reply(fb)
        _print(
            f"\n[提示] SITE['messages'] 没匹配上回复容器，上面是按页面结构兜底抓到的。"
            f" 用 `aichat probe {session.site['name']}` 看「回复容器候选」并调整。"
        )
        return False
    # 兜底也没找到：区分"真是登录墙"和"其它原因"
    try:
        why = driver.diagnose_page(session.tab, session.site)
    except CdpError:
        why = "other"
    if why in ("login", "challenge"):
        _print(session.site["login_hint"])
    elif why == "network":
        _print(f"{session.site['title']} 当前无法访问（网络不通或被屏蔽）")
    elif why == "unavailable":
        _print(f"{session.site['title']} 在当前地区不可用（站点自身限制）")
    else:
        _print(
            f"未抓到回复内容。可能是 SITE['messages'] 没适配当前页面，"
            f"请用 `aichat probe {session.site['name']}` 查看诊断并调整。"
        )
    return False


def _recover(session: Session, text: str, timeout_ms: int, state: dict, err) -> dict:
    """连接/页面出问题后的恢复。规则：可能已发出的消息绝不重发。"""
    sent = bool(state.get("sent"))
    session.browser.reset()
    _print(f"连接中断，正在恢复（{'消息可能已发出，不会重复发送' if sent else '消息未发出，将重新发送'}）: {err}")
    try:
        session.prepare()
    except CdpError as e:
        if str(e) == "LOGIN_WALL":
            _print(session.site["login_hint"])
        else:
            _print(f"恢复失败: {e}")
        return None
    try:
        if sent:
            with session.browser.visible_during(session.tab):
                return driver.resume_watch(
                    session.tab, session.site,
                    state.get("base_n"), state.get("base_t"),
                    sent_text=text, timeout_ms=timeout_ms,
                )
        with session.browser.visible_during(session.tab):
            return driver.ask(session.tab, session.site, text, timeout_ms, state=state)
    except CdpError as e:
        _print(f"恢复失败: {e}")
        return None


def _run_one(session: Session, text: str, timeout_ms: int) -> bool:
    text = text.strip()
    if not text:
        return True
    state = {"sent": False}
    try:
        session.prepare()
        # 收发全程保持页面可见（流式渲染在 hidden 时挂起），结束后窗口自动收回 special
        with session.browser.visible_during(session.tab):
            result = session.ask(text, timeout_ms, state=state)
    except KeyboardInterrupt:
        if state.get("sent"):
            _print("\n已停止等待（网页端可能仍在生成，不会重复发送）。")
        else:
            _print("\n已取消。")
        return False
    except CdpError as e:
        if str(e) == "LOGIN_WALL":
            _print(session.site["login_hint"])
            if session.browser.mode == "headless":
                _print("[提示] 用 /open 调出浏览器窗口登录。")
            return False
        result = _recover(session, text, timeout_ms, state, e)
        if result is None:
            return False

    return _show_result(session, text, result)


def cmd_probe(site: dict):
    session = Session(site)
    tab = session.ensure_tab()
    _print(f"站点: {site['title']}  url: {site['url']}")
    _print(f"浏览器模式: {session.browser.mode}")
    _print(f"输入框选择器配置: {site['input']}")
    time.sleep(2)
    try:
        info = driver.probe(tab, site)
    except CdpError as e:
        _print(f"诊断失败: {e}")
        return
    _print(f"页面标题: {info.get('title')}")
    _print(f"当前 URL: {info.get('url')}")
    _print(f"页面状态: {info.get('state')}")
    _print(f"\n-- 回复容器配置（SITE['messages']） --\n  {site['messages']}")
    _print("\n-- 输入框区域候选 --")
    for i in info.get("inputs") or []:
        _print(f"  {i}")
    _print("\n-- 可点击元素（前 25 个） --")
    for b in info.get("buttons") or []:
        _print(f"  {b}")
    _print("\n-- 回复容器候选（校准 SITE['messages'] 用） --")
    for m in info.get("msgCandidates") or []:
        _print(f"  {m}")
    if (info.get("state") or {}).get("has"):
        _print("\n[OK] 检测到输入框，通常说明已登录可用。若仍无法发送，请反馈以上信息。")
    else:
        _print("\n[提示] 未检测到输入框，通常说明需要登录（/open 打开浏览器登录后重试）。")


def _do_command(session: Session, line: str, prompt: str) -> tuple:
    """执行 / 命令。返回 (继续循环, 新 prompt)。"""
    parts = line.split(maxsplit=1)
    cmd = parts[0].lower()
    rest = parts[1].strip() if len(parts) > 1 else ""
    if cmd in ("/quit", "/exit", "/q"):
        return False, prompt
    if cmd == "/help":
        _print(HELP_TEXT)
    elif cmd == "/sites":
        cmd_list()
    elif cmd == "/site":
        if not rest:
            _print("用法: /site <名字>（如 /site chatgpt）")
            return True, prompt
        session.site = _pick_site(rest)
        session.tab = None
        prompt = f"{session.site['name']}> "
        _print(f"已切换到 {session.site['title']}，输入消息开始对话。")
    elif cmd == "/new":
        _print("正在开启新对话...")
        try:
            session.new_chat()
            _print("完成。")
        except CdpError as e:
            _print(f"错误: {e}")
    elif cmd == "/open":
        try:
            if session.browser.desired_mode(session.site) == "headless":
                _print("当前为无头模式，自动切换到真实浏览器窗口...")
                session.browser.force_window()
                session.tab = None
            session.ensure_tab()
            session.browser.show(session.site)
            _print(
                f"已显示浏览器窗口（{session.site['url']}）。"
                "操作完成后可 /hide 收起；收发消息不需要窗口保持激活。"
            )
        except CdpError as e:
            _print(f"错误: {e}")
    elif cmd == "/hide":
        try:
            if session.browser.mode != "window":
                _print("当前是无头模式，没有可见窗口。")
            else:
                session.browser.hide()
                _print("已收起浏览器窗口（Hyprland 放入 special:aichat），对话照常进行。")
        except CdpError as e:
            _print(f"错误: {e}")
    elif cmd == "/mode":
        cmd_mode(rest)
    elif cmd == "/login":
        hint = session.site["login_hint"]
        if session.browser.mode == "headless":
            hint += "\n[提示] 当前是无头模式，用 /open 可自动切换到可见窗口登录。"
        _print(hint)
    else:
        _print(f"未知命令: {cmd}（/help 查看帮助）")
    return True, prompt


def _repl(session: Session):
    readline.set_completer(_cmd_complete)
    readline.parse_and_bind("tab: complete")
    _print(f"进入 {session.site['title']} 对话（输入 /help 查看命令，Ctrl+C 或 /quit 退出）")
    prompt = f"{session.site['name']}> "
    while True:
        try:
            line = input(prompt).strip()
        except (EOFError, KeyboardInterrupt):
            _print("")
            break
        if not line:
            continue
        if line.startswith("/"):
            cont, prompt = _do_command(session, line, prompt)
            if not cont:
                break
            continue
        _run_one(session, line, 300000)


def cmd_chat(name: str | None):
    site = _pick_site(name)
    if sys.stdin.isatty():
        _repl(Session(site))
        return
    content = sys.stdin.read()
    if not content.strip():
        _print("没有收到输入。用法: echo '问题' | aichat，或直接运行 aichat 进入交互对话。")
        return
    session = Session(site)
    prompt = f"{session.site['name']}> "
    for line in content.splitlines():
        line = line.strip()
        if not line:
            continue
        if line.startswith("/"):
            cont, prompt = _do_command(session, line, prompt)
            if not cont:
                break
            continue
        _run_one(session, line, 300000)


def main(argv=None) -> int:
    argv = list(sys.argv[1:] if argv is None else argv)
    parser = argparse.ArgumentParser(
        prog="aichat",
        description="通过浏览器与网页 AI 对话（复用本机 Chrome 登录态）",
    )
    sub = parser.add_subparsers(dest="cmd")
    sub.add_parser("list", help="列出可用站点")
    p_use = sub.add_parser("use", help="切换当前站点")
    p_use.add_argument("site")
    p_mode = sub.add_parser("mode", help="查看/设置浏览器模式")
    p_mode.add_argument("name", nargs="?", default="")
    p_probe = sub.add_parser("probe", help="诊断当前站点页面元素")
    p_probe.add_argument("site", nargs="?")
    p_chat = sub.add_parser("chat", help="对话（默认，可省略）")
    p_chat.add_argument("site", nargs="?")
    _KNOWN = ("list", "use", "mode", "probe", "chat")
    if argv and not argv[0].startswith("-") and argv[0] not in _KNOWN:
        argv = ["chat"] + argv
    args = parser.parse_args(argv)

    try:
        if args.cmd == "list":
            cmd_list()
        elif args.cmd == "use":
            cmd_use(args.site)
        elif args.cmd == "mode":
            cmd_mode(args.name)
        elif args.cmd == "probe":
            # probe 只诊断，不切换当前站点
            site = sites.get(args.site) if args.site else _pick_site(None)
            cmd_probe(site)
        else:
            cmd_chat(getattr(args, "site", None))
        return 0
    except KeyError as e:
        _print(f"错误: {e}")
        return 1
    except CdpError as e:
        _print(f"错误: {e}")
        return 1
