"""页面驱动：发送消息、判定回复完成、诊断页面。

回复监视器完全跑在页面里，且**不用任何 JS 定时器**：
- MutationObserver 记录「最后文本 / 最后变化时刻 / 消息数 / 生成标志」
- "完成"由取状态那一刻实时算出（文本静止 ≥ settle 且停止生成）
即使 CDP 连接中断几分钟、或窗口被 Hyprland 收起（后台定时器被 Chrome
节流/挂起也无所谓），页面照常记录，重连后一读即得，回复不会"中间断开"。

发送同样不依赖窗口焦点：JS 聚焦输入框 + Input.insertText 键入 +
点击发送按钮 / CDP 真实回车键（Input.dispatchKeyEvent 为可信事件），
浏览器窗口最小化、隐藏在别的工作区都照发不误。
"""

import json
import time

from .cdp import CdpError, Tab

SETTLE_MS = 1500        # 文本静止多久算生成完成
START_LIMIT_MS = 90000  # 发出后多久没动静算失败
POLL_SEC = 0.4


# ---------------------------------------------------------------- 页面脚本

def _prelude(site: dict) -> str:
    return (
        "const SELS = " + json.dumps(site["input"]) + ";"
        "const MSGS = " + json.dumps(site["messages"]) + ";"
        "const GEN = " + json.dumps(site.get("gen", [])) + ";"
        "const q = (s) => Array.from(document.querySelectorAll(s));"
        "const vis = (el) => !!(el && (el.offsetWidth || el.offsetHeight || el.getClientRects().length));"
        "const pick = () => { for (const s of SELS) { const els = q(s).filter(vis); if (els.length) return els[els.length - 1]; } return null; };"
        "const editorText = (el) => { if (!el) return '';"
        "  if (el.tagName === 'TEXTAREA' || el.tagName === 'INPUT') return (el.value || '').trim();"
        "  return (el.innerText || '').trim(); };"
        "const texts = () => { for (const m of MSGS) { const all = q(m.items);"
        "    if (all.length) { let node = all[all.length - 1];"
        "      for (const sub of (m.text || [])) { const n = node.querySelector(sub); if (n) { node = n; break; } }"
        "      return (node.innerText || '').trim(); } } return ''; };"
        "const count = () => { for (const m of MSGS) { const n = q(m.items).length; if (n > 0) return n; } return 0; };"
        "const isGen = () => { for (const s of GEN) { if (q(s).some(vis)) return true; } return false; };"
    )


def _js(site: dict, body: str) -> str:
    return "(() => {\n" + _prelude(site) + "\n" + body + "\n})()"


# 页面状态取样（返回对象的内层 IIFE，可内嵌进其它脚本）
_STATE_EXPR = (
    "(() => {\n"
    "  const el = pick();\n"
    "  const wall = Array.from(document.querySelectorAll('button, a, [role=\"button\"]')).some((b) => {\n"
    "    const t = (b.textContent || '') + ' ' + (b.getAttribute('aria-label') || '');\n"
    "    return vis(b) && /Log in|Sign in|Sign up|登录|Get Started|Continue with/i.test(t);\n"
    "  });\n"
    "  return { has: !!el, text: texts(), count: count(), gen: isGen(), wall: wall,"
    " editor: editorText(el), ready: document.readyState };\n"
    "})()"
)


def page_state(tab: Tab, site: dict) -> dict:
    return tab.evaluate(_js(site, "return " + _STATE_EXPR + ";"), timeout=15) or {}


