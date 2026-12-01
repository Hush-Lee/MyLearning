// =============================================================================
// file: src/http/httpContext.cpp
// module implementation: muduo.http.context
//
// 作用:
//   实现 HTTP 请求的增量解析状态机。
//
// 计划实现:
//   - 从 Buffer 中查找 CRLF，解析请求行
//   - 解析 Header，识别 Content-Length / Transfer-Encoding
//   - 根据 Content-Length 读取 Body
//   - 限制 Header/Body 大小
//   - 返回 std::expected<bool, ParseError>
//   - 解析完成后保留剩余字节，支持流水线请求
//   - reset 清理当前请求状态
//
// TODO:
//   在此文件补全 HttpContext 的实现。
// =============================================================================

module muduo.http.context;
