// =============================================================================
// module: muduo.net.poller
// file:   modules/net/poller/poller.cppm
//
// 作用:
//   I/O 复用抽象接口。EventLoop 只依赖本模块，不直接依赖 epoll / poll /
//   select 中的任何一个具体实现。
//
// 计划导出:
//   class Poller;
//     - using ChannelList = std::vector<Channel*>
//     - virtual Timestamp poll(int timeoutMs, ChannelList* activeChannels)
//     - virtual void updateChannel(Channel*)
//     - virtual void removeChannel(Channel*)
//     - virtual bool hasChannel(Channel*) const
//
// 依赖:
//   muduo.net.channel（前置声明）
//   muduo.base.timestamp
//   C++ 标准库：<vector>、<unordered_map>、<memory>
//
// 实现说明:
//   - 事件位由 muduo.net.channel 定义，具体 poller 负责与原生事件位互转。
//   - 基类保存 fd -> Channel* 映射；具体后端额外保存自己的 fd 容器。
//   - EventLoop 只面向本模块的抽象接口；实例由
//     muduo.net.poller.factory::createPoller 创建，实现“共同接口引用具体 poll”。
//
// TODO:
//   补全抽象类声明和公共成员。
// =============================================================================

export module muduo.net.poller;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
