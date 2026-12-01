// =============================================================================
// module: muduo.net.poller.poll
// file:   modules/net/poller/poll/pollPoller.cppm
//
// 作用:
//   POSIX poll 后端实现。使用 pollfd 数组监听 fd，适合不支持 epoll 的平台。
//
// 计划导出:
//   class PollPoller final : public Poller;
//     - poll(timeoutMs, activeChannels)
//     - updateChannel(Channel*)
//     - removeChannel(Channel*)
//
// 依赖:
//   muduo.net.poller
//   muduo.net.channel
//   muduo.platform.posix.pollOps
//
// 实现说明:
//   - 维护 std::vector<pollfd> 和 fd -> index 映射。
//   - Channel::index 表示 pollfd 数组下标。
//   - removeChannel 使用 swap-remove，并修正被移动 fd 的 index。
//   - 事件位映射：
//       Read  -> POLLIN | POLLPRI
//       Write -> POLLOUT
//       Error -> POLLERR | POLLNVAL
//       Close -> POLLHUP
//
// TODO:
//   补全类声明和 pollfd 容器成员。
// =============================================================================

export module muduo.net.poller.poll;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
