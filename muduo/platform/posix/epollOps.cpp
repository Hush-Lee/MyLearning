// =============================================================================
// file: platform/posix/epollOps.cpp
// module implementation: muduo.platform.posix.epollOps
//
// 作用:
//   实现 epoll 原始系统调用封装。
//
// 计划实现:
//   - epoll_create1 / epoll_ctl / epoll_wait 的 RAII 或错误码封装
//   - epoll 事件位与库内事件位的转换
//   - epoll fd 的创建、关闭和错误处理
//
// 注意:
//   这里只处理操作系统层，不保存 Channel，也不做回调分发。
//
// TODO:
//   在此文件补全 epoll 系统调用封装。
// =============================================================================

module muduo.platform.posix.epollOps;
