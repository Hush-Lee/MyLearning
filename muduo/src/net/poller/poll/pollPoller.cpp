// =============================================================================
// file: src/net/poller/poll/pollPoller.cpp
// module implementation: muduo.net.poller.poll
//
// 作用:
//   实现 poll 后端的 fd 数组管理、事件转换和事件分发。
//
// 计划实现:
//   - updateChannel：追加或更新 pollfd
//   - removeChannel：swap-remove 并修正被移动 fd 的 index
//   - poll：poll 系统调用、事件位转换、填充 activeChannels
//
// TODO:
//   在此文件补全 PollPoller 的实现。
// =============================================================================

module muduo.net.poller.poll;
