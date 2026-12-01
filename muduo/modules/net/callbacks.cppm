// =============================================================================
// module: muduo.net.callbacks
// file:   modules/net/callbacks.cppm
//
// 作用:
//   集中定义网络层回调类型和智能指针别名，避免各个模块重复声明，
//   同时减少模块之间的循环依赖。
//
// 计划导出:
//   using TcpConnectionPtr = std::shared_ptr<TcpConnection>;
//   using ConnectionCallback;
//   using MessageCallback;
//   using WriteCompleteCallback;
//   using CloseCallback;
//   using TimerCallback;
//   using NewConnectionCallback;
//
// 依赖:
//   C++ 标准库：<functional>、<memory>
//   前置声明：Buffer、InetAddress、Timestamp、TcpConnection
//
// 实现说明:
//   回调签名保持 muduo 风格：
//     ConnectionCallback(const TcpConnectionPtr&)
//     MessageCallback(const TcpConnectionPtr&, Buffer*, Timestamp)
//   这样 TcpConnection / TcpServer / HttpServer 可以共享同一套接口。
//
// TODO:
//   补全别名与类型声明。
// =============================================================================

export module muduo.net.callbacks;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
