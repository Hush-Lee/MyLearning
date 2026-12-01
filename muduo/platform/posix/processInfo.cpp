// =============================================================================
// file: platform/posix/processInfo.cpp
// module implementation: muduo.platform.posix.processInfo
//
// 作用:
//   实现进程 id、用户/组、hostname、proc 状态、文件描述符上限等查询。
//
// 计划实现:
//   - pid / uid / euid / gid / egid
//   - hostname / username
//   - procStatus：读取 /proc/self/status
//   - maxOpenFiles：getrlimit(RLIMIT_NOFILE)
//   - workingDir：getcwd
//
// TODO:
//   在此文件补全进程信息查询实现。
// =============================================================================

module muduo.platform.posix.processInfo;
