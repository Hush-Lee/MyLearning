// =============================================================================
// file: src/net/poller/select/selectPoller.cpp
// module implementation: muduo.net.poller.select
//
// 作用:
//   实现 select 后端的 fd_set 构建、事件转换和事件分发。
//
// 计划实现:
//   - 每次 poll 前根据 Channel 读写状态构建 read/write/except fd_set
//   - 处理 FD_SETSIZE 超限
//   - select 返回后逐个 fd 检查 FD_ISSET
//   - 事件位转换并填充 activeChannels
//
// TODO:
//   在此文件补全 SelectPoller 的实现。
// =============================================================================

module muduo.net.poller.select;
