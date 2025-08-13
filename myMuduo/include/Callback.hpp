#pragma once 
#include <memory>
#include <functional>
class TcpConnection;
class Buffer;
class TimeStamp;

using std::placeholders::_1;
using std::placeholders::_2;
using std::placeholders::_3;


using TcpConnectionPtr=std::shared_ptr<TcpConnection>;
using TimerCallback=std::function<void()>;
using ConnectionCallback=std::function<void(const TcpConnectionPtr&)>;
using CloseCallback=std::function<void(const TcpConnectionPtr&)>;
using WriteCompleteCallback=std::function<void(const TcpConnectionPtr&)>;
using HighWaterMarkCallback=std::function<void(const TcpConnectionPtr&,size_t)>;
using DefalutConnectionCallback=std::function<void(const TcpConnectionPtr&)>;

using MessageCallback=std::function<void(const TcpConnectionPtr&,Buffer*,TimeStamp)>;
