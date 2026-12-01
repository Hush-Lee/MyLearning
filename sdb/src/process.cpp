#include <libsdb/process.hpp>
#include <libsdb/error.hpp>
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <cstring>
#include <libsdb/pipe.hpp>

namespace{
	//发生异常的时候，通过pipe向父进程写入错误
	void exit_with_perror(sdb::pipe& channel,std::string const& prefix){
		auto message = prefix + ": " +std::strerror(errno);
		channel.write(reinterpret_cast<std::byte*>(message.data()),message.size());
		exit(-1);
	}
}

std::unique_ptr<sdb::process> sdb::process::launch(std::filesystem::path path,bool debug,std::optional<int> stdout_replacement){
	pipe channel(true);
	pid_t pid;
	if((pid=fork())<0){
		//Error:fork failed
		error::send_errno("fork failed");
	}
	if(pid == 0){
		channel.close_read();
		// Finish:子进程如果直接抛异常，无法传播到父进程，需要管道传输
		if(stdout_replacement){
			// TODO(ch06): 把子进程 stdout 重定向到 *stdout_replacement：
			//   用 dup2(*stdout_replacement, STDOUT_FILENO)；
			//   失败时经错误管道上报：exit_with_perror(channel, "stdout replacement failed")。
			// 该功能供 reg_write 测试把子进程输出接回测试进程的管道。
		}
		if(debug && ptrace(PTRACE_TRACEME,0,nullptr,nullptr)<0){
			//Error:trace failed
			exit_with_perror(channel,"Tracing failed");
		}
		if(execlp(path.c_str(),path.c_str(),nullptr)<0){
			//Error: exec failed
			exit_with_perror(channel,"exec failed");
		}
	}
	// 仅父进程走到这里：关掉写端，读子进程回传的错误
	channel.close_write();
	auto data=channel.read();
	channel.close_read();
	if(data.size()>0){
		waitpid(pid,nullptr,0);
		auto chars =reinterpret_cast<char*>(data.data());
		error::send(std::string(chars,chars+data.size()));
	}
	std::unique_ptr<process> proc(new process(pid,/*terminate_on_end*/true,debug));
	if(debug){
		proc->wait_on_signal();
	}
	return proc;
}
std::unique_ptr<sdb::process> sdb::process::attach(pid_t pid){
	if(pid==0){
		//Error: Invalid PID
		error::send("Invalid PID");
	}
	if(ptrace(PTRACE_ATTACH,pid,nullptr,nullptr)<0){
		//Error: Could not Attach
		error::send_errno("Could not attach");
	}
	std::unique_ptr<process> proc(new process(pid,/*terminate_on_end*/false,/*attached=*/true));
	proc->wait_on_signal();
	return proc;
}

sdb::process::~process(){
	if(pid_!=0){
		int status;
		//为什么这里要kill一次，不应该先判断terminate_on_end_,需要的话再去kill
		//知道了，这个kill不是terminate,只是停止，后面detach后继续执行，不要被kill误导了
		if(is_attached_){
			 if(state_==process_state::running){
				kill(pid_,SIGSTOP);
				waitpid(pid_,&status,0);
			}
			ptrace(PTRACE_DETACH,pid_,nullptr,nullptr);
			kill(pid_,SIGCONT);//detach           
		}
		
		if(terminate_on_end_){
			kill(pid_,SIGKILL);
			waitpid(pid_,&status,0);
		}
	}
}

void sdb::process::resume(){
	if(ptrace(PTRACE_CONT,pid_,nullptr,nullptr)<0){
		error::send_errno("Could not resume");
	}
	state_=process_state::running;
}

sdb::stop_reason::stop_reason(int wait_status){
	if(WIFEXITED(wait_status)){
		reason = process_state::exited;
		info = WEXITSTATUS(wait_status);
	}else if(WIFSIGNALED(wait_status)){
		reason = process_state::terminated;
		info = WTERMSIG(wait_status);
	}else if(WIFSTOPPED(wait_status)){
		reason = process_state::stopped;
		info = WSTOPSIG(wait_status);
	}
}

sdb::stop_reason sdb::process::wait_on_signal(){
	int wait_status;
	int options = 0;
	if(waitpid(pid_,&wait_status,options)<0){
		error::send_errno("waitpid failed");
	}
	stop_reason reason(wait_status);
	state_ = reason.reason;
	// 停住时刷新寄存器缓存（attached 且 stopped 才有意义）
	if(is_attached_ && state_==process_state::stopped){
		read_all_registers();
	}
	return reason;
}

// read_all_registers: 用 GETREGS/GETFPREGS 整批读 GPR/FPR，逐个 PEEKUSER 读调试寄存器。
// 注意 PTRACE_PEEKUSER 用 errno 报错（返回值即数据），失败时 errno != 0。
void sdb::process::read_all_registers(){
	if(ptrace(PTRACE_GETREGS,pid_,nullptr,&get_registers().data_.regs)<0){
		error::send_errno("Could not read GPR registers");
	}
	if(ptrace(PTRACE_GETFPREGS,pid_,nullptr,&get_registers().data_.i387)<0){
		error::send_errno("Could not read FPR registers");
	}
	for(int i=0;i<8;++i){
		auto id = static_cast<int>(register_id::dr0)+i;
		auto info = register_info_by_id(static_cast<register_id>(id));
		errno = 0;
		std::int64_t data = ptrace(PTRACE_PEEKUSER,pid_,info.offset,nullptr);
		if(errno != 0){
			error::send_errno("Could not read debug register");
		}
		get_registers().data_.u_debugreg[i]=data;
	}
}

void sdb::process::write_user_area(std::size_t offset,std::uint64_t data){
	if(ptrace(PTRACE_POKEUSER,pid_,offset,data)<0){
		error::send_errno("Could not write to user area");
	}
}

void sdb::process::write_fprs(const user_fpregs_struct& fprs){
	if(ptrace(PTRACE_SETFPREGS,pid_,nullptr,&fprs)<0){
		error::send_errno("Could not write floating point registers");
	}
}

void sdb::process::write_gprs(const user_regs_struct& gprs){
	if(ptrace(PTRACE_SETREGS,pid_,nullptr,&gprs)<0){
		error::send_errno("Could not write general purpose registers");
	}
}


