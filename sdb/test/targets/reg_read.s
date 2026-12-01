# reg_read.s —— 寄存器读取的握手脚本（ch06 待实现）
#
# 与 reg_write.s 的区别：不需要把值 printf 出来，只需要在各段之间 trap，
# 让调试器有机会用 ptrace 把硬件寄存器读回去做断言。
#
# TODO(ch06): 按下面的节拍补全 main：
#   getpid → r12
#   movq $0xcafecafe, %r13        → trap①  测 GPR r13
#   movb $42, %r13b               → trap②  测子寄存器 r13b
#   movq $0xba5eba11, %r13
#   movq %r13, %mm0               → trap③  测 MMX mm0
#   movsd my_double(%rip), %xmm0  → trap④  测 SSE xmm0
#   emms
#   fldl my_double(%rip)          → trap⑤  测 x87 st0
# 每次 trap 都是 kill(pid, SIGTRAP)，把控制权交还调试器。
# r12 是 callee-saved，PID 可以一直保存。

.global main

.section .data
# 64.125 是二进制可精确表示的「二进有理数」，测试里可以按位比较 xmm0/st0。
my_double: .double 64.125

.section .text

# trap: 给自己发 SIGTRAP，把控制权交还调试器。
# TODO(ch06): 用 syscall 实现（rax=SYS_kill=62，rdi=PID，rsi=SIGTRAP=5）。
.macro trap
.endm

main:
	# TODO(ch06): 1) 建立栈帧（push %rbp / movq %rsp,%rbp）
	# TODO(ch06): 2) 取自身 PID 存入 r12（rax=SYS_getpid=39）
	# TODO(ch06): 3) r13 = 0xcafecafe；trap
	# TODO(ch06): 4) r13b = 42；trap
	# TODO(ch06): 5) r13 = 0xba5eba11；movq %r13,%mm0；trap
	# TODO(ch06): 6) movsd my_double(%rip),%xmm0；trap
	# TODO(ch06): 7) emms；fldl my_double(%rip)；trap
	# TODO(ch06): 8) 恢复栈帧，返回 0（popq %rbp / movq $0,%rax / ret）

	movq $0, %rax
	ret
