// =============================================================================
// file: src/http/httpServer.cpp
// module implementation: muduo.http.server
//
// 作用:
//   实现基于 TcpServer 的简单 HTTP 服务器。
//
// 计划实现:
//   - 构造 TcpServer 并注册连接/消息回调
//   - onConnection：连接建立创建 HttpContext，断开时移除
//   - onMessage：循环解析请求，处理流水线
//   - handleRequest：调用 HttpCallback，序列化响应并发送
//   - 解析失败返回 400 并关闭连接
//   - 根据 keepAlive / closeConnection 决定是否 shutdown
//
// TODO:
//   在此文件补全 HttpServer 的实现。
// =============================================================================

module muduo.http.server;
