// =============================================================================
// file: src/http/httpResponse.cpp
// module implementation: muduo.http.response
//
// 作用:
//   实现 HttpResponse 的状态码、Header 管理和 HTTP 文本序列化。
//
// 计划实现:
//   - setStatus / statusMessageFor
//   - addHeader / setContentType / setBody
//   - appendToBuffer：状态行、Header、Content-Length、Connection、空行、Body
//   - 未设置 Content-Length 时自动计算
//
// TODO:
//   在此文件补全 HttpResponse 的实现。
// =============================================================================

module muduo.http.response;
