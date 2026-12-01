#ifndef SDB_PROCESS_HPP
#define SDB_PROCESS_HPP
#include <filesystem>
#include <memory>
#include <sys/types.h>
#include <sys/user.h>
#include <cstdint>
#include <libsdb/registers.hpp>
#include <libsdb/types.hpp>
#include <optional>

namespace sdb{

	enum class process_state{
		stopped,
		running,
		exited,
		terminated
	};

	struct stop_reason{
		stop_reason(int wait_status);
		process_state reason;
		std::uint8_t info;
	};

	class process{
		public:
			static std::unique_ptr<process> launch(std::filesystem::path path,bool debug = true,std::optional<int>stdout_replacement = std::nullopt);
			static std::unique_ptr<process> attach(pid_t pid);
			void resume();
			pid_t pid()const{return pid_;}
			process() = delete;
			process(const process&) =delete;
			process& operator=(const process&) = delete;
			~process();
			process_state state()const{return state_;}
			stop_reason wait_on_signal();

			// get_registers: 访问寄存器缓存。用 getter 而非直接暴露成员，
			// 便于第 18 章多线程改造时替换实现。
			registers& get_registers() { return *registers_; }
			const registers& get_registers() const { return *registers_; }

			// TODO(ch06): get_pc —— 读取 rip 并包成 virt_addr 返回，供
			// print_stop_reason 打印「stopped ... at 0x...」使用。
			// 提示：get_registers().read_by_id_as<std::uint64_t>(register_id::rip)。
			// 这里只留声明，函数体读完参考源码后自己写（原书是类内 inline）。
			virt_addr get_pc() const;

			// write_user_area: PTRACE_POKEUSER 写单个 8 字节到 user area 指定偏移
			void write_user_area(std::size_t offset, std::uint64_t data);
			// write_fprs / write_gprs: 整批写浮点/通用寄存器（POKEUSER 不支持 x87 区）
			void write_fprs(const user_fpregs_struct& fprs);
			void write_gprs(const user_regs_struct& gprs);

		private:
			pid_t pid_=0;
			bool terminate_on_end_=true;
			bool is_attached_=true;
			process_state state_ = process_state::stopped;
			process(pid_t pid,bool terminate_on_end,bool is_attached)
				:pid_(pid),terminate_on_end_(terminate_on_end),is_attached_(is_attached),
				 registers_(new registers(*this)){}

			// read_all_registers: 进程停住时把 GPR/FPR/调试寄存器读进 registers_
			void read_all_registers();

			std::unique_ptr<registers> registers_;  // 拥有 registers；随本对象析构
	};
}

#endif
