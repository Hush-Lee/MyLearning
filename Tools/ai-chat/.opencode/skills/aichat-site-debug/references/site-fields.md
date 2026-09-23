# aichat/sites/*.py SITE 字段说明

`aichat/sites/<name>.py` 里每个文件导出一个 `SITE` 字典，引擎按字段操作对应网页。

## 通用字段

| 字段 | 类型 | 必填 | 说明 |
|------|------|------|------|
| `name` | str | 是 | 命令行用的名字（小写英文，`aichat <name>` / `/site <name>` / `aichat use <name>`） |
| `title` | str | 是 | 显示名（中文/品牌名），UI 里展示 |
| `url` | str | 是 | 聊天页完整 URL。带 hash 路由也行，如 `https://aistudio.xiaomimimo.com/#/c` |
| `headless_ok` | bool | 否（默认 false） | `true` 表示站点能用无头模式；`false` 直接开真实窗口（Cloudflare 拦截等） |
| `login_hint` | str | 是 | 站点自身限制（登录墙/地区限制）时打印的提示，告诉用户怎么 /open 登录 |

## 选择器字段（数组，依次尝试，取最后一个可见元素）

| 字段 | 选什么 | 顺序与回退 |
|------|--------|------------|
| `input` | 输入框（textarea / contenteditable div） | 优先带 `id`/`data-testid`/`aria-label` 的；最后兜底 `textarea` 或 `div[contenteditable="true"]` |
| `send_button` | 发送按钮 | 优先稳定的 `data-testid` / `aria-label`；**省略时自动走 CDP 真实回车键**（DeepSeek 等无按钮站点） |
| `gen` | 「正在生成」停止按钮 | 多个猜测都列上；找不到也没事，引擎还有文本静止 1.5s 的兜底判定 |
| `messages` | AI 回复容器 | 数组，每个元素是 `{items, text}`。`items` 匹配回复**条目**，`text` 是条目内可选的子选择器（用于排除 thinking / footer）；`texts()` 取 `items` 命中的最后一条的 innerText |
| `new_chat` | 新对话按钮 | 点击触发；找不到则用 labels 兜底 |
| `new_chat_labels` | 新对话按钮文字 | `[新对话, New chat, ...]`，按文字在页面上搜索 |

## `messages` 写法要点

- `items` 必须**只匹配 AI 回复**——不能匹配用户消息气泡。
  经验：用户气泡的 className 通常是 `whitespace-pre-wrap rounded-lg inline-block`，与回复的
  `markdown-prose` / `prose` / `markdown` 不同。优先用 `data-testid="user-message"` / `assistant-message` 区分。
- `text` 是 `items` 命中节点**内部**的子选择器，用于排除 thinking / related-questions /
  操作按钮区。从父往里钻一步最佳。
- 数组按"最可能命中 → 兜底"顺序排列，第一个命中的 `items` 就被采纳。
- 多个候选都要保留——站点改版时前面的挂了后面的能救命。