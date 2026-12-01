// =============================================================================
// file: src/base/currentThread.cpp
// module implementation: muduo.base.currentThread
//
// 作用:
//   实现当前线程 tid 缓存、线程名查询/设置、sleep 和 yield。
//
// 计划实现:
//   - thread_local 缓存 tid
//   - setName：截断到平台允许长度后调用平台模块
//   - name：读取当前线程名
//   - sleepFor / yield：转发 std::this_thread
//
// TODO:
//   在此文件补全 CurrentThread 的实现。
// =============================================================================

module muduo.base.currentThread;
