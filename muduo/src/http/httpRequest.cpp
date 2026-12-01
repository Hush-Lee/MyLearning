// =============================================================================
// file: src/http/httpRequest.cpp
// module implementation: muduo.http.request
//
// 作用:
//   实现 HttpRequest 的 Header 大小写不敏感查找、keepAlive 判断和
//   method 字符串互转。
//
// 计划实现:
//   - getHeader：把查询 key 转小写后查找
//   - addHeader：Header 名统一小写存储
//   - keepAlive：根据 HTTP 版本和 Connection Header 判断
//   - methodFromString / methodToString
//
// TODO:
//   在此文件补全 HttpRequest 的实现。
// =============================================================================

module muduo.http.request;
