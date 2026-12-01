// =============================================================================
// file: platform/posix/selectOps.cpp
// module implementation: muduo.platform.posix.selectOps
//
// 作用:
//   实现 select 原始系统调用封装。
//
// 计划实现:
//   - fd_set 的 RAII 包装
//   - select(readSet, writeSet, exceptSet, timeoutMs)
//   - select 事件位与库内事件位的转换
//   - FD_SETSIZE 超限检查
//
// 注意:
//   这里只处理操作系统层，不保存 Channel，也不做回调分发。
//
// TODO:
//   在此文件补全 select 系统调用封装。
// =============================================================================

module muduo.platform.posix.selectOps;
