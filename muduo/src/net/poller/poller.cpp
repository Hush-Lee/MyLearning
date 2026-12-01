// =============================================================================
// file: src/net/poller/poller.cpp
// module implementation: muduo.net.poller
//
// 作用:
//   实现 Poller 抽象基类的公共部分。
//
// 计划实现:
//   - channels_ 映射的 hasChannel 查询
//   - assertInLoopThread 转发到 ownerLoop
//   - 公共析构/调试逻辑
//
// TODO:
//   在此文件补全 Poller 公共实现。
// =============================================================================

module muduo.net.poller;
