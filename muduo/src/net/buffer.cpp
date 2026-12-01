// =============================================================================
// file: src/net/buffer.cpp
// module implementation: muduo.net.buffer
//
// 作用:
//   实现 Buffer 的读写索引管理、扩容、追加、取出和 readFd。
//
// 计划实现:
//   - retrieve / retrieveAll / retrieveAllAsString / retrieveAsString
//   - append / ensureWritableBytes
//   - hasWritten / unwrite
//   - readFd：调用 platform 的 readv，把数据读入可写区或临时栈缓冲区
//
// TODO:
//   在此文件补全 Buffer 的实现。
// =============================================================================

module muduo.net.buffer;
