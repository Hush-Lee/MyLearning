#pragma once
#include <algorithm>
#include <cassert>
#include <cstddef>
#include <cstdlib>
#if defined(_WIN32)
using ssize_t = long long;
#else
#include <sys/types.h>
#endif
#include <utility>
#include <vector>
#include <string>

#define BUFSIZE 8092
// [读码思考] 宏 BUFSIZE=8092 与类内 kInitialiSize=1024 并存却含义不同——
// 谁在用 BUFSIZE？与 kCheapPrepend/kInitialiSize 的常量体系是否该统一？

// [读码思考] 为何用 vector<char> + readIndex_/writeIndex_ 三个游标表达“预留/可读/可写”三段，
// 而不是像 deque/string 那样每次读完就从头部 erase？频繁头部删除的代价是什么？
// [读码思考] Buffer 既做 TCP 字节流缓冲、又带 findCRLF 这类 HTTP 友好接口——
// 是“通用缓冲”还是“为应用协议预留的半成品”？分层上更该拆开吗？
// [读码思考] Buffer 无虚函数、可值拷贝（默认拷贝会复制整块 vector）——
// 大缓冲误拷贝的代价是否该 =delete 拷贝并只允许 move/swap？
class Buffer{
public:
	explicit Buffer(size_t initialSize=kInitialiSize)
	// [读码思考] explicit 只标记了“多参数默认可单参调用”的构造——
	// initialSize 默认 1024+8，高吞吐连接每条都从 1KB 起步是否合适？按连接类型分层初始容量呢？
		:buffer_(kCheapPrepend+initialSize),
		// [读码思考] 初始时 read/write 都从 kCheapPrepend(8) 起步，前面故意空出 8 字节——
		// 这块 prependable 空间预留给谁用？若从 0 开始会破坏什么协议场景？
		writeIndex_(kCheapPrepend),
		readIndex_(kCheapPrepend){
		assert(writableBytes()==initialSize);
		assert(readableBytes()==0);
		assert(prependableBytes()==kCheapPrepend);
		}
	static const size_t kCheapPrepend=8;
	static const size_t kInitialiSize=1024;
	// [读码思考] kCheapPrepend 恰好 8 字节——这是为 TCP 长度前缀（如 int64/int32+padding）预留的吗？
	// 若协议头是 16 字节，该常量应如何调整？为何叫 Cheap（廉价）？

	void swap(Buffer &rhs){
		buffer_.swap(rhs.buffer_);
		std::swap(this->writeIndex_,rhs.writeIndex_);
		std::swap(this->readIndex_,rhs.readIndex_);
	}
	// [读码思考] swap 只交换底层 vector 和两个 index，未校验 rhs 的不变量——
	// 若有人用 swap 传入一个“index 越界”的 Buffer，本对象后续 peek/append 会立刻踩什么错？
	ssize_t readFd(int fd,int *savedErr);
	// [读码思考] readFd 依赖全局 ::readv 而不是走 SocketOps::readv——
	// 缓冲层与 socket 封装层是否该有依赖方向约束？这里为何允许直接摸 fd？
	const char* peek()const{
		return begin()+readIndex_;
	}
	// [读码思考] 没有 peekInt32/peekInt64 等网络序整数窥视——长度前缀协议要手写 memcpy+ntohl，
	// 这层原语该在 Buffer 还是 codec？
	size_t readableBytes()const{
		return writeIndex_-readIndex_;
	}
	// [读码思考] 可读长度只由两个 index 相减——若因 bug 使 writeIndex_<readIndex_，
	// size_t 下溢成巨大数，peek/append 会连环炸。要加防御断言吗？
	void retrieve(size_t len);
	void retrieveAll(){
		writeIndex_=kCheapPrepend;
		readIndex_=kCheapPrepend;
	}
	// [读码思考] retrieveAll 把 writeIndex_ 也压回 kCheapPrepend，等于丢弃全部缓冲内容——
	// 名字像“取走可读数据”，实际是清空整个缓冲。与 retrieve(readableBytes()) 结果相同吗？
	void retrieveUntil(const char* end){
	// [读码思考] 不提供 retrieveUntil(beginWrite()) 的便捷“消费到写指针”——
	// 半包缓存场景（先收下已到字节）用哪套 API 最不易错？
		assert(peek()<=end);
		assert(end<=beginWrite());
		retrieve(end-peek());
	}
	// [读码思考] retrieveUntil 以裸指针为边界（常与 findCRLF 结果连用）——
	// 与“先取长度再 retrieve(len)”的长度前缀协议相比，指针边界对缓冲区搬移（makeSpace）是否稳定？

