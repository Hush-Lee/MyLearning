SITE = {
    "name": "gemini",
    "title": "Gemini",
    "url": "https://gemini.google.com/app",
    "headless_ok": True,
    "login_hint": (
        "Gemini 需要登录 Google 账号，且站点自身有地区限制"
        "（部分地区会拒绝服务：发得出去但服务端不回）。"
        "请 /open 调出浏览器登录 gemini.google.com 确认页面可正常对话。"
    ),
    # 2026-09 新 UI（/app，Angular 重构）实测：输入区是 rich-textarea(Quill)
    "input": [
        "rich-textarea div.ql-editor",
        "div.ql-editor.textarea.new-input-ui",
        "div.ql-editor[contenteditable=\"true\"]",
        "div.text-input-field_textarea-inner [contenteditable=\"true\"]",
    ],
    # 实测确认：button[aria-label="Send message"]（Material icon button）
    "send_button": [
        "button[aria-label=\"Send message\"]",
        "button[aria-label=\"Send prompt\"]",
    ],
    "gen": [
        "button[aria-label=\"Stop\"]",
        "button[aria-label*=\"Stop generating\"]",
        "button[aria-label*=\"Pause\"]",
    ],
    # 新 UI 消息区是 infinite-scroller[data-test-id="chat-history-container"]；
    # 真实对话 turn 的节点名按新旧两代给出候选，不匹配时用 `aichat probe gemini` 校准
    "messages": [
        {
            "items": "infinite-scroller[data-test-id=\"chat-history-container\"] model-response",
            "text": ["message-content", ".markdown", "div.response-container", ".model-response-text"],
        },
        {
            "items": "infinite-scroller[data-test-id=\"chat-history-container\"] [data-test-id*=\"message\"]",
            "text": [".markdown", "message-content"],
        },
        {
            "items": "model-response",
            "text": ["message-content", ".model-response-text", ".markdown"],
        },
    ],
    "new_chat": [
        "gem-nav-list-item[data-test-id=\"new-chat-button\"] a",
        "a[aria-label=\"New chat\"]",
        "button[aria-label=\"New chat\"]",
    ],
    "new_chat_labels": ["New chat", "新对话"],
}
