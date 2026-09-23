# aichat —— 在 Shell 里驱动浏览器网页 AI 对话

通过 Chrome DevTools 协议（CDP）接管本机 Chrome，直接操作 chatgpt.com / grok.com / chat.deepseek.com / gemini.google.com / aistudio.xiaomimimo.com（MiMo Studio）网页版，在 Shell 中完成连续对话，无需 API Key。

依赖：仅 `websocket-client`（+ 系统已装 Chrome/Chromium）。Python ≥ 3.9。

## 两条设计保证

**1. 对话不在中间断开**
- CDP 连接带心跳保活，空闲多久都不会误判断线；连接失效自动重连并恢复页面会话
- 回复监视器跑在页面里且不用任何 JS 定时器（MutationObserver + 采样判定），
  即使连接中断几分钟、窗口被收起（后台定时器被 Chrome 节流也无所谓），回复照常完整捕获
- 出错恢复时严格区分「消息未发出 → 重发」「可能已发出 → 只等待，绝不重发」，消息不丢也不重

**2. 浏览器窗口不需要保持激活**
- 键入（`Input.insertText`）、点击、真实回车键（`Input.dispatchKeyEvent`）全部走 CDP，
  窗口最小化、收进别的工作区、压根没显示，都能正常发送
- Hyprland 下浏览器窗口直接开在隐藏的 `special:aichat` 工作区，启动不弹窗、不抢焦点；
  中途新建标签页若被 Chrome 抢走焦点，会自动把焦点还给你原来的窗口
- 需要登录/排查时 `/open` 调出窗口，完事 `/hide` 收起

## 安装与首次使用

```bash
cd ai-chat
./aichat-launcher list    # 也可 python3 -m aichat list
./aichat-launcher use deepseek   # 选择 AI 网页（记忆化，之后无需再指定）
./aichat-launcher         # 进入连续对话 REPL
```

首次运行会用独立配置目录 `~/.config/aichat/chrome-profile` 启动 Chrome，登录态持久保存。
需要登录时用 `/open` 调出窗口登录，然后 `/hide` 收起即可。

快捷方式（可选）：`ln -s $(pwd)/aichat-launcher ~/.local/bin/aichat`

## 用法

```bash
aichat                     # 交互式连续对话（REPL）
aichat <site>              # 直接进入指定站点对话（chatgpt/grok/deepseek/gemini/mimo）
echo "帮我写个快排" | aichat   # 单发模式（管道）
aichat use <site>          # 切换站点
aichat list                # 查看站点
aichat mode [auto|headless|window]  # 查看/设置浏览器模式
aichat probe [site]        # 诊断页面元素（站点改版排障用）
```

REPL 内命令：`/new` 新对话 · `/site <名>` 切站 · `/sites` 列表 · `/open` 显示浏览器窗口 ·
`/hide` 收起窗口 · `/mode` 查看/切换模式 · `/login` 登录提示 · `/help` · `/quit`

支持 readline：↑/↓ 历史、Tab 补全命令、Ctrl-A/E 跳行首尾。等待回复时按 Ctrl+C 只中断等待，不退出。

### 浏览器模式

| 模式 | 说明 |
|------|------|
| `auto`（默认） | 站点声明能用无头就无头（deepseek/gemini），否则直接开真实窗口（chatgpt） |
| `headless` | 尽量无头；页面用不了时仍会自动升级到真实窗口 |
| `window` | 始终真实窗口 |

无头模式不够用（站点拦截无头浏览器、需要登录、页面差异）时会**自动切换到真实窗口**继续，
不需要改环境变量重启。模式只升级不降级，切换站点不会反复重启浏览器。

环境变量：

| 环境变量 | 默认值 | 说明 |
|---------|--------|------|
| `AICHAT_MODE` | `auto` | `auto` / `headless` / `window` |
| `AICHAT_PARK` | `1` | 窗口模式下把浏览器收起（Hyprland special 工作区 / X11 屏幕外） |
| `AICHAT_PORT` | `9222` | 调试端口 |
| `CHROME_BIN` | 自动探测 | 指定浏览器 |
| `AICHAT_HOME` / `AICHAT_PROFILE` | `~/.config/aichat` | 自定义配置/用户目录 |

旧变量 `AICHAT_HEADLESS` / `AICHAT_BACKGROUND` 仍然兼容。

