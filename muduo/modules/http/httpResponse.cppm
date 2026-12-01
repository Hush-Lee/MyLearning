// =============================================================================
// module: muduo.http.response
// file:   modules/http/httpResponse.cppm
//
// 作用:
//   表示一个 HTTP 响应，业务回调通过它设置状态码、Header 和 Body。
//
// 计划导出:
//   class HttpResponse;
//     - explicit HttpResponse(bool close = false)
//     - enum class StatusCode（常用状态码）
//     - setStatus / status / setStatusMessage / statusMessage
//     - setCloseConnection / closeConnection
//     - setContentType / addHeader / headers
//     - setBody / body
//     - appendToBuffer(Buffer*)   // 序列化为 HTTP 文本
//     - static statusMessageFor(int)
//
// 依赖:
//   muduo.net.buffer
//   C++ 标准库：<string>、<string_view>、<vector>、<utility>
//
// 实现说明:
//   - 序列化顺序：状态行 -> Content-Type -> 自定义 Header -> Content-Length
//     -> Connection -> 空行 -> Body。
//   - 未显式设置 Content-Length 时自动按 body 长度填充。
//   - closeConnection 决定响应头和连接后续行为。
//
// TODO:
//   补全类声明和 Header 容器类型。
// =============================================================================

export module muduo.http.response;

// 所有对外导出的 API 统一放在 namespace muduo 中。
export namespace muduo {

// TODO: 在此声明并导出本模块的类、函数和类型。

}  // namespace muduo
