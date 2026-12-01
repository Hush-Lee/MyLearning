// =============================================================================
// module: muduo.net.timerId
// file:   modules/net/timerId.cppm
//
// 作用:
//   定时器句柄，用于取消由 EventLoop::runAfter / runEvery 创建的定时器。
//
// 计划导出:
//   class TimerId;
//     - 默认构造表示无效句柄
//     - explicit TimerId(uint64_t id)
//     - id() / operator bool()
//
// 依赖:
//   C++ 标准库：<cstdint>
//   TimerQueue 前置声明（friend）
//
// 实现说明:
//   - 只保存唯一 id，不暴露 Timer 内部结构。
//   - TimerQueue 通过 id 查找并删除定时器。
//
// TODO:
//   补全句柄类型声明。
// =============================================================================

export module muduo.net.timerId;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {
namespace net {
// TODO: 在此声明并导出本模块的类、函数和类型。
extern class Timer;
class TimerId {
      public:
	TimerId():(timer_(nullptr), sequence_(0) {}
	TimerId(Timer* timer, int64_t seq): timer_(timer), sequence_(seq){}
private:
	Timer* timer_;
	int64_t sequence_;
};
} //namespace net
} // namespace muduo
