// =============================================================================
// module: muduo.platform.posix.threadOps
// file:   platform/posix/threadOps.cppm
//
// 作用:
//   封装 Linux/POSIX 线程相关的系统调用，供 muduo.base.currentThread 使用。
//
// 计划导出:
//   namespace ThreadOps {
//     int tid();                              // gettid / syscall(SYS_gettid)
//     std::string name();                     // pthread_getname_np
//     void setName(std::string_view name);    // pthread_setname_np
//   }
//
// 依赖:
//   POSIX <pthread.h>、<unistd.h>、<sys/syscall.h>
//   C++ 标准库：<string>、<string_view>
//
// 实现说明:
//   - Linux 下 tid 使用 syscall(SYS_gettid) 或 gettid()。
//   - 线程名长度受平台限制，通常最多 15 字节。
//   - 只在这里直接使用 pthread 接口。
//
// TODO:
//   补全 ThreadOps 接口。
// =============================================================================

export module muduo.platform.posix.threadOps;

// 平台内部 API 统一放在 namespace muduo::platform 中。
export namespace muduo::platform {

// TODO: 在此声明并导出本模块的平台接口。

}  // namespace muduo::platform
