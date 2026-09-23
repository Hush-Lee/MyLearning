#pragma once
#include <functional>
#include <memory>
template<typename CLASS, typename... ARGS>
class WeakCallback
{
 public:
  // [读码思考] 回调持有 weak_ptr 而不是 shared_ptr：若用 shared_ptr 绑定定时器/队列，对象会因回调链被“钉住”无法析构。WeakCallback 牺牲了什么（回调可能空转）？为何还要单独存 function_ 而不把成员函数指针+对象一起弱引用？
  WeakCallback(const std::weak_ptr<CLASS>& object,
               const std::function<void (CLASS*, ARGS...)>& function)
    : object_(object), function_(function)
  {
  }

  // Default dtor, copy ctor and assignment are okay

  void operator()(ARGS&&... args) const
  {
    std::shared_ptr<CLASS> ptr(object_.lock());
    // [读码思考] lock() 成功后裸指针 ptr.get() 传入 function_：回调执行期间对象由谁保证存活？若 function_ 里又把连接异步派发到别的线程，这层 weak_ptr 还防得住吗？
    if (ptr)
    {
      function_(ptr.get(), std::forward<ARGS>(args)...);
    }
    // else
    // {
    //   LOG_TRACE << "expired";
    // }
  }

 private:

  std::weak_ptr<CLASS> object_;
  std::function<void (CLASS*, ARGS...)> function_;
};

template<typename CLASS, typename... ARGS>
WeakCallback<CLASS, ARGS...> makeWeakCallback(const std::shared_ptr<CLASS>& object,
                                              void (CLASS::*function)(ARGS...))
{
  return WeakCallback<CLASS, ARGS...>(object, function);
}

template<typename CLASS, typename... ARGS>
WeakCallback<CLASS, ARGS...> makeWeakCallback(const std::shared_ptr<CLASS>& object,
                                              void (CLASS::*function)(ARGS...) const)
{
  return WeakCallback<CLASS, ARGS...>(object, function);
}
