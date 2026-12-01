// =============================================================================
// file: src/base/asyncLogging.cpp
// module implementation: muduo.base.asyncLogging
//
// 作用:
//   实现异步日志的后台线程、缓冲区交换、批量写入和退出 flush。
//
// 计划实现:
//   - start：启动后台线程
//   - append：写入前端缓冲区，必要时交换/唤醒
//   - 后端线程定时或缓冲区非空时写 LogFile
//   - stop：flush 剩余数据并 join
//   - 双缓冲/多缓冲减少锁竞争
//
// TODO:
//   在此文件补全 AsyncLogging 的实现。
// =============================================================================

module muduo.base.asyncLogging;
