# reg_write.s —— 与调试器的握手脚本（ch06 待实现）
#
# TODO(ch06): 按下面的协议补全 main。整体思路：
#   getpid → r12; trap①
#   [调试器写 rsi]  printf("%#x", rsi)      → trap②   测 GPR
#   [调试器写 mm0]  movq mm0→rsi; printf    → trap③   测 MMX
#   [调试器写 xmm0] printf("%.2f", xmm0)    → trap④   测 SSE
#   [调试器写 st0]  fstpt→栈; printf("%.2Lf")→ trap⑤  测 x87
#
# trap = 同步点 =「轮到调试器」：用 SYS_kill(62) 给自己发 SIGTRAP(5)。
# 每次 printf 之后必须 fflush，否则 stdout 重定向到管道时是全缓冲，调试器读不到。
# r12 是 callee-saved，printf 不会破坏它，所以 PID 可以一直存到下一次 trap。

.global main

.section .data

hex_format:          .asciz "%#x"
float_format:        .asciz "%.2f"
long_float_format:   .asciz "%.2Lf"

.section .text

# trap: 给自己发 SIGTRAP，把控制权交还调试器。
# TODO(ch06): 用 syscall 实现（rax=SYS_kill=62，rdi=PID，rsi=SIGTRAP=5）。
.macro trap
.endm

main:
	# TODO(ch06): 1) 取自身 PID 存入 r12（rax=SYS_getpid=39）
	# TODO(ch06): 2) 建立栈帧（push %rbp / movq %rsp,%rbp）
	# TODO(ch06): 3) GPR 段：trap → printf("%#x", rsi) + fflush → trap
	# TODO(ch06): 4) MMX 段：movq %mm0,%rsi → printf + fflush → trap
	# TODO(ch06): 5) SSE 段：printf("%.2f", xmm0)，rax=1 → fflush → trap
	# TODO(ch06): 6) x87 段：subq $16,%rsp → fstpt (%rsp) → printf("%.2Lf") → fflush
	# TODO(ch06): 7) 恢复栈帧，返回 0（popq %rbp / movq $0,%rax / ret）

	movq $0, %rax
	ret
