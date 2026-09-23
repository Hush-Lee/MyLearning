from . import deepseek, gemini, chatgpt, grok, mimo

_SITES = {}
for _m in (deepseek, gemini, chatgpt, grok, mimo):
    _SITES[_m.SITE["name"]] = _m.SITE

DEFAULT = "deepseek"


def get(name: str) -> dict:
    try:
        return _SITES[name]
    except KeyError:
        raise KeyError(f"未知站点: {name}，可用: {list(_SITES)}")


def all_sites() -> list:
    return list(_SITES.values())


def keys() -> list:
    return list(_SITES.keys())
