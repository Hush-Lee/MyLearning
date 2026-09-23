SITE = {
    "name": "chatgpt",
    "title": "ChatGPT",
    "url": "https://chatgpt.com/",
    "headless_ok": False,  # Cloudflare 拦截无头浏览器，需真实窗口（窗口不必激活即可收发）
    "login_hint": "ChatGPT 需要登录。请在浏览器窗口中登录 chatgpt.com（/open 可调出窗口），然后重新发送即可。",
    "input": [
        "#prompt-textarea",
        "textarea#prompt-textarea",
        "div#prompt-textarea[contenteditable=\"true\"]",
        "#prompt-textarea [contenteditable=\"true\"]",
        "div[contenteditable=\"true\"]",
    ],
    "send_button": ["button[data-testid=\"send-button\"]", "button[aria-label*=\"Send prompt\"]"],
    "gen": [
        "button[data-testid=\"stop-button\"]",
        "button[aria-label=\"Stop generating\"]",
    ],
    "messages": [
        {
            "items": "[data-message-author-role=\"assistant\"]",
            "text": ["div.markdown", ".markdown", "article"],
        },
    ],
    "new_chat": [
        "button[data-testid=\"sidebar-reset-chat-button\"]",
        "a[data-testid=\"sidebar-reset-chat-button\"]",
    ],
    "new_chat_labels": ["New chat", "New conversation", "新对话", "新建对话"],
}
