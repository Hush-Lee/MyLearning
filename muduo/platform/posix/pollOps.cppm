// =============================================================================
// module: muduo.platform.posix.pollOps
// file:   platform/posix/pollOps.cppm
//
// 作用:
//   对 POSIX poll 做最小封装，供 muduo.net.poller.poll 使用。
//
// 计划导出:
//   - PollFd 结构或等价的 fd + 事件位描述
//   - poll(fds, timeoutMs)
//   - 原始 poll 事件位 -> muduo 事件位的转换函数声明
//
// 依赖:
//   POSIX <poll.h>；标准库 <span>、<vector>
//
// 实现说明:
//   - 该模块只负责系统调用层，不保存 Channel 映射。
//   - 业务映射和 active channel 分发放在
//     modules/net/poller/poll/pollPoller.cppm。
//
// TODO:
//   补全原始 poll 封装接口。
// =============================================================================

export module muduo.platform.posix.pollOps;

// 平台内部 API 统一放在 namespace muduo::platform 中。
export namespace muduo::platform {

// TODO: 在此声明并导出本模块的平台接口。

}  // namespace muduo::platform
