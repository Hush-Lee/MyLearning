// =============================================================================
// module: muduo.net.buffer
// file:   modules/net/buffer.cppm
//
// 作用:
//   可增长的字节缓冲区，管理 readerIndex / writerIndex，是 TcpConnection
//   输入输出和 HTTP 增量解析的基础。
//
// 计划导出:
//   class Buffer;
//     - readableBytes / writableBytes / prependableBytes
//     - peek / readableSpan / writableSpan
//     - retrieve / retrieveAll / retrieveAllAsString
//     - append(std::string_view) / append(const char*, size_t)
//     - ensureWritableBytes
//     - beginWrite / hasWritten / unwrite
//     - readFd(int fd, int* savedErrno)
//
// 依赖:
//   C++ 标准库：<vector>、<string>、<string_view>、<span>
//   平台模块：muduo.platform.posix.socketOps（readv）
//
// 实现说明:
//   - 默认使用 std::vector<char> 作为底层存储。
//   - 读取时优先使用 readv，减少一次内存拷贝。
//   - HTTP 解析器通过 peek/retrieve 直接消费缓冲区，避免整包字符串拷贝。
//
// TODO:
//   补全类声明和成员布局。
// =============================================================================

export module muduo.net.buffer;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
