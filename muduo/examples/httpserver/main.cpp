// =============================================================================
// file: examples/httpserver/main.cpp
//
// 作用:
//   使用通用 muduo 接口（EventLoop + InetAddress + HttpServer）启动一个
//   简单 HTTP 服务器，用来验证网络库和 HTTP 模块。
//
// 计划的启动流程:
//   1. 解析端口参数，默认 8080。
//   2. 构造 EventLoop。
//   3. 构造 InetAddress("0.0.0.0", port)。
//   4. 构造 HttpServer 并设置 HttpCallback。
//   5. server.start(); loop.loop();
//
// 计划路由:
//   GET /          -> 返回欢迎页
//   GET /hello     -> 返回 "hello, muduo"
//   GET /echo?...  -> 回显 query string
//   其他            -> 404
//
// 计划验证:
//   curl -v http://127.0.0.1:8080/
//   curl -v http://127.0.0.1:8080/hello
//   curl -v -X POST -d 'x=1' http://127.0.0.1:8080/echo
//
// 说明:
//   这里只保留入口骨架，不写业务实现。
// =============================================================================

int main() {
    // TODO: 按上面的流程构造 EventLoop / InetAddress / HttpServer 并进入 loop。
    return 0;
}
