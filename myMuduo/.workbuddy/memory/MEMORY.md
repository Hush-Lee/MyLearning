# myMuduo 项目长期笔记

## 项目定位
- 学习性质的 muduo 复刻，目的是**验证网络库本身**（EventLoop / Buffer / TcpServer）能否跑通，
  **不是**实现完整 HTTP 语义。判断"要不要补某个功能"时以此为准。
- HTTP 模块：`include/http/`（4 个 hpp）+ `lib/http/`（3 个 cpp），CMake 里单独编成 `HTTP_LIB`。

## 用户约定
- 修改代码时在改动处加 `Hush-Lee` 标记（`// [Hush-Lee] ...` 或文件头 `// Modified by Hush-Lee @ 日期`），
  并在关键分支加中文注释。用于区分本人代码与改动代码。
- `HttpRequest::swap()` 故意不交换 `query_`，这是有意为之（方便观察解析结果），**不要当 bug 修**。

## 已确立的设计决策
- **不解析请求体**。入站 POST / PUT 直接 405；任何方法只要 `Content-Length > 0` 直接 413；
  解析失败 400。三种情况一律短连接回完即关。
- 理由：`Buffer::readFd` 用 readv 恒把内核缓冲抽干 + vector 自动扩容，
  所以"等 body" 的结果不是 buffer 满，而是单连接把内存吃满。
- **强约束**：带请求体的请求被拒后必须关闭连接。因为 body 字节留在 inputBuffer 里没被消费，
  `context->reset()` 后会被当成下一条请求的请求行解析，必然 400。
  即本库不支持 keep-alive + 请求体，也不支持 pipeline。已在代码注释里写明。
- 读与解析的顺序：`TcpConnection::handleRead` 先 `readFd` 抽干内核缓冲，再调 `messageCallback_`。
  所以 body 是跟着头部一起进 buffer 的，解析只决定 `readIndex_` 推到哪儿。
- `kExpectBody` 是保留状态，目前无代码转入；分支内已补 `hasMore=false` 防死循环。

## 已知遗留问题（未修，等用户决定）
- **`sockets::accept` 误用 `LOG_SYSFATAL`**（SocketOps.cpp:102，原版 muduo 是 `LOG_SYSERR`）。
  `LOG_SYSFATAL` → `Logger(file,line,true)` → `impl_(FATAL,...)` → `~Logger` 里 `abort()`。
  后果：**任何 accept 错误都直接 abort 进程**，包括良性错误 EAGAIN / EINTR / EMFILE。
  它后面那个 `switch(savedErrno){ case EAGAIN: ... case EMFILE: errno=savedErrno; break; }`
  优雅分支是死代码；连带 `Acceptor::handleRead` 里 EMFILE + idleFd_ 的处理也全废。
- `TcpServer::newConnection` 拼连接名用的是 `ipPort_`（本端监听地址），
  原版 muduo 用 `peerAddr.toIpPort()`（对端地址）。功能仍唯一（靠 `#N`），但排查时看不出是哪个客户端。
- `TcpServer::threadPool()` 按值返回 `shared_ptr`，每次调用都动引用计数；应返回 `const&`。
- `TcpServer` 没有转发 `setHighWaterMarkCallback`，TcpConnection 有该接口但外部注册不了。
- `Acceptor::handleRead` 判的是 `connfd > 0`，应为 `>= 0`（fd 0 是合法 fd）。
- `SocketOps.cpp:96` `setNonBlockAndCloseOnExec(sockfd)` 应为 `connfd`；
  该段在 `#if VALGRIND||defined(NO_ACCEPT4)` 内，默认不编译，属潜伏 bug。
- `HttpResponse::appendToBuffer` 把 `Content-Length` 关在了 `else` 分支里（muduo 原版写法，非本项目引入）。
  **实测确认**（2026-09-11，打印真实响应字节）：
    close=true  → `Connection: close` + 头部，**无 Content-Length**，靠 EOF 定界（RFC 9112 §6.3 合法，能工作）
    close=false → `Content-Length: N` + `Connection: Keep-Alive`，正确
  即短连接响应缺 Content-Length，属"合法但不够好"。
  修法：把 Content-Length 挪出 if/else，两种情况下都发。
- `HttpResponse::addHeader` 不做 CRLF 校验，header 值里带 `\r\n` 可注入响应头。
- `processRequestLine` 里 `setQuery(question, space)` 把 `?` 也包进去了，
  导致 `test/test_http_parse.cpp` 的 `HttpParse.SimpleGet` 失败（期望 `x=1`，实际 `?x=1`）。
  改成 `setQuery(question + 1, space)` 即可，但需确认是否要动。
- `Buffer::makeSpace` 扩容走 `vector::resize`，会失效所有 peek() 指针 —— 不要把 peek() 跨调用缓存。
- `TcpConnection::highWaterMark_` 只作用于 outputBuffer，入站流量没有任何反压。