def _install_body(payload: str) -> str:
    return (
        "const C = " + payload + ";\n"
        "const W = {\n"
        "  baseN: C.baseN, baseT: C.baseT, sentT: C.sentText,\n"
        "  timeout: C.timeout, settle: C.settle, startLimit: C.startLimit,\n"
        "  t0: Date.now(), sentAt: 0,\n"
        "  lastT: C.baseT, lastN: C.baseN, lastG: false,\n"
        "  lastChangeAt: Date.now(), changes: 0, started: !!C.resume, samples: 0,\n"
        "};\n"
        "const touch = (t, n, g) => {\n"
        "  const now = Date.now();\n"
        "  if (t !== W.lastT || n !== W.lastN || g !== W.lastG) { W.lastChangeAt = now; W.changes++; }\n"
        "  W.lastT = t; W.lastN = n; W.lastG = g;\n"
        "  if (!W.started && (g || n !== W.baseN || (t !== '' && t !== W.baseT))) W.started = true;\n"
        "};\n"
        "const sample = () => { const t = texts(), n = count(), g = isGen(); touch(t, n, g); return { t: t, n: n, g: g }; };\n"
        "W.sample = sample;\n"
        "sample();\n"
        "try {\n"
        "  W.obs = new MutationObserver(() => { try { sample(); } catch (e) {} });\n"
        "  W.obs.observe(document.body || document.documentElement,"
        " { subtree: true, childList: true, characterData: true });\n"
        "} catch (e) {}\n"
        "window.__AICHAT = W;\n"
        "return true;"
    )


_STATUS_BODY = (
    "const W = window.__AICHAT;\n"
    "if (!W) return { lost: true };\n"
    "const s = W.sample();\n"
    "const now = Date.now();\n"
    "const fresh = s.t !== W.baseT || s.n !== W.baseN;\n"
    "const notEcho = W.sentT === '' || s.t !== W.sentT;\n"
    "let done = false, ok = false, reason = '';\n"
    "if (W.started) {\n"
    "  if (!s.g && s.t !== '' && fresh && notEcho && now - W.lastChangeAt >= W.settle) { done = true; ok = true; }\n"
    "  else if (now - W.t0 >= W.timeout) { done = true; ok = false; reason = 'timeout'; }\n"
    "} else if (now - W.t0 >= W.startLimit) {\n"
    "  done = true; ok = false; reason = 'no-start';\n"
    "}\n"
    "return { lost: false, done: done, ok: ok, text: s.t, started: W.started, gen: s.g,"
    " elapsed: now - W.t0, reason: reason };"
)


def install_watch(
    tab: Tab,
    site: dict,
    base_n: int,
    base_t: str,
    sent_text: str = "",
    timeout_ms: int = 300000,
    resume: bool = False,
):
    payload = json.dumps(
        {
            "baseN": int(base_n),
            "baseT": base_t or "",
            "sentText": sent_text or "",
            "timeout": int(timeout_ms),
            "settle": SETTLE_MS,
            "startLimit": START_LIMIT_MS,
            "resume": bool(resume),
        }
    )
    tab.evaluate(_js(site, _install_body(payload)), timeout=15)


def watch_status(tab: Tab, site: dict) -> dict:
    # 只读取状态，允许传输层自动重连重试（页面内监视器不受影响）
    return tab.evaluate(_js(site, _STATUS_BODY), timeout=15, retry=True) or {}


def mark_sent(tab: Tab):
    try:
        tab.evaluate(
            "(() => { const W = window.__AICHAT; if (W) { W.sent = true; W.sentAt = Date.now(); } return true; })()",
            timeout=5,
        )
    except CdpError:
        pass


# ---------------------------------------------------------------- 输入与发送

def _focus_body() -> str:
    return "const el = pick(); if (!el) return null; el.focus(); return el.tagName;"


def _clear_body() -> str:
    return (
        "const el = pick();\n"
        "if (!el) return false;\n"
        "el.focus();\n"
        "if (el.tagName === 'TEXTAREA' || el.tagName === 'INPUT') {\n"
        "  const proto = el.tagName === 'TEXTAREA' ? HTMLTextAreaElement.prototype : HTMLInputElement.prototype;\n"
        "  const setter = Object.getOwnPropertyDescriptor(proto, 'value').set;\n"
        "  setter.call(el, '');\n"
        "  el.dispatchEvent(new Event('input', { bubbles: true }));\n"
        "  el.dispatchEvent(new Event('change', { bubbles: true }));\n"
        "} else {\n"
        "  try {\n"
        "    const r = document.createRange();\n"
        "    r.selectNodeContents(el);\n"
        "    const sel = window.getSelection();\n"
        "    sel.removeAllRanges();\n"
        "    sel.addRange(r);\n"
        "    document.execCommand('delete');\n"
        "  } catch (e) { el.textContent = ''; }\n"
        "}\n"
        "return true;"
    )