### Hyprland 相关

- 浏览器窗口开在隐藏的命名特殊工作区 `special:aichat`，可用
  `hyprctl dispatch togglespecialworkspace aichat` 自己查看，或在 aichat 里 `/open`
- 启动前会注册窗口规则（`no_initial_focus` + `workspace special:aichat silent`），
  兼容 Hyprland 0.55+（Lua）与旧版（hyprlang）。`hyprctl reload` 可清除运行期注册的规则
- 其他环境：Sway/i3 用 scratchpad；X11 移出屏幕；均无需窗口激活即可收发

长回复自动分页显示（终端下）：先显示一屏，按 **空格** 看下一页，按 **q** 提前结束；
输出重定向到文件/管道时不分页、直接完整输出。

单条消息最长等待 5 分钟；`/quit` 后浏览器保留（下次秒连）。

## 工作原理

- 启动 Chrome：`--class=aichat-browser --remote-debugging-port=9222 --user-data-dir=~/.config/aichat/chrome-profile`
  （无头模式加 `--headless=new` + 正常 UA 防 Cloudflare 误判）
- 每条消息：JS 聚焦输入框 → 清空 → `Input.insertText` 真实键入 → 触发发送
  （React onClick / 按钮点击 / CDP 真实回车键 / 合成回车事件，逐个尝试并验证「确实发出」才返回）
- 完成判定：页面内 MutationObserver 记录「最后文本 / 最后变化时刻」，
  取状态时实时计算「文本静止 ≥ 1.5s 且停止生成」即完成——**不依赖定时器**，后台节流无效
- 断线恢复：连接层自动重连重挂会话；页面被刷新/浏览器重启则按「可能已发出」处理，只等待不重发
- 站点适配（选择器）在 `aichat/sites/*.py` 的 `SITE` 字典中，网站改版后编辑即可，无需改引擎

## 添加 / 校准站点

新增站点只需两步（纯配置，不碰引擎）：

1. 新建 `aichat/sites/<名字>.py`：

```python
SITE = {
    "name": "kimi",                    # aichat kimi / /site kimi
    "title": "Kimi",                   # 显示名
    "url": "https://www.kimi.com/",
    "headless_ok": True,               # False = 无头会被拦（如 Cloudflare），直接用真实窗口
    "login_hint": "Kimi 需要登录。请 /open 调出浏览器登录后重试。",
    "input": ["div[contenteditable=\"true\"]#chat-input"],  # 输入框选择器（取最后一个可见的）
    "send_button": ["button[data-testid=\"send-button\"]"],  # 可省略 → 自动用 CDP 真实回车键
    "gen": ["button[aria-label*=\"Stop\"]"],                 # 「正在生成」停止按钮
    "messages": [{"items": "div.assistant-message",          # 回复容器（取最后一条）
                  "text": ["div.markdown"]}],                # 条目内正文子选择器
    "new_chat": ["button[aria-label=\"New chat\"]"],
    "new_chat_labels": ["新对话", "New chat"],
}
```

2. 在 `aichat/sites/__init__.py` 里 `import` 并加入 `_SITES` 循环元组。

**校准选择器**：`aichat probe <名字>` 会打印输入框候选、可点击元素、**回复容器候选**
（页面上带 message/markdown/bubble 等特征属性的元素），照着填 `input` / `messages` 即可。
`probe` 只诊断、不切换当前站点。站点改版后排障同样用它。

## 自测

```bash
python3 tests/test_mock.py all   # 离线跑本地 mock 聊天页，覆盖发送/回车键/长消息/
                                 # 空闲保活/中途断线恢复/Hyprland 窗口管理（14+ 项断言）
```

## 已知限制

- 依赖网页 DOM：站点改版可能导致选择器失效，用 `aichat probe` 查看诊断并调整 `aichat/sites/*.py`
- 站点自身限制无法绕过：地区不可用（如 Gemini 在部分地区）、需要登录
  （ChatGPT / DeepSeek / Grok / MiMo；Grok 游客仅能发一条且不回复，MiMo 需小米账号）
- X11 下窗口移出屏幕实现"隐身"，但新建标签页抢焦点后无法自动还焦点（Hyprland/Sway 可以）
- 登录窗口操作需人工完成：`/open` → 登录 → `/hide`
