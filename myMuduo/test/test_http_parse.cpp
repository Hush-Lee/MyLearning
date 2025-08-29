#include <gtest/gtest.h>
#include <http/HttpContext.hpp>
#include <Buffer.hpp>
#include <Timestamp.hpp>

TEST(HttpParse, SimpleGet) {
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
    HttpContext ctx;
    Buffer buf;
    buf.append("POST /api HTTP/1.1\r\nHost: a\r\nContent-Length: 5\r\n\r\nHello");
    auto ok = ctx.parseRequest(&buf,Timestamp::now());
    EXPECT_TRUE(ok);
    EXPECT_TRUE(ctx.gotAll());
    //EXPECT_EQ(ctx.request().body(), "Hello");
}

