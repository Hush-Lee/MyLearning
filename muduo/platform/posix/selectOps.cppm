// =============================================================================
// module: muduo.platform.posix.selectOps
// file:   platform/posix/selectOps.cppm
//
// 作用:
//   对 POSIX select 做最小封装，供 muduo.net.poller.select 使用。
//
// 计划导出:
//   - FdSet 的 RAII 包装（避免 fd_set 泄漏到上层）
//   - select(readSet, writeSet, exceptSet, timeoutMs)
//   - 原始 select 事件位 -> muduo 事件位的转换函数声明
//
// 依赖:
//   POSIX <sys/select.h>；标准库 <span>、<vector>
//
// 实现说明:
//   - select 有 FD_SETSIZE 上限，poller 层需要显式报告超限的 fd。
//   - 该模块只负责系统调用层，不保存 Channel 映射。
//
// TODO:
//   补全原始 select 封装接口。
// =============================================================================

export module muduo.platform.posix.selectOps;

// 平台内部 API 统一放在 namespace muduo::platform 中。
export namespace muduo::platform {

// TODO: 在此声明并导出本模块的平台接口。

}  // namespace muduo::platform
