SITE = {
    "name": "grok",
    "title": "Grok",
    "url": "https://grok.com/",
    "headless_ok": True,  # 实测 headless 可正常加载（无 Cloudflare 拦截）
    "login_hint": (
        "Grok 需要登录（游客仅能发一条消息且不回复）。"
        "请 /open 调出浏览器登录 grok.com，然后重新发送即可。"
    ),
    # 2026-09 实测确认：textarea[aria-label="Ask Grok anything"]
    "input": [
        "textarea[aria-label=\"Ask Grok anything\"]",
        "textarea[aria-label*=\"Ask\"]",
        "div[contenteditable=\"true\"]",
    ],
    # 实测确认：button[data-testid="chat-submit"]
    "send_button": [
        "button[data-testid=\"chat-submit\"]",
        "button[aria-label=\"Submit\"]",
        "button[type=\"submit\"]",
    ],
    "gen": [
        "button[data-testid=\"stop-button\"]",
        "button[aria-label*=\"Stop\"]",
        "button[aria-label*=\"stop\"]",
    ],
    # 实测确认：用户消息 div[data-testid="user-message"]，助手消息 div[data-testid="assistant-message"]；
    # 助手气泡内：thinking 在 .thinking-container（应排除），正文在 div.response-content-markdown.markdown
    "messages": [
        {
            "items": "div[data-testid=\"assistant-message\"]",
            "text": ["div.response-content-markdown", "div.streamdown-chat-md", ".markdown", "div.prose"],
        },
        {
            "items": "div[data-testid=\"bot-message\"]",
            "text": ["div.response-content-markdown", ".markdown", "div.prose"],
        },
    ],
    "new_chat": [
        "a[href=\"/new\"]",
        "button[data-testid=\"new-chat\"]",
        "button[aria-label=\"New chat\"]",
        "button[aria-label=\"New conversation\"]",
    ],
    "new_chat_labels": ["New chat", "New conversation", "新对话"],
}