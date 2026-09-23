SITE = {
    "name": "mimo",
    "title": "MiMo",
    "url": "https://aistudio.xiaomimimo.com/#/c",  # MiMo Studio 的 MiMo Chat 路由
    "headless_ok": True,
    "login_hint": (
        "MiMo Studio 需要登录小米账号（未登录时输入框 placeholder 为 Sign in to continue chatting）。"
        "请 /open 调出浏览器登录 aistudio.xiaomimimo.com，然后重新发送即可。"
    ),
    # 聊天路由下唯一的 textarea 即输入框（已实测）
    "input": [
        "div[class*=\"composer\"] textarea",
        "div[class*=\"input-area\"] textarea",
        "textarea",
        "div[contenteditable=\"true\"]",
    ],
    # 登录后实测：发送按钮是 button[data-track-name="home_send_message"]
    "send_button": [
        "button[data-track-name=\"home_send_message\"]",
        "button[aria-label=\"Send\"]",
        "button[aria-label*=\"Send\"]",
        "button[data-testid*=\"send\"]",
        "button[type=\"submit\"]",
    ],
    "gen": [
        "button[data-track-name*=\"stop\"]",
        "button[aria-label*=\"Stop\"]",
        "button[aria-label*=\"stop\"]",
        "button[data-testid*=\"stop\"]",
    ],
    # 登录后实测：消息列表容器 div#message-list，AI 回复正文是 .markdown-prose；
    # 用户消息气泡是 div.relative.inline-block.whitespace-pre-wrap.rounded-lg（不含 .markdown-prose）
    "messages": [
        {
            "items": "div#message-list div.markdown-prose",
            "text": ["p"],
        },
        {
            "items": "div.markdown-prose",
            "text": ["p"],
        },
    ],
    "new_chat": [
        "button[aria-label=\"New conversation\"]",
        "button[aria-label=\"New chat\"]",
    ],
    "new_chat_labels": ["New conversation", "New chat", "新对话", "新建对话"],
}