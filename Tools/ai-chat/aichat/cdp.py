"""CDP 传输层：保活、探活、断线自动重连的 WebSocket 客户端。

设计目标 —— 连接永不"悄悄断开"：
- 读线程把 recv 超时当正常情况继续等待（旧实现空闲 2 分钟即误判断线）
- 心跳线程定期发 WebSocket ping 探活，半开连接及时发现
- call() 检测到连接失效时自动重连，并自动重新 attach 各页面会话，
  已持有的 Tab 对象继续可用，调用方几乎无感
- 非幂等调用（点击、键入）绝不自动重试，避免重复发送；由调用方决定
  "重发"还是"只等待回复"，保证消息不丢也不重
"""

import json
import threading
import time
import urllib.request

import websocket

PING_INTERVAL = 15.0


class CdpError(Exception):
    pass


class _TransportError(CdpError):
    """传输层错误：可能已重连恢复，但本次调用结果未知。"""


class CdpConnection:
    """浏览器级 CDP 连接（一个浏览器进程一条连接，页面会话在其上复用）。"""

    def __init__(self, port: int):
        self.port = port
        self._ws = None
        self._seq = 0
        self._lock = threading.Lock()        # 保护 _slots / _sessions / _seq
        self._send_lock = threading.Lock()
        self._conn_lock = threading.RLock()  # 串行化 建立/重建 连接
        self._slots = {}
        self._sessions = {}                  # target_id -> session_id
        self._closed = True
        self._reader_thread = None
        self._beat_thread = None
        self.connect()

    # ---------- 连接生命周期 ----------

    def _ws_url(self) -> str:
        with urllib.request.urlopen(
            f"http://127.0.0.1:{self.port}/json/version", timeout=3
        ) as r:
            return json.loads(r.read())["webSocketDebuggerUrl"]

    def connect(self, timeout: float = 20.0):
        """建立（或重建）连接并恢复所有页面会话。"""
        with self._conn_lock:
            if not self._closed and self._ws is not None:
                return  # 已被其他线程恢复
            deadline = time.time() + timeout
            last = None
            while time.time() < deadline:
                try:
                    ws = websocket.create_connection(
                        self._ws_url(), enable_multithread=True, max_size=None, timeout=5
                    )
                    break
                except Exception as e:
                    last = e
                    time.sleep(0.4)
            else:
                raise CdpError(f"连接 Chrome 失败: {last}")
            self._ws = ws
            self._closed = False
            self._fail_pending("连接已重建")
            self._reader_thread = threading.Thread(target=self._reader, daemon=True)
            self._reader_thread.start()
            self._beat_thread = threading.Thread(target=self._heartbeat, daemon=True)
            self._beat_thread.start()
            self._reattach_sessions()

    def _reattach_sessions(self):
        for target_id in list(self._sessions):
            try:
                self._attach_now(target_id)
            except CdpError:
                with self._lock:
                    self._sessions.pop(target_id, None)

    def _attach_now(self, target_id: str) -> str:
        r = self._call_now(
            "Target.attachToTarget", {"targetId": target_id, "flatten": True}, timeout=15
        )
        session_id = r.get("sessionId")
        if not session_id:
            raise CdpError(f"附加页面失败: {target_id}")
        with self._lock:
            self._sessions[target_id] = session_id
        return session_id

    def attach(self, target_id: str) -> str:
        with self._conn_lock:
            return self._attach_now(target_id)

    def session_for(self, target_id: str) -> str:
        with self._lock:
            return self._sessions.get(target_id)

    def detach(self, target_id: str):
        with self._lock:
            self._sessions.pop(target_id, None)

    def close(self):
        with self._conn_lock:
            self._closed = True
            self._fail_pending("连接已关闭")
            try:
                if self._ws is not None:
                    self._ws.close()
            except Exception:
                pass
            self._ws = None

    # ---------- 后台线程 ----------

    def _reader(self):
        ws = self._ws
        while True:
            try:
                raw = ws.recv()
            except websocket.WebSocketTimeoutException:
                continue  # 空闲是常态，不是断线
            except Exception:
                break
            if not raw:
                continue
            try:
                msg = json.loads(raw)
            except Exception:
                continue
            if isinstance(msg, dict) and "id" in msg:
                with self._lock:
                    slot = self._slots.pop(msg["id"], None)
                if slot:
                    slot["resp"] = msg
                    slot["ev"].set()
        # 真正断开：唤醒等待者并标记
        with self._conn_lock:
            if self._ws is ws:
                self._closed = True
        self._fail_pending("CDP 连接已断开")

    def _heartbeat(self):
        ws = self._ws
        while not self._closed and self._ws is ws:
            time.sleep(PING_INTERVAL)
            try:
                with self._send_lock:
                    ws.ping()
            except Exception:
                with self._conn_lock:
                    if self._ws is ws:
                        self._closed = True
                self._fail_pending("CDP 连接已断开")
                return

    def _fail_pending(self, reason: str):
        with self._lock:
            slots = list(self._slots.values())
            self._slots.clear()
        for slot in slots:
            slot["resp"] = {"_transport": reason}
            slot["ev"].set()

    def healthy(self) -> bool:
        if self._closed:
            return False
        try:
            self._call_now("Target.getVersion", {}, timeout=5)
            return True
        except CdpError:
            return False

    # ---------- 调用 ----------

    def call(
        self,
        method: str,
        params: dict = None,
        session_id: str = None,
        timeout: float = 60.0,
        retry: bool = True,
    ):
        """执行 CDP 调用。

        retry=True（默认，只读/幂等调用）：传输层出错会自动重连并重试一次。
        retry=False（点击、键入等有副作用的调用）：结果未知时直接抛错，
        由调用方决定如何处理，绝不悄悄执行第二次。
        """
        try:
            return self._call_now(method, params, session_id, timeout)
        except _TransportError as e:
            if not retry:
                raise CdpError(f"{method}: {e}（结果未知，不自动重试）") from e
            try:
                self.connect()
            except CdpError as e2:
                raise CdpError(f"{method}: {e}；重连失败: {e2}") from e
            try:
                return self._call_now(method, params, session_id, timeout)
            except _TransportError as e2:
                raise CdpError(f"{method}: {e2}") from e2

    def _call_now(self, method, params=None, session_id=None, timeout=60.0):
        params = params or {}
        with self._conn_lock:
            if self._closed or self._ws is None:
                raise _TransportError("CDP 连接已断开")
            with self._lock:
                self._seq += 1
                mid = self._seq
                slot = {"ev": threading.Event()}
                self._slots[mid] = slot
            msg = {"id": mid, "method": method, "params": params}
            if session_id:
                msg["sessionId"] = session_id
            try:
                with self._send_lock:
                    self._ws.send(json.dumps(msg))
            except Exception as e:
                with self._lock:
                    self._slots.pop(mid, None)
                self._closed = True
                raise _TransportError(f"发送失败: {e}")
        if not slot["ev"].wait(timeout):
            with self._lock:
                self._slots.pop(mid, None)
            raise CdpError(f"CDP 调用超时: {method}")
        resp = slot["resp"]
        if resp.get("_transport"):
            raise _TransportError(resp["_transport"])
        if "error" in resp:
            err = resp["error"]
            raise CdpError(f"{method} 错误: {err.get('message', err)}")
        return resp.get("result", {})


