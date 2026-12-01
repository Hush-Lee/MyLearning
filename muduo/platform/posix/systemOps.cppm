// =============================================================================
// module: muduo.platform.posix.systemOps
// file:   platform/posix/systemOps.cppm
//
// 作用:
//   封装与事件循环基础设施相关的 POSIX 系统调用。
//
// 计划导出:
//   - createEventfd()      // Linux 下用 eventfd 唤醒 EventLoop
//   - notifyEventfd(int)   // 跨线程唤醒
//   - consumeEventfd(int)  // 清空唤醒计数
//   - closeFd(int) noexcept
//   - setNonBlockingAndCloseOnExec(int fd)
//   - lastError() / errorString(int)
//
// 依赖:
//   POSIX <unistd.h>、<sys/eventfd.h>、<fcntl.h>、<cerrno>
//
// 实现说明:
//   - 仅这里可以直接使用 eventfd / fcntl / close。
//   - 未来移植到其他平台时，在 platform/ 下新增对应目录，
//     核心模块不需要修改。
//
// TODO:
//   补全函数声明和平台差异说明。
// =============================================================================

export module muduo.platform.posix.systemOps;

// 平台内部 API 统一放在 namespace muduo::platform 中。
export namespace muduo::platform {

// TODO: 在此声明并导出本模块的平台接口。

}  // namespace muduo::platform
