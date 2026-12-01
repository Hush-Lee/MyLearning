// =============================================================================
// module: muduo.net.channel
// file:   modules/net/channel.cppm
//
// 作用:
//   把一个 fd 和它关心的事件、回调绑定起来。Channel 是 EventLoop 与
//   Poller 之间的最小调度单元。
//
// 计划导出:
//   class Channel;
//     - 事件位：None / Read / Write / Error / Close
//     - setReadCallback / setWriteCallback / setCloseCallback / setErrorCallback
//     - enableReading / disableReading / enableWriting / disableWriting / disableAll
//     - handleEvent(Timestamp)
//     - tie(shared_ptr<void>)   // 生命周期保护
//     - fd / events / revents / index
//     - remove()
//
// 依赖:
//   muduo.base.noncopyable
//   muduo.base.timestamp
//   C++ 标准库：<functional>、<memory>
//   EventLoop 前置声明
//
// 实现说明:
//   - 库内使用自定义事件位，具体 Poller 负责映射到 epoll/poll/select。
//   - index 由具体 Poller 使用，表示自身容器中的位置/状态。
//   - tie 防止 TcpConnection 在回调执行期间被销毁。
//
// TODO:
//   补全事件位、类声明和回调成员。
// =============================================================================

export module muduo.net.channel;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
