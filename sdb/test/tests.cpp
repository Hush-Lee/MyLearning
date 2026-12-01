#include<catch2/catch_test_macros.hpp>
#include<libsdb/process.hpp>
#include<sys/types.h>
#include<signal.h>
#include<cerrno>
#include<libsdb/error.hpp>
#include <fstream>

using namespace std;

namespace{
	bool process_exists(pid_t pid){
		errno = 0;
		auto ret = kill(pid,0);
		return ret != -1 && errno != ESRCH;
	}
	char get_process_status(pid_t pid){
		std::ifstream stat("/proc/"+std::to_string(pid)+"/stat");
		std::string data;
		std::getline(stat,data);
		//rfind right find ,寻找从右开始的字符(串)
		auto index_of_last_parenthesis = data.rfind(')');
		auto index_of_status_indicator = index_of_last_parenthesis +2;
		return data[index_of_status_indicator];
	}
}

TEST_CASE("process::launch success","[process]"){
	auto proc = sdb::process::launch("yes");
	REQUIRE(process_exists(proc->pid()));
}
	

TEST_CASE("process::launch no such program","[process]"){
	REQUIRE_THROWS_AS(sdb::process::launch("you_do_not_have_to_be_good"),sdb::error);
}

TEST_CASE("process::attach success","[process]"){
	auto target = sdb::process::launch("targets/run_endlessly",false)/*launch program without attaching*/;
	auto proc = sdb::process::attach(target->pid());
	REQUIRE(get_process_status(target->pid()) == 't');
}

TEST_CASE("process::attach invalid PID","[process]"){
	REQUIRE_THROWS_AS(sdb::process::attach(0),sdb::error);
}


TEST_CASE("process::resume success","[process]"){
	{
		auto proc = sdb::process::launch("targets/run_endlessly");
		proc->resume();
		auto status = get_process_status(proc->pid());
		auto success = status =='R'||status=='S';
		REQUIRE(success);
	}
	{
		auto target = sdb::process::launch("targets/run_endlessly",false);
		auto proc = sdb::process::attach(target->pid());
		proc->resume();
		auto status = get_process_status(proc->pid());
		auto success = status == 'R'||status=='S';
		REQUIRE(success);
	}
}


TEST_CASE("process::resume already terminated","[process]"){
	auto proc = sdb::process::launch("targets/end_immediately");
	proc->resume();
	proc->wait_on_signal();
	REQUIRE_THROWS_AS(proc->resume(),sdb::error);
}

TEST_CASE("registers::read_by_id_as","[registers]"){
	auto proc = sdb::process::launch("targets/run_endlessly");
	auto& regs = proc->get_registers();
	// rax 在 exec 停下时应可读；具体值不强求，只要求类型正确取出
	auto rax = regs.read_by_id_as<std::uint64_t>(sdb::register_id::rax);
	(void)rax;
	// eax 是 rax 的低 32 位视图：偏移相同、size 不同
	auto& rax_info = sdb::register_info_by_id(sdb::register_id::rax);
	auto& eax_info = sdb::register_info_by_id(sdb::register_id::eax);
	REQUIRE(rax_info.offset == eax_info.offset);
	REQUIRE(rax_info.size == 8);
	REQUIRE(eax_info.size == 4);
}

TEST_CASE("registers::write small value widen","[registers]"){
	auto proc = sdb::process::launch("targets/run_endlessly");
	auto& regs = proc->get_registers();
	// 小类型写 64 位寄存器：应零扩展，不抛异常
	regs.write_by_id(sdb::register_id::rax, std::uint32_t{0x12345678});
	auto v = regs.read_by_id_as<std::uint64_t>(sdb::register_id::rax);
	REQUIRE(v == 0x12345678ULL);
	// 有符号负数写入：应符号扩展到 64 位
	regs.write_by_id(sdb::register_id::rbx, std::int32_t{-1});
	auto s = regs.read_by_id_as<std::uint64_t>(sdb::register_id::rbx);
	REQUIRE(s == 0xffffffffffffffffULL);
}

TEST_CASE("registers::write high 8-bit subregister aligned","[registers]"){
	auto proc = sdb::process::launch("targets/run_endlessly");
	auto& regs = proc->get_registers();
	// ah 偏移相对 rax +1，POKEUSER 要求 8 字节对齐 —— 此处不应抛异常
	regs.write_by_id(sdb::register_id::rax, std::uint64_t{0});
	regs.write_by_id(sdb::register_id::ah, std::uint8_t{0xab});
	auto rax = regs.read_by_id_as<std::uint64_t>(sdb::register_id::rax);
	// ah 是 rax 的 [15:8] 位
	REQUIRE(((rax >> 8) & 0xff) == 0xab);
}

#include <libsdb/pipe.hpp>
#include <libsdb/bit.hpp>

TEST_CASE("Write register works","[register]"){
	// TODO(ch06): 用 reg_write.s 验证「写进寄存器的值真的生效」。
	// 步骤提示：
	//   1) 建输出管道 sdb::pipe channel(false)（子进程 stdout 的落点）；
	//   2) process::launch("targets/reg_write", true, channel.get_write())，
	//      父进程随即 channel.close_write()；
	//   3) 每 resume() + wait_on_signal() 一次就到达一个 trap：
	//      写寄存器 → 继续 → 从 channel.read() 读回子进程 printf 的输出并断言；
	//   4) 四段覆盖：
	//      GPR: rsi   -> "0xcafecafe"
	//      MMX: mm0   -> "0xba5eba11"
	//      SSE: xmm0  -> "42.24"
	//      x87: st0 + fsw(TOP=7) + ftw(st0 有效) -> "42.24"
	FAIL("TODO(ch06): implement the reg_write handshake test");
}

TEST_CASE("Read register works","[register]"){
	// TODO(ch06): 用 reg_read.s 验证「调试器能从硬件寄存器读回正确值」。
	// 步骤提示：
	//   1) process::launch("targets/reg_read")（debug 默认 true，停在 exec 陷阱）；
	//   2) 每次 resume() + wait_on_signal() 到达下一个 trap，然后读寄存器断言；
	//   3) 五段覆盖：
	//      r13  -> 0xcafecafe        (read_by_id_as<std::uint64_t>)
	//      r13b -> 42                (read_by_id_as<std::uint8_t>)
	//      mm0  -> to_byte64(0xba5eba11ull)      (read_by_id_as<byte64>)
	//      xmm0 -> to_byte128(64.125)            (read_by_id_as<byte128>)
	//      st0  -> 64.125L                       (read_by_id_as<long double>)
	// 提示：64.125 是二进有理数，可以按位/精确比较。
	FAIL("TODO(ch06): implement the Read register works test");
}
