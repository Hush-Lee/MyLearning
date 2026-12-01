#include <libsdb/libsdb.hpp>
#include <iostream>
#include <cstdlib>
#include <string>
#include <string_view>
#include <unistd.h>
#include <libsdb/process.hpp>
#include <libsdb/error.hpp>
#include <libsdb/parse.hpp>

#include <type_traits>

#include "print.hpp"
#include <editline/readline.h>

// print/println: tools/print.hpp 提供的 C++23 风格输出函数（底层是 <format>）
using sdb::cli::print;
using sdb::cli::println;

namespace {
	std::unique_ptr<sdb::process> attach(int argc,const char** argv);
	void handle_command(std::unique_ptr<sdb::process>&process,std::string_view line);

	void main_loop(std::unique_ptr<sdb::process>&process){
		char* line = nullptr;
		while((line = readline("sdb> "))!= nullptr){
			std::string line_str;
			//Q:这里realine为空，为什么会用上次输入作为值来运行
			if(line == std::string_view("")){
				free(line);
				if(history_length>0){
					line_str=history_list()[history_length-1]->line;
				}
			}else{
				line_str = line;
				add_history(line);
				free(line);
			}
			if(!line_str.empty()){
				try{
					handle_command(process,line_str);
				}
				catch(const sdb::error& err){
					std::cout<<err.what()<<'\n';
				}
			}
		}
	}
}

int main(int argc,const char** argv){
	if(argc == 1)	{
		std::cerr<<"No arguments given\n";
		return -1;
	}
	try{
		auto process = attach(argc,argv);
		main_loop(process);
	}catch(const sdb::error& err){
		std::cerr <<err.what()<<'\n';
		return -1;
	}
	return 0;
}

namespace{
	std::unique_ptr<sdb::process> attach(int argc,const char**argv){
		if(argc == 3&&argv[1] ==std::string_view("-p")){
			//-p 选项直接允许指定pid,attach到已有进程
			pid_t pid = static_cast<pid_t>(std::atoi(argv[2]));
			return sdb::process::attach(pid);
		}else{
			const char * program_path =argv[1];
			return sdb::process::launch(program_path);
		}
	}
}
#include <vector>
namespace{
	std::vector<std::string> split(std::string_view str,char delimiter);
	bool is_prefix(std::string_view str,std::string_view of);
	void print_help(const std::vector<std::string>&args);

	// ch06 的 register 命令按原书拆成三只函数（原来全部塞在
	// handle_register_command 的 lambda 里，位置和书上对不上）：
	//   handle_register_command  只做分派：read / write / 其余打帮助
	//   handle_register_read     打印：格式化器是函数内的 lambda
	//   handle_register_write    校验参数个数 + 查寄存器信息 + 写回
	//   parse_register_value     文本 → variant：委托 libsdb/parse.hpp
	void handle_register_command(sdb::process&process,
		const std::vector<std::string>&args);
	void handle_register_read(sdb::process&process,
		const std::vector<std::string>&args);
	void handle_register_write(sdb::process&process,
		const std::vector<std::string>&args);
	sdb::registers::value parse_register_value(sdb::register_info info,
		std::string_view text);

	void print_stop_reason(const sdb::process&process,sdb::stop_reason reason){
		// TODO(ch06 尾部 —— 这部分留给自己补齐):
		//   1) stopped 分支要带上程序计数器，形如
		//      "stopped with signal TRAP at 0x558a749e114c"；
		//      依赖 process::get_pc()，而 get_pc() 又要先有 types.hpp 里的 virt_addr。
		//   2) terminated 分支文案写错了：现在打印的是 "exited with status"，
		//      原书是 "terminated with signal"。
		std::cout<<"Process "<<process.pid() << ' ';
		switch(reason.reason){
			case sdb::process_state::exited:
				std::cout<<"exited with status "
					<< static_cast<int>(reason.info);
				break;
			case sdb::process_state::terminated:
				std::cout<<"exited with status "
					<<sigabbrev_np(reason.info);
				break;
			case sdb::process_state::stopped:
				std::cout<< "stopped with signal "
					<<sigabbrev_np(reason.info);
				break;
		}
		std::cout<<std::endl;
	}
	// TODO(ch06): print_help —— 打印可用命令帮助。
	// 要求：
	//   - args.size() == 1：列出顶层命令（continue、register）；
	//   - args[1] 是 "register" 的前缀：列出 register 的子命令
	//     （read / read <register> / read all / write <register> <value>）；
	//   - 其他情况提示 "No help available on that"。
	// 提示：用 is_prefix 做前缀匹配，原始字符串字面量 R"(...)" 写多行文本。
	void print_help(const std::vector<std::string>&args){
	}