def _sent_signal_body(base_n: int) -> str:
    return (
        "const el = pick();\n"
        # 找不到输入框不算 cleared，避免误报"已发送"
        "const cleared = !!el && editorText(el) === '';\n"
        "return { cleared: cleared, started: count() > %d || isGen() };" % int(base_n)
    )


def _react_click_body(buttons: list) -> str:
    return (
        "const BTN = " + json.dumps(buttons) + ";\n"
        "for (const s of BTN) {\n"
        "  const el = Array.from(document.querySelectorAll(s)).find(vis);\n"
        "  if (el) {\n"
        "    for (const k of Object.keys(el)) {\n"
        "      if (k.indexOf('__reactFiber') === 0 || k.indexOf('__reactProps') === 0) {\n"
        "        const p = el[k] && (el[k].memoizedProps || el[k]);\n"
        "        if (p && typeof p.onClick === 'function') {\n"
        "          p.onClick({ preventDefault: () => {}, stopPropagation: () => {} });\n"
        "          return true;\n"
        "        }\n"
        "      }\n"
        "    }\n"
        "    if (el.__vue__) {\n"
        "      const attrs = el.__vue__.$attrs || {};\n"
        "      if (typeof attrs.onClick === 'function') { attrs.onClick(); return true; }\n"
        "      const evs = el.__vue__._events && el.__vue__._events.click;\n"
        "      if (evs && evs.length) { evs.forEach((fn) => fn()); return true; }\n"
        "    }\n"
        "  }\n"
        "}\n"
        "return false;"
    )


def _click_body(buttons: list) -> str:
    return (
        "const BTN = " + json.dumps(buttons) + ";\n"
        "for (const s of BTN) {\n"
        "  const el = Array.from(document.querySelectorAll(s)).find(vis);\n"
        "  if (el) { el.click(); return true; }\n"
        "}\n"
        "return false;"
    )


def _synthetic_enter_body() -> str:
    return (
        "const el = pick();\n"
        "if (!el) return false;\n"
        "const down = new KeyboardEvent('keydown', { key: 'Enter', code: 'Enter', keyCode: 13, which: 13, bubbles: true, cancelable: true });\n"
        "const up = new KeyboardEvent('keyup', { key: 'Enter', code: 'Enter', keyCode: 13, which: 13, bubbles: true, cancelable: true });\n"
        "el.dispatchEvent(down);\n"
        "el.dispatchEvent(up);\n"
        "const form = el.closest('form');\n"
        "if (form) form.dispatchEvent(new Event('submit', { bubbles: true, cancelable: true }));\n"
        "return true;"
    )


def _cdp_enter(tab: Tab):
    """CDP 注入的真实（可信）回车键，不经过操作系统焦点。"""
    base = {"windowsVirtualKeyCode": 13, "nativeVirtualKeyCode": 13,
            "code": "Enter", "key": "Enter"}
    tab.call("Input.dispatchKeyEvent", {"type": "rawKeyDown", **base}, timeout=10, retry=False)
    tab.call("Input.dispatchKeyEvent", {"type": "keyUp", **base}, timeout=10, retry=False)


def _focus_composer(tab: Tab, site: dict) -> str:
    for _ in range(5):
        tag = tab.evaluate(_js(site, _focus_body()), timeout=15)
        if tag:
            return str(tag)
        time.sleep(0.6)
    raise CdpError("未找到输入框：可能未登录或页面布局变化")


def _wait_sent(tab: Tab, site: dict, base_n: int, timeout: float = 2.0) -> bool:
    deadline = time.time() + timeout
    while time.time() < deadline:
        try:
            sig = tab.evaluate(_js(site, _sent_signal_body(base_n)), timeout=10) or {}
        except CdpError:
            time.sleep(0.2)
            continue
        if sig.get("cleared") or sig.get("started"):
            return True
        time.sleep(0.2)
    return False


