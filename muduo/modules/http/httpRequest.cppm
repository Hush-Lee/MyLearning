// =============================================================================
// module: muduo.http.request
// file:   modules/http/httpRequest.cppm
//
// 作用:
//   表示一个已解析完成的 HTTP 请求，供业务回调读取。
//
// 计划导出:
//   class HttpRequest;
//     - enum class Method { Invalid, Get, Post, Head, Put, Delete, Options, Patch }
//     - enum class Version { Unknown, Http10, Http11 }
//     - method / setMethod / methodToString / methodFromString
//     - version / setVersion
//     - path / setPath / query / setQuery
//     - receiveTime / setReceiveTime
//     - getHeader / addHeader / headers
//     - body / setBody
//     - keepAlive()
//
// 依赖:
//   muduo.base.timestamp
//   C++ 标准库：<string>、<string_view>、<unordered_map>
//
// 实现说明:
//   - Header 名称统一按小写存储，实现大小写不敏感查找。
//   - keepAlive 根据 HTTP/1.1 默认长连接、HTTP/1.0 需显式 keep-alive 判断。
//   - 不保存原始请求行，解析后的 path/query 已拆开。
//
// TODO:
//   补全类声明和 HeaderMap 类型。
// =============================================================================

export module muduo.http.request;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
