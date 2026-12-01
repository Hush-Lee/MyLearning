#ifndef DEFINE_REGISTER
	// DEFINE_REGISTER: X-宏的"填充模板"，由包含方定义，本文件只负责调用。
	// 用法: 临时把 DEFINE_REGISTER 设成需要的形状（枚举/初始化项/...）再 include 本文件。
	// 原理: 同一份寄存器数据被多个数据结构共享，改一处即可全部同步，避免手写两份清单。
	#error "This file is intended for textual inclusion with the\
	DEFINE_REGISTER macro defined"
#endif

// ---------- GPR 偏移与辅助宏 ----------

// GPR_OFFSET: 用 offsetof 计算 GPR 在 struct user 中的字节偏移。
// 原理: offsetof(user,regs) 给出 regs 基址，再加上该寄存器在 user_regs_struct 内的偏移。
#define GPR_OFFSET(reg) (offsetof(user,regs) + offsetof(user_regs_struct,reg))

// DEFINE_GPR_64: 定义一个 64 位 GPR，大小 8、类型 gpr、格式 uint。
// 用到 GPR_OFFSET 与 DEFINE_REGISTER；dwarf_id 取 SYSV ABI 编号，无编号则 -1。
#define DEFINE_GPR_64(name,dwarf_id) \
	DEFINE_REGISTER(name,dwarf_id,8,GPR_OFFSET(name),\
	register_type::gpr,register_format::uint)

// DEFINE_GPR_32: 定义 32 位子寄存器（如 eax），大小 4、类型 sub_gpr。
// 原理: x64 小端，子寄存器位于 super 的低地址端，故偏移直接用 GPR_OFFSET(super)。
#define DEFINE_GPR_32(name,super) \
	DEFINE_REGISTER(name,-1,4,GPR_OFFSET(super),\
	register_type::sub_gpr,register_format::uint)

// DEFINE_GPR_16: 定义 16 位子寄存器（如 ax），大小 2，偏移同 super 的起始字节。
#define DEFINE_GPR_16(name,super) \
	DEFINE_REGISTER(name,-1,2,GPR_OFFSET(super),\
	register_type::sub_gpr,register_format::uint)

// DEFINE_GPR_8H: 定义高 8 位子寄存器（如 ah），用 offsetof 定位后加 1 取 super 第 2 字节。
// 原理: ah 在 rax 的 [8:15] 位，小端下对应 rax 起始地址 +1。
#define DEFINE_GPR_8H(name,super) \
	DEFINE_REGISTER(name,-1,1,GPR_OFFSET(super)+1,\
	register_type::sub_gpr,register_format::uint)

// DEFINE_GPR_8L: 定义低 8 位子寄存器（如 al），大小 1，偏移同 super 起始字节。
#define DEFINE_GPR_8L(name,super) \
	DEFINE_REGISTER(name,-1,1,GPR_OFFSET(super),\
	register_type::sub_gpr,register_format::uint)

// ---------- 64 位 GPR（含段寄存器与 orig_rax）----------

DEFINE_GPR_64(rax, 0),
DEFINE_GPR_64(rdx, 1),
DEFINE_GPR_64(rcx, 2),
DEFINE_GPR_64(rbx, 3),
DEFINE_GPR_64(rsi, 4),
DEFINE_GPR_64(rdi, 5),
DEFINE_GPR_64(rbp, 6),
DEFINE_GPR_64(rsp, 7),
DEFINE_GPR_64(r8, 8),
DEFINE_GPR_64(r9, 9),
DEFINE_GPR_64(r10, 10),
DEFINE_GPR_64(r11, 11),
DEFINE_GPR_64(r12, 12),
DEFINE_GPR_64(r13, 13),
DEFINE_GPR_64(r14, 14),
DEFINE_GPR_64(r15, 15),
DEFINE_GPR_64(rip, 16),
DEFINE_GPR_64(eflags, 49),
DEFINE_GPR_64(cs, 51),
DEFINE_GPR_64(fs, 54),
DEFINE_GPR_64(gs, 55),
DEFINE_GPR_64(ss, 52),
DEFINE_GPR_64(ds, 53),
DEFINE_GPR_64(es, 50),
DEFINE_GPR_64(orig_rax, -1),

