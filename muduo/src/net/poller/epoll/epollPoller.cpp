// =============================================================================
// file: src/net/poller/epoll/epollPoller.cpp
// module implementation: muduo.net.poller.epoll
//
// 作用:
//   实现 epoll 后端的注册、修改、删除和事件分发。
//
// 计划实现:
//   - 创建 epoll fd 和 events 缓冲
//   - updateChannel：EPOLL_CTL_ADD / MOD / DEL
//   - removeChannel：删除并清理 channels_ 映射
//   - poll：epoll_wait、事件位转换、填充 activeChannels
//   - Channel::index 状态：new / added / deleted
//
// TODO:
//   在此文件补全 EpollPoller 的实现。
// =============================================================================

module muduo.net.poller.epoll;
