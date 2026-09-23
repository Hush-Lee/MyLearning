#!/usr/bin/env python3
"""端到端自测：用本地 mock 聊天页验证引擎（离线、无需登录、不碰真实配置）。

用法:
  python3 tests/test_mock.py headless   # 无头模式全链路 + 中途断线恢复
  python3 tests/test_mock.py window     # 真实窗口模式（Hyprland 收起窗口照样收发）
  python3 tests/test_mock.py all        # 全部

测试内容:
  1. 发送+流式回复完整捕获（按钮发送）
  2. 无发送按钮站点：CDP 真实回车键发送（不依赖窗口焦点）
  3. 长消息、多行消息
  4. 连接空闲后继续可用（旧版空闲 2 分钟即误判断线）
  5. 回复生成中途强行断开 WebSocket —— 自动重连，回复完整不丢（不重发消息）
  6. window 模式：窗口停在 special:aichat、不抢焦点、隐藏状态下照常收发
"""

import http.server
import json
import os
import shutil
import subprocess
import sys
import threading
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, ROOT)

PORT = 9333
BASE = "/tmp/opencode/aichat-selftest"


def make_site(send_button=True):
    return {
        "name": "mock",
        "title": "Mock",
        "url": f"http://127.0.0.1:{http_port}/",
        "headless_ok": True,
        "login_hint": "mock",
        "input": ["textarea#chat-input"],
        "send_button": ["#send-btn"] if send_button else [],
        "gen": ['#stop[style*="block"]', "#stop[aria-label='Stop generating']"],
        "messages": [{"items": "div.ds-markdown", "text": []}],
        "new_chat": [],
        "new_chat_labels": [],
    }


class Handler(http.server.SimpleHTTPRequestHandler):
    def __init__(self, *a, **kw):
        super().__init__(*a, directory=os.path.join(ROOT, "tests", "mockchat"), **kw)

    def log_message(self, *a):
        pass


def start_server():
    global http_port
    srv = http.server.ThreadingHTTPServer(("127.0.0.1", 0), Handler)
    http_port = srv.server_address[1]
    threading.Thread(target=srv.serve_forever, daemon=True).start()
    return srv


PASS, FAIL = 0, 0


def check(name, cond, extra=""):
    global PASS, FAIL
    if cond:
        PASS += 1
        print(f"  [OK]   {name}")
    else:
        FAIL += 1
        print(f"  [FAIL] {name} {extra}")


def hypr(*args):
    p = subprocess.run(("hyprctl",) + args, capture_output=True, text=True, timeout=5)
    return p.stdout


def find_browser_window(browser):
    # 按 pid 精确定位本实例的窗口（class 匹配在多实例时会认错）
    return browser.wm.find_window(browser.pid)


