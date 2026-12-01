// =============================================================================
// module: muduo
// file:   modules/muduo.cppm
//
// 作用:
//   库的总入口模块。使用方只需要 `import muduo;` 即可获得公共 API，
//   而不需要逐个 import 子模块。
//
// 计划导出:
//   - muduo.base.noncopyable
//   - muduo.base.timestamp
//   - muduo.base.logger
//   - muduo.base.currentThread
//   - muduo.base.blockingQueue
//   - muduo.base.boundedBlockingQueue
//   - muduo.base.fileUtil
//   - muduo.base.logFile
//   - muduo.base.asyncLogging
//   - muduo.base.threadPool
//   - muduo.net.callbacks
//   - muduo.net.buffer
//   - muduo.net.inetAddress
//   - muduo.net.socket
//   - muduo.net.channel
//   - muduo.net.timerId
//   - muduo.net.eventLoop
//   - muduo.net.eventLoopThread
//   - muduo.net.acceptor
//   - muduo.net.tcpConnection
//   - muduo.net.tcpServer
//   - muduo.http.request
//   - muduo.http.response
//   - muduo.http.server
//
// 说明:
//   这里只建立统一入口的模块骨架。具体 `export import` 列表在实现阶段补全。
//   所有公共 API 统一声明在 namespace muduo 中；平台内部 API 位于
//   namespace muduo::platform。platform 与具体 poller 默认不从这里导出。
// =============================================================================

export module muduo;
