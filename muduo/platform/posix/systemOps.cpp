// =============================================================================
// file: platform/posix/systemOps.cpp
// module implementation: muduo.platform.posix.systemOps
//
// 作用:
//   实现 systemOps.cppm 中声明的进程/描述符级系统调用封装。
//
// 计划实现:
//   - createEventfd / notifyEventfd / consumeEventfd
//   - closeFd
//   - setNonBlockingAndCloseOnExec
//   - lastError / errorString
//
// 注意:
//   这是整个库中允许直接使用 eventfd、fcntl、close 的实现文件之一。
//
// TODO:
//   在此文件补全系统调用实现。
// =============================================================================

module muduo.platform.posix.systemOps;
