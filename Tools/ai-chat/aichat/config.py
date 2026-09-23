"""配置与状态：运行模式、目录、端口。"""

import json
import os
from pathlib import Path

DEFAULT_SITE = "deepseek"
DEFAULT_PORT = 9222

MODES = ("auto", "headless", "window")


def base_dir() -> Path:
    env = os.environ.get("AICHAT_HOME")
    if env:
        root = Path(env)
    else:
        root = Path(os.environ.get("XDG_CONFIG_HOME", Path.home() / ".config"))
        root = root / "aichat"
    root.mkdir(parents=True, exist_ok=True)
    return root


def profile_dir() -> Path:
    env = os.environ.get("AICHAT_PROFILE")
    d = Path(env) if env else base_dir() / "chrome-profile"
    d.mkdir(parents=True, exist_ok=True)
    return d


def state_file() -> Path:
    return base_dir() / "state.json"


def load_state() -> dict:
    try:
        return json.loads(state_file().read_text())
    except Exception:
        return {}


def save_state(state: dict) -> None:
    state_file().write_text(json.dumps(state, indent=2, ensure_ascii=False))


def get_port() -> int:
    return int(os.environ.get("AICHAT_PORT", DEFAULT_PORT))


def is_wayland() -> bool:
    return bool(os.environ.get("WAYLAND_DISPLAY"))


def is_x11() -> bool:
    return not is_wayland()


def mode_pref() -> str:
    """浏览器模式偏好：

    - auto（默认）：站点声明 headless 可用时用无头模式，否则直接开真实窗口
    - headless：尽量无头；站点用不了时仍会自动升级到真实窗口
    - window：始终真实窗口

    环境变量 AICHAT_MODE 优先；AICHAT_HEADLESS=1/0 为旧版兼容写法。
    """
    env = os.environ.get("AICHAT_MODE")
    if env in MODES:
        return env
    hl = os.environ.get("AICHAT_HEADLESS")
    if hl is not None:
        return "headless" if hl in ("1", "true", "yes") else "window"
    if os.environ.get("AICHAT_BACKGROUND", "1") in ("0", "false", "no"):
        return "window"  # 旧版 AICHAT_BACKGROUND=0 ⇒ 可见窗口
    saved = load_state().get("mode_pref")
    return saved if saved in MODES else "auto"


def set_mode_pref(mode: str) -> None:
    if mode not in MODES:
        raise ValueError(f"未知模式: {mode}，可用: {MODES}")
    st = load_state()
    st["mode_pref"] = mode
    save_state(st)


def park_enabled() -> bool:
    """窗口模式下是否把浏览器窗口收起来（Hyprland special 工作区 / X11 屏幕外）。"""
    return os.environ.get("AICHAT_PARK", "1") in ("1", "true", "yes")
