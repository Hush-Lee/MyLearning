// =============================================================================
// module: muduo.net.poller.select
// file:   modules/net/poller/select/selectPoller.cppm
//
// 作用:
//   POSIX select 后端实现。兼容性最好，但有 FD_SETSIZE 限制。
//
// 计划导出:
//   class SelectPoller final : public Poller;
//     - poll(timeoutMs, activeChannels)
//     - updateChannel(Channel*)
//     - removeChannel(Channel*)
//
// 依赖:
//   muduo.net.poller
//   muduo.net.channel
//   muduo.platform.posix.selectOps
//
// 实现说明:
//   - 每次 poll 前根据 Channel 的读写状态重建 read/write/except fd_set。
//   - fd 超过 FD_SETSIZE 时必须显式报错，不能静默忽略。
//   - select 返回后逐个 fd 检查 FD_ISSET，生成库内事件位。
//
// TODO:
//   补全类声明和 fd_set 使用方式说明。
// =============================================================================

export module muduo.net.poller.select;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
