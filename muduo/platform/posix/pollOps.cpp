// =============================================================================
// file: platform/posix/pollOps.cpp
// module implementation: muduo.platform.posix.pollOps
//
// 作用:
//   实现 poll 原始系统调用封装。
//
// 计划实现:
//   - poll(fds, timeoutMs) 的封装
//   - poll 事件位与库内事件位的转换
//   - pollfd 容器的平台层表示
//
// 注意:
//   这里只处理操作系统层，不保存 Channel，也不做回调分发。
//
// TODO:
//   在此文件补全 poll 系统调用封装。
// =============================================================================

module muduo.platform.posix.pollOps;
