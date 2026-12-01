// =============================================================================
// module: muduo.base.noncopyable
// file:   modules/base/noncopyable.cppm
//
// 作用:
//   提供禁止拷贝/移动的基类，统一表达“资源拥有者不可复制”的语义。
//
// 计划导出:
//   class noncopyable;
//     - 默认构造可用
//     - 拷贝构造 / 拷贝赋值 / 移动构造 / 移动赋值全部 = delete
//
// 依赖:
//   标准库（无需额外依赖）
//
// 实现说明:
//   Channel、TcpConnection、EventLoop、EventLoopThread、TcpServer、Acceptor
//   等生命周期由线程/事件循环控制的对象都应继承此基类。
//
// TODO:
//   补全 class 声明和删除函数声明。
// =============================================================================

export module muduo.base.noncopyable;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。
class noncopyable {
      public:
	noncopyable(const noncopyable &) = delete;
	noncopyable &operator=(const nocopyable &) = delete;
	noncopyable(noncopyable &&) = delete;
	noncopyable &operator=(noncopyable &&) = delete;

      protected:
	noncopyable() = default;
	~noncopyable() = default;
};
} // namespace muduo
