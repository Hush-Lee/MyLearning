add_library(muduo STATIC)
add_library(muduo::muduo ALIAS muduo)

target_sources(muduo
    PUBLIC
        FILE_SET CXX_MODULES
        BASE_DIRS ${CMAKE_CURRENT_SOURCE_DIR}
        FILES
            muduo.cppm
            base/noncopyable.cppm
            base/timestamp.cppm
            base/logger.cppm
            base/currentThread.cppm
            base/blockingQueue.cppm
            base/boundedBlockingQueue.cppm
            base/fileUtil.cppm
            base/logFile.cppm
            base/asyncLogging.cppm
            base/threadPool.cppm
            net/callbacks.cppm
            net/timer.cppm
            net/buffer.cppm
            net/inetAddress.cppm
            net/socket.cppm
            net/channel.cppm
            net/timerId.cppm
            net/timerQueue.cppm
            net/eventLoop.cppm
            net/eventLoopThread.cppm
            net/acceptor.cppm
            net/tcpConnection.cppm
            net/tcpServer.cppm
            net/poller/poller.cppm
            net/poller/factory.cppm
            net/poller/epoll/epollPoller.cppm
            net/poller/poll/pollPoller.cppm
            net/poller/select/selectPoller.cppm
            http/httpRequest.cppm
            http/httpResponse.cppm
            http/httpContext.cppm
            http/httpServer.cppm
)

target_link_libraries(muduo PUBLIC muduo::platform)
target_compile_features(muduo PUBLIC cxx_std_23)

# Optional macro compatibility layer. Macros cannot be exported from modules,
# so LOG_* macros live in a normal header under compat/.
target_include_directories(muduo PUBLIC ${PROJECT_SOURCE_DIR}/compat)
target_sources(muduo PRIVATE ${PROJECT_SOURCE_DIR}/compat/muduo/base/logging.hpp)

if(MUDUO_POLLER STREQUAL "epoll")
    target_compile_definitions(muduo PUBLIC MUDUO_POLLER_EPOLL=1)
elseif(MUDUO_POLLER STREQUAL "poll")
    target_compile_definitions(muduo PUBLIC MUDUO_POLLER_POLL=1)
elseif(MUDUO_POLLER STREQUAL "select")
    target_compile_definitions(muduo PUBLIC MUDUO_POLLER_SELECT=1)
endif()