// ---------- 32 位子寄存器 ----------

DEFINE_GPR_32(eax, rax), DEFINE_GPR_32(edx, rdx),
DEFINE_GPR_32(ecx, rcx), DEFINE_GPR_32(ebx, rbx),
DEFINE_GPR_32(esi, rsi), DEFINE_GPR_32(edi, rdi),
DEFINE_GPR_32(ebp, rbp), DEFINE_GPR_32(esp, rsp),
DEFINE_GPR_32(r8d, r8), DEFINE_GPR_32(r9d, r9),
DEFINE_GPR_32(r10d, r10), DEFINE_GPR_32(r11d, r11),
DEFINE_GPR_32(r12d, r12), DEFINE_GPR_32(r13d, r13),
DEFINE_GPR_32(r14d, r14), DEFINE_GPR_32(r15d, r15),

// ---------- 16 位子寄存器 ----------

DEFINE_GPR_16(ax, rax), DEFINE_GPR_16(dx, rdx),
DEFINE_GPR_16(cx, rcx), DEFINE_GPR_16(bx, rbx),
DEFINE_GPR_16(si, rsi), DEFINE_GPR_16(di, rdi),
DEFINE_GPR_16(bp, rbp), DEFINE_GPR_16(sp, rsp),
DEFINE_GPR_16(r8w, r8), DEFINE_GPR_16(r9w, r9),
DEFINE_GPR_16(r10w, r10), DEFINE_GPR_16(r11w, r11),
DEFINE_GPR_16(r12w, r12), DEFINE_GPR_16(r13w, r13),
DEFINE_GPR_16(r14w, r14), DEFINE_GPR_16(r15w, r15),

// ---------- 8 位高/低子寄存器 ----------

DEFINE_GPR_8H(ah, rax), DEFINE_GPR_8H(dh, rdx),
DEFINE_GPR_8H(ch, rcx), DEFINE_GPR_8H(bh, rbx),

DEFINE_GPR_8L(al, rax), DEFINE_GPR_8L(dl, rdx),
DEFINE_GPR_8L(cl, rcx), DEFINE_GPR_8L(bl, rbx),
DEFINE_GPR_8L(sil, rsi), DEFINE_GPR_8L(dil, rdi),
DEFINE_GPR_8L(bpl, rbp), DEFINE_GPR_8L(spl, rsp),
DEFINE_GPR_8L(r8b, r8), DEFINE_GPR_8L(r9b, r9),
DEFINE_GPR_8L(r10b, r10), DEFINE_GPR_8L(r11b, r11),
DEFINE_GPR_8L(r12b, r12), DEFINE_GPR_8L(r13b, r13),
DEFINE_GPR_8L(r14b, r14), DEFINE_GPR_8L(r15b, r15),

// ---------- FPR 偏移/大小与辅助宏 ----------

// FPR_OFFSET: 用 offsetof 计算浮点寄存器在 struct user 里的偏移。
// 原理: 同 GPR_OFFSET，但基址是 user.i387（user_fpregs_struct），成员名随寄存器而变。
#define FPR_OFFSET(reg) (offsetof(user,i387) + offsetof(user_fpregs_struct,reg))

// FPR_SIZE: 用 sizeof 取 user_fpregs_struct 中该成员的字节大小。
// 原理: FPR 各寄存器宽度不一（2/4/8/16），需按成员实测而非统一填 8。
#define FPR_SIZE(reg) (sizeof(user_fpregs_struct::reg))

// DEFINE_FPR: 定义 x87 控制/状态寄存器，名称与 user 字段名可不同（如 fcw 对应 cwd）。
// 用到 FPR_OFFSET/FPR_SIZE；格式用 uint，因为装的是控制/状态值而非浮点数。
#define DEFINE_FPR(name,dwarf_id,user_name) \
	DEFINE_REGISTER(name,dwarf_id,FPR_SIZE(user_name),FPR_OFFSET(user_name),\
	register_type::fpr,register_format::uint)

