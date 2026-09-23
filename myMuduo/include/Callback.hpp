#pragma once 
#include <memory>
#include <functional>
class TcpConnection;
class Buffer;
class Timestamp;

using std::placeholders::_1;
using std::placeholders::_2;
using std::placeholders::_3;


using TcpConnectionPtr=std::shared_ptr<TcpConnection>;
using TimerCallback=std::function<void()>;
// [读码思考] 连接相关回调统一传 shared_ptr 而非裸引用/weak_ptr。谁负责延长连接寿命到回调结束？若回调里再异步持有 TcpConnectionPtr，生命周期图会怎样膨胀？MessageCallback 里 Buffer* 与 Timestamp 按值，又暗示了什么所有权与时效约定？
using ConnectionCallback=std::function<void(const TcpConnectionPtr&)>;
using CloseCallback=std::function<void(const TcpConnectionPtr&)>;
using WriteCompleteCallback=std::function<void(const TcpConnectionPtr&)>;
using HighWaterMarkCallback=std::function<void(const TcpConnectionPtr&,size_t)>;
using DefalutConnectionCallback=std::function<void(const TcpConnectionPtr&)>;

using MessageCallback=std::function<void(const TcpConnectionPtr&,Buffer*,Timestamp)>;
namespace muduo{
// [读码思考] 为 Connection/Message 提供 default 实现（空操作或丢弃），而不是强制用户设置。对比“构造时必须注入回调”的 API，缺省实现在测试与快速原型里省了什么？会不会掩盖“忘了设回调”的错误？
void defaultConnectionCallback(const TcpConnectionPtr& conn);
void defaultMessageCallback(const TcpConnectionPtr& conn,
                            Buffer* buffer,
                            Timestamp receiveTime);
}