	void handle_command(std::unique_ptr<sdb::process>&process,std::string_view line){
		auto args = split(line,' ');
		auto command = args[0];
		if(is_prefix(command,"continue")){
			process->resume();
			auto reason = process->wait_on_signal();
			print_stop_reason(*process,reason);
		}else if(is_prefix(command,"help")){
			print_help(args);
		}else if(is_prefix(command,"register")){
			handle_register_command(*process,args);
		}
		else{
			std::cerr<<"Unknown command\n";
		}
	}

	// TODO(ch06): handle_register_command —— register 子命令入口，只做分派。
	// 要求：
	//   - args.size() < 2：print_help({"help","register"}) 后返回；
	//   - args[1] 是 "read" 的前缀：调用 handle_register_read；
	//   - args[1] 是 "write" 的前缀：调用 handle_register_write；
	//   - 其余：print_help({"help","register"})。
	void handle_register_command(sdb::process&process,
		const std::vector<std::string>&args){
	}

	// TODO(ch06): handle_register_read —— 读取并格式化打印寄存器。
	// 四种形式：
	//   register read              只打印 64 位通用寄存器(GPR)
	//   register read all          打印全部寄存器(跳过非真实寄存器 orig_rax)
	//   register read <寄存器名>    打印单个寄存器(含 eax/ah 这类子寄存器)
	// 实现要点：
	//   - 写一个泛型 lambda（std::visit 用）把 variant 转成文本：
	//       浮点 -> 默认格式；整数 -> 按 sizeof*2+2 补零的 0x.. 十六进制；
	//       向量 -> [0x00,0x01,...]（std::format + 手写拼接，见 print.hpp）；
	//   - 遍历 sdb::g_register_infos，按 args 决定打印哪些；
	//   - 单个寄存器用 sdb::register_info_by_name 查找，失败打印 "No such register"；
	//   - 参数个数不对时 print_help({"help","register"})。
	void handle_register_read(sdb::process&process,
		const std::vector<std::string>&args){
	}

	// TODO(ch06): handle_register_write —— 写单个寄存器。
	// 要求：
	//   - args.size() != 4：print_help({"help","register"}) 后返回；
	//   - 用 sdb::register_info_by_name(args[2]) 查寄存器信息；
	//   - 用 parse_register_value(info, args[3]) 把文本解析成 variant；
	//   - process.get_registers().write(info, value) 写回；
	//   - 捕获 sdb::error 并打印 err.what()。
	void handle_register_write(sdb::process&process,
		const std::vector<std::string>&args){
	}

	// TODO(ch06): parse_register_value —— 命令行文本 → 寄存器值(variant)。
	// 按 info.format 选择解析器（全部委托给 libsdb/parse.hpp）：
	//   - uint：按 info.size 选 1/2/4/8 字节的 to_integral<T>(text, 16)；
	//   - double_float：to_float<double>(text)；
	//   - long_double ：to_float<long double>(text)；
	//   - vector     ：size==8 用 parse_vector<8>，size==16 用 parse_vector<16>。
	// 任一解析失败（optional 为空 -> value() 抛异常）都 catch(...) 兜住，
	// 最后统一 sdb::error::send("Invalid format")。
	// 提示：variant 的备选类型必须和解析出的类型完全一致，否则会构造失败。
	sdb::registers::value parse_register_value(sdb::register_info info,
		std::string_view text){
		return {};
	}
}


#include <algorithm>
#include <sstream>
namespace{
	std::vector<std::string>split(std::string_view str,char delimiter){
		std::vector<std::string>out{};
		std::stringstream ss{std::string{str}};
		std::string item;
		while(std::getline(ss,item,delimiter)){
			out.push_back(item);
		}
		return out;
	}
	// is_prefix:判断 str 是否为 of 的前缀(逐字符从头比较,允许 str 更短)。
	// 调试器用它实现命令缩写:输入 "c" 匹配 "continue",但 "x" 不匹配 "continue"。
	bool is_prefix(std::string_view str,std::string_view of){
		if(str.size()>of.size()){
			return false;
		}
		return std::equal(str.begin(),str.end(),of.begin());
	}
}