// DEFINE_FP_ST: 定义 st0–st7，16 字节，格式 long_double，DWARF 编号 33+n。
// 原理: 硬件 10 字节，但 user_fpregs_struct.st_space 每槽 16 字节，故 size=16、步进 16。
#define DEFINE_FP_ST(number) \
	DEFINE_REGISTER(st ## number,(33+number),16,\
	(FPR_OFFSET(st_space)+number*16),\
	register_type::fpr,register_format::long_double)

// DEFINE_FP_MM: 定义 mm0–mm7，8 字节，格式 vector，DWARF 编号 41+n。
// 原理: mm 是 st 的别名视图，复用 st_space；各槽带 8 字节填充，故偏移步进仍是 16。
#define DEFINE_FP_MM(number) \
	DEFINE_REGISTER(mm ## number,(41+number),8,\
	(FPR_OFFSET(st_space)+number*16),\
	register_type::fpr,register_format::vector)

// DEFINE_FP_XMM: 定义 xmm0–xmm15，16 字节，格式 vector，DWARF 编号 17+n。
// 原理: 用 ## 把 xmm 与编号拼成寄存器名；偏移为 xmm_space 基址 + n*16，连续排列。
#define DEFINE_FP_XMM(number) \
	DEFINE_REGISTER(xmm ## number,(17+number),16,\
	(FPR_OFFSET(xmm_space)+number*16),\
	register_type::fpr,register_format::vector)

// ---------- x87 控制/状态寄存器 ----------

DEFINE_FPR(fcw, 65, cwd),
DEFINE_FPR(fsw, 66, swd),
DEFINE_FPR(ftw, -1, ftw),
DEFINE_FPR(fop, -1, fop),
DEFINE_FPR(frip, -1, rip),
DEFINE_FPR(frdp, -1, rdp),
DEFINE_FPR(mxcsr, 64, mxcsr),
DEFINE_FPR(mxcsrmask, -1, mxcr_mask),

// ---------- st / mm / xmm ----------

DEFINE_FP_ST(0), DEFINE_FP_ST(1), DEFINE_FP_ST(2), DEFINE_FP_ST(3),
DEFINE_FP_ST(4), DEFINE_FP_ST(5), DEFINE_FP_ST(6), DEFINE_FP_ST(7),

DEFINE_FP_MM(0), DEFINE_FP_MM(1), DEFINE_FP_MM(2), DEFINE_FP_MM(3),
DEFINE_FP_MM(4), DEFINE_FP_MM(5), DEFINE_FP_MM(6), DEFINE_FP_MM(7),

DEFINE_FP_XMM(0), DEFINE_FP_XMM(1), DEFINE_FP_XMM(2), DEFINE_FP_XMM(3),
DEFINE_FP_XMM(4), DEFINE_FP_XMM(5), DEFINE_FP_XMM(6), DEFINE_FP_XMM(7),
DEFINE_FP_XMM(8), DEFINE_FP_XMM(9), DEFINE_FP_XMM(10), DEFINE_FP_XMM(11),
DEFINE_FP_XMM(12), DEFINE_FP_XMM(13), DEFINE_FP_XMM(14), DEFINE_FP_XMM(15),

// ---------- 调试寄存器 dr0–dr7 ----------

// DR_OFFSET: 用 offsetof 定位调试寄存器在 struct user.u_debugreg 中的偏移。
// 原理: u_debugreg 是 unsigned long long[8]，每项 8 字节，故偏移为基址 + number*8。
#define DR_OFFSET(number) (offsetof(user,u_debugreg)+number*8)

// DEFINE_DR: 定义调试寄存器 dr0–dr7，大小 8、类型 dr、格式 uint。
// 用途: 存断点/观察点地址与控制位，ch9 硬件断点会读写它们。
#define DEFINE_DR(number) \
	DEFINE_REGISTER(dr ## number,-1,8,DR_OFFSET(number),\
	register_type::dr,register_format::uint)

DEFINE_DR(0), DEFINE_DR(1), DEFINE_DR(2), DEFINE_DR(3),
DEFINE_DR(4), DEFINE_DR(5), DEFINE_DR(6), DEFINE_DR(7)
