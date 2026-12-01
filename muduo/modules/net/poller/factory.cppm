// =============================================================================
// module: muduo.net.poller.factory
// file:   modules/net/poller/factory.cppm
//
// 作用:
//   具体 poller 的唯一选择点。根据 CMake 配置决定创建 epoll、poll 还是
//   select 后端，默认 epoll。
//
// 计划导出:
//   std::unique_ptr<Poller> createPoller(EventLoop* loop);
//
// 依赖:
//   muduo.net.poller
//   muduo.net.poller.epoll    (MUDUO_POLLER_EPOLL)
//   muduo.net.poller.poll     (MUDUO_POLLER_POLL)
//   muduo.net.poller.select   (MUDUO_POLLER_SELECT)
//
// 实现说明:
//   - 上面三个后端模块始终存在于源码树中，但本模块只 import 被选中的一个。
//   - CMake 选项 MUDUO_POLLER 会定义对应的 MUDUO_POLLER_* 宏：
//       cmake -DMUDUO_POLLER=epoll   (默认)
//       cmake -DMUDUO_POLLER=poll
//       cmake -DMUDUO_POLLER=select
//   - 只有本模块知道具体后端类型，EventLoop 通过 createPoller 使用它。
//   - 本模块 import 抽象接口和具体后端，但抽象接口不反向 import 本模块，
//     避免模块循环依赖。
//
// TODO:
//   补全条件 import 和 createPoller 返回逻辑。
// =============================================================================

export module muduo.net.poller.factory;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