def send(tab: Tab, site: dict, text: str, base_n: int):
    """把文本键入输入框并触发发送。全程 CDP，不依赖窗口焦点。

    依次尝试多种发送方式，每种都验证"消息确实发出"（输入框清空 /
    消息数增加 / 出现停止按钮）后才返回，避免重复发送。
    """
    _focus_composer(tab, site)
    tab.evaluate(_js(site, _clear_body()), timeout=15)
    tab.call("Input.insertText", {"text": text}, timeout=30, retry=False)
    time.sleep(0.25)
    st = page_state(tab, site)
    if not (st.get("editor") or "").strip():
        raise CdpError("文本未能键入输入框")

    triggers = []
    buttons = site.get("send_button") or []
    if buttons:
        triggers.append(("点击发送按钮", lambda: tab.evaluate(
            _js(site, _react_click_body(buttons)), timeout=15, retry=False)))
        triggers.append(("原生点击发送按钮", lambda: tab.evaluate(
            _js(site, _click_body(buttons)), timeout=15, retry=False)))
    triggers.append(("CDP 回车键", lambda: _cdp_enter(tab)))
    triggers.append(("合成回车事件", lambda: tab.evaluate(
        _js(site, _synthetic_enter_body()), timeout=15, retry=False)))

    for _, trigger in triggers:
        try:
            trigger()
        except CdpError:
            continue
        if _wait_sent(tab, site, base_n):
            mark_sent(tab)
            return
    raise CdpError("消息未能发送：所有发送方式都未生效")


# ---------------------------------------------------------------- 等待回复

def wait_reply(tab: Tab, site: dict, timeout_ms: int = 300000) -> dict:
    """轮询页面内监视器直到回复完成。传输层抖动自动忽略（内部重连）。"""
    deadline = time.time() + timeout_ms / 1000 + 5
    misses = 0
    while time.time() < deadline:
        try:
            res = watch_status(tab, site)
            misses = 0
        except CdpError:
            misses += 1
            if misses > 30:  # 连续 12 秒不可达才算真失败
                raise
            time.sleep(POLL_SEC)
            continue
        if res.get("lost"):
            return {"ok": False, "text": "", "reason": "watcher-lost"}
        if res.get("done"):
            text = str(res.get("text") or "").strip()
            return {"ok": bool(res.get("ok")), "text": text,
                    "reason": "" if res.get("ok") else (res.get("reason") or "timeout")}
        time.sleep(POLL_SEC)
    return {"ok": False, "text": "", "reason": "timeout"}


def ask(
    tab: Tab,
    site: dict,
    text: str,
    timeout_ms: int = 300000,
    state: dict = None,
) -> dict:
    """发送一条消息并等待完整回复。

    state 会记录 base_n/base_t/sent —— 万一中途出错，调用方据此决定
    "重发"（确认未发出）还是"只等待"（可能已发出，绝不重发）。
    """
    text = text.strip()
    if not text:
        return {"ok": False, "text": "", "reason": "empty", "sent": False}
    state = state if state is not None else {}
    wait_idle(tab, site)
    st = page_state(tab, site)
    base_n = int(st.get("count") or 0)
    base_t = str(st.get("text") or "")
    state.update({"base_n": base_n, "base_t": base_t, "sent": False})
    install_watch(tab, site, base_n, base_t, sent_text=text, timeout_ms=timeout_ms)
    send(tab, site, text, base_n)
    state["sent"] = True
    result = wait_reply(tab, site, timeout_ms)
    result["sent"] = True
    return result


def resume_watch(
    tab: Tab,
    site: dict,
    base_n: int = None,
    base_t: str = None,
    sent_text: str = "",
    timeout_ms: int = 300000,
) -> dict:
    """连接中断/页面重载后用：消息可能已发出，只等待回复，绝不重发。"""
    if base_n is None or base_t is None:
        base_n, base_t = 0, ""
    install_watch(
        tab, site, base_n, base_t,
        sent_text=sent_text, timeout_ms=timeout_ms, resume=True,
    )
    return wait_reply(tab, site, timeout_ms)


