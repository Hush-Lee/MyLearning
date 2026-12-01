# httpserver 示例

这个示例的目标是只使用库的公共模块启动一个 HTTP 服务，用来验证：

- `EventLoop` 能正常驱动网络事件
- `TcpServer` / `TcpConnection` 能收发数据
- `HttpContext` 能增量解析请求
- `HttpResponse` 能正确序列化响应
- 默认 epoll 后端以及 poll/select 后端行为一致

## 计划中的路由

| 方法 | 路径 | 行为 |
| --- | --- | --- |
| GET | `/` | 返回欢迎页 |
| GET | `/hello` | 返回 `hello, muduo` |
| GET/POST | `/echo` | 回显 query string 或 body |
| 其他 | `*` | 404 |

## 计划中的验证命令

```bash
curl -v http://127.0.0.1:8080/
curl -v http://127.0.0.1:8080/hello
curl -v -X POST -d 'x=1' http://127.0.0.1:8080/echo
```

`main.cpp` 目前只有骨架和 TODO，具体启动代码和路由由使用者补充。
