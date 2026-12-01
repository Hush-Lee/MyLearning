// =============================================================================
// module: muduo.http.context
// file:   modules/http/httpContext.cppm
//
// 作用:
//   每条连接一个的 HTTP 增量解析器。从 Buffer 中读取数据，状态机解析
//   请求行、Header 和 Body，支持流水线请求。
//
// 计划导出:
//   class HttpContext;
//     - enum class ParseError
//     - std::expected<bool, ParseError> parseRequest(Buffer*, Timestamp)
//         true  = 收到完整请求
//         false = 需要更多数据
//         error = 请求非法
//     - request() / reset()
//     - static errorMessage(ParseError)
//
// 依赖:
//   muduo.http.request
//   muduo.net.buffer
//   muduo.base.timestamp
//   C++ 标准库：<expected>、<string_view>、<cstddef>
//
// 实现说明:
//   - 状态：RequestLine -> Headers -> Body -> Complete。
//   - 只支持 Content-Length；Transfer-Encoding: chunked 暂时返回错误。
//   - 限制 Header 总大小和 Body 大小，防止内存耗尽。
//   - 解析成功后保留 Buffer 中剩余字节，供下一条流水线请求使用。
//
// TODO:
//   补全状态机声明和 ParseError 枚举。
// =============================================================================

export module muduo.http.context;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