def test_engine(mode: str):
    print(f"\n== 引擎测试（模式: {mode}） ==")
    env = os.environ.copy()
    env["AICHAT_HOME"] = os.path.join(BASE, mode)
    env["AICHAT_MODE"] = mode
    env["AICHAT_PORT"] = str(PORT)
    shutil.rmtree(env["AICHAT_HOME"], ignore_errors=True)

    # 以干净的环境变量导入被测模块
    for m in list(sys.modules):
        if m.startswith("aichat"):
            del sys.modules[m]
    os.environ.update(env)
    from aichat import driver
    from aichat.browser import Browser
    from aichat.cdp import CdpError

    site = make_site(send_button=True)
    active_before = None
    if mode == "window":
        try:
            active_before = json.loads(hypr("-j", "activewindow")).get("address")
        except Exception:
            active_before = None
    browser = Browser()
    tab = browser.tab_for(site)
    check("浏览器启动并打开页面", tab is not None)
    check("模式符合预期", browser.mode == mode, f"实际 {browser.mode}")

    # 1. 按钮发送 + 流式回复（走 visible_during，与 CLI 行为一致）
    with browser.visible_during(tab):
        r = driver.ask(tab, site, "你好，世界", timeout_ms=30000)
    check("按钮发送并收到完整回复", r.get("ok") and r.get("text", "").startswith("收到：你好，世界"),
          str(r)[:200])

    # 2. 无发送按钮 → CDP 真实回车键（不依赖窗口焦点）
    site2 = make_site(send_button=False)
    with browser.visible_during(tab):
        r = driver.ask(tab, site2, "回车发送测试", timeout_ms=30000)
    check("CDP 回车键发送成功", r.get("ok") and "回车发送测试" in r.get("text", ""), str(r)[:200])

    # 3. 多行长消息
    long_text = "第一行\n" + "长消息内容" * 40
    with browser.visible_during(tab):
        r = driver.ask(tab, site, long_text, timeout_ms=60000)
    check("多行长消息完整往返", r.get("ok") and r.get("text", "").startswith("收到：第一行"),
          str(r)[:200])

    # 4. 空闲后继续可用（连接保活）
    print("  .. 连接空闲 8 秒（验证保活，旧版此场景会误判断线）")
    time.sleep(8)
    with browser.visible_during(tab):
        r = driver.ask(tab, site, "空闲后消息", timeout_ms=30000)
    check("空闲后连接仍可用", r.get("ok") and "空闲后消息" in r.get("text", ""), str(r)[:200])

    # 5. 生成中途强行断开 WebSocket
    result = {}

    def worker():
        try:
            with browser.visible_during(tab):
                result["r"] = driver.ask(tab, site, "断线测试消息", timeout_ms=30000)
        except CdpError as e:
            result["err"] = str(e)

    th = threading.Thread(target=worker)
    th.start()
    time.sleep(1.2)  # 回复流式输出中途
    try:
        browser.conn._ws.close()  # 模拟连接中断
        print("  .. 已强行断开 WebSocket")
    except Exception:
        pass
    th.join(timeout=40)
    r = result.get("r") or {}
    check("中途断线自动恢复且不重发", r.get("ok") and "断线测试消息" in r.get("text", ""),
          str(result)[:300])
    check("断线后文本完整", r.get("text", "").endswith("逐字流式输出。"), repr(r.get("text", ""))[-80:])

    if mode == "window":
        test_window(browser, site, active_before)
    else:
        browser.kill()


def win_ws(addr):
    try:
        clients = json.loads(hypr("-j", "clients"))
    except Exception:
        return None
    for c in clients:
        if c.get("address") == addr:
            return (c.get("workspace") or {}).get("name")
    return None


def test_window(browser, site, active_before):
    from aichat import driver

    print("\n== Hyprland 窗口管理测试 ==")
    time.sleep(2.0)
    win = find_browser_window(browser)
    check("按 pid 定位到本实例窗口", win is not None)
    if win:
        ws = win_ws(win)
        check("窗口停在 special:aichat（隐身）", ws == "special:aichat", f"实际 {ws}")
        try:
            active_now = json.loads(hypr("-j", "activewindow")).get("address")
        except Exception:
            active_now = None
        check("启动不抢焦点", active_now == active_before,
              f"before={active_before} now={active_now} win={win}")

        # 隐藏状态下收发消息（故意不包 visible_during）
        r = driver.ask(browser.tab_for(site), site, "窗口隐藏时发送", timeout_ms=30000)
        check("窗口隐藏/未激活也能发送", r.get("ok") and "窗口隐藏时发送" in r.get("text", ""), str(r)[:200])

        # /open：拉到当前工作区并聚焦
        browser.show(site)
        time.sleep(1.0)
        ws2 = win_ws(win)
        active_now = json.loads(hypr("-j", "activewindow")).get("address")
        check("/open 显示并聚焦窗口", ws2 != "special:aichat" and active_now == win,
              f"ws={ws2} active={active_now} win={win}")

        # /hide：放回 special 工作区
        browser.hide()
        time.sleep(1.0)
        ws3 = win_ws(win)
        check("/hide 收起窗口", ws3 == "special:aichat", f"实际 {ws3}")
    browser.kill()
    time.sleep(0.5)
    if active_before:
        subprocess.run(
            ["hyprctl", "dispatch", f'hl.dsp.focus({{ window = "address:{active_before}" }})'],
            capture_output=True, timeout=5,
        )


def main():
    start_server()
    modes = sys.argv[1:] or ["headless"]
    if modes == ["all"]:
        modes = ["headless", "window"]
    for mode in modes:
        test_engine(mode)
    print(f"\n结果: {PASS} 通过, {FAIL} 失败")
    return 1 if FAIL else 0


if __name__ == "__main__":
    raise SystemExit(main())
