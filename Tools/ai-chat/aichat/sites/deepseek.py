SITE = {
    "name": "deepseek",
    "title": "DeepSeek",
    "url": "https://chat.deepseek.com/",
    "headless_ok": True,
    "login_hint": "DeepSeek 需要登录。请在浏览器窗口中登录 chat.deepseek.com（/open 可调出窗口），然后重新发送即可。",
    "input": [
        "textarea#chat-input",
        "#chat-input textarea",
        "#chat-input [contenteditable=\"true\"]",
        "div#chat-input",
        "textarea[placeholder*=\"DeepSeek\"]",
        "div[contenteditable=\"true\"]#chat-input",
    ],
    "gen": [
        "button[aria-label*=\"Stop generating\"]",
        "button[aria-label*=\"stop generating\"]",
        "button[aria-label*=\"Stop\"]",
        "button[aria-label*=\"stop\"]",
    ],
    "messages": [
        {"items": "div.ds-markdown", "text": []},
        {"items": ".ds-chat-message--assistant", "text": ["div.ds-markdown", ".ds-markdown"]},
    ],
    "new_chat": [
        "a[aria-label=\"New chat\"]",
        "button[aria-label=\"New chat\"]",
        "a[aria-label=\"新对话\"]",
        "button[aria-label=\"新对话\"]",
    ],
    "new_chat_labels": ["新对话", "New chat", "新建对话", "New conversation"],
}
