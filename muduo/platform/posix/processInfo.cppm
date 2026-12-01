// =============================================================================
// module: muduo.platform.posix.processInfo
// file:   platform/posix/processInfo.cppm
//
// 作用:
//   进程信息查询，作为原版 muduo/base/ProcessInfo.h 的平台层替代。
//
// 计划导出:
//   namespace ProcessInfo {
//     pid_t pid();
//     uid_t uid() / euid() / gid() / egid();
//     std::string hostname();
//     std::string username();
//     std::string procStatus();
//     int maxOpenFiles();
//     std::string workingDir();
//   }
//
// 依赖:
//   POSIX <unistd.h>、<sys/types.h>、<pwd.h>、<sys/resource.h>
//   C++ 标准库：<string>
//
// 实现说明:
//   - 只在这里直接使用 getpid / getuid / gethostname / getpwuid 等系统调用。
//   - 供日志文件名、启动诊断、示例程序使用。
//
// TODO:
//   补全 ProcessInfo 接口。
// =============================================================================

export module muduo.platform.posix.processInfo;

// 平台内部 API 统一放在 namespace muduo::platform 中。
export namespace muduo::platform {

// TODO: 在此声明并导出本模块的平台接口。

}  // namespace muduo::platform
