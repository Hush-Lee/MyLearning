#include <gtest/gtest.h>
#include <http/HttpContext.hpp>
#include <Buffer.hpp>
#include <Timestamp.hpp>

TEST(HttpParse, SimpleGet) {
    // [读码思考] 这里断言了 method/path/query/Host，却没测 version 与 Content-Length —— 要证明"请求行+头部解析正确"的最小完备字段集合应包含哪些？为何 EXPECT_EQ 先落到局部 const std::string，而不是直接和字面量比？
    HttpContext ctx;
    Buffer buf;
    buf.append("GET /hello?x=1 HTTP/1.1\r\nHost: a\r\n\r\n");
    auto ok = ctx.parseRequest(&buf,Timestamp::now());
    EXPECT_TRUE(ok);
    EXPECT_TRUE(ctx.gotAll());
    const auto& req = ctx.request();
    const std::string method="GET";
    EXPECT_EQ(req.methodString(), method);
    const std::string path="/hello";
    EXPECT_EQ(req.path(), path);
    const std::string quert="x=1";
    EXPECT_EQ(req.query(), quert);
    const std::string header="a";
    EXPECT_EQ(req.getHeaders("Host"), header);
}

TEST(HttpParse, PostWithBody) {
    // [读码思考] body 断言被注释掉了：是库刻意不解析 body（只认 Content-Length 做准入），还是测试写到一半没完成？若 body 永不解析，这个用例现在实际验证了什么、还差哪条断言才完整？
    HttpContext ctx;
    Buffer buf;
    buf.append("POST /api HTTP/1.1\r\nHost: a\r\nContent-Length: 5\r\n\r\nHello");
    auto ok = ctx.parseRequest(&buf,Timestamp::now());
    EXPECT_TRUE(ok);
    EXPECT_TRUE(ctx.gotAll());
    //EXPECT_EQ(ctx.request().body(), "Hello");
    // [读码思考] 目前只有两条 happy-path —— 半包（一次只 append 一段再 parse）、坏请求（缺 CRLF / 非法 method）、同名多头、无 body 的 GET，各自该怎样拆成独立用例？parseRequest 返回 false 与 gotAll()==false 分别对应什么语义？
}

