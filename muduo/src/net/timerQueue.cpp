// =============================================================================
// file: src/net/timerQueue.cpp
// module implementation: muduo.net.timerQueue
//
// 作用:
//   实现定时器容器的添加、取消、到期扫描和重复定时器重排。
//
// 计划实现:
//   - addTimer：插入 map 并唤醒 EventLoop
//   - cancel：按 TimerId 删除
//   - timeUntilNext：返回下一次 poll 超时毫秒数
//   - runExpired：收集到期定时器、重排重复定时器、执行回调
//   - mutex 保护跨线程添加/取消
//
// TODO:
//   在此文件补全 TimerQueue 的实现。
// =============================================================================

module muduo.net.timerQueue;