# ---------------------------------------------------------------- 就绪与诊断

def wait_composer(tab: Tab, site: dict, timeout: float = 60.0) -> bool:
    """等待输入框出现（页面加载完）。出现登录墙立即返回 False。"""
    deadline = time.time() + timeout
    while time.time() < deadline:
        try:
            st = page_state(tab, site)
        except CdpError:
            time.sleep(0.5)
            continue
        if st.get("has"):
            return True
        if st.get("wall") and (st.get("text") or "") != "":
            return False
        time.sleep(0.5)
    return False


def wait_idle(tab: Tab, site: dict, settle: float = 1.0, max_seconds: float = 120.0) -> bool:
    """等上一轮回答完全结束，避免把残余流式内容误当成新回复。"""
    deadline = time.time() + max_seconds
    last = None
    stable = 0
    need = max(1, int(settle / 0.3))
    while time.time() < deadline:
        try:
            st = page_state(tab, site)
        except CdpError:
            time.sleep(0.3)
            continue
        key = (st.get("text"), st.get("count"), st.get("gen"))
        if not st.get("gen") and key == last:
            stable += 1
            if stable >= need:
                return True
        else:
            stable = 0
        last = key
        time.sleep(0.3)
    return True


def diagnose_page(tab: Tab, site: dict) -> str:
    """页面就绪但用不了时判断原因: ok / login / challenge / unavailable / network / other"""
    body = (
        "const info = " + _STATE_EXPR + ";\n"
        "const bodyText = (document.body ? document.body.innerText : '').slice(0, 3000);\n"
        "const challenge = /Just a moment|Verify you are human|Enable JavaScript and cookies|"
        "Checking your browser|Attention Required|人机验证|安全检查/i.test(bodyText)\n"
        "  || !!document.querySelector('#challenge-running, #cf-challenge-running, .cf-browser-verification, iframe[src*=\"challenge\"]');\n"
        "const unavailable = /isn.t currently supported in your country|not available in your country|"
        "unavailable in your (country|region)|当前地区不可用|暂不支持/i.test(bodyText);\n"
        "return { info: info, challenge: challenge, unavailable: unavailable,\n"
        "  err: location.href.indexOf('chrome-error') === 0,\n"
        "  bodyLen: (document.body ? document.body.innerText : '').trim().length };"
    )
    try:
        d = tab.evaluate(_js(site, body), timeout=15) or {}
    except CdpError:
        return "other"
    info = d.get("info") or {}
    if info.get("has"):
        return "ok"
    if d.get("challenge"):
        return "challenge"
    if d.get("unavailable"):
        return "unavailable"
    if d.get("err"):
        return "network"
    if info.get("wall"):
        return "login"
    if (d.get("bodyLen") or 0) < 30:
        return "network"
    return "other"


def fallback_reply_text(tab: Tab, site: dict, sent_text: str = "", max_len: int = 200) -> str:
    """回复选择器没抓到时的兜底：在页面上定位用户刚发的消息，取它之后最近的
    深层文本块作为回复正文候选。仅用于站点适配失效时的提示，不影响主路径。
    返回 '' 表示没找到合理候选。
    """
    sent = (sent_text or "").strip()[:30]
    body = (
        "const SENT = " + json.dumps(sent) + ";\n"
        # 找到用户消息节点（innerText 以 SENT 开头）作为锚点
        "const anchor = Array.from(document.querySelectorAll('div, p, article, section'))\n"
        "  .find((el) => SENT && (el.innerText || '').trim().startsWith(SENT));\n"
        "if (!anchor) return '';\n"
        # 锚点之后（document order）的深层文本块候选
        "const deep = [];\n"
        "for (const el of document.querySelectorAll('div, p, article, section, span, li')) {\n"
        "  if (anchor.compareDocumentPosition(el) & 4) continue;\n"  # 4=DOCUMENT_POSITION_FOLLOWING
        "  const t = (el.innerText || '').trim();\n"
        "  if (t.length < 20 || t === SENT) continue;\n"
        "  if (!(el.offsetWidth || el.offsetHeight || el.getClientRects().length)) continue;\n"
        "  // 深层：子节点中没有更长的文本块\n"
        "  let isDeep = true;\n"
        "  for (const c of el.children) {\n"
        "    if (((c.innerText || '').trim().length) > 40) { isDeep = false; break; }\n"
        "  }\n"
        "  if (!isDeep) continue;\n"
        "  deep.push(t);\n"
        "}\n"
        "if (!deep.length) return '';\n"
        # 取最后 5 块里最长的一段
        "const tail = deep.slice(-5);\n"
        "tail.sort((a, b) => b.length - a.length);\n"
        "return tail[0].slice(0, " + json.dumps(max_len * 10) + ");"
    )
    try:
        out = tab.evaluate(_js(site, body), timeout=10, retry=False)
    except CdpError:
        return ""
    return (out or "").strip()


