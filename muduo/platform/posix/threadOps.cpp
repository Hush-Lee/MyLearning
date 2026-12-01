// =============================================================================
// file: platform/posix/threadOps.cpp
// module implementation: muduo.platform.posix.threadOps
//
// 作用:
//   实现线程 tid、线程名读取和设置。
//
// 计划实现:
//   - tid：Linux gettid / syscall(SYS_gettid)
//   - name：pthread_getname_np
//   - setName：pthread_setname_np，处理长度限制
//
// TODO:
//   在此文件补全线程系统调用实现。
// =============================================================================

module muduo.platform.posix.threadOps;
