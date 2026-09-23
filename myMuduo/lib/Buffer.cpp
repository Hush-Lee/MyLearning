#include "Buffer.hpp"
#include <cassert>
#include <cerrno>
#include <cstddef>
#include <iterator>
#include <sys/types.h>
#include <sys/uio.h>
const char Buffer::kCRLF[] = "\r\n";
// [读码思考] 只定义 CRLF，没有 LF 兼容模式——对 HTTP 允许裸 LF 的宽松实现，
// findCRLF 是否会漏包？要不要 findLF？该由 Buffer 还是 HttpCodec 处理容错？
// [读码思考] kCRLF 以 C 字符串常量定义在 cpp，头文件只留声明——
// 为何不直接用 constexpr string_view？跨 TU 的静态初始化顺序有没有坑？

//const size_t Buffer::kCheapPrepend;
//const size_t Buffer::kInitialSize;
// [读码思考] 注释掉的 out-of-line 定义说明曾为 ODR/链接准备——
// C++17 inline static const 是否已让它们多余？头文件 static const 在类内的含义是什么？


ssize_t Buffer::readFd(int fd,int* savedErr){
	char extrabuf[65535];
	struct iovec vec[2];
	const size_t writable=writableBytes();
	vec[0].iov_base =beginWrite();
	vec[0].iov_len = writable;
	// [读码思考] 若 writable==0（缓冲满），vec[0] 长度为 0 仍参与 readv——
	// 会不会只写进 extrabuf，随后走 append 扩容？与“先 ensureWritable 再 read”的简单方案比如何？
	vec[1].iov_base = extrabuf;
	vec[1].iov_len=sizeof(extrabuf);
	const ssize_t n  =readv(fd,vec,2);
	// [读码思考] readv 两段之和最大约 writable+65535——更大连接数据要多次事件，
	// 与“应用层一次读完再解析”是否冲突？谁驱动再次读？
	if(n<0){
		*savedErr=errno;
	}else if(static_cast<size_t>(n)<writable){
		writeIndex_+=n;
	}else{
		// [读码思考] 走到 else 说明 extrabuf 也装满了——此时才 append 拷贝进 vector。
		// 为何不把 extrabuf 做得更大从而永远不拷贝？64KB 这个量级是基于什么权衡？
		writeIndex_=buffer_.size();
		append(extrabuf,n-writable);
	}
	return n;
}


void Buffer::retrieve(size_t len){
	// [读码思考] len>readable 时静默 retrieveAll 而不是 assert——
	// 调用方多读是否应立刻暴露 bug，而不是让包边界悄悄错位到下一个包？
	// [读码思考] len==0 是合法空操作还是调用方 bug？当前会走 else 之外的分支不动索引——
	// 协议解析循环里 retrieve(0) 会不会造成活锁（一直不消费）？
	// [读码思考] len>readableBytes 时静默 retrieveAll 而不是 assert——
	// 调用方多读是否应该立刻暴露 bug，而不是让包边界悄悄错位到下一个包？
	if(len<readableBytes()){
		readIndex_+=len;
	}else{
		retrieveAll();
	}
}



void Buffer::makeSpace(size_t len)
  {
    // [读码思考] 扩容用 resize 而非 reserve——resize 会值初始化新 char（清零），
    // 对写缓冲是否是无谓开销？reserve+手工维护 size 能否更省？
    // [读码思考] 空间不足时两条路径——先尝试把可读数据搬到前面腾出 prependable，
    // 实在不够才 resize 扩容。为何不无条件 resize？“搬移”相对“扩容”好在哪、坏在哪？
    if (writableBytes() + prependableBytes() < len + kCheapPrepend)
    {
      // [读码思考] 这里 FIXME 写着 move readable data 但实际只 resize 不搬数据——
      // 与 else 分支的“搬到前面复用 prependable”不一致，会不会让 prependable 区越用越大？
      buffer_.resize(writeIndex_+len);
    }
    else
    {
      // move readable data to the front, make space inside buffer
      assert(kCheapPrepend < readIndex_);
      size_t readable = readableBytes();
      // [读码思考] 搬移用 std::copy 前向拷贝，源与目标可能重叠吗？
      // readIndex_ > kCheapPrepend 时前向 copy 是否安全，还是该 memmove？
      std::copy(begin()+readIndex_,
                begin()+writeIndex_,
                begin()+kCheapPrepend);
      readIndex_ = kCheapPrepend;
      writeIndex_ = readIndex_ + readable;
      // [读码思考] 搬移后 writeIndex_ 重算而不是保留旧值——
      // 若有人持有 beginWrite() 旧指针跨过这次 makeSpace，会不会写到已搬走的位置？
      assert(readable == readableBytes());
    }
    // [读码思考] 搬移分支要求 kCheapPrepend < readIndex_（assert）——
    // 若 readIndex_ 已经等于 kCheapPrepend 还调用 makeSpace，理论上只能走 resize 分支才安全？
    // 这个 assert 真的总成立吗（retrieveAll 后立刻 append 大块）？
  }