	std::string retrieveAsString(size_t len){
		assert(len<=readableBytes());
		std::string res(peek(),len);
		retrieve(len);
		return res;
	}
	std::string retrieveAllAsString(){
		return retrieveAsString(readableBytes());
	}
	// [读码思考] 没有 peekAsString（只看不取）——解析器想预览整包时只能 peek()+手动拼，
	// 对称性缺口是有意保持“消费即取走”的纪律吗？

	char* beginWrite(){
		return begin()+writeIndex_;
	}
	const char* beginWrite()const{
		return begin()+writeIndex_;
	}
	// [读码思考] 非 const beginWrite 可直接 memcpy 进缓冲——依赖调用方记得 hasWriten，
	// 能否改成返回 proxy 对象在析构时自动 commit？
	size_t writableBytes()const{
		return buffer_.size()-writeIndex_;
	}
	size_t prependableBytes()const{
		return readIndex_;
	}
	void hasWriten(size_t len){
		assert(len<=writableBytes());
		writeIndex_+=len;
	}
	// [读码思考] 函数名 hasWriten 是完成时语义却做“提交写入”动作——命名是否应是 advanceWrite/commit？
	// 与网络库文档/原版 muduo 对齐是否值得保留错别字？

	const char* findCRLF()const{
		// [读码思考] findCRLF 专供 HTTP 这类按行分隔的协议——为何放在 Buffer 而不是上层 codec？
		// 对定长/分隔符/长度前缀三种协议，Buffer 接口各需要哪些配套原语？
		const char*crlf=std::search(peek(),beginWrite(),kCRLF,kCRLF+2);
		return crlf==beginWrite()?nullptr:crlf;
	}

	const char* findCRLF(const char * start)const{
		// [读码思考] 提供从任意 start 再扫的重载——半包场景（上次没找到完整行）如何用它续扫？
		// 若 start 指向的字节已被 retrieve 消费，谁保证这个指针仍有效？
		assert(start>=peek());
		assert(start<=beginWrite());
		const char*crlf=std::search(start,beginWrite(),kCRLF,kCRLF+2);
		return crlf==beginWrite()?nullptr:crlf;
	}

	void append(const char* data,size_t len){
	// [读码思考] append(data,len) 不处理 data 与自身 buffer 重叠（从 peek append 到写区）——
	// 重叠复制是 UB，接口契约如何写清？要不要 memmove 防御？
		ensureWritableBytes(len);
		std::copy(data,data+len,beginWrite());
		hasWriten(len);
	}
	void append(const std::string&str){
		append(str.c_str(),str.size());
	}
	// [读码思考] 有 append（往可写区）却无 prepend（往预留区写长度头）——
	// kCheapPrepend 预留的 8 字节如何被真正使用？协议打包接口是否缺位？
	// [读码思考] 对外只有 append，没有 prepend（往预留区塞长度头）——
	// 8 字节 kCheapPrepend 预留了却不用，协议打包时长度头该怎么写进去？接口是否缺一块？

	void makeSpace(size_t len);
	// [读码思考] makeSpace 是 private，扩容策略完全由库决定——
	// 高内存敏感场景（长连接海量 Buffer）如何约束水位/收缩？shrink 接口缺失的影响？


	void ensureWritableBytes(size_t len){
		if(len>writableBytes()){
			makeSpace(len);
		}
		assert(len<=writableBytes());
	}
	// [读码思考] ensureWritableBytes 只保证空间、不提交写入；append/hasWriten 才推 writeIndex_——
	// 两步协议若被调用方打乱（只 ensure 不 hasWriten），上层解析到的“可读长度”会怎样失真？
	char * begin(){
		return buffer_.data();
	}
	const char* begin()const{
		return buffer_.data();
	}
	// [读码思考] begin() 暴露了 vector 原始指针（非 const 还可写）——
	// 和 peek()/beginWrite() 的受控视图比，把 begin() 放 public 是方便还是破坏了封装？
	// 谁在用它？（readFd/makeSpace/search）

private:

	std::vector<char> buffer_;
	// [读码思考] 用 vector<char> 而非 string——string 的 SSO/拷贝语义不合适吗？
	// 对于 findCRLF/peek 连续内存要求，两者是否等价？
	size_t readIndex_;//从这里开始读消息
	size_t writeIndex_;//从这里开始写消息,也就是可读消息到此为止
	// [读码思考] 两个 index 都是 size_t 且无“缓冲区被外部改小”的保护——
	// 若 swap 进一个更小的 buffer_ 而 index 未变，peek() 会不会越界？不变量由谁守护？
	
	static const char kCRLF[];
};