def start_new_chat(tab: Tab, site: dict) -> str:
    payload = json.dumps({
        "SEL": site.get("new_chat", []),
        "TXT": site.get("new_chat_labels", ["New chat", "New conversation", "新对话", "新会话"]),
    })
    body = (
        "const C = " + payload + ";\n"
        "for (const s of C.SEL) {\n"
        "  const el = Array.from(document.querySelectorAll(s)).find(vis);\n"
        "  if (el) { el.click(); return 'click'; }\n"
        "}\n"
        "const all = () => Array.from(document.querySelectorAll('button, a, [role=\"button\"], [role=\"link\"]'));\n"
        "for (const pat of C.TXT) {\n"
        "  const el = all().find((b) => {\n"
        "    const label = (b.getAttribute('aria-label') || '') + ' ' + (b.textContent || '');\n"
        "    return vis(b) && label.indexOf(pat) >= 0;\n"
        "  });\n"
        "  if (el) { el.click(); return 'click'; }\n"
        "}\n"
        "location.reload();\n"
        "return 'reload';"
    )
    return str(tab.evaluate(_js(site, body), timeout=15) or "reload")


def probe(tab: Tab, site: dict) -> dict:
    """诊断页面元素（站点改版排障 / 新站点校准用）。"""
    body = (
        "const brief = (el) => (el.tagName || '') + (el.id ? '#' + el.id : '') +\n"
        "  (el.className && typeof el.className === 'string' ? '.' + el.className.split(' ').slice(0, 2).join('.') : '') +\n"
        "  ' :: ' + ((el.getAttribute && el.getAttribute('aria-label')) || el.placeholder || el.textContent || '').slice(0, 60);\n"
        "const grab = (sel) => Array.from(document.querySelectorAll(sel)).filter(vis);\n"
        "const editors = ['textarea', 'div[contenteditable=\"true\"]'].flatMap((s) => grab(s));\n"
        "const info = " + _STATE_EXPR + ";\n"
        # 回复容器候选：带 message/markdown 等特征属性的元素，用于校准 SITE['messages']
        "const msgCands = [];\n"
        "for (const el of document.querySelectorAll('div, article, section, p')) {\n"
        "  for (const a of (el.attributes || [])) {\n"
        "    if (/message|markdown|bubble|turn|response|assistant|prose|answer|reply/i.test(a.name + '=' + a.value)) {\n"
        "      msgCands.push(el.tagName.toLowerCase() + ' [' + a.name + '=' + JSON.stringify(String(a.value).slice(0, 50)) + ']' +\n"
        "        (typeof el.className === 'string' && el.className ? ' .' + el.className.split(' ').slice(0, 3).join('.') : ''));\n"
        "      break;\n"
        "    }\n"
        "  }\n"
        "}\n"
        "return { title: document.title, url: location.href, state: info,\n"
        "  inputs: editors.slice(-5).map(brief),\n"
        "  buttons: grab('button, a[href], [role=\"button\"]').slice(0, 25).map(brief),\n"
        "  msgCandidates: Array.from(new Set(msgCands)).slice(0, 20),\n"
        "  composer: SELS };"
    )
    return tab.evaluate(_js(site, body), timeout=30) or {}