class Tab:
    """一个页面（target）的会话句柄；断线重连后仍然有效。"""

    def __init__(self, conn: CdpConnection, target_id: str, url: str = ""):
        self.conn = conn
        self.target_id = target_id
        self.url = url

    @property
    def session_id(self) -> str:
        return self.conn.session_for(self.target_id)

    def call(self, method: str, params: dict = None, timeout: float = 120.0, retry: bool = True):
        # 重试放在这一层：断线重连后页面会话（session id）会换新，
        # 必须重新解析，否则会报 "Session with given id not found"
        last = None
        attempts = 2 if retry else 1
        for attempt in range(attempts):
            session_id = self.session_id
            if not session_id:
                session_id = self.conn.attach(self.target_id)
            try:
                return self.conn.call(
                    method, params, session_id=session_id, timeout=timeout, retry=False
                )
            except CdpError as e:
                last = e
                if attempt + 1 >= attempts:
                    raise
                try:
                    self.conn.connect()
                    self.conn.attach(self.target_id)
                except CdpError:
                    pass
        raise last

    def evaluate(self, expression: str, timeout: float = 180.0, retry: bool = True):
        r = self.call(
            "Runtime.evaluate",
            {"expression": expression, "awaitPromise": True, "returnByValue": True},
            timeout=timeout,
            retry=retry,
        )
        if "exceptionDetails" in r:
            det = r["exceptionDetails"]
            text = det.get("text", "JS 异常")
            detail = det.get("exception", {})
            desc = detail.get("description") or ""
            raise CdpError(f"{text} {desc}".strip())
        return (r.get("result") or {}).get("value")
