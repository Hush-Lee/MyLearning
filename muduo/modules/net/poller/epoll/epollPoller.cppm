// =============================================================================
// module: muduo.net.poller.epoll
// file:   modules/net/poller/epoll/epollPoller.cppm
//
// 作用:
//   Linux epoll 后端实现。使用 epoll_create1 / epoll_ctl / epoll_wait，
//   把 Channel 事件映射为 epoll 事件，并分发 active channels。
//
// 计划导出:
//   class EpollPoller final : public Poller;
//     - poll(timeoutMs, activeChannels)
//     - updateChannel(Channel*)
//     - removeChannel(Channel*)
//
// 依赖:
//   muduo.net.poller
//   muduo.net.channel
//   muduo.platform.posix.epollOps
//
// 实现说明:
//   - 维护 epoll fd 和 std::vector<epoll_event>。
//   - Channel::index 表示状态：new / added / deleted。
//   - Channel 事件位映射：
//       Read  -> EPOLLIN | EPOLLPRI | EPOLLRDHUP
//       Write -> EPOLLOUT
//       Error -> EPOLLERR
//       Close -> EPOLLHUP
//   - 只支持 Linux；其他平台通过 CMake 选择 poll/select 后端。
//
// TODO:
//   补全类声明和事件映射函数声明。
// =============================================================================

export module muduo.net.poller.epoll;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
