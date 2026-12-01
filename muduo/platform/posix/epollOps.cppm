// =============================================================================
// module: muduo.platform.posix.epollOps
// file:   platform/posix/epollOps.cppm
//
// 作用:
//   对 Linux epoll 的原始系统调用做最小封装，供
//   muduo.net.poller.epoll 使用。
//
// 计划导出:
//   - EpollFd 创建/关闭
//   - EpollEvent 的轻量类型或事件位常量
//   - add / modify / remove(fd, events)
//   - wait(events, timeoutMs)
//   - 原始事件位 -> muduo 事件位的转换函数声明
//
// 依赖:
//   Linux <sys/epoll.h>；标准库 <span>、<vector>、<cstdint>
//
// 实现说明:
//   - 该模块只做系统调用与事件位翻译，不持有 Channel、不做回调分发。
//   - 业务分发逻辑放在 modules/net/poller/epoll/epollPoller.cppm。
//   - 非 Linux 平台不构建该模块；poller factory 通过 CMake 选项选择后端。
//
// TODO:
//   补全原始 epoll 封装接口。
// =============================================================================

export module muduo.platform.posix.epollOps;

// 平台内部 API 统一放在 namespace muduo::platform 中。
export namespace muduo::platform {

// TODO: 在此声明并导出本模块的平台接口。

}  // namespace muduo::platform
