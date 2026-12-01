// =============================================================================
// module: muduo.http.server
// file:   modules/http/httpServer.cppm
//
// 作用:
//   用通用 muduo 接口（TcpServer + Buffer + 回调）实现的简单 HTTP 服务器。
//   只负责 HTTP 协议层，不包含具体业务路由。
//
// 计划导出:
//   class HttpServer;
//     - using HttpCallback = std::function<void(const HttpRequest&, HttpResponse*)>
//     - HttpServer(EventLoop*, const InetAddress& listenAddr, string name)
//     - setHttpCallback(HttpCallback)
//     - start() / stop()
//     - getLoop()
//
// 依赖:
//   muduo.net.tcpServer
//   muduo.net.tcpConnection
//   muduo.net.buffer
//   muduo.http.context
//   muduo.http.request
//   muduo.http.response
//   C++ 标准库：<functional>、<unordered_map>、<memory>、<string>
//
// 实现说明:
//   - 连接建立时为该连接创建 HttpContext，断开时移除。
//   - onMessage 中循环 parseRequest，处理流水线；解析失败返回 400 并关闭。
//   - 每次请求构造 HttpResponse，调用用户 HttpCallback，再序列化发送。
//   - 根据 HttpRequest::keepAlive 和 HttpResponse::closeConnection 决定
//     shutdown 还是继续复用连接。
//   - HEAD 请求和默认 404 响应由该层处理。
//
// TODO:
//   补全类声明、连接处理函数声明和上下文容器。
// =============================================================================

export module muduo.http.server;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
