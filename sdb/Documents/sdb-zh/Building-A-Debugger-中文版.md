# BUILDING A DEBUGGER
## Write a Native x64 Debugger from Scratch

> **Sy Brand** 著　|　张（WorkBuddy）译　|　依据 No Starch Press 2025 年第一版（747 页）全本翻译

本书带你从空目录开始，用 C++ 在 Linux 上从零写一个 x64 原生调试器 **sdb**。

本中译本包含：前言与全书目录、引言、术语对照表、第 1–22 章全文、附录自测题答案。
代码、命令、寄存器名、ELF/DWARF 常量一律保留原文；术语以《00-术语对照表》为唯一基准。

---

## 《构建调试器：从零编写一个原生 x64 调试器》

Building a Debugger: Write a Native x64 Debugger from Scratch
作者：Sy Brand
出版地：San Francisco（旧金山）

---

### 版权页

《构建调试器》。版权所有 © 2025 Sy Brand 著。

保留所有权利。未经版权所有者及出版方事先书面许可，不得以任何形式或任何方式（电子或机械，包括影印、录音，或任何信息存储与检索系统）复制或传播本作品的任何部分。

第一次印刷

29 28 27 26 25 1 2 3 4 5

ISBN-13: 978-1-7185-0408-0（印刷版）
ISBN-13: 978-1-7185-0409-7（电子书版）

由 No Starch Press® 公司出版。
245 8th Street, San Francisco, CA 94103
电话：+1.415.863.9900
www.nostarch.com；info@nostarch.com

出版人：William Pollock
执行编辑：Jill Franklin
制作经理：Sabrina Plomitallo-González
制作编辑：Miles Bond
策划编辑：Frances Saux
封面插画：Josh Kemble
内文设计：Octopod Studios
技术审校：Peter Cawley
文字编辑：George Hale
校对：Rachel Head

美国国会图书馆控制号：2024048685

如需客户服务咨询，请联系 info@nostarch.com。有关分销、批量销售、企业销售或翻译的信息，请联系 sales@nostarch.com。如需翻译本作品的许可，请联系 rights@nostarch.com。如需举报盗版或盗印副本，请联系 counterfeit@nostarch.com。本书在欧盟负责产品安全与合规的授权代表为 EU Compliance Partner，地址 Pärnu mnt. 139b-14, 11317 Tallinn, Estonia，邮箱 hello@eucompliancepartner.com，电话 +3375690241。

No Starch Press 与 No Starch Press 的铁质标志均为 No Starch Press, Inc. 的注册商标。本书提及的其他产品与公司名称可能为其各自所有者的商标。我们并未在每次出现商标名称时都加上商标符号，而仅以编辑性方式使用这些名称，且是为商标所有者的利益考虑，无意侵犯任何商标。

本书所提供的信息按「现状（As Is）」提供，不附带任何担保。尽管我们在本书的编写过程中已采取一切预防措施，但作者及 No Starch Press, Inc. 均不对任何个人或实体因本书所含信息直接或间接造成或声称造成的任何损失或损害承担任何责任。

---

### 作者简介

Sy Brand 是微软的 C++ 开发者布道师（C++ Developer Advocate）。在开发者工具领域拥有超过 10 年的经验，曾参与性能分析器、编译器、语言运行时、标准库，当然还有调试器的开发工作。他们也参与过 C++、DWARF 与 HSA 标准的制定。

他们以计算机科学一等荣誉学位毕业于圣安德鲁斯大学（University of St. Andrews），主攻编译器实现方向。在技术领域之外，他们是一位已出版作品的诗人、实验影像与音乐的创作者、社会活动家，并且是三只猫和完整一个人类的家长。

### 技术审校者简介

Peter Cawley 是 x64 汇编、ELF 文件、链接器、加载器以及底层系统编程方面的专家。他拥有牛津大学数学与计算机科学一等学位。在高频交易行业愉快地写了多年 C++ 之后，他与妻子和他们的猫一起，退隐到苏格兰一处安静的角落。你可以在网上以 @corsix 的身份经常找到他。

---

### 简明目录

- 致谢 …… xxi
- 引言 …… xxiii
- 缩写列表 …… xxix
- 第 1 章　项目搭建 …… 1
- 第 2 章　编译与计算机体系结构 …… 11
- 第 3 章　附加到进程 …… 25
- 第 4 章　管道、procfs 与自动化测试 …… 51
- 第 5 章　寄存器 …… 67
- 第 6 章　用 x64 汇编测试寄存器 …… 97
- 第 7 章　软件断点 …… 127
- 第 8 章　内存与反汇编 …… 165
- 第 9 章　硬件断点与观察点 …… 185
- 第 10 章　信号与系统调用 …… 213
- 第 11 章　目标文件 …… 247
- 第 12 章　调试信息 …… 283
- 第 13 章　行表 …… 341
- 第 14 章　源码级断点与单步 …… 371
- 第 15 章　调用帧信息 …… 427
- 第 16 章　栈回溯 …… 449
- 第 17 章　共享库 …… 483
- 第 18 章　多线程 …… 513
- 第 19 章　DWARF 表达式 …… 553
- 第 20 章　变量与类型 …… 591
- 第 21 章　表达式求值 …… 629
- 第 22 章　高级话题 …… 681
- 附录：自测题答案 …… 689
- 术语表 …… 695
- 索引 …… 701

---

### 详细目录

- 致谢 …… xxi
- 引言 …… xxiii
  - 什么是调试器？ …… xxiv
  - 我们将构建什么？ …… xxiv
    - 源语言 …… xxiv
    - 局限性 …… xxv
  - 本书内容 …… xxv
  - 目标平台 …… xxvii
    - 给 Windows 用户 …… xxvii
    - 给 macOS 用户 …… xxvii
- 缩写列表 …… xxix
- 第 1 章　项目搭建 …… 1
  - 目录结构 …… 1
    - 编写顶层 CMake 文件 …… 2
    - 构建 libsdb 库 …… 3
    - 构建 sdb 可执行文件 …… 4
  - 让依赖可用 …… 5
  - 使用 vcpkg 管理依赖 …… 7
  - 测试 …… 8
  - 小结 …… 10
- 第 2 章　编译与计算机体系结构 …… 11
  - 编译 …… 12
    - 编码 …… 13
    - 调试信息 …… 13
  - 操作系统与调试器 …… 14
    - 程序加载 …… 15
    - 用户空间与内核空间 …… 16
    - 虚拟内存 …… 17
    - 调试 API …… 18
    - 信号 …… 18
  - 计算机体系结构 …… 19
    - 寄存器 …… 20
    - 程序计数器 …… 20
    - 汇编与指令编码 …… 20
    - 字节序 …… 21
    - 栈帧 …… 22
  - 小结 …… 23
  - 自测题 …… 23
- 第 3 章　附加到进程 …… 25
  - 进程交互 …… 25
    - fork 与 exec …… 26
    - ptrace …… 26
  - 启动与附加到进程 …… 27
    - main 函数 …… 27
    - attach 函数 …… 28
  - 添加用户界面 …… 31
  - 处理用户输入 …… 33
  - 手动测试 …… 36
  - 重构为库 …… 36
    - 创建 process 类型 …… 37
    - 实现 launch 与 attach …… 40
    - 错误处理 …… 41
    - 销毁进程 …… 44
    - 恢复进程 …… 44
    - 等待信号 …… 45
  - 小结 …… 49
  - 自测题 …… 49
- 第 4 章　管道、procfs 与自动化测试 …… 51
  - 测试用例 …… 51
  - 测试进程启动 …… 52
  - 用于进程间通信的管道 …… 54
  - Linux procfs …… 60
  - 测试进程附加 …… 62
  - 测试进程恢复 …… 65
  - 小结 …… 66
  - 自测题 …… 66
- 第 5 章　寄存器 …… 67
  - x64 寄存器 …… 67
    - 通用寄存器 …… 68
    - 浮点与向量 …… 69
    - 调试 …… 70
  - 与 ptrace 的交互 …… 70
  - 描述寄存器 …… 72
    - X 宏 …… 74
    - 寄存器表 …… 75
  - 寄存器交互 …… 79
    - 读取 …… 83
    - 写入 …… 85
    - 故障排查 …… 90
  - 小结 …… 94
  - 自测题 …… 94
- 第 6 章　用 x64 汇编测试寄存器 …… 97
  - 为何用汇编测试？ …… 97
  - x64 汇编入门 …… 98
  - 测试准备 …… 99
  - 发起系统调用 …… 102
  - printf …… 103
  - 通用寄存器 …… 104
  - MMX …… 106
  - SSE …… 106
  - x87 …… 107
  - 寄存器读取 …… 109
  - 向用户暴露寄存器 …… 112
    - help 命令 …… 112
    - 寄存器读取 …… 113
    - 寄存器写入 …… 117
    - 寄存器交互 …… 124
  - 小结 …… 125
  - 自测题 …… 125
- 第 7 章　软件断点 …… 127
  - 硬件断点与软件断点 …… 128
  - 实现软件断点 …… 128
    - 表示位置 …… 129
    - 创建断点位点 …… 130
    - 管理断点位点 …… 132
    - 测试断点位点管理 …… 140
    - 启用断点 …… 144
    - 停用断点 …… 146
  - 将断点加入调试器 …… 146
    - 列出 …… 147
    - 设置 …… 148
    - 启用、停用与删除 …… 149
    - 提供帮助 …… 149
  - 确定在何处设置断点 …… 150
    - 地址无关可执行文件 …… 151
    - 断点测试 …… 153
  - 继续 …… 156
  - 自动化测试 …… 159
  - 小结 …… 164
  - 自测题 …… 164
- 第 8 章　内存与反汇编 …… 165
  - 内存操作 …… 166
    - 读取与写入 …… 166
    - 向用户暴露内存 …… 170
    - 测试内存操作 …… 174
  - 反汇编 …… 176
  - 小结 …… 184
  - 自测题 …… 184
- 第 9 章　硬件断点与观察点 …… 185
  - 调试寄存器 …… 186
  - 实现硬件断点 …… 187
    - 跟踪 …… 187
    - 设置 …… 192
    - 清除 …… 196
  - 测试硬件断点 …… 197
  - 观察点 …… 202
    - 向用户暴露观察点 …… 206
    - 测试观察点 …… 210
  - 小结 …… 211
  - 自测题 …… 211
- 第 10 章　信号与系统调用 …… 213
  - 信号处理函数 …… 213
  - 打印停止信息 …… 217
    - 跟踪调试寄存器分配 …… 219
    - 跟踪观察点值 …… 221
    - 显示停止信息 …… 223
  - 捕获点 …… 225
    - 跟踪系统调用 …… 225
    - 向用户暴露系统调用捕获点 …… 233
  - 测试系统调用捕获点 …… 239
  - 信号与中断的内部机制 …… 241
  - 小结 …… 246
  - 自测题 …… 246
- 第 11 章　目标文件 …… 247
  - 什么是 ELF？ …… 248
    - 节与段 …… 248
    - 文件结构 …… 250
  - ELF 文件头解析 …… 250
  - 节头解析 …… 253
  - 字符串表 …… 255
    - 获取节名 …… 256
    - 构建节映射 …… 256
    - 解析通用字符串表 …… 258
  - 文件地址、文件偏移与虚拟地址 …… 259
  - 解析符号表 …… 265
  - 创建 target 类型 …… 272
    - 辅助向量 …… 273
    - 目标 …… 274
  - 测试 …… 280
  - 小结 …… 281
  - 自测题 …… 281
- 第 12 章　调试信息 …… 283
  - DWARF 简介 …… 284
    - DWARF 节 …… 284
    - DIE 二进制编码 …… 287
  - 获取常量文件 …… 289
  - 解析缩写表 …… 290
    - 整数编码 …… 291
    - 条目结构 …… 292
    - DWARF 游标 …… 292
    - 提取 …… 296
  - 解析编译单元头 …… 298
  - 解析 DIE …… 301
    - 实现形式跳过 …… 306
    - 遍历 DIE 树 …… 309
  - 读取属性 …… 313
  - 为 DIE 增加属性支持 …… 320
    - 优化子节点迭代器 …… 320
    - 提取 DIE 地址范围 …… 321
    - 检查偏移并支持范围列表 …… 327
  - 扩展 dwarf 类型 …… 329
    - 获取 DIE 名称 …… 332
    - 为 DIE 建立索引 …… 333
  - 测试解析器 …… 335
  - 小结 …… 339
  - 自测题 …… 339
- 第 13 章　行表 …… 341
  - 行表内容 …… 342
  - 解读行表程序 …… 342
    - 程序头 …… 342
    - 抽象机 …… 350
    - 程序指令 …… 355
  - 按行号或文件地址检索条目 …… 364
  - DIE 行属性辅助函数 …… 366
  - 测试解释器 …… 368
  - 小结 …… 368
  - 自测题 …… 369
- 第 14 章　源码级断点与单步 …… 371
  - 函数内联 …… 372
  - 检索内联函数栈 …… 376
    - 跟踪内联 …… 376
    - 查找当前栈 …… 379
  - 源码级单步 …… 382
    - 单步进入 …… 382
    - 单步跳过 …… 387
    - 单步跳出 …… 389
    - 向用户暴露单步 …… 392
  - 源码级断点 …… 393
    - 展开断点位点 …… 395
    - 确定断点位点类型 …… 396
    - 实现断点函数 …… 399
    - 创建断点子类型 …… 400
    - 创建断点 …… 405
    - 向用户暴露断点 …… 407
  - 打印当前正在执行的源代码 …… 412
  - 测试 …… 418
    - 断点 …… 418
    - 单步 …… 421
  - 小结 …… 425
  - 自测题 …… 426
- 第 15 章　调用帧信息 …… 427
  - 一个回溯示例 …… 428
  - DWARF 调用帧信息 …… 429
    - 公共信息项 …… 430
    - 帧描述项 …… 433
  - 解析公共信息项 …… 433
  - 解析帧描述项 …… 439
  - 查找帧描述项 …… 441
    - 解析 EH 帧头 …… 442
    - 搜索 EH 帧表 …… 444
  - 将解析器加入调试器 …… 447
  - 小结 …… 448
  - 自测题 …… 448
- 第 16 章　栈回溯 …… 449
  - 执行调用帧信息 …… 449
    - 表示规则 …… 451
    - 返回寄存器 …… 453
    - 编写栈回溯器 …… 455
    - 执行指令 …… 457
  - 执行寄存器规则 …… 463
  - 栈回溯 …… 464
    - 创建栈帧类型 …… 465
    - 跟踪与操作栈帧 …… 465
    - 理解栈回溯算法 …… 467
    - 编写栈回溯函数 …… 471
  - 向用户暴露栈回溯 …… 475
    - 添加 up 与 down 命令 …… 475
    - 从其他栈帧读取寄存器 …… 477
    - 打印回溯 …… 479
  - 测试 …… 480
  - 小结 …… 482
  - 自测题 …… 482
- 第 17 章　共享库 …… 483
  - 程序加载 …… 484
    - 静态可执行文件 …… 486
    - 动态可执行文件 …… 486
  - 加载依赖 …… 487
    - .dynamic 节 …… 487
    - rendezvous 结构 …… 489
  - 重定位 …… 490
    - 全局偏移表 …… 492
    - 重定位记录 …… 493
    - 过程链接表 …… 494
  - 跟踪共享库加载 …… 495
    - 添加断点命中回调 …… 496
    - 定位 rendezvous 结构 …… 497
    - 处理多个 ELF 文件 …… 500
    - 读取已加载库列表 …… 505
  - 测试 …… 509
  - 小结 …… 510
  - 自测题 …… 511
- 第 18 章　多线程 …… 513
  - Linux 上的线程 …… 513
    - pthreads 库 …… 514
    - 竞态条件 …… 515
    - ptrace 与 procfs …… 516
  - 跟踪线程 …… 516
    - 捕获新线程 …… 517
    - 识别线程创建 …… 517
    - 表示线程状态 …… 518
  - 支持多线程进程 …… 521
  - 多线程信号处理 …… 528
    - 更新信号处理函数 …… 530
    - 停止与恢复线程 …… 532
    - 清理已退出的线程 …… 535
    - 报告生命周期事件 …… 536
    - 处理信号 …… 537
  - 在目标中跟踪线程 …… 540
  - 向用户暴露线程 …… 545
  - 测试 …… 549
  - 小结 …… 551
  - 自测题 …… 551
- 第 19 章　DWARF 表达式 …… 553
  - DWARF 表达式的分类 …… 554
    - 单位置描述 …… 555
    - 简单位置描述 …… 555
    - 复合位置描述 …… 556
  - 执行简单位置描述 …… 556
    - 定义结果类型 …… 556
    - 求值表达式 …… 558
    - 执行栈操作 …… 559
    - 查找当前简单位置描述 …… 560
    - 处理操作码范围 …… 561
    - 处理单个操作码 …… 562
    - 执行栈操作 …… 564
    - 执行解引用指令 …… 565
    - 将特定实体压入栈 …… 566
    - 执行算术、位运算与关系运算 …… 566
    - 执行控制流指令 …… 569
    - 执行非地址位置类型 …… 569
    - 处理复合位置 …… 570
  - 执行位置列表 …… 571
  - 向用户暴露属性 …… 574
  - 扩展栈回溯器 …… 576
  - 读取全局变量 …… 580
    - 读取 DWARF 表达式结果 …… 580
    - 为全局变量建立索引 …… 584
    - 添加变量查找接口 …… 586
  - 测试 …… 587
  - 小结 …… 590
  - 自测题 …… 590
- 第 20 章　变量与类型 …… 591
  - 类型 DIE …… 592
    - 基础类型 …… 593
    - 数组类型 …… 593
    - 类类型与联合体类型 …… 594
    - 成员指针类型 …… 596
  - 存储类型信息 …… 597
  - 可视化类型化数据 …… 602
    - 成员指针 …… 603
    - 指针 …… 604
    - 类 …… 605
    - 数组 …… 609
    - 基础类型 …… 611
  - 查找局部变量 …… 612
  - 解析间接名称 …… 615
  - 向用户暴露变量 …… 621
  - 测试 …… 625
  - 小结 …… 628
  - 自测题 …… 628
- 第 21 章　表达式求值 …… 629
  - 支持表达式求值 …… 630
  - 扩展名称查找 …… 631
  - 解析参数 …… 634
    - 表示内建类型 …… 635
    - 解析单个参数 …… 637
    - 收集所有参数 …… 638
  - 重载决议 …… 640
  - 调用约定 …… 644
    - 参数分类 …… 644
    - 传递参数 …… 646
    - 返回值 …… 647
  - 在调试器中调用函数 …… 647
    - 执行底层被调试进程内调用 …… 647
    - 为参数分配内存 …… 649
    - 参数分类 …… 650
    - 检查调用是否平凡 …… 657
    - 识别构造函数与析构函数 …… 658
    - 检查非对齐字段 …… 660
    - 实现参数传递 …… 661
    - 读取返回值 …… 665
    - 为成员函数建立索引 …… 667
  - 执行高层被调试进程内调用 …… 670
  - 求值表达式 …… 671
  - 向用户暴露表达式求值 …… 673
  - 测试求值器 …… 674
  - 小结 …… 678
  - 自测题 …… 679
- 第 22 章　高级话题 …… 681
  - 远程调试 …… 681
  - 开发工具通信 …… 682
    - GDB 机器接口 …… 683
    - 调试适配器协议 …… 684
    - 你应该使用什么 …… 685
  - 线程局部存储 …… 685
  - 时光回溯调试 …… 686
  - 异常捕获点 …… 687
  - 非停止模式 …… 687
  - 跟随 fork 模式 …… 688
  - 小结 …… 688
- 附录：自测题答案 …… 689
- 术语表 …… 695
- 索引 …… 701

---

### 致谢

如果没有许多人的工作与支持，这本书根本不会存在。

感谢我的编辑 Frances Saux 与 Miles Bond，他们不知疲倦地帮我删去了那些英式表达，以及我那偏爱被动语态的毛病。也感谢我的技术审校 Peter Cawley，感谢他耐心地陪我啃完这本厚重的书。感谢我生命中那些在过去两年里，忍受我只谈论书稿进度、别无其他话题的人，尤其是 Lizzie、Maren 和 Quinn。感谢 Yoshua Wuyts，我们之间许多次交谈帮助我打磨了书中的若干部分。感谢 Kyle Loveless 指出几处错误。


## 引言

> 本章对应原书第 xxiii–xxviii 页。

你有没有在某一行代码上设过断点，然后好奇它到底是怎么工作的？或者打印过某个变量的值，进而想知道调试器究竟是如何知道该到内存的哪个位置去取它的？又或者，你想弄明白：当你把调试器附加到一个已有的进程、并让它按你的意志行事时，计算机内部究竟发生了什么。

如果是这样，那这本书正是为你而写的。《Building a Debugger》将为调试器去魅——它常常像是一个黑盒。本书会揭示调试器是如何运作的，并带着你亲手构建一个属于自己的调试器：从文件系统上一个空空如也的文件夹开始，最终得到一个能单步执行你的程序、设置断点、读取变量，以及做更多事情的可用的工具。在这个过程中，你还会收获大量关于 Linux、操作系统整体，以及计算机系统底层运作机制的知识。

### 什么是调试器？

一切都始于一只有蛾子。1947 年，哈佛大学的一个团队正在研制 Harvard Mark II 机电计算机。这台庞大的机器重达 20 公吨以上，占去了 370 多平方米的空间。

9 月 9 日，团队在诊断 Mark II 的一处故障时，把问题追溯到了一个相当不寻常的根源：一只蛾子卡进了这台机器所依托的某个电磁继电器里，导致机器发生故障。在他们移除这只小虫之后，把它贴在了日志记录簿上，并附上了一句话：「First actual case of a bug being found（首次发现 bug 的真实案例）。」尽管在这起事件之前，计算机科学家就已经在使用「bug」这个词了，但这只可怜飞蛾的逝去，却推动了这个词在词汇表中的广泛使用。

不过，大多数时候我们并不是在系统里寻找真正的 bug，因此并不需要螺丝刀和放大镜来定位问题。相反，我们需要的是一个能够追踪、操纵并可视化系统上另一个正在运行的程序的状态的程序。这样的程序就叫作调试器。

开发者通常会用调试器来完成这样一些任务：追踪代码运行时的控制流；在执行的各个节点检查变量的值；在预先设定的位置把程序停下来；以及在正在运行的进程内部执行函数。

在本书中，我们特别关注的是那些直接运行在你的中央处理器（CPU）之上、由 C、C++、Rust 或 FORTRAN 这类语言写成的编译后代码的调试器。用于这些程序的调试器需要直接与操作系统和底层硬件打交道，而这能带领我们深入洞察计算机到底是如何工作的。

### 我们要构建什么？

在本书的进程中，我们会构建一个面向原生代码的命令行调试器。我将把这个调试器称作 sdb，意思是 Sy 的调试器（Sy’s Debugger），不过你可以随意给你的调试器起任何名字。（不过，你或许应该避免与已有的调试器同名，比如 GDB 和 LLDB。）

一开始，这个项目只会由一个单一的可执行文件 sdb 组成，用户可以在命令行上与它交互。随着我们不断推进，我们会把调试器的大部分功能构建成一个库 libsdb，然后再编写一个命令行驱动程序来使用它的功能。这样的设计会让为代码编写自动化测试变得更轻松，并且让你能够开发出以编程方式与调试器交互的应用程序。

#### 源语言

我们会用 C++17 来编写调试器的源代码。不过，我要教给你的这些技术并不专属于 C++，如果你愿意，也可以选择另一种语言。尽管用 C、C++ 或 Rust 这类编译型语言来处理某些底层机制会更轻松，但没有任何东西能阻止你把本书的代码翻译成像 Python 这样的更高级语言。

sdb 的代码可以在 https://github.com/TartanLlama/sdb 获取。每一章都有自己对应的分支。例如，第 1 章的代码位于 https://github.com/TartanLlama/sdb/tree/chapter-1。

本书假定你具备 C++ 的基础认知。如果你懂其他类 C 的语言，也许也能比较轻松地跟下来。要温习 C++，我推荐在线参考 https://cppreference.com，以及 Josh Lospinoso 所著的 *C++ Crash Course*（No Starch Press，2019）。我也会在正文的旁注里讲解 C++ 的某些高级或现代特性。

#### 局限性

我们在本书中要写的这个调试器不是线程安全的。我们会假定只有单个线程在使用它，而且我无法保证它在多线程环境下使用时还能正常工作。我之所以选择这样的设计，是因为要让项目具备线程安全性，就需要多得多的、与调试器核心活动无关的额外代码。如果你想的话，欢迎自行把你的调试器改成线程安全的。

### 本书内容一览

在每一章里，我们都会攻克一个调试器特性，探讨理解它所需的背景知识，并添加代码把它实现出来：

- **第 1 章：项目搭建（Project Setup）** —— 引导你搭建构建调试器所需的环境。
- **第 2 章：编译与计算机体系结构（Compilation and Computer Architecture）** —— 为你提供通读本书所需的理论知识，包括 Linux 上用户空间与内核空间的信息、编译的过程、操作系统如何加载程序，等等。
- **第 3 章：附加到进程（Attaching to a Process）** —— 引导你启动并附加到 Linux 进程，并开始实现调试器库与命令行驱动程序。
- **第 4 章：管道、procfs 与自动化测试（Pipes, procfs, and Automated Testing）** —— 介绍 Linux 上的进程间通信方法，以及使用进程文件系统（procfs）来获取系统上进程的信息，并帮助你为调试器起步搭建一套自动化测试套件。
- **第 5 章：寄存器（Registers）** —— 详述 x64 系统上可用的硬件寄存器，包括通用寄存器、浮点寄存器和调试寄存器，以及调试器如何与它们交互。
- **第 6 章：用 x64 汇编测试寄存器（Testing Registers with x64 Assembly）** —— 带你入门 x64 汇编语言，并展示如何用它来测试上一章实现的硬件寄存器功能。
- **第 7 章：软件断点（Software Breakpoints）** —— 解释软件断点在 x64 系统上是如何工作的，并引导你把对它们的支持添加到调试器中。
- **第 8 章：内存与反汇编（Memory and Disassembly）** —— 帮你添加读取并操纵正在运行的进程的内存、以及反汇编当前正在执行的机器码的功能。
- **第 9 章：硬件断点与观察点（Hardware Breakpoints and Watchpoints）** —— 帮你把对硬件断点和内存观察点的支持添加到调试器中。
- **第 10 章：信号与系统调用（Signals and Syscalls）** —— 加深你对 Unix 信号和 Linux 系统调用的理解，并帮助你扩展调试器的功能以处理它们。
- **第 11 章：目标文件（Object Files）** —— 介绍 Linux 的目标文件格式 ELF，并引导你为它编写一个解析器。
- **第 12 章：调试信息（Debug Information）** —— 介绍 Linux 目标文件的调试信息格式，并帮助你实现一个针对该格式的解析器。
- **第 13 章：行表（Line Tables）** —— 描述调试信息如何编码源代码与机器码之间的映射，并详述如何为这一信息编写解析器。
- **第 14 章：源码级断点与单步（Source-Level Breakpoints and Stepping）** —— 帮你利用前面几章描述的调试信息格式，在源代码层面（而不是机器码层面）上实现断点与代码单步。
- **第 15 章：调用帧信息（Call Frame Information）** —— 描述 Linux 用来编码程序调用栈布局的格式，并引导你实现它的解析器。
- **第 16 章：栈回溯（Stack Unwinding）** —— 描述如何使用上一章创建的解析器，实现一个能够生成程序调用栈回溯、并把硬件寄存器恢复到函数调用开始之前取值的栈回溯器。
- **第 17 章：共享库（Shared Libraries）** —— 详述 Linux 系统如何加载并追踪共享库，并帮助你扩展调试器以支持调试从共享库加载的代码。
- **第 18 章：多线程（Multithreading）** —— 描述 Linux 如何使用线程来支持同时执行多个任务的程序，并帮助你把对多线程程序调试的支持添加到调试器中。
- **第 19 章：DWARF 表达式（DWARF Expressions）** —— 探索 DWARF 表达式如何编码运行中程序的变量位置，并引导你扩展调试信息解析器以支持它们。
- **第 20 章：变量与类型（Variables and Types）** —— 涵盖调试信息中变量与类型描述的格式，并帮助你在调试器中添加对可视化变量内容的基本支持。
- **第 21 章：表达式求值（Expression Evaluation）** —— 引导你编写一个简单的表达式求值引擎，让调试器用户能够在正在运行的进程内部执行函数调用。
- **第 22 章：进阶主题（Advanced Topics）** —— 简要描述一些其他的调试器特性，如果你想进一步扩展自己的调试器，可以自行去研究。

大多数章节都会以一组自测题收尾。你会在本书的附录中找到这些题目的示例答案。

### 目标平台

本书所描述的调试器将以 64 位 x86 的 Linux 系统为目标平台。在全书里，我会用 x64 这个词来指代 x86 的 64 位版本。我不会对你使用哪种发行版做任何假设；所提供的代码在 Ubuntu 上应该和在 Fedora、Arch，或是你无聊时亲手搭的某个 Linux-from-scratch 怪物上一样好使。

我确实假定你已经装好了一个 C++ 编译器、binutils，以及像 make 这样的 C++ 构建系统。在基于 Debian 的系统上，你可以用下面这条命令一次性装好所有这些：

```bash
apt install build-essential
```

### 给 Windows 用户

如果你用的是 Windows，最好的办法是安装 Windows 的 Linux子系统（Windows Subsystem for Linux，WSL）。有了这套环境，你就能够几乎无缝地从 Windows 上开发你的应用程序，并在 Linux 上运行它。WSL 的安装过程详见 https://aka.ms/wsl。

在撰写本文时，打开一个提权后的命令提示符（使用「Run as administrator」），然后执行下面的命令就会安装好全部 WSL 组件以及 Ubuntu：

```bash
wsl --install
```

### 给 macOS 用户

如果你使用的是 x64 的 macOS 系统，可以安装一个 Linux 虚拟机；或者，如果你想要更轻量一点的方案，也可以使用一个 Docker 容器。要运行虚拟机，你可以用 UTM，地址是 https://mac.getutm.app。关于安装和使用 Docker 的说明，可以在 https://www.docker.com 找到。

如果你使用的是基于 ARM 的 Mac，比如搭载了 M1 或 M2 芯片的机器，那你的处境就更棘手一些，因为目前 x64 的仿真技术还不能为本书中的代码提供足够的支持。你可以安装一个基于 ARM 的 Linux 虚拟机或 Docker 容器，并尝试把那些 x64 专属的代码改写成适配 ARM 的版本，但那样你就得自己去独立研究可用的硬件寄存器与调用约定。如果你觉得自己还没准备好做这些，我建议找一台二手的 x64 系统来用。


## 《Building a Debugger》中英术语对照表（翻译基准）

> 本表是全书中译的统一术语基准。翻译过程中所有章节都以此为准。
> 规则：**同一英文术语，全书只用同一个中文译法。**
> 表中标注「不译」的术语在正文中直接保留英文，不做翻译，以免造成理解困难。

---

### 一、翻译总原则

| 类别 | 处理方式 | 例子 |
|---|---|---|
| 标准技术术语 | 采用中文社区通行的既有译法 | register → 寄存器，breakpoint → 断点 |
| 无通行译法的底层概念 | **首次出现时**「中文（English）」，之后只用中文 | load bias → 加载偏置（load bias） |
| ABI/文件格式/专有 extension 名 | 保留原文 | ELF、DWARF、DW_AT_name、DIE |
| 系统调用、库函数、宏、类型名 | 保留原文代码形式 | `ptrace`、`waitpid`、`Elf64_Ehdr` |
| 寄存器名 | 保留原文，小写斜体 | `rip`、`rsp`、`dr0` |
| 中英混排 | 中文与英文/数字之间加空格 | 「用 dwarf 类解析」 |
| 代码与日志输出 | **一字不改**原样保留；必要的中文解释放在代码块之外的译者注里 | — |

#### 易犯的机翻错误（必须避免）

| 不要这样翻 | 应该这样翻 |
|---|---|
| attach 到进程 = 「附上」/「连接」 | 「附加到进程（attach）」 |
| inferior = 「下级的」/「劣等的」 | 「被调试进程（inferior）」 |
| site = 「站点」 | （断点）「位点（site）」 |
| step over = 「走过」 | 「单步跳过（step over）」 |
| unwind = 「展开/解开」（单独用时） | 「栈回溯（stack unwinding）」 |
| displacement = 「位移」 | 「步进量（displacement）」 |
| prologue/epilogue = 「序言/尾声」 | 「函数序言（prologue）/函数尾声（epilogue）」 |
| eightbyte = 「八字节」 | 「八字节组（eightbyte）」——SysV ABI 的专门概念 |
| trap = 「陷阱」或「捕获」混用 | 硬件层面统一用「陷入/陷阱」，软件断点统一用「触发陷阱」 |
| frame = 「帧」还是「框架」？ | 一律用「栈帧」，不用「框架」 |
| condition = 「条件」 vs 「情况」 | `DW_OP_*` 里的 relational operation 用「关系运算」 |

---

### 二、缩写对照

| 缩写 | 英文全称 | 中文 | 处理 |
|---|---|---|---|
| ABI | application binary interface | 应用程序二进制接口 | 首次写「应用程序二进制接口（ABI）」，之后写 ABI |
| ASLR | address space layout randomization | 地址空间布局随机化 | 保留 ASLR，可展开说明 |
| AVX | Advanced Vector Extensions | 高级向量扩展 | 保留 AVX |
| CFA | canonical frame address | 规范帧地址 | 写「规范帧地址（CFA）」 |
| CFI | call frame information | 调用帧信息 | 写「调用帧信息（CFI）」 |
| CIE | common information entry | 公共信息项 | 写「公共信息项（CIE）」 |
| DAP | Debug Adapter Protocol | 调试适配器协议 | 保留 DAP |
| Debug info | debug information | 调试信息 | — |
| DIE | DWARF information entry | DWARF 信息项 | 写「DWARF 信息项（DIE）」 |
| DR0–DR7 | debug register | 调试寄存器 | 保留 DR0 等写法 |
| ELF | executable and linkable format | 可执行与可链接格式 | 保留 ELF |
| FDE | frame description entry | 帧描述项 | 写「帧描述项（FDE）」 |
| FPR | floating-point register | 浮点寄存器 | — |
| GDB | GNU debugger | GNU 调试器 | 保留 GDB |
| GDB/MI | GDB machine interface | GDB 机器接口 | 保留 |
| GDB RSP | GDB remote serial protocol | GDB 远程串行协议 | 保留 |
| GOT | global offset table | 全局偏移表 | 写「全局偏移表（GOT）」 |
| GPR | general-purpose register | 通用寄存器 | — |
| LSB | Linux Standard Base | Linux 标准基础 | 少见，保留 |
| PLT | procedure linkage table | 过程链接表 | 写「过程链接表（PLT）」 |
| PIE | position-independent executable | 地址无关可执行文件 | 保留 PIE |
| PID/TID/PGID/TGID | process/thread/group identifier | 进程/线程/进程组/线程组标识符 | 保留缩写 |
| RAII | resource acquisition is initialization | 资源获取即初始化 | 保留 RAII |
| SIMD | single instruction, multiple data | 单指令多数据 | 保留 SIMD |
| SSE | Streaming SIMD Extensions | 流式 SIMD 扩展 | 保留 SSE |
| SysV ABI | System V application binary interface | System V ABI | 保留 |
| TLS | thread-local storage | 线程局部存储 | 写「线程局部存储（TLS）」 |
| vDSO | virtual dynamic shared object | 虚拟动态共享对象 | 保留 vDSO |
| DWARF | （无官方全称，与 ELF 搭配的调试格式） | — | 始终不译 |

---

### 三、核心概念对照

#### 调试器基础

| English | 中文 | 备注 |
|---|---|---|
| debugger | 调试器 | |
| inferior | 被调试进程（inferior） | 全书主角进程，务必统一 |
| attach / launch | 附加（attach）/ 启动（launch） | 动词用「附加到」「启动」 |
| detach | 脱离（detach） | |
| process tracing | 进程追踪 | |
| breakpoint | 断点 | |
| software breakpoint | 软件断点 | 靠改写指令实现 |
| hardware breakpoint | 硬件断点 | 靠 DR 寄存器实现 |
| watchpoint | 观察点 | 读/写/读写的内存监视 |
| catchpoint | 捕获点 | 如 syscall catchpoint 系统调用捕获点 |
| stop point | 停止点 | 断点与观察点的统称 |
| breakpoint site | 断点位点（site） | 书中 site 与 breakpoint 是一对多 |
| break at / hit a breakpoint | 命中断点 | 统一用「命中」 |
| continue | 继续（continue） | 命令名保留 `continue` |
| step in / step over / step out | 单步进入 / 单步跳过 / 单步跳出 | 命令分别为 `step`、`next`、`finish` 风格 |
| single-step / step | 单步 | Trap Flag 场景用「单步执行」 |
| trap flag | 陷阱标志（TF） | EFLAGS/RFLAGS 中的 TF 位 |
| Trap Flag | 陷阱标志 | |
| all-stop mode | 全停模式 | 一个线程停则全停 |
| non-stop mode | 非停止模式 | |
| backtrace | 调用栈回溯 | |
| core dump | 核心转储 | |
| time-travel debugging | 时光回溯调试 / 反向调试 | 建议「时光回溯调试」 |
| remote debugging | 远程调试 | |
| anti-debugging | 反调试 | |

#### 进程、信号与系统调用

| English | 中文 | 备注 |
|---|---|---|
| syscall / system call | 系统调用（syscall） | |
| signal | 信号 | SIGTRAP 等原样保留 |
| signal handler | 信号处理函数 | |
| signal-stop / group-stop | 信号停止 / 组停止 | |
| fork / exec | `fork` / `exec` | 原样保留 |
| pipe | 管道 | |
| inter-process communication (IPC) | 进程间通信（IPC） | |
| procfs | proc 文件系统（procfs） | `/proc` |
| waitpid | 等待子进程状态变化 | 函数名保留 |
| user space / kernel space | 用户空间 / 内核空间 | |
| virtual memory | 虚拟内存 | |
| memory paging | 内存分页 | |
| address space | 地址空间 | |
| auxiliary vector (auxv) | 辅助向量（auxv） | |
| thread / process | 线程 / 进程 | |
| thread group | 线程组 | |
| preemption | 抢占 | |
| race condition | 竞态条件 | |
| reentrant / async-signal-safe | 可重入 / 异步信号安全 | |
| nondeterministic behavior | 非确定性行为 | |

#### 编译器、目标文件与动态链接

| English | 中文 | 备注 |
|---|---|---|
| compiler / assembler / linker | 编译器 / 汇编器 / 链接器 | |
| object file | 目标文件 | |
| executable | 可执行文件 | |
| section / segment | 节（section）/ 段（segment） | 必须区分：链接视图用节，执行视图用段 |
| section header / program header | 节头 / 程序头 | |
| ELF header | ELF 文件头 | |
| string table | 字符串表 | |
| symbol table | 符号表 | |
| relocation | 重定位 | |
| global offset table (GOT) | 全局偏移表（GOT） | |
| procedure linkage table (PLT) | 过程链接表（PLT） | |
| lazy binding | 延迟绑定 | |
| dynamic linker | 动态链接器 | |
| rendezvous structure | rendezvous 结构（汇合结构） | 书中写 `r_debug`，保留 rendezvous |
| load bias | 加载偏置（load bias） | 实际加载地址 - 文件中假定的加载地址 |
| section load bias | 节的加载偏置 | |
| shared library | 共享库 | |
| static / dynamic executable | 静态 / 动态可执行文件 | |
| weak symbol | 弱符号 | |
| name mangling | 名字改编（name mangling） | |
| aligned / alignment | 对齐 | |
| entry point | 入口点 | |

#### CPU 与寄存器

| English | 中文 | 备注 |
|---|---|---|
| register | 寄存器 | |
| general-purpose register (GPR) | 通用寄存器 | |
| floating-point register (FPR) | 浮点寄存器 | |
| status/control register | 状态/控制寄存器 | |
| program counter / instruction pointer | 程序计数器 / 指令指针 | `rip` |
| stack pointer | 栈指针 | `rsp` |
| base pointer / frame pointer | 基址指针 / 帧指针 | `rbp` |
| flags register | 标志寄存器 | `rflags` |
| debug register | 调试寄存器 | DR0–DR7 |
| MMX / SSE / AVX / x87 | 保留原文 | 寄存器组名 |
| caller-saved / callee-saved | 调用者保存 / 被调用者保存 | |
| endianness | 字节序 | little-endian 小端序；big-endian 大端序 |
| sign extension / zero extension | 符号扩展 / 零扩展 | |
| two's complement | 二进制补码 | |
| opcode / operand / mnemonic | 操作码 / 操作数 / 助记符 | |
| instruction encoding | 指令编码 | |
| disassembler / disassembly | 反汇编器 / 反汇编 | |
| immediate operand | 立即数操作数 | |
| integer constant | 整型常量 | |
| canonical form | 规范形式 | |

#### 栈、调用约定与 ABI

| English | 中文 | 备注 |
|---|---|---|
| stack frame | 栈帧 | |
| call stack | 调用栈 | |
| frame prologue / epilogue | 函数序言 / 函数尾声 | |
| stack unwinding | 栈回溯（unwinding） | 过程；结果称「回溯」 |
| canonical frame address (CFA) | 规范帧地址（CFA） | |
| return address | 返回地址 | |
| calling convention | 调用约定 | |
| parameter / argument passing | 参数传递 | |
| return value | 返回值 | |
| eightbyte | 八字节组（eightbyte） | SysV 参数分类单位 |
| classification | （参数）分类 | 分为 INTEGER / SSE / MEMORY 等类，类名不译 |
| register spill / stack slot | 寄存器溢出 / 栈槽 | |
| hidden pointer / sret pointer | 隐藏指针 / 返回值指针 | |
| member pointer | 成员指针 | C++ 特有 |
| non-trivial for the purposes of calls (NTFPOC) | 对调用而言非平凡（NTFPOC） | 首次展开，之后用 NTFPOC |
| trampoline | 跳板（trampoline） | |
| move-only type / move semantics | 只可移动类型 / 移动语义 | |
| RAII / smart pointer | RAII / 智能指针 | |

#### DWARF 调试信息

| English | 中文 | 备注 |
|---|---|---|
| debug information | 调试信息 | |
| compile unit (CU) | 编译单元（CU） | |
| DIE (DWARF information entry) | DWARF 信息项（DIE） | |
| DIE tree | DIE 树 | |
| sibling / child / parent | 兄弟 / 子 / 父 | |
| tag | 标签（tag） | `DW_TAG_*` 保留 |
| attribute | 属性（attribute） | `DW_AT_*` 保留 |
| form | 形式（form） | `DW_FORM_*` 保留，`DW_FORM_*` 一律不译 |
| abbreviation table (abbrev table) | 缩写表（abbrev） | |
| section: `.debug_info` etc. | 保留原名 | `.debug_info` / `.debug_abbrev` / `.debug_line` / `.debug_str` / `.debug_line_str` / `.debug_ranges` / `.debug_rnglists` / `.debug_addr` / `.debug_frame` / `.eh_frame` |
| line table / line number program | 行表 / 行表程序 | |
| line table entry / row | 行表条目 / 行 | |
| line table program header | 行表程序头 | |
| special / standard / extended opcode | 特殊 / 标准 / 扩展操作码 | |
| abstract machine | 抽象机 | 行表程序的状态机 |
| sequence | 序列 | 行表中的指令序列 |
| address range / range list | 地址范围 / 范围列表 | |
| low_pc / high_pc | 低 PC / 高 PC | 属性名不译 |
| location description | 位置描述 | |
| simple / composite location description | 简单 / 复合位置描述 | |
| location list | 位置列表 | |
| DWARF expression | DWARF 表达式 | 栈式求值 |
| eval 循环 | 求值循环 | |
| stack machine | 栈式虚拟机 | |
| frame base | 帧基址 | `DW_AT_frame_base` |
| call frame information (CFI) | 调用帧信息（CFI） | |
| CIE / FDE | 公共信息项 / 帧描述项 | |
| CFI instruction / CFI program | CFI 指令 / CFI 程序 | 例如 `DW_CFA_advance_loc` 保留 |
| register rule | 寄存器规则 | |
| DWARF cursor | DWARF 游标 | |
| LEB128 / ULEB128 / SLEB128 | 保留原名 | 变长整数编码 |
| unit length / initial length | 单元长度 | |
| DWARF version | DWARF 版本 | |
| type DIE | 类型 DIE / 类型条目 | 书中指描述类型的 DIE |
| base type / array type / class type / union type | 基础类型 / 数组类型 / 类类型 / 联合体类型 | |
| bitfield | 位域 | |
| variable / local variable / global variable | 变量 / 局部变量 / 全局变量 | |
| inlining / inline instance | 内联 / 内联实例 | |
| abstract instance / concrete instance | 抽象实例 / 具体实例 | 内联场景 |
| call site / call file / call line | 调用点 / 调用文件 / 调用行 | DWARF 内联相关属性 |
| subprogram | 子程序（函数） | `DW_TAG_subprogram` |
| overload resolution | 重载决议 | |
| expression evaluation | 表达式求值 | |
| inferior call | 被调试进程内调用（inferior call） | 在 inferior 中执行目标函数 |

#### 工具链与工程

| English | 中文 | 备注 |
|---|---|---|
| CMake target | CMake 目标（target） | |
| library namespace | 库命名空间 | |
| export / install target | 导出 / 安装目标 | |
| vcpkg | vcpkg | 依赖管理器，不译 |
| Catch2 | Catch2 | 测试框架，不译 |
| libedit / editline | libedit | 行编辑库，不译 |
| Intel XED | Intel XED | 反汇编库，不译 |
| CTest | CTest | 测试驱动工具，不译 |
| dwarf-dump / dwarfdump / readelf / objdump | 保留原名 | 命令行工具不译 |
| build type / Debug / Release | 构建类型 | |
| header-only / static library | 纯头文件库 / 静态库 | |
| X-macro | X-宏 | 一种预处理技巧 |
| instantiation | 实例化 | |

---

### 四、本书专有名词

| English | 中文 | 说明 |
|---|---|---|
| sdb | sdb（示例调试器） | 本书要写的调试器名字，不译 |
| libsdb | libsdb | 调试器核心库，不译 |
| `process` 类 | `process` 类型 | 代表一个被调试进程 |
| `target` 类 | `target` 类型 | 代表被调试的目标可执行文件，不译 target |
| `breakpoint_site` | 断点位点类型 | |
| `stoppoint` / `stop_point` | 停止点 | |
| `register_info` | 寄存器描述结构 | |
| `dwarf::` 命名空间 | 不译 | |
| `line_table` / `line_table_entry` | 行表 / 行表条目 | |
| `addr_t`（书中 `sdb::virt_addr` 等） | 虚拟地址类型 | 按实际代码保留 |

---

### 五、动词类常用译法（保证句式一致）

| English | 中文句式 |
|---|---|
| we’ll write / we’ll add | 「接下来我们要写……」 |
| extend X as follows | 「按如下方式扩展 X」 |
| this ensures that… | 「这样做可以保证……」 |
| note that… | 「注意，……」 |
| the operating system carries out… | 「操作系统负责执行……」 |
| the debugger must know… | 「调试器必须知道……」 |
| consult the manual page | 「请参阅手册页（man page）」 |
| the kernel notifies… | 「内核通知……」 |
| read/write the memory of a process | 「读写进程的内存」 |
| for brevity | 「为了简洁起见」 |
| check your knowledge | 「自测题」 |

---

*本表由书籍自带 Glossary（第 695–700 页）与 List of Abbreviations 归纳增补而成；译者优先保证术语一致性，而不是逐字直译。*


## 第 1 章　项目搭建

> 本章对应原书第 1–10 页。

> 牵起我的手
> 与我一同
> 步入那萋萋长草。

在本章中，我们将搭建调试器的开发环境。为了构建代码，我们会使用 CMake——一个开源的工具集，它对给定平台所用的编译器和构建系统做了抽象，让我们可以专注于正在构建的项目，以及项目之间的依赖关系。我们还会用 vcpkg 包管理器来满足少数几个依赖。

如果你愿意，也可以使用别的编译与包管理工具，但本书的所有指令都假设你在使用 CMake 和 vcpkg，所以照做最省事。

### 目录结构

在写任何代码之前，先来创建项目的目录结构。请按照图 1-1 所示的文件和目录来创建（目前所有文件都可以是空的）。

**图 1-1：项目的目录结构**

```
sdb/
├── CMakeLists.txt
├── include/
│   └── libsdb/
├── src/
│   ├── CMakeLists.txt
│   └── include/
├── test/
│   └── CMakeLists.txt
└── tools/
    └── CMakeLists.txt
```

CMake 的指令存放在名为 `CMakeLists.txt` 的文件中。通常你会在项目根目录下创建一个 `CMakeLists.txt` 文件（就像这里展示的），然后在项目里各个包含源代码的目录中再写各自的 `CMakeLists.txt` 文件。这些文件各自负责构建其所在目录里的代码。

实现调试器主体的 libsdb 库，其代码将分散在 `sdb/include/libsdb` 与 `sdb/src` 两个目录中。`sdb/include/libsdb` 目录会包含所有公共头文件，也就是库的消费者在与之交互时所需的头文件。实现代码则放在 `sdb/src` 中，该目录还包含一个嵌套的 `include` 目录，用于放置任何私有头文件（那些并不面向最终用户的头文件）。

像优秀的软件工程师一样，随着项目推进我们会编写自动化测试。这些测试放在 `test` 目录中。我们构建的命令行工具放在 `tools` 目录中。作为本书内容，我们只创建这样一个工具，即 sdb 的命令行主接口；但如果你决定添加第 22 章所描述的远程调试支持，也应该把这个调试服务器放到这个目录里。

### 编写顶层 CMake 文件

我们用来给 CMake 编写构建指令的语言，是同样叫作 CMake 的一种领域特定语言（DSL）。按如下方式填写顶层的 `CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.19)

project("sdb" LANGUAGES CXX)

include(CTest)

add_subdirectory("src")
add_subdirectory("tools")

if(BUILD_TESTING)
    add_subdirectory("test")
endif()
```

这个文件里的每一行都是函数调用。我们像在 C++ 中那样把参数放进括号里传给 CMake 函数，但参数之间用空格分隔（而不是像 C++ 那样用逗号）。CMake 函数支持关键字参数；例如，在 `cmake_minimum_required` 调用里，`VERSION` 就是一个关键字，所以 `VERSION 3.19` 表示 `VERSION` 参数的值为 `3.19`。

声明了最低版本之后，我们给项目起名为 `sdb`，并告诉 CMake 启用 C++ 支持。包含 `CTest` 模块会启用 CMake 内建的测试系统，并自动添加一个 `BUILD_TESTING` 变量，用户在配置项目时可以通过设置该变量来选择是否构建测试（这个选项默认开启）。接着我们加载 `src` 和 `tools` 目录中的 `CMakeLists.txt` 文件（尽管这些文件目前还是空的），最后只有在用户没有显式禁用测试时，才添加 `test` 子目录。

CMake 语言可能会变得相当复杂。不过，本项目不会用到它的太多特性，必要的语法我会在全书过程中加以讲解。现在我们先写一点 C++，好让项目有东西可构建。

### 构建 libsdb 库

为了验证构建是否可用，我们给 libsdb 库添加一个临时头文件。在 `sdb/include/libsdb/libsdb.hpp` 创建一个新文件，其中放一个函数声明，供 sdb 可执行文件之后使用：

```cpp
❶ #ifndef SDB_LIBSDB_HPP
  #define SDB_LIBSDB_HPP

❷ namespace sdb {
      void say_hello();
  }

  #endif
```

这只是一个用于确保构建可用的临时头文件，但它也贯彻了我们在全书都会遵循的原则。libsdb 里所有的头文件保护（header guard） ❶ 都会采用 `SDB_filename_HPP` 的形式，而且我们始终使用 `sdb` 命名空间 ❷。

既然已经声明了 `say_hello` 函数，我们可以在 `sdb/src/libsdb.cpp` 中实现它：

```cpp
#include <iostream>
❶ #include <libsdb/libsdb.hpp>

  void sdb::say_hello() {
      std::cout << "Hello, sdb!\n";
  }
```

公共的 `sdb/include/libsdb` 目录中的头文件，应当始终使用尖括号来包含；因此我们用尖括号来包含 `libsdb.hpp` ❶。相比之下，私有的 `sdb/src/include` 目录中的头文件应当使用引号来包含。接着我们实现 `say_hello` 函数，让它向 stdout 打印一条消息。

现在我们告诉 CMake 如何构建这个库。把以下内容加到 `sdb/src/CMakeLists.txt`：

```cmake
❶ add_library(libsdb libsdb.cpp)
❷ add_library(sdb::libsdb ALIAS libsdb)

❸ set_target_properties(
      libsdb
      PROPERTIES OUTPUT_NAME sdb
  )

❹ target_compile_features(libsdb PUBLIC cxx_std_17)

❺ target_include_directories(
      libsdb
      PRIVATE include
      PUBLIC ${CMAKE_SOURCE_DIR}/include
  )
```

首先，我们告诉 CMake 创建一个名为 `libsdb` 的 CMake 目标（target），它只有一个源文件 `libsdb.cpp` ❶。在 CMake 中使用带命名空间的库目标（target）是最佳实践，因为一旦我们出错，它产生的错误信息会更容易理解。我们通过创建一个别名（alias）来实现这一点 ❷。

默认情况下，CMake 在 Linux 上创建名为 `lib<target name>` 的库。由于我们不希望编译出来的库叫 `liblibsdb.a`，于是告诉 CMake 我们的输出库应当叫 `sdb` ❸。这样它就会生成 `libsdb.a`。

我们指定编译器以 C++17 模式编译 `libsdb` ❹。因为我们指定的是 `PUBLIC` 可见性（visibility），任何以 `libsdb` 为编译目标（target）的都会继承这一属性。最后，我们指定 `libsdb` 的包含目录 ❺。对于 `sdb/src/include` 目录我们使用 `PRIVATE` 可见性（visibility），因为依赖方不应传递性地把它加入自己的包含目录。不过，我们确实希望依赖方能继承 `sdb/include`，所以把它设为 `PUBLIC`。

运行 CMake 来构建这个库。如何运行 CMake 取决于你是从命令行构建还是从集成开发环境（IDE）构建，以及你用的是哪个 IDE。具体的操作请参阅你所使用工具的文档。

### 构建 sdb 可执行文件

既然已经构建好一个库，我们可以写一个使用它的简单程序了。在 `sdb/tools/sdb.cpp` 创建一个文件，调用 `sdb::say_hello`：

```cpp
#include <libsdb/libsdb.hpp>

int main() {
    sdb::say_hello();
}
```

然后，在 `sdb/tools/CMakeLists.txt` 中填入构建可执行文件的代码：

```cmake
add_executable(sdb sdb.cpp)
target_link_libraries(sdb PRIVATE sdb::libsdb)
```

我们告诉 CMake 创建一个名为 `sdb` 的 CMake 目标（target），它代表一个名为 `sdb` 的可执行文件。目前我们只有一个源文件：`sdb.cpp`。接下来，我们指定对 `libsdb` 的依赖。这会负责把公共包含目录加入构建的包含路径、链接这个库，并确保我们以 C++17 模式构建。

构建并运行 `sdb`。具体要执行的步骤取决于你所使用的工具。如果你是在命令行使用 CMake，可以运行以下指令：

```bash
$ mkdir build && cd build
$ cmake ..
$ cmake --build .
$ ./tools/sdb
Hello, sdb!
```

如果你使用的是像 Visual Studio 这样的 IDE，请参阅该 IDE 的文档。

### 让依赖可被访问

上一节向你展示了如何构建 libsdb 库，以及一个使用它的 sdb 可执行文件。不过，如果你想以易于被其他 CMake 项目消费的方式安装这两个组件，还需要再多做一些工作。

目前，如果我们安装 libsdb，公共头文件会位于某个已知的安装位置，而不是在我们的源码树里。因此，我们需要告诉用户去不同的位置查找它们。我们可以用生成器表达式（generator expression）做到这一点——生成器表达式会生成特定于当前构建配置的信息。按如下方式修改 `sdb/src/CMakeLists.txt` 中的 `target_include_directories` 调用：

```cmake
target_include_directories(libsdb
    PUBLIC
     ❶ $<INSTALL_INTERFACE:include>
     ❷ $<BUILD_INTERFACE:${CMAKE_SOURCE_DIR}/include>
    PRIVATE
        ${CMAKE_SOURCE_DIR}/src/include
)
```

通过几个生成器表达式，我们为不同情况指定了正确的头文件位置。如果用户访问的是已安装的 libsdb 版本，公共头文件位于相对于安装位置的 `include` 目录 ❶；如果他们使用的是构建树里的版本（例如正在链接 sdb 可执行文件），我们应该使用源码树里的 `include` 目录 ❷。

接下来，我们把关于这个库目标（target）的信息保存成一种格式，以便之后写入磁盘，向消费者提供如何使用这个库、以及它被安装到哪里的信息：

```cmake
include(GNUInstallDirs)
install(TARGETS libsdb
    EXPORT sdb-targets
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
    ARCHIVE DESTINATION ${CMAKE_INSTALL_LIBDIR}
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    INCLUDES DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
```

`GNUInstallDirs` 模块包含指定常见安装目录的变量，例如 `/include` 用于头文件、`/lib` 用于库。借助这些变量，我们创建一个名为 `sdb-targets` 的导出目标（export target），其中记录了项目各个组件应安装到何处。

现在我们需要安装公共头文件：

```cmake
install(
    DIRECTORY ${PROJECT_SOURCE_DIR}/include/
    DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
```

要让其他 CMake 项目能够导入 libsdb，最后要做的一件事是把它的导出信息保存到文件：

```cmake
install(
    EXPORT sdb-targets
    FILE sdb-config.cmake
    NAMESPACE sdb::
    DESTINATION ${CMAKE_INSTALL_LIBDIR}/cmake/sdb
)
```

我们把这些信息保存到 `sdb-config.cmake`。CMake 期望这个文件命名为 `<project>-config.cmake` 或 `<project>Config.cmake` 之一。我们指定导出的目标（target）应位于 `sdb` 命名空间下，这样用户就能链接到 `sdb::libsdb` 目标（target）。

我们还想安装这个命令行工具，所以在 `sdb/tools/CMakeLists.txt` 中添加相关指令：

```cmake
include(GNUInstallDirs)
install(
    TARGETS sdb
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
)
```

这段代码只是把 sdb 安装到默认的可执行文件目录。

### 用 vcpkg 管理依赖

C++ 中的依赖管理可能会变成一场噩梦。在继续之前，我们用 vcpkg 让它变得顺心一些。这个工具会自动完成下载、构建和安装我们依赖的过程，并简化消费这些依赖的流程。你只需两条命令就能完成 vcpkg 的配置。在 sdb 目录之外运行这两条命令（例如在 sdb 的父目录中）：

```bash
$ git clone https://github.com/microsoft/vcpkg.git
$ ./vcpkg/bootstrap-vcpkg.sh
```

当你运行 CMake 时，现在需要在首次配置时多传一个命令行选项来启用 vcpkg 集成。把指向 `vcpkg/scripts/buildsystems/vcpkg.cmake` 的路径作为 `CMAKE_TOOLCHAIN_FILE` 参数传入。例如，在命令行中可以这样运行：

```bash
$ cd build
$ cmake .. -DCMAKE_TOOLCHAIN_FILE=/path/to/vcpkg/scripts/buildsystems/vcpkg.cmake
```

如果已经存在之前某次 CMake 运行生成的 `CMakeCache.txt` 文件，你需要先把它删掉——可以手动删除，给 CMake 传 `--fresh` 标志，或者使用你的 IDE 提供的任何缓存清除功能。这是必要的，这样 CMake 才会用新的工具链文件（toolchain file）来初始化构建环境。CMake 输出中出现 `-- Running vcpkg install` 就表示成功了。

接下来，在根 sdb 目录下的 `vcpkg.json` 文件中列出你项目的依赖。在全书过程中我们会陆续引入新的依赖，但目前我们只从一个开始：libedit，一个能让我们快速搭出一个像样命令行接口的库。实际上，LLDB 实现其命令行接口用的也是同一个库。在 `sdb/vcpkg.json` 中写入：

```json
{
    "dependencies": ["libedit"]
}
```

现在配置 CMake 就会把 libedit 构建并安装到一个项目本地的目录中。通常我们会用 `find_package` 和 `target_link_libraries` 来定位依赖并链接它。然而，libedit 并没有提供启用这一方式所需的 CMake 模块。作为替代，我们可以使用 `pkgconfig`——一个用于定位已安装库的工具。按如下方式修改 `sdb/CMakeLists.txt`：

```cmake
cmake_minimum_required(VERSION 3.19)

project("sdb" LANGUAGES CXX)

find_package(PkgConfig REQUIRED)
pkg_check_modules(libedit REQUIRED IMPORTED_TARGET libedit)
--snip--
```

我们找到 `PkgConfig` 包，然后用它的 `pkg_check_modules` 函数来定位 libedit 模块。接着，在 `sdb/tools/CMakeLists.txt` 中把 `PkgConfig::libedit` 作为一个额外的链接目标（target）加进去。按如下方式修改已有的 `target_link_libraries` 调用：

```cmake
target_link_libraries(sdb PRIVATE sdb::libsdb PkgConfig::libedit)
```

大功告成！在开始构建调试器之前，我们先搭建一个简单的测试环境。

### 测试

和所有被广为采用的语言一样，C++ 在自动化测试方面也有无数种选择，各有各的优缺点。本书使用 Catch2，它易于与项目集成，而且让我们只需写 `REQUIRES(x == y)` 这样简单的表达式，就能得到有用的错误信息，而不必写 `ASSERT_EQUAL(x, y)` 那样绕来绕去的东西。

由于 vcpkg 有 Catch2 的包（用 vcpkg 的术语来说就是 port），我们可以通过修改 `vcpkg.json` 文件把它加入 sdb：

```json
{
    "dependencies": ["libedit", "catch2"]
}
```

本书使用的是 Catch2 第 3 版。我们在 `sdb/CMakeLists.txt` 中找到这个包：

```cmake
--snip--
if(BUILD_TESTING)
    find_package(Catch2 CONFIG REQUIRED)
    add_subdirectory ("test")
endif()
```

然后，我们可以在 `test` 目录中添加一个新 `tests` 可执行文件。我们只创建一个包含全部测试用例的测试程序，当然你愿意的话也可以把它们拆成多个文件。按如下方式修改 `sdb/test/CMakeLists.txt` 文件：

```cmake
add_executable(tests tests.cpp)
target_link_libraries(tests PRIVATE sdb::libsdb Catch2::Catch2WithMain)
```

`Catch2::Catch2WithMain` 目标（target）自带 `main` 函数，会自行处理命令行参数。我们把它传给 `target_link_libraries`。

现在我们可以开始写一些测试了。先写一个简单的不做任何操作的测试，来验证环境。在 `sdb/test/tests.cpp` 中添加以下内容：

```cpp
#include <catch2/catch_test_macros.hpp>

TEST_CASE("validate environment") {
    REQUIRE(false);
}
```

Catch2 中的测试用例使用 `TEST_CASE` 宏，它接受一个测试用例的描述，以及可选的层级标签（tag），例如 `[validate.environment]`，可以用来运行测试的子集。我们主要会用 `REQUIRE` 宏来判断断言是否成立。一旦收到意料之外的值，它会立即中止该测试用例。你也可以使用 `CHECK`，它虽然会让测试用例失败，但允许其余部分继续运行。

如果你运行这个测试，应该会看到类似这样的报告：

```
tests is a Catch2 host application.
Run with -? for options

-------------------------------------------------------------------------------
validate environment
-------------------------------------------------------------------------------
../../../test/tests.cpp:3
...............................................................................

../../../test/tests.cpp:4: FAILED:
  REQUIRE( false )

===============================================================================
test cases: 1 | 1 failed
assertions: 1 | 1 failed
```

太好了！测试失败了！这意味着环境正如预期那样工作。现在我们把 `false` 改成 `true`，就能让它通过了：

```cpp
--snip--
    REQUIRE(true);
--snip--
```

再次运行测试，你应该会看到类似这样的输出：

```
===============================================================================
All tests passed (1 assertion in 1 test case)
```

很好！既然已经有了一个能用的测试环境，我们就可以开始构建调试器了。

### 小结

在本章中，你搭建好了开发环境和依赖。在动手编写调试器的代码之前，下一章会介绍贯穿全书你都将依赖的一些系统组件。


## 第 2 章　编译与计算机体系结构

> ……因为此地的建筑
> 奇异而披着彩虹，
> 一如栖居其间的人。

调试器需要与系统中那些尽可能贴近硬件的组件打交道。因此，你需要理解其中一些组件是如何运作的，才能把你所期望的能力赋予你的调试器。

具体而言，调试器与一个程序的编译器、承载目标进程的操作系统，以及计算机体系结构的若干方面紧密交互。这些话题随便哪一个都足以写满一整本书，所以我们只聚焦于让你的调试器跑起来所必需的最低限度的知识。

如果你已经熟悉编译器、计算机体系结构和操作系统的基础知识，不妨花一分钟欣赏一下自己所积累的丰富知识，然后直接跳到下一章。相反，如果你是初学者，可能会觉得本章信息密集，并希望在阅读本书其余部分、遇到相关用法时回头重读相应的小节。

### 编译

编译器（compiler）是一种程序，它把用某一种编程语言编写的源代码翻译成二进制代码，或另一种编程语言。本书只关注那些生成可直接在 CPU 上运行的二进制代码的编译器。这类二进制代码也称为原生代码（native code）或机器码（machine code）。当我们把 sdb.cpp 源文件构建成 sdb 可执行文件时，用的就是一个编译器（很可能是 GCC 或 Clang）。我们将用 sdb 调试的那些程序，同样也是由编译器生成的。

编译是一个有损（或者说破坏性）的过程。这意味着，一般而言，你无法把编译过程反过来：你没法拿一个已编译的可执行文件，把它翻译回生成它的源代码。你可能写出能做同样事情的源代码，但它很可能缺失原程序的关键要素，比如注释和人类可读的名字。人类读者可能在意你把变量命名为 database_transaction 还是 all_mimsy_were_the_borogoves，但你的 CPU 并不在意。因此，编译器可能会在编译过程中把名字丢掉，甚至可能连同「这个变量曾经存在过」这件事一起丢掉。图 2-1 展示了这种信息损失的一个例子。

```text
int number_of_cats = 3;
auto cats = get_cats(number_of_cats);
for (auto& cat : cats) {                               Compile
    cat.pet();
}

                       __r8 = *__r9;                            f3 0f 1e fa
                       __rbx = __r9[2];                         55
                       if (__rbx != __r8) {                     48 89 e5
                           do {                                 53
                               L3();                            48 83 ec 58
                           __r8 = __r8 + 32;                    64 48 8b 04 25 28 00
                       } while (__rbx != __r8);                 00 00
                       __rbx = __r9[2];                         48 89 45 e8
                       __r8 = *__r9;                            31 c0
                       if (__rbx != __r8) {                     c7 45 ac 03 00 00 00
                L6:                                            --snip--
                         while (*__r8 != __r8 + 16) {
                             __r8 = __r8 + 32;
                             L8();
                             if (__rbx != __r8) {
                                 continue;
                             }
                L9:
                             __r8 = *__r9;                          Decompile
                             goto L10;
                         }
                         __r8 = __r8 + 32;
                         if (__rbx != __r8) {
                             goto L6;
                         } else {
                             goto L9;
                         }
                     }
                 }
                 L10:
```

**图 2-1：编译是一个有损过程**

如你所见，如果我们拿一段漂亮的 C++ 源代码编译成机器码，之后可以把它反编译成 C++ 的某种表示。但请注意，它与原始代码差别有多大：没有了好懂的变量名，结构难以理解，命名函数调用也丢失了。我们无法从机器码回到生成它的那段 C++。

### 编码

运行编译器时，你通常会给它一个存在于文件系统上的文件名。这个文件和其他文件一样，由比特和字节、由 0 和 1 组成；但编译器以特定的方式解读这些二进制数据，就能还原出某种编程语言写成的源代码文本。

支撑这种解读的结构称为文件的编码（encoding），它很可能是 UTF-8 或 ASCII。说到底，文本文件就是二进制数据，和你计算机上的任何东西一样。但只要我们理解它们的编码方式，就能读写和处理它们。图 2-2 展示了一个 UTF-8 编码文件的例子。

```text
Binary view                                   Text view
5468 6973 2066 696c 6520 636f 6e73 6973                  This file consis
7473 206f 6620 6269 7473 2061 6e64 2062                  ts of bits and b
7974 6573 2c20 6f6e6573 20616e64207a                  ytes, ones and z
6572 6f73 2c20 6c69 6b65 2061 6e79 206f                  eros, like any o
7468 6572 2066 696c 652e 0a                              ther file.
```

**图 2-2：所有文本文件都通过某种文本编码方案以二进制形式表示**

左侧是磁盘上字节的十六进制表示。有了 UTF-8 编码方案的定义，我们就能解读这些字节，还原出它们所表示的文本。

编译器的输出同样是一个二进制文件，但它的编码与文本文件不同。我们常把这些文件称作目标文件（object file）；尽管它们看起来很神秘，其实和文本文件没什么两样——只要理解它们的编码方式，就能读写和处理它们。

在 Linux 系统上，可执行程序以可执行与可链接格式（ELF）文件的形式编码，你会在第 11 章详细了解它。macOS 使用一种叫 Mach-O 的格式，Windows 使用一种叫可移植可执行文件（Portable Executable，PE）的格式。这些格式之间虽有许多差异，但存在的目的相同：保存编译器生成的指令，以及操作系统加载并执行它们所必需的数据。

### 调试信息

这些信息与调试器有什么关系？我前面说过，编译是破坏性的，也就是说我们无法从机器码还原出源代码。而不巧，这正是我们希望调试器能做到的事。我们想知道正在执行的是源代码的哪一行，而不是困在一团二进制指令里的某个位置；我们在意的是变量 do_i_like_green_eggs_and_ham 的值，而不是内存地址 0xBABACACA。

好在编译器在这里帮了我们的忙。当以正确的编译器标志（compiler flag）运行时，它们会往目标文件里加入一种额外的元数据，称为调试信息（debug information）。有了这些信息，我们就能把一条机器码的二进制指令「时光倒流」，回到它还是一行人类可读的优美文本的时候。

Linux 系统上使用的调试信息格式是 DWARF（这是个对 ELF 文件格式的致敬梗；我们都很有幽默感），你会在第 12 章进一步了解它。DWARF 及其他调试信息格式，提供了关于生成某个目标文件的源代码的海量细节，包括：

- 用什么编译器生成了这个目标文件
- 用于编译该程序的源文件路径
- 源文件中函数的名字，以及它们的可执行机器码将驻留在内存的什么位置
- 变量的名字，以及程序运行到任意一点时如何定位它们（变量可能会在内存中移动，因此能够跟踪这一点很重要）
- 程序中的数据类型是如何构造的
- 某条给定的机器指令对应源代码的哪一行

如果你曾经尝试调试一个程序，却看不到与之对应的源代码，或者在单步执行时看到奇怪的行为，这很可能是因为调试信息不足以让调试器定位源代码，或不足以完整重建它与可执行文件之间的关系。原因可能是目标文件在编译时没带调试信息，也可能是因为它被优化了，不再与源代码中的行一一对应。

下一节，我们来看操作系统中与调试器相关的部分。

### 操作系统与调试器

调试器需要能够改变一个正在运行的进程的执行、检索关于该进程的信息，并在事件发生时得到通知，以便把这些报告给用户。操作系统提供了这些能力。此外，你还需要理解操作系统加载程序以便执行、并防止进程彼此干扰的一些方式。

#### 程序加载

我提到过，目标文件是以某种已知格式编码的二进制文件。在那个目标文件的某处，是组成你编译出的程序的指令；这些指令同样也是某种特殊格式的二进制数据。关于这些指令如何编码，我们会在第 20 页的「汇编与指令编码」里讨论，但现在你可以把它们看作一团没有固定形状的数据块。

无论如何，当用户请求执行某个程序时，这一团二进制数据必须从文件系统进入计算机的工作内存（通常就是随机存取存储器，即 RAM）中的某个位置。然后得通知 CPU 去运行其中所含的指令。这个由操作系统负责处理的过程，称为程序加载（program loading）。

当操作系统接到加载程序的任务时，它会检查该程序 ELF 文件中所含的元数据，弄清需要采取哪些动作，然后搭建环境，让这个程序能被加载进内存并由硬件运行。一般来说，这需要以下几步：

- 计算这个程序需要多少内存，并预留出相应大小。这块内存必须容纳程序的代码和它所有的全局变量。程序还需要一块用于栈（stack）的内存——栈是一种在程序运行期间保存局部变量和函数调用相关信息的数据结构。你会在第 22 页的「栈帧」里进一步了解栈。
- 在这些内存区域上设置相应的保护。例如，我们通常不希望允许执行栈上的内存，因为这可能导致安全漏洞。
- 把代码和任何预先初始化过的全局变量，从目标文件复制到预留的内存中。
- 找到该二进制文件所需的任何动态库，加载它们，并把二进制文件指向这些依赖被加载到的位置。
- 配置寄存器、命令行参数和环境变量。
- 跳转到程序的入口点，让它自顾自地跑下去。

这些操作中有一些是特殊的、特权（privileged）操作；你没法自己写个程序来完成它们。例如，你不能肆意修改另一个进程的寄存器，因为这些特权操作必须在操作系统一个称为内核（kernel）的特殊部分中实现。

#### 用户空间 vs. 内核空间

除非你碰巧是一位内核工程师（如果是，那你读这一章干什么？），否则你写的程序都会运行在用户空间（user space）。用户空间中的程序是受限的；例如，它们不能读取内存中的任意位置，也不能在磁盘上任意写。这些限制保护你免受恶意程序之害，也保护你免受自己的失误之害。（知道不会因为不小心写越了数组的末尾就无可挽回地毁掉一台电脑，我晚上睡得踏实多了。）

但如果没有文件系统的访问权限，也没有分配内存的能力，很难写出有用的程序。好在操作系统提供了一种途径，让用户空间程序能够向内核提出请求。这些请求称为系统调用（syscall）。你可能已经见过其中一些，比如用于打开文件的 `open`，而在编写调试器的过程中，你还会遇到更多。图 2-3 展示了系统调用如何为用户空间程序提供与内核空间通信的途径。

```text
                          User space
   GCC          VS Code        Cat Petter 3000

                System call interface

                          Kernel space
                            Kernel
                        Device drivers
                           Hardware
```

**图 2-3：用户空间与内核空间的隔离**

像 GCC、Visual Studio（VS）Code 和 Cat Petter 3000 这样的用户空间程序，不能直接访问内核、设备驱动或硬件。相反，它们发起系统调用，由此获得对某些内核操作的可控访问。

操作系统用来防范行为不端进程的另一种方式，是对你谎报内存的情况。

#### 虚拟内存

如果你曾在 C 或 C++ 里打印过一个指针的值，很可能见过像 0xBA5EBA11 这样的十六进制数值。这个数字标明了内存中某个字节的位置。它前面那个字节在 0xBA5EBA10，后面那个在 0xBA5EBA12。

然而，如果你运行两个用户空间程序，它们都往 0xBA5EBA11 写入，实际上它们写的是内存中不同的物理位置。这是因为从用户空间发出的内存访问并不直奔 RAM。相反，操作系统维护着一张映射表，记录它为每个进程分配了哪些内存区域，并在硬件的协助下，相应地翻译这些内存访问。图 2-4 展示了这种转换的可视化示意。

```text
      Virtual memory                       Physical memory
       (per process)

                                    Allocated to
                                  different process

                                    Allocated to
                                  different process

         Hard disk
```

**图 2-4：虚拟内存转换**

操作系统可能会把一个给定进程的不同的虚拟内存块，分配到完全不同的物理内存区域。它们的物理地址空间甚至可能夹着分配给另一个进程的内存块。这不仅有助于进程之间互相保护，还让操作系统可以假装计算机拥有比实际更多的内存——因为某个虚拟内存地址真正的存储位置可能在磁盘上，只有被请求时才读入 RAM。真是狡猾。

既然如此，程序又如何能读取另一个进程的内存呢？答案再次与系统调用有关。

#### 调试 API

现代操作系统提供系统调用来完成常见的调试器任务。这些不是「在 cat_petter.cpp 的第 431 行设一个断点」这种高层操作，而是「读取内存位置 0xF005BA11」这种贴近硬件的活动。

Linux 和 macOS 用来完成这些底层工作的主要调试系统调用是 `ptrace`，我们将在整个调试器中用它来向操作系统发出请求。Windows 则为调试器可能想做的每一项工作分别暴露不同的函数。这些函数有自描述性的名字，比如 `ReadProcessMemory` 和 `DebugBreakProcess`。

我们将在第 10 章深入了解 `ptrace` 在底层是如何工作的。与此同时，我们来看进程彼此通信的另一种方式：信号（signal）。

#### 信号

在类 Unix 系统中，信号（signal）是进程之间可以交换的简单消息，用来触发特定的行为，比如让一个进程停止，或告诉它某个网络连接被中断了。

> **UNIX、LINUX 与 POSIX 的区别**
>
> Unix、Linux 和 POSIX 是相关的技术，但它们并不相同。Unix 是一个操作系统家族。它于 1971 年首次发布于 PDP-11 小型机，影响极为深远，催生了一大批遵循相似设计原则、并提供相似程序套件来与系统交互的「类 Unix」操作系统。
> Linux 是使用 Linux 内核的一类类 Unix 操作系统。POSIX 则是一族标准，定义了类 Unix 操作系统通用的服务与工具，使它们能够互操作。其中的一些例子包括信号、进程创建机制，以及文件系统操作。

信号仅仅由一个整数标识符，以及与之关联的名字和含义组成。你可以在命令行运行 `kill -l`，打印出你机器上可用信号的列表及其名字。我这里打印出来的是下面这些：

```text
 1) SIGHUP       2) SIGINT       3) SIGQUIT      4) SIGILL       5)    SIGTRAP
 6) SIGABRT      7) SIGBUS       8) SIGFPE       9) SIGKILL      10)    SIGUSR1
11) SIGSEGV     12) SIGUSR2     13) SIGPIPE     14) SIGALRM     15)    SIGTERM
16) SIGSTKFLT   17) SIGCHLD     18) SIGCONT     19) SIGSTOP     20)    SIGTSTP
21) SIGTTIN     22) SIGTTOU     23) SIGURG      24) SIGXCPU     25)    SIGXFSZ
26) SIGVTALRM   27) SIGPROF     28) SIGWINCH    29) SIGIO       30)    SIGPWR
31) SIGSYS      34) SIGRTMIN    35) SIGRTMIN+1 36) SIGRTMIN+2 37)      SIGRTMIN+3
38) SIGRTMIN+4 39) SIGRTMIN+5 40) SIGRTMIN+6 41) SIGRTMIN+7 42)        SIGRTMIN+8
43) SIGRTMIN+9 44) SIGRTMIN+10 45) SIGRTMIN+11 46) SIGRTMIN+12 47)     SIGRTMIN+13
48) SIGRTMIN+14 49) SIGRTMIN+15 50) SIGRTMAX-14 51) SIGRTMAX-13 52)    SIGRTMAX-12
53) SIGRTMAX-11 54) SIGRTMAX-10 55) SIGRTMAX-9 56) SIGRTMAX-8 57)      SIGRTMAX-7
58) SIGRTMAX-6 59) SIGRTMAX-5 60) SIGRTMAX-4 61) SIGRTMAX-3 62)        SIGRTMAX-2
63) SIGRTMAX-1 64) SIGRTMAX
```

你可能已经熟悉其中一些信号了。例如，当一个进程试图读取一个它无权访问的虚拟内存地址时，会收到 SIGSEGV；当用户在命令行按下 CTRL-C 来终止它时，会收到 SIGINT。本书过程中我们会用到其中若干个信号，遇到时会解释它们的作用。

信号可能来自另一个用户空间进程，也可能来自内核。程序可以安装一个信号处理函数（signal handler），在收到特定信号时调用某个函数。例如，SIGTERM 会终止一个进程，但允许它清理掉任何资源（比如文件句柄和数据库事务）。进程可以安装一个 SIGTERM 处理函数，在退出前完成清理工作。

内核发出的信号常常源于硬件中断。当一个进程读取了不该读的内存、试图执行一条非法指令，或执行了其他不被允许的操作时，硬件会通过调用中断处理程序（interrupt handler）来通知操作系统，而中断处理程序进而可能向那个犯错进程发送信号。中断处理程序有点像信号处理函数，但它们设在内存的特殊区域中，并且直接与硬件交互。你会在第 10 章进一步了解它们。

要构建一个调试器，你还需要对计算机体系结构有基本的了解。接下来我们就来看看。

### 计算机体系结构

因为调试器要与进程的裸内存交互，并且必须把硬件概念映射到源代码，所以你应该理解程序在 CPU 层面是如何执行的——先从内存说起。

#### 寄存器

作为调试器工程师，我们感兴趣的 memory 有两种：一种是已经讨论过的虚拟内存，另一种是寄存器（register）。寄存器是非常小、但访问极快的一块块内存。如果说硬盘像个庞大笨重的巨兽，RAM 像个奔跑速度平平的人，那寄存器就像「飞毛腿 Gonzales」（Speedy Gonzales）：小巧而极快。寄存器的访问速度大约比 RAM 快 100 倍，x64 拥有 100 多个寄存器，每个都有各自的用途。你会在第 5 章了解它们。寄存器一些常见的用途是：

- 保存函数参数和返回值
- 保存局部变量
- 提供关于 CPU 状态的信息
- 跟踪当前正在执行的指令

用来跟踪当前指令的寄存器称为程序计数器（program counter）或指令指针（instruction pointer）。

#### 程序计数器

机器码无非是驻留在内存里的字节，而程序计数器只是指向当前指令所在内存位置的一个指针。当这条指令被执行后，程序计数器通常会移动到内存中的下一条指令。如果这条指令是一个函数调用，或是某种控制流（比如由 `if` 语句产生的指令），那么程序计数器可能会跳到内存中的另一处，以便访问要执行的新代码。

#### 汇编与指令编码

你也许会想，既然机器码不过是内存里的字节，CPU 是如何理解它们含义的呢？为此，CPU 有一套指令编码（instruction encoding），规定了这些字节应当如何被解读。指令编码方案可能变得非常复杂（在 x64 上尤其如此），但本质上，某条指令的编码规定了以下内容：

- 应当执行什么操作，称为操作码（opcode）
- 该操作应作用于什么数据，称为操作数（operand）

我们来看一条来自一种编码方案远比 x64 简单的计算机体系结构的示例指令：用于 BBC Micro 计算机的 6502 处理器。下面是用 6502 汇编语言写的两句指令：

```asm
LDA       #1
ADC       #2
```

汇编语言（assembly language）是一种人类可读的文本格式，一种称为汇编器（assembler）的工具能把它转换成二进制表示。人类使用汇编，是因为我们通常不喜欢手写二进制机器码——那既困难又容易出错。这就好比用二进制输入文本的 UTF-8 编码来写一本书，我可以保证，本书可不是这么写出来的。

6502 有一个称为 A、也就是累加器（accumulator）的寄存器，用于算术指令。前面列表里的第一条指令 `LDA`，是把一个值载入累加器。在这个例子中，我们载入值 1。`#` 前缀表明这个值是一个数字而非内存地址。汇编里这种数称为立即数操作数（immediate operand）。

第二条指令 `ADC`，是把一个值加到累加器上。这里，我们加 2，让累加器留下值 3。经过汇编器处理后，这些文本指令会被转换成它们的二进制编码。对于 6502，指令用 1 字节表示操作码，用 0 到 2 字节表示操作数。

以 `LDA #1` 为例。根据 6502 处理器的编程手册，带立即数操作数的 `LDA` 的操作码是 10101001。值 1 的二进制是 00000001，所以 `LDA #1` 的二进制编码是 10101001 00000001，也就是十六进制的 a9 01。

#### 字节序

汇编的二进制表示并不总是按你预期的那样存储。考虑下面这段 6502 汇编，它用 `STA` 指令把累加器存入给定的内存地址：

```asm
LDA #1
STA $a003
LDA #9
STA $a001
```

把这些指令和它们的十六进制编码对照一下。你能分辨出不同的操作码和操作数吗？

```text
a9 01
8d 03 a0
a9 09
8d 01 a0
```

你也许会注意到，内存地址的二进制表示把原始字节翻转了；它显示的是 01 a0 而非 a0 01。这是因为处理器的字节序（endianness）。

「字节序」（endianness）一词取自乔纳森·斯威夫特（Jonathan Swift）的《格列佛游记》。在书中，虚构的小人国（Lilliput）国民对于应该敲碎熟鸡蛋的大头还是小头争执不下。支持前者的人被称为「大端（big-endian）」，支持后者的人被称为「小端（little-endian）」。

在计算机体系结构中，大端序（big-endian）系统先存储最大的、也就是开头的字节，顺序与我们书写的一致。所以，十六进制数 cafeba11 会按字节顺序 ca fe ba 11 存储。相反，小端序（little-endian）系统把最大的字节放在最后，于是 cafeba11 会存成 11 ba fe ca。

为什么会有小端序系统，其中的细节有点复杂。你会在第 5 章了解更多；现在只要知道 6502 是小端序，x64 也是小端序，这就够了。

#### 栈帧

本章要涉及的最后一个体系结构话题是栈帧（stack frame）。当你在函数内部创建局部变量时，它们去了哪里？通常，它们会被放进寄存器，但有时放不下，或者你可能调用了另一个需要使用那些寄存器的函数。这时，它们就会进入一块称为栈（stack）的特殊内存区域。

它之所以叫「栈」，是因为当前调用链上的每个函数都有自己的小块区域，称为栈帧（stack frame）；对这些栈帧的操作以「先进先出」的方式进行：当一个函数被调用时，一个新的栈帧被加到栈上；当一个函数返回时，栈顶的栈帧被移除。图 2-5 展示了一个简化的程序栈。

```text
                  void pet_cat(cat c);

                  void give_cat_attention(cat c) {
                      --snip--
                      pet_cat(c);
                      --snip--
                  }

       Parameters          Return address       give_cat_attention
       Local variables                         stack frame

       Parameters          Return address       pet_cat
       Local variables                         stack frame
```

**图 2-5：一个简化的栈**

一个 C++ 程序从 `main` 函数开始。当 `main` 开始执行时，它为自己分配一些内存，构成自己的栈帧。这是通过修改一个称为栈指针（stack pointer）的特殊寄存器的值来实现的。如果你接着从 `main` 调用另一个函数（比如 `give_cat_attention`），这个新函数会在 `main` 的栈帧之上，为它的栈帧分配空间。如果 `give_cat_attention` 再调用 `pet_cat`，那么 `pet_cat` 的栈帧就落在 `give_cat_attention` 的栈帧之上，以此类推。这就堆出了一大摞局部变量。在 x64 系统上，栈是向下增长的，所以栈的「顶」位于属于该栈的最低地址处。

当函数返回时，它会把栈指针放回函数开始时的位置，从而释放其栈帧占用的内存。这样，随着函数的调用与返回，进程的栈会增长又收缩。你会在第 15 章和第 16 章进一步了解栈。

到此，你对编译器、操作系统和计算机体系结构的「千里走马」式巡礼就告一段落了。如果觉得要吸收的信息很多，不必担心；日后遇到不熟悉的概念，随时可以回看本章。

### 小结

本章中，你概览了编译过程、编译器如何输出目标文件，以及调试信息如何帮助弥补编译的有损过程。你还了解到操作系统内核如何执行特权操作、如何利用虚拟内存让进程彼此隔离，以及如何从磁盘加载程序以便执行。你认识了 `ptrace` 和 Unix 信号——本书后续会一直用到它们；也对 CPU 指令在内存中如何表示、寄存器如何充当极小极快的内存（有时还肩负特殊职责）有了更深的理解。最后，你了解了函数如何被分配栈帧，从而在执行期间获得工作内存。

### 自测题

本章及后续各章问题的示例答案，请参阅附录（答案见附录）。

1. Linux 上使用的目标文件格式叫什么？
2. Linux 上使用的调试信息格式叫什么？
3. 操作系统内核运行在内核空间。普通进程运行在什么空间？
4. 内核提供的、让非特权进程能够与内存和文件系统交互的特殊函数叫什么？
5. 在控制台按下 CTRL-C 时发送的信号叫什么？
6. 跟踪当前正在执行的指令的特殊寄存器叫什么？
7. 在指令编码中，要执行的操作和该操作应作用于的数据分别叫什么？
8. 把汇编代码翻译成二进制机器码的工具叫什么？
9. 在小端序机器上，0xba5eba11 是怎样存储的？


## 第 3 章　附加到进程

> 本章对应原书第 25–50 页。

> 我们皆被一根线，
> 系在自己的向导身上，
> 寻觅一个开始的地方。

调试器若没有可供调试的进程，还算什么调试器？在本章里，你将开始动手写自己的调试器：先写一个程序，它能附加（attach）到其他进程上——无论是那些已经在运行的，还是由它自己启动的。用户可以通过一个简单的命令行界面来和调试器交互。你将把第 2 章讲过的若干操作系统基础付诸实践，并第一次尝到 `ptrace` 系统调用的滋味。你还会开始以更利于测试和作为库使用（而不只是命令行工具）的方式来组织调试器。

### 进程交互

在写任何代码之前，你需要先了解 Linux 提供的、用来生成新进程并追踪其执行的机制。

#### fork 与 exec

在 Linux 系统上，新进程是通过 `fork` 和 `exec` 系统调用生成的。`fork` 系统调用会把正在运行的进程一分为二，变成两个完全一样的进程——除了 `fork` 自身的返回值不同：新建的（或称子）进程返回 0，而原来的（或称父）进程返回子进程的进程标识符（PID）。系统上运行的每个进程都有一个唯一的 PID，你可以在很多系统调用里用它来指明要操作的是哪个进程。

在 `fork` 之后，子进程和父进程便各自走各自的路。子进程可以通过执行另一个程序，来选择做出和父进程完全不同的事情。它可以用 `exec*` 系列系统调用来做到这一点，这些调用会把当前正在执行的程序替换成一个新程序。

由于所有被生成的任务都遵循这一共同算法，在 Linux 上没有任何进程是无中生有的；父子之间的关联构成了一种家谱树。最顶端的进程属于你的 Linux 发行版所用的初始化系统，很可能是 `init` 或 `systemd`，它的 PID 是 1。你可以用 `ps` 之类的工具把这幅树状图可视化。下面是我 WSL 系统上 `ps ax --forest` 的部分输出：

```text
  PID TTY       STAT   TIME COMMAND
    1 ?         Sl     0:00 /init
12427 ?         Ss     0:00 /init
12428 ?         S      0:00 \_ /init
12429 pts/0     Ss     0:00       \_ -bash
17351 pts/0     R+     0:00           \_ ps ax --forest
16972 ?         Ss     0:00 /init
16973 ?         S      0:00 \_ /init
16974 pts/2     Ss+    0:00       \_ -bash
```

注意，`ps ax --forest` 并非凭空产生的进程；它是由我的 `bash` shell 生成的，而 `bash` 又是由 `init` 生成的，`init` 本身则是由另一个 `init` 进程生成的。

#### ptrace

正如第 2 章提到的，`ptrace` 是 Linux 提供的主要调试接口，所以在打造这台功能完整的调试器时，你会花大量时间和它打交道。这个接口给你提供了五花八门的工具，用来和另一个进程通信。我们常把这样的进程称作被调试进程（inferior），或干脆就叫 inferior。

可惜的是，`ptrace` 早在 1975 年随 V6 Unix 一同发布，实在算不上现代 API 设计的典范。Unix 哲学里「只做一件事，并把它做好」似乎跳过了这个函数，它做的事相当多。（通常 36 件，不过具体特性会随你使用的 Linux 内核版本而变。）

`ptrace` 接口位于 `<sys/ptrace.h>` 头文件中，长这样：

```cpp
long ptrace(enum __ptrace_request request, pid_t pid,
            void *addr, void *data);
```

`request` 参数表明你想要执行的操作，可以是从读内存、把一个进程设置为可被追踪，一直到发送 `SIGKILL` 的任何事情。`pid` 参数是你想要操作的进程的 PID。`addr` 和 `data` 的含义则随你传给 `request` 的值而变化。

你可以查阅该工具的 man page，获取可用命令的完整列表，因为这里实在太多，没法一一列举。我会在你需要用到某些命令时再介绍它们，不过先给出几个例子，让你尝尝有哪些能力可用：

| 请求 | 作用 |
|---|---|
| `PTRACE_PEEKDATA` | 读取给定地址处的 8 字节内存 |
| `PTRACE_ATTACH` | 附加（attach）到给定 PID 的已有进程 |
| `PTRACE_GETREGS` | 取回所有 CPU 寄存器的当前值 |
| `PTRACE_CONT` | 让当前处于暂停状态的进程继续执行 |

`ptrace` 的返回值取决于具体的 `request`，但一般来说，出错时它会返回 -1 并设置 `errno`。（这正是糟糕 API 设计的一个例证：返回值的含义会随着所传参数而变，既令人困惑又难以正确处理。）

虽然很容易忽略返回值，但你应该始终检查 `ptrace` 的调用是否返回了 -1，如果是，就把这个错误报告给用户。这能省下你因为忘了检查 `ptrace` 错误而花数小时去追查一个海森虫（heisenbug）的功夫。喝点水。睡够觉。检查你的返回码。

### 启动并附加到进程

背景知识交代完毕，我们来启动一个程序。我们会支持两种把调试器附加（attach）到进程的方式：

- 自己启动一个具名程序，并通过运行 `sdb <程序名>` 来附加到它
- 通过运行 `sdb -p <pid>` 来附加到已有的进程

为了让注意力集中在进程交互代码上，我们的命令行参数处理会非常基础。

#### main 函数

先在 `sdb/tools/sdb.cpp` 里写 `main` 函数。本书会反复使用一种常见模式：假设某个函数已经存在，写出使用它的代码，然后再去实现那个函数。这种工作流叫做自顶向下编程（top-down programming）。

让我们假设已经有一个叫 `attach` 的函数，它会启动、附加到给定的程序名或 PID，并返回被调试进程（inferior）的 PID：

```cpp
#include <iostream>
#include <unistd.h>

namespace {                                 ❶
    pid_t attach(int argc, const char** argv);
}

int main(int argc, const char** argv) {
    if (argc == 1) {                       ❷
        std::cerr << "No arguments given\n";
        return -1;
    }

    pid_t pid = attach(argc, argv);
}
```

我们会养成一个习惯：如果某个符号只在定义它的实现文件内使用，就把它放进匿名命名空间。这种做法能避免我们在不同文件里复用同一名字时发生名字冲突。比如这里，我们把 `attach` 函数放进了匿名命名空间 ❶。它的返回类型 `pid_t` 是用来存放进程 ID 的整型。

在 `main` 里，我们拿着传给 `sdb` 的命令行参数去调用 `attach`。一个 C++ 程序的第一个命令行参数永远是可执行文件自身的路径，所以用户至少要提供两个参数，才能指明要启动的程序或要附加到的 PID。如果他们只提供了一个参数 ❷，我们就抛出一个错误。

#### attach 函数

现在在 `sdb.cpp` 里写 `attach` 函数。虽说最佳实践是把这段代码放进 `libsdb`，但我们先在单个文件里把基本的启动和附加功能实现出来，然后在本章末尾把它重构，以得到一个像样的错误处理方案。

从高层看，`attach` 的结构长这样：

```cpp
#include <string_view>
#include <sys/ptrace.h>

namespace {
    pid_t attach(int argc, const char** argv) {
        pid_t pid = 0;
        // Passing PID
        if (argc == 3 && argv[1] == std::string_view("-p")) {    ❶

        }

        // Passing program name
        else {

        }

        return pid;                       ❷
    }
}
```

在 `attach` 里，我们检查传入的第一个命令行参数是不是 `-p` ❶。注意，直接写 `argv[1] == "-p"` 会做错事，因为那样比较的只是指针值，而不是字符串内容。取而代之，我们用 C++17 的 `std::string_view` 来避免依赖又老又糙的 C 函数，或者用 `std::string` 动态分配内存。接着，我们在函数里定义了两个分支，暂时留空。然后我们返回 `pid` ❷，它的值会在那两个代码块里被设置。

接下来，我们来实现附加到已有进程的那个代码块。为此，我们使用 `PTRACE_ATTACH` 请求：

```cpp
// Passing PID
if (argc == 3 && argv[1] == std::string_view("-p")) {
    pid = std::atoi(argv[2]);
    if (pid <= 0) {
         std::cerr << "Invalid pid\n";
         return -1;
    }
  ❶ if (ptrace(PTRACE_ATTACH, pid, /*addr=*/nullptr, /*data=*/nullptr) < 0) {
     ❷ std::perror("Could not attach");
         return -1;
    }
}
```

我们把 `PTRACE_ATTACH` 和该进程的 ID 传给 `ptrace`，以此附加（attach）到这个进程 ❶。这样一来，Linux 就会允许我们向这个进程发送其他 `ptrace` 请求。它还会向该进程发送一个 `SIGSTOP` 来暂停其执行。因为我们是守规矩的好公民，所以会检查 `ptrace` 是否返回了错误。然后，我们把 `nullptr` 作为 `addr` 和 `data` 参数传入，因为在 `PTRACE_ATTACH` 请求里它们用不上。

如果发生了错误，`ptrace` 还会额外设置 `errno` 变量，里面是描述出错原因的错误码。我们用 `std::perror` ❷ 把这个描述连同我们传入的一段字符串（用于给用户更多上下文）一起打印到 stderr。

接下来，我们用 `fork` 和 `exec` 实现启动并附加的功能：

```cpp
// Passing program name
else {
    const char* program_path = argv[1];
  ❶ if ((pid = fork()) < 0) {
        std::perror("fork failed");
        return -1;
    }

    if (pid == 0) {
        // In child process
        // Execute debugee
    }
}
```

我们调用 `fork`，然后确保没有出错 ❶。回想一下，`fork` 在子进程内部返回 0，所以我们就是在测试这种情况。

如果我们位于子进程内部，就应该把当前正在执行的程序替换成我们想要调试的那个程序。不过，在调用 `exec` 之前，我们必须先用 `PTRACE_TRACEME` 请求把进程设置为可被追踪，这样将来我们才能向这个进程发送更多的 `ptrace` 请求：

```cpp
if (pid == 0) {
    if (ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) < 0) {
        std::perror("Tracing failed");
        return -1;
    }
  ❶ if (execlp(program_path, program_path, nullptr) < 0) {
        std::perror("Exec failed");
        return -1;
    }
}
```

在启用了进程追踪之后，我们调用 `execlp` ❶，它是本章开头提到的 `exec` 的诸多变体之一。`execlp` 里的 `l` 表示传给程序的参数应当逐个单独提供，而不是作为一个数组。`p` 表示如果所给路径里不含斜杠（/），该机制会去 `PATH` 环境变量里搜索这个程序名。下面是 `execlp` 的签名：

```cpp
int execlp(const char *file, const char *arg, ...);
```

参数列表末尾的 `...` 表示这个函数接受数量可变的参数。这类函数叫做变参（varargs）函数。

在附加到进程之后，我们应该等到它暂停执行，再去接受任何用户输入。Linux 在这里会帮我们的忙：如果一个进程正被 `ptrace` 追踪，那么对它发起一次 `exec` 调用时，Linux 会让该进程停下来。我们用 `waitpid` 函数来等待这个停止发生，它的签名如下：

```cpp
pid_t waitpid(pid_t pid, int *status, int options);
```

我们可以把子进程的 PID 传给 `waitpid`，以等待一次状态变化——这种变化发生在子进程被信号终止或停止时。如果进程已经发生了状态变化，该函数会立即返回；否则父进程会一直阻塞，直到发生变化为止。

`status` 这个输出参数能告诉我们所发生状态变化的信息。我们可以在返回的 `status` 上调用各种宏来检查其属性，例如 `WIFSIGNALED(status)`，用于检查子进程是否被某个信号终止。有关宏的完整列表，请参阅 `waitpid` 的 man page。

`options` 参数允许我们传入各种标志来微调这次等待，例如 `WCONTINUED`，用于在 `SIGCONT` 让子进程恢复运行时得到通知。目前，我们只需传入 PID，忽略其他参数。按如下方式扩展 `main` 函数：

```cpp
#include <sys/types.h>
#include <sys/wait.h>

int main(int argc, const char** argv) {
    if (argc == 1) {
        std::cerr << "No arguments given\n";
        return -1;
    }

    pid_t pid = attach(argc, argv);

    int wait_status;
    int options = 0;
 ❶ if (waitpid(pid, &wait_status, options) < 0) {
        std::perror("waitpid failed");
    }
}
```

我们在附加到进程之后等待它停止 ❶。既然现在已经附加（attach）到了一个进程（这个进程也可能是我们刚启动的），我们就可以开始从用户那里读取命令了。

### 添加用户界面

我们希望用户通过一个命令行界面来和调试器交互。我们会用 libedit 来提供这样一个界面，它让我们可以实现历史记录、搜索，以及你在基于控制台的调试器里所期待的那种导航能力。（事实上，LLDB 调试器也使用了 libedit。）在 `sdb/tools/sdb.cpp` 里添加对 libedit 的基础支持（我们很快会用更复杂的东西替换这段代码；这里只是让你感受一下整个流程）：

```cpp
#include <editline/readline.h>
#include <string>

namespace {
    void handle_command(pid_t pid, std::string_view line);
}

int main(int argc, const char** argv) {
    --snip--
    char* line = nullptr;
 ❶ while ((line = readline("sdb> ")) != nullptr) {
     ❷ handle_command(pid, line);
     ❸ add_history(line);
     ❹ free(line);
    }
}
```

我们在 `main` 里循环读取用户输入，直到没有内容可读为止 ❶。在循环内部，libedit 的 `readline` 函数接受一个提示符，并返回代表它从用户那里读到的那一行的 `char*`。如果它读到了一个文件结束（EOF）标记（因为用户输入了 CTRL-D），就会返回 `nullptr`。

接着，我们调用一个目前还不存在的函数来处理这条命令 ❷。我们用 libedit 提供的 `add_history` ❸ 把这条命令加入可搜索的历史记录。最后，我们释放 `readline` 为这一行分配的内存 ❹；没人喜欢内存泄漏。

现在让我们更进一步：如果用户键入一个空行，我们就把它当作一个快捷方式，用来重新运行上一条命令。把你刚写的代码替换成下面这样：

```cpp
// --snip--
char* line = nullptr;
while ((line = readline("sdb> ")) != nullptr) {
 ❶ std::string line_str;

 ❷ if (line == std::string_view("")) {
        free(line);
        if (history_length > 0) {
         ❸ line_str = history_list()[history_length - 1]->line;
        }
    }

 ❹ else {
        line_str = line;
        add_history(line);
        free(line);
    }

 ❺ if (!line_str.empty()) {
        handle_command(pid, line_str);
    }
}
```

我们添加这个 `std::string` 局部变量 ❶，用来保存即将执行的命令——无论它直接来自用户，还是来自 `readline` 的历史记录。

接着，我们检查这一行是否为空 ❷。如果是，我们先释放它的内存，再去尝试获取 `readline` 历史记录里的最后一项。libedit 提供了 `history_list` 函数来获取历史记录，以及一个全局变量 `history_length` 来告诉我们一共有多少条记录。利用它们，我们就能找到用户最近输入的那一行 ❸。

如果这一行不是空的 ❹，我们就把它的内容存入 `line_str`，把它加入我们的历史记录，并释放它的内存。最后，如果我们确实收到了一条命令，就处理它 ❺。

### 处理用户输入

既然能从用户那里取到文本命令，我们就需要解释它们，并执行所请求的操作。我们的命令格式会模仿 GDB 和 LLDB 调试器。为了让程序继续运行，用户可以输入 `continue`、`cont`，甚至只输入 `c`。如果他们想在某个地址上设置断点，就输入 `break set 0xcafecafe`，其中 `0xcafecafe` 是想要的地址，以十六进制表示。

在 `sdb/tools/sdb.cpp` 里添加让程序继续运行的支持：

```cpp
#include <vector>

namespace {                                 ❶
    std::vector<std::string> split(std::string_view str, char delimiter);
    bool is_prefix(std::string_view str, std::string_view of);
    void resume(pid_t pid);
    void wait_on_signal(pid_t pid);

 ❷ void handle_command(pid_t pid, std::string_view line) {
        auto args = split(line, ' ');
        auto command = args[0];

        if (is_prefix(command, "continue")) {
            resume(pid);
            wait_on_signal(pid);
        }
        else {
            std::cerr << "Unknown command\n";
        }
    }
}
```

我们在匿名命名空间里声明了几个函数，用来完成字符串处理和进程操控任务 ❶。这些函数我们很快就会实现。注意，我们不能把 `resume` 函数命名为 `continue`，因为 `continue` 是 C++ 里的一个关键字。

我们用一个简单的命令处理器 ❷ 实现：按空格切分命令（以防用户给命令附带了参数）。如果命令是 `continue` 的前缀，我们就让进程继续，然后等待它停下。如果我们不认识这条命令，就给用户打印一条错误信息。

> **`auto` 关键字**
> 命令处理函数用到了 `auto`，这是 C++11 加入的特性，表示变量的类型应当从它的初始化表达式推导出来。所以，如果我们写 `auto i = 0;`，那么 `i` 的类型就是 `int`。
> 重要的是，`auto` 不会推导引用。如果你的函数返回一个引用，比如 `int& get();`，并把它绑定到一个变量，如 `auto i = var.get();`，那么 `i` 会是 `int` 而不是 `int&`。换句话说，它会是返回值的副本，而不是对它的引用。你需要显式地用类似 `auto& i = var.get();` 这样的代码来要求引用。
> 本书后续会一直使用 `auto`，要么是为了让代码更短，要么是为了在某些变量类型不太重要时，省得我们去操心它的类型。

接下来，补全 `split` 和 `is_prefix` 这两个小小的字符串处理辅助函数：

```cpp
#include <algorithm>
#include <sstream>

namespace {
 ❶ std::vector<std::string> split(std::string_view str, char delimiter) {
        std::vector<std::string> out{};
        std::stringstream ss {std::string{str}};
        std::string item;

        while (std::getline(ss, item, delimiter)) {
            out.push_back(item);
        }

        return out;
    }

 ❷ bool is_prefix(std::string_view str, std::string_view of) {
        if (str.size() > of.size()) return false;
        return std::equal(str.begin(), str.end(), of.begin());
    }
}
```

`split` 函数 ❶ 使用 `std::stringstream` 和 `std::getline` 来从我们给它的字符串里读取以分隔符隔开的文本。`std::getline` 函数会从给定流里读取一整块文本到 `item` 中，直到遇到给定的分隔符为止。然后我们把所有这些块收集进一个 `std::vector` 并返回。

`is_prefix` 函数 ❷ 是一个小工具函数，返回一个指示，说明某个字符串是否等于另一个字符串、或是另一个字符串的前缀。如果你在用 C++20，可以用 ranges 来简化这类字符串处理。

最后，我们用一点 `ptrace` 魔法让被调试进程（inferior）继续运行：

```cpp
namespace {
 ❶ void resume(pid_t pid) {
        if (ptrace(PTRACE_CONT, pid, nullptr, nullptr) < 0) {
            std::cerr << "Couldn't continue\n";
            std::exit(-1);
        }
    }

 ❷ void wait_on_signal(pid_t pid) {
        int wait_status;
        int options = 0;
        if (waitpid(pid, &wait_status, options) < 0) {
            std::perror("waitpid failed");
            std::exit(-1);
        }
    }
}
```

`resume` 函数 ❶ 把一次带 `PTRACE_CONT` 请求的 `ptrace` 调用包在了一些错误处理里。这个请求会让操作系统恢复该进程的执行。`wait_on_signal` 函数 ❷ 类似地把一次 `waitpid` 调用包了起来。现在我们可以来验收劳动成果了。

### 手动测试

我们来手动测试刚加上的这些功能。在下一章清理完代码结构之后，我们会把这些测试自动化。

我们从启动进程开始。现在你应该能够启动一个进程，让它在启动后停下一次，然后通过输入 `continue` 恢复它的执行。可以拿 Linux 上最有用处的程序之一 `yes` 来试试——它除了不停地打印 `y` 之外什么也不做。通过 `sdb` 来运行它，并让它继续，像这样：

```bash
$ tools/sdb yes
sdb> continue
```

你应该立刻被无穷无尽的 `y` 所淹没。这是好事；说明启动行为是正常的。

现在我们测试附加（attach）到进程。要让程序附加到一个已有进程，你可以试着盯上一个 GUI 应用程序，并注意到在你启动 `sdb` 时它的执行会停下。如果你只用终端，可以鼓起勇气用 `yes` 来试，或者运行下面这个没那么激动人心的测试：

```bash
$ while sleep 5; do echo "I'm alive!"; done&
[1] 1247
$ tools/sdb -p 1247
```

第一条命令会每五秒打印一次「I'm alive!」。末尾的 `&` 符号很重要；它把这条命令送到后台去运行。

这条命令应该会输出后台进程的 PID，它在你的机器上很可能不一样。把这个 PID 传给 `sdb` 以附加到那个进程。当你这么做时，「I'm alive!」应该会停止打印。当你让它继续时，它应当打印一次「I'm alive!」，然后因为那次 `waitpid` 调用而把控制权交还给调试器。漂亮！

取决于你的 Linux 发行版，你可能无法对非 `sdb` 子进程的进程使用 `PTRACE_ATTACH`。这是由于 Yama Linux 安全模块（LSM）所致。有两种办法绕过它。第一，你可以把 LSM 设为「经典 ptrace 权限」模式，从而全局允许附加（attach）到非子进程，像这样：

```bash
$ echo 0 > /proc/sys/kernel/yama/ptrace_scope
```

你可能需要用 `sudo` 来运行这条命令。第二，你可以用 `setcap CAP_SYS_PTRACE=+eip sdb` 给 `sdb` 添加能力（capability），以追踪非子进程。

### 重构成库

我们之前为了能跑起来，用又快又脏的方式写了代码，但现在是时候重构这个项目了，好让它在我们扩展调试器时更好地为我们服务。

正如第 1 页「目录结构」一节提到的，我们会把调试器的大部分功能放进 `libsdb`，并把 `sdb` 当作这个库的一个命令行驱动程序。这会让测试容易得多。

因此，`ptrace` 不应该出现在 `sdb` 里，`sdb` 甚至都不该意识到它的存在。我们在 `libsdb` 里创建一些数据结构来表示系统的各个组成部分，并把 `ptrace` 调用搬进它们里面。

#### 创建 process 类型

我们需要一个类型，用来表示任何我们可以启动、附加（attach）到、让其继续、并等待其信号的运行中进程。我们把它叫做 `sdb::process`。和本书后续要创建的许多类型一样，`sdb::process` 代表某种独一无二的资源。我们不应该能复制一个 `sdb::process` 对象，因为那意味着在系统上凭空创造一个全新的进程。

因此，库的使用者需要通过指针来和 `sdb::process` 交互。为了让生活更轻松，我们会使用智能指针——它是会自动管理所分配内存的指针包装器，而不再要求程序员记住何时去释放它。新建一个名为 `sdb/include/libsdb/process.hpp` 的文件，内容如下：

```cpp
#ifndef SDB_PROCESS_HPP
#define SDB_PROCESS_HPP

#include <filesystem>
#include <memory>
#include <sys/types.h>

namespace sdb {
    class process {
    public:
     ❶ static std::unique_ptr<process> launch(std::filesystem::path path);
        static std::unique_ptr<process> attach(pid_t pid);

     ❷ void resume();
         /*?*/ wait_on_signal();
         pid_t pid() const { return pid_; }

    private:
        pid_t pid_ = 0;
    };
}

#endif
```

我们声明了创建 `sdb::process` 对象的 `launch` 和 `attach` 成员函数 ❶。`launch` 函数接受要启动的程序的路径，而 `attach` 接受要附加到的已有进程的 PID。

使用者应该能让一个当前已暂停的进程恢复运行，所以我们为它声明了一个成员 ❷。他们还应该能够等待被调试进程（inferior）收到信号。我们应该返回一些关于收到了什么信号的信息，不过返回什么类型我们还得再想想，所以暂时我把它留作一个待定的问题。

最后，`sdb::process` 对象需要记录它所追踪进程的 PID，并把它暴露给使用者，所以我们添加了一个数据成员和一个用来取回它的成员函数。

> **std::unique_ptr 智能指针**
> 我们的 `process` 类型使用了 `std::unique_ptr` 智能指针。举个例子，如果我们分配一个 `int` 并把这个指针存进 `std::unique_ptr`，当我们用完它时不需要调用 `delete`，因为智能指针会替我们处理这件事：
> ```cpp
> {
>     std::unique_ptr<int> i (new int(42));
> }
> ```
> 内存在 `new` 被调用时分配，并在 `std::unique_ptr` 对象被销毁时自动释放。
> 在某些情况下，使用辅助函数 `std::make_unique<T>` 更安全，比如 `auto i = std::make_unique<int>(42);`，因为它避免了与异常和求值顺序相关的某些棘手问题。只要可能，我会优先用它。更多细节请参阅 Scott Meyers 所著《Effective Modern C++》（O'Reilly，2014）第 4 章，或 Stack Overflow 上的这个问题：https://stackoverflow.com/questions/106508/what-is-a-smart-pointer-and-when-should-i-use-one

我们必须确保使用者不能绕过那些静态成员函数来构造 `process` 对象，也不能意外地复制它，所以我们要禁用默认构造函数和复制操作：

```cpp
namespace sdb {
    class process {
        --snip--
     ❶ process() = delete;
     ❷ process(const process&) = delete;
        process& operator=(const process&) = delete;
        --snip--
    };
}
```

我们删除了默认构造函数 ❶，以强迫客户代码使用那些静态成员；然后删除了复制构造函数 ❷，以禁用复制和移动行为。

如果我们是自己启动了被调试进程（inferior），就应该在析构时清理它，否则就让它继续运行。我们来添加一个析构函数，以及一个用来记录是否应当终止该进程的成员：

```cpp
namespace sdb {
    class process {
    public:
     ❶ ~process();
        --snip--

    private:
        pid_t pid_ = 0;
     ❷ bool terminate_on_end_ = true;
    };
}
```

我们把析构函数声明为一个公有成员 ❶，并添加一个新的私有数据成员来记录是否终止 ❷。我们还应该记录该进程当前的运行状态。我们为此添加一个枚举：

```cpp
namespace sdb {
 ❶ enum class process_state {
        stopped,
        running,
        exited,
        terminated
    };

    class process {
    public:
        --snip--
     ❷ process_state state() const { return state_; }

    private:
        pid_t pid_ = 0;
        bool terminate_on_end_ = true;
     ❸ process_state state_ = process_state::stopped;
    };
}
```

`process_state` 枚举 ❶ 表示进程可能身处其中的各种情形。我们用强类型枚举（enum class）来表示它，这是 C++11 的特性，能阻止枚举值隐式地和整数互相转换，并自动用枚举的名字限定枚举量名（比如 `process_state::stopped`）。我们添加了一个成员来记录进程所处的状态 ❸，并把它暴露给使用者 ❷。最后，我们需要给那些静态成员提供一种构造 `process` 对象的方式。我们用一个私有构造函数来做这件事：

```cpp
namespace sdb {
    class process {
    --snip--

    private:
        process(pid_t pid, bool terminate_on_end)
             : pid_(pid), terminate_on_end_(terminate_on_end) {}
        --snip--
    };
}
```

我们把这个成员设为私有，这样客户代码就必须通过静态的 `launch` 和 `attach` 函数来构造 `process` 对象。

#### 实现 launch 与 attach

现在可以实现已声明的成员了，先从 `launch` 和 `attach` 开始。大体上，我们可以从 `sdb/tools/sdb.cpp` 里把代码搬过来。在 `sdb/src/process.cpp` 里实现它们：

```cpp
#include <libsdb/process.hpp>
#include <sys/ptrace.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

std::unique_ptr<sdb::process> sdb::process::launch(
      std::filesystem::path path) {
    pid_t pid;
    if ((pid = fork()) < 0) {
        // Error: fork failed ❶
    }

    if (pid == 0) {
        if (ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) < 0) {
            // Error: Tracing failed
        }
        if (execlp(path.c_str(), path.c_str(), nullptr) < 0) {
            // Error: exec failed
        }
    }

    std::unique_ptr<process> proc (new process(pid, /*terminate_on_end=*/true));
    proc->wait_on_signal();

    return proc;
}

std::unique_ptr<sdb::process> sdb::process::attach(
      pid_t pid) {
    if (pid == 0) {
        // Error: Invalid PID
    }
    if (ptrace(PTRACE_ATTACH, pid, nullptr, nullptr) < 0) {
        // Error: Could not attach
    }

    std::unique_ptr<process> proc (new process(pid, /*terminate_on_end=*/false));
    proc->wait_on_signal();

    return proc;
}
```

首先，`launch` 执行了本章开头学到的 `fork` 与 `exec` 流程；接着它用我们刚实现的私有构造函数创建一个新的 `sdb::process` 对象，并等待该进程停下。由于我们是在启动这个进程，所以把 `true` 作为 `terminate_on_end` 参数传入。我们很快会处理那些关于错误的注释 ❶。

接下来，`attach` 使用 `PTRACE_ATTACH` 来附加到正在运行的进程，然后构造 `sdb::process` 并等待底层进程停下。由于这种情况下我们并没有启动该进程，所以把 `false` 作为 `terminate_on_end` 参数传入。

你需要把这个文件加进 `sdb/src/CMakeLists.txt`，才能让它被编进构建里。趁此机会，你还可以删掉第 1 章里创建的测试文件 `sdb/src/libsdb.cpp` 和 `sdb/include/libsdb/libsdb.hpp`。把现有的 `add_library` 调用替换成下面这样：

```cmake
add_library(libsdb process.cpp)
```

我们从 `sdb/tools/sdb.cpp` 搬过来的代码，最大的改动就是用注释替换了错误信息打印和程序终止。在一个库里，当程序也许还能恢复时却强行终止它，这并不好；但代码注释也不是什么好替代。遗憾的是，是时候认真考虑错误了。

#### 处理错误

在 C++ 里处理错误有许多不同的方式。主要的四种是：忽略它们、使用异常、使用错误码，以及依赖像 `std::expected` 这样的结果类型。

第一种不幸地是常见的选择，但我们对这个项目可以做得更好。其他几种都是合理的选项。LLDB 禁用了异常，所以它使用自定义的结果类型和错误码。用 C 写的项目没多少选择余地，所以它们用错误码。

在 `sdb` 里，我们会选择异常。调试器并没有那种常常导致项目回避异常的内存占用或可预测性约束，而异常能让我们专注于代码的「happy path（顺利路径）」，同时仍足够健壮，在我们犯错时帮我们诊断问题。我们不会试图处理每一种可能的错误情形，但会处理许多常见的，免得你花几个小时去诊断问题。

我们先创建一个 `sdb` 专用的异常类型，用来把我们自己产生的错误和系统在内部产生的错误区分开，后者我们需要妥善处理。我们把这个类型放在 `sdb/include/libsdb/error.hpp`：

```cpp
#ifndef SDB_ERROR_HPP
#define SDB_ERROR_HPP

#include <stdexcept>
#include <cstring>

namespace sdb {
    class error : ❶ public std::runtime_error {
    public:
        [[noreturn]]
        static void send(const std::string& what) { throw error(what); }
        [[noreturn]]
        static void send_errno(const std::string& prefix) {
            throw error(prefix + ": " + ❷ std::strerror(errno));
        }

    private:
        error(const std::string& what) : std::runtime_error(what) {}
    };
}

#endif
```

`sdb::error` 类型继承自 `std::runtime_error` ❶，因为它是一种特殊的运行时错误。我们提供两种创建它的方式：`error::send`，接受一个用作错误描述的消息；以及 `error::send_errno`，使用 `errno` 的内容作为错误描述，并加上我们提供的消息作为前缀。我们把这两个都声明为带 `[[noreturn]]` 属性，它向编译器表明这个函数退出时不返回控制流。这能在某些情况下避免编译器发出不必要的警告。

`send` 只是抛出一个带有给定消息的新错误，而 `send_errno` 调用 `std::strerror` ❷ 来获取 `errno` 的字符串表示。这个函数和 `std::perror` 类似，但它把消息作为字符串返回，而不是打印到 stderr。

最后，我们做一个私有构造函数，把错误消息转发给 `std::runtime_error` 构造函数。

我们把这个新类型用进 `sdb/src/process.cpp` 里的 `attach` 和 `launch` 函数：

```cpp
#include <libsdb/error.hpp>

std::unique_ptr<sdb::process> sdb::process::launch(std::filesystem::path path) {
    pid_t pid;
    if ((pid = fork()) < 0) {
        error::send_errno("fork failed");
    }

    if (pid == 0) {
        if (ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) < 0) {
            error::send_errno("Tracing failed");
        }
        if (execlp(path.c_str(), path.c_str(), nullptr) < 0) {
            error::send_errno("exec failed");
        }
    }

    std::unique_ptr<process> proc (new process(pid, /*terminate_on_end=*/true));
    proc->wait_on_signal();

    return proc;
}

std::unique_ptr<sdb::process> sdb::process::attach(pid_t pid) {
    if (pid == 0) {
        error::send("Invalid PID");
    }
    if (ptrace(PTRACE_ATTACH, pid, nullptr, nullptr) < 0) {
        error::send_errno("Could not attach");
    }

    std::unique_ptr<process> proc (new process(pid, /*terminate_on_end=*/false));
    proc->wait_on_signal();

    return proc;
}
```

我把旧版本代码里的所有注释都替换成了对 `error::send` 或 `error::send_errno` 的调用，具体取决于失败的操作是否设置了 `errno`。

你可能还会注意到 `process::launch` 里的错误处理有个问题；我们在实现追踪时曾简要提过。我们会在第 4 章修复它。现在，先继续看析构函数。

#### 析构 process

我们可以通过在子进程上调用 `kill` 并等待它退出来实现析构函数。（我倒是希望这个函数有个更好听的名字，比如 `politely_ask_to_stop`，但算了。）下面是析构 `process` 的代码，应放在 `sdb/src/process.cpp` 里：

```cpp
sdb::process::~process() {
    if (pid_ != 0) {
        int status;
        if (state_ == process_state::running) {
         ❶ kill(pid_, SIGSTOP);
            waitpid(pid_, &status, 0);
        }
         ❷ ptrace(PTRACE_DETACH, pid_, nullptr, nullptr);
        kill(pid_, SIGCONT);

        if (terminate_on_end_) {
         ❸ kill(pid_, SIGKILL);
            waitpid(pid_, &status, 0);
        }
    }
}
```

如果析构函数运行时我们有一个有效的 PID，那我们就想要脱离（detach）。要让 `PTRACE_DETACH` 生效，被调试进程（inferior）必须处于停止状态，所以如果当前它正在运行，我们就给它发一个 `SIGSTOP` ❶ 并等待它停下。接着我们脱离（detach）这个进程 ❷，并让它继续。最后，如果我们之前判定在管理它的 `sdb::process` 析构时应当终止被调试进程（inferior），我们就给它发一个 `SIGKILL` ❸ 并等待它终止。

注意我们在这里不处理任何错误，也不抛异常。从析构函数里抛异常通常是大忌，因为如果你本来就是因为栈上抛出了异常而调用析构函数，那就没法再抛出一个额外的异常，于是程序会被终止。我们可以把错误记到某处，但对我们的目的来说这样就够用了。你只能相信你的析构函数了。

接下来，我们转向 `process` 里最后两个函数。

#### 恢复进程

我们希望 `sdb::process::resume` 强制该进程恢复运行，并更新它所记录的运状态。在 `sdb/src/process.cpp` 里实现它：

```cpp
void sdb::process::resume() {
    if (ptrace(PTRACE_CONT, pid_, nullptr, nullptr) < 0) {
        error::send_errno("Could not resume");
    }
    state_ = process_state::running;
}
```

我们只是发出一条 `PTRACE_CONT` 命令，检查错误，然后把状态更新为运行中。

#### 等待信号

现在来实现 `wait_on_signal`。我前面说过，我们应该返回一些关于所发生的信号的信息。我们在 `sdb/include/libsdb/process.hpp` 里为这个目的造一个类型：

```cpp
#include <cstdint>

namespace sdb {
    struct stop_reason {
        stop_reason(int wait_status);

     ❶ process_state reason;
     ❷ std::uint8_t info;
    };

    class process {
    public:
        --snip--
     ❸ stop_reason wait_on_signal();
        --snip--
    };
}
```

`sdb::stop_reason` 类型保存一个停止的原因（进程是退出了、被终止了，还是只是停下了）❶，以及一些关于这次停止的信息（例如退出的返回值，或是导致停止或终止的信号）❷。这些信息会来自 `waitpid` 的 `status` 输出参数，我们会在 `stop_reason` 的构造函数里解析它。我们还用新的 `stop_reason` 类型填上了前面 `wait_on_signal` 返回类型里那个问号 ❸。

我们在位于 `sdb/src/process.cpp` 的 `stop_reason::stop_reason` 实现里解析 `waitpid` 的 `status`。我们可以用一系列宏来检查 `waitpid` 给我们的 `status`：

```cpp
sdb::stop_reason::stop_reason(int wait_status) {
    if (WIFEXITED(wait_status)) {
        reason = process_state::exited;
        info = WEXITSTATUS(wait_status);
    }
    else if (WIFSIGNALED(wait_status)) {
        reason = process_state::terminated;
        info = WTERMSIG(wait_status);
    }
    else if (WIFSTOPPED(wait_status)) {
        reason = process_state::stopped;
        info = WSTOPSIG(wait_status);
    }
}
```

首先，`WIFEXITED` 告诉我们给定的 `status` 是否代表一个退出事件；然后 `WEXITSTATUS` 取出退出码。我们用 `WIFSIGNALED` 和 `WIFSTOPPED` 来判断这次停止是源于终止还是源于暂停，再用 `WTERMSIG` 和 `WSTOPSIG` 取出信号码。

现在我们可以在这个类型内部使用它，写进 `wait_on_signal`：

```cpp
sdb::stop_reason sdb::process::wait_on_signal() {
    int wait_status;
    int options = 0;
    if (waitpid(pid_, &wait_status, options) < 0) {
        error::send_errno("waitpid failed");
    }
    stop_reason reason(wait_status);
    state_ = reason.reason;
    return reason;
}
```

我们调用 `waitpid`，根据停止原因更新进程的状态，然后把原因返回给调用者。既然 `sdb::process` 已经具备了我们曾在 `sdb/tools/sdb.cpp` 里依赖的所有 `ptrace` 功能，我们就可以回去把它替换掉那些 `ptrace` 调用。这样一来，`attach` 变成了这样：

```cpp
#include <libsdb/process.hpp>

namespace {
    std::unique_ptr<sdb::process> attach(int argc, const char** argv) {
        // Passing PID
        if (argc == 3 && argv[1] == std::string_view("-p")) {
            pid_t pid = std::atoi(argv[2]);
         ❶ return sdb::process::attach(pid);
        }
        // Passing program name
        else {
            const char* program_path = argv[1];
         ❷ return sdb::process::launch(program_path);
        }
    }
}
```

我们把附加（attach）到进程的那些 `ptrace` 调用替换成对 `sdb::process::attach` 的调用 ❶。然后我们对启动代码做类似的替换 ❷。我们可以删掉 `sdb/tools/sdb.cpp` 里的 `resume` 和 `wait_on_signal` 函数，并把 `handle_command` 替换成：

```cpp
namespace {
    void handle_command(
          std::unique_ptr<sdb::process>& process,
       ❶ std::string_view line) {
        auto args = split(line, ' ');
        auto command = args[0];

        if (is_prefix(command, "continue")) {
         ❷ process->resume();
            process->wait_on_signal();
        }
        else {
            std::cerr << "Unknown command\n";
        }
    }
}
```

首先，我们更新签名，让它接受一个 `std::unique_ptr<sdb::process>&` 而不是一个 PID ❶。然后我们调用住在 `sdb::process` 里的那个新版本 `resume`。如果用户发出 `continue` 命令，我们就对该进程调用 `resume` ❷ 和 `wait_on_signal`。

更妙的是，我们可以增强那次 `process->wait_on_signal()` 调用，为用户打印一些细节：

```cpp
namespace {
    void print_stop_reason(
          const sdb::process& process, sdb::stop_reason reason) {
        std::cout << "Process " << process.pid() << ' ';

        switch (reason.reason) {
        case sdb::process_state::exited:
            std::cout << "exited with status "
                      << static_cast<int>(reason.info);
            break;
        case sdb::process_state::terminated:
            std::cout << "terminated with signal "
                   ❶ << sigabbrev_np(reason.info);
            break;
        case sdb::process_state::stopped:
            std::cout << "stopped with signal " << sigabbrev_np(reason.info);
            break;
        }

        std::cout << std::endl;
    }

    void handle_command(
          std::unique_ptr<sdb::process>& process,
          std::string_view line) {
        --snip--
        if (is_prefix(command, "continue")) {
            process->resume();
            auto reason = process->wait_on_signal();
         ❷ print_stop_reason(*process, reason);
        }
        --snip--
    }
}
```

我们引入了一个叫 `print_stop_reason` 的函数，正如你可能预期的，它打印停止原因。它先为用户打印被调试进程（inferior）的 PID，然后打印一条说明该进程为何停止的消息。如果它退出了，我们就打印退出状态；如果它是被信号终止或停止的，我们就打印信号名。幸好，有一个叫 `sigabbrev_np` 的函数 ❶ 可以取得给定信号码的信号缩写，所以我们在这里用它。如果你用的工具链没有提供 `sigabbrev_np` 函数，也可以改去索引 `sys_siglist` 数组，比如 `sys_siglist[reason.info]`。我们还更新了 `handle_command` 的实现，让它调用 `print_stop_reason` ❷。

重构的最后一步是更新 `main`，让它在各处传递 `sdb::process`，并把异常报告给用户。我们把调试器的主循环放进一个从 `main` 调用的 `main_loop` 函数：

```cpp
#include <libsdb/error.hpp>

namespace {
    void main_loop(std::unique_ptr<sdb::process>& process) {
        char* line = nullptr;
        while ((line = readline("sdb> ")) != nullptr) {
            std::string line_str;

            if (line == std::string_view("")) {
                free(line);
                if (history_length > 0) {
                    line_str = history_list()[history_length - 1]->line;
                }
            }
            else {
                line_str = line;
                add_history(line);
                free(line);
            }

            if (!line_str.empty()) {
                try {
                 ❶ handle_command(process, line_str);
                }
 ❷ catch (const sdb::error& err) {
                    std::cout << err.what() << '\n';
                }
            }
        }
    }
}

int main(int argc, const char** argv) {
    if (argc == 1) {
        std::cerr << "No arguments given\n";
        return -1;
    }

   try {
    ❸ auto process = attach(argc, argv);
      main_loop(process);
  }
 ❹ catch (const sdb::error& err) {
      std::cout << err.what() << '\n';
  }
}
```

我们把 `main` 里主循环提取到新的 `main_loop` 函数里，它把进程作为参数。然后我们把那个进程传通过了 `handle_command` ❶。如果在处理用户命令时遇到了错误，我们就报告错误并继续运行，好让他们能发出更多命令。我们用一个 `catch` 处理器 ❷ 来实现这一点。

在 `main` 里，我们把 `attach` 返回的进程 ❸ 传给 `main_loop`。如果启动或附加（attach）到初始进程失败，我们就直接退出 ❹。

我确信你会同意，这段代码比旧版本更容易摆弄和测试。

### 小结

在本章里，你构建了一个能启动、附加（attach）到并继续运行 Linux 进程的库。你还为它写了一个命令行界面，把这些能力暴露给用户。

在下一章，你将学习如何使用管道（pipe）在调试器和被启动的进程之间通信，并用它们来为刚写的代码实现自动化测试。

### 自测题

1. 在 Linux 上，用什么机制来启动一个新进程？
2. Linux 的调试 API 叫什么名字？
3. 在 Linux 上，我们如何等待一个子进程收到信号？

（答案见附录）



<div class="pagebreak"></div>


## 第 4 章　管道、procfs 与自动化测试

> 本章对应原书第 51–66 页。

> 我把震颤送过海面，只为听见你的微笑。

在上一章里，你实现了一个 `sdb::process` 类型，它能够在你的计算机上启动或附加到一个进程。在本章中，你将为此类型编写自动化测试，并实现调试器与被调试进程（inferior）之间的错误通信。你还会学到如何使用 Linux 的 proc 文件系统（procfs）来获取既有进程的信息。

### 测试用例

到目前为止，我们的测试一直是临时、手工进行的。只要调试器只包含两三个简单函数，这样做尚可接受；但随着代码规模变大，手工测试很快就会变得不可行。我们应当创建一个自动化测试套件，以保证在修改代码时不会让任何已有功能发生回退。

目前，`sdb::process` 具备四项功能：启动一个进程、附加（attach）到既有进程、让进程继续（continue），以及等待进程收到信号。这些功能各有若干错误情形，我们可以列举如下：

**启动一个进程**

- `PTRACE_TRACEME` 权限不足
- 无法执行该程序

**附加（attach）到既有进程**

- 无效 PID
- `PTRACE_ATTACH` 权限不足

**让进程继续（continue）**

- 进程已经终止

**等待进程收到信号**

- 进程已经终止

其中一些错误情形比其他更难以测试（例如，`PTRACE_TRACEME` 只有在系统配置有误时才会真正失败），但我们应该尽可能多地测试它们，同时也要测试一切顺利的情形。我们将从测试 `sdb::process::launch` 开始。

### 测试进程启动

我们来写一个测试，确认如果用 `sdb::process` 启动一个程序，系统上就会创建一个进程。我们将使用你在第 1 章配置好的 Catch2。把 `sdb/test/tests.cpp` 的现有内容替换为如下代码：

```cpp
#include <catch2/catch_test_macros.hpp>
#include <libsdb/process.hpp>

using namespace sdb;

namespace {
  ❶ bool process_exists(pid_t pid);
}

❷ TEST_CASE("process::launch success", "[process]") {
    auto proc = process::launch("yes");
  ❸ REQUIRE(process_exists(proc->pid()));
}
```

稍后我们会写一个函数来检查进程是否存在，因此先在这里声明它 ❶。我们定义了这个测试用例子以确认 `process::launch` 能正常工作 ❷。我们用 `[process]` 给测试用例打上标签，这样在写出更多测试之后，就可以用 `./tests [process]` 只运行与 `sdb::process` 相关的测试用例。我们启动进程，并要求系统中存在一个具有所记录 PID 的进程 ❸。

现在我们需要实现 `process_exists`。在 Linux 上，一种实现方式是借助 `kill` 系统调用（syscall）。如果你以信号 0 调用 `kill`，它并不会向进程发送信号，但仍会执行实际发送信号时会做的存在性与权限检查：

```cpp
#include <sys/types.h>
#include <signal.h>

namespace {
    bool process_exists(pid_t pid) {
        auto ret = kill(pid, 0);
      ❶ return ret != -1 and errno != ESRCH;
    }
}
```

当 `kill` 因为进程不存在而失败时，它会返回 -1 并把 `errno` 设为 `ESRCH`。为了检查进程是否存在，我们在 ❶ 处返回一个指示，表明这两个条件是否都为假。当你构建并运行测试时，应当能看到它通过。

我们再写一个测试，确认当要求启动一个不存在的程序时，`sdb::process` 会抛出 `sdb::error` 异常。Catch2 正好提供了一个方便的宏来做这件事：

```cpp
#include <libsdb/error.hpp>

TEST_CASE("process::launch no such program", "[process]") {
    REQUIRE_THROWS_AS(process::launch("you_do_not_have_to_be_good"), error);
}
```

`REQUIRE_THROWS_AS` 宏会确保给定表达式抛出指定类型的异常。除非你是狂热的 Mary Oliver 粉丝，否则你的 `PATH` 环境变量里大概不会有一个叫作 `you_do_not_have_to_be_good` 的程序。（如果你确实有，就把程序名改成别的什么。）

当你构建并运行这个测试时，你会注意到，与我们期望的相反，测试失败了，因为我们没有遇到任何异常：

```text
tests is a Catch2 host application.
Run with -? for options

-------------------------------------------------------------------------------
process::launch no such program
-------------------------------------------------------------------------------


                 ../../../test/tests.cpp:20
                 ...............................................................................

                 ../../../test/tests.cpp:21: FAILED:
                   REQUIRE_THROWS_AS( process::launch("you_do_not_have_to_be_good"), error )
                 because no exception was thrown where one was expected:

                 ===============================================================================
                 test cases: 2 | 1 passed | 1 failed
                 assertions: 2 | 1 passed | 1 failed
```

这是怎么回事？嗯，我们在 `process::launch` 内部是这样检查 `execlp` 失败情形的：

```cpp
if (pid == 0) {
    if (ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) < 0) {
        error::send_errno("Tracing failed");
    }
    if (execlp(path.c_str(), path.c_str(), nullptr) < 0) {
        error::send_errno("Exec failed");
    }
}
```

正如你可能已经想明白的，问题在于：子进程抛出了异常，却没有把这个异常发送给父进程。为了纠正这个问题，我们来讨论一下父进程与子进程之间的通信。

### 用于进程间通信的管道

C++ 异常不会跨进程流动。为了在调试器进程与被调试进程（inferior）之间传递错误，我们需要使用其他某种机制，比如管道（pipe）。在 Unix 中，管道是进程间的单向通信通道：从管道一端写入的数据，可以从另一端读出。管道是一种带缓冲的通信形式，在被读取之前，默认最多可保留 64KiB 的数据。

你可以用 `pipe` 系统调用（syscall）以编程方式创建管道：

```cpp
#include <unistd.h>

int fds[2];
pipe(fds);
```

`pipe` 函数会创建一条管道，把管道读取端的文件描述符放入 `fds[0]`，把写入端的文件描述符放入 `fds[1]`。另一个函数 `pipe2` 允许你在创建管道时为其设置标志，例如让进程调用某个 `exec*` 函数时强制关闭该管道。我们将把它用于进程间通信（IPC）。

与管道交互有点笨拙，而且要求我们调用较老的 C API。由于本书后续还会多次用到管道，我们来写一个小封装把代码理顺。在 `sdb/include/libsdb/pipe.hpp` 中创建 `sdb::pipe` 类型：

```cpp
#ifndef SDB_PIPE_HPP
#define SDB_PIPE_HPP

#include <vector>
#include <cstddef>

namespace sdb {
    class pipe {
    public:
     ❶ explicit pipe(bool close_on_exec);
        ~pipe();

         int get_read() const { return fds_[read_fd]; }
         int get_write() const { return fds_[write_fd]; }
         int release_read();
         int release_write();
         void close_read();
         void close_write();

     ❷ std::vector<std::byte> read();
         void write(std::byte* from, std::size_t bytes);

    private:
     ❸ static constexpr unsigned read_fd = 0;
        static constexpr unsigned write_fd = 1;
        int fds_[2];
    };
}

#endif
```

我们在这里做了一堆操作，但没有哪件特别复杂。构造函数 ❶ 的 `close_on_exec` 参数告诉管道：如果进程调用了 `exec`，是否应当自动关闭文件描述符。在我们要用另一个进程替换当前进程、又不希望残留重复的文件句柄时，这正是我们想要的行为。我们声明了一个析构函数来做必要的清理，接着又声明了一些操作，用于获取、释放和关闭管道的两端。

我们还需要在原始字节上操作的读、写函数 ❷。C++17 新增的 `std::byte` 类型表示单个字节。它比 `char` 更契合我们的需求，因为 `char` 在 C++ 中还有别的用途，并且允许像整数算术这样的操作——而在与原始内存打交道时，我们应当避免这类操作。

最后，几个私有成员 `read_fd` 和 `write_fd` 让错误索引 `fds_`（它保存着实际的文件描述符）变得更困难 ❸。注意，这个封装遵循了资源获取即初始化（RAII）的思路，如下面的专栏所述。

> **资源获取即初始化（RAII）**
>
> C++ 程序员真爱用缩写，是吧？抛开这个怪名字不谈，RAII 的意思是：对象在构造时获取它运作所需的全部资源和不变式，并在析构时释放所有已获取的资源。`std::vector` 类型就是 RAII 的经典例子，它在内部管理动态内存，当向量被销毁时这些内存会自动释放：
>
> ```cpp
> {
>     std::vector<int> is {0,1,2,3};
> }
> ```
>
> 在这个例子中，对象在构造时获取了足以存储四个 int 值的动态分配内存。当它在作用域末尾被销毁时，内存会自动释放；我们无需记得调用某个函数去做清理。

把 `pipe.cpp` 加入 `sdb/src/CMakeLists.txt`：

```cmake
add_library(libsdb process.cpp pipe.cpp)
```

现在在 `sdb/src/pipe.cpp` 中实现各成员函数，先从构造函数开始：

```cpp
#include <unistd.h>
#include <fcntl.h>
#include <libsdb/pipe.hpp>
#include <libsdb/error.hpp>

sdb::pipe::pipe(bool close_on_exec) {
  ❶ if (pipe2(fds_, close_on_exec ? O_CLOEXEC : 0) < 0) {
        error::send_errno("Pipe creation failed");
    }
}
```

当 `close_on_exec` 为 true 时，我们会向 `pipe2` 传入 `O_CLOEXEC` ❶，以保证管道在我们调用 `execlp` 时被关闭。否则，由于重复的文件描述符，进程在尝试从管道读取时会挂起。当然，我们也记得做错误检查。

接下来实现析构函数以及 `release_*` 和 `close_*` 函数：

```cpp
#include <utility>

sdb::pipe::~pipe() {
    close_read();
    close_write();
}

int sdb::pipe::release_read() {
 ❶ return std::exchange(fds_[read_fd], -1);
}

int sdb::pipe::release_write() {
    return std::exchange(fds_[write_fd], -1);
}

void sdb::pipe::close_read() {
    if (fds_[read_fd] != -1) {
        close(fds_[read_fd]);
        fds_[read_fd] = -1;
    }
}

void sdb::pipe::close_write() {
    if (fds_[write_fd] != -1) {
        close(fds_[write_fd]);
        fds_[write_fd] = -1;
    }
}
```

析构函数会关闭管道的读取端和写入端。`release_*` 这两个函数会返回管道对应那一端的当前文件描述符，并将其设为一个「空」文件描述符（这里我们用 -1）。`std::exchange(a, b)` ❶ 这个方便的小助手等价于 `auto tmp = a; a = b; return tmp;`，它位于 `<utility>` 头文件中。`close_*` 这两个函数会在对应文件描述符有效时对其调用 `close`，并将其设为 -1。

最后，加上 `read` 和 `write` 函数，用于从管道读取和向管道写入。当调用者请求读取时，我们只读取一批最多 1,024 字节的数据，这对我们的需求已经足够：

```cpp
std::vector<std::byte> sdb::pipe::read() {
 ❶ char buf[1024];
    int chars_read;
 ❷ if ((chars_read = ::read(fds_[read_fd], buf, sizeof(buf))) < 0) {
        error::send_errno("Could not read from pipe");
    }

    auto bytes = reinterpret_cast<std::byte*>(buf);
    return std::vector<std::byte>(bytes, bytes + chars_read);
}

 ❸ void sdb::pipe::write(std::byte* from, std::size_t bytes) {
    if (::write(fds_[write_fd], from, bytes) < 0) {
        error::send_errno("Could not write to pipe");
    }
}
```

在 `sdb::pipe::read` 内部，我们先声明一个包含 1,024 个字符的数组 ❶ 作为缓冲区。这里用 `char` 而不是 `std::byte`，是因为 `read` 期望这种类型。我们调用 `::read` 从管道的读取端把数据填入缓冲区 ❷，并记下实际读到的字符数，因为管道里的字符数多半少于 1,024。我们在 `read` 前面加两个冒号，以确保调用的一定是全局命名空间里的 `read` 函数，而不是别的什么 `read`。最后，我们用得到的数据填充一个 `std::vector<std::byte>` 并返回。

实现 `sdb::pipe::write` 要简单得多；我们拿给定的数据调用 `::write` 并做错误检查 ❸。

现在我们来给 `sdb::process` 加一条管道，用于在生成新进程时传递错误。在 `launch` 的开头，我们先创建管道，再调用 `fork`。按如下方式修改 `sdb/src/process.cpp`：

```cpp
#include <libsdb/pipe.hpp>

std::unique_ptr<process> process::launch(std::filesystem::path path) {
  ❶ pipe channel(/*close_on_exec=*/true);
    --snip--
}
```

注意，必须在 `fork` 之前调用 `pipe`，否则你的管道将无法工作；两个进程中的管道会是完全不同的两套。此外，我们会调用 `execlp`，并且希望此时管道已经关闭，以免留下过期的文件描述符。因此，我们向 `sdb::pipe` 构造函数传入 `true` ❶。

如果我们处于子进程，就调用 `ptrace` 和 `execlp`；一旦遇到任何错误，就用管道把错误信息写回父进程：

```cpp
namespace {
  ❶ void exit_with_perror(
        sdb::pipe& channel, std::string const& prefix) {
      ❷ auto message = prefix + ": " + std::strerror(errno);
        channel.write(
            reinterpret_cast<std::byte*>(message.data()), message.size());
        exit(-1);
    }
}

std::unique_ptr<process> process::launch(std::filesystem::path path) {
    --snip--
    if (pid == 0) {
      ❸ channel.close_read();
        if (ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) < 0) {
            exit_with_perror(channel, "Tracing failed");
        }
        if (execlp(path.c_str(), path.c_str(), nullptr) < 0) {
            exit_with_perror(channel, "exec failed");
        }
    }
    --snip--
}
```

这里引入了一个新函数 `exit_with_perror`，它会把 `errno` 的某种表示连同给定的消息前缀一起写入管道 ❶。就像当初写 `sdb::error` 时那样，我们用 `std::strerror` 根据 `errno` 得到一条消息，并把它追加到给定前缀之后 ❷。我们把这条消息通过管道发送出去，然后以一个错误码退出。在 Linux 上，错误码 -1 是表达「总之就是出了点问题」这类错误的惯用值。

确认自己处于子进程之后，我们关闭它的管道读取端 ❸，因为我们不会用到它。父进程则会关闭它的写入端。在父进程一侧，我们读取管道的另一端，如果子进程往里写了任何内容，就抛出一个异常：

```cpp
std::unique_ptr<process> process::launch(std::filesystem::path path) {
    --snip--
    channel.close_write();
    auto data = channel.read();
  ❶ channel.close_read();

  ❷ if (data.size() > 0) {
        waitpid(pid, nullptr, 0);
        auto chars = reinterpret_cast<char*>(data.data());
        error::send(std::string(chars, chars + data.size()));
    }

    std::unique_ptr<process> proc (
        new process(pid, /*terminate_on_end=*/true));
    proc->wait_on_signal();

    return proc;
}
```

我们关闭管道的写入端，读取可能经读取端发送过来的任何消息，然后关闭读取端 ❶。一定要做到：一旦不再需要文件描述符，就立刻关闭它。子进程中的那份文件描述符会自动关闭，因为我们在创建 `channel` 时把 `close_on_exec` 参数设成了 `true`。如果我们从读取端读到了东西 ❷，就等待子进程终止，并以给定的消息发出一个错误。现在，只要启动子进程时出了任何错误，父进程都会抛出一个异常。我们用 `std::string` 那个接受起始指针和结束指针的构造函数来拷贝字符串数据，从而构造出传给 `error::send` 的参数。

既然我们已经把管道加入了代码，当前测试套件里的所有测试都应该能通过，因为 `sdb::process` 在启动失败时会正确地抛出异常。接下来，我们将测试附加（attach）和恢复（resume）函数。为此，我们需要一种向操作系统查询既有进程信息的方法。

### Linux 的 procfs

当我们测试 `sdb::process::launch` 时，我们想要确认：为我们尝试启动的程序，系统上确实创建了一个真实的进程。然而在测试附加（attach）时，进程已经存在；我们转而想确认自己确实已经附加到该程并且中止了它的执行。幸运的是，Linux 把做到这一点的方法作为 proc 文件系统（procfs）的一部分提供给了我们——它让我们通过文件来检视系统上正在运行的进程。

在编写一款能用的调试器的征途上，我们会多次遇到 procfs。最基础地讲，它是一个位于 `/proc` 的虚拟文件系统，呈现了关于系统上各种活动的海量信息宝藏，并以看起来像硬盘上普通文件的形式组织起来。就当前目标而言，我们感兴趣的是进程 stat 文件，它们位于 `/proc/<pid>/stat`，提供关于某个给定进程状态的高层信息，例如该进程正在运行的可执行文件名、其父进程的 PID、它已经运行的时间，以及——对我们最为重要的——当前进程的执行状态。

举个例子，下面是我写书时本机上的 init 进程的状态，可通过 `/proc/1/stat` 访问：

```text
1 (init) S 0 0 0 0 -1 4194560 3081 315 3 66 10 39 1 0 20 0 2 0 71 1224704
201 18446744073709551615 1 1 0 0 0 0 65536 2147090174 0 0 0 0 17 0 0 0 4
0 0 0 0 0 0 0 0 0 0
```

第一个值 `1` 是进程的 PID；第二个值 `(init)` 是可执行文件的名称，括在括号里；第三个值 `S` 是执行状态。我们关心的正是这第三项。在进程 stat 文件中，它可以取以下选项之一：

| 状态 | 含义 |
|---|---|
| `R` | 运行中（Running） |
| `S` | 在可中断等待中睡眠（Sleeping in an interruptible wait） |
| `D` | 在不可中断磁盘睡眠中等待（Waiting in uninterruptible disk sleep） |
| `Z` | 僵尸进程（Zombie） |
| `T` | 被信号停止；或在 Linux 2.6.33 之前为被追踪停止（trace stopped） |
| `t` | 追踪停止（tracing stop，从 Linux 2.6.33 起） |
| `W` | 分页（Paging，仅 Linux 2.6.0 之前） |
| `X` | 已死亡（Dead，从 Linux 2.6.0 起） |
| `x` | 已死亡（Dead，仅 Linux 2.6.33 至 3.13） |
| `K` | 唤醒杀死（Wakekill，仅 Linux 2.6.33 至 3.13） |
| `W` | 唤醒中（Waking，仅 Linux 2.6.33 至 3.13） |
| `P` | 已停放（Parked，仅 Linux 3.9 至 3.13） |

这份列表会随你使用的内核版本而有所不同。即便如此，可能的状态还是相当多（而且有些比喻混在一起——一个进程可以死亡、变成僵尸，或是正在唤醒，但也可能被「停放」）。我们关心的是 `t`，即追踪停止（tracing stop）。我们来写一个函数，在 `sdb/test/tests.cpp` 中取回这个状态：

```cpp
#include <fstream>

namespace {
    char get_process_status(pid_t pid) {
      ❶ std::ifstream stat("/proc/" + std::to_string(pid) + "/stat");
        std::string data;
      ❷ std::getline(stat, data);
      ❸ auto index_of_last_parenthesis = data.rfind(')');
      ❹ auto index_of_status_indicator = index_of_last_parenthesis + 2;
        return data[index_of_status_indicator];
    }
}
```

我们打开给定 PID 的 stat 文件 ❶，并读取它所包含的那一行数据 ❷。我们假设该文件一定存在，因为我们只会在「已知存在一个具有该 PID 的运行中进程」的情境下使用这个函数。要安全地拿到我们想要的状态指示符，一个简单的办法是：找到该行中最后一个右括号的索引 ❸，然后向右移动两个字符 ❹。

你或许会想，我们可以按空格切分这个文件，然后取第三项。然而，文件名里可能包含空格，所以这种做法会失败。你也不能去做括号配对，因为文件名里可能含有未匹配的括号。举个例子，如果用户把文件命名为 `pathological)`，那么 `/proc/<pid>/stat` 文件看起来就会像这样：

```text
11259 (pathological )) R 10381 11259 10381 34816 11260 4194304 191 0 0 0
241 404 0 0 20 0 1 0 9608606 3276800 250 18446744073709551615 93841231659008
93841231670534 140730348743840 0 0 0 0 0 0 0 0 0 17 6 0 0 0 0 0 93841231682592
93841231683604 93841253511168 140730348745569 140730348745586 140730348748775 0
```

注意那个空格和未匹配的括号。在编写系统工具时，我们必须操心这类事情；用户可是会乱来的。有了这个支撑函数，我们就可以测试附加（attach）函数了。

### 测试进程附加

像往常一样，我们在 `sdb/test/tests.cpp` 中实现附加（attach）函数的测试：

```cpp
TEST_CASE("process::attach success", "[process]") {
    auto pid = /* launch program without attaching */;
    auto proc = process::attach(pid);
    REQUIRE(get_process_status(pid) == 't');
}
```

我们可以写一个函数来启动某个测试程序而不附加到它。但是 `process::launch` 里已经有负责启动的代码了。更好的做法是让附加（attach）在 `process::launch` 中变成可选的，这样就能复用它。我们将给 `launch` 增加一个选项，用来决定要不要调试所启动的进程，并用对象里的一个新成员来记录这一点。在 `sdb/include/libsdb/process.hpp` 中做如下修改：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        static std::unique_ptr<process> launch(
            std::filesystem::path path, ❶ bool debug = true);
        --snip--

    private:
        process(pid_t pid, bool terminate_on_end, ❷ bool is_attached)
             : pid_(pid),
               terminate_on_end_(terminate_on_end),
               is_attached_(is_attached)
        {}

         --snip--
      ❸ bool is_attached_ = true;
    };
}
```

我们给 `sdb::process::launch` 增加了一个 `debug` 参数 ❶，调用者可以用它来指定是否附加到所启动的进程。我们还给私有构造函数增加了一个 `is_attached` 参数 ❷，以及一个 `is_attached_` 成员 ❸。现在 `sdb/src/process.cpp` 需要一些配套改动：

```cpp
std::unique_ptr<process> process::launch(
      std::filesystem::path path, ❶ bool debug) {
    --snip--

  ❷ if (debug and ptrace(PTRACE_TRACEME, 0, nullptr, nullptr) < 0) {
        exit_with_perror(channel, "Tracing failed");
    }
    --snip--

    std::unique_ptr<process> proc (
        new process(pid, /*terminate_on_end=*/true, ❸ debug));

  ❹ if (debug) {
        proc->wait_on_signal();
    }

    return proc;
}
```

我们更新了 `launch` 的签名 ❶，并为 `PTRACE_TRACEME` 调用加了保护，使其仅在调用者请求了调试时才运行 ❷。我们把新参数传给 `process` 的私有构造函数 ❸。最后，如果我们不启动追踪，就不应该在 `fork` 之后等待信号 ❹，因为进程在 `exec` 调用之后不会自动停止。我们也更新了 `process::attach` 中对私有构造函数的调用：

```cpp
std::unique_ptr<process> process::attach(pid_t pid) {
    --snip--
    std::unique_ptr<process> proc (
        new process(pid, /*terminate_on_end=*/false, ❶ /*attached=*/true));

    proc->wait_on_signal();

    return proc;
}
```

因为我们正在附加到一个进程，所以把 `process` 构造函数的 `is_attached` 参数设为 `true` ❶。

我们应当先检查一下，在 `~process` 里是否需要调用 `PTRACE_DETACH`，然后再执行：

```cpp
process::~process() {
    if (pid_ != 0) {
        int status;
     ❶ if (is_attached_) {
            if (state_ == process_state::running) {
                kill(pid_, SIGSTOP);
                waitpid(pid_, &status, 0);
            }
            ptrace(PTRACE_DETACH, pid_, nullptr, nullptr);
            kill(pid_, SIGCONT);
        }
        --snip--
    }
}
```

如果我们尚未附加，就不想执行脱离（detach）；因此我们先检查 `is_attached_` ❶。现在我们可以更新测试了：

```cpp
TEST_CASE("process::attach success", "[process]") {
    auto target = ❶ process::launch("targets/run_endlessly", false);
    auto proc = process::attach(target->pid());
    REQUIRE(get_process_status(target->pid()) == 't');
}
```

我们用对 `process::launch` 的调用替换掉原来的注释 ❶，并确保把 `false` 作为第二个参数传入，这样我们就不会附加到新进程上。

我们将写一个小程序，让它在不向控制台输出任何内容的前提下无限循环，并将其整合进测试构建里。你可以把它看作手工打造的 `yes`。新建一个名为 `sdb/test/targets` 的目录，并在其中创建一个名为 `run_endlessly.cpp` 的文件，内容如下：

```cpp
int main() {
    volatile int i;
    while (true) i = 42;
}
```

为什么不直接写 `while (true) {}`？空无限循环在技术上属于 C++17 中的未定义行为，而我们想避免遇到任何奇怪的问题，所以就向一个 `volatile` 变量写入，从而把自己留在已定义行为的安全范围内。

在 `sdb/test/targets` 内新建一个 `CMakeLists.txt`，用来创建一个测试可执行文件：

```cmake
add_executable(run_endlessly run_endlessly.cpp)
```

然后，在 `sdb/test/CMakeLists.txt` 中包含这个子目录：

```cmake
--snip--
add_subdirectory("targets")
```

这个测试应该能通过，让我们可以继续测试传入无效 PID 的情形：

```cpp
TEST_CASE("process::attach invalid PID", "[process]") {
    REQUIRE_THROWS_AS(process::attach(0), error);
}
```

附加到 PID 0 应当失败，从而让我们拿到一个异常，测试因此通过。

我们已经完成了 `process::attach` 的测试。接下来进入本章我们要测试的最后一个函数：`sdb::process::resume`。可以认为 `wait_on_signal` 已经测试过了，因为我们在大多数其他测试里都依赖了它。

### 测试进程恢复

为了评估进程恢复的代码，我们将测试「让有效进程和无效进程都继续（continue）」这两类情形。在每一类中，我们既测试由 sdb 启动的进程，也测试既有的进程。让我们从成功情形开始，代码写在 `sdb/test/tests.cpp` 中：

```cpp
TEST_CASE("process::resume success", "[process]") {
  ❶ {
        auto proc = process::launch("targets/run_endlessly");
        proc->resume();
        auto status = get_process_status(proc->pid());
      ❷ auto success = status == 'R' or status == 'S';
        REQUIRE(success);
    }

    {
      ❸ auto target = process::launch("targets/run_endlessly", false);
        auto proc = process::attach(target->pid());
        proc->resume();
        auto status = get_process_status(proc->pid());
        auto success = status == 'R' or status == 'S';
        REQUIRE(success);
    }
}
```

为了在同一个测试用例中复用变量名又避免冲突，我们创建代码块来限定它们的使用范围。先开启一个新代码块 ❶，启动 `run_endlessly` 程序，然后让它恢复（resume）。这个进程的状态应该是 `R`（运行中）或 `S`（睡眠中），前提是它正在等待操作系统调度 ❷。

我们还测试了这种情形：先启动进程，直到它已经在运行时才附加（attach）到它。唯一的区别在于，我们把 `false` 作为第二个参数传给 `process::launch` ❸，然后再用它的 PID 调用 `process::attach`。

为了测试「尝试继续（continue）一个已经终止的程序时会报错」，我们来写一个小程序，让它在 `sdb/test/targets/end_immediately.cpp` 中立即退出：

```cpp
int main() {}
```

连一句「Hello, world!」都没有。我们把这个程序加入 `sdb/test/target/CMakeLists.txt`：

```cmake
--snip--
add_executable(end_immediately end_immediately.cpp)
```

然后，我们就可以写出这些测试了：

```cpp
TEST_CASE("process::resume already terminated", "[process]") {
    auto proc = process::launch("targets/end_immediately");
    proc->resume();
    proc->wait_on_signal();
    REQUIRE_THROWS_AS(proc->resume(), error);
}
```

这个测试先启动进程，让它恢复（resume），然后用 `wait_on_signal` 等待它终止。在终止之后，我们确认调用 `resume` 会抛出一个异常。我们在这里没有测试附加（attach），因为等到我们调用 `process::attach` 时，进程可能已经执行完了。写完所有测试，本章也就到此结束。

### 小结

在本章中，你学到了如何使用管道在进程之间通信。你写了一个类型来管理管道的写入端和读取端，并用它为上章的进程启动代码实现了自动化测试。你还学到了如何从 Linux 的 procfs 中获取既有进程的信息。

在下一章中，你将在此基础上扩展你的调试器，使其具备读写 CPU 寄存器的能力。

### 自测题

1. 管道促成的是何种通信？
2. 管道的数据缓冲区默认大小是多少？
3. `pipe2` 函数提供了而 `pipe` 函数没有的什么功能？
4. Linux 文件系统的哪一部分可供读取，以获取系统上进程的信息？
5. 可以读取哪个具体文件来获取进程的高层信息，例如其执行状态和 PID？

（答案见附录）


## 第 5 章　寄存器

> 本章对应原书第 67–96 页。

> 寄存器
> 细小的碎片疾驰而过，
> 由闪电运载，
> 径直朝你而来。

寄存器为我们提供了一种绝佳的方式，去检查、戳弄、探查、操控、摆弄，总之就是随意把玩一个运行中进程的状态。在本章里，我们要给调试器加上读取和写入寄存器的能力。这将为更高级的技巧铺平道路，比如读取程序变量的值、在代码里单步执行，以及设置数据观察点。

### x64 寄存器

x64 架构的历史始于 16 位计算时代。多年来它不断积累各种功能，并且需要跟其中几乎全部保持向后兼容。正因如此，可用的寄存器集合非常庞大，其中有些还有多个名字，或者可以用多种大小来寻址。

本节中，我们会考察以下几组寄存器：通用寄存器、x87、MMX、SSE、SSE2、AVX、AVX-512，以及调试寄存器。

#### 通用寄存器

x64 架构有 16 个 64 位的通用寄存器（GPR），用来存放整数和指针、记录栈帧、以及传达处理器的状态。

系统所使用的应用程序二进制接口（ABI）决定了这些寄存器如何被使用。Linux 使用的是 System V ABI（SYSV ABI），它是一系列文档，描述了函数的调用约定、目标文件（ELF）的文件格式、动态链接的工作原理等等。它堪称二进制领域的圣经。

SYSV ABI 由一个基础文档（规定目标文件的总体格式）和针对具体架构的补充文档（描述那些系统的 ABI）组成。你可以在 OSDev.org 的 System V ABI 页面（https://wiki.osdev.org/System_V_ABI）找到这些文档的链接。SYSV ABI 定义了如下的 x64 通用寄存器：

| 寄存器 | 说明 |
|---|---|
| `rax` | 调用者保存的通用寄存器；用于存放返回值 |
| `rbx` | 被调用者保存的通用寄存器 |
| `rcx` | 用于向函数传递第四个参数 |
| `rdx` | 用于向函数传递第三个参数 |
| `rsp` | 栈指针 |
| `rbp` | 被调用者保存的通用寄存器；可选地用作指向栈帧顶端的指针 |
| `rsi` | 用于向函数传递第二个参数 |
| `rdi` | 用于向函数传递第一个参数 |
| `r8` | 用于向函数传递第五个参数 |
| `r9` | 用于向函数传递第六个参数 |
| `r10`–`r11` | 调用者保存的通用寄存器 |
| `r12`–`r15` | 被调用者保存的通用寄存器 |

调用者保存的寄存器可以在函数内部被安全地覆盖，而不会引发混乱。被调用者保存的寄存器如果被修改，就必须在函数开头保存、在函数结尾恢复。

你可以通过引用子寄存器名，以 32 位、16 位和 8 位模式访问这些寄存器。对于 a、b、c、d 这几个寄存器，你还可以访问其 16 位寄存器的高 8 位。这些寄存器的命名规则见 **表 5-1**。

**表 5-1：x64 寄存器命名规则**

| 位数 | 前 8 个的命名 | 后 8 个的命名 |
|---|---|---|
| 64 | `r` 前缀（例如 `rax`） | 原名（例如 `r8`） |
| 32 | `e` 前缀（例如 `eax`） | `d` 后缀（例如 `r8d`） |
| 16 | 原名（例如 `ax`） | `w` 后缀（例如 `r8w`） |
| 高 8 位 | 仅 `ah`、`bh`、`ch`、`dh` | 无 |
| 低 8 位 | 去掉 `x` 后缀、加 `l` 后缀（例如 `al`） | `b` 后缀（例如 `r8b`） |

此外，x64 还有名为 `es`、`cs`、`ss`、`ds`、`fs`、`gs` 的段寄存器。在大多数情况下，它们是 16 位模式下寻址方式的遗留物，不过编译器仍然会使用 `fs` 和 `gs` 寄存器来支持线程局部变量——也就是进程中每个线程各自拥有一份副本的变量。我们只能以 64 位寄存器的形式读写这些寄存器。

另外两个需要留意的 64 位寄存器是 `rip`（存放指令指针，即程序计数器）和 `rflags`（记录处理器状态的各类信息）。例如，代码可以检查它来判断某条算术指令是否溢出，或者某条逻辑比较指令返回的是真还是假。

#### 浮点与向量

除了通用寄存器，x64 还有浮点寄存器（FPR）和用于向量操作的寄存器，后者能在一个指令里对多份数据进行运算。

在早期版本里，x86 芯片不支持浮点运算。Intel 最初是用外部浮点单元（FPU）来添加这一能力的，其中第一个是 Intel 8087。自 1989 年 i486 发布以来，大多数 Intel 处理器都内置了 FPU，但你仍然会看到相关的指令和寄存器被称为 x87。它们包含 8 个 80 位的寄存器，名为 `st0` 到 `st7`。如今编译器在一般浮点运算中使用流式 SIMD 扩展（SSE）指令，而不是 x87 的指令和寄存器，但 x87 寄存器仍用于支持 `long double`，因为它们能比 SSE 提供更高的精度。

MMX 于 1997 年引入，用能够同时操作多份数据的指令扩展了 x86，这类指令恰如其分地被称为单指令多数据（SIMD）指令。MMX 使用 8 个 64 位寄存器，名为 `mm0` 到 `mm7`。不过，这些寄存器与 x87 寄存器映射到同一块内存，因此不能与 x87 浮点运算同时使用。

SSE 于 1999 年加入，提供了专属于自己的寄存器并支持 32 位浮点运算，从而改进了 MMX。这套指令新增了 8 个 128 位寄存器，名为 `xmm0` 到 `xmm7`。之后的 SSE2 又扩展了这套寄存器，新增了 `xmm8` 到 `xmm15`。

为了继续发展 SIMD 支持，高级向量扩展（AVX）和 AVX-512 扩展了 SSE 寄存器，新增了 `ymm` 和 `zmm` 寄存器。它们把已有的 `xmm` 寄存器集合先扩大到 256 字节，再扩大到 512 字节。虽然所有 x64 处理器都支持 SSE2，但你不能那么确定某块具体硬件一定支持 AVX 和 AVX-512。因此，为了避免额外的代码开销，我们不在 sdb 中支持它们。

#### 调试寄存器

调试寄存器支持硬件断点和数据观察点。我们会在第 9 章详细讨论它们。它们又给我们带来了 8 个需要操心的寄存器。

如果有人没在数的话：在我们的项目里，一共有 124 个寄存器需要以某种方式描述。不过别担心，我有些小技巧能让这件事变轻松。首先，我们来看看如何把寄存器的值传递给调试器。

### 与 ptrace 的交互

我们可以用几个 ptrace 请求来和寄存器打交道：

- `PTRACE_GETREGS` 与 `PTRACE_SETREGS`：用于一次性读取和写入所有通用寄存器
- `PTRACE_GETFPREGS` 与 `PTRACE_SETFPREGS`：用于读取和写入 x87、MMX 和 SSE 寄存器
- `PTRACE_PEEKUSER`：用于读取调试寄存器
- `PTRACE_POKEUSER`：用于写入调试寄存器，或写入单个通用寄存器

我们没法用 `PTRACE_POKEUSER` 来写入单个浮点寄存器。其中缘由有点复杂；我会在第 85 页的「写入」一节讨论。

`PTRACE_GETREGS` 和 `PTRACE_SETREGS` 通过 `<sys/user.h>` 头文件里定义的 `user_regs_struct` 结构来通信。它长这样：

```cpp
struct user_regs_struct
{
    unsigned long long int r15;
    unsigned long long int r14;
    unsigned long long int r13;
    unsigned long long int r12;
    unsigned long long int rbp;
    unsigned long long int rbx;
    unsigned long long int r11;
    unsigned long long int r10;
    unsigned long long int r9;
    unsigned long long int r8;
    unsigned long long int rax;
    unsigned long long int rcx;
    unsigned long long int rdx;
    unsigned long long int rsi;
    unsigned long long int rdi;
    unsigned long long int orig_rax;
    unsigned long long int rip;
    unsigned long long int cs;
    unsigned long long int eflags;
    unsigned long long int rsp;
    unsigned long long int ss;
    unsigned long long int fs_base;
    unsigned long long int gs_base;
    unsigned long long int ds;
    unsigned long long int es;
    unsigned long long int fs;
    unsigned long long int gs;
};
```

上述每个成员都存放单个 64 位寄存器的值。`PTRACE_GETFPREGS` 和 `PTRACE_SETFPREGS` 使用的是同一个头文件里的 `user_fpregs_struct`：

```cpp
struct user_fpregs_struct
{
    unsigned short int         cwd;
    unsigned short int         swd;
    unsigned short int         ftw;
    unsigned short int         fop;
    unsigned long long int     rip;
    unsigned long long int     rdp;
    unsigned int               mxcsr;
    unsigned int               mxcr_mask;
 ❶ unsigned int                st_space[32];
 ❷ unsigned int                xmm_space[64];
    unsigned int               padding[24];
};
```

`st_space` 变量 ❶ 存放 8 个 `st`/`mm` 寄存器，`xmm_space` ❷ 存放 16 个 `xmm` 寄存器，而 `padding` 未被使用。其余每个成员各自存放单个寄存器的值。`PTRACE_PEEKUSER` 和 `PTRACE_POKEUSER` 操作在 `user` 类型上，它包含了 `user_regs_struct` 和 `user_fpregs_struct` 两个结构的成员：

```cpp
struct user
{
 ❶ struct user_regs_struct        regs;
    int                           u_fpvalid;
 ❷ struct user_fpregs_struct      i387;
    unsigned long long int        u_tsize;
    unsigned long long int        u_dsize;
    unsigned long long int        u_ssize;
    unsigned long long int        start_code;
    unsigned long long int        start_stack;
    long long int                  signal;
    int                            reserved;
    union
    {
         struct user_regs_struct* u_ar0;
         unsigned long long int    __u_ar0_word;
    };
    union
    {
         struct user_fpregs_struct* u_fpstate;
         unsigned long long int    __u_fpstate_word;
    };
    unsigned long long int         magic;
    char                           u_comm [32];
 ❸ unsigned long long int         u_debugreg [8];
};
```

通用寄存器 ❶ 和浮点寄存器 ❷ 的成员位于结构顶部附近。其他大部分变量你无需操心，但注意这个类型底部 ❸ 处的 `u_debugreg` 字段；它存放调试寄存器。既然你已经理解了如何访问寄存器，就可以着手在调试器里建立一套描述它们的方式了。

### 描述寄存器

我们的代码应当捕获每个寄存器的若干特征：一个在代码里唯一标识它的枚举值；它的名字；SYSV ABI 给它分配的 DWARF 寄存器编号（等我们在第 19 章实现 DWARF 表达式时这会变得有用）；它的大小（以字节计）；它在 user 结构里的字节偏移量，这样我们才能对其读写；它的寄存器类别，比如 GPR 或 FPR；以及该值的一个默认类型。

我们会把这些细节描述在一个 `sdb::register_info` 类型里。然后，我们会用一个名为 `sdb::g_register_infos` 的全局数组来存放系统中每个寄存器的信息。在一个名为 `sdb/include/libsdb/register_info.hpp` 的新文件里，输入以下内容：

```cpp
#ifndef SDB_REGISTER_INFO_HPP
#define SDB_REGISTER_INFO_HPP

#include <cstdint>
#include <cstddef>
#include <string_view>
#include <sys/user.h>

namespace sdb {
 ❶ enum class register_id {
        // ?
    };

 ❷ enum class register_type {
        gpr, sub_gpr, fpr, dr
    };

 ❸ enum class register_format {
        uint, double_float, long_double, vector
    };

 ❹ struct register_info {
        register_id id;
        std::string_view name;
        std::int32_t dwarf_id;
        std::size_t size;
        std::size_t offset;
        register_type type;
        register_format format;
    };

 ❺ inline constexpr const register_info g_register_infos[] = {
        // ?
    };
}
#endif
```

`register_id` 类型会给系统里的每个寄存器各自一个唯一的枚举值 ❶。我暂时把它留空，因为我们马上就得在这里处理一些复杂之处。 `register_type` 枚举规定了给定寄存器是 GPR、GPR 的子寄存器（就像 `eax` 是 `rax` 的 32 位版本那样）、FPR 还是调试寄存器 ❷。接下来，`register_format` 枚举出解释一个寄存器的不同方式 ❸。`register_info` 类型收集了我们关于单个寄存器所需的全部信息 ❹。最后，`g_register_infos` 将是一个存放系统中每个寄存器信息的全局数组 ❺。`inline` 关键字让我们可以把这个数组定义在头文件里，从而能根据初始化列表自动推导出寄存器的数量。

这里有个问题。我们希望关于全部 124 个寄存器的数据出现在两个相互独立的地方：`register_id` 和 `g_register_infos`。让这么多数据保持同步会是一场噩梦，因为我们很容易犯下编译期无法发现、需要更多机制才能排查的错误。除非我们有足够的测试覆盖，否则这些问题会藏匿在黑暗中，在最出乎意料的时候击中生产环境。所幸，一种叫做 X-宏（X-Macros）的工具恰好能解决这类问题，而且不需要外部代码生成器。

#### X-宏

X-宏让我们能够维护相互独立的数据结构，这些结构的成员或操作依赖于同一份底层数据，且必须保持同步。其基本思路是创建一个文件，在其中定义数据并把每个元素包进一个宏里（有时称作 X，名字由此而来）。我们可以在名为 `data.inc` 的文件里这样定义关于我的猫的数据：

```cpp
X(marshmallow, ginger, 3)
X(milkshake, tortoiseshell, 3)
X(lexa, black, 6)
```

要使用这份数据，我们临时把 X 宏定义成我们想要的格式、然后包含这个文件。例如，我们可以用这些猫的数据为每个猫生成枚举值，并生成打印系统中所有已知猫名字的代码：

```cpp
 ❶ #define X(name, color, age) name,
   enum class cat {
    ❷ #include "data.inc"
   };
 ❸ #undef X

   void print_known_cats() {
       #define X(name, color, age)\
        ❹ fmt::print("{} the {} cat, age {}\n", #name, #color, age);
       #include "data.inc"
       #undef X
   }
```

要定义这个枚举，我们把 X 定义成 `name,`，而把其余参数留着不用 ❶。注意末尾的逗号，我们需要它来生成枚举值列表。（对于最后一个枚举值，带一个尾随逗号是合法的。）接着我们包含数据 ❷，它会用文件里的宏调用填满枚举块。在关闭枚举块之后，我们取消定义 X，以避免宏定义泄漏 ❸。

在 `print_known_cats` 内部，我们把 X 定义成格式化猫的各个属性并把它们打印到控制台 ❹。在宏参数前加 `#` 会把它们变成字符串。像之前一样，我们包含数据然后清理。这个宏会生成如下代码（去掉了格式，那是我自己加的）：

```cpp
enum class cat {
    marshmallow,
    milkshake,
    lexa,
};

void print_known_cats() {
    fmt::print("{} the {} cat, age {}\n", "marshmallow", "ginger", 3);
    fmt::print("{} the {} cat, age {}\n", "milkshake", "tortoiseshell", 3);
    fmt::print("{} the {} cat, age {}\n", "lexa", "black", 6);
}
```

它虽是基于宏的，但还挺灵巧。有了 X-宏，我们来定义自己的寄存器吧。

#### 寄存器表

我们要创建一个名为 `DEFINE_REGISTER` 的 X-宏，并给它一些参数来描述寄存器的名字、DWARF 编号、大小、偏移量、类型和格式。为此，创建一个 `sdb/include/libsdb/detail/registers.inc` 文件。我们把这个文件放在 `detail` 子目录里，因为公开头文件需要它，但用户不应直接包含它。文件开头加上防止被正常包含的守卫：

```cpp
#ifndef DEFINE_REGISTER
#error "This file is intended for textual inclusion with the\
DEFINE_REGISTER macro defined"
#endif
```

现在，在没有先定义 `DEFINE_REGISTER` 宏的情况下包含这个文件应该会触发一个编译错误。接下来，我们定义 GPR；为此要写几个辅助宏。首先，我们需要一种方法获取 GPR 在 user 结构里的偏移量。为此，我们可以使用 `offsetof` 宏：

```cpp
#define GPR_OFFSET(reg) (offsetof(user, regs) + offsetof(user_regs_struct, reg))
```

我们给 `GPR_OFFSET` 一个寄存器名。它先取 `regs` 成员在 `user` 结构里的偏移量，再加上该寄存器在 `user_regs_struct` 类型中的偏移量。接下来，我们做一个辅助宏来定义 64 位 GPR：

```cpp
#define DEFINE_GPR_64(name,dwarf_id) \
    DEFINE_REGISTER(name, dwarf_id, 8, GPR_OFFSET(name),\
     register_type::gpr, register_format::uint)
```

我们只给 `DEFINE_GPR_64` 一个寄存器名和一个 DWARF 寄存器编号；它替我们填好 `DEFINE_REGISTER`：把大小设为 8 字节（64 位）、算好偏移量、并指定寄存器类型和打印格式。类似地，我们为 32 位、16 位、8 位（高）和 8 位（低）子寄存器定义辅助宏：

```cpp
#define DEFINE_GPR_32(name,super) \
    DEFINE_REGISTER(name, -1, 4, GPR_OFFSET(super),\
     register_type::sub_gpr, register_format::uint)

#define DEFINE_GPR_16(name,super) \
    DEFINE_REGISTER(name, -1, 2, GPR_OFFSET(super),\
     register_type::sub_gpr, register_format::uint)

#define DEFINE_GPR_8H(name,super) \
 ❶ DEFINE_REGISTER(name, -1, 1, GPR_OFFSET(super) + 1,\
     register_type::sub_gpr, register_format::uint)

#define DEFINE_GPR_8L(name,super) \
    DEFINE_REGISTER(name, -1, 1, GPR_OFFSET(super),\
     register_type::sub_gpr, register_format::uint)
```

这些宏都接受子寄存器的名字，以及它所从属的寄存器（super）的名字。子寄存器没有 DWARF 编号，所以这一字段我们用占位值 -1。大多数情况下，我们直接用 super 寄存器的偏移量作为该寄存器的偏移量。这种做法是正确的，因为 x64 是小端序，所以寄存器的第一个字节总是存放在最低的地址。不过，对于高 8 位子寄存器，我们需要给这个值加 1 才能访问 super 寄存器的第二个字节 ❶。

有了这些辅助宏，我们就可以定义 64 位通用寄存器了：

```cpp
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
```

SYSV ABI 定义了这些寄存器的 DWARF 编号。我们还会为 `orig_rax` 定义一个，ptrace 提供它是为了获取一个 syscall 的编号。我们在第 10 章会用到这个值。它没有 DWARF 编号，所以填 -1：

```cpp
DEFINE_GPR_64(orig_rax, -1),
```

接下来，我们以类似方式定义子寄存器：

```cpp
DEFINE_GPR_32(eax, rax), DEFINE_GPR_32(edx, rdx),
DEFINE_GPR_32(ecx, rcx), DEFINE_GPR_32(ebx, rbx),
DEFINE_GPR_32(esi, rsi), DEFINE_GPR_32(edi, rdi),
DEFINE_GPR_32(ebp, rbp), DEFINE_GPR_32(esp, rsp),
DEFINE_GPR_32(r8d, r8), DEFINE_GPR_32(r9d, r9),
DEFINE_GPR_32(r10d, r10), DEFINE_GPR_32(r11d, r11),
DEFINE_GPR_32(r12d, r12), DEFINE_GPR_32(r13d, r13),
DEFINE_GPR_32(r14d, r14), DEFINE_GPR_32(r15d, r15),

DEFINE_GPR_16(ax, rax), DEFINE_GPR_16(dx, rdx),
DEFINE_GPR_16(cx, rcx), DEFINE_GPR_16(bx, rbx),
DEFINE_GPR_16(si, rsi), DEFINE_GPR_16(di, rdi),
DEFINE_GPR_16(bp, rbp), DEFINE_GPR_16(sp, rsp),
DEFINE_GPR_16(r8w, r8), DEFINE_GPR_16(r9w, r9),
DEFINE_GPR_16(r10w, r10), DEFINE_GPR_16(r11w, r11),
DEFINE_GPR_16(r12w, r12), DEFINE_GPR_16(r13w, r13),
DEFINE_GPR_16(r14w, r14), DEFINE_GPR_16(r15w, r15),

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
```

这看上去要写不少代码，但想想我们靠这些宏辅助和 X-宏省下了多少工作量。你可以试着对你的代码跑一遍预处理器，亲眼看看它吐给你的那堵文字墙（然后庆幸自己不用亲手把它们全敲出来）。

接下来是 FPR。它们大小不一，所以除了一个偏移量辅助宏，我们还要写一个大小辅助宏：

```cpp
#define FPR_OFFSET(reg) (offsetof(user, i387) + offsetof(user_fpregs_struct, reg))
#define FPR_SIZE(reg) (sizeof(user_fpregs_struct::reg))
```

这些宏查找给定寄存器在 user 结构的 `i387` 成员中的偏移量和大小。现在我们创建一个辅助宏来定义 x87 的控制和状态寄存器：

```cpp
#define DEFINE_FPR(name,dwarf_id,user_name) \
    DEFINE_REGISTER(name, dwarf_id, FPR_SIZE(user_name), FPR_OFFSET(user_name),\
     register_type::fpr, register_format::uint)
```

这个宏和 GPR 的非常相似，但它用上了我们之前定义的 FPR 专用宏，并把寄存器类型设为 `register_type::fpr`。把 `uint` 用作浮点寄存器的格式可能显得奇怪，但请记住，这些寄存器里实际装的并不是浮点数，而是控制和状态值。

接下来，我们为 `st`、`mm` 和 `xmm` 寄存器创建一些辅助宏：

```cpp
#define DEFINE_FP_ST(number) \
 ❶ DEFINE_REGISTER(st ## number, (33 + number), 16,\
      (FPR_OFFSET(st_space) + number*16), register_type::fpr,\
      register_format::long_double)

#define DEFINE_FP_MM(number) \
    DEFINE_REGISTER(mm ## number, (41 + number), 8,\
      (FPR_OFFSET(st_space) + ❷ number*16), register_type::fpr,\
      register_format::vector)

#define DEFINE_FP_XMM(number) \
    DEFINE_REGISTER(xmm ## number, (17 + number), 16,\
      (FPR_OFFSET(xmm_space) + number*16), register_type::fpr,\
      register_format::vector)
```

同样，那些 DWARF 编号来自 SYSV ABI。`st`、`mm`、`xmm` 这些连续寄存器的寄存器编号也是连续的，所以我们就用寄存器编号加上最低那个寄存器的 DWARF 编号算出来。注意，虽然 `st` 寄存器在硬件上是 10 字节宽，但在 `user_fpregs_struct` 类型里它们被存成 16 字节的值，所以大小我们给 16 ❶。类似地，虽然 `mm` 寄存器是 8 字节宽，但它们在 `user_fpregs_struct` 里还有额外的 8 字节填充，所以偏移量要乘 16 而不是 8 ❷。现在我们可以定义这些寄存器本身了：

```cpp
DEFINE_FPR(fcw, 65, cwd),
DEFINE_FPR(fsw, 66, swd),
DEFINE_FPR(ftw, -1, ftw),
DEFINE_FPR(fop, -1, fop),
DEFINE_FPR(frip, -1, rip),
DEFINE_FPR(frdp, -1, rdp),
DEFINE_FPR(mxcsr, 64, mxcsr),
DEFINE_FPR(mxcsrmask, -1, mxcr_mask),

DEFINE_FP_ST(0), DEFINE_FP_ST(1), DEFINE_FP_ST(2), DEFINE_FP_ST(3),
DEFINE_FP_ST(4), DEFINE_FP_ST(5), DEFINE_FP_ST(6), DEFINE_FP_ST(7),

DEFINE_FP_MM(0), DEFINE_FP_MM(1), DEFINE_FP_MM(2), DEFINE_FP_MM(3),
DEFINE_FP_MM(4), DEFINE_FP_MM(5), DEFINE_FP_MM(6), DEFINE_FP_MM(7),

DEFINE_FP_XMM(0), DEFINE_FP_XMM(1), DEFINE_FP_XMM(2), DEFINE_FP_XMM(3),
DEFINE_FP_XMM(4), DEFINE_FP_XMM(5), DEFINE_FP_XMM(6), DEFINE_FP_XMM(7),
DEFINE_FP_XMM(8), DEFINE_FP_XMM(9), DEFINE_FP_XMM(10), DEFINE_FP_XMM(11),
DEFINE_FP_XMM(12), DEFINE_FP_XMM(13), DEFINE_FP_XMM(14), DEFINE_FP_XMM(15),
```

最后，我们定义调试寄存器：

```cpp
#define DR_OFFSET(number) (offsetof(user, u_debugreg) + number * 8)
#define DEFINE_DR(number)\
    DEFINE_REGISTER(dr ## number, -1, 8, DR_OFFSET(number),\
     register_type::dr, register_format::uint)

DEFINE_DR(0), DEFINE_DR(1), DEFINE_DR(2), DEFINE_DR(3),
DEFINE_DR(4), DEFINE_DR(5), DEFINE_DR(6), DEFINE_DR(7)
```

我们已经定义了全部 124 个寄存器，外加那个假的 `orig_rax` 寄存器。现在可以把这份数据插进 `sdb/include/libsdb/register_info.hpp` 了：

```cpp
namespace sdb {
 ❶ enum class register_id {
        #define DEFINE_REGISTER(name,dwarf_id,size,offset,type,format) name
        #include <libsdb/detail/registers.inc>
        #undef DEFINE_REGISTER
    };

    --snip--

 ❷ inline constexpr const register_info g_register_infos[] = {
        #define DEFINE_REGISTER(name,dwarf_id,size,offset,type,format) \
            { register_id::name, #name, dwarf_id, size, offset, type, format }
        #include <libsdb/detail/registers.inc>
        #undef DEFINE_REGISTER
    };
}
```

首先，我们仅用寄存器的名字定义 `register_id` 枚举 ❶。之后，我们定义 `g_register_infos` 数组，把每个元素作为一个按正确顺序排好的初始化列表提供 ❷。我们不需要尾随逗号，因为我们在 `registers.inc` 里已经把所有宏调用之间都写上了逗号。

### 寄存器交互

既然已经定义了寄存器，我们必须写出能读取寄存器数据、并向其写入数据的代码。先从创建一些辅助函数开始，让我们能通过名字、DWARF 编号或寄存器 ID 来查找寄存器。对 `sdb/include/libsdb/register_info.hpp` 做如下修改：

```cpp
#include <algorithm>
#include <libsdb/error.hpp>

namespace sdb {
    template <class F>
    const register_info& register_info_by(F f) { ❶
        auto it = std::find_if( ❷
            std::begin(g_register_infos),
            std::end(g_register_infos), f);

         if (it == std::end(g_register_infos)) ❸
             error::send("Can't find register info");

        return *it;
    }
    inline const register_info& register_info_by_id(register_id id) { ❹
        return register_info_by([id](auto& i) { return i.id == id; });
    }
    inline const register_info& register_info_by_name(std::string_view name) {
        return register_info_by([name](auto& i) { return i.name == name; });
    }
    inline const register_info& register_info_by_dwarf(std::int32_t dwarf_id) {
        return register_info_by([dwarf_id](auto& i) { return i.dwarf_id == dwarf_id; });
    }
}
```

我们写了一个 `register_info_by` 辅助函数 ❶，它接受一个比较函数，并用它找出某个特定的寄存器信息条目。我们用 `std::find_if` 来定位满足所提供函数的寄存器信息 ❷；如果不存在，我们就抛出一个错误 ❸。

利用这个辅助函数，我们定义了三个函数，分别按 ID、名字或 DWARF 编号查找寄存器信息条目。它们都委托给 `register_info_by`，向它提供相应的谓词。注意这里 `inline` 关键字的重要性 ❹。这个关键字允许多个函数定义同时存在；链接器会抛弃其中多余的定义、只留一个。因此，我们可以把函数定义在头文件里，而不是定义在实现文件里。

既然我们已经捕获了系统中寄存器的信息，就可以创建一个类型来表示某个给定进程里寄存器的状态。我们简单称之为 `sdb::registers`。创建一个名为 `sdb/include/libsdb/registers.hpp` 的新文件，内容如下：

```cpp
#ifndef SDB_REGISTERS_HPP
#define SDB_REGISTERS_HPP

#include <sys/user.h>
#include <libsdb/register_info.hpp>

namespace sdb {
    class process;
    class registers {
    public:
     ❶ registers() = delete;
        registers(const registers&) = delete;

        registers& operator=(const registers&) = delete;

     ❷ using value = /*?*/;
        value read(const register_info& info) const;
        void write(const register_info& info, value val);

    private:
     ❸ friend process;
        registers(process& proc) : proc_(&proc) {}

     ❹ user data_;
        process* proc_;
    };
}

#endif
```

`sdb::registers` 实例应当是唯一的，所以我们禁用了默认构造和拷贝 ❶。我们声明了在某个尚未确定的 `value` 类型上操作的 `read` 和 `write` 函数 ❷。只有 `sdb::process` 才应该能构造一个 `sdb::registers` 对象，所以我们把它声明为友元 ❸。我们还持有一个指回父 `sdb::process` 的指针，这样就能请它帮我们读内存。`data_` 成员 ❹ 使用了 `<sys/user.h>` 头文件里的 `user` 结构，我们要把寄存器值存放在这里。

我们还得想清楚用什么类型来表示寄存器值。这里有几种选择：

- 用一坨内存，比如 `std::byte[16]`。
- 写一个 `register_value` 类型，优雅地处理我们可能在寄存器里表示的所有各种类型。
- 用 `std::variant`。

第一个选项太笨重，第二个选项需要大量代码，所以我们选择使用 `std::variant`——它是一个带标签的联合体（discriminated union），意思是它持有某一组指定类型中的一个，同时携带当前所存类型的信息。例如，一个 `std::variant<bool,int,std::string>` 变量在任意时刻要么持有一个 `bool`、要么持有一个 `int`、要么持有一个 `std::string`。我们想要表示以下类型：

- 8、16、32、64 位的有符号和无符号整数
- `float`、`double` 和 `long double`
- `std::array<std::byte, 8>` 和 `std::array<std::byte, 16>`（为了简洁，我们给它们起别名 `byte64` 和 `byte128`）

`std::array` 类型是对 C 风格数组的封装，行为上更少意外。例如，C 风格数组很容易退化成指向其首元素的指针，有时会导致不想要的行为。创建一个名为 `sdb/include/libsdb/types.hpp` 的新文件，把那些 `byte64` 和 `byte128` 别名填进去：

```cpp
#ifndef SDB_TYPES_HPP
#define SDB_TYPES_HPP

#include <array>
#include <cstddef>

namespace sdb {
    using byte64 = std::array<std::byte, 8>;
    using byte128 = std::array<std::byte, 16>;
}

#endif
```

然后，把所有这些类型接进 `registers::value`：

```cpp
#include <variant>
#include <libsdb/types.hpp>

namespace sdb {
    class registers {
    public:
        --snip--
        using value = std::variant<
            std::uint8_t, std::uint16_t, std::uint32_t, std::uint64_t,
            std::int8_t, std::int16_t, std::int32_t, std::int64_t,
            float, double, long double,
            byte64, byte128>;
        --snip--
    };
}
```

我们还会加几个便利函数，用于 API 里 `read` 和 `write` 的主要用途，即用 ID 以特定类型取回寄存器值、以及给定 ID 写入寄存器：

```cpp
namespace sdb {
    class registers {
    public:
        --snip--
        template <class T>
     ❶ T read_by_id_as(register_id id) const {
            return std::get<T>(read(register_info_by_id(id)));
        }
     ❷ void write_by_id(register_id id, value val) {
            write(register_info_by_id(id), val);
        }

    };
}
```

读取时，我们先取出与给定 ID 匹配的寄存器信息，再调用 `std::get` 从返回的 `std::variant` 中取出给定类型 ❶。这样我们就能写出像 `my_registers.read_by_id_as<std::uint64_t>(register_id::rax)` 这样的代码，把 `rax` 的内容当作 `std::uint64_t` 读出来。写更简单：我们只需从 ID 取出相关寄存器信息，然后委托给 `write` ❷。

现在我们可以写 `read` 和 `write` 函数了。我们假设父 `sdb::process` 会在被调试进程（inferior）停住时把所有寄存器读进 `data_` 成员（我们要在这两个函数写完之后再实现这种批量读寄存器）。先从 `read` 开始。

#### 读取

要处理读取寄存器数据，请回想一下：`sdb::register_info` 的 `offset` 成员告诉我们，该寄存器数据在 user 结构里的字节偏移量。于是，我们遵循如下算法：首先，取得一个指向 `data_` 原始字节的指针；接着，通过加上偏移量算出行寄存器数据所在的字节；最后，把这些字节转换成由 `size` 和 `format` 字段指定的类型。

要取得一个对象的原始字节，我们可以用 `reinterpret_cast<std::byte*>(&object)`；要把那些字节转换成一个某种类型的对象，我们可以用 `memcpy`。我们在一个名为 `sdb/include/libsdb/bit.hpp` 的新文件里为这些任务做几个辅助函数，这样就能调用 `from_bytes<some_type>(bytes)` 和 `as_bytes(object)`：

```cpp
#ifndef SDB_BIT_HPP
#define SDB_BIT_HPP

#include <cstring>

namespace sdb {
    template <class To>
    To from_bytes(const std::byte* bytes) {
        To ret;
        std::memcpy(&ret, bytes, sizeof(To));
        return ret;
    }

 ❶ template <class From>
    std::byte* as_bytes(From& from) {
        return reinterpret_cast<std::byte*>(&from);
    }

 ❷ template <class From>
    const std::byte* as_bytes(const From& from) {
        return reinterpret_cast<const std::byte*>(&from);
    }
}

#endif
```

`from_bytes` 函数把一个类型作为模板参数，再接受一些字节。它构造一个给定类型的对象，把给定字节的内存复制到新对象里，然后返回它。

`as_bytes` 函数只是把它的参数强制转换成一个指向 `std::byte` 的指针。虽然这是个模板，但调用时我们不需要显式提供模板参数，因为类型可以从我们传入的对象推导出来。我们提供了这个函数的两个重载：一个用于 const ❷，一个用于非 const ❶ 参数。

我们再给转换成 `byte64` 和 `byte128` 加几个便利辅助函数：

```cpp
#include <libsdb/types.hpp>

namespace sdb {
    template <class From>
    byte128 to_byte128(From src) {
     ❶ byte128 ret{};
     ❷ std::memcpy(&ret, &src, sizeof(From));
        return ret;
    }

    template <class From>
    byte64 to_byte64(From src) {
        byte64 ret{};
        std::memcpy(&ret, &src, sizeof(From));
        return ret;
    }
}
```

这些和 `from_bytes` 类似，但有几点不同。`ret` 定义里的 `{}` ❶ 很重要，因为它把所有元素初始化为 0，而不是留作未初始化。我们会在别处依赖这一行为。我们也只复制到 `From` 的大小 ❷，这样就能把小于 128 或 64 字节的类型转换到这些数组，其余字节保持为 0。

有了这些辅助函数，我们就可以在一个名为 `sdb/src/registers.cpp` 的新文件里实现 `read`：

```cpp
#include <libsdb/registers.hpp>
#include <libsdb/bit.hpp>

sdb::registers::value sdb::registers::read(const register_info& info) const {
 ❶ auto bytes = as_bytes(data_);

    if (info.format == register_format::uint) {
        switch (info.size) {
        case 1: return from_bytes<std::uint8_t>(bytes + info.offset);
        case 2: return from_bytes<std::uint16_t>(bytes + info.offset);
        case 4: return from_bytes<std::uint32_t>(bytes + info.offset);
        case 8: return from_bytes<std::uint64_t>(bytes + info.offset);
        default: sdb::error::send("Unexpected register size");
        }
    }
    else if (info.format == register_format::double_float) {
        return from_bytes<double>(bytes + info.offset);
    }
    else if (info.format == register_format::long_double) {
        return from_bytes<long double>(bytes + info.offset);
    }
    else if (info.format == register_format::vector and info.size == 8) {
        return from_bytes<byte64>(bytes + info.offset);
    }
    else {
        return from_bytes<byte128>(bytes + info.offset);
    }
}
```

我们先取得指向寄存器数据原始字节的指针 ❶。`register_info` 对象有一个 `offset` 成员，它会告诉我们在这一堆字节里哪里能找到我们要的数据。然后我们检查给定寄存器的格式和大小，并用存好的偏移量以正确的格式取回正确的数据。

把 `registers.cpp` 加进 `sdb/src/CMakeLists.txt`：

```cpp
add_library(libsdb ... registers.cpp)
```

我们来看写入。

#### 写入

写入寄存器比读取稍微复杂一些，所以我们一步一步来。我们可以和读取一样的方式开头，先取得 `data_` 的原始字节：

```cpp
#include <iostream>
#include <libsdb/process.hpp>

void sdb::registers::write(const register_info& info, value val) {
    auto bytes = as_bytes(data_);
```

现在，我们要把用户传入的值复制进 `bytes + info.offset`。本可以给 `val` 的每个可能类型写一堆 `if...then...else` 块去调用 `std::get_if`，但那样会很快就变得非常无聊。

相反，我们可以用 `std::visit`，它接受一个函数和一个 `std::variant`，并用 `std::variant` 中存着的值来调用给定函数。重要的是，它会保留当前所存值的类型——所以如果我们传给 `std::visit` 一个泛型 lambda，那么当存着的是 `double` 时，lambda 就会拿到一个 `double`；当存着的是 `std::uint16_t` 时，就拿到一个 `std::uint16_t`，依此类推。我们来试一下：

```cpp
    --snip--
    std::visit([&](auto& v) {
     ❶ if (sizeof(v) == info.size) {
            auto val_bytes = as_bytes(v);
         ❷ std::copy(val_bytes, val_bytes + sizeof(v),
                bytes + info.offset);
        }
        else {
            std::cerr << "sdb::register::write called with "
                "mismatched register and value sizes";
            std::terminate();
        }
    }, val);
```

我们用一个泛型 lambda 和 `std::variant` 调用 `std::visit`。（关于 lambda 的更多信息见下框。）`std::visit` 函数会把 `val` 中当前所存的值传给 lambda、并保留其类型，`sizeof(v)` 会给出这个类型的大小。我们把这个大小与 `info.size` 比较，确保用户传入的是大小正确的对象 ❶。然后我们取得所存值的字节，把它们复制进我们创建的寄存器值结构中正确的位置 ❷。

> **LAMBDAS（lambda 表达式）**
>
> lambda 是 C++11 的一个特性，提供了一种用紧凑语法写小函数的方式。这些函数还能从外围作用域捕获变量，使之成为编写小程序比较函数的有力手段。我们来拆解一下刚才写的这个 lambda：
>
> ```cpp
> [&] (auto& v) { ... }
> ```
>
> `[&]` 是捕获说明符。它表示，如果我们用了外围作用域里的任何变量（本例中是 `info` 和 `bytes`），就应该按引用而不是按值捕获它们。我们也可以显式地写成 `[&info,&bytes]` 按引用捕获这些变量，或用 `[=]` 或 `[info,bytes]` 按值捕获。
>
> `(auto& v)` 是 lambda 的参数。lambda 参数大多和普通函数的参数一样。不过，从 C++14 起，我们还可以写 `auto`，从函数的参数推导出参数类型。参数列表里带 `auto` 的 lambda 被称为泛型 lambda。
>
> 最后是函数体，它和普通函数体一样运作。注意我们不必为 lambda 指定返回类型。lambda 的返回类型默认为 `auto`，因此从函数体里的 `return` 语句推导出来。我们本可以用 `[=](auto& v) -> void { ... }` 给这个 lambda 显式指定 `void` 返回类型。
>
> 更多细节请见 Scott Meyers 的《Effective Modern C++》（O'Reilly, 2014）第 6 章，或这个 Stack Overflow 问题：https://stackoverflow.com/questions/7627098/what-is-a-lambda-expression-in-c11。

这段代码更新了我们自己的记录，但我们还需要告诉操作系统：我们想对被调试进程的寄存器做什么改动。所幸，ptrace 提供了一块和用户区（user area）格式相同的内存，叫做用户区，我们可以写入它来更新单个寄存器值。之后，我们会给 `sdb::process` 加一个 `write_user_area` 函数来暴露这个功能，但现在，我们先假设它存在，且允许我们提供一个要写入的偏移量和一个要写进那里的值：

```cpp
void sdb::registers::write(const register_info& info, value val) {
    --snip--

    proc_->write_user_area(info.offset,
        from_bytes<std::uint64_t>(bytes + info.offset));
}
```

我们调用 `write_user_area`，传入寄存器值的偏移量和我们刚刚写进自己 user 结构里的数据。（如果你发现这段代码与寄存器大小有关的一些问题，很好；我们会在下一节修复它们。）

现在，我们在 `sdb/include/libsdb/process.hpp` 里扩展 `sdb::process`，加一个新的 `registers_` 成员、取回寄存器的函数、`write_user_area` 函数，以及一个在进程停住时调用、用于读取所有寄存器的私有成员：

```cpp
#include <libsdb/registers.hpp>

namespace sdb {
    class process {
    public:
        --snip--
     ❶ registers& get_registers() { return *registers_; }
        const registers& get_registers() const { return *registers_; }

     ❷ void write_user_area(std::size_t offset, std::uint64_t data);

    private:
        process(pid_t pid, bool terminate_on_end, bool is_attached)
             : pid_(pid), terminate_on_end_(terminate_on_end),
             is_attached_(is_attached), ❸ registers_(new registers(*this))
          {}

          void read_all_registers();

          --snip--
       ❹ std::unique_ptr<registers> registers_;
    };
}
```

我们加了一个 `registers_` 成员 ❹，确保把它做成指向新 `registers` 类型的 `std::unique_ptr`。我们为这个成员写了 const 和非 const 的 getter 函数 ❶，并声明了 `write_user_area` ❷。我们在构造函数里初始化这个新成员 ❸，并加了一个 `read_all_registers` 成员，我们会在进程停住时用它来填充 `registers_`。

我们会在 `sdb::process` 内部使用 `get_registers()`，而不是直接读 `registers_` 成员，因为等我们到第 18 章实现多线程支持时，这样重构起来会更容易。

现在我们可以用 ptrace 在 `sdb/src/process.cpp` 里实现 `read_all_registers` 和 `write_user_area`：

```cpp
void sdb::process::read_all_registers() {
    if (ptrace(PTRACE_GETREGS, pid_, nullptr, &get_registers().data_.regs) < 0) {
        error::send_errno("Could not read GPR registers");
    }
    if (ptrace(PTRACE_GETFPREGS, pid_, nullptr, &get_registers().data_.i387) < 0) {
        error::send_errno("Could not read FPR registers");
    }
    for (int i = 0; i < 8; ++i) {
        // Read debug registers
    }
}

void sdb::process::write_user_area(std::size_t offset, std::uint64_t data) {
    if (ptrace(PTRACE_POKEUSER, pid_, offset, data) < 0) {
        error::send_errno("Could not write to user area");
    }
}
```

在 `read_all_registers` 里，我们用 `PTRACE_GETREGS` 读 GPR，用 `PTRACE_GETFPREGS` 读 FPR。在 `write_user_area` 里，我们调用 `PTRACE_POKEUSER`，把给定数据写到给定偏移量处的用户区。

读取调试寄存器稍微复杂一些，所以我把这个功能在上一段代码里留作注释。我们现在把它填上。为此，我们需要对每个调试寄存器各调用一次 `PTRACE_PEEKUSER`：

```cpp
--snip--
for (int i = 0; i < 8; ++i) {
    auto id = static_cast<int>(register_id::dr0) + i; ❶
    auto info = register_info_by_id(static_cast<register_id>(id)); ❷

   errno = 0;
   std::int64_t data = ptrace(PTRACE_PEEKUSER, pid_, info.offset, nullptr); ❸
   if (errno != 0) error::send_errno("Could not read debug register");

    get_registers().data_.u_debugreg[i] = data; ❹
}
--snip--
```

遍历作用域枚举（scoped enum）的值有点笨拙，但我们可以通过把它们和整数互相转换来做到。我们给第 i 个调试寄存器的 ID 加上第 0 个调试寄存器的整数表示，从而得到它的 ID ❶。然后我们再把算出的 ID 转换回 `register_id`、并调用 `register_info_by_id`，从而取出该寄存器的 `register_info` ❷。既然拿到了想要的寄存器信息，我们就调用 `PTRACE_PEEKUSER`，从正确的偏移量读数据 ❸。`PTRACE_PEEKUSER` 请求是通过设置 `errno` 来报告错误的，而不是用返回值。最后，我们把取回的数据写进 `registers_` 成员里正确的位置 ❹。

要把这段代码串起来，我们可以在 `wait_on_signal` 里调用 `read_all_registers`。像这样更新已有的 `wait_on_signal` 函数：

```cpp
sdb::stop_reason sdb::process::wait_on_signal() {
    int wait_status;
    int options = 0;
    if (waitpid(pid_, &wait_status, options) < 0) {
        error::send_errno("waitpid failed");
    }
    stop_reason reason(wait_status);
    state_ = reason.reason;

 ❶ if (is_attached_ and state_ == process_state::stopped) {
        read_all_registers();
    }

    return reason;
}
```

在设置 `state_` 之后，只要我们附加在这个进程上、且它已停止，我们就读取所有寄存器 ❶。

这涵盖了实现的大部分内容，但我们还得把一些细节敲定。

#### 排错

如果你把玩一下刚写的代码，可能会注意到我们的 `write` 函数有三个问题：

- `write_user_area` 函数对 `ah`、`bh`、`ch`、`dh` 寄存器抛出异常。
- `write_user_area` 函数对 x87 寄存器抛出异常。
- 用户没法传入比寄存器数据更小的类型（例如，用一个 `std::uint32_t` 去写 64 位寄存器）。

第一个问题出现，是因为 `PTRACE_PEEKUSER` 和 `PTRACE_POKEUSER` 要求地址按 8 字节对齐，也就是说它们应当能被 8 整除、没有余数。高 8 位寄存器相对 super 寄存器偏移了 1 字节，所以它们没有对齐。把地址这样对齐的一个快捷办法是对它们做按位与 `~0b111`。这会把地址里最低的 3 位设为 0，强制它变成 8 字节对齐。按如下方式修改 `sdb/src/registers.cpp` 里 `write` 函数的最后一处调用：

```cpp
void sdb::registers::write(const register_info& info, value val) {
    --snip--

    auto aligned_offset = info.offset & ~0b111;
    proc_->write_user_area(aligned_offset,
        from_bytes<std::uint64_t>(bytes + aligned_offset));
}
```

第二个问题出现，是因为 `PTRACE_POKEUSER` 和 `PTRACE_PEEKUSER` 在 x64 上根本不支持对 x87 区域的读写。这一行为在任何地方都没有文档记载，但很可能是因为这个结构里很多寄存器都小于 64 位，于是读写一次可能覆盖不止一个寄存器。我们会在第 10 章看到 Linux 内核里导致这一行为的实际代码。我们可以通过一次性写入和读取所有 x87 寄存器来处理这个问题。我们来给 `sdb/include/libsdb/process.hpp` 加上这样一个函数，再加上一个一次性写入所有 GPR 的函数——因为我们之后在求值函数调用之后恢复寄存器时会需要这个能力：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        void write_fprs(const user_fpregs_struct& fprs);
        void write_gprs(const user_regs_struct& gprs);

         --snip--
    };
}
```

在 `sdb/src/process.cpp` 里定义这些函数：

```cpp
void sdb::process::write_fprs(const user_fpregs_struct& fprs) {
    if (ptrace(PTRACE_SETFPREGS, pid_, nullptr, &fprs) < 0) {
        error::send_errno("Could not write floating point registers");
    }
}

void sdb::process::write_gprs(const user_regs_struct& gprs) {
    if (ptrace(PTRACE_SETREGS, pid_, nullptr, &gprs) < 0) {
        error::send_errno("Could not write general purpose registers");
    }
}
```

在 `write_fprs` 里，我们用 `PTRACE_SETFPREGS` 请求写入所有 FPR。在 `write_gprs` 里，我们则用 `PTRACE_SETREGS`。

然后，与其只在 `sdb::registers::write` 里写用户区，我们要根据寄存器是不是 FPR 来改变行为。再次修改 `sdb/src/registers.cpp` 里 `write` 函数的结尾：

```cpp
void sdb::registers::write(const register_info& info, value val) {
    --snip--

    if (info.type == register_type::fpr) {
        proc_->write_fprs(data_.i387);
    }
    else {
        auto aligned_offset = info.offset & ~0b111;
        proc_->write_user_area(aligned_offset,
            from_bytes<std::uint64_t>(bytes + aligned_offset));
    }
}
```

如果寄存器是 FPR，我们就一次性写入所有 FPR。否则，我们就写入单个 GPR 或调试寄存器值。

最后一个问题——没法传入比我们要写入的寄存器更小的值——有点微妙。我们不能只是把较小类型的字节写进较大类型的低字节。这对无符号整数有效，但对有符号整数或浮点数不行。要明白原因，请看 **表 5-2**，它展示了若干不同类型值的字节表示。

**表 5-2：按类型的字节表示**

| 类型 | 值 | 32 位表示 | 64 位表示 |
|---|---|---|---|
| 无符号整数 | `0x42` | `0x42000000` | `0x42000000 0x00000000` |
| 有符号整数 | `-0x42` | `0xbeffffff` | `0xbeffffff 0xffffffff` |
| 浮点数 | `42.42` | `0x14ae2942` | `0xf6285c8f 0xc2354540` |

对于无符号整数，我们可以把 32 位 int 写进 64 位寄存器，只需把那 32 位复制过去、并把寄存器其余部分写成 0。这种做法叫做零扩展（zero extension）。较小的无符号整数和它们较大的对应物有相同的位表示，这是系统往往采用小端序而不是大端序的原因之一。但对于有符号整数，我们需要根据它是正还是负，决定写 0 还是写 1。这叫做符号扩展（sign extension）。

最明显的编码有符号整数的办法，是用一位表示符号：0 表示正、1 表示负。不过这套方案有几个问题：你需要不同的电路来处理负数，而且对数字 0 会有两种编码方式。因此，二进制里表示有符号整数最常见的办法是一种叫做二进制补码（two's complement）的系统。

在二进制补码里，最高有效位表达的是在给定位数下最负的那个数，其余位照常运作。例如，对 8 位有符号整数，最高有效位代表 –128 而不是 128。请看 **表 5-3** 中的一些例子。

**表 5-3：8 位有符号与无符号整数的字节表示**

| 位 | 无符号值 | 有符号值 |
|---|---|---|
| `00000000` | 0 | 0 |
| `00000001` | 1 | 1 |
| `00000010` | 2 | 2 |
| `01111110` | 126 | 126 |
| `01111111` | 127 | 127 |
| `10000000` | 128 | -128 |
| `10000001` | 129 | -127 |
| `10000010` | 130 | -126 |
| `11111110` | 254 | -2 |
| `11111111` | 255 | -1 |

你可以把正整数变成负的二进制补码整数，方法是把所有位翻转再加 1。例如，下面是如何把表示 3 的 8 位整数变成 –3：

```text
00000011       3 的二进制
11111100       所有位翻转
11111101       加 1
```

对于浮点数，正负值在十六进制下看起来几乎完全不同，手动做扩展要额外算一点数学。这个操作没有一个像零扩展或符号扩展那样常用的名字。SSE2 指令把它叫做 `cvtss2sd`，意思是「把标量单精度浮点值转换成标量双精度浮点值」，念起来真是顺口。

浮点表示格式有很多种，但最常用的是 IEEE 754 标准。对 64 位浮点数，IEEE 754 存 1 位符号位、11 位指数（小数点位置）、以及 52 位尾数（数字的有效位）。

我们可以让 C++ 替我们做这些转换，但要么得写一大堆无聊重复的代码，要么得写一小段有点复杂的模板魔法。我们试试模板魔法。我们写一个 `widen` 函数模板，它接受寄存器信息和要存的值，然后做相关的强制转换，让给定值宽到足以存进寄存器。在 `sdb/src/registers.cpp` 里实现它：

```cpp
#include <type_traits>
#include <algorithm>

namespace {
    template <class T>
    sdb::byte128 widen(const sdb::register_info& info, T t) {
        using namespace sdb;
     ❶ if constexpr (std::is_floating_point_v<T>) {
            if (info.format == register_format::double_float)
                return to_byte128(static_cast<double>(t));
            if (info.format == register_format::long_double)
                return to_byte128(static_cast<long double>(t));
        }
     ❷ else if constexpr (std::is_signed_v<T>) {
            if (info.format == register_format::uint) {
                switch (info.size) {
                case 2: return to_byte128(static_cast<std::int16_t>(t));
                case 4: return to_byte128(static_cast<std::int32_t>(t));
                case 8: return to_byte128(static_cast<std::int64_t>(t));
                }
            }
        }

        return to_byte128(t);
    }
}
```

如果类型是有浮点类型 ❶，我们就先把它强制转换到相关的最宽浮点类型，再转换成 `byte128`。`if constexpr` 语句像普通的 `if` 语句，但它在编译期运行，而 `std::is_floating_point_v` 是一个类型特性（type trait），检查给定类型 T 是不是浮点类型。如果我们用普通的 `if` 语句，代码将无法通过编译，因为某些 `static_cast` 会是无效的。使用 `if constexpr` 语句允许在条件不满足的分支里存在一些无效代码。

如果给定类型是有符号整数 ❷，我们就先把它符号扩展到寄存器的大小，再转换成 `byte128`。否则，该类型是无符号整数，我们就把它转换成 `byte128` 并返回。

然后，我们可以在 `write` 函数里，在把给定值复制进寄存器数据之前，用这个函数模板把它加宽。按如下方式修改对 `std::visit` 的调用：

```cpp
void sdb::registers::write(const register_info& info, value val) {
    --snip--
    std::visit([&](auto& v) {
     ❶ if (sizeof(v) <= info.size) {
         ❷ auto wide = widen(info, v);
            auto val_bytes = as_bytes(wide);
            std::copy(val_bytes, val_bytes + info.size, bytes + info.offset);
        }
        else {
            std::cerr << "sdb::register::write called with mismatched"
                         "register and value sizes";
            std::terminate();
        }
    }, val);
    --snip--
}
```

我们把大小检查从 `sizeof(v) == info.size` 改成 `sizeof(v) <= info.size`，因为现在我们可以安全地把更小尺寸的值写进寄存器了 ❶。然后，我们对给定值调用 `widen` ❷。其余代码一样，只是我们把 `val_bytes + sizeof(v)` 换成了 `val_bytes + info.size`，这样写进去的是加宽后的值。

至此，我们修复了 `write` 函数的所有问题，可以往下走了。

### 小结

在本章中，你了解了 x64 所提供的众多寄存器，并给调试器加上了读取它们和向它们写入的功能。在下一章，你会通过写一些 x64 汇编代码来测试这些功能。之后你会把寄存器读写暴露给命令行用户。不过，这些测试会带我们掉进一个有点深的兔子洞，所以现在正是休息一下的好时机。

### 自测题

1. x64 提供的主要寄存器集合有哪些？
2. 哪个寄存器存放程序计数器？
3. 你如何引用一个 64 位通用寄存器的低 32 位？
4. 哪些逻辑寄存器集合被映射到同一块内存？
5. 寄存器的 DWARF 标识符在哪里定义？
6. 我的猫叫什么名字？
7. `st` 寄存器在 x64 上仍用于支持哪种类型？
8. 在 x64 上，哪一组寄存器无法用 `PTRACE_PEEKUSER` 读取？
9. x64 的浮点二进制表示遵循哪个标准？

（答案见附录）


## 第 6 章　用 x64 汇编测试寄存器

> 本章对应原书第 97–126 页。

> 我们身处所求知物的底层，
> 仍向上伸手，去触碰光。

调试器库现在已经有能力为 CPU 寄存器建模，并读写它们的值了。在加入更多功能之前，我们应该为这些能力编写自动化测试。在本章中，你将学习 x64 汇编，并用它来测试上一章加入的代码。我们还会往命令行驱动里加入读写寄存器的命令。

### 为什么用汇编来测试？

要测试寄存器写入，我们可以写一些寄存器，再用 `ptrace` 读回来，确认读到的就是写入的值。但更好的办法是从被调试进程（inferior）内部去检查寄存器，确保我们写入寄存器的方式确实影响了所调试代码的行为。

一种做法是写一个程序，用 `printf` 把自己的寄存器值打印出来。我们可以在 `main` 函数上设置断点，命中后写入寄存器，再确认程序打印出我们期望的内容。

可惜，我们目前还没有在 `main` 上设置断点的能力。一个简单的替代方案是，在被调试程序里调用 `kill(getpid(), SIGTRAP)` 或等价的 `raise(SIGTRAP)`，强制它停下来并陷入（trap）回调试器。不过这个方法有个问题：如果调用 `kill` 或 `raise`，程序会停在 `kill` 或 `raise` 函数内部，而不是停在我们的 `main` 函数里。

我们可以通过在 `main` 内部用内联汇编发起系统调用（syscall）来解决，但从进程外部改动寄存器时，让内联汇编正常工作相当麻烦。所以我们干脆直接用手写 x64 汇编来写这个测试。这条路要走一段小小的弯路，但走出来之后，你会对 x64 汇编有所了解，也能更清楚地理解这些寄存器到底是什么、能怎么用。我会一步步带着你写代码，所以即便你从没写过汇编，也应该能跟得上。

### x64 汇编入门

汇编语言是可读性较好的编程语言，与目标处理器的二进制机器码高度对应。通常，一条汇编指令对应一条机器指令。汇编指令看起来像这样：

```asm
movq    %rsp, %rbp
```

`movq` 是操作码（opcode），代表我们想要执行的那类指令。这里是「移动四字（move quadword）」，用来一次搬动 64 位数据。x64 处理器有成百上千种不同的操作码来完成各种任务，而一些更小的处理器可能只有十来个。赋予每个操作码的那个人类可读的名字叫做助记符（mnemonic）。

指令的另一部分（`%rsp, %rbp`）给出操作数（operand），也就是要操作的数据。这里我们要把 64 位数据从 `rsp` 寄存器移到 `rbp` 寄存器。

有点令人困惑的是，x64 汇编语言有两大相互竞争的格式：Intel 和 AT&T。前面的例子用的是 AT&T 语法；等价的 Intel 指令是 `mov rbp, rsp`。注意，Intel 语法会从寄存器操作数推断要传输的数据大小，并且把源寄存器和目的寄存器的顺序颠倒了。本书采用 AT&T 语法，因为 GCC 默认就是它。

除了指令，汇编语言还有标签（label）和汇编指示（directive）。标签给我们一种用名字标记代码片段的方式，这样就能在别处引用某个数据或某段指令。写法是标签名后跟一个冒号，比如 `my_label:`。例如，下面这段代码会无限循环，不断给 `rax` 寄存器加 1：

```asm
my_label:
    add $1, %rax
    jmp my_label
```

`jmp` 是无条件跳转指令；当控制流到达它时，程序计数器会被设为给定标签（本例中是 `my_label`）所标记的位置。

汇编指示（directive）不会被翻译成机器码，但它会命令汇编器执行某些动作。例如，`.global <符号名>` 汇编指示（directive）指示汇编器把给定符号加入目标文件的符号表，使链接器在链接时能找到它。关于汇编语言的更多信息，请参阅 GNU 汇编器（GNU assembler）的手册。

### 测试脚手架

开始之前，我们需要一种办法拦截子进程的输出，这样才能和测试程序通信。就像第 54 页「Pipes for Inter-Process Communication」那样，我们可以用 Unix 管道来做。这应当能让我们替换 `sdb::process::launch` 里启动进程的 stdout。修改 `sdb/include/libsdb/process.hpp` 中的 `launch` 函数：

```cpp
#include <optional>

--snip--
namespace sdb {
    class process {
    public:
    --snip--
        static std::unique_ptr<process> launch(std::filesystem::path path,
             bool debug = true,
             std::optional<int> stdout_replacement = std::nullopt);
    --snip--
    };
}
```

给 `sdb::process::launch` 加一个可选参数，用户可以通过它提供一个用作 stdout 的文件描述符。在 `sdb/src/process.cpp` 的实现里，完成流的替换：

```cpp
std::unique_ptr<process> process::launch(std::filesystem::path path,
      bool debug,
      std::optional<int> stdout_replacement) {
    --snip--
    if (pid == 0) {
        channel.close_read();

        if (stdout_replacement) {
         ❶ if (dup2(*stdout_replacement, STDOUT_FILENO) < 0) {
              exit_with_perror(channel, "stdout replacement failed");
          }
        }
        --snip--
    }
    --snip--
}
```

如果用户提供了 stdout 的替换对象，我们就用 `dup2` 系统调用（syscall）❶，它会先关闭第二个文件描述符参数，再把第一个文件描述符参数复制（duplicate）到第二个上。这意味着，任何发往 stdout 的内容现在都会流经 `*stdout_replacement` 所指向的对象，它可能是一个文件，也可能是一个管道。

### std::optional

C++17 加入了 `std::optional`，用来表示可能为空的值。它允许我们直接从某个 `T` 对象构造和赋值 `std::optional<T>`，所以用起来很顺手。变量 `std::nullopt` 代表一个空的 optional。

在某些情况下，我们还可以把 `std::optional` 转换成 `bool`，表示它是否为空。也就是说，写 `if (my_optional)` 和写 `if (my_optional.has_value())` 是一回事。

要取出 optional 的值，既可以像指针那样用 `*`，也可以调用 `.get()`。这两种写法的区别在于：如果 `my_optional` 为空，`*my_optional` 会触发未定义行为，而 `my_optional.get()` 会抛出异常。

和许多语言不同，C++17 的 `std::optional` 不支持单子（monadic）接口，比如 `map`、`flat_map` 或 `and_then`。不过 C++20 加上了。事实上，提出它的标准提案就是我写的！提案号是 P0798。如果你想在 C++17 里用这套接口，可以用我在 GitHub 上的 `tl::optional` 库：https://github.com/TartanLlama/optional。更多细节请看 Casey Carter 的博客文章「std::optional: How, When, and Why」：https://devblogs.microsoft.com/cppblog/stdoptional-how-when-and-why/。

接下来，我们写一个 x64 汇编的骨架程序，之后再扩展成测试程序。创建 `sdb/test/targets/reg_write.s` 文件，然后往里加入下面这些内容，它等价于 C++ 里的 `int main(){}`：

```asm
.global main

.section .data

.section .text

❶ main:
    push    %rbp
    movq    %rsp, %rbp

❷  popq     %rbp
❸  movq     $0, %rax
    ret
```

首先，我们声明 `main` 符号，这样链接器在从这里链接出可执行文件时就能找到 `main` 函数。然后我们声明 `.data` 节（section），已初始化的全局数据（比如字符串）会放在这里。目前先留空。`.data` 节之后是 `.text` 节（section），代码放在这里。

我们以声明 `main` 函数起始的标签开始写代码 ❶，然后进入函数序言（prologue），完成必要的设置，比如初始化栈帧。`rbp` 寄存器指向调用者的栈帧起始位置。当 `main` 被调用时，我们保存 `rbp` 的旧值，这样就能改动这个寄存器的内容，又不会丢失调用者的栈帧。`push` 指令把寄存器里的值放到栈顶。

保存了旧的帧基址之后，我们为 `main` 建立栈帧。它的栈起始位置就是栈指针当前指向的地方；`movq` 表示「移动四字（quadword，64 位）」，这里把 `rsp` 的值复制到 `rbp`。我们留出一块空地，作为 `main` 函数体的位置。

函数体之后是函数尾声（epilogue），完成必要的清理。由于我们在函数开头把被调用者的帧基址压到了栈上，现在用 `popq`（弹出四字）指令把它恢复到 `rbp` ❷。

我们想从 `main` 返回 0，表示函数成功结束。做法是把 0 存入 `rax` ❸，然后执行 `ret` 返回调用者。在填入函数体之前，先把这个代码接进我们的构建系统。把下面几行放进 `sdb/test/targets/CMakeLists.txt`：

```cmake
--snip--
add_executable(reg_write reg_write.s)
target_compile_options(reg_write PRIVATE -pie)
```

我们加一条命令创建 `reg_write` 可执行文件，再用 `target_compile_options` 把 `-pie` 选项加进编译器标志。关于这个选项，你会在第 7 章了解更多；现在只要知道，它能让代码在内存中的布局更灵活就够了。

如果你配置这个程序，它会失败，因为我们的 CMake 项目还没启用汇编。在 `sdb/CMakeLists.txt` 里这样修：

```cmake
--snip--
project ("sdb" LANGUAGES CXX ASM)
--snip--
```

在 `project` 命令末尾加上 `ASM`。这就为 CMake 项目启用了汇编。现在我们可以往 `main` 里加点代码了。首先，研究一下怎么强制程序停下来、把控制权交还调试器，这叫做陷入（trapping）。为此我们会用 `kill` 系统调用（syscall）。

### 发起系统调用

要发起 `kill` 系统调用（syscall），我们需要先更一般地了解怎么在 x64 汇编里发起系统调用（syscall）。第 10 章我们会更仔细地看 Linux 上系统调用（syscall）的构成，这里先给个简短版本，按 System V ABI 的约定：系统调用号存入 `rax`；后续参数依次存入 `rdi`、`rsi`、`rdx`、`r10`、`r8` 和 `r9`；系统调用（syscall）的返回值存在 `rax` 里。为了给自己发送 `SIGTRAP`，我们需要做下面几件事：

1. 把 `kill` 的系统调用号放入 `rax`，它是 62，由头文件 `<sys/syscall.h>` 里的 `SYS_kill` 给出。
2. 把运行进程的 PID 放入 `rdi`。
3. 把 `SIGTRAP` 的信号号（5）放入 `rsi`。
4. 执行 `syscall` 指令。

获取运行进程 PID 最简单的方法是用 `getpid` 系统调用（syscall），它的系统调用号是 39。我们先发起这个系统调用（syscall），把 PID 存进一个不会被意外覆盖的寄存器。我用 `r12` 来做这件事：

```asm
--snip--
main:
    push    %rbp
    movq    %rsp, %rbp

    # Get PID
❶  movq    $39, %rax
    syscall
    movq    %rax, %r12
    --snip--
```

我们把 39 存进 `rax` 寄存器 ❶，然后执行 `syscall` 指令来调用 `getpid`。系统会把结果存回 `rax`，我们再把它存进 `r12` 备用。

现在我们可以执行陷入（trap）了。我们发起 `kill` 系统调用（syscall），以 `SIGTRAP` 作为参数：

```asm
main:
    --snip--
    # Trap
    movq    $62, %rax
    movq    %r12, %rdi
    movq    $5, %rsi
    syscall
    --snip--
```

`kill` 的系统调用号是 62，我们把它存进 `rax`。系统调用（syscall）期望第一个参数在 `rdi`，对 `kill` 来说，这个参数是要发信号的进程 PID。我们之前把 PID 存在了 `r12`，所以把 `r12` 的内容复制到 `rdi`。第二个参数——我们要发送的信号号——放在 `rsi`。`SIGTRAP` 的信号号是 5，所以把这个值存进 `rsi`。

这几行代码我们会反复用到，所以把它们放进一个宏，让 `main` 干净一点。把我们刚写的几行移到 `.text` 节（section）顶部，并用 `.macro <宏名>` 和 `.endm` 汇编指示（directive）包起来：

```asm
--snip--
.section .text

.macro trap
    movq $62, %rax
    movq %r12, %rdi
    movq $5, %rsi
    syscall
.endm

main:
    push    %rbp
    movq    %rsp, %rbp

    # Get PID
    movq    $39, %rax
    syscall
    movq    %rax, %r12

❶  trap

    popq    %rbp
    movq    $0, %rax
    ret
```

现在我们可以在代码里像写一条汇编指令那样写这个宏的名字 ❶。

### printf

回想一下，我们的目标是测试寄存器的写入。假设从陷入（trap）返回后，调试器已经往 `rsi` 寄存器写入了一个值——这正是 `printf` 的第二个参数（格式字符串之后的那个参数）所在的位置。我们会调用 `printf`，把这个寄存器的内容发回给调试器。首先，要把格式字符串存进 `.data` 节（section）：

```asm
.global main

.section .data

hex_format: .asciz "%#x"
--snip--
```

`.asciz` 汇编指示（directive）把你提供的字符串编码成以 null 结尾的 ASCII 字符串。我们给它打上 `hex_format` 标签（label），方便以后在代码里引用。`%#x` 是 `printf` 用于十六进制整数的格式字符串。

现在调用 `printf`，再调用 `fflush`，确保输出不被缓冲、直接发往调试器。在 `trap` 调用之后加入这段代码：

```asm
   --snip--
   # Print contents of rsi
❶ leaq    hex_format(%rip), %rdi
❷ movq    $0, %rax
❸ call    printf@plt
❹ movq    $0, %rdi
   call     fflush@plt
   trap
   --snip--
```

我们用 `leaq`，即「load effective address quadword（加载有效地址四字）」，把 `hex_format` 的地址放入 `rdi` 寄存器，这正是 `printf` 期望的位置 ❶。`label(%rip)` 这种语法用了 RIP 相对寻址（RIP-relative addressing），是传入 `-pie` 标志后的硬性要求。

`printf` 函数是个可变参数（varargs）函数。它的声明是 `int printf(const char *format, ...);`，其中 `...` 表示「任意数量的参数」。按照 System V ABI，可变参数（varargs）函数期望 `rax` 中保存参与参数传递的向量寄存器个数。这里这个值是 0，所以把 0 存入 `rax` ❷。

接下来调用 `printf` ❸。这里的 `@plt` 引用了过程链接表（PLT），用于调用定义在共享库里的函数。第 17 章会详细介绍它。

最后，我们调用 `fflush`，在 `rdi` 寄存器中传入 0，让它刷新所有流 ❹。

现在我们可以写测试了。

### 通用寄存器

我们来写一个测试，确保对通用寄存器（GPR）的写入生效。往 `sdb/test/tests.cpp` 里加入下面内容：

```cpp
#include <libsdb/pipe.hpp>
#include <libsdb/bit.hpp>

TEST_CASE("Write register works", "[register]") {
    bool close_on_exec = false;
❶ sdb::pipe channel(close_on_exec);

❷ auto proc = process::launch(
        "targets/reg_write", true, channel.get_write());
    channel.close_write();

❸ proc->resume();
    proc->wait_on_signal();

    auto& regs = proc->get_registers();
❹ regs.write_by_id(register_id::rsi, 0xcafecafe);

❺ proc->resume();
    proc->wait_on_signal();

    auto output = channel.read();
❻ REQUIRE(to_string_view(output) == "0xcafecafe");
}
```

我们需要从测试里读取输出，所以先建一个管道 ❶。启动 `reg_write` ❷，恢复运行直到第一次陷入（trap）❸，然后往 `rsi` 写一个值 ❹。再次恢复运行直到下一次陷入（trap）❺，到这时进程应该已经把你刚放进 `rsi` 的值写到了 stdout。读回这个值，确认和写入的一致 ❻。这里用到的 `to_string_view` 函数还不存在，我们现在来写。把下面这些辅助函数加进 `sdb/include/libsdb/bit.hpp`，用来把 `std::byte` 序列转换成 `std::string_view`：

```cpp
#include <vector>
#include <string_view>

namespace sdb {
    inline std::string_view to_string_view(
          const std::byte* data, std::size_t size) {
        return { reinterpret_cast<const char*>(data), size };
    }

    inline std::string_view to_string_view(
          const std::vector<std::byte>& data) {
        return to_string_view(data.data(), data.size());
    }
}
```

它们从「一个指向 `std::byte` 的指针加一个大小」或「一个 `std::vector<std::byte>`」构造出 `std::string_view`。

现在运行测试，应该能通过！不过我们还有一大堆其他寄存器类型和位宽。我们不会穷尽测试它们，但至少应该试着测一个 x87、一个 MMX 和一个 SSE 寄存器。x87 测试有点麻烦，所以接下来先做 MMX。

### MMX

对 MMX，我们从调试器往 `mm0` 写入，然后在汇编侧把这个值移到 `rsi`，再用和之前相同的格式说明符调用 `printf`。在最后一次 `trap` 调用之后加入下面内容：

```asm
    --snip--
    # Print contents of mm0
    movq     %mm0, %rsi
    leaq     hex_format(%rip), %rdi
    movq     $0, %rax
    call     printf@plt
    movq     $0, %rdi
    call     fflush@plt
    trap
    --snip--
```

代码和通用寄存器版本一样，只是先多一步把 `mm0` 复制到 `rsi`。把下面这段测试代码加到同一个测试用例的末尾：

```cpp
    --snip--
    regs.write_by_id(register_id::mm0, 0xba5eba11);

    proc->resume();
    proc->wait_on_signal();

    output = channel.read();
    REQUIRE(to_string_view(output) == "0xba5eba11");
```

同样，测试和通用寄存器版本一样，只是它设置的是 `mm0` 而不是 `rsi`。我们继续看 SSE。

### SSE

SSE 的 `xmm` 寄存器用于浮点运算，所以我们可以往其中一个写入一个浮点数，并用 `printf` 格式化它。我们用格式说明符 `%.2f`，它会把数字打印成两位小数。把这个说明符加进 `.data` 节（section）：

```asm
--snip--
.section .data

hex_format:          .asciz "%#x"
float_format:        .asciz "%.2f"
--snip--
```

然后在函数体里、最后一次 `trap` 之后，做 `printf` 调用：

```asm
--snip--
# Print contents of xmm0
leaq     float_format(%rip), %rdi
❶ movq    $1, %rax
call     printf@plt
movq     $0, %rdi
call     fflush@plt
trap
```

沿用其他汇编示例的做法，我们把浮点格式说明符载入 `rdi`。不过，由于 `xmm` 寄存器是向量寄存器，我们要采取的做法和之前略有不同。按照 System V ABI，我们不把要打印的值移到 `rsi`，而是让它留在 `xmm0` 中，并把 1 写入 `rax`，告诉 `printf` 有一个向量参数 ❶。然后就可以像之前一样调用 `printf` 和 `fflush` 了。

对应的测试代码加在测试用例末尾：

```cpp
--snip--
regs.write_by_id(register_id::xmm0, 42.24);

proc->resume();
proc->wait_on_signal();

output = channel.read();
REQUIRE(to_string_view(output) == "42.24");
```

往 `xmm0` 写一个值，恢复到下一次陷入（trap），确认它能被打印出来。最后我们来测 x87 寄存器。

### x87

第 5 章我提过，x87 寄存器提供 `long double` 支持，所以我们可以利用它们，让 `printf` 去格式化一个 `long double` 值。可惜，这并不像「写一个寄存器再调用 `printf`」那么简单。

x87 指令操作的是 `st0` 到 `st7` 这组寄存器构成的一个值栈。我把它叫做 FPU 栈（floating-point unit stack，浮点单元栈），以区别于常规的内存栈区域。有一个寄存器指示 FPU 栈的当前栈顶，并提供操作它的指令，比如 `fld` 和 `fstp` 用于在栈顶压入和弹出值。其他指令执行算术运算，比如 `faddp`，它会从 FPU 栈弹出顶上的两个值，相加后再把结果压回。

更复杂的是，System V ABI 规定 `long double` 参数必须放在函数的栈帧上传递，而不能用寄存器，而且你不能简单地用 `mov` 把一个值从 `st` 寄存器转移出来。

我们要做的是：从调试器手动把一个值压入 FPU 栈，在我们的汇编代码里调用 `fstp` 把它从 FPU 栈弹出到函数栈上，然后用 `long double` 说明符调用 `printf`。

首先，在 `.data` 节（section）里加上新的说明符：

```asm
--snip--
.section .data

hex_format:        .asciz "%#x"
float_format:      .asciz "%.2f"
❶ long_float_format: .asciz "%.2Lf"
```

格式说明符里的 `Lf` 表示「long float（长浮点）」❶。然后，在 `main` 函数里最后一次 `trap` 调用之后，加入把值从 FPU 栈弹出并调用 `printf` 的代码。我们还需要在函数栈上分配一些空间来存放数据：

```asm
   # Print contents of st0
❶ subq    $16, %rsp
❷ fstpt   (%rsp)
   leaq    long_float_format(%rip), %rdi
   movq    $0, %rax
   call    printf@plt
   movq    $0, %rdi
   call    fflush@plt
❸ addq    $16, %rsp
   trap
```

我们先在栈上分配 16 字节来存放 `st0` 的内容 ❶。x64 的栈是向下增长的，所以我们通过减小 `rsp` 寄存器的值来实现。用 `fstpt` 指令把 `st0` 从 FPU 栈顶弹出 ❷，然后沿用之前几个测试用过的套路。调用完 `fflush` 之后，我们把栈指针加回原位，清理掉分配的空间 ❸。

要从调试器往 FPU 栈压一个值，我们得先理解这个栈是怎么表示的。涉及三个寄存器：`st0`（我们要存数的地方）、`fsw`（FPU 状态字）和 `ftw`（FPU 标签字）。

`st0` 寄存器很简单，我们直接把浮点数据写进去就行。把下面这些加到测试用例末尾：

```cpp
regs.write_by_id(register_id::st0, 42.24l);
```

注意浮点数后面的 `l` 后缀，它让这个数成为 `long double`。

状态字记录 FPU 栈的当前大小，并报告栈溢出、精度错误、除零等错误。它是 16 位宽，第 11 到 13 位记录栈顶位置。栈顶从索引 0 开始，实际上是向下而非向上移动，绕回到 7。所以，要把值压入栈，我们就把第 11 到 13 位设为 7（0b111）：

```cpp
regs.write_by_id(register_id::fsw,
    std::uint16_t{0b0011100000000000});
```

最后，这个 16 位的标签字记录各个 `st` 寄存器是有效、空还是特殊（即包含 NaN 或无穷大）。标签 `0b11` 表示空，`0b00` 表示有效。所以我们要把第一个标签设为 `0b00`，其余设为 `0b11`：

```cpp
regs.write_by_id(register_id::ftw,
    std::uint16_t{0b0011111111111111});
```

然后我们就可以收尾这个测试用例了：

```cpp
TEST_CASE("Write register works", "[register]") {
    --snip--
    proc->resume();
    proc->wait_on_signal();

    output = channel.read();
    REQUIRE(to_string_view(output) == "42.24");
}
```

至此测试用例写完，应当能通过。为了一个测试做这么多工作，似乎有点夸张，但我希望它让你对 x64 的各个组成部分有了更深的理解。我们也可以用类似的方法测读取。既然已经知道要做什么，速度应该会快很多。

### 寄存器读取

要测试调试器从寄存器读取的能力，我们从和 `reg_write.s` 相同的结构开始。在 `sdb/test/targets/reg_read.s` 创建它：

```asm
.global main

.section .data

.section .text

.macro trap
    movq $62, %rax
    movq %r12, %rdi
    movq $5, %rsi
    syscall
.endm

main:
    push    %rbp
    movq    %rsp, %rbp

    # Get PID
    movq    $39, %rax
    syscall
    movq    %rax, %r12

    popq    %rbp
    movq    $0, %rax
    ret
```

这和上一个测试用例起初拿到的代码完全一样，只是我们去掉了获取 PID 之后的 `trap` 调用，因为那个点不再需要等调试器了。加一条汇编指示（directive），在 `.data` 节（section）里存放一些浮点数据，测 x87 和 MMX 寄存器时会用到：

```asm
--snip--
.section .data
my_double: .double 64.125
--snip--
```

然后，在 `movq %rax, %r12` 指令之后加入下面这段汇编，来测试通用寄存器、MMX、SSE 和 x87 寄存器。我们不需要把任何数据打印到管道；直接写寄存器、再用调试器读这些寄存器即可：

```asm
--snip--
    # Store to r13
❶ movq     $0xcafecafe, %r13
    trap

    # Store to r13b
❷ movb     $42, %r13b
    trap

    # Store to mm0
❸ movq     $0xba5eba11, %r13
    movq    %r13, %mm0
    trap

    # Store to xmm0
❹ movsd    my_double(%rip), %xmm0
    trap

# Store to st0
❺ emms
❻ fldl       my_double(%rip)
   trap
--snip--
```

要测通用寄存器（GPR），我们往 `r13` 写一个值，然后陷入（trap），这样就能用调试器读它 ❶。对 `r13b` 做同样的事来测子寄存器（subregister）❷。

测 MMX 寄存器要多做点工作。我们不能把 64 位立即数（immediate）直接移入 MMX 寄存器，所以先把这个值存进 `r13`，再转到 `mm0` ❸。对 XMM，我们把嵌入二进制文件的浮点数复制到 `xmm0` ❹。

最后，对 x87 寄存器，我们需要先执行 `emms` 指令 ❺（即「empty MMX technology state」，清空 MMX 状态），因为 MMX 和 x87 共享寄存器。然后用 `fldl` 指令（「load floating-point value」，加载浮点值）把一个浮点数压入 FPU 栈 ❻。

把构建这个测试的代码加进 `sdb/test/targets/CMakeLists.txt`：

```cmake
--snip--
add_executable(reg_read reg_read.s)
target_compile_options(reg_read PRIVATE -pie)
```

然后在 `sdb/test/tests.cpp` 里加一个测试，确认能读出所有写入寄存器的值：

```cpp
TEST_CASE("Read register works", "[register]") {
    auto proc = process::launch("targets/reg_read");
    auto& regs = proc->get_registers();

    proc->resume();
    proc->wait_on_signal();

❶ REQUIRE(regs.read_by_id_as<std::uint64_t>(register_id::r13) ==
        0xcafecafe);

    proc->resume();
    proc->wait_on_signal();

❷ REQUIRE(regs.read_by_id_as<std::uint8_t>(register_id::r13b) == 42);

    proc->resume();
    proc->wait_on_signal();

❸ REQUIRE(regs.read_by_id_as<byte64>(register_id::mm0)
        == to_byte64(0xba5eba11ull));

    proc->resume();
    proc->wait_on_signal();

❹ REQUIRE(regs.read_by_id_as<byte128>(register_id::xmm0) ==
❺       to_byte128(64.125));

    proc->resume();
    proc->wait_on_signal();

❻ REQUIRE(regs.read_by_id_as<long double>(register_id::st0) ==
        64.125L);
}
```

我们启动 `reg_read`，恢复到第一次陷入（trap）。这时它应该已经把 `0xcafecafe` 写进了 `r13`，所以我们据此检查 ❶，再继续测子寄存器 ❷、MMX ❸、XMM ❹ 和 x87 ❻。注意，我们用 `ull` 后缀 ❸ 来确保该整数是一个 `unsigned long long`（也就是 `std::uint64_t`），用 `L` 后缀 ❻ 确保该浮点数是 `long double`。

一般来说，由于精度和舍入问题，你不该按位表示来比较浮点值。不过，二进制可以精确表示分母为 2 的幂的浮点值（比如 0.5、0.25、0.125 等等），所以这里这样做是安全的 ❺。我们把这类浮点数叫做二进有理数（dyadic rational）。

### 把寄存器功能暴露给用户

最后一件事是把寄存器的读写操作暴露给调试器的用户。我们支持四类命令：`register read` 读取通用寄存器（GPR）、`register read all` 读取所有寄存器、`register read <寄存器名>` 读取给定寄存器、`register write <寄存器名> <值>` 写入给定寄存器。

在加入这组新命令之前，我们先在调试器里实现一个简单快捷的获取帮助方式。这能让用户看到有哪些命令可用、怎么用。随着命令数量增多，它也能帮你回忆这些命令的语法。

#### help 命令

在 `sdb/tools/sdb.cpp` 的 `handle_command` 里加一个新命令：

```cpp
void handle_command(
      std::unique_ptr<sdb::process>& process,
      std::string_view line) {
    --snip--
    else if (is_prefix(command, "help")) {
        print_help(args);
    }
    --snip--
}
```

然后实现 `print_help` 函数。里面写多细多简随你。我会支持子命令，这样用户可以输入 `help register` 之类来获取所有 register 命令的信息：

```cpp
namespace {
    void print_help(const std::vector<std::string>& args) {
        if (args.size() == 1) {
         ❶ std::cerr << R"(Available commands:
    continue    - Resume the process
    register    - Commands for operating on registers
)";
        }

          else if (is_prefix(args[1], "register")) {
              std::cerr << R"(Available commands:
      read
      read <register>
      read all
      write <register> <value>
)";
          }
          else {
              std::cerr << "No help available on that\n";
          }
      }
}
```

我们把 `R"(text)"` 这种语法 ❶ 叫做原始字符串字面量（raw string literal）。它让我们能把通常要用转义序列的换行等字符直接写进字符串，并视作字符串的一部分。现在我们可以实现 register 命令了。

#### 寄存器读取

我们先来实现 `handle_register_command`。在 `sdb/tools/sdb.cpp` 的 `handle_command` 里为 register 命令加一个新分支：

```cpp
void handle_command(
      std::unique_ptr<sdb::process>& process,
      std::string_view line) {
    --snip--
    else if (is_prefix(command, "register")) {
        handle_register_command(*process, args);
    }
    --snip--
}
```

我们把大部分工作交给 `handle_register_read` 和 `handle_register_write` 函数：

```cpp
namespace {
    void handle_register_command(
         sdb::process& process,
         const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print_help({ "help", "register" });
            return;
        }

        if (is_prefix(args[1], "read")) {
            handle_register_read(process, args);
        }
        else if (is_prefix(args[1], "write")) {
            handle_register_write(process, args);
        }
        else {
            print_help({ "help", "register" });
        }
    }
}
```

如果用户传的参数数量不对，或者传了一个预期之外的子命令，我们就打印帮助信息。否则调用对应的 `handle_register_*` 函数。

`handle_register_read` 函数要能以美观的格式显示寄存器。这需要做些字符串格式化，如果你用 C++17 自带的设施，会很痛苦。幸好有个叫做 fmtlib 的库，它是 `iostreams` 的快速现代化替代品。基于 fmtlib 的设施已进入 C++20，所以如果你用 C++20，也可以用那套。我们把 fmtlib 作为项目依赖加入，好享用它提供的便利。先在 `sdb/vcpkg.json` 里加依赖：

```json
{
    "dependencies": ["libedit", "catch2", "fmt"]
}
```

然后在 `sdb/CMakeLists.txt` 里查找这个包：

```cmake
--snip--
find_package(PkgConfig REQUIRED)
pkg_check_modules(libedit REQUIRED IMPORTED_TARGET libedit)
find_package(fmt CONFIG REQUIRED)
--snip--
```

最后在 `sdb/tools/CMakeLists.txt` 里链接 `fmt::fmt`：

```cmake
--snip--
target_link_libraries(sdb PRIVATE sdb::libsdb PkgConfig::libedit fmt::fmt)
--snip--
```

现在我们可以开始写 `handle_register_read` 函数，先为寄存器值做一个格式化器：

```cpp
#include <fmt/format.h>
#include <fmt/ranges.h>

namespace {
    void handle_register_read(
         sdb::process& process,
         const std::vector<std::string>& args) {
        auto format = [](auto t) {
         ❶ if constexpr (std::is_floating_point_v<decltype(t)>) {
             ❷ return fmt::format("{}", t);
            }
         ❸ else if constexpr (std::is_integral_v<decltype(t)>) {
             ❹ return fmt::format("{:#0{}x}", t, sizeof(t) * 2 + 2);
            }
            else {
             ❺ return fmt::format("[{:#04x}]", fmt::join(t, ","));
            }
        };
    }
}
```

我们包含 `fmt/format.h` 用 `fmt::format`，包含 `fmt/ranges.h` 用 `fmt::join`。这个格式化器是个泛型 lambda 函数，所以以后能很方便地配合 `std::variant` 使用。它有三个分支，分别处理浮点、整数和向量寄存器。我们用 `decltype(表达式)` 获取表达式的类型，从而判断 `t` 是不是浮点 ❶，或者是不是整数 ❸。然后，浮点数用默认格式（`{}`）和 `fmt::format` 来格式化，它和 `fmt::print` 类似，但返回 `std::string` 而不是打印到 stdout ❷。

整数格式化器 ❹ 稍复杂些。和打印断点位点地址时一样，`{:#x}` 打印带前导 `0x` 的十六进制值，`{:#04x}` 用 0 补齐，使输出宽度为 4 个字符。通过写嵌套说明符 `{:#0{}x}`，我们让 `fmt::format` 的某个参数来决定要补多少位。这里 `sizeof(t) * 2 + 2` 给整数的每个字节加两个字符，再加上前导 `0x` 的两个字符。这个补齐保证了打印寄存器时它们能对齐、并且位数正确。

格式化向量寄存器 ❺ 时，我们用 `fmt::join` 以逗号连接数组，再把内部每个字节格式化成带前导 `0x`、补到 4 位的十六进制。

接下来，我们为两个主要的读取情形写分支：读多个寄存器和读单个寄存器。第一个分支会打印所有寄存器（如果用户输 `register read all`），或只打印通用寄存器（GPR）（如果用户输 `register read`）。第二个分支会打印一个请求的寄存器：

```cpp
void handle_register_read(
     sdb::process& process,
     const std::vector<std::string>& args) {
    --snip--
    if (args.size() == 2 or
        (args.size() == 3 and args[2] == "all")) {
     ❶ for (auto& info : sdb::g_register_infos) {
          auto should_print = (❷ args.size() == 3 or
            ❸ info.type == sdb::register_type::gpr)
               and info.name != "orig_rax";
          if (!should_print) continue;
          auto value = process.get_registers().read(info);
          fmt::print("{}:\t{}\n", info.name, std::visit(format, value));
      }
    }
    else if (args.size() == 3) {
        try {
         ❹ auto info = sdb::register_info_by_name(args[2]);
          auto value = process.get_registers().read(info);
         ❺ fmt::print("{}:\t{}\n", info.name, std::visit(format, value));
        }
        catch (sdb::error& err) {
         ❻ std::cerr << "No such register\n";
          return;
        }
    }
    else {
     ❼ print_help({ "help", "register" });
    }
}
```

我们遍历系统里的寄存器信息 ❶。如果用户指定了所有寄存器 ❷，或者只要通用寄存器（GPR）且当前寄存器信息是通用寄存器（GPR）❸，我们就取出那个寄存器的值，用之前定义的格式化器打印。如果请求的是所有寄存器，我们不打印 `orig_rax` 寄存器，因为它不是真实寄存器，只是 `ptrace` 用来传递系统调用信息的一个东西。

对第二个分支，我们用给定名字查找 `sdb::register_info` 值 ❹。如果查找失败，`sdb::register_info_by_name` 会抛异常，我们可以捕获它，然后打印一条错误信息 ❻。如果取到了，就读出值并用我们的格式化器打印 ❺。如果这些选项都不匹配，就打印帮助信息 ❼。

#### 寄存器写入

要写寄存器，我们必须写一个小型解析器，放在一个名为 `parse_register_value` 的函数里。先给出使用代码，它放在 `sdb/tools/sdb.cpp`：

```cpp
namespace {
    void handle_register_write(
         sdb::process& process,
         const std::vector<std::string>& args) {
      ❶ if (args.size() != 4) {
            print_help({ "help", "register" });
            return;
        }
        try {
         ❷ auto info = sdb::register_info_by_name(args[2]);
         ❸ auto value = parse_register_value(info, args[3]);
         ❹ process.get_registers().write(info, value);
        }
        catch (sdb::error& err) {
         ❺ std::cerr << err.what() << '\n';
            return;
        }
    }
}
```

首先，如果用户提供的参数数量不对，我们就打印帮助 ❶。然后，我们尝试用提供的寄存器名查出寄存器信息 ❷，用我们接下来要写的 `parse_register_value` 函数解析提供的值 ❸，并执行寄存器写入 ❹。如果这些动作有任何一个失败，我们就打印错误信息 ❺。

在 `parse_register_value` 内部，我们会委托给整数、浮点和向量类型的解析器。同样，我们先写使用代码，假装那些函数已经存在：

```cpp
#include <libsdb/parse.hpp>

namespace {
    sdb::registers::value parse_register_value(
         sdb::register_info info, std::string_view text) {
        try {
            if (info.format == ❶
                 sdb::register_format::uint) {
                switch (info.size) {
                case 1: return sdb::to_integral<std::uint8_t>(text, 16).value(); ❷
                case 2: return sdb::to_integral<std::uint16_t>(text, 16).value();
                case 4: return sdb::to_integral<std::uint32_t>(text, 16).value();
                case 8: return sdb::to_integral<std::uint64_t>(text, 16).value();
                }
            }
            else if (info.format == ❸
                 sdb::register_format::double_float) {
                return sdb::to_float<double>(text).value(); ❹
            }
            else if (info.format == ❺
                 sdb::register_format::long_double) {
                return sdb::to_float<long double>(text).value();
            }
            else if (info.format == ❻
                 sdb::register_format::vector) {
                if (info.size == 8) {
                    return sdb::parse_vector<8>(text); ❼
                }
                else if (info.size == 16) {
                    return sdb::parse_vector<16>(text);
                }
            }
        }
        catch (...) {} ❽
        sdb::error::send("Invalid format");
    }
}
```

如果要写入的寄存器期望一个无符号整数 ❶，我们就用 `to_integral` 函数 ❷（待会儿写）解析一个大小匹配的整数。如果期望的是 `double` ❸ 或 `long double` ❺，我们就调用一个我们叫做 `to_float` 的辅助函数 ❹。最后，如果是向量寄存器 ❻，我们用另一个辅助函数，叫做 `parse_vector` ❼。我们只捕获这个过程中抛出的任何异常 ❽，如果还没有返回有效对象，就抛出一个我们自己的异常。`std::optional::value` 函数在没有存储值时会抛异常，所以如果任何一个解析器返回了空 optional，这个 catch 块就会被触发。

C++ 自带几种把字符串转成整数的方法。可惜这些接口笨重，而且即使没有用掉整个字符串，它们也会报告成功。我们会在 `std::from_chars` 外面包一层薄薄的封装来解决这个问题。最终我们会在 libsdb 的其他地方也用到这些函数，所以在 `sdb/include/libsdb/parse.hpp` 新建一个文件，内容如下：

```cpp
#ifndef SDB_PARSE_HPP
#define SDB_PARSE_HPP

#include <charconv>
#include <cstdint>
#include <optional>
#include <string_view>

namespace sdb {
    template <class I>
 ❶ std::optional<I> to_integral(std::string_view sv, int base = 10) {
        auto begin = sv.begin();
     ❷ if (base == 16 and sv.size() > 1 and
            begin[0] == '0' and begin[1] == 'x') {
            begin += 2;
        }

        I ret;
     ❸ auto result = std::from_chars(begin, sv.end(), ret, base);

     ❹ if (result.ptr != sv.end()) {
            return std::nullopt;
        }
        return ret;
    }
}

#endif
```

我们返回 `std::optional<I>` ❶，表示「要么 I，要么没有」。如果基数是 16（即十六进制），我们允许带 `0x` 前缀，所以跳过它 ❷。然后调用 `from_chars` 做主解析 ❸。`std::from_chars` 的调用即使没读完整个字符串也会成功，所以如果还有剩余输入，我们就返回空 optional ❹。

`to_float` 的写法类似 `to_integral`：

```cpp
namespace sdb {
    template <class F>
    std::optional<F> to_float(std::string_view sv) {
        F ret;
        auto result = std::from_chars(sv.begin(), sv.end(), ret);

        if (result.ptr != sv.end()) {
            return std::nullopt;
        }
        return ret;
    }
}
```

这个函数只是调用 `std::from_chars` 并检查是否用掉了全部输入。

> **注意**：虽然 `std::from_chars` 是 C++17 的一部分，但 GCC 的实现直到 11 版才发布。如果你被旧版 GCC 困住，可以用 fast_float 库：https://github.com/fastfloat/fast_float。这个库在 vcpkg 的 `fast-float` 端口里可用。

`parse_vector` 函数要解析的文本格式，和我们输出向量时用的格式一致：用方括号括起来、以逗号分隔、带前导 `0x` 的十六进制整数列表。元素之间不允许有空格。

我们先检查第一个字符是不是 `[`：

```cpp
#include <array>
#include <cstddef>

namespace sdb {
 ❶ template <std::size_t N>
    auto parse_vector(std::string_view text) {
     ❷ auto invalid = [] { sdb::error::send("Invalid format"); };

     ❸ std::array<std::byte, N> bytes;
        const char* c = text.data();

     ❹ if (*c++ != '[') invalid();
```

没错，模板除了类型，也能接收编译期整数 ❶！对这类情形它很有用。我们写一个简单 lambda，只需调用 `invalid()` 就能表示出错 ❷。我们把模板参数传给 `std::array`，从而得到一个请求字节数的数组 ❸，然后确认拿到了期望的首字符 ❹。

接下来，我们遍历前 N-1 个元素，每次解析一个元素和一个逗号（最后一个元素之后没有尾随逗号，我们留到后面处理）：

```cpp
    --snip--
    for (auto i = 0; i < N - 1; ++i) {
        bytes[i] = to_integral<std::byte>({ c, 4 }, 16).value();
        c += 4;
        if (*c++ != ',') invalid();
    }
```

我们先从 `c` 解析 4 个字符到一个 `std::byte`。`to_integral` 函数还不支持 `std::byte`，不过这个函数写完之后我们会补上支持。然后把 `c` 跳过刚解析的整数，并确认有个逗号。

最后，我们解析最后一个值，再确认以 `]` 结尾、并且到达了输入末尾：

```cpp
    --snip--
    bytes[N - 1] = to_integral<std::byte>({ c, 4 }, 16).value();
    c += 4;

    if (*c++ != ']') invalid();
    if (c != text.end()) invalid();

    return bytes;
```

如前所述，我们需要给 `to_integral` 加上对 `std::byte` 的支持。我们可以写一个 `to_integral` 针对 `std::byte` 的特化（specialization），内部直接调用 `std::uint8_t` 版本：

```cpp
namespace sdb {
    template<>
    inline std::optional<std::byte> to_integral(
          std::string_view sv, int base) {
        auto uint8 = to_integral<std::uint8_t>(sv, base);
        if (uint8) return static_cast<std::byte>(*uint8);
        return std::nullopt;
    }
}
```

这个 `to_integral` 版本只有当模板实参指定为 `std::byte` 时才会被调用。确保你把它写在 `to_integral` 主模板实现之后、但在 `parse_vector` 实现之前，这样 `parse_vector` 需要时就会用上这个特化。还要确保把它声明为 `inline`，这样这个头文件才能安全地被多个翻译单元包含。

这些写完之后，你就应该能从命令行读写寄存器了！

既然能读程序计数器，我们就可以在进程停止时把它打印出来。程序计数器是一个虚拟地址，而我们目前还没有表示虚拟地址的类型。我们在 `sdb/include/libsdb/types.hpp` 里加一个，叫做 `sdb::virt_addr`。等我们加上 ELF 和 DWARF 解析支持时，还要处理其他种类的地址，所以用一个具体类型（而不是简单的类型别名）来表示虚拟地址，会让代码更健壮，避免把不同种类的地址混用：

```cpp
#include <cstdint>

namespace sdb {
    class virt_addr {
    public:
        virt_addr() = default;
        explicit virt_addr(std::uint64_t addr)
            : addr_(addr) {}

        std::uint64_t addr() const {
            return addr_;
        }

    private:
        std::uint64_t addr_ = 0;
    };
}
```

它本质上是对 `std::uint64_t` 的封装。我们把构造函数标记为 `explicit`，禁止隐式转换；这样能防止我们不小心用一个不是虚拟地址的东西构造出 `virt_addr`。我们写一个获取所存地址的 getter 函数。最后，声明一个成员来保存被封装的地址。

我们希望能比较虚拟地址、并按给定偏移修改它们。做这些的代码是大量重复的样板，但总得有人写：

```cpp
namespace sdb {
    class virt_addr {
    public:
        --snip--
        virt_addr operator+(std::int64_t offset) const {
            return virt_addr(addr_ + offset);
        }
        virt_addr operator-(std::int64_t offset) const {
            return virt_addr(addr_ - offset);
        }
        virt_addr& operator+=(std::int64_t offset) {
            addr_ += offset;
            return *this;
        }
        virt_addr& operator-=(std::int64_t offset) {
            addr_ -= offset;
            return *this;
        }
        bool operator==(const virt_addr& other) const {
            return addr_ == other.addr_;
        }
        bool operator!=(const virt_addr& other) const {
            return addr_ != other.addr_;
        }
        bool operator<(const virt_addr& other) const {
            return addr_ < other.addr_;
        }
        bool operator<=(const virt_addr& other) const {
            return addr_ <= other.addr_;
        }
        bool operator>(const virt_addr& other) const {
            return addr_ > other.addr_;
        }
        bool operator>=(const virt_addr& other) const {
            return addr_ >= other.addr_;
        }
        --snip--
    };
}
```

这些函数都不言自明；它们只是包装了对底层地址的运算，但维护了一定程度的类型安全，比如我们就不能把一个虚拟地址和别的某种地址比较。

接下来，在 `sdb/include/libsdb/process.hpp` 里加一个获取程序计数器的辅助函数：

```cpp
#include <libsdb/types.hpp>

namespace sdb {
    class process {
    public:
        --snip--
        virt_addr get_pc() const {
            return virt_addr{
                get_registers().read_by_id_as<std::uint64_t>(register_id::rip)
            };
        }
        --snip--
    };
}
```

然后重构 `sdb/tools/sdb.cpp` 的 `print_stop_reason`，改用 fmtlib，并在因信号停止时把程序计数器也包含进去：

```cpp
void print_stop_reason(const sdb::process& process, sdb::stop_reason reason) {
    std::string message;
    switch (reason.reason) {
    case sdb::process_state::exited:
        message = fmt::format("exited with status {}",
                              static_cast<int>(reason.info));
        break;
    case sdb::process_state::terminated:
        message = fmt::format("terminated with signal {}",
                              sigabbrev_np(reason.info));
        break;
    case sdb::process_state::stopped:
        message = fmt::format("stopped with signal {} at {:#x}",
                              sigabbrev_np(reason.info), process.get_pc().addr());
        break;
    }

    fmt::print("Process {} {}\n", process.pid(), message);
}
```

#### 寄存器交互

下面是我和调试器的一段简短对话，展示了这些命令在工作：

```text
$ tools/sdb test/targets/reg_read
sdb> c
Process 15811 stopped with signal TRAP at 0x558a749e114c
sdb> reg read rax
rax:    0x0000000000000000
sdb> reg write ah 0x42
sdb> reg read rax
rax:    0x0000000000004200
sdb> reg read st0
st0:    0
sdb> reg read mm0
mm0:    [0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00]
sdb> reg write st0 65.42
sdb> reg read st0
st0:    65.42
sdb> reg read mm0
mm0:    [0x0a,0xd7,0xa3,0x70,0x3d,0x0a,0xd7,0x82]
sdb> reg read
rax:    0x0000000000004200
rdx:    0x00007fffffffe158
rcx:    0x0000555555555156
rbx:    0x0000000000000000
rsi:    0x0000000000000005
rdi:    0x00000000000036cf
rbp:    0x00007fffffffe030
rsp:    0x00007fffffffe030
r8:     0x00007ffff7fa9f10
r9:     0x00007ffff7fc9040
r10:    0x00007ffff7fc3908
r11:    0x0000000000000246
r12:    0x00000000000036cf
r13:    0x00000000cafecafe
r14:    0x0000555555557df8
r15:    0x00007ffff7ffd040
rip:    0x0000555555555156
eflags: 0x0000000000000246
cs:     0x0000000000000033
fs:     0x0000000000000000
gs:     0x0000000000000000
ss:     0x000000000000002b
ds:     0x0000000000000000
es:     0x0000000000000000
```

我先读了 `rax` 寄存器，它存着值 0，然后往 `ah` 子寄存器写了 `0x42`。再读 `rax` 显示 `0x42` 被正确存进了这个寄存器最低 16 位里的高字节。然后我读了 `st0` 和 `mm0`，它们共用同一块内存，目前都填满了 0 位。往 `st0` 写入 `65.42` 之后，读 `st0` 返回相同的值，读 `mm0` 返回的是编码那个浮点数所用的字节模式。这两种行为都是正确的。然后我读了所有通用寄存器（GPR），它打出一长串寄存器，名字都正确对齐了。

### 本章小结

在本章中，你学习了 x64 汇编语言的基础，并用它为调试器的寄存器交互函数写了测试。下一章你将学习软件断点，并给你的调试器加上对它的支持。

### 自测题

1. `movq` 指令里的 `q` 代表什么？
2. x64 汇编里，哪种字符分别标记汇编指示（directive）和标签（label）？
3. 机器指令放在哪个 ELF 目标文件节（section）里？
4. 执行 `syscall` 指令前，要运行的系统调用号放在哪个寄存器里？
5. x64 指令集的哪一部分用于支持 `long double`？
6. 哪个汇编指示（directive）用于输出以 null 结尾的 ASCII 字符串？

（答案见附录）


## 第 7 章　软件断点

> 本章对应原书第 127–164 页。

> 世间一切美好的事物，
> 都会停下脚步，
> 温柔地回望你。

断点（breakpoint）让调试器用户可以指定一个代码位置，程序执行到此处时应暂停，从而进一步检视程序的状态。断点是任何调试器最重要的功能之一，但对用户而言，它常常像是魔法。好在，如果你看穿了烟雾与镜面，就会发现断点的实现其实相当简单（尽管相当巧妙）。

本章中，你将学习软件断点（software breakpoint）并在 sdb 中实现它，然后照例补上自动化测试。我们还会实现「单步跳过单条机器指令」。

### 硬件断点与软件断点

调试器可以支持两种主要的断点：硬件断点（hardware breakpoint）与软件断点（software breakpoint）。硬件断点依赖设置架构特定的寄存器来为你产生中断；而软件断点则是通过修改进程内存中的机器指令来实现。

工具可以设置数量不限的软件断点，但硬件断点的数量受系统中调试寄存器（debug register）数量的限制。在 x64 上，只有四个硬件断点寄存器。

硬件断点十分强大：当某个给定地址被「执行、写入或读取」时，都可以触发中断。软件断点只能在「执行」时触发中断。硬件断点还能用于调试那些通过把可执行代码覆写到内存来发动的漏洞利用，因此在安全和逆向工程场景中很有用。本章我们专注于软件断点，硬件断点留到第九章实现。

### 实现软件断点

我前面提到，设置软件断点就是动态地修改正在执行的代码。你现在也许会问：到底该怎么修改代码？调试器又怎么知道执行「命中（hit）」了断点？

要修改进程的代码，我们可以用 `ptrace`。之前我们一直靠它来读写数据，其实它同样能作用于内存里存放的机器指令。（要是 `ptrace` 还能冲咖啡，那它就能顺手解决我们所有底层调试难题了。）

我们必须做出一处修改，使得处理器在执行位于断点地址处的代码时停下来、并向程序发信号。在 x64 上，做法是用 `int3` 指令覆写该地址处的指令。

x64 架构有一张中断向量表（interrupt vector table），操作系统可以用它来为各种事件注册处理函数，比如除零、访问受保护内存、执行非法操作码等。你可以把这些处理函数想象成硬件层面的错误处理回调，第十章我们会更详细地讨论它们。当处理器执行 `int3` 指令时，它会把控制权交给断点中断处理函数；在 Linux 下，该函数会向进程发送一个 SIGTRAP 信号。

最后一个环节是：调试器如何得知断点被触发了。我们已经写过 `wait_on_signal` 函数，它可以监听发往子进程的信号。这里同样可以用它——我们设置好断点、让程序继续（continue）、调用 `wait_on_signal`，然后阻塞程序直到 SIGTRAP 发生。之后我们就可以把这个断点告知用户，比如打印出调试器已抵达的源代码位置，或者在 GUI 调试器里切换高亮行。

理论交代完毕，我们开始实现断点。

### 表示位置

我们来创建一个类型，用来表示一个断点「位点（site）」并管理它。重要的是：当用户设置一个逻辑上的断点时，这个断点可能关联到多个位点。举例来说，假设用户在 C++ 函数 `to_string` 上设了断点。`to_string` 针对不同类型有很多重载，所以我们要为每个重载创建多个物理断点。我们用 `sdb::breakpoint` 称呼前者（逻辑层面、用户级的断点），用 `sdb::breakpoint_site` 称呼后者（物理层面、硬件级的断点），以此区分二者。本章我们只实现「在内存地址上设置断点」，因此只需实现 `sdb::breakpoint_site`。`sdb::breakpoint` 留到第十四章实现。

`sdb::process` 的实例应当维护该进程上设置的所有断点位点。因此，libsdb 的用户只能通过向 `process` 对象发起请求来创建断点。我们把 `breakpoint_site` 的构造函数设为私有、并让 `process` 成为友元（friend），从而授予它访问 `breakpoint_site` 私有成员的权限，以此实现这一行为。我们还应当禁止对 `breakpoint_site` 对象进行拷贝和移动。新建文件 `sdb/include/libsdb/breakpoint_site.hpp`，内容如下：

```cpp
#ifndef SDB_BREAKPOINT_SITE_HPP
#define SDB_BREAKPOINT_SITE_HPP

#include <cstdint>
#include <cstddef>
#include <libsdb/types.hpp>

namespace sdb {
 ❶ class process;

    class breakpoint_site {
    public:
     ❷ breakpoint_site() = delete;
        breakpoint_site(const breakpoint_site&) = delete;
        breakpoint_site& operator=(const breakpoint_site&) = delete;

     ❸ using id_type = std::int32_t;
     ❹ id_type id() const { return id_; }

     ❺ void enable();
        void disable();

     ❻ bool is_enabled() const { return is_enabled_; }
        virt_addr address() const { return address_; }

        bool at_address(virt_addr addr) const {
            return address_ == addr;
        }

        bool in_range(virt_addr low, virt_addr high) const {
            return low <= address_ and high > address_;
        }

    private:
     ❼ breakpoint_site(process& proc, virt_addr address);
        friend process;

        id_type id_;
        process* process_;
        virt_addr address_;
        bool is_enabled_;
     ❽ std::byte saved_data_;
    };
}

#endif
```

我们前向声明（forward-declare）`sdb::process` ❶，这样就能在本文件中使用指向它的引用和指针，而不必包含 `process.hpp`。接着，我们显式删除（disable）默认构造函数以及全部拷贝和移动行为，开始 `breakpoint_site` 的实现 ❷。断点应当有唯一标识符（ID），既供代码引用，也供命令行引用，所以我们为实际的整型创建一个 ID 类型别名 ❸，这样别处就不必关心它的具体类型了。我们还写了个成员函数来获取断点位点的 ID ❹。

我们需要用于「启用」和「禁用」断点位点的成员函数，但它们写起来比较复杂，所以暂时只声明 ❺，稍后实现。获取「位点是否启用」和「启用它的地址」这两个函数很短，因此我们内联实现 ❻。我们还写了检查断点位点是否位于某个给定地址、或是否落在某个地址区间内的函数。这些函数现在看来似乎多余，但等第十四章加入源码级断点时就派上用场了。

我们声明了一个私有构造函数 ❼，并声明 `sdb::process` 为友元，这样它就能访问该构造函数。最后，我们为断点位点需要追踪的全部信息声明了成员，其中包括一个用来保存「设置断点时我们换成 `int3` 指令的那段原数据」的成员 ❽。

这段代码大多只是在追踪状态信息；真正的魔法发生在 `enable` 和 `disable` 函数里。但在实现它们之前，我们先让断点位点可以被创建和管理起来。

### 创建位点

要创建一个断点位点，我们首先要在 `sdb/src/breakpoint_site.cpp` 里写一个构造函数，它初始化各成员并生成一个唯一 ID：

```cpp
#include <libsdb/breakpoint_site.hpp>

namespace {
    auto get_next_id() {
     ❶ static sdb::breakpoint_site::id_type id = 0;
     ❷ return ++id;
    }
}

sdb::breakpoint_site::breakpoint_site(
    process& proc, virt_addr address)
    : process_{ &proc }, address_{ address }, is_enabled_{ false },
    saved_data_{} {
    id_ = get_next_id();
}
```

我们用一个函数局部的静态变量 ❶ 来实现 `get_next_id`，它只会在函数第一次被调用时初始化一次，后续调用都会复用同一个对象。我们在每次调用时把它自增并返回结果 ❷；由于用的是前置自增版本的 `++`，第一个 ID 将是 1。`breakpoint_site` 的构造函数调用这个函数，并用返回结果初始化 `id_` 成员。

把 `breakpoint_site.cpp` 加入你的 `sdb/src/CMakeLists.txt` 文件，把它编进库里：

```cmake
add_library(libsdb ... breakpoint_site.cpp)
```

现在我们给 `sdb::process` 加上创建并追踪断点位点的能力。把以下内容加到 `sdb/include/libsdb/process.hpp`：

```cpp
#include <vector>
#include <libsdb/breakpoint_site.hpp>

namespace sdb {
    class process {
    public:
        --snip--

     ❶ breakpoint_site& create_breakpoint_site(virt_addr address);
        // Some way to iterate over and remove breakpoint sites
        --snip--

    private:
        --snip--
     ❷ std::vector<std::unique_ptr<breakpoint_site>> breakpoint_sites_;
    };
}
```

我们新增了一个 `breakpoint_sites_` 成员 ❷。我们不能存 `std::vector<breakpoint_site>`，因为断点位点不能拷贝也不能移动；但我们通过动态分配它们、改存 `std::unique_ptr` 绕过了这个限制。我们还声明了一个在给定虚拟地址处创建断点位点的函数 ❶。

### 管理位点

我们还缺一种方式，让客户端代码能够遍历断点位点、根据 ID 或地址检索某个位点，以及进行其他交互。实现这些操作有几种选择：

- 写一个函数，返回指向 `breakpoint_sites_` 的引用。这相当糟糕，因为「存成 `std::unique_ptr`」纯属实现细节，我们不想让用户去修改这个 vector 本身。
- 写一个自定义类型，比如 `breakpoint_site_collection`，为所有我们想要支持的操作暴露函数，例如 `find_by_id(id)`、`for_each(callback)` 等。这会带来相当多的代码开销。
- 返回一个 `indirect_range`，在每次迭代时先解引用每个 `std::unique_ptr` 再返回。这要么要引入别的一些依赖（比如 Boost），要么要写一些相当麻烦的模板代码。

为了让 C++ 代码保持相对简洁，我们选择第二种方案。以下是我们应当支持的一些操作：

- 往集合里新增一个断点位点
- 根据 ID 或地址判断某个位点是否存在
- 根据 ID 或地址取得一个位点
- 根据 ID 或地址移除一个位点
- 遍历所有位点
- 取得集合的大小
- 判断集合是否为空

不过，调试器还应当支持其他种类的停止点（stop point）。我们用「停止点（stop point）」这个名称来统称断点位点、源码级断点和观察点（watchpoint）。我们不想写三个几乎做同样事情的独立类型，分别叫 `breakpoint_site_collection`、`watchpoint_collection` 和 `breakpoint_collection`。因此，我们会写一个类模板 `sdb::stoppoint_collection`，用它覆盖所有需求。新建文件 `sdb/include/libsdb/stoppoint_collection.hpp`，内容如下：

```cpp
#ifndef SDB_STOPPOINT_COLLECTION_HPP
#define SDB_STOPPOINT_COLLECTION_HPP

#include <vector>
#include <memory>
#include <libsdb/types.hpp>

namespace sdb {
    template <class Stoppoint>
    class stoppoint_collection {
    public:
        Stoppoint& push(std::unique_ptr<Stoppoint> bs);

         bool contains_id(typename Stoppoint::id_type id) const; ❶
         bool contains_address(virt_addr address) const;
         bool enabled_stoppoint_at_address(virt_addr address) const;

         Stoppoint& get_by_id(typename Stoppoint::id_type id); ❷
         const Stoppoint& get_by_id(typename Stoppoint::id_type id) const; ❸
         Stoppoint& get_by_address(virt_addr address);
         const Stoppoint& get_by_address(virt_addr address) const;

         void remove_by_id(typename Stoppoint::id_type id);
         void remove_by_address(virt_addr address);

         template <class F>
         void for_each(F f); ❹
         template <class F>
         void for_each(F f) const;

         std::size_t size() const { return stoppoints_.size(); }
         bool empty() const { return stoppoints_.empty(); }

    private:
        using points_t = std::vector<std::unique_ptr<Stoppoint>>;
        points_t stoppoints_;
    };
}
#endif
```

这里声明了好几个函数，但大多相当直白。`push` 函数往集合里加一个新的停止点。`contains_id` 和 `contains_address` 返回集合里是否含有一个匹配给定 ID 或虚拟地址的停止点 ❶；而 `enabled_stoppoint_at_address` 是一个便捷函数，用来判断集合里是否存在一个处于给定地址、且已启用的停止点。凡是依赖 `Stoppoint` 模板参数的类型，我们都要用 `typename` 关键字，它告诉编译器这个名字指的是类型而非值。`get_by_id` 和 `get_by_address` 做同样的事，但如果有匹配项，还会把那个停止点返回回去。注意我们实现了 const ❸ 和非 const ❷ 两个重载，以维护 const 正确性（const-correctness）。`remove_by_id` 和 `remove_by_address` 会（你猜对了）移除匹配该 ID 或地址的停止点。

`for_each` 函数 ❹ 稍微复杂一点：用户传给它一个函数或 lambda，它会带着每个断点位点的引用去调用这个函数。最后，`size` 和 `empty` 返回与集合状态相关的信息，我们还加了一个私有成员来存放指向真正停止点的指针。

在我们实现这些函数之前，可以先把 `stoppoint_collection` 类型接进 `sdb::process`，改 `sdb/include/libsdb/process.hpp`：

```cpp
--snip--
#include <libsdb/stoppoint_collection.hpp>

namespace sdb {
    class process {
    public:
        --snip--

        stoppoint_collection<breakpoint_site>&
        breakpoint_sites() { return breakpoint_sites_; }

        const stoppoint_collection<breakpoint_site>&
        breakpoint_sites() const { return breakpoint_sites_; }

    private:
        --snip--
        stoppoint_collection<breakpoint_site> breakpoint_sites_;
    };
}
```

我们加了用于获取断点位点集合的函数，为了 const 正确性写了两个重载。我们还把 `breakpoint_sites_` 的类型换成了新的 `stoppoint_collection` 类型，并以 `breakpoint_site` 作为模板实参。

我们来在 `sdb/src/process.cpp` 里实现 `create_breakpoint_site`：

```cpp
sdb::breakpoint_site&
sdb::process::create_breakpoint_site(virt_addr address)
{
    if (breakpoint_sites_.contains_address(address)) { ❶
        error::send("Breakpoint site already created at address " +
            std::to_string(address.addr()));
    }

    return breakpoint_sites_.push(
        std::unique_ptr<breakpoint_site>(new breakpoint_site(*this, address)));
}
```

如果两个断点指向同一个位点，它们很容易互相覆写、造成数据丢失。因此，我们禁止这种情况 ❶。做完这个检查后，我们创建一个新断点位点，并把它推入 `breakpoint_sites_` 集合。

接着我们可以实现 `stoppoint_collection` 的那些函数了。代码相当重复，但能完成任务。因为 `stoppoint_collection` 是模板，实现必须放在头文件里而非 `.cpp` 文件里，这样编译器在见到 `stoppoint_collection` 模板的新特化时，才能从这些成员函数生成代码。先实现 `push`，在 `sdb/include/libsdb/stoppoint_collection.hpp`：

```cpp
namespace sdb {
    template <class Stoppoint>
    Stoppoint& stoppoint_collection<Stoppoint>::push(
          std::unique_ptr<Stoppoint> bs) {
        stoppoints_.push_back(std::move(bs));
        return *stoppoints_.back();
    }
}
```

我们把参数推进 `stoppoints_` vector，并返回对该元素的引用。转移所有权时用 `std::move` 移动 `unique_ptr`，否则代码编不过。如果你不熟悉移动语义（move semantics），请看下面的方框。

**移动语义（MOVE SEMANTICS）**

移动语义是 C++11 加入的一项特性，提供了一种把资源的所有权从一个对象转移到另一个对象的方式。当对象管理着诸如动态分配内存或文件句柄这样的资源时，把这些资源拷贝到别的对象有时代价高昂甚至不可能。那些绝不该被拷贝的类型称为「只可移动类型（move-only types）」。另一些拷贝代价高昂的类型，则可以在某些场景下用移动语义来避免这些拷贝。

举个例子，考虑下面这个存了几 MB 数据的 `std::vector` 类型。假设我们想把这个 vector 存到某处：

```cpp
void store(std::vector<big_type>);
{
    std::vector<big_type> copy_is_expensive;
    fill_with_data(copy_is_expensive);
    store(copy_is_expensive);
}
```

把所有这些数据进行拷贝再存到别处是不必要的，因为 `copy_is_expensive` 马上就要离开作用域了，它的内存将被回收。更好的做法是某种方式告诉 `store`：它可以「偷走」或者说移动这份数据，而不必拷它。我们用 `std::move` 来做这件事：

```cpp
void store(std::vector<big_type>);
{
    std::vector<big_type> copy_is_expensive;
    fill_with_data(copy_is_expensive);
    store(std::move(copy_is_expensive));
}
```

在许多情况下，你可以免费获得移动语义。如果你存储的是像 `std::vector` 这样「懂移动」的类型，编译器会为你生成必要的操作，确保移动你这个类型的对象时也会移动它的子对象。如果你存储的类型不懂移动、却代表了某种资源，你可以自己写移动构造函数和移动赋值运算符来实现这些移动操作。

移动版本与拷贝版本不同：拷贝版本通常取指向 const 的引用，形如 `t(const t& rhs)` 和 `t& operator=(const t& rhs)`；移动版本则取右值引用（rvalue reference），形如 `t(t&& rhs)` 和 `t& operator=(t&& rhs)`。在它们内部，你可以从 `rhs` 拿走资源，并把 `rhs` 置于空状态。

更多细节，参见 Scott Meyers 的《Modern Effective C++》（O'Reilly，2014）第 5 章，或这个 Stack Overflow 问题：https://stackoverflow.com/questions/3106110/what-is-move-semantics 。

现在我们可以继续看 `contains_id` 和 `contains_address`。这两个函数，连同这个类型里的许多其他函数，都需要按 ID 或虚拟地址找停止点。为了尽量减少重复代码，我们把这件事放到两个名为 `find_by_id` 和 `find_by_address` 的私有成员里完成。在类型定义中声明它们：

```cpp
namespace sdb {
    template <class Stoppoint>
    class stoppoint_collection {
        --snip--
    private:
        using points_t = std::vector<std::unique_ptr<Stoppoint>>;

        typename points_t::iterator find_by_id(typename Stoppoint::id_type id);
        typename points_t::const_iterator find_by_id(typename Stoppoint::id_type id) const;
        typename points_t::iterator find_by_address(virt_addr address);
        typename points_t::const_iterator find_by_address(virt_addr address) const;

        points_t stoppoints_;
    };
}
```

`find_by_id` 和 `find_by_address` 返回指向停止点 vector 的迭代器。我们写了 const 和非 const 两个重载，并根据成员函数本身是否为 const，在 `iterator` 和 `const_iterator` 之间变换返回类型。在同一个文件里实现它们：

```cpp
#include <algorithm>

namespace sdb {
    template <class Stoppoint>
    auto stoppoint_collection<Stoppoint>::find_by_id(typename Stoppoint::id_type id) ❶
        -> typename points_t::iterator { ❷
        return std::find_if(begin(stoppoints_), end(stoppoints_),
            [=](auto& point) { return point->id() == id; });
    }

    template <class Stoppoint>
    auto stoppoint_collection<Stoppoint>::find_by_id(typename Stoppoint::id_type id) const
        -> typename points_t::const_iterator {
        return const_cast<stoppoint_collection*>(this)->find_by_id(id); ❸
    }

    template <class Stoppoint>
    auto stoppoint_collection<Stoppoint>::find_by_address(virt_addr address)
        -> typename points_t::iterator {
        return std::find_if(begin(stoppoints_), end(stoppoints_),
            [=](auto& point) { return point->at_address(address); });
    }

    template <class Stoppoint>
    auto stoppoint_collection<Stoppoint>::find_by_address(virt_addr address) const
        -> typename points_t::const_iterator {
        return const_cast<stoppoint_collection*>(this)->find_by_address(address);
    }
}
```

这里我们用几个小技巧来减少重复和冗长的类型名。因为 `points_t::iterator` 是 `sdb::stoppoint_collection<Stoppoint>` 的成员类型，正常的返回类型应该是 `typename sdb::stoppoint_collection<Stoppoint>::points_t::iterator`，实在太长。于是我们改用尾置返回类型（trailing return type）：把返回类型写成 `auto` ❶，再把真正的返回类型写到签名末尾 ❷。这样就不必写 `sdb::stoppoint_collection<Stoppoint>::` 那一段前缀了。四个函数都这么做。

我们用 `std::find_if` 实现 `find_by_id` 的非 const 版本 ❶——这是一个算法，返回满足给定谓词的第一个元素的迭代器。我们在文件顶部包含了 `std::find_if` 需要的头文件。如果找不到这样的元素，它返回传给它的 end 迭代器。我们传了一个 lambda，判断某个给定停止点的 ID 是否等于 `id`。

我们本可以把 const 版本通过复制粘贴非 const 版本的代码来实现，但我选择了让前者基于后者来实现。我们把 `this` 的 const 性转型去掉（cast away constness），以调用非 const 重载 ❸。这没问题，因为函数最终会把 `iterator` 转换成 `const_iterator`，所以我们并不危险地破坏 const 正确性。

`find_by_address` 函数非常相似，只是它检查的是给定地址而非 ID。

现在我们可以用这些私有成员来实现其余函数，先从 `contains_id`、`contains_address` 和 `enabled_stoppoint_at_address` 开始：

```cpp
namespace sdb {
    template <class Stoppoint>
    bool stoppoint_collection<Stoppoint>::contains_id(typename Stoppoint::id_type id) const {
        return find_by_id(id) != end(stoppoints_);
    }

    template <class Stoppoint>
    bool stoppoint_collection<Stoppoint>::contains_address(virt_addr address) const {
        return find_by_address(address) != end(stoppoints_);
    }

    template <class Stoppoint>
    bool stoppoint_collection<Stoppoint>::enabled_stoppoint_at_address(
          virt_addr address) const {
        return contains_address(address) and get_by_address(address).is_enabled();
    }
}
```

`contains_id` 和 `contains_address` 现在调用相应的 `find_by_*` 函数，并判断它是否返回了 end 迭代器（即意味着没找到匹配的停止点）。接下来是 `get_by_id` 重载：

```cpp
#include <libsdb/error.hpp>

namespace sdb {
    template <class Stoppoint>
    Stoppoint& stoppoint_collection<Stoppoint>::get_by_id(
          typename Stoppoint::id_type id) {
        auto it = find_by_id(id);
        if (it == end(stoppoints_))
            error::send("Invalid stoppoint id");
        return **it;
    }

    template <class Stoppoint>
    const Stoppoint& stoppoint_collection<Stoppoint>::get_by_id(
          typename Stoppoint::id_type id) const {
        return const_cast<stoppoint_collection*>(this)->get_by_id(id);
    }
}
```

我们包含了 `sdb::error` 的头文件。非 const 版本用 `find_by_id` 找到相关迭代器。如果它返回 end 迭代器，函数就抛异常。否则，它返回对找到的元素的引用。注意我们必须解引用迭代器两次：一次是为了迭代器本身，一次是为了它引用的那个 `std::unique_ptr`。我们按前面用过的方式，让 const 版本基于非 const 版本实现。

`get_by_address` 重载和前面的函数遵循同样的模式：

```cpp
namespace sdb {
    template <class Stoppoint>
    Stoppoint& stoppoint_collection<Stoppoint>::get_by_address(
          virt_addr address) {
        auto it = find_by_address(address);
        if (it == end(stoppoints_))
            error::send("Stoppoint with given address not found");
        return **it;
    }

    template <class Stoppoint>
    const Stoppoint& stoppoint_collection<Stoppoint>::get_by_address(
          virt_addr address) const {
        return const_cast<stoppoint_collection*>(this)->get_by_address(address);
    }
}
```

这些和 `get_by_id` 函数基本一样，只是它们调用 `find_by_address` 而非 `find_by_id`。接下来是 `remove_by_*` 函数：

```cpp
namespace sdb {
    template <class Stoppoint>
    void stoppoint_collection<Stoppoint>::remove_by_id(typename Stoppoint::id_type id) {
        auto it = find_by_id(id);
        (**it).disable();
        stoppoints_.erase(it);
    }

    template <class Stoppoint>
    void stoppoint_collection<Stoppoint>::remove_by_address(virt_addr address) {
        auto it = find_by_address(address);
        (**it).disable();
        stoppoints_.erase(it);
    }
}
```

两个函数都是：先找到相关停止点，把它禁用（这样就不会留下任何「漏的」停止点），再从容器里擦除它。

最后一个需要的函数是 `for_each`。它遍历集合里的停止点，对每个都调用参数 `f`：

```cpp
namespace sdb {
    template <class Stoppoint>
 ❶ template <class F>
    void stoppoint_collection<Stoppoint>::for_each(❷ F f) {
        for (auto& point : stoppoints_) {
         ❸ f(*point);
        }
    }
    template <class Stoppoint>
    template <class F>
    void stoppoint_collection<Stoppoint>::for_each(F f) const {
        for (const auto& point : stoppoints_) {
            f(*point);
        }
    }
}
```

连续两行 `template` 看起来奇怪，但这就是我们定义「类模板的成员函数模板」的方式。`for_each` 的模板参数 ❶（即 `F`）是要对每个元素调用一次的函数类型。`for_each` 函数接受一个普通的函数参数 ❷：即要被调用的函数。把 `for_each` 写成一个以函数类型作为模板参数的模板，我们就允许用户传入普通函数、lambda，或某个自定义函数对象。

函数体就简单了。它遍历集合里的所有停止点，把每个都作为参数传给给定的函数 ❸。const 版本只是复制粘贴。我们不能用前面对其他函数做的 `const_cast` 技巧，因为我们不想意外地把一个非 const 的停止点传给给定函数、从而破坏正确性。

这些断点位点管理函数涉及相当多的工作和棘手的模板代码，但它们会在将来为我们省去大量麻烦。我们先测试一下这套断点位点机制，确保满意，然后再去真正设置一些断点。

### 测试位点管理

在 `sdb/test/tests.cpp` 中，我们要测试能否创建断点位点、以及它们的 ID 是否按预期递增：

```cpp
TEST_CASE("Can create breakpoint site", "[breakpoint]") {
    auto proc = process::launch("targets/run_endlessly");
 ❶ auto& site = proc->create_breakpoint_site(virt_addr{ 42 });
    REQUIRE(site.address().addr() == 42);
}

TEST_CASE("Breakpoint site ids increase", "[breakpoint]") {
    auto proc = process::launch("targets/run_endlessly");

    auto& s1 = proc->create_breakpoint_site(virt_addr{ 42 });
    REQUIRE(s1.address().addr() == 42);

    auto& s2 = proc->create_breakpoint_site(virt_addr{ 43 });
 ❷ REQUIRE(s2.id() == s1.id() + 1);

    auto& s3 = proc->create_breakpoint_site(virt_addr{ 44 });
    REQUIRE(s3.id() == s1.id() + 2);

    auto& s4 = proc->create_breakpoint_site(virt_addr{ 45 });
    REQUIRE(s4.id() == s1.id() + 3);
}
```

首先，我们测试断点位点的创建。因为创建时我们并没有启用断点，所以给地址写假值也无妨。让 `create_breakpoint_site` 不去检查地址的有效性也合理，因为用户可能会请求在一个尚不可写的地址上设断点。于是，我们在地址 42 处创建一个断点位点 ❶，并确保创建出的位点地址正确。

为了测试断点位点的 ID 递增，我们创建一系列断点，确保它们被分配的是连续的编号。回想一下：因为我们用的是函数局部静态变量，ID 在一次程序运行中是全局唯一的。我们不想让测试依赖于它们的运行顺序，因此我们检查的是 ID 之间的相对关系 ❷，而不是绝对数值。接下来，我们测试查找位点：

```cpp
TEST_CASE("Can find breakpoint site", "[breakpoint]") {
    auto proc = process::launch("targets/run_endlessly");
 ❶ const auto& cproc = proc;

 ❷ proc->create_breakpoint_site(virt_addr{ 42 });
    proc->create_breakpoint_site(virt_addr{ 43 });
    proc->create_breakpoint_site(virt_addr{ 44 });
    proc->create_breakpoint_site(virt_addr{ 45 });

    auto& s1 = proc->breakpoint_sites().get_by_address(virt_addr{ 44 });
    REQUIRE(proc->breakpoint_sites().contains_address(virt_addr{ 44 }));
    REQUIRE(s1.address().addr() == 44);

    auto& cs1 = cproc->breakpoint_sites().get_by_address(virt_addr{ 44 });
    REQUIRE(cproc->breakpoint_sites().contains_address(virt_addr{ 44 }));
    REQUIRE(cs1.address().addr() == 44);

    auto& s2 = proc->breakpoint_sites().get_by_id(s1.id() + 1);

    REQUIRE(proc->breakpoint_sites().contains_id(s1.id() + 1));
    REQUIRE(s2.id() == s1.id() + 1);
    REQUIRE(s2.address().addr() == 45);

    auto& cs2 = proc->breakpoint_sites().get_by_id(cs1.id() + 1);
    REQUIRE(cproc->breakpoint_sites().contains_id(cs1.id() + 1));
    REQUIRE(cs2.id() == cs1.id() + 1);
    REQUIRE(cs2.address().addr() == 45);
}

TEST_CASE("Cannot find breakpoint site", "[breakpoint]") {
    auto proc = process::launch("targets/run_endlessly");
    const auto& cproc = proc;

    REQUIRE_THROWS_AS(
        proc->breakpoint_sites().get_by_address(virt_addr{ 44 }), error);
    REQUIRE_THROWS_AS(proc->breakpoint_sites().get_by_id(44), error);
    REQUIRE_THROWS_AS(
        cproc->breakpoint_sites().get_by_address(virt_addr{ 44 }), error);
    REQUIRE_THROWS_AS(cproc->breakpoint_sites().get_by_id(44), error);
}
```

我们写了两个测试：一个测试查找成功，一个测试查找失败。我们还测了 const ❶ 和非 const 的 `process`，确保两者都能工作。为了测试查找成功，我们创建一系列断点位点 ❷，并确保 `get_by_*` 和 `contains_*` 成员函数取回了具有预期 ID 和地址的断点。

为了测试失败，我们确保：如果传进去的断点位点 ID 不对应任何有效位点，两个 `get_by_*` 函数都会抛错。如果你想，可以扩充这些测试，但这里展示的应该足以让你在改动代码库时感到安心了。

接下来，我们测试获取位点集合的大小和空状态：

```cpp
TEST_CASE("Breakpoint site list size and emptiness", "[breakpoint]") {
    auto proc = process::launch("targets/run_endlessly");
    const auto& cproc = proc;

    REQUIRE(proc->breakpoint_sites().empty());
    REQUIRE(proc->breakpoint_sites().size() == 0);
    REQUIRE(cproc->breakpoint_sites().empty());
    REQUIRE(cproc->breakpoint_sites().size() == 0);

    proc->create_breakpoint_site(virt_addr{ 42 });
    REQUIRE(!proc->breakpoint_sites().empty());
    REQUIRE(proc->breakpoint_sites().size() == 1);
    REQUIRE(!cproc->breakpoint_sites().empty());
    REQUIRE(cproc->breakpoint_sites().size() == 1);

    proc->create_breakpoint_site(virt_addr{ 43 });
    REQUIRE(!proc->breakpoint_sites().empty());
    REQUIRE(proc->breakpoint_sites().size() == 2);
    REQUIRE(!cproc->breakpoint_sites().empty());
    REQUIRE(cproc->breakpoint_sites().size() == 2);
}
```

为了测试 `size` 和 `empty` 函数，我们先确保大小为零、列表为空。然后创建几个断点位点，确保大小按预期递增，且 `empty` 现在返回 false（即列表非空）。

最后，我们测试迭代，这个需要多一点解释：

```cpp
TEST_CASE("Can iterate breakpoint sites", "[breakpoint]") {
    auto proc = process::launch("targets/run_endlessly");
    const auto& cproc = proc;

    proc->create_breakpoint_site(virt_addr{ 42 });
    proc->create_breakpoint_site(virt_addr{ 43 });
    proc->create_breakpoint_site(virt_addr{ 44 });
    proc->create_breakpoint_site(virt_addr{ 45 });

    proc->breakpoint_sites().for_each(
     ❶ [addr = 42](auto& site) mutable {
            REQUIRE(site.address().addr() == addr++);
        });

    cproc->breakpoint_sites().for_each(
        [addr = 42](auto& site) mutable {
            REQUIRE(site.address().addr() == addr++);
        });
}
```

和前面几个测试一样，我们创建进程和几个可以遍历的断点位点。为了让测试简洁，我们用上了 C++ lambda 的一个高级特性：init-capture（初始化捕获）❶。它会创建一个带有初始值（42）的捕获。我们用 `mutable` 关键字，让自己能在迭代过程中修改这个捕获的值（否则，该捕获会被声明为 const）。利用这个特性，我们在每次迭代时让被捕获的变量自增，并与位点地址比对。和往常一样，我们对 const 和非 const 的 `process` 都做了这件事。

所有这些测试都应该通过。

在我们进入本章真正主题之前，已经啃下了相当多的基础设施。但其实，正是这类基础设施、以及对程序架构的仔细考量，能帮助我们在日后扩展它时不至于完全迷失。它和设一个断点一样，都是「构建调试器」的一部分。

说到设断点，我们现在就可以通过实现 `enable` 函数来开始做这件事了。

### 启用断点

要启用一个断点位点，我们需要把给定地址处的指令替换成 `int3` 指令——它编码为 `0xcc`。我们还必须保存被替换掉的指令，以便日后恢复代码；我们可不想忘了去执行用户的代码！在 `sdb/src/breakpoint_site.cpp` 中，加入以下内容：

```cpp
#include <sys/ptrace.h>
#include <libsdb/breakpoint_site.hpp>
#include <libsdb/process.hpp>
#include <libsdb/error.hpp>

void sdb::breakpoint_site::enable() {
    if (is_enabled_) return;

    errno = 0;
    std::uint64_t data = ptrace(PTRACE_PEEKDATA, process_->pid(), address_, nullptr); ❶
    if (errno != 0) {
        error::send_errno("Enabling breakpoint site failed");
    }

    saved_data_ = static_cast<std::byte>(data & 0xff); ❷

    std::uint64_t int3 = 0xcc;
    std::uint64_t data_with_int3 = ((data & ~0xff) | int3); ❸

    if (ptrace(PTRACE_POKEDATA, process_->pid(), address_, data_with_int3) < 0) { ❹
        error::send_errno("Enabling breakpoint site failed");
    }

    is_enabled_ = true;
}
```

如果断点位点已经启用，我们就什么也不做。对一个已经设好的断点继续执行后面的流程，很可能会把代码弄坏。

我们用 `PTRACE_PEEKDATA` ❶ 从「需要设断点的地址」处读取 64 位数据——它报告错误的方式与大多数其他 `ptrace` 请求不同：它只是设置 `errno`，而不通过返回值报告错误。因此，要检查错误，我们先把 `errno` 置 0，再在调用后检查 `ptrace` 是否设置了 `errno`。如果是，就说明出错了，我们用 `error::send_errno` 报告它。

因为我们收到了 64 位数据、却只需要头 8 位，所以我们把数据和 `0xff` 做按位与（bitwise AND）❷。接着我们需要把我们刚保存的那些位替换成 `0xcc`。首先，我们把数据的这些位清零：用 `~0xff` 对数据做按位与；然后，用 `0xcc` 对它做按位或（bitwise OR）❸。稍后我会更详细地描述这个按位操作。

现在我们已经替换了所读数据的第一个字节，就用 `PTRACE_POKEDATA` ❹ 把它写回内存——它是 `PTRACE_PEEKDATA` 的反操作。最后，我们把 `is_enabled_` 置为 `true`，以追踪断点位点的状态。

下面我们更详细地走一遍代码里的按位操作。（如果代码你已经看懂了，可以直接跳到下一节。）在我的机器上，`run_endlessly` 的 `main` 函数开头的那块内存长这样：

```text
$ objdump -d run_endlessly
--snip--
0000000000001129 <main>:
    1129:       f3 0f 1e fa              endbr64
    112d:       55                       push %rbp
    112e:       48 89 e5                 mov    %rsp,%rbp
--snip--
```

左边是十六进制的内存地址，告诉我们 `0x1129` 是函数的起始地址。中间同样是十六进制，是存放在那些位置处的字节。右边是这些字节对应的汇编指令。因为 x64 是小端序（little-endian），如果我们把这些数据加载到一个 64 位整数里，得到的不会是 `0xf30f1efa554889e5`，字节交换后给到我们的其实是 `0xe5894855fa1e0ff3`。

我们的目标是把 `f3` 替换成 `cc`，先把 `f3` 存到一旁。我们通过和 `0xff` 做按位与得到 `f3`，看起来像这样：

```text
    e5 89 48 55 fa 1e 0f f3
AND 00 00 00 00 00 00 00 ff
= 00 00 00 00 00 00 00 f3
```

下面那次计算的最后 4 个字节，等价于二进制形式：

```text
    11111010 00011110 00011111 11110011
AND 00000000 00000000 00000000 11111111
= 00000000 00000000 00000000 11110011
```

要把最后一个字节替换成 `cc`，我们对数据做与 `~0xff` 的按位与，把那些位清零，再与 `cc` 做按位或，以设置正确的位。`~0xff` 里的 `~` 是按位取反（complement）运算符。它把整数里所有位都翻转；所以对一个 64 位数来说，`~0xff` 只是 `0xffffffffffffff00` 的简写形式。（我不得不反复确认自己用对了 f 的个数，由此可见这个语法为什么有用。）

用二进制表示，最后 4 个字节的这个过程如下：

```text
    1111010 00011110 00011111 11110011
AND 1111111 11111111 11111111 00000000
= 1111010 00011110 00011111 00000000
OR 0000000 00000000 00000000 11001100
= 1111010 00011110 00011111 11001100
```

这段插曲之后，让我们回到 `breakpoint_site::disable` 的实现。

### 禁用断点

要禁用一个断点位点，我们要实现一个 `disable` 函数。它虽然比 `enable` 好写，但有个微妙之处：`ptrace` 的内存读写操作是按「整个字（word）」而非「按字节」进行的，所以我们不能简单地把保存的那个字节写回内存。我们需要先读回该位置处的那个字，再用原数据覆写低字节，然后写回内存：

```cpp
void sdb::breakpoint_site::disable() {
    if (!is_enabled_) return;

    errno = 0;
    std::uint64_t data = ptrace(PTRACE_PEEKDATA, process_->pid(), address_, nullptr);
    if (errno != 0) {
        error::send_errno("Disabling breakpoint site failed");
    }

    auto restored_data =
        ((data & ~0xff) | static_cast<std::uint8_t>(saved_data_));
    if (ptrace(PTRACE_POKEDATA, process_->pid(), address_, restored_data) < 0) {
        error::send_errno("Disabling breakpoint site failed");
    }

    is_enabled_ = false;
}
```

和 `enable` 函数一样，如果位点已经禁用，我们立即返回。然后我们用 `PTRACE_PEEKDATA` 读一个字的数据，并检查返回码。我们通过 `data & ~0xff` 把第一个字节掩掉（mask）、再与保存的数据做按位或，从而恢复原始指令。算完之后，我们用 `PTRACE_POKEDATA` 把结果写回内存，并在 `is_enabled_` 成员里记下位点已禁用。

### 把断点加入调试器

现在我们需要把这套断点功能暴露给调试器的用户。在 `sdb/tools/sdb.cpp` 中，给 `handle_command` 加一个新的 `case` 来处理断点命令：

```cpp
namespace {
    void handle_command(
         std::unique_ptr<sdb::process>& process,
         std::string_view line) {
        --snip--

        else if (is_prefix(command, "breakpoint")) {
            handle_breakpoint_command(*process, args);
        }
        --snip--
    }
}
```

这个 `case` 委托给 `handle_breakpoint_command` 函数，我们马上来写它。我们还会依次加入用于列出、设置、启用、禁用和删除断点的命令。

#### 列出（list）

一个列出断点的操作应当输出类似这样：

```text
Current breakpoints:
1: address = 0xcafe, disabled
2: address = 0xacab, enabled
```

每个条目包含位点的 ID，接着是它的地址，以及它是否启用。我们在 `src/tools/sdb.cpp` 里实现断点列表：

```cpp
namespace {
    void handle_breakpoint_command(sdb::process& process,
          const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print_help({ "help", "breakpoint" });
            return;
        }

        auto command = args[1];

        if (is_prefix(command, "list")) {
         ❶ if (process.breakpoint_sites().empty()) {
                fmt::print("No breakpoints set\n");
            }
         ❷ else {
                fmt::print("Current breakpoints:\n");
                process.breakpoint_sites().for_each(❸[](auto& site) {
                    fmt::print(❹"{}: address = {:#x}, {}\n",
                        site.id(), site.address().addr(),
                        site.is_enabled() ? "enabled" : "disabled");
                    });
            }
            return;
        }
    }
}
```

和往常一样，如果用户给的参数数量不对，我们先打印一条帮助信息。然后实现 `list` 子命令。如果没有设任何断点，我们就打印一条相应的消息 ❶。否则，按我前面指定的格式打印列表 ❷。我们传给 `for_each` 一个 lambda，对每个断点位点调用它，打印该位点的信息 ❸。

位点信息的格式字符串 ❹ 里内容不少。`{}` 字符是要用传给 `fmt::print` 的参数去填充的占位符。第一个占位符对应第一个额外参数，第二个对应第二个，依此类推。`{:#x}` 说明符把数字格式化成带前导 `0x` 的小写十六进制数。空白的 `{}` 说明符用默认格式（取决于参数类型）格式化参数。这样会把位点 ID 打印成整数，把启用/禁用文本打印成字符串。

对于其余的断点子命令，我们要把字符串解析成整数。比如，`breakpoint set` 应当接受一个用十六进制写的地址。`breakpoint enable` 命令应当接受一个整数形式的位点 ID。

#### 设置（set）

有了上一章写的 `to_integral` 辅助函数，我们就能实现断点设置了：

```cpp
namespace {
  void handle_breakpoint_command(sdb::process& process,
          const std::vector<std::string>& args) {
        --snip--
        if (args.size() < 3) {
            print_help({ "help", "breakpoint" });
            return;
        }

        if (is_prefix(command, "set")) {
            auto address = sdb::to_integral<std::uint64_t>(args[2], 16); ❶

            if (!address) {
                fmt::print(stderr,
                    "Breakpoint command expects address in "
                    "hexadecimal, prefixed with '0x'\n");
                return;
            }

            process.create_breakpoint_site(sdb::virt_addr{ *address }).enable();
            return;
        }
    }
}
```

除了 `list` 之外，所有断点子命令都多带一个参数，所以我们先确保用户至少传了三个参数（「breakpoint」、子命令、以及子命令的参数）。

如果传的子命令是 `set`，我们用之前写的 `to_integral` 辅助函数 ❶ 解析给定地址。我们给 `to_integral` 传 16，让它解析十六进制输入。如果解析出错，我们就报告给用户并返回。否则，我们在解析出的地址上创建一个断点位点、启用它，然后返回。

#### 启用、禁用与删除

最后三个命令——启用、禁用和删除断点位点——就比较直白了：

```cpp
namespace {
  void handle_breakpoint_command(sdb::process& process,
          const std::vector<std::string>& args) {
        --snip--
        auto id = sdb::to_integral<sdb::breakpoint_site::id_type>(args[2]);
        if (!id) {
            std::cerr << "Command expects breakpoint id";
            return;
        }

        if (is_prefix(command, "enable")) {
            process.breakpoint_sites().get_by_id(*id).enable();
        }
        else if (is_prefix(command, "disable")) {
            process.breakpoint_sites().get_by_id(*id).disable();
        }
        else if (is_prefix(command, "delete")) {
            process.breakpoint_sites().remove_by_id(*id);
        }
    }
}
```

这三个命令都以一个断点位点 ID 作为参数，所以我们解析它，解析不了就报错返回。要启用或禁用断点，我们调用 `get_by_id` 取到位点，再根据传进来的命令调用 `enable` 或 `disable`。要删除位点，我们调用 `remove_by_id`。

#### 提供帮助

我们也给 `print_help` 加一条帮助信息，提醒你该怎么操作断点：

```cpp
    --snip--
    if (args.size() == 1) {
        std::cerr << R"(Available commands:
        breakpoint - Commands for operating on breakpoints
        continue     - Resume the process
        register     - Commands for operating on registers
    )";
    }
    --snip--
    else if (is_prefix(args[1], "breakpoint")) {
        std::cerr << R"(Available commands:
        list
        delete <id>
        disable <id>
        enable <id>
        set <address>
    )";
    }
    --snip--
```

你在这里用的格式其实无关紧要；主要是为了在实现了更多函数之后，帮你记住命令语法。我用了原始字符串字面量（raw string literal）来避免给换行转义。

### 确定在何处设置断点

我相信你已经迫不及待想测试你的断点了。但如果你不知道该设到什么地址，能设断点也没多大用。第十四章我们会加上「在函数名或源代码行上设置断点」的能力，但现在，我们可以手动找出位点的地址。

一个测试调试器的方法是：写一个打印「Hello, world!」的函数，并在那个函数调用上设断点。如果我们启动被调试进程（inferior），它应该在进入函数时停下。如果我们再让它恢复执行，应该会看到进程在没打印任何东西之前就停下来，因为它会在打印消息之前命中断点。

要做这个测试，我们需要一个可调试的二进制文件，以及一个用来设断点的地址。新建文件 `sdb/test/targets/hello_sdb.cpp`，内容如下：

```cpp
#include <cstdio>

int main() {
    std::puts("Hello, sdb!");
}
```

记得把这个文件加进 `sdb/test/targets/CMakeLists.txt`：

```cmake
--snip--
add_executable(hello_sdb hello_sdb.cpp)
```

现在跑一次构建。

要找出我们需要的地址，可以用 handy 的 `objdump` 工具——它很可能已经装在你系统上了，能显示目标文件的信息。打开一个 shell，执行 `objdump -d hello_sdb`。你应该会看到代码二进制数据的呈现，旁边是与之对应的反汇编指令。

在那里面某个地方，你能找到 `main` 函数的代码。我的看起来像这样：

```text
$ objdump -d hello_sdb
--snip--
0000000000001149 <main>:
    1149:       f3 0f 1e fa             endbr64
    114d:       55                      push %rbp
    114e:       48 89 e5                mov    %rsp,%rbp
    1151:       48 8d 05 ac 0e 00 00    lea    0xeac(%rip),%rax
    1158:       48 89 c7                mov    %rax,%rdi
 ❶ 115b:        e8 f0 fe ff ff          call   1050 <puts@plt>
    1160:       b8 00 00 00 00          mov    $0x0,%eax
    1165:       5d                      pop    %rbp
    1166:       c3                      ret
--snip--
```

左边是十六进制的内存地址，告诉我们 `0x1149` 是函数的起始地址。中间同样是十六进制，是存放在那些位置处的字节。右边是这些字节对应的汇编指令。这里我们可以看到，对 `puts` 的调用始于地址 `0x115b` ❶。

那么，我们能直接在 `0x115b` 上设断点吗？可惜，事情比这要复杂一点。

### 地址无关可执行文件

如今，许多编译器默认会生成地址无关可执行文件（position-independent executable，PIE）。这些可执行文件并不指望被加载到某个特定的内存地址；它们可以被加载到任何地方仍然正常工作。因此，PIE 内部的地址并不是绝对虚拟地址（virtual address），而是相对于二进制最终加载地址起点的偏移量。换句话说，`0x115b` 并不表示「虚拟地址 `0x115b`」，它表示「距离二进制被加载处 `0x115b` 字节」。我们把这类地址称为文件地址（file address）。我们有时还需要指「从磁盘上目标文件（object file）起点算起的偏移」，我们称之为文件偏移（file offset）。文件偏移和文件地址不一定相同，因为 ELF 文件的不同部分可能被映射到虚拟内存的不同区域。

PIE 的存在是为了支持地址空间布局随机化（address space layout randomization，ASLR）——一种防御机制，防范恶意代码利用已知的虚拟地址来攻击程序。通过把程序被加载到的虚拟地址随机化，系统让攻击者无法做出可能帮助他们攻破程序的预测。

你可以通过在命令行对某个可执行文件运行 `file` 来检查它是否为 PIE。对我的 `hello_sdb` 可执行文件，得到：

```text
$ file test/targets/hello_sdb
test/targets/hello_sdb: ELF 64-bit LSB pie executable, x86-64, version 1 (SYSV),
dynamically linked, interpreter /lib64/ld-linux-x86-64.so.2,
BuildID[sha1]=8a16c5368b08a5763a9820dd330d8817bd70bcb6, for GNU/Linux 3.2.0,
with debug_info, not stripped
```

这里要紧的部分是「ELF 64-bit LSB pie executable」，它告诉我们面对的是一个 PIE。你的 `file` 程序版本也许会说「ELF 64-bit LSB shared object」，二者等价。

要在调试器里处理 PIE，我们有两种选择。第一，我们可以用 `-no-pie` 编译测试程序，强制它们承诺绝对加载地址。第二，我们可以解析 procfs 里的信息，找出可执行文件的真实加载地址。

第一种方案不太吸引人，因为它会限制调试器能调试的程序集合。第二种方案（或其某种等价物）才是生产级调试器的选择。我们自己启动的进程，我们还会禁用 ASLR，这样地址在多次程序运行之间保持稳定，便于写测试。

禁用 ASLR 相当简单。你可以在命令行运行 `echo 0 > /proc/sys/kernel/randomize_va_space` 来全局禁用 ASLR，但更好的做法是基于单个进程来禁用。`personality` 系统调用允许你改变进程的一些执行属性，比如是否被限制在 32 位地址、以及是否启用 ASLR。我们可以在 `sdb::process::launch`（位于 `sdb/src/process.cpp`）里 `fork` 之后立刻调用它：

```cpp
#include <sys/personality.h>

std::unique_ptr<process> process::launch
(std::filesystem::path path, bool debug) {
    --snip--
    if (pid == 0) {
        personality(ADDR_NO_RANDOMIZE);
        --snip--
    }
    --snip--
}
```

把 `ADDR_NO_RANDOMIZE` 选项传给 `personality`，就为当前进程禁用了地址空间布局随机化。务必在子进程里调用这个函数，也就是 `fork` 返回的 PID 为 0 的那个分支里。

我们可以在 `/proc/<pid>/maps` 里找到系统把程序加载到内存何处的信息。就我而言，这个文件开头在 ASLR 开启时看起来像这样：

```text
556e2e531000-556e2e532000 r--p 00000000 08:10 129448   /path/to/run_endlessly
556e2e532000-556e2e533000 r-xp 00001000 08:10 129448   /path/to/run_endlessly
556e2e533000-556e2e534000 r--p 00002000 08:10 129448   /path/to/run_endlessly
556e2e534000-556e2e535000 r--p 00002000 08:10 129448   /path/to/run_endlessly
556e2e535000-556e2e536000 rw-p 00003000 08:10 129448   /path/to/run_endlessly
```

每一行是一段被映射的内存，它们对应目标文件的不同段（segment）。第一部分是地址范围，接着是该区域的读/写/执行权限。接下来是该段的文件偏移、关于文件在磁盘上位置的更多详细信息，以及文件路径。从权限，你大致能猜出不同段是什么。第二个带可执行（x）权限的，是代码。最后一个带可写（w）权限的，包含非常量全局变量。

由于 ASLR，再次运行程序会产生不同的地址。但如果你关掉 ASLR，每次运行程序都应该得到相同的地址。这种稳定性让二进制在测试调试器时好对付得多。

在我们真正尝试设断点之前，再多加一点帮助：让 sdb 打印它启动的程序的 PID。在 `sdb/tools/sdb.cpp` 中加入：

```cpp
    std::unique_ptr<sdb::process> attach(int argc, const char** argv) {
        --snip--
        // Passing program name
        else {
            auto program_path = argv[1];
            auto proc = sdb::process::launch(program_path);
            fmt::print("Launched process with PID {}\n", proc->pid());
            return proc;
        }
    }
```

我们终于可以测试断点代码是否管用了。

### 断点测试

我们用调试器在「Hello, world」程序上设一个断点。

找出在哪儿设断点的算法，取决于程序是编译成 PIE 还是非 PIE。PIE 的情况要更绕一点，但我们就按那个算法来。我们会强制所有测试可执行文件都编译成 PIE，以防你的编译器默认不这么做。我们还会强制它们不带优化、带调试信息地编译，即使在 Release 构建的 CMake 下也是如此，因为等到第十二章我们开始解析 DWARF 时会需要这些信息。我们可以在 `sdb/test/targets/CMakeLists.txt` 里加 CMake 函数来实现。把该文件改写如下：

```cmake
❶ function(add_test_cpp_target name)
        add_executable(${name} "${name}.cpp")
        target_compile_options(${name} PRIVATE -g -O0 -pie)
     ❷ add_dependencies(tests ${name})
    endfunction()

    function(add_test_asm_target name)
        add_executable(${name} "${name}.s")
        target_compile_options(${name} PRIVATE -pie)
        add_dependencies(tests ${name})
    endfunction()

    add_test_cpp_target(run_endlessly)
    add_test_cpp_target(end_immediately)
    add_test_cpp_target(hello_sdb)

    add_test_asm_target(reg_write)
    add_test_asm_target(reg_read)
```

首先，我们定义一个名为 `add_test_cpp_target` ❶ 的 CMake 函数，它接受一个叫 `name` 的参数。它调用 `add_executable`，创建一个具有给定名字的目标，其单一源文件路径是给定名字加上 `.cpp`。我们给目标编译选项加三个标志：`-g` 用于生成调试信息，`-O0` 用于禁用优化（注意是大写字母 O 后跟数字 0），`-pie` 用于生成 PIE。我们还调用 `add_dependencies`，确保每当我们构建 `tests` 目标时，也会构建这些测试程序 ❷。

`add_test_asm_target` 函数大同小异，但它作用于汇编源文件。创建可执行文件时用的是 `.s` 后缀。不需要 `-g` 和 `-O0` 标志，因为我们不会为汇编代码用调试信息，而且汇编器也不做优化。最后，我们对每个已有的测试目标调用 `add_test_cpp_target` 或 `add_test_asm_target` 来构建它们。

既然已经构建好了测试程序，我们进入设断点的下一步：找出要在哪个地址上设它。我们可以用 `objdump -d hello_sdb` 找出 `hello_sdb` 的 `main` 函数里那条 `call` 指令的地址。因为我们把程序编译成了 PIE，所以这是一个文件地址而非虚拟地址。就我而言，文件地址是 `0x115b`：

```text
    115b:       e8 f0 fe ff ff           call   1050 <puts@plt>
```

就我而言，`.text` 节被映射进内存的偏移量，和它在 ELF 文件里存在的偏移量相同。我们可以用 `readelf` 工具看到这点：

```text
$ readelf -S test/targets/hello_sdb
There are 36 section headers, starting at offset 0x4558:

Section Headers:
  [Nr] Name             Type             Address           Offset
       Size             EntSize          Flags Link Info Align
--snip--
  [16] .text            PROGBITS         0000000000001060 00001060
       0000000000000107 0000000000000000 AX        0     0     16
--snip--
```

因为 `Address` 字段和 `Offset` 字段相同，所以对于 `.text` 节，文件地址和文件偏移是等价的。如果你的可执行文件里二者不同，你就需要从文件地址中减去文件偏移，算出该节的加载偏置（section load bias），再从 `call` 指令的文件地址中减去这个加载偏置，算出这条指令在 ELF 文件内部的所在。

我们用 procfs 来找出指令的加载地址。在 `hello_sdb` 上运行 sdb。它应该启动程序、在进入时停下，并打印被调试进程（inferior）的 PID：

```text
$ tools/sdb test/targets/hello_sdb
Launched process with PID 11786
sdb>
```

打开一个新终端，或按 CTRL-Z 把 sdb 放到后台。在 procfs 里读取该进程的内存映射文件：

```text
$ cat /proc/11786/maps
555555554000-555555555000   r--p 00000000 08:10 129448   /path/to/hello_sdb
555555555000-555555556000   r-xp 00001000 08:10 129448   /path/to/hello_sdb
555555556000-555555557000   r--p 00002000 08:10 129448   /path/to/hello_sdb
555555557000-555555558000   r--p 00002000 08:10 129448   /path/to/hello_sdb
555555558000-555555559000   rw-p 00003000 08:10 129448   /path/to/hello_sdb
```

我们要找一条指令，我们知道它会在第二项里，因为它是唯一标了可执行（x）的那项。不过，你也可以通过看第三列的文件偏移和第一列的映射范围来识别它。

第二项对应文件偏移 `0x1000`。用高范围（`0x555555556000`）减去低范围（`0x555555555000`），可以看出它跨了 `0x1000` 字节。这意味着它覆盖了文件偏移区域 `0x1000` 到 `0x2000`，而我们要找的地址（`0x115b`）就在这个范围内。

我们计算指令的加载地址：把该段的加载地址加上指令的文件地址，再减去该段的起始文件地址。本例中就是 `0x115b + 0x555555555000 - 0x1000 = 0x55555555515b`。这就是我们要设断点的地方。

现在设置断点并让程序继续：

```text
sdb> break set 0x55555555515b
sdb> c
Process 344 stopped with signal TRAP at 0x55555555515c
sdb>
```

如果一切正常，你应该看不到任何输出，因为程序应该已经在 `call` 之前停下了。恭喜！你刚刚设了一个断点。

### 继续（continue）

你也许会注意到：如果你从断点继续，会命中一条非法指令（illegal instruction）。别担心，你没惹上麻烦，只是因为 CPU 执行了 `int3` 指令，现在正试图执行我们涂掉的那条指令的剩余字节。这些字节并不构成一条有效指令，于是操作系统向进程发送了一个 SIGILL。

我们可以绕过这个问题：禁用断点、把程序计数器（program counter）往回挪 1 字节，然后继续——但如果我们要多次命中同一个断点，这就会出问题。相反，解决方案是：如果我们在断点处停下了，就把程序计数器往回设 1 字节。然后，要恢复进程时，我们禁用断点、单步跳过（step over）一条指令、重新启用断点，再恢复。

为了把程序计数器往回挪，我们应该在 `sdb/include/libsdb/process.hpp` 里再加一个小辅助函数，允许我们设置程序计数器：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        void set_pc(virt_addr address) {
            get_registers().write_by_id(register_id::rip, address.addr());
        }
        --snip--
    };
}
```

这个函数把给定地址写入 `rip` 寄存器。

接下来，如果进程因为 SIGTRAP 停下、且程序计数器下方 1 字节处的地址是一个已启用的断点，我们就应当修正程序计数器，让它指向该断点。在 `sdb/src/process.cpp` 的 `wait_on_signal` 里加上：

```cpp
    --snip--
    if (is_attached_ and state_ == process_state::stopped) {
        read_all_registers();

        auto instr_begin = get_pc() - 1;
        if (reason.info == SIGTRAP and
            breakpoint_sites_.enabled_stoppoint_at_address(instr_begin)) {
            set_pc(instr_begin);
        }
    }
    --snip--
```

最后，当我们恢复进程时，如果进程当前停在某个断点处，我们应当跨过该断点。在 `sdb/src/process.cpp` 开头加上这段代码：

```cpp
void sdb::process::resume() {
    auto pc = get_pc();
    if (breakpoint_sites_.enabled_stoppoint_at_address(pc)) {
        auto& bp = breakpoint_sites_.get_by_address(pc);
        bp.disable();
        if (ptrace(PTRACE_SINGLESTEP, pid_, nullptr, nullptr) < 0) {
            error::send_errno("Failed to single step");
        }
        int wait_status;
        if (waitpid(pid_, &wait_status, 0) < 0) {
            error::send_errno("waitpid failed");
        }
        bp.enable();
    }
    --snip--
}
```

首先，我们检查自己是否在一个已启用的断点处。如果是，我们禁用它，并用 `PTRACE_SINGLESTEP` 执行一条指令。我们调用 `waitpid` 等待被调试进程执行完该指令并停下，然后重新启用断点，再让进程继续、把状态设为运行中。

现在你应该可以设下你在初次测试里设的那个断点、命中它、继续，并看到进程打印 `Hello, sdb!` 然后退出：

```text
$ tools/sdb test/targets/hello_sdb
Launched process with PID 1408
sdb> break set 0x55555555515b
sdb> c
Process 1408 stopped with signal TRAP at 0x55555555515b
sdb> c
Hello, sdb!
Process 1408 exited with status 0
sdb>
```

因为我们刚刚认识了 `PTRACE_SINGLESTEP`，不妨也用它给调试器的命令行加上「单步跳过机器指令」的支持。在 `sdb/include/libsdb/process.hpp` 里加一个 `step_instruction` 函数：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        sdb::stop_reason step_instruction();
        --snip--
    };
}
```

该函数返回一个停止原因（stop reason），描述单步之后进程为何停下。比如，它可能直接单步进了一个断点，这种情况下应当返回断点停止原因。

在 `sdb/src/process.cpp` 里实现这个函数。如果程序计数器处有一个已启用的断点，我们应当在单步前禁用它、单步后再启用：

```cpp
sdb::stop_reason sdb::process::step_instruction() {
    std::optional<breakpoint_site*> to_reenable;
    auto pc = get_pc();
    if (breakpoint_sites_.enabled_stoppoint_at_address(pc)) {
     ❶ auto& bp = breakpoint_sites_.get_by_address(pc);
        bp.disable();
        to_reenable = &bp;
    }

    if (ptrace(PTRACE_SINGLESTEP, pid_, nullptr, nullptr) < 0) {
        error::send_errno("Could not single step");
    }
    auto reason = wait_on_signal();

    if (to_reenable) {
        to_reenable.value()->enable();
    }
    return reason;
}
```

这个函数和我们写来恢复进程的那些代码非常相似。我们声明一个 `std::optional<breakpoint_site*>`，用来追踪进程当前所停的那个断点位点（如果有的话）。如果当前程序计数器位置确实有一个断点，我们就取它、禁用它，并把指向它的指针存起来以便日后重新启用。注意我们必须把 `bp` 声明为引用 ❶，这样我们才能安全地把它指针存进在外层作用域声明的变量里。

在可能禁用了某个断点之后，我们调用 `PTRACE_SINGLESTEP` 跨过一条指令，再用 `wait_on_signal` 等待其完成并取回停止原因。如果有要启用的断点，我们就启用它，最后把停止原因返回给调用者。

接下来，我们加一个单步命令。目前我们先写一个简单的 `step` 命令，等第十四章加上源码级单步时再扩充它。和 `continue` 一样，这个命令应当打印停止原因。在 `sdb/tools/sdb.cpp` 里加上：

```cpp
namespace {
    void handle_command(std::unique_ptr<sdb::process>& process,
          std::string_view line) {
        --snip--
        else if (is_prefix(command, "step")) {
            auto reason = process->step_instruction();
            print_stop_reason(*process, reason);
        }
        --snip--
    }
}
```

我们给 `handle_command` 加了一个 `step` 分支，它跨过一条指令，然后打印停止原因。我们还会给 `print_help` 加一点帮助文本：

```cpp
    std::cerr << R"(Available commands:
    breakpoint - Commands for operating on breakpoints
    continue     - Resume the process
    register     - Commands for operating on registers
    step         - Step over a single instruction
)";
```

我们继续看测试。

### 自动化测试

我们为找出「该在哪个地址上设断点」做了大量手工工作。我们应该找一种办法把这个过程自动化，好把它纳入测试套件。我们想实现如下算法：

1. 找出我们想设断点的文件地址。
2. 找出包含该文件地址的那个节的节加载偏置（section load bias）。
3. 用节加载偏置把断点文件地址换算成文件偏移。
4. 计算该文件偏移在当前进程里的加载地址。
5. 在该加载地址上设一个断点。
6. 继续，并确保进程在断点处停下。
7. 再继续一次，并确保进程以期望的输出退出。

我们先来实现一个「为给定文件地址找出节加载偏置」的函数。第十一章我们会用更健壮的方式处理文件地址、文件偏移和虚拟地址，但现在，我们就解析 `readelf` 的输出。在 `sdb/test/tests.cpp` 里加上：

```cpp
namespace {
    std::int64_t get_section_load_bias(
          std::filesystem::path path, Elf64_Addr file_address) {
        auto command = std::string("readelf -WS ") + path.string();
        auto pipe = popen(command.c_str(), "r");

        std::regex text_regex(R"(PROGBITS\s+(\w+)\s+(\w+)\s+(\w+))");
        char* line = nullptr;
        std::size_t len = 0;
        while (getline(&line, &len, pipe) != -1) {
            std::cmatch groups;
            if (std::regex_search(line, groups, text_regex)) {
                auto address = std::stol(groups[1], nullptr, 16);
                auto offset = std::stol(groups[2], nullptr, 16);
                auto size = std::stol(groups[3], nullptr, 16);
                if (address <= file_address and
                    file_address < (address + size)) {
                    free(line);
                    pclose(pipe);
                    return address - offset;
                }
            }
            free(line);
            line = nullptr;
        }
        pclose(pipe);
        sdb::error::send("Could not find section load bias");
    }
}
```

我们要执行的命令是 `readelf -WS <program name>`，它会把节头打印出来，每个节的条目占一行。我们用 `popen` 运行这个命令，并打开一个可以读其输出的管道。我们创建一个正则表达式（稍后细讲），捕获该节的文件地址、文件偏移和大小。然后我们用 C 标准库的 `getline` 函数遍历进程输出的每一行，因为 C++ 的那个操作的是流而非文件描述符。这个函数动态分配一个字符串来存一行、并把它存进第一个参数。我们拿这个正则去匹配这一行，若匹配，就把该节的文件地址、偏移和大小解析成整数。如果给定文件地址落在该节「地址加节大小」的范围内，我们就清理并返回节加载偏置。否则，我们 `free` 这一行并把 `line` 置为 `nullptr`，因为否则 `getline` 会试图复用这块已被释放的内存。如果我们没找到匹配的节，就抛异常。

来看看那个正则表达式。这是我们要匹配的文本：

```text
[16] .text           PROGBITS         0000000000001060 001060 000107 00   AX    0     0 16
```

正则表达式里的 `PROGBITS` 部分匹配那行里的那个字符串。`\s+` 部分匹配一个或多个空白字符。`(\w+)` 部分匹配一个或多个字母数字字符，并因为外层括号而把它们捕获进一个捕获组（capture group）。于是，三个捕获组会捕获 `PROGBITS` 后面那三个以空白分隔的数字。

现在我们可以找出二进制里该在哪儿设断点的文件地址了。与其自动化反汇编机器码并定位 `call` 指令，我们改为获取该二进制入口点（entry point）的文件地址：即程序一开始被调用的那个函数。在 Linux 上，它叫 `_start`，它在最终调用用户定义的 `main` 函数之前，会做一番环境设置。一旦拿到文件地址，我们就减去节加载偏置，得到入口点的文件偏移。同样，第十一章我们会写自己的 ELF 解析器来取入口点，但现在，我们可以用 Linux 自带的 `elf.h` 头文件写一个小过程，获取入口点文件地址。在 `sdb/test/tests.cpp` 里加上：

```cpp
#include <elf.h>

namespace {
    std::int64_t get_entry_point_offset(std::filesystem::path path) {
        std::ifstream elf_file(path);

        Elf64_Ehdr header;
        elf_file.read(reinterpret_cast<char*>(&header), sizeof(header));

        auto entry_file_address = header.e_entry;
        auto load_bias = get_section_load_bias(path, entry_file_address);
        return entry_file_address - load_bias;
    }
}
```

首先，我们打开给定文件，并创建一个 `std::ifstream` 准备读它。`Elf64_Ehdr` 类型定义了 ELF 文件头的二进制格式，它给出关于目标文件的元数据，比如它的入口点。我们声明一个它的实例，然后用 `std::istream::read` 函数从目标文件开头把数据读进它。注意我们要先把 `header` 的地址转换成 `char*`，因为那是 `read` 函数期望的类型。`e_entry` 字段给了我们目标文件的入口点文件地址。我们减去相关节的节加载偏置，算出入口点文件偏移并返回它。

到目前为止一切顺利。要拿到加载地址，我们可以对 `/proc/<pid>/maps` 文件做点简单的解析。需要复习它长什么样的话，参见第 151 页的「地址无关可执行文件」一节。

第十一章我们会实现一个更健壮的解析版本，但现在，我们可以写一个脆弱（brittle）的解法，只取我们想要的信息。我们依赖的事实是：我们二进制的条目会出现在文件最前面，而且它们只有一个段标为可执行：

```cpp
#include <regex>

namespace {
    virt_addr get_load_address(pid_t pid, std::int64_t offset) {
        std::ifstream maps("/proc/" + std::to_string(pid) + "/maps");
     ❶ std::regex map_regex (R"((\w+)-\w+ ..(.). (\w+))");

        std::string data;
        while (std::getline(maps, data)) {
            std::smatch groups;
            std::regex_search(data, groups, map_regex);

            if (groups[2] == 'x') {
                auto low_range = std::stol(groups[1], nullptr, 16);
                auto file_offset = std::stol(groups[3], nullptr, 16);
                return virt_addr(offset - file_offset + low_range);
            }
        }
        sdb::error::send("Could not find load address");
    }
}
```

我们打开给定 PID 的内存映射文件，作为一个 `std::ifstream`，并创建一个正则表达式（稍后细讲），从那行文本里抽取低地址范围、可执行标志和文件偏移。然后我们用 `std::getline` 遍历该文件的每一行文本。我们调用 `std::regex_search` 把这一行和我们写的正则匹配，并把抽取出的数据填进 `groups`。我们要找的是标为可执行的那一行，所以第二个匹配组应当是 `x` 而非点号。如果是，我们就用「减去加载段在原目标文件里的文件偏移、再加上被映射段的低虚拟地址」来算出该文件偏移的加载地址。

再分解一下那个正则 ❶。我们要匹配文本的这部分：

```text
    555555555000-555555556000 r-xp 00001000
```

我们用 `(\w+)` 处理低范围。接着是 `-`，就匹配文本里的 `-`。序列 `\w+` 匹配一个或多个字符但不捕获它，因为我们不在乎文本的这部分。在这之后，`..(.)` 匹配四个字符，并捕获第三个。这就抽出了该段是否可执行。最后，我们再用 `(\w+)` 捕获文件偏移。

现在我们可以把 `get_load_address` 函数接进我们的测试了。我们在入口点设一个断点、继续，并确保它命中。然后我们从断点继续，并确保进程正常退出、并打印出「Hello, sdb!」：

```cpp
TEST_CASE("Breakpoint on address works", "[breakpoint]") {
    bool close_on_exec = false;
    sdb::pipe channel(close_on_exec);

    auto proc = process::launch("targets/hello_sdb", true, channel.get_write());
    channel.close_write();

    auto offset = get_entry_point_offset("targets/hello_sdb");
    auto load_address = get_load_address(proc->pid(), offset);

    proc->create_breakpoint_site(load_address).enable();
    proc->resume();
    auto reason = proc->wait_on_signal();

    REQUIRE(reason.reason == process_state::stopped);
    REQUIRE(reason.info == SIGTRAP);
    REQUIRE(proc->get_pc() == load_address);

    proc->resume();
    reason = proc->wait_on_signal();

    REQUIRE(reason.reason == process_state::exited);
    REQUIRE(reason.info == 0);

    auto data = channel.read();
    REQUIRE(to_string_view(data) == "Hello, sdb!\n");
}
```

我们创建一个管道，以便读取程序的输出，然后启动进程。接着，我们从 ELF 文件取出 `hello_sdb` 入口点的文件偏移，并算出它在当前进程里的加载地址。然后我们在该加载地址上设一个断点并恢复。这应当会让进程因 SIGTRAP 而停下，程序计数器被设到我们启用了断点的那个地址，所以这些情况我们都做了检查。最后，我们再恢复一次，并确保进程退出、且打印出了「Hello, sdb!」。

我们也来测试一下能否从进程的位点集合里移除断点位点：

```cpp
TEST_CASE("Can remove breakpoint sites", "[breakpoint]") {
    auto proc = process::launch("targets/run_endlessly");

    auto& site = proc->create_breakpoint_site(virt_addr{ 42 });
    proc->create_breakpoint_site(virt_addr{ 43 });
    REQUIRE(proc->breakpoint_sites().size() == 2);

    proc->breakpoint_sites().remove_by_id(site.id());
    proc->breakpoint_sites().remove_by_address(virt_addr{ 43 });
    REQUIRE(proc->breakpoint_sites().empty());
}
```

我们创建两个断点位点，然后用两个 `remove_by_*` 函数把它们移除，确保最终得到一个空列表。运行测试；它们应当通过。

### 小结

本章中，你学习了软件断点的工作原理。你给调试器库扩展了一个类型（`sdb::breakpoint_site`）来表示物理断点，并给 `sdb::process` 类型加上了管理函数。你给 `sdb::breakpoint_site` 加上了设置与禁用软件断点的能力。

你还学习了地址无关可执行文件（PIE）和地址空间布局随机化（ASLR），以及它们如何让「定位一个已加载程序的虚拟地址」变得困难。尽管有这些挑战，你还是实现了一个算法，用来在已加载程序内部定位一条二进制指令、并在它上面设断点。你把这个过程自动化，并加入了测试套件。你还加上了「单步跳过单条机器指令」的支持。

下一章，你将在此工作的基础上，加入读写内存、以及对被调试进程（inferior）的代码做反汇编的支持。

### 自测题

1. 硬件断点和软件断点的区别是什么？各自的优点是什么？
2. 我们可以用哪些 `ptrace` 命令来读写内存？
3. 在 x86 上，是哪条指令触发软件断点？
4. 我们如何检查一个可执行文件是否与位置无关（position-independent）？
5. 我们如何禁用 ASLR？
6. procfs 的哪一部分包含进程的内存映射信息？

（答案见附录）



<div class="pagebreak"></div>


## 第 8 章　内存与反汇编

> 本章对应原书第 165–184 页。

……而我向海浪写下
终将消逝的字句
随潮水
被遗忘。

内存破坏错误是软件中最难调试的问题之一。一次内存写入可能会破坏某个数据结构，却不会让程序崩溃，而破坏痕迹会一直藏在暗处，直到几千次函数调用之后才引发意料之外的行为。调试器通常会提供检查和修改被调试进程（inferior）内存的手段，让用户能够追查这些隐蔽的问题。在本章中，你将为自己的调试器添加用于实现这一点的命令。

通过读取当前正在执行的代码所在的内存，调试器还能向用户展示代码的某种表示形式。不过，大多数人光看原始的十六进制转储（hex dump）是看不懂那些指令的，因此调试器必须先对机器码做反汇编，把它还原成人类可读的汇编代码，再展示给用户。你会在自己实现的那些内存操作功能中加入反汇编支持。

### 内存操作

在第 7 章实现断点位点（site）启用时，我们用 `PTRACE_PEEKDATA` 和 `PTRACE_POKEDATA` 来读写内存。要与内存交互，我们本来完全可以给这两个函数写一层封装，再暴露给用户。然而，这些操作每次只能处理 64 位，所以如果我们想从进程中读出大量数据（比如为了可视化某个大型数据结构），就不得不发起大量系统调用，意味着要在用户空间和内核空间之间往返很多次，导致性能很差。

更好的选择或许是使用 `process_vm_readv` 和 `process_vm_writev` 这两个系统调用，以及 `/proc/<pid>/mem` 文件，它们都支持一次性读写更大的数据块。可惜，内存之神并没有站在我们这边：`process_vm_writev` 不支持写入代码段这类受保护的内存区域，而 WSL 对 `/proc/<pid>/mem` 的支持也很差。所以，我们将用 `process_vm_readv` 来读内存，同时咬牙用 `ptrace` 一次一个字（word）地写内存。

#### 读取与写入

我们来给 `sdb::process` 添加两个用于读写内存的新成员函数。读内存时，我们接受一个虚拟地址和要读取的字节数，返回一个存放所请求内存的 `std::vector<std::byte>`。写内存时，我们可以接受一个地址和一个 `std::vector<std::byte>`，但用 `std::vector` 在这里可能会带来不必要的额外内存分配。因此，我们要写一个小巧的 `span` 类型，用来表示对已有内存区域的一种视图。把下面这段代码加到 `sdb/include/libsdb/types.hpp`：

```cpp
#include <vector>
namespace sdb {
    template <class T>
    class span {
    public:
        span() = default;
        span(T* data, std::size_t size) : data_(data), size_(size) {}
        span(T* data, T* end) : data_(data), size_(end - data) {}
        template <class U>
        span(const std::vector<U>& vec) : data_(vec.data()), size_(vec.size()) {}

        T* begin() const { return data_; }
        T* end() const { return data_ + size_; }
        std::size_t size() const { return size_; }
        T& operator[](std::size_t n) { return *(data_ + n); }

    private:
        T* data_ = nullptr;
        std::size_t size_ = 0;
    };
}
```

这个 `span` 类型有四个构造函数：一个默认构造函数（让 span 为空）、一个接受起始指针和大小的构造函数、一个接受起始指针和结束指针的构造函数，以及一个接受 `std::vector` 的构造函数。我们把接受 `std::vector` 的构造函数写成带独立模板参数的模板函数，而不是用 `std::vector<T>`，这是因为，举例来说，我们经常需要用 `std::vector<std::byte>` 去初始化一个 `sdb::span<const std::byte>`，而这两个类型并不完全匹配。这个类型的其余部分相当直白：它保存必要的信息，并允许用户取出 span 的元素、起始指针、结束指针和大小。

现在我们可以在 `sdb/include/libsdb/process.hpp` 中声明 `read_memory` 和 `write_memory`：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        std::vector<std::byte> read_memory(virt_addr address, std::size_t amount) const;
        void write_memory(virt_addr address, span<const std::byte> data);
        --snip--
    };
}
```

`read_memory` 函数接受一个要读取的虚拟地址和要读取的字节数，并以 `std::vector` 形式返回所请求的内存。`write_memory` 函数接受一个要写入的虚拟地址，以及一个表示待写数据的 `span<const std::byte>`。`span<const std::byte>` 里的 `const` 部分保证我们不会意外修改 span 所指向的数据。

在 `sdb/src/process.cpp` 中实现它们，先从 `read_memory` 开始：

```cpp
#include <sys/uio.h>

std::vector<std::byte>
sdb::process::read_memory(
      virt_addr address, std::size_t amount) const {
    std::vector<std::byte> ret(amount);

    iovec local_desc{ ret.data(), ret.size() };
    std::vector<iovec> remote_descs;
    while (amount > 0) {
        auto up_to_next_page = 0x1000 - (address.addr() & 0xfff);
        auto chunk_size = std::min(amount, up_to_next_page);
        remote_descs.push_back({ reinterpret_cast<void*>(address.addr()), chunk_size });
        amount -= chunk_size;
        address += chunk_size;
    }

    if (process_vm_readv(pid_, &local_desc, /*liovcnt=*/1,
          remote_descs.data(), /*riovcnt=*/remote_descs.size(), /*flags=*/0) < 0) {
        error::send_errno("Could not read process memory");
    }
    return ret;
}
```

我们先用足够的空间初始化一个 `std::vector`，以容纳将要读出的数据。`process_vm_readv` 函数负责执行内存读取，它把数据传输所涉及的内存描述符作为 `iovec` 类型的参数传入。这个类型封装了指向缓冲区的指针和缓冲区的大小。数据应被复制进的内存（也就是本地描述符，local descriptor）的描述符，其实就是 `ret` 向量的数据和大小。数据应被复制出的内存（也就是远程描述符，remote descriptor）的描述符要稍微复杂一些。我们希望客户端代码能够请求大量数据，其数量可能超过从被调试进程（inferior）那里实际能读出的范围，并且对于能访问到的数据都要返回。例如，如果我们想从被调试进程（inferior）读一个 Linux 文件路径，它最大可能有 4KiB 那么大，但也许这个路径其实只有 12 字节，而紧跟在路径后面的内存页对被调试进程（inferior）是不可访问的。我们仍然应该返回那 12 个有效字节。`process_vm_readv` 函数确实支持部分内存传输，但是，如果单个 `iovec` 描述符对应的读取中任一部分失败，那么整个描述符都不会复制任何数据。因此，我们要创建一个描述符向量，并沿着内存页边界（假设是 4KiB 的页，这是 x64 上的默认大小）切分待复制的数据范围。我们把这个向量传给 `process_vm_readv`。

我们还传入想要读取的进程的 PID、我们传入的本地和远程描述符的数量（两种情况下都是 1），以及一个用于额外标志的参数。由于截至本书写作时这些标志还不存在，我们传 0。如果 `process_vm_readv` 失败，它会返回 -1 并设置 `errno`，所以我们要确保处理这个可能的错误。

`write_memory` 函数要稍微复杂一些。因为 `ptrace` 一次只能恰好写入 8 字节，如果我们想写入的字节数不能被 8 整除，就可能会意外覆盖某些数据。在这种情况下，我们需要从目标地址读出 8 字节，把数据复制到这 8 字节的开头，然后再写回去：

```cpp
#include <libsdb/bit.hpp>

void sdb::process::write_memory(
    virt_addr address, span<const std::byte> data) {
    std::size_t written = 0;
    while (written < data.size()) { ❶
        auto remaining = data.size() - written;
        std::uint64_t word;
        if (remaining >= 8) { ❷
            word = from_bytes<std::uint64_t>(data.begin() + written);

        }
        else { ❸
            auto read = read_memory(address + written, 8);
            auto word_data = reinterpret_cast<char*>(&word);
            std::memcpy(word_data, data.begin() + written, remaining);
            std::memcpy(word_data + remaining, read.data() + remaining, 8 - remaining);
        }
        if (ptrace(PTRACE_POKEDATA, pid_, address + written, word) < 0) {
            error::send_errno("Failed to write memory");
        }
        written += 8;
    }
}
```

我们循环，直到把调用者给的全部数据都写完 ❶。循环的每一轮都向被调试进程（inferior）写入 8 字节。我们根据已经写入的量计算出还剩余多少数据，并声明一个 `word` 变量，用来在本次迭代中保存要写入的数据。如果还剩至少 8 字节，我们就从给定缓冲区的开头写入接下来的 8 字节 ❷。否则，我们需要处理部分内存写入这种特殊情况 ❸。为此，我们先读出将要写入的 8 字节，再把指向 `word` 的指针转型为 `char*`，以便对其使用 `memcpy`。接着，我们把剩余的数据复制到 `word_data` 的开头，后面再跟上我们不想覆盖的那些字节。最后，我们用 `PTRACE_POKEDATA` 请求调用 `ptrace`，把接下来的 8 字节写入被调试进程（inferior），处理任何错误，并记录我们已经又写了 8 字节，于是循环开始考虑接下来的 8 字节。

我们还要写一个叫 `read_memory_as` 的便捷辅助函数，它把一块内存当作给定类型的对象来读。把这段代码加到 `sdb/include/libsdb/process.hpp`：

```cpp
#include <libsdb/bit.hpp>

namespace sdb {
    class process {
    public:
        --snip--
        template <class T>
        T read_memory_as(virt_addr address) const {
            auto data = read_memory(address, sizeof(T));
            return from_bytes<T>(data.data());
        }
        --snip--
    };
}
```

这个函数模板有一个模板参数，用来指定内存应被转换成的类型。它从给定地址读取等于该类型大小的那么多内存，然后把得到的字节转换成给定类型。由于这是个模板，我们必须在头文件中实现它，而不是在实现文件里。

### 把内存操作暴露给用户

现在我们来支持命令行上的内存操作。在 `sdb/tools/sdb.cpp` 的 `handle_command` 中添加一个新命令：

```cpp
--snip--
else if (is_prefix(command, "memory")) {
    handle_memory_command(*process, args);
}
--snip--
```

我们将支持三个子命令：`memory read <address>`，从该地址读取不定量的数据（默认 32 字节）；`memory read <address> <number of bytes>`，从该地址读取指定数量的字节；以及 `memory write <address> <values>`，把给定的值写入给定地址。

把 `handle_memory_command` 实现成真正执行读写的函数的一个简单封装：

```cpp
namespace {
    void handle_memory_command(
          sdb::process& process,
          const std::vector<std::string>& args) {
        if (args.size() < 3) {
            print_help({ "help", "memory" });
            return;
        }
        if (is_prefix(args[1], "read")) {
            handle_memory_read_command(process, args);
        }
        else if (is_prefix(args[1], "write")) {
            handle_memory_write_command(process, args);
        }
        else {
            print_help({ "help", "memory" });
        }
    }
}
```

和往常一样，如果用户给出的参数不符合预期，我们就调用 `print_help`。否则，我们把参数转发给接下来要写的 `handle_memory_read_command` 或 `handle_memory_write_command` 函数之一。

我们先从 `handle_memory_read_command` 入手。实现这个函数需要很多步骤，所以我们一块一块来做，先从参数解析开始：

```cpp
namespace {
    void handle_memory_read_command(
          sdb::process& process,
          const std::vector<std::string>& args) {
        auto address = sdb::to_integral<std::uint64_t>(args[2], 16);
        if (!address) sdb::error::send("Invalid address format");

        auto n_bytes = 32;
        if (args.size() == 4) {
            auto bytes_arg = sdb::to_integral<std::size_t>(args[3]);
            if (!bytes_arg) sdb::error::send("Invalid number of bytes");
            n_bytes = *bytes_arg;
        }

        --snip--
        auto data = process.read_memory(sdb::virt_addr{ *address }, n_bytes);

        --snip--
        for (std::size_t i = 0; i < data.size(); i += 16) {
            auto start = data.begin() + i;
            auto end = data.begin() + std::min(i + 16, data.size());
            fmt::print("{:#016x}: {:02x}\n",
                *address + i, fmt::join(start, end, " "));
        }
    }
}
```

我们解析用户想要读取的地址，如果解析失败就抛出错误。然后我们尝试解析用户想读取的字节数。如果他们没有指定数量，我们就用默认的 32。为了执行数据读取，我们调用 `sdb::process::read_memory`：

最后，我们把内存打印出来。我们会以每次 16 字节为一行，用十六进制打印数据，像这样：

```text
sdb> mem read 0x000055555555515b
0x0055555555515b: cc f0 fe ff ff b8 00 00 00 00 5d c3 00 f3 0f 1e
0x0055555555516b: fa 48 83 ec 08 48 83 c4 08 c3 00 00 00 00 00 00
```

我们写一个循环来把内存分批，并用 `fmt::print` 把每一批按所需格式打印出来：

我们每次以 16 字节为一批遍历数据，并计算出要打印的范围的起始和结束位置。计算数据的结尾时，我们把数据的起始位置偏移 `i+16` 和总数据大小中较小的那个值。这样可以保证：如果字节数不能被 16 整除，`end` 不会指向数据末尾之外。然后我们调用 `fmt::print`。`{:#016x}` 说明符以十六进制打印地址，带前导 `0x`，并补齐到 16 个字符。`{:02x}` 说明符以十六进制打印每个字节的值，不带前导 `0x`，并补齐到两个字符。最后，`fmt::join` 让第二个说明符应用到给定范围里的每个元素，元素之间用给定的分隔符（在我们的例子中是一个空格）隔开。

现在来实现 `handle_memory_write_command`。写内存时，我们期望输入是十六进制值的形式，以逗号分隔并包在方括号里，比如 `mem write 0x555555555156 [0xff,0xff]`。这本质上就是 `parse_vector` 函数的思路，只有一个关键区别：我们应该一直读取值，直到遇到 `]` 字符，然后返回一个 `std::vector<std::byte>`。我们来在 `sdb/libsdb/include/parse.hpp` 里写一个完成这件事的 `parse_vector` 重载：

```cpp
namespace sdb {
    inline auto parse_vector(
          std::string_view text) {
        auto invalid = [] { sdb::error::send("Invalid format"); };

        std::vector<std::byte> bytes;
        const char* c = text.data();

        if (*c++ != '[') invalid();

        while (*c != ']') {
            auto byte = sdb::to_integral<std::byte>({ c, 4 }, 16);
            bytes.push_back(byte.value());
            c += 4;

            if (*c == ',') ++c;
            else if (*c != ']') invalid();
        }

        if (++c != text.end()) invalid();

        return bytes;
    }
}
```

我们定义一个简单的 lambda，以便简洁地抛出错误。然后我们定义一个向量来保存解析出的字节，并取出数据的第一个字符。如果它不是左方括号，输入就非法，于是我们抛出错误。做完这个检查之后，我们进入循环，读取字节和逗号，直到遇到右方括号。每一轮迭代里，我们把四个字符（例如 `0xff`）解析成一个字节，把 `c` 指针移过这段数据，然后确保接下来要么是一个逗号，要么是一个右方括号。我们检查已经消费掉了参数里的全部文本，然后返回解析出来的字节。

`handle_memory_write_command` 函数随后解析输入并调用 `process.write_memory`：

```cpp
namespace {
    void handle_memory_write_command(
          sdb::process& process,
          const std::vector<std::string>& args) {
        if (args.size() != 4) {
            print_help({ "help", "memory" });
            return;
        }

        auto address = sdb::to_integral<std::uint64_t>(args[2], 16);
        if (!address) sdb::error::send("Invalid address format");

        auto data = sdb::parse_vector(args[3]);
        process.write_memory(
            sdb::virt_addr{ *address }, { data.data(), data.size() });
    }
}
```

如果调用者传入的参数数量不对，我们就打印一条帮助信息。否则，我们解析要写入的地址和数据向量，然后调用 `process.write_memory` 把数据写入被调试进程（inferior）。

最后，我们给 `print_help` 加一些帮助文本：

```cpp
--snip--
if (args.size() == 1) {
    std::cerr << R"(Available commands:
  breakpoint - Commands for operating on breakpoints
  continue     - Resume the process
  memory       - Commands for operating on memory
  register     - Commands for operating on registers
  step         - Step over a single instruction
)";
}
--snip--
else if (is_prefix(args[1], "memory")) {
    std::cerr << R"(Available commands:
  read <address>
  read <address> <number of bytes>
  write <address> <bytes>
)";
}
--snip--
```

你可以用 `reg_read` 程序来测试这些内存操作。启动程序，恢复执行直到它陷入（trap），然后往程序计数器（program counter）所指向的位置写一些随机字节。接着恢复执行，看着进程因为一条非法指令而终止：

```text
$ tools/sdb test/targets/reg_read
Launched process with PID 24233
sdb> c
Process 22092 stopped with signal TRAP at 0x555555555156
sdb> mem read 0x555555555156
0x00555555555156: 41 b5 2a 48 c7 c0 3e 00 00 00 4c 89 e7 48 c7 c6
0x00555555555166: 05 00 00 00 0f 05 49 bd 11 ba 5e ba 00 00 00 00
sdb> mem write 0x555555555156 [0xff,0xff]
sdb> mem read 0x555555555156
0x00555555555156: ff ff 2a 48 c7 c0 3e 00 00 00 4c 89 e7 48 c7 c6
0x00555555555166: 05 00 00 00 0f 05 49 bd 11 ba 5e ba 00 00 00 00
sdb> c
Process 24233 stopped with signal ILL at 0x555555555156
sdb>
```

先沉浸在你们邪恶的内存恶作剧的荣光里陶醉一分钟，然后准备写一些测试吧。

### 测试内存操作

我们来写一个内存可读可写的小测试程序。为了测试读取，我们会创建一个内容已知的局部整型变量，并把它的地址写到 stdout。然后，在调试器里，我们会读取那个地址处的内存，并确保得到的值与代码里的值一致。创建一个 `sdb/test/targets/memory.cpp` 文件，内容如下：

```cpp
#include <cstdio>
#include <sys/signal.h>
#include <unistd.h>

int main() {
    unsigned long long a = 0xcafecafe;
    auto a_address = &a;

    write(STDOUT_FILENO, &a_address, sizeof(void*));
    fflush(stdout);

    raise(SIGTRAP);
}
```

我们定义一个值为 `0xcafecafe` 的整型变量并取出它的地址；然后用 `write` 系统调用把它写到 stdout。我们刷新流，这样调试器一定能收到这个消息，并通过陷入（trap）来通知调试器。

和往常一样，把下面这行加到 `sdb/test/targets/CMakeLists.txt` 文件：

```cmake
--snip--
add_test_cpp_target(memory)
--snip--
```

然后，给 `sdb/test/tests.cpp` 加一个测试：

```cpp
TEST_CASE("Reading and writing memory works", "[memory]") {
    bool close_on_exec = false;
    sdb::pipe channel(close_on_exec);
    auto proc = process::launch("targets/memory", true, channel.get_write());
    channel.close_write();

    proc->resume();
    proc->wait_on_signal();

    auto a_pointer = from_bytes<std::uint64_t>(channel.read().data());
    auto data_vec = proc->read_memory(virt_addr{ a_pointer }, 8);
    auto data = from_bytes<std::uint64_t>(data_vec.data());
    REQUIRE(data == 0xcafecafe);
}
```

我们启动测试程序，并用一个管道替换它的 stdout，这样我们就能读到程序打印出来的指针。接着，我们恢复进程执行并等待它陷入（trap）；然后解析程序打印到管道里的指针，读取该指针所指内存地址处的数据，并确保它是我们期望的值（`0xcafecafe`）。这个测试应当通过。

为了测试写入，我们会创建一个局部字符数组，把它的地址打印到 stdout，并在调试器里把一个字符串写入这个地址。测试会把该字符串打印到 stdout，并确认我们在调试器里收到了同样的字符串。

把下面这段加到已有的 `sdb/test/targets/memory.cpp` 文件：

```cpp
int main() {
    --snip--
    char b[12] = { 0 };
    auto b_address = &b;
    write(STDOUT_FILENO, &b_address, sizeof(void*));
    fflush(stdout);
    raise(SIGTRAP);

    printf("%s", b);
}
```

我们声明一个全零的数组，调试器会往里写数据。和上一个测试一样，我们打印这个数组的地址、刷新 stdout，然后陷入（trap）。最后，我们打印数组的内容——调试器会在恢复进程执行之前写入这些内容。

接下来，修改测试，完成所需的其余步骤：

```cpp
TEST_CASE("Reading and writing memory works", "[memory]") {
    --snip--
    proc->resume();
    proc->wait_on_signal();

    auto b_pointer = from_bytes<std::uint64_t>(channel.read().data());
    proc->write_memory(
        virt_addr{ b_pointer }, { as_bytes("Hello, sdb!"), 12 });

    proc->resume();
    proc->wait_on_signal();

    auto read = channel.read();
    REQUIRE(to_string_view(read) == "Hello, sdb!");
}
```

我们恢复进程执行，并等待它在写入 stdout 后陷入（trap）。然后我们从管道里读出 `b` 变量的地址，并把 `Hello, sdb!` 写入那块内存。最后，我们再次恢复进程执行，并确保它把该字符串打印出来。

如果运行测试，你应该会看到：

```text
All tests passed (66 assertions in 17 test cases)
```

为你成功实现了这么多功能而自我庆祝一下吧！不妨小小地庆祝一番。等庆祝完了，就该进入反汇编了。

### 反汇编

既然我们已经能读取内存、也能读取指令指针（instruction pointer），那么在用户停在断点上时，打印出被调试进程（inferior）的汇编代码的文本表示就已经成为可能。我们可以把从当前指令指针（instruction pointer）开始的原始二进制指令，喂给一个能解码它们的工具，让它吐出汇编代码。这样的工具我们称之为反汇编器（disassembler）。

写一个 x64 反汇编器远远超出了本书的范围；这个主题本身就能写满一整本书。x64 的指令编码非常复杂，包含数量庞大的指令。如果你对编码格式感兴趣，可以去读 OSDev.org 维基上的「X86-64 Instruction Encoding」一文：https://wiki.osdev.org/X86-64_Instruction_Encoding。

本书使用 Zydis 库来做反汇编，因为它非常轻量，而且也能支持指令编码。Zydis 有几个接口相当不同的版本；我用的是第 4 版。如果你不想往项目里再加依赖，也可以改用 `binutils` 自带的 `libopcodes`。不过要提醒你，它几乎完全没有文档。

把 Zydis 加到 `sdb/vcpkg.json`：

```json
{
    "dependencies": ["libedit", "catch2", "fmt", "zydis"]
}
```

在 `sdb/CMakeLists.txt` 里，`find_package` 查找 `fmt` 的那句下面，找到这个包：

```cmake
--snip--
find_package(fmt CONFIG REQUIRED)
find_package(zydis CONFIG REQUIRED)
--snip--
```

然后在 `sdb/src/CMakeList.txt` 里链接它，并把 `disassembler.cpp` 作为源文件加进去（我们马上就要写这个文件）：

```cmake
add_library(libsdb ... disassembler.cpp)
target_link_libraries(libsdb PRIVATE Zydis::Zydis)
```

如果你照着第 5 页的「Making the Dependencies Accessible」做了，并希望保持安装 `libsdb`、让依赖库能通过 CMake 轻松使用它的能力，你就需要为 `libsdb` 添加一个 CMake 配置文件，并把 Zydis 设为依赖。关于这个过程的细节，请参阅 *An Introduction to Modern CMake* 的「Installing」一章（https://cliutils.gitlab.io/modern-cmake/chapters/install/installing.html）。

把 `disassembler.cpp` 加到已有的 `add_library` 调用里，并写一个新的 `target_link_libraries` 调用来链接 Zydis。我们不会在公共头文件里暴露 Zydis 的任何代码；我们只在构建时需要它，所以使用 PRIVATE 可见性。

我们把反汇编封装进一个 `sdb::disassembler` 类型。创建一个新文件 `sdb/include/libsdb/disassembler.hpp`，内容如下：

```cpp
#ifndef SDB_DISASSEMBLER_HPP
#define SDB_DISASSEMBLER_HPP

#include <libsdb/process.hpp>
#include <optional>

namespace sdb {
    class disassembler {
        struct instruction {
            virt_addr address;
            std::string text;
        };

    public:
        disassembler(process& proc) : process_(&proc) {}

        std::vector<instruction> disassemble(
              std::size_t n_instructions,
              std::optional<virt_addr> address = std::nullopt);

    private:
        process* process_;
    };
}

#endif
```

我们新的 `sdb::disassembler` 类型有一个嵌套的 `instruction` 类型，它保存指令的字符串表示，以及对应的二进制指令所存放的内存地址。构造函数接受一个 `sdb::process` 的引用并保存指向它的指针。`disassemble` 函数接受一个要反汇编的指令数量，以及一个可选的、用于反汇编的起始地址；默认情况下，它使用当前的程序计数器（program counter）值。

在新建的 `sdb/src/disassembler.cpp` 文件里实现 `disassemble`。函数开头先创建一个 `std::vector`，并为全部指令预留足够内存：

```cpp
#include <Zydis/Zydis.h>
#include <libsdb/disassembler.hpp>

std::vector<sdb::disassembler::instruction> sdb::disassembler::disassemble(
      std::size_t n_instructions,
      std::optional<virt_addr> address) {
    std::vector<instruction> ret;
    ret.reserve(n_instructions);

    --snip--
    if (!address) {
        address.emplace(process_->get_pc());
    }
    auto code = process_->read_memory(*address, n_instructions * 15);
```

如果用户没有提供要反汇编的地址，我们就默认用程序计数器（program counter）所指向的位置。我们需要从那个地址读一块内存，但 x64 指令的大小并不都一样，所以我们不知道需要读多少内存。我们可以选择一次读一小块，如果用于反汇编的字节用完了就再读更多。不过，最大的 x64 指令是 15 字节，所以如果我们读 `n_instructions * 15` 这么多，就一定能有足够的空间来反汇编 `n_instructions` 条指令——只要内存里还剩那么多指令。

然后，在还没耗尽待解码的指令、也没解码满 `n_instructions` 条之前，我们不断解码下一条指令并把它压回 `ret`：

```cpp
--snip--
ZyanUSize offset = 0;
ZydisDisassembledInstruction instr;

while (ZYAN_SUCCESS(ZydisDisassembleATT(
    ZYDIS_MACHINE_MODE_LONG_64, address->addr(),
    code.data() + offset, code.size() - offset, &instr))
    and n_instructions > 0)
{
    ret.push_back(instruction{ *address, std::string(instr.text) });
    offset += instr.info.length;
    *address += instr.info.length;
    --n_instructions;
}

return ret;
```

`ZYAN_SUCCESS` 宏检查对 `ZydisDisassembleATT` 的调用是否成功。我们进入循环，调用 `ZydisDisassembleATT` 把反汇编出的指令信息填进 `instr`。然后，我们往返回向量里压回一个新的 `sdb::disassembler::instruction`，它记录了这条指令的地址以及其文本形式的字符串。最后，我们更新记账用的那些变量。

现在我们可以把这个功能暴露给用户了。我们会用两种方式：在被调试进程（inferior）停下时打印反汇编，以及提供一个显式的 `disassemble` 命令。在 `sdb/tools/sdb.cpp` 里，添加一个 `print_disassembly` 函数，把一些代码打印到控制台：

```cpp
#include <libsdb/disassembler.hpp>

namespace {
    void print_disassembly(sdb::process& process,
          sdb::virt_addr address, std::size_t n_instructions) {
        sdb::disassembler dis(process);
        auto instructions = dis.disassemble(n_instructions, address);
        for (auto& instr : instructions) {
         ❶ fmt::print("{:#018x}: {}\n", instr.address.addr(), instr.text);
        }
    }
}
```

我们创建一个反汇编器对象，从给定地址反汇编出所请求数量的指令，然后连同它们的地址一起打印所有这些指令。`:#018x` 说明符 ❶ 以十六进制打印地址，并加上足够的填充，以保证输出在竖直方向上对齐。

`continue` 和 `step` 命令都应该在 `wait_on_signal` 返回之后反汇编指令。我们把这个行为提取到一个 `handle_stop` 函数里：

```cpp
namespace {
    void handle_stop(sdb::process& process, sdb::stop_reason reason) {
        print_stop_reason(process, reason);
        if (reason.reason == sdb::process_state::stopped) {
            print_disassembly(process, process.get_pc(), 5);
        }
    }
}
```

我们打印停止原因；然后，如果进程是因为信号而停止的，就从程序计数器（program counter）开始打印五行反汇编。我们从 `handle_command` 里的 `continue` 和 `step` 命令处理函数中调用这个函数：

```cpp
--snip--
if (is_prefix(command, "continue")) {
    process->resume();
    auto reason = process->wait_on_signal();
    handle_stop(*process, reason);
}
else if (is_prefix(command, "step")) {
    auto reason = process->step_instruction();
    handle_stop(*process, reason);
}
--snip--
```

然后，我们添加一个新命令：

```cpp
--snip--
else if (is_prefix(command, "disassemble")) {
    handle_disassemble_command(*process, args);
}
--snip--
```

我们支持两个可选标志：

```text
disassemble -c <n_instructions> -a <address>
```

它们的默认值分别是五条指令和当前的程序计数器（program counter）值。先用这些默认值开始实现 `handle_disassemble_command` 函数：

```cpp
namespace {
    void handle_disassemble_command(
      sdb::process& process, const std::vector<std::string>& args) {

        auto address = process.get_pc();
        std::size_t n_instructions = 5;
```

我们然后遍历其余的参数，用用户给出的设定填入 `address` 和 `n_instructions`：

```cpp
        --snip--
        auto it = args.begin() + 1;
        while (it != args.end()) {
            if (*it == "-a" and it + 1 != args.end()) {
                ++it;
                auto opt_addr = sdb::to_integral<std::uint64_t>(*it++, 16);
                if (!opt_addr) sdb::error::send("Invalid address format");
                address = sdb::virt_addr{ *opt_addr };
            }
            else if (*it == "-c" and it + 1 != args.end()) {
                ++it;
                auto opt_n = sdb::to_integral<std::size_t>(*it++);
                if (!opt_n) sdb::error::send("Invalid instruction count");
                n_instructions = *opt_n;
            }
            else {
                print_help({ "help", "disassemble" });
                return;
            }
        }
```

我们遍历这些参数，检查用户传了哪个标志并解析对应的类型。如果我们遇到没预料到的参数，或者解析整数失败，就抛出异常。接下来，我们调用反汇编器：

```cpp
        --snip--
        print_disassembly(process, address, n_instructions);
    }
```

最后，我们给这个命令在 `print_help` 里加上帮助信息：

```cpp
--snip--
if (args.size() == 1) {
    std::cerr << R"(Available commands:
  breakpoint - Commands for operating on breakpoints
  continue     - Resume the process
  disassemble - Disassemble machine code to assembly
  memory       - Commands for operating on memory
  register     - Commands for operating on registers
  step         - Step over a single instruction
)";
}
--snip--
else if (is_prefix(args[1], "disassemble")) {
    std::cerr << R"(Available options:
      -c <number of instructions>
      -a <start address>
)";
}
--snip--
```

不过，如果你用断点测试这段新代码，可能会遇到一个问题：

```text
$ tools/sdb test/targets/hello_sdb
Launched process with PID 3479
sdb> break set 0x55555555515b
sdb> c
Process 3479 stopped with signal TRAP at 0x55555555515b
0x000055555555515b: int3
```

调试器反汇编出来的唯一一条指令，就是断点所用的 `int3` 指令。在我们反汇编之前，需要把每一条这样的 `int3` 指令替换回原来的字节。我们也可以改为在读取内存之前先禁用该区域里的所有断点，但这相当浪费，因为它可能引发很多次系统调用。更好的做法是：先读出内存，再去修正那些字节。

我们要给 `sdb::process` 加一个名为 `read_memory_without_traps` 的函数。在 `sdb/include/libsdb/process.hpp` 里、紧挨着普通的 `read_memory` 函数声明它：

```cpp
--snip--
std::vector<std::byte> read_memory(
    virt_addr address, std::size_t amount) const;
std::vector<std::byte> read_memory_without_traps(
    virt_addr address, std::size_t amount) const;
--snip--
```

在 `sdb/src/process.cpp` 里实现这个函数。我们先假设已经有一个叫 `sdb::stoppoint_collection::get_in_region` 的函数，能给出两个地址之间的停止点（stop point）列表：

```cpp
std::vector<std::byte>
sdb::process::read_memory_without_traps(
      virt_addr address, std::size_t amount) const {
    auto memory = read_memory(address, amount);
    auto sites = breakpoint_sites_.get_in_region(
        address, address + amount);
    for (auto site : sites) {
        if (!site->is_enabled()) continue;
        auto offset = site->address() - address.addr();
        memory[offset.addr()] = site->saved_data_;

    }
    return memory;
}
```

我们先读取所请求的内存，然后取得该区域内的断点位点（site）列表。对于每个已启用的位点，我们都把断点所设内存地址处的 `int3` 指令，替换成该地址原来的数据。

接下来，把 `get_in_region` 函数加到 `sdb/include/libsdb/stoppoint_collection.hpp`：

```cpp
namespace sdb {
    template <class Stoppoint>
    class stoppoint_collection {
    public:
        --snip--
        std::vector<Stoppoint*> get_in_region(
            virt_addr low, virt_addr high) const;
        --snip--
    };
}
```

在同一个头文件里实现这个函数：

```cpp
namespace sdb {
    template <class Stoppoint>
    std::vector<Stoppoint*> stoppoint_collection<Stoppoint>::get_in_region(
          virt_addr low, virt_addr high) const {
        std::vector<Stoppoint*> ret;
        for (auto& site : stoppoints_) {
            if (site->in_range(low, high)) {
                ret.push_back(&*site);
            }
        }
        return ret;
    }
}
```

我们遍历这些停止点（stop point），把地址落在给定范围内的点的指针压入一个向量，然后返回它。

最后，把 `sdb::disassembler::disassemble` 里对 `read_memory` 的调用替换成 `read_memory_without_traps`：

```cpp
--snip--
auto code = process_->read_memory_without_traps(
    *address, n_instructions * 15);
--snip--
```

现在，如果你命中之前那个同样的断点，反汇编器应该假装那个断点不存在，并返回反汇编结果：

```text
$ tools/sdb test/targets/hello_sdb
Launched process with PID 4077
sdb> break set 0x55555555515b
sdb> c
Process 4077 stopped with signal TRAP at 0x55555555515b
0x000055555555515b: call 0x0000555555555050
0x0000555555555160: mov $0x00, %eax
0x0000555555555165: pop %rbp
0x0000555555555166: ret
0x0000555555555167: add %dh, %bl
```

有时候，对用户撒点谎也无妨。

### 小结

在本章中，你给调试器增添了读写内存和反汇编机器指令的能力。在下一章中，你将实现硬件断点和数据观察点（watchpoint）。

### 自测题

1. 和其他读写内存的方式相比，`PTRACE_PEEKDATA` 和 `PTRACE_POKEDATA` 命令有哪些缺点？
2. 反汇编器（disassembler）的工作是什么？
3. 最大的 x64 指令有多大（以字节计）？

（答案见附录）


## 第 9 章　硬件断点与观察点

> 本章对应原书第 185–212 页。

从灯塔向外眺望
我看见海水撞击礁石
呼吸着咸涩的空气
任时光停驻。

第 7 章里，你学习了软件断点（software breakpoint），也就是用陷阱指令替换当前正在执行的代码来创建的断点。软件断点有个近亲，住在离你的 CPU 更近的地方：硬件断点（hardware breakpoint），它是通过直接向寄存器写入数值来设置的。本章中，你将学习 x64 如何管理硬件断点，并为你的调试器加上对它们的支持。

我们还可以复用创建硬件断点所用的同一组寄存器来创建观察点（watchpoint）。观察点有点像断点，但它不是在执行某个特定地址时触发，而是在该地址被读取或写入时触发。本章还会带你一步步地为调试器加上对观察点的支持。

### 调试寄存器

在 x64 上，设置和追踪硬件断点需要与调试寄存器（debug register）打交道，这些寄存器被命名为 DR0 到 DR15：

```text
DR0    Breakpoint address #0
DR1    Breakpoint address #1
DR2    Breakpoint address #2
DR3    Breakpoint address #3
DR4    Obsolete alias for DR6
DR5    Obsolete alias for DR7
DR6    Debug status register
DR7    Debug control register
DR8–15    Reserved for processor use
```

我们一次只能设置 4 个硬件断点，而且必须把要断下的地址写入 DR0 到 DR3 这些寄存器。状态寄存器（DR6）最低的 4 个比特，依次对应上述各个寄存器。如果代码触发了其中某个地址上的硬件断点，DR6 里对应的比特就会被置为 1。例如，触发 DR2 中保存的地址对应的断点，就会把 DR6 的第三个比特置位。

接下来我们看看控制寄存器 DR7 的位布局，从最低有效位开始：

```text
0     Local DR0 breakpoint enabled
1     Global DR0 breakpoint enabled
2     Local DR1 breakpoint enabled
3     Global DR1 breakpoint enabled
4     Local DR2 breakpoint enabled
5     Global DR2 breakpoint enabled
6     Local DR3 breakpoint enabled
7     Global DR3 breakpoint enabled
8–15     Reserved/not relevant to us
16–17     Conditions for DR0
18–19     Byte size of DR0 breakpoint
20–21     Conditions for DR1
22–23     Byte size of DR1 breakpoint
24–25     Conditions for DR2
26–27     Byte size of DR2 breakpoint
28–29     Conditions for DR3
30–31     Byte size of DR3 breakpoint
```

那些「本地（local）」和「全局（global）」断点比特，在任务切换（task switch）时的行为有所不同。你的操作系统会不停地在不同的进程之间切换，制造出系统上所有进程都在同时运行的假象。本地硬件断点本应只影响当前正在运行的进程，而全局硬件断点则应当作用于所有进程。然而在 Linux 上，本地和全局断点实际上做的是同一件事，并且以「本地」模式工作。当你想到这么一个场景：在调试你那个撸猫工具时，如果设置了一个全局硬件断点，可能会导致你的文字处理器卡死（这显然不是我们想要的行为），这种选择就说得通了。

条件（condition）比特让我们可以在某个程序读取或写入某个地址，以及该地址被执行时，让进程停下来。设置断点时，我们只会用到「指令执行」这一选项，但实现观察点时，我们会用到写入和读取断点。下面是条件比特的含义：

```text
00b    Instruction execution only
01b    Data writes only
10b    I/O reads and writes (generally unsupported)
11b    Data reads and writes
```

最后，大小（size）字段让我们可以定义观察点要监视多少数据。对于指令执行类的断点，我们必须把这个字段设为 1 字节（00b）。下面是可能的取值：

```text
00b    1 byte
01b    2 bytes
10b    8 bytes
11b    4 bytes
```

理论铺垫已经说完，我们可以开始实现硬件断点了。

### 实现硬件断点

我们需要同时支持硬件断点的设置和清除。这些操作都要求对调试寄存器进行读写。不过在此之前，我们需要先扩展 `sdb::breakpoint_site` 类型，以便追踪硬件断点。

#### 跟踪

在底层，我们需要一种方式来追踪某个断点位点（breakpoint site）究竟应该使用硬件断点还是软件断点。我们给 `sdb::breakpoint_site` 加上一个字段来做这件事。顺便，我们还会再加一个字段来追踪某个断点是否用于内部用途，因为调试器自身会用到断点来实现诸如源码级单步（source-level stepping）和共享库追踪之类的功能。把这些加到 `sdb/include/libsdb/breakpoint_site.hpp`：

```cpp
namespace sdb {
    class breakpoint_site {
    public:
        --snip--
        bool is_hardware() const { return is_hardware_; }
        bool is_internal() const { return is_internal_; }

    private:
        breakpoint_site(
             process& proc, virt_addr address,
             bool is_hardware = false, bool is_internal = false);

        --snip--
        bool is_hardware_;
        bool is_internal_;
      ❶ int hardware_register_index_ = -1;
    };
}
```

我们添加了数据成员来追踪是否应当用硬件断点来设置断点位点，以及该断点是否用于内部用途。我们还添加了用于获取这些成员的取值的成员函数，并给构造函数加上了相应的参数（两者都默认值为 `false`）。最后，我们添加了一个 `hardware_register_index` 成员，用来追踪该硬件断点正在使用的调试寄存器的索引 ❶。

在 `sdb/src/breakpoint_site.cpp` 中，更新构造函数调用以初始化这些新字段：

```cpp
sdb::breakpoint_site::breakpoint_site(
    process& proc, virt_addr address, bool is_hardware, bool is_internal)
    : process_{ &proc }, address_{ address }, is_enabled_{ false },
    saved_data_{}, is_hardware_{ is_hardware },
    is_internal_{ is_internal } {
    id_ = is_internal_ ? -1 : get_next_id();
}
```

我们初始化了 `is_hardware_` 和 `is_internal_`。我们还根据 `is_internal_` 是否为真来设置位点 ID。内部断点得到的 ID 是 -1。

`sdb::process::read_memory_without_traps` 函数应当忽略硬件断点。像下面这样修改该函数：

```cpp
std::vector<std::byte>
sdb::process::read_memory_without_traps(
      virt_addr address, std::size_t amount) const {
    --snip--
    for (auto site : sites) {

        if (!site->is_enabled() or site->is_hardware()) continue;
        --snip--
    }
    --snip--
}
```

我们在已有的 `if` 语句中加了一个条件，使得硬件断点和被禁用的断点一样被忽略掉。

接下来，我们要修改 `breakpoint_site::enable` 和 `disable` 函数，让它们能处理硬件断点。具体的细节我们会放到本章稍后给 `sdb::process` 添加的函数里实现，但眼下，我们先假设 `sdb::process` 已经有 `set_hardware_breakpoint` 和 `clear_hardware_stoppoint` 这两个函数。 `set_hardware_breakpoint` 函数会返回我们设置断点的那个调试寄存器的索引，而 `clear_hardware_stoppoint` 会接收这个索引并清除该寄存器上的断点。像下面这样修改 `sdb/src/breakpoint_site.cpp`：

```cpp
void sdb::breakpoint_site::enable() {
    if (is_enabled_) return;

    if (is_hardware_) {
        hardware_register_index_ =
            process_->set_hardware_breakpoint(id_, address_);
    }
    else {
      ❶ --snip--
    }

    is_enabled_ = true;
}

void sdb::breakpoint_site::disable() {
    if (!is_enabled_) return;

    if (is_hardware_) {
        process_->clear_hardware_stoppoint(hardware_register_index_);
        hardware_register_index_ = -1;
    }
    else {
      ❷ --snip--
    }

    is_enabled_ = false;
}
```

在 `enable` 里对 `is_enabled_` 的检查之后，我们加入了一个检查 `is_hardware_` 的 `if...else` 块。如果这个断点位点代表的是硬件断点，我们就用断点位点 ID 和断点地址调用 `set_hardware_breakpoint`，并保存返回的寄存器索引。我们把目前函数里其余的代码（除了 `is_enabled_ = true;` 这一句）移进 `else` 块 ❶。

在 `disable` 里，我们做了类似的改动：在对 `is_enabled_` 的检查之后加了一个检查该位点是否代表硬件断点的 `if...else` 块。如果是，我们就把保存下来的寄存器索引传给 `clear_hardware_stoppoint`，并重置 `hardware_register_index_`。同样地，我们把除了最后那句对 `is_enabled_` 的赋值之外的其余代码移进 `else` 块 ❷。

在 `sdb/include/libsdb/process.hpp` 中，`create_breakpoint_site` 也应该接收一个参数，指明要创建的是硬件断点还是软件断点：

```cpp
    --snip--
    breakpoint_site& create_breakpoint_site(
        virt_addr address,
        bool hardware = false,
        bool internal = false);
    --snip--
```

在 `sdb/src/process.cpp` 中的实现，应当把这个参数转发给断点位点构造函数：

```cpp
sdb::breakpoint_site& sdb::process::create_breakpoint_site(
      virt_addr address, bool hardware, bool internal) {
    --snip--
    return breakpoint_sites_.push(
        std::unique_ptr<breakpoint_site>(
             new breakpoint_site(*this, address, hardware, internal)));
}
```

然后，`sdb/tools/sdb.cpp` 中的 `handle_breakpoint_command` 应当可选地接收一个新的 `-h` 参数，用来指定该函数应当设置一个硬件断点。像下面这样修改对 `create_breakpoint_site` 的调用：

```cpp
    if (is_prefix(command, "set")) {
        --snip--
        bool hardware = false;
        if (args.size() == 4) {
            if (args[3] == "-h") hardware = true;
            else sdb::error::send("Invalid breakpoint command argument");
        }
        process.create_breakpoint_site(
            sdb::virt_addr{ *address }, hardware).enable();
        --snip--
    }
```

你也可以用新功能的说明来更新帮助信息：

```cpp
    --snip--
    else if (is_prefix(args[1], "breakpoint")) {
        std::cerr << R"(Available commands:
list
delete <id>
disable <id>
enable <id>
set <address>
set <address> -h
)";
    }
    --snip--
```

最后，如果这个断点站位是内部的，我们就不该把它列在断点列表命令中，所以给 `handle_breakpoint_command` 加一个检查：

```cpp
namespace {
    void handle_breakpoint_command(sdb::process& process,
        --snip--
        if (is_prefix(command, "list")) {
            if (process.breakpoint_sites().empty()) {
                --snip--
            }
            else {
                fmt::print("Current breakpoints:\n");
                process.breakpoint_sites().for_each([](auto& site) {
                 ❶ if (site.is_internal()) return;
                    --snip--
                });
            }
            return;
        }
    }
}
```

在传给 `for_each` 函数的那个 lambda 开头，如果断点位点被标记为内部位点，我们就提前返回 ❶。

现在，调试器已经从命令行到数据模型，都在追踪断点的这个新属性了。不过它仍然什么都没做。接下来我们来实现前面引用过的那些函数，先从 `set_hardware_breakpoint` 开始。

#### 设置

要设置一个硬件停止点（hardware stop point），我们需要做下面这些事：

1. 在 DR 寄存器中间找一个空闲位置来放新的停止点，办法是找出一个尚未被启用的寄存器。
2. 把想要的地址写入对应的 DR 寄存器。
3. 把停止点模式和大小，编码成控制寄存器所期望的形式。
4. 在控制寄存器中，清除与所选 DR 寄存器对应的启用位、模式位和大小位。
5. 把新的比特位按位或（mask）进去。
6. 把控制寄存器的新内容写回系统。

为了方便这个过程，我们会写一个私有的 `set_hardware_stoppoint` 函数，硬件断点和观察点都会复用它。把下面的内容加到 `sdb/include/libsdb/process.hpp`：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        int set_hardware_breakpoint(
            breakpoint_site::id_type id, virt_addr address);

    private:
        --snip--
        int set_hardware_stoppoint(
             virt_addr address, /*?*/ mode, std::size_t size);
    };
}
```

那个 `mode` 参数应当表达：是在写入时触发停止点，还是在读写时都触发，或是在给定地址被执行时触发。我们在 `sdb/include/libsdb/types.hpp` 里为这个参数做一个枚举：

```cpp
namespace sdb{
    --snip--
    enum class stoppoint_mode {
        write, read_write, execute
    };
}
```

x64 架构不支持只在读取时停下来。我们可以通过追踪该地址处的值、设置一个读/写停止点、然后吞掉所有「该地址处的值发生了变化」的陷阱，来模拟这种行为。但这属于非常小众的用例，所以我就不在这里实现它了。把这个枚举填进 `set_hardware_stoppoint` 的函数签名里：

```cpp
    int set_hardware_stoppoint(
        virt_addr address, stoppoint_mode mode, std::size_t size);
```

`sdb/src/process.cpp` 中 `set_hardware_breakpoint` 的实现，应当简单地转发给 `set_hardware_stoppoint`。回想一下，执行类硬件断点的大小必须为 1：

```cpp
int sdb::process::set_hardware_breakpoint(
     breakpoint_site::id_type id, virt_addr address) {
    return set_hardware_stoppoint(address, stoppoint_mode::execute, 1);
}
```

既然簿记工作和数据传输都做完了，好玩的部分就可以开始了。我们来写 `set_hardware_stoppoint` 函数。首先，读取控制寄存器（DR7）并找一个空闲位置：

```cpp
int sdb::process::set_hardware_stoppoint(
      virt_addr address, stoppoint_mode mode, std::size_t size) {
    auto& regs = get_registers();
    auto control = regs.read_by_id_as<std::uint64_t>(
        register_id::dr7);

 ❶ int free_space = find_free_stoppoint_register(control);
```

我们读取了控制寄存器，然后用 `find_free_stoppoint_register` 函数，这个函数我们稍后会写 ❶。该函数会返回 0、1、2 或 3，取决于哪个寄存器是空闲的；如果没有空闲位置，就抛出一个异常。

接下来，把给定的地址写入你找到的空闲位置所对应的 DR 寄存器：

```cpp
    --snip--
    auto id = static_cast<int>(register_id::dr0) + free_space;
    regs.write_by_id(static_cast<register_id>(id), address.addr());
```

调试寄存器的 ID 是一个紧接着一个的：DR1 的 ID 就是紧跟在 DR0 后面的那个，依此类推。所以，我们可以把 DR0 的 ID 转换成整数，加上 `find_free_stoppoint_register` 给我们的索引，再把它转换回 `register_id`，从而算出正确的 ID。

我们再调用几个辅助函数来对模式和大小的比特进行编码：

```cpp
    --snip--
    auto mode_flag = encode_hardware_stoppoint_mode(mode);
    auto size_flag = encode_hardware_stoppoint_size(size);
```

现在，要设置正确的比特，我们必须进行一些严肃的位操作（bit twiddling）。回头看看第 186 页「调试寄存器」一节里的 DR7 编码，提醒自己需要做哪些计算。要设置正确的比特，我们会计算下面这些比特位置：

- 启用位（enable bit）位置：`free_space * 2`
- 模式位（mode bits）位置：`free_space * 4 + 16`
- 大小位（size bits）位置：`free_space * 4 + 18`

为了用正确的内容设置这些比特，我们会先把控制寄存器中相关的比特清零，再把想要写入的新比特移位到正确的位置，最后把所有的东西按位或到一起。举个例子，假设我们想在调试寄存器 2 上设置一个大小为 8 的读/写停止点。这意味着我们要把启用标志设为 1、模式标志设为 11、大小标志设为 10。

我们把这些值展开成 32 位，方便观察运算：

```text
Enable flag:     00000000 00000000 00000000 00000001
Mode flag:       00000000 00000000 00000000 00000011
Size flag:       00000000 00000000 00000000 00000010
```

现在我们把启用标志左移 `2 * 2`（即 4）位、模式标志左移 `2 * 4 + 16`（即 24）位、大小标志左移 `2 * 4 + 18`（即 26）位：

```text
Enable flag:     00000000 00000000 00000000 01000000
Mode flag:       00000011 00000000 00000000 00000000
Size flag:       00001000 00000000 00000000 00000000
```

如果我们把这些值按位或到一起，会得到下面这个结果：

```text
Result:          00001011 00000000 00000000 01000000
```

我们想把这个结果与控制寄存器按位或，但在此之前，我们需要先把相关的比特清零，以免留下旧的脏数据。我们可以生成这样一串二进制：它假设启用位、模式位和大小位全都被置为 1，把这一串的所有比特翻转，然后再把这个结果与控制寄存器做按位与。下面是一个例子，控制寄存器的内容是完全随机取的：

```text
Bitmask:         00001111 00000000 00000000 01000000
Flipped:         11110000 11111111 11111111 10111111

Control:         10001110 10111110 01011110 10101111

Reset control: 10000000 10111110 01011110 00101111
```

最后，我们把两个结果按位或到一起：

```text
Desired bits:    00001011 00000000 00000000 01000000
Control:         10000000 10111110 01011110 00101111
Result:          10001011 10111110 01011110 01101111
```

下面的清单把这个过程翻译成了 `set_hardware_stoppoint` 里的代码：

```cpp
    --snip--
    auto enable_bit = (1 << (free_space * 2));
    auto mode_bits = (mode_flag << (free_space * 4 + 16));
    auto size_bits = (size_flag << (free_space * 4 + 18));

    auto clear_mask = (0b11 << (free_space * 2))
                    | (0b1111 << (free_space * 4 + 16));
    auto masked = control & ~clear_mask;

    masked |= enable_bit | mode_bits | size_bits;
```

最后，我们写入控制寄存器的新内容并返回：

```cpp
    --snip--
    regs.write_by_id(register_id::dr7, masked);

    return free_space;
}
```

为了对模式和大小进行编码，我们用了一对 `switch` 语句：

```cpp
namespace {
    std::uint64_t encode_hardware_stoppoint_mode(
          sdb::stoppoint_mode mode) {
        switch (mode) {
        case sdb::stoppoint_mode::write: return 0b01;
        case sdb::stoppoint_mode::read_write: return 0b11;
        case sdb::stoppoint_mode::execute: return 0b00;
        default: sdb::error::send("Invalid stoppoint mode");
        }
    }

    std::uint64_t encode_hardware_stoppoint_size(
          std::size_t size) {
        switch (size) {
        case 1: return 0b00;
        case 2: return 0b01;
        case 4: return 0b11;
        case 8: return 0b10;
        default: sdb::error::send("Invalid stoppoint size");
        }
    }
}
```

这些函数负责在 `sdb::stoppoint_mode` 或大小取值，与你在第 187 页「调试寄存器」一节里看到的比特模式之间进行转换。要找第一个空闲的 DR 寄存器，我们会检查控制寄存器中与每个 DR 寄存器对应的那两个启用位，直到找出一个没有任何比特被置位的：

```cpp
namespace {
    int find_free_stoppoint_register(
          std::uint64_t control_register) {
        for (auto i = 0; i < 4; ++i) {
            if ((control_register & (0b11 << (i * 2))) == 0) {
                return i;
            }
        }
        sdb::error::send("No remaining hardware debug registers");
    }
}
```

要设置停止点，我们需要做的一切都讲完了。现在来实现硬件断点的清除。

#### 清除

清除断点的函数要简单得多，而且我们可以复用刚才做过的部分计算。在 `sdb/include/libsdb/process.hpp` 中声明它：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        void clear_hardware_stoppoint(int index);
    };
}
```

在 `sdb/src/process.cpp` 中定义这个函数：

```cpp
void sdb::process::clear_hardware_stoppoint(int index) {
    auto id = static_cast<int>(register_id::dr0) + index;
    get_registers().write_by_id(static_cast<register_id>(id), 0);

    auto control = get_registers().
         read_by_id_as<std::uint64_t>(register_id::dr7);

    auto clear_mask = (0b11 << (index * 2))
                    | (0b1111 << (index * 4 + 16));
    auto masked = control & ~clear_mask;

    get_registers().write_by_id(register_id::dr7, masked);
}
```

我们向给定索引处的 DR 寄存器写入 0，为控制寄存器算出一个清除掩码（和上一节用到的那个相同），把控制寄存器与该清除掩码的按位取反结果做按位与，再把这个值写回控制寄存器。

调试器现在支持硬件断点了！为了测试它们，我们要稍微绕个道，进入逆向工程和恶意软件的世界。

### 测试硬件断点

逆向工程的场景会大量使用硬件断点。许多恶意软件（malware）样本会在运行时修改自己的代码，这使得软件断点变得毫无用处，因为恶意软件只要随手覆盖掉调试器放在内存里用来触发断点的那个 `0xcc` 字节即可。还有些恶意软件会检测自己是否正被调试器追踪，并改变自己的行为来掩盖自己的恶行。

我们来写一点模拟的恶意软件。虽然这个程序不会做任何真正糟糕的事，但它会尝试检测自己是否正被软件断点调试，如果是，就表现得像一个规规矩矩、行为良好的程序。创建一个名为 `sdb/test/targets/anti_debugger.cpp` 的文件，里面包含一个名为 `an_innocent_function` 的函数。尽管函数名叫这个，我们却会让它做点「坏」事：

```cpp
#include <cstdio>

void an_innocent_function() {
    std::puts("Putting pineapple on pizza...");
}
```

如果你喜欢在披萨上放菠萝，那也没问题；本书是一个不评判对错的空间。你可以随意把函数的「恶意」行为换成别的什么。 `main` 函数会无限循环，每一秒调用一次 `an_innocent_function`。不过，如果它检测到了软件断点，它就会在披萨上放意大利辣香肠（pepperoni），而不是菠萝。

问题是，我们怎么检测软件断点呢？我们可以扫描 `an_innocent_function` 的代码寻找 `0xcc`，但 `0xcc` 也可能是写入某个寄存器的数据的一部分，或者是别的什么与 `int3` 指令无关的东西，所以这个方案并不完美。我们也可以反汇编这个函数并寻找 `int3` 指令，但我选一个更简单的办法：写一个基本的校验和（checksum）函数，在启动时对函数跑一遍，之后每次调用 `an_innocent_function` 时都重新计算一遍校验和。如果校验和变了，我们就知道代码被修改过。这是节哈希（section hashing）的一个简化版本——节哈希是把二进制文件中 `.text` 节（代码所在之处）的全部内容哈希一遍，并把结果嵌进二进制里，供运行时比对。

我们会在 `an_innocent_function` 正下方放一个空函数，并用一个指向它的指针来推算 `an_innocent_function` 代码的大小：

```cpp
#include <cstdio>

void an_innocent_function() {
    std::puts("Putting pineapple on pizza...");
}

void an_innocent_function_end() {}
```

校验和函数则只是把 `an_innocent_function` 的所有字节累加进单个整数：

```cpp
#include <numeric>

int checksum() {
    auto start = reinterpret_cast<volatile const char*>(
        &an_innocent_function);
    auto end = reinterpret_cast<volatile const char*>(
        &an_innocent_function_end);
    return std::accumulate(start, end, 0);
}
```

我们把指向 `an_innocent_function` 和 `an_innocent_function_end` 函数的指针转换成 `volatile const char*` ，然后把所有字节累加。我们用 `volatile` 来告诉编译器，这些字节可能随时发生变化，所以它不能通过消除任何从内存的加载来优化这段代码。最后，我们写出 `main` 函数：

```cpp
#include <unistd.h>

int main() {
    auto safe = checksum();

    while (true) {
        sleep(1);
        if (checksum() == safe) {
            an_innocent_function();
        }
        else {
            puts("Putting pepperoni on pizza...");
        }
    }
}
```

该函数首先计算 `an_innocent_function` 的校验和，并把它保存为「安全」校验和值，代表没有设置任何断点的情况。它无限循环，睡眠一秒后重新计算校验和。如果什么都没变，我们就继续往披萨上放菠萝。否则，大概有人设置了断点，于是程序就表现得很正常，改为往披萨上放意大利辣香肠。把这个测试目标加到 `sdb/test/targets/CMakeLists.txt`：

```cmake
--snip--
add_test_cpp_target(anti_debugger)
--snip--
```

我们写了一个往披萨上放菠萝的程序，但前提是没有人盯着它。最好用两个终端来测试这个程序（虽然你也可以用单个终端加上 `CTRL-Z` 凑合）。在一个终端里启动这个程序，你会看到它没完没了地往披萨上放菠萝：

```text
$ test/targets/anti_debugger
Putting pineapple on pizza...
Putting pineapple on pizza...
Putting pineapple on pizza...
Putting pineapple on pizza...
```

在另一个终端里，用 `top` 或 `ps` 找出这个进程的 PID：

```text
$ ps ax | grep anti_debugger
4327 pts/0    S+     0:00 test/targets/anti_debugger
4335 pts/2    S+     0:00 grep --color=auto anti_debugger
```

我这里 PID 是 4327。现在你要用我们在第 7 章设置软件断点时同样的算法，推算出 `an_innocent_function` 的加载地址。首先，取出代码的偏移量：

```text
$ objdump -D test/targets/anti_debugger | grep an_innocent_function
0000000000001169 <_Z20an_innocent_functionv>:
0000000000001183 <_Z24an_innocent_function_endv>:
    119a:       48 8d 05 c8 ff ff ff    lea    -0x38(%rip),%rax
    11a5:       48 8d 05 d7 ff ff ff    lea    -0x29(%rip),%rax
    11f7:       e8 6d ff ff ff          call 1169 <_Z20an_innocent_functionv>
```

这里，偏移量是 `0x1169`。然后，找出加载地址：

```text
$ cat /proc/4327/maps | grep anti_debugger | grep r-xp
55b0ce514000-55b0ce515000 r-xp 00001000 08:10 139999 anti_debugger
```

我这里，偏移量就是 `55b0ce514000 - 1000 + 1169`，也就是 `55b0ce514169`。附加到这个进程，并尝试设置一个软件断点：

```text
$ tools/sdb -p 4327
sdb> break set 0x55b0ce514169
sdb> c
```

在你那个终端里，你应该会看到程序检测到了调试器并改变了行为：

```text
Putting pineapple on pizza...
Putting pineapple on pizza...
Putting pepperoni on pizza...
Putting pepperoni on pizza...
Putting pepperoni on pizza...
```

如果你在运行着 `anti_debugger` 的终端里按下 `CTRL-Z`，它应当会陷入（trap）回调试器。然后你可以删除那个断点，并以硬件断点的形式重新设置它：

```text
Process 4327 stopped with signal TSTP at 0x7f5678fca7fa
0x00007f5678fca7fa: mov %rax, %rbp
0x00007f5678fca7fd: mov %ebp, %r15d
0x00007f5678fca800: cmp $-0x16, %ebp
0x00007f5678fca803: jnz 0x00007F5678FCA809
0x00007f5678fca805: test %bl, %bl
sdb> break delete 1
sdb> break set 0x55b0ce514169 -h
```

现在，如果你继续运行，你应该能成功地在这个狡猾的函数内部停下来：

```text
sdb> c
Process 4327 stopped with signal TRAP at 0x55b0ce514169
0x000055b0ce514169: endbr64
0x000055b0ce51416d: push %rbp
0x000055b0ce51416e: mov %rsp, %rbp
0x000055b0ce514171: lea 0x000055b0ce515004, %rax
0x000055b0ce514178: mov %rax, %rdi
```

我们想把这个进程加进自动化测试里，所以让它更容易被测一些。回到 `sdb/test/targets/anti_debugger.cpp`，我们会在 `main` 开头写出 `an_innocent_function` 的地址，然后在每条消息之后引发一个 `SIGTRAP`，而不是去睡眠。像下面这样修改 `main` 函数：

```cpp
#include <signal.h>

int main() {
    auto safe = checksum();

    auto ptr = reinterpret_cast<void*>(&an_innocent_function);
    write(STDOUT_FILENO, &ptr, sizeof(void*));
    fflush(stdout);

    raise(SIGTRAP);

    while (true) {
        if (checksum() == safe) {
            an_innocent_function();
        }
        else {
            puts("Putting pepperoni on pizza...");
        }

        fflush(stdout);
        raise(SIGTRAP);
    }
}
```

在测试里，我们本质上要把刚才手动执行的步骤自动化。我们会启动进程，读取出要在其上设置断点的函数地址，设置软件断点，然后恢复运行，并注意到程序往披萨上放了意大利辣香肠。接下来，我们会删除软件断点，在同一个地址创建一个硬件断点并继续，注意到我们命中了断点。然后我们再一次继续，注意到我们抓到程序往披萨上放菠萝：

```cpp
TEST_CASE("Hardware breakpoint evades memory checksums",
          "[breakpoint]") {
    bool close_on_exec = false;
    sdb::pipe channel(close_on_exec);
    auto proc = process::launch(
        "targets/anti_debugger", true, channel.get_write());
    channel.close_write();

    proc->resume();
    proc->wait_on_signal();

    auto func = virt_addr(
        from_bytes<std::uint64_t>(channel.read().data()));

    auto& soft = proc->create_breakpoint_site(func, false);
    soft.enable();

    proc->resume();
    proc->wait_on_signal();

    REQUIRE(to_string_view(channel.read()) ==
            "Putting pepperoni on pizza...\n");

    proc->breakpoint_sites().remove_by_id(soft.id());
    auto& hard = proc->create_breakpoint_site(func, true);
    hard.enable();

    proc->resume();
    proc->wait_on_signal();

    REQUIRE(proc->get_pc() == func);

    proc->resume();
    proc->wait_on_signal();

    REQUIRE(to_string_view(channel.read()) ==
            "Putting pineapple on pizza...\n");
}
```

运行这个测试，并确保调试器抓到了程序干坏事的那一刻。现在我们可以进入观察点了。

### 观察点

观察点（watchpoint）使用的机制与硬件断点相同，但它不仅能在执行某个地址时让进程停下来，还能在读取、写入该地址时让进程停下来。这在很多场景下都很有用，比如高级的逆向工程、追踪内存损坏（memory corruption）问题，以及熟悉现有代码库。

首先，创建一个 `sdb/include/libsdb/watchpoint.hpp` 文件，定义一个 `sdb::watchpoint` 类型。这个类型与 `sdb::breakpoint_site` 比较相似，但它不需要追踪任何已保存的数据，不过它必须追踪一个停止点模式和观察点大小。和 `sdb::breakpoint_site` 里一样，我们应该只通过一个 `sdb::process` 对象来创建这些值，以便正确地追踪它们：

```cpp
#ifndef SDB_WATCHPOINT_HPP
#define SDB_WATCHPOINT_HPP

#include <cstdint>
#include <cstddef>
#include <libsdb/types.hpp>

namespace sdb {
    class process;

    class watchpoint {
    public:
        watchpoint() = delete;
        watchpoint(const watchpoint&) = delete;
        watchpoint& operator=(const watchpoint&) = delete;

        using id_type = std::int32_t;
        id_type id() const { return id_; }

        void enable();

        void disable();

        bool is_enabled() const { return is_enabled_; }
        virt_addr address() const { return address_; }
        stoppoint_mode mode() const { return mode_; }
        std::size_t size() const { return size_; }

        bool at_address(virt_addr addr) const {
            return address_ == addr;
        }
        bool in_range(virt_addr low, virt_addr high) const {
            return low <= address_ and high > address_;
        }

    private:
        friend process;
        watchpoint(
             process& proc, virt_addr address,
             stoppoint_mode mode, std::size_t size);

        id_type id_;
        process* process_;
        virt_addr address_;
        stoppoint_mode mode_;
        std::size_t size_;
        bool is_enabled_;
        int hardware_register_index_ = -1;
    };
}

#endif
```

和 `sdb::breakpoint_site` 一样，我们删除了默认构造函数和拷贝行为，这样观察点就是唯一的，并且只能通过 `sdb::process` 对象来创建。我们还用了相同的成员来追踪 ID、观察点所作用的地址、观察点是否启用，以及所分配的硬件寄存器索引；也用了相同的函数来检查某个观察点是否位于给定地址或某个地址范围之内。（我们会在加入源码级断点支持时用到最后这两个函数。）除了这些成员之外，我们还为停止点模式和观察点大小创建了成员。实现部分把大部分工作都委托给了 `sdb::process`。把它写进一个新的 `sdb/src/watchpoint.cpp` 文件：

```cpp
#include <libsdb/watchpoint.hpp>
#include <libsdb/process.hpp>
#include <libsdb/error.hpp>

namespace {
    auto get_next_id() {
        static sdb::watchpoint::id_type id = 0;
        return ++id;
    }
}

sdb::watchpoint::watchpoint(
    process& proc, virt_addr address, stoppoint_mode mode, std::size_t size)
    : process_{ &proc }, address_{ address }, is_enabled_{ false },
    mode_{ mode }, size_{ size } {
    id_ = get_next_id();
}

void sdb::watchpoint::enable() {
    if (is_enabled_) return;

      hardware_register_index_ = process_->set_watchpoint(id_, address_, mode_, size_);
      is_enabled_ = true;
}

void sdb::watchpoint::disable() {
    if (!is_enabled_) return;

      process_->clear_hardware_stoppoint(hardware_register_index_);
      is_enabled_ = false;
}
```

`get_next_id` 函数和断点位点用的是同一个。构造函数把它的参数存进相应的成员，并算出这个观察点的 ID。 `enable` 函数调用一个我们稍后会写的 `sdb::process::set_watchpoint` 函数，而 `disable` 调用的是我们本章前面写过的 `clear_hardware_stoppoint` 函数。把这个新文件加到 `sdb/src/CMakeLists.txt`：

```cmake
add_library(libsdb ... watchpoint.cpp)
```

我们可以检查一个常见的错误情形：x64 上的观察点必须按其大小对齐（aligned）：8 字节的观察点必须落在 8 字节的边界上，4 字节的观察点落在 4 字节边界上，依此类推。我们可以在构造函数里用一个顺手的小位运算技巧来检查这个要求。像下面这样修改它：

```cpp
sdb::watchpoint::watchpoint(
    process& proc, virt_addr address,
    stoppoint_mode mode, std::size_t size)
    : process_{ &proc }, address_{ address },
    is_enabled_{ false }, mode_{ mode },
    size_{ size } {

    if ((address.addr() & (size - 1)) != 0) {
        error::send("Watchpoint must be aligned to size");
    }

    id_ = get_next_id();
}
```

如果断点的大小是 8，那么地址的最低 4 个比特就必须为 0，地址才算对齐。因为 `address & (8 - 1)` 就是 `address & 0b1111`，我们保证了这个计算结果为 0。类似地，如果大小是 4，那么地址的最低 3 个比特就应当为 0，而 `address & (4 - 1)` 就是 `address & 0b111`。同样的思路也适用于 2 字节和 1 字节的观察点。

我们再把 `sdb::watchpoint::enable` 里用到的 `set_watchpoint` 函数加进 `sdb::process`。在 `sdb/include/libsdb/process.hpp` 中，写入下面这些：

```cpp
#include <libsdb/watchpoint.hpp>

namespace sdb {
    class process {
    public:
        --snip--
        int set_watchpoint(
            watchpoint::id_type id, virt_addr address,
            stoppoint_mode mode, std::size_t size);
        --snip--
    };
}
```

然后，在 `sdb/src/process.cpp` 中实现这个函数，复用我们已经写好的 `set_hardware_stoppoint` 函数：

```cpp
int sdb::process::set_watchpoint(
      watchpoint::id_type id, virt_addr address,
      stoppoint_mode mode, std::size_t size) {
    return set_hardware_stoppoint(address, mode, size);
}
```

现在我们需要一种从 `sdb::process` 创建观察点的方式。因为我们此前已经把 `sdb::stoppoint_collection` 做成了可以支持任意种类停止点的模板，所以这应当相当容易；我们只需简单地存一个 `sdb::stoppoint_collection<watchpoint>` 即可。在 `sdb/include/libsdb/process.hpp` 中，创建用于管理观察点的类型和函数，它们与已有的断点位点功能相对应：

```cpp
namespace sdb {
    class process {
    public:
        --snip--

        watchpoint& create_watchpoint(
            virt_addr address, stoppoint_mode mode, std::size_t size);
        stoppoint_collection<watchpoint>& watchpoints() {
            return watchpoints_;
        }
        const stoppoint_collection<watchpoint>& watchpoints() const {
            return watchpoints_;
        }
        --snip--

    private:
        --snip--
        stoppoint_collection<breakpoint_site> breakpoint_sites_;
        stoppoint_collection<watchpoint> watchpoints_;
    };
}
```

我们声明了一个用于创建观察点的函数，加了一个 `stoppoint_collection<watchpoint>` 成员来追踪观察点，并加上了用于获取这个集合的成员。在 `sdb/src/process.cpp` 中实现 `create_watchpoint`，方式大体上与 `create_breakpoint_site` 相同：

```cpp
sdb::watchpoint&
sdb::process::create_watchpoint(virt_addr address, stoppoint_mode mode, std::size_t size) {
    if (watchpoints_.contains_address(address)) {
        error::send("Watchpoint already created at address " +
            std::to_string(address.addr()));
    }
    return watchpoints_.push(
        std::unique_ptr<watchpoint>(new watchpoint(*this, address, mode, size)));
}
```

因为我们用的是调试寄存器，而不是修改正在运行的代码，所以技术上我们是可以支持多个指向同一地址的观察点的，但这么做并不特别值得。所以，如果给定地址上已经存在观察点，我们就抛出一个错误。否则，我们就创建一个新的观察点，并把它加进观察点集合里。

#### 向用户暴露观察点

调试器将支持以下观察点子命令：`watchpoint list` 用于显示所有观察点，`watchpoint set <address> <mode> <size>` 用于设置一个新的观察点，`watchpoint enable <id>` 用于启用，`watchpoint disable <id>` 用于禁用，`watchpoint delete <id>` 用于删除。要暴露观察点功能，在 `sdb/tools/sdb.cpp` 的 `handle_command` 里加一条新命令：

```cpp
    --snip--
    else if (is_prefix(command, "watchpoint")) {
        handle_watchpoint_command(*process, args);
    }
    --snip--
```

要实现大多数子命令，你可以从 `handle_breakpoint_command` 那里「借用」代码，不过 `set` 和 `list` 因为我们要支持的停止点模式不同，需要多花点心思。因此，我们会把它们拆成单独的函数：

```cpp
namespace {
    void handle_watchpoint_command(sdb::process& process,
          const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print_help({ "help", "watchpoint" });
            return;
        }

        auto command = args[1];

        if (is_prefix(command, "list")) {
            handle_watchpoint_list(process, args);
            return;
        }

        if (is_prefix(command, "set")) {
            handle_watchpoint_set(process, args);
            return;
        }

        if (args.size() < 3) {
            print_help({ "help", "watchpoint" });
            return;
        }

        auto id = sdb::to_integral<sdb::watchpoint::id_type>(args[2]);
        if (!id) {
            std::cerr << "Command expects watchpoint id";
            return;
        }

        if (is_prefix(command, "enable")) {
            process.watchpoints().get_by_id(*id).enable();
        }

        else if (is_prefix(command, "disable")) {
            process.watchpoints().get_by_id(*id).disable();
        }
        else if (is_prefix(command, "delete")) {
            process.watchpoints().remove_by_id(*id);
        }
    }
}
```

在 `handle_watchpoint_list` 里，我们会输出观察点的 ID、地址、模式、大小，以及它是否启用：

```cpp
namespace {
    void handle_watchpoint_list(sdb::process& process,
          const std::vector<std::string>& args) {
     ❶ auto stoppoint_mode_to_string = [](auto mode) {
            switch (mode) {
            case sdb::stoppoint_mode::execute: return "execute";
            case sdb::stoppoint_mode::write: return "write";
            case sdb::stoppoint_mode::read_write: return "read_write";
            default: sdb::error::send("Invalid stoppoint mode");
            }
        };

        if (process.watchpoints().empty()) {
            fmt::print("No watchpoints set\n");
        }
        else {
            fmt::print("Current watchpoints:\n");
            process.watchpoints().for_each([&](auto& point) {
                fmt::print("{}: address = {:#x}, mode = {}, size = {}, {}\n",
                point.id(), point.address().addr(),
                stoppoint_mode_to_string(point.mode()), point.size(),
                point.is_enabled() ? "enabled" : "disabled");
            });
        }
    }
}
```

我们写了一个 lambda 来获取停止点模式的字符串表示 ❶。如果没有任何观察点，我们就打印一条消息告知用户。否则，我们遍历所有观察点，把它们的细节打印给用户看。

对于 `handle_watchpoint_set`，我们期望模式是 `write`、`rw` 或 `execute` 之一：

```cpp
namespace {
    void handle_watchpoint_set(sdb::process& process,
          const std::vector<std::string>& args) {

        if (args.size() != 5) {
            print_help({ "help", "watchpoint" });
            return;
        }
        auto address = sdb::to_integral<std::uint64_t>(args[2], 16);
        auto mode_text = args[3];
        auto size = sdb::to_integral<std::size_t>(args[4]);

        if (!address or !size or
            !(mode_text == "write" or
              mode_text == "rw" or
              mode_text == "execute")) {
            print_help({ "help", "watchpoint" });
            return;
        }

        sdb::stoppoint_mode mode;
        if (mode_text == "write") mode = sdb::stoppoint_mode::write;
        else if (mode_text == "rw") mode = sdb::stoppoint_mode::read_write;
        else if (mode_text == "execute") mode = sdb::stoppoint_mode::execute;

        process.create_watchpoint(
            sdb::virt_addr{ *address }, mode, *size).enable();
    }
}
```

如果用户提供的参数数量不对，我们就抛出一个错误。否则，我们把地址解析成十六进制整数，取出停止点模式参数的字符串，并把大小解析成十进制整数。如果其中任何一个整数解析失败，或者用户传入了一个意外的模式，我们就抛出一个错误。否则，我们把停止点模式的字符串翻译成相应的枚举值，用所有这些数据创建一个观察点，并启用它。

和往常一样，加一条帮助信息。到了这个时候，我们已经实现了相当数量的命令，所以帮助功能应该开始显现出价值了：

```cpp
    if (args.size() == 1) {
        std::cerr << R"(Available commands:
breakpoint - Commands for operating on breakpoints
continue     - Resume the process
disassemble - Disassemble machine code to assembly
memory       - Commands for operating on memory
register     - Commands for operating on registers
step         - Step over a single instruction
watchpoint - Commands for operating on watchpoints
)";
    }
    --snip--
```

```cpp
    else if (is_prefix(args[1], "watchpoint")) {
        std::cerr << R"(Available commands:
list
delete <id>
disable <id>
enable <id>
set <address> <write|rw|execute> <size>
)";
    }
    --snip--
```

现在我们可以进入测试了。

### 测试观察点

我们会复用硬件断点测试里的 `anti_debugger` 示例，来检查我们能否用观察点检测到校验和函数对程序代码的读取。然后，我们会在那次读取之后紧接着设置一个软件断点，以规避那套保护机制。首先，用惯常的管道（pipe）启动程序，读取它的输出：

```cpp
TEST_CASE("Watchpoint detects read", "[watchpoint]") {
    bool close_on_exec = false;
    sdb::pipe channel(close_on_exec);
    auto proc = process::launch(
        "targets/anti_debugger", true, channel.get_write());
    channel.close_write();

    --snip--
    proc->resume();
    proc->wait_on_signal();

    auto func = virt_addr(
        from_bytes<std::uint64_t>(channel.read().data()));

    --snip--
    auto& watch = proc->create_watchpoint(func, sdb::stoppoint_mode::read_write, 1);
    watch.enable();

    --snip--
    proc->resume();
    proc->wait_on_signal();

    proc->step_instruction();
    auto& soft = proc->create_breakpoint_site(func, false);
    soft.enable();

    --snip--
    proc->resume();
    auto reason = proc->wait_on_signal();

    REQUIRE(reason.info == SIGTRAP);

    proc->resume();
    proc->wait_on_signal();

    REQUIRE(to_string_view(channel.read()) == "Putting pineapple on pizza...\n");
}
```

先把它继续运行，直到到达第一个陷阱，然后读取出程序打印到 stdout 的那个指针（也就是我们最终想要设置断点的地方）：

```cpp
    --snip--
    proc->resume();
    proc->wait_on_signal();

    auto func = virt_addr(
        from_bytes<std::uint64_t>(channel.read().data()));
```

在那个地址上设置一个观察点，这样当校验和函数试图读取我们将要设置断点的那个函数的代码时，程序就会停下来：

```cpp
    --snip--
    auto& watch = proc->create_watchpoint(func, sdb::stoppoint_mode::read_write, 1);
    watch.enable();
```

把进程继续运行，直到命中观察点。单步执行（step over）一条指令，让这个反调试程序读到函数原本的代码，然后鬼鬼祟祟地设置一个软件断点：

```cpp
    --snip--
    proc->resume();
    proc->wait_on_signal();

    proc->step_instruction();
    auto& soft = proc->create_breakpoint_site(func, false);
    soft.enable();
```

把进程继续运行。此时，软件断点应当已经被命中了，所以我们要求进程因为 `SIGTRAP` 而停下，然后再继续运行一次：

```cpp
    --snip--
    proc->resume();
    auto reason = proc->wait_on_signal();

    REQUIRE(reason.info == SIGTRAP);

    proc->resume();
    proc->wait_on_signal();

    REQUIRE(to_string_view(channel.read()) == "Putting pineapple on pizza...\n");
}
```

程序应当打印出 `Putting pineapple on pizza...`，表明我们成功地用观察点规避了那套保护。如果所有测试都通过了，这些进程就可以认为自己被看得严严实实了。

### 小结

在本章中，你学习了如何使用 x64 的调试寄存器来设置硬件断点和观察点。你为你的调试器加上了对这两者的设置支持，并写了自动化测试来确保这些功能可正常工作。在下一章里，你将改进调试器的信号处理（signal handling），并加上追踪系统调用（syscall）的能力。

### 自测题

1. 在 x64 上，你一次最多能设置多少个硬件断点？
2. 哪个寄存器是调试控制寄存器？
3. 你要如何模拟只读（read-only）观察点？
4. 在哪些情况下，用户应当使用硬件断点而非软件断点？

（答案见附录）


## 第 10 章　信号与系统调用

> 本章对应原书第 213–246 页。

> 街对面的手电筒
> 越过街道
> 召唤我们靠近温暖。

调试器目前已经实现了断点、单步和观察点，已经接近一个日常可用的工具了。在本章中，你将扩展它的信号处理（signal handling）能力，并加入追踪系统调用（syscall）的功能。你还会学到系统调用在 Linux 上是如何工作的，以及当某些事件发生时操作系统是如何向进程发送信号的。

### 信号处理函数

我们目前还不支持的一个常见调试器功能是：在命令行里按 CTRL-C 来中断被调试进程（inferior）。按下 CTRL-C 会向当前正在执行的进程发送一个 SIGINT 信号，而目前这会让 sdb 直接终止。理想情况下，sdb 进程应该向被调试进程发送一个 SIGSTOP，然后继续从用户那里读取输入。这会迫使被调试进程停下来，让用户得以检查程序状态。

我们可以通过安装一个信号处理函数（signal handler）来接收发送给 sdb 的 SIGINT 信号——信号处理函数是一个进程向操作系统注册、用来应对某个特定信号的函数。当进程收到一个信号时，操作系统会调用相应的信号处理函数。

重要的是，对信号处理函数的调用可能发生在任何时刻。你的程序可能正执行到一半的计算中、正在运行另一个信号处理函数，或者正在发邮件。因此，你需要留意在信号处理函数里执行的操作种类。处理函数应当是**可重入（reentrant）**的，或者说能够被安全地中断和恢复而不出问题。取决于安装处理函数时使用的设置，它可能还需要允许多个并发调用。这意味着信号处理函数不能执行 I/O 操作、获取互斥锁，或者依赖外部状态的操作。

POSIX 定义了一份被认为是**异步信号安全（async-signal-safe）**的函数清单，意思是你可以在信号处理函数内部安全地调用它们。这份清单太长，此处不便全文列出，但你可以运行 `man signal-safety` 来查看。

你可以用 `signal` 系统调用来安装信号处理函数，它接受一个要安装处理函数的信号 ID，以及指向处理函数的一个指针。这个处理函数指针既可以是 SIG_IGN（忽略该信号），也可以是 SIG_DFL（调用默认处理函数），还可以是一个 `void (*sighandler_t) (int)` 类型的函数指针（把该函数安装为处理函数）。（给不喜欢读 C 函数指针语法的读者：那是一个指向函数的指针，该函数返回 void、接受单个 int 参数，也就是收到的信号。）

我们来安装一个 SIGINT 信号处理函数，它向被调试进程发送 SIGSTOP。我们没有办法把自定义数据传递给信号处理函数，所以必须把当前进程作为一个全局变量加进去。（我知道，可变的全局变量是邪恶的。权当这是在提醒你：在信号处理函数内部要格外小心。）在 `sdb/tools/sdb.cpp` 中，加一个 `g_sdb_process` 变量：

```cpp
namespace {
    sdb::process* g_sdb_process = nullptr;
}
```

然后，创建一个信号处理函数，它用被调试进程的 PID 调用 `kill`。`kill` 系统调用是异步信号安全的，所以我们不应该遇到任何问题：

```cpp
namespace {
    void handle_sigint(int) {
        kill(g_sdb_process->pid(), SIGSTOP);
    }
}
```

现在安装这个信号处理函数，并从 `main` 里更新 `g_sdb_process`：

```cpp
#include <csignal>

int main(int argc, const char* argv[]) {
    --snip--

    try {
        auto process = attach(argc, argv);
        g_sdb_process = process.get();
        signal(SIGINT, handle_sigint);
        main_loop(process);
    }
    --snip--
}
```

在调用 `attach` 之后，把指向该进程的指针保存到 `g_sdb_process` 全局变量中，然后在启动主循环之前，把 `handle_sigint` 函数安装为针对 SIGINT 信号的信号处理函数。

这段代码看起来似乎不错，但其实并不尽如人意。你可能会注意到，如果测试它，子进程会同时收到一个 SIGINT 和一个 SIGSTOP：

```bash
$ tools/sdb test/targets/run_endlessly
Launched process with PID 414
sdb> c
^CProcess 414 stopped with signal INT at 0x555555555138
0x0000555555555138: jmp 0x0000555555555131
0x000055555555513a: add %al, (%rax)
0x000055555555513c: endbr64
0x0000555555555140: sub $0x08, %rsp
0x0000555555555144: add $0x08, %rsp
sdb> c
Process 414 stopped with signal STOP at 0x555555555138
0x0000555555555138: jmp 0x0000555555555131
0x000055555555513a: add %al, (%rax)
0x000055555555513c: endbr64
0x0000555555555140: sub $0x08, %rsp
0x0000555555555144: add $0x08, %rsp
```

是怎么回事？原来，当你按下 CTRL-C 时，你并不只是向正在运行的进程发送一个 SIGINT，而是向同一个进程组（process group）里的所有进程发送。经 `fork` 创建的子进程与其父进程运行在同一个进程组中，所以当 sdb 收到 SIGINT 时，被调试进程也会收到 SIGINT。你可以用 `ps` 命令看到这些进程组 ID：

```bash
$ ps xao pid,pgid,comm
  PID PGID COMMAND
    1     0 init
 --snip--
 4600 4600 sdb
 4601 4600 run_endlessly
```

注意，sdb 和 run_endlessly 有不同的 PID，却拥有相同的进程组 ID（PGID）。

「好，」我听到你说，「那我们干脆在 sdb 上把信号处理函数设为 SIG_IGN 来忽略这个信号，让子进程去接收 SIGINT 不就行了。」

别急。如果我们那样做，被调试进程也会捕获到一些我们并不希望它捕获的其他信号。例如，当用户按 CTRL-Z 把 sdb 挂起、放到后台时，他们也会把被调试进程一起挂起。更糟的是，调整运行 sdb 的终端窗口大小，会用 SIGWINCH 把被调试进程停下来。

正确的做法是：在 sdb 里保留 SIGINT 处理函数，但在 `fork` 被调试进程时改变它的进程组。我们可以用 `setpgid` 来做，它的签名如下：

```cpp
int setpgid(pid_t pid, pid_t pgid);
```

如果你用两个 0 调用 `setpgid`，它会自动作用于当前运行进程的 PID，并把 PGID 设成与 PID 相同的值。像下面这样修改 `sdb/src/process.cpp` 里的 `sdb::process::launch`：

```cpp
std::unique_ptr<sdb::process> sdb::process::launch(
      std::filesystem::path path, bool debug,
      std::optional<int> stdout_replacement) {
    --snip--

    if (pid == 0) {
        if (setpgid(0, 0) < 0) {
            exit_with_perror(channel, "Could not set pgid");
        }
        personality(ADDR_NO_RANDOMIZE);
        --snip--
    }
}
```

在调用 `personality` 之前调用 `setpgid`，并确保它不会引发错误。现在，如果你重新构建并重启 sdb，就能看到被调试进程的 PGID 与 sdb 的不同了：

```bash
$ ps xao pid,pgid,comm
  PID PGID COMMAND
    1     0 init
 #...
 4698 4698 sdb
 4699 4699 run_endlessly
```

试着发送一个 CTRL-C。你应该只会看到被调试进程收到一个 SIGSTOP：

```bash
$ tools/sdb test/targets/run_endlessly
Launched process with PID 507
sdb> c
^CProcess 507 stopped with signal STOP at 0x555555555131
0x0000555555555131: movl $0x2A, -0x04(%rbp)
0x0000555555555138: jmp 0x0000555555555131
0x000055555555513a: add %al, (%rax)
0x000055555555513c: endbr64
0x0000555555555140: sub $0x08, %rsp
sdb> c
```

好多了。

我们可以做的另一项用户体验改进，是打印更完整的信息来说明停止发生的原因。目前，如果用户命中断点，调试器只会告诉他们发生了 SIGTRAP，而不说明这是由于单步、观察点还是断点引起的。如果停止是由断点或观察点引起的，用户并不知道到底命中了哪一个；而对于观察点，如果不自己运行一条内存读取命令，他们无从得知写入该地址的新值是什么。我们来修复这个问题。

### 打印停止信息

`waitpid` 函数能识别出导致子进程停止的信号，但它没有提供多少可以回报给用户的信息。所幸，`ptrace` 用 `PTRACE_GETSIGINFO` 命令来救场，它提供以下关于信号的这些信息：

```cpp
typedef struct {
    int           si_signo;      /* Signal number */
    int           si_code;       /* Signal code */
    pid_t         si_pid;        /* Sending process ID */
    uid_t         si_uid;        /* Real user ID of sending process */
    void         *si_addr;       /* Address of faulting instruction */
    int           si_status;     /* Exit value or signal */
    union sigval si_value;       /* Signal value */
} siginfo_t;
```

我们在这里特别感兴趣的是 `si_code` 的值，它给出了关于信号来源的详细信息。例如，虽然 `si_signo` 指出信号是因浮点错误而发出的 SIGFPE，但 `si_code` 还能告诉我们这是由于除零、溢出、无效操作等等。理论上，对于 SIGTRAP，`si_code` 可能取以下值之一：

```
SI_KERNEL     Generic trap sent from the kernel
TRAP_BRKPT    Software breakpoint
TRAP_HWBKPT    Hardware breakpoint
TRAP_TRACE    Single step
```

不过有点好笑的是，Linux 内核在 x64 上实际报出的是错误的值：软件断点报 SI_KERNEL，而在系统调用上单步时却报 TRAP_BRKPT。有太多重要的工具依赖了这个 bug 的行为，以至于现在已经不值得去修它了。

我们来给 `sdb::stop_reason` 增加显示扩展信号信息的能力。在 `sdb/include/libsdb/process.hpp` 中，加一个名为 `sdb::trap_type` 的新枚举，并给 `stop_reason` 加一个成员来可选地持有它：

```cpp
namespace sdb {
    enum class trap_type {
        single_step, software_break,
        hardware_break, unknown
    };

    struct stop_reason {
        --snip--
        std::optional<trap_type> trap_reason;
    };
}
```

`trap_type` 枚举描述了 SIGTRAP 是由于单步、软件断点、硬件断点还是未知原因而发生的。我们给 `sdb::stop_reason` 加一个 `std::optional<trap_type>` 成员，以便在停止是由 SIGTRAP 引起时保存陷入（trap）原因。

接下来，给 `sdb::process` 加一个名为 `augment_stop_reason` 的新私有成员函数，我们会在确认进程是因信号而停止（而非退出或终止）后调用它。对 `sdb/include/libsdb/process.hpp` 做如下修改：

```cpp
namespace sdb {
    class process{
    private:
        --snip--
        void augment_stop_reason(stop_reason& reason);
        --snip--
    };
}
```

现在在 `sdb/src/process.cpp` 中通过调用带 `PTRACE_GETSIGINFO` 的 `ptrace` 来实现这个函数：

```cpp
void sdb::process::augment_stop_reason(sdb::stop_reason& reason) {
    siginfo_t info;
    if (ptrace(PTRACE_GETSIGINFO, pid_, nullptr, &info) < 0) {
        error::send_errno("Failed to get signal info");
    }

    reason.trap_reason = trap_type::unknown;
    if (reason.info == SIGTRAP) {
        switch (info.si_code) {
        case TRAP_TRACE:
            reason.trap_reason = trap_type::single_step;
            break;

        case SI_KERNEL:
            reason.trap_reason = trap_type::software_break;
            break;
        case TRAP_HWBKPT:
            reason.trap_reason = trap_type::hardware_break;
            break;
        }
    }
}
```

首先，我们调用 `ptrace` 以获取信号信息，并在出错时报错。如果停止是由 SIGTRAP 引起的，我们就根据信号信息的 `si_code` 成员来记录陷入原因，默认是 unknown。记住，在 x64 上软件断点用的是 SI_KERNEL，而不是 TRAP_BRKPT。

在 `sdb::process::wait_on_signal` 读取完所有寄存器之后调用这个新方法。我们目前还不依赖 `augment_stop_reason` 里的寄存器状态，但一旦实现了系统调用追踪就会用到：

```cpp
sdb::stop_reason sdb::process::wait_on_signal() {
    --snip--
    if (is_attached_ and state_ == process_state::stopped) {
        read_all_registers();
        augment_stop_reason(reason);

        auto instr_begin = get_pc() - 1;
        --snip--
    }
    --snip--
}
```

在更新 `print_stop_reason` 函数来暴露这些新数据之前，我们还得实现另外几个缺失的要素。 notably，我们还没有简便的方法来识别命中了哪个观察点或硬件断点。此外，我们也没有记录观察点位置之前存储的值，从而无法在发生变化时打印出变化了什么。我们依次来解决这两个问题。

#### 追踪调试寄存器分配

当收到因硬件断点引起的陷入时，我们可以检查调试状态寄存器（DR6）来判断命中了哪个断点。然后我们可以检查 DR0–DR3 范围内的相应寄存器，取回调试器设置该断点的地址，并用它来定位对应的断点或观察点。我们给 `sdb::process` 加一个函数来实现这一点。在 `sdb/include/libsdb/process.hpp` 中做如下修改：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        std::variant<breakpoint_site::id_type, watchpoint::id_type>
        get_current_hardware_stoppoint() const;
        --snip--
    };
}
```

你可能会注意到，`breakpoint_site::id_type` 和 `watchpoint::id_type` 恰好是同一个类型的别名。在 `std::variant` 里使用同一类型的多个选项是可以接受的，因为 `std::variant::index` 函数能够区分它们。

回想第 9 章，DR6 状态寄存器用最低的 4 位来编码命中的断点。例如，置位第 0 位表示 DR0 所描述的断点被命中，置位第 1 位表示 DR1 中的断点被命中，依此类推。GCC 和 Clang 提供了一个方便的函数来查找最低有效置位位（least significant set bit）的位置：`__builtin_ctz`，是「count trailing zeros（数末尾零的个数）」的缩写。这个名字是用别的字眼表述的，但只要你细想一下，就能说服自己「count trailing zeros」和「find position of the least significant set bit」是等价的。

借助这个函数，我们可以找到导致进程陷入的硬件停止点（stop point）。在 `sdb/src/process.cpp` 中实现 `get_current_hardware_stoppoint`：

```cpp
std::variant<sdb::breakpoint_site::id_type, sdb::watchpoint::id_type>
sdb::process::get_current_hardware_stoppoint() const {
    auto& regs = get_registers();
    auto status = regs.read_by_id_as<std::uint64_t>(register_id::dr6);
    auto index = __builtin_ctzll(status); ❶

    auto id = static_cast<int>(register_id::dr0) + index;
    auto addr = virt_addr(
        regs.read_by_id_as<std::uint64_t>(static_cast<register_id>(id)));

    using ret = std::variant<sdb::breakpoint_site::id_type, sdb::watchpoint::id_type>;
    if (breakpoint_sites_.contains_address(addr)) {
        auto site_id = breakpoint_sites_.get_by_address(addr).id();
        return ret{ std::in_place_index<0>, site_id }; ❷
    }
    else {
        auto watch_id = watchpoints_.get_by_address(addr).id();
        return ret{ std::in_place_index<1>, watch_id };
    }
}
```

我们读出状态寄存器的内容，然后找到置位位的索引。这里，我们使用了 `__builtin_ctz` 函数的 ll（unsigned long long）版本 ❶。我们通过第 9 章用过的同一个技巧来计算相关寄存器的 ID：把 DR0 的 ID 强制转换成整数，加上我们想要的寄存器索引，再把它强制转换回 `register_id` 类型。

读取该 ID 对应的寄存器，就得到了停止点被设置的地址。

我们需要返回一个 `std::variant<sdb::breakpoint_site::id_type, sdb::watchpoint::id_type>` 值，并为它起一个别名以免写两遍。如果断点位点（breakpoint site）集合包含该停止点的地址，我们就找到对应这个地址的断点位点并返回其位点 ID。我们用 `std::in_place_index<0>` 来指明设置的是 `std::variant` 中索引 0 的类型，也就是 `sdb::breakpoint_site::id_type` ❷。如果不存在该地址的断点位点，那它一定是个观察点，于是我们找到对应的观察点并返回它的 ID，用 `std::in_place_index<1>` 来指明该 ID 对应的是观察点。

#### 追踪观察点的值

接下来，我们让观察点能够追踪它们所指向的值。给 `sdb::watchpoint` 加两个新字段，用来保存被监视地址处的当前值和之前读过的值。再加一个 `update_data` 函数，用来重新读取被监视内存位置的值。我们会在观察点每次触发停止时调用这个函数。像这样编辑 `sdb/include/libsdb/watchpoint.hpp`：

```cpp
namespace sdb {
    class process;

    class watchpoint {
    public:
        --snip--
        std::uint64_t data() const { return data_; }
        std::uint64_t previous_data() const { return previous_data_; }

        void update_data();

    private:
        --snip--
        std::uint64_t data_ = 0;
        std::uint64_t previous_data_ = 0;
    };
}
```

现在实现 `update_data`，并在 `sdb/src/watchpoint.cpp` 的构造函数里调用它。该函数应当把 `address_` 处的新数据读入 `data_`，并把 `data_` 的旧值放入 `previous_data_`：

```cpp
#include <utility>

sdb::watchpoint::watchpoint(
    process& proc, addr_t address, stoppoint_mode mode, std::size_t size)
    : process_{ &proc }, address_{ address }, is_enabled_{ false },
    mode_{ mode }, size_{ size } {
    --snip--
    update_data();
}

void sdb::watchpoint::update_data() {
    std::uint64_t new_data = 0;
    auto read = process_->read_memory(address_, size_);
    memcpy(&new_data, read.data(), size_);
    previous_data_ = std::exchange(data_, new_data);
}
```

我们在构造函数末尾调用 `update_data`，然后实现 `update_data`。我们声明一个 `new_data` 变量，从被监视的地址读取必要数量的内存，把这些数据拷贝进 `new_data`，再把结果存进 `data_` 成员，同时把 `data_` 的旧值放进 `previous_data_`。

我们还应该在观察点每次触发停止时调用 `update_data` 函数。这可以在 `sdb/src/process.cpp` 的 `sdb::process::wait_on_signal` 里完成。像这样修改文件：

```cpp
--snip--
if (is_attached_ and state_ == process_state::stopped) {
    --snip--
    auto instr_begin = get_pc() - 1;
    if (reason.info == SIGTRAP) {
        if (reason.trap_reason == trap_type::software_break and
            breakpoint_sites_.contains_address(instr_begin) and
            breakpoint_sites_.get_by_address(instr_begin).is_enabled()) {
            set_pc(instr_begin);
        }
        else if (reason.trap_reason == trap_type::hardware_break) {
            auto id = get_current_hardware_stoppoint();
         ❶ if (id.index() == 1) {
                watchpoints_.get_by_id(std::get<1>(id)).update_data();
            }
        }
    }
}
--snip--
```

我们修改了以 `reason.info == SIGTRAP` 测试开头的 if 语句。当我们收到一个 SIGTRAP 时，就检查它产生的原因。如果是软件断点导致停止，我们就把程序计数器（PC）往回走 1 字节，到 `int3` 指令的开头。如果是硬件停止点导致停止，并且当前的硬件停止点是个观察点（我们通过检查 `get_current_hardware_stoppoint` 返回的 variant 的索引来判断 ❶），我们就更新观察点的数据。注意，一条指令的执行可能触发多个观察点；例如，可以用两个连续的 8 字节观察点来监视 16 字节，而一次 16 字节的写入会同时触发它们。我们这里不处理这个边界情况，但如果你愿意，可以自行补上对它的处理。

#### 显示停止信息

现在我们可以把这些部分组合起来，大幅改进调试器对停止原因的汇报。在 `print_stop_reason` 里，我们目前打印的是一条泛泛的 `stopped with signal <signal> at <pc>` 消息。如果信号是 SIGTRAP，我们应该用关于具体停止点的信息来扩充这条消息，或者指明停止是由于单步引起的。对于观察点，我们还应该打印出该地址处存储的值。

我们要在一个 `get_sigtrap_info` 函数里完成这项工作，稍后实现它。不过，先让我们从 `sdb/tools/sdb.cpp` 的 `print_stop_reason` 里调用它。像下面这样修改 switch 语句中 `sdb::process_state::stopped` 这个分支：

```cpp
case sdb::process_state::stopped:
    message = fmt::format("stopped with signal {} at {:#x}",
        sigabbrev_np(reason.info), process.get_pc().addr());
    if (reason.info == SIGTRAP) {
        message += get_sigtrap_info(process, reason);
    }
    break;
```

我们以和之前相同的文字开头这条消息。如果进程是因为 SIGTRAP 而停止的，我们还调用 `get_sigtrap_info`，并把结果追加到消息后面。

让我们从给软件断点加上断点 ID 开始实现 `get_sigtrap_info`。我们可以用当前的程序计数器查到断点位点。在 `sdb/tools/sdb.cpp` 中写如下代码：

```cpp
namespace {
    std::string get_sigtrap_info(
          const sdb::process& process, sdb::stop_reason reason) {
        if (reason.trap_reason == sdb::trap_type::software_break) {
            auto& site = process.breakpoint_sites().get_by_address(process.get_pc());
            return fmt::format(" (breakpoint {})", site.id());
        }
```

如果陷入是由软件断点引起的，我们就找到对应当前程序计数器的断点位点，并返回一个给出该位点 ID 的字符串。

对于硬件断点，我们应该找到当前的硬件停止点。如果是硬件断点，我们只打印 ID；但如果是观察点，我们还应该打印当前值，以及（若不同于当前值）上一个值：

```cpp
--snip--
if (reason.trap_reason == sdb::trap_type::hardware_break) {
    auto id = process.get_current_hardware_stoppoint();

    if (id.index() == 0) {
        return fmt::format(" (breakpoint {})", std::get<0>(id));
    }

    std::string message;
    auto& point = process.watchpoints().get_by_id(std::get<1>(id));
    message += fmt::format(" (watchpoint {})", point.id());

    if (point.data() == point.previous_data()) {
        message += fmt::format("\nValue: {:#x}", point.data());
    }
    else {
        message += fmt::format("\nOld value: {:#x}\nNew value: {:#x}",
            point.previous_data(), point.data());
    }
    return message;
}
```

对于由硬件停止点引起的陷入，我们取回当前硬件停止点的 ID。如果返回的 variant 的索引是 0，我们面对的是一个硬件断点，于是返回一个包含该断点 ID 的消息。否则，我们面对的是一个观察点。我们取出相关的观察点，以观察点的 ID 开头这条消息，然后处理观察点的数据。如果当前数据等于之前的数据，我们就只报告当前数据。否则，我们把旧值和新值都打印出来。

对于由单步引起的陷入，我们简单地返回 `(single step)`。除此之外，我们不知道停止的原因，于是返回一个空字符串：

```cpp
--snip--
if (reason.trap_reason == sdb::trap_type::single_step) {
    return " (single step)";
}

return "";
}
}
```

我们可以用 anti_debugger 程序来测试这个新汇报功能。在 sdb 下启动这个程序，并在 `an_innocent_function` 开头处设置一个读/写观察点——它的文件地址可以用 `objdump` 查到，加载地址则在 `/proc/<pid>/maps`。然后恢复进程运行。你应该能看到观察点的 ID 和值被打印出来：

```bash
$ tools/sdb test/targets/anti_debugger
Launched process with PID 2815
sdb> watch set 0x5555555551a9 rw 1
sdb> c
Process 2815 stopped with signal TRAP at 0x5555555552c3 (watchpoint 1)
Value: 0xf3
0x00005555555552c3: movsx %al, %eax
0x00005555555552c6: add %eax, -0x14(%rbp)
0x00005555555552c9: addq $0x01, -0x08(%rbp)
0x00005555555552ce: mov -0x08(%rbp), %rax
0x00005555555552d2: cmp -0x10(%rbp), %rax
```

调试器开始有那么回事了！如果你愿意，可以用硬件断点重复这个测试（记得先把观察点删掉）。

很快，我们会深入探究被调试进程到底是如何收到那些 SIGTRAP 信号的，但首先，我们来加上捕获系统调用的支持。

### 捕获点

在本节中，我们要给调试器引入一个新概念：捕获点（catchpoint）。捕获点（catchpoint）会在某个特定事件发生时让进程停下来。我们只实现一种捕获点，即针对系统调用的，但你可以选择为 C++ 异常以及共享库的加载或卸载增加额外的捕获点（关于这一点，参见第 22 章）。

#### 追踪系统调用

我们不需要为了给系统调用实现捕获点而创建一个 `sdb::catchpoint` 类型，因为我们可以调整对 `ptrace` 的使用方式来追踪它们。通过启用 `PTRACE_O_TRACESYSGOOD` 选项，我们可以扩展 `ptrace` 提供的信号信息，从而大大方便区分来自系统调用的 SIGTRAP 信号。我们会在 `sdb::process::launch` 和 `sdb::process::attach` 里做这件事。对 `sdb/src/process.cpp` 做如下修改：

```cpp
namespace {
    void set_ptrace_options(pid_t pid) {
        if (ptrace(PTRACE_SETOPTIONS, pid, nullptr, PTRACE_O_TRACESYSGOOD) < 0) {
            sdb::error::send_errno("Failed to set TRACESYSGOOD option");
        }
    }
}
std::unique_ptr<sdb::process>
sdb::process::launch(std::filesystem::path path, bool debug,
      std::optional<int> stdout_replacement) {
    --snip--
    if (debug) {
        proc->wait_on_signal();
        set_ptrace_options(proc->pid());
    }

    return proc;
}

std::unique_ptr<sdb::process>
sdb::process::attach(pid_t pid) {
    --snip--
    set_ptrace_options(proc->pid());

    return proc;
}
```

我们引入一个新的 `set_ptrace_options` 函数，它调用 `ptrace` 并设置 `PTRACE_O_TRACESYSGOOD` 选项，同时注意处理可能的错误。我们在 `launch` 和 `attach` 里都调用这个函数，就在返回之前。

既然启用了这个选项，如果 SIGTRAP 来自系统调用，信号编号就会将其第 8 位置位。这意味着我们可以用 `signal == (SIGTRAP | 0x80)` 来检查我们是不是被系统调用陷入了。为了真正从系统调用收到陷入，我们在恢复进程运行时使用 `PTRACE_SYSCALL` 请求，而不是 `PTRACE_CONT`。

我们来给 `sdb::process` 加一个新成员，用来追踪我们在追踪哪些系统调用。由于系统调用可能发生得非常多，我们可能只想追踪其中的一个子集。我们会创建一个新的 `sdb::syscall_catch_policy` 类型来保存这些信息。在 `sdb/include/libsdb/process.hpp` 中做如下修改：

```cpp
namespace sdb {
    class syscall_catch_policy {
    public:
        enum mode {
            none, some, all
        };

        static syscall_catch_policy catch_all() {
            return { mode::all, {} };
        }

        static syscall_catch_policy catch_none() {
            return { mode::none, {} };
        }

        static syscall_catch_policy catch_some(std::vector<int> to_catch) {
            return { mode::some, std::move(to_catch) };
        }

        mode get_mode() const { return mode_; }
        const std::vector<int>& get_to_catch() const { return to_catch_; }

    private:
        syscall_catch_policy(mode mode, std::vector<int> to_catch) :
             mode_(mode), to_catch_(std::move(to_catch)) {}
        mode mode_ = mode::none;
        std::vector<int> to_catch_;
    };
}
```

我们要么一个系统调用都不捕获，要么全部捕获，要么捕获某些系统调用，所以我们创建一个名为 `mode` 的枚举来表达这一点。我们加两个数据成员：一个用于模式（默认是不捕获任何系统调用），另一个是当我们处于 `mode::some` 模式时、列出了我们应当捕获的系统调用 ID 的 `std::vector<int>`。我们还加了一个私有构造函数来填充这些成员。我们把它设为私有而非公有，是因为我们使用了具名构造函数（named constructor）来让创建 `syscall_catch_policy` 更简洁。这些就是静态的 `catch_all`、`catch_none` 和 `catch_some` 函数。最后，我们加了用于取回所存数据的成员。

给 `sdb::process` 加一个这种类型的成员，以及一个用于设置当前策略的成员：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        void set_syscall_catch_policy(syscall_catch_policy info) {
            syscall_catch_policy_ = std::move(info);
        }

    private:
        --snip--
        syscall_catch_policy syscall_catch_policy_ =
             syscall_catch_policy::catch_none();
    };
}
```

我们把捕获策略默认设为不捕获任何系统调用。

在 `sdb::process::resume` 里，我们根据该成员来调整发送的 `ptrace` 请求。在 `sdb/src/process.cpp` 中，对 `PTRACE_CONT` 调用做如下修改：

```cpp
void sdb::process::resume() {
    --snip--
    auto request =
        syscall_catch_policy_.get_mode() == syscall_catch_policy::mode::none ?
        PTRACE_CONT : PTRACE_SYSCALL;
    if (ptrace(request, pid_, nullptr, nullptr) < 0) {
        error::send_errno("Could not resume");
    }
    --snip--
}
```

如果当前的系统调用捕获策略是不捕获任何系统调用，我们就把 `PTRACE_CONT` 传给 `ptrace`。否则，我们至少想捕获某些系统调用，于是传 `PTRACE_SYSCALL`。现在，被调试进程会在每次进入或退出系统调用时陷入（trap）。我们应该在 `sdb::process::wait_on_signal` 里汇报这些停止的相关数据。

如果我们请求了 `PTRACE_SYSCALL`，被调试进程对每个系统调用会停两次：一次在入口，一次在出口。这让追踪者（tracer）能够在系统调用被执行前检查它的参数，然后在退出时检查返回值。我们来加一个类型 `sdb::syscall_information` 来表达这一点。在 `sdb/include/libsdb/process.hpp` 中定义它：

```cpp
namespace sdb {
    struct syscall_information {
        std::uint16_t id;
        bool entry;
        union {
            std::array<std::uint64_t, 6> args;
            std::int64_t ret;
        };
    };
}
```

我们为系统调用编号建一个成员：例如，`read` 是 0，`write` 是 1。我们还保存这次停止是由于入口事件还是出口事件引起的。对于入口事件，我们只用 `args` 成员来存储系统调用的参数。对于出口事件，我们只用 `ret` 成员来存储返回码。我们把最后这两个成员放进一个 union 里，因为它们可以共享存储。

把 `sdb::syscall_information` 作为可选成员加到 `sdb::stop_reason`，并给 `sdb::trap_type` 加一个 `syscall` 枚举值：

```cpp
namespace sdb {
    enum class trap_type {
        single_step, software_break, hardware_break, syscall, unknown
    };

    struct stop_reason {
        stop_reason(int wait_status);

        process_state reason;
        std::uint8_t info;
        std::optional<trap_type> trap_reason;
        std::optional<syscall_information> syscall_info;
    };
}
```

如果停止是由系统调用引起的，我们就用关于该事件的信息填充 `syscall_info` 成员。

接下来，让我们进一步扩充这个被增强的停止原因。在较新版本的 Linux 内核上，一次 `PTRACE_GET_SYSCALL_INFO` 调用就能给我们所需的全部信息。不过，你们当中可能有人得用较旧的内核版本，所以我们将手动计算这些细节。

我们需要一种方法来判断我们是因为系统调用的入口还是出口而停止的。为了记录这个细节，我们给 `sdb::process` 加一个简单的布尔成员，用来追踪我们是否在等待一个出口事件：

```cpp
namespace sdb {
    class process {
        --snip--

    private:
        --snip--
        bool expecting_syscall_exit_ = false;
    };
}
```

现在我们需要扩展 `sdb::process::augment_stop_reason` 函数来处理系统调用：

```cpp
void sdb::process::augment_stop_reason(sdb::stop_reason& reason) {
    siginfo_t info;
    if (ptrace(PTRACE_GETSIGINFO, pid_, nullptr, &info) < 0) {
        error::send_errno("Failed to get signal info");
    }

    if (reason.info == (SIGTRAP | 0x80)) {
        // Fill in syscall information

        ❶ reason.info = SIGTRAP;
        reason.trap_reason = trap_type::syscall;
        return;
    }

    expecting_syscall_exit_ = false;

    reason.trap_reason = trap_type::unknown;
    if (reason.info == SIGTRAP) {
        --snip--
    }
}
```

在 `PTRACE_GETSIGINFO` 调用之后，我们检查是否因系统调用而停止。回想一下，信号是用 `SIGTRAP | 0x80` 来传达这一信息的。如果是因系统调用而停止，我们就填充系统调用信息。我暂时把它留作注释；我们接下来就写这段代码。填充完这些信息之后，我们把 `reason.info` 从 `SIGTRAP | 0x80` 改成单纯的 `SIGTRAP`，以便稍后检查起来更容易 ❶，并且记录下来这次陷入是由于系统调用引起的。

如果我们不是因系统调用而停止，我们就清除 `expecting_syscall_exit_`，然后像之前那样处理 SIGTRAP 的其他可能情况。

为了填充系统调用信息，我们将检查 `expecting_syscall_exit_` 标志。如果它被置位，我们就可以假定这次停止是由系统调用退出引起的。在这种情况下，`ptrace` 把系统调用号存在伪寄存器 `orig_rax` 里，把返回值存在 `rax` 里：

```cpp
--snip--
if (reason.info == (SIGTRAP | 0x80)) {
    auto& sys_info = reason.syscall_info.emplace();
    auto& regs = get_registers();

    if (expecting_syscall_exit_) {
        sys_info.entry = false;
        sys_info.id = regs.read_by_id_as<std::uint64_t>(
            register_id::orig_rax);
        sys_info.ret = regs.read_by_id_as<std::uint64_t>(
            register_id::rax);
        ❶ expecting_syscall_exit_ = false;
    }
    else {
        // Handle entry
    }

    reason.info = SIGTRAP;
    reason.trap_reason = trap_type::syscall;
    return;
}
--snip--
```

我们在 `std::optional<syscall_information> syscall_info` 成员里用 `emplace` 函数默认构造一个 `syscall_info` 对象。如果我们在期待一个出口事件，就把 `entry` 设为 false，然后从 `orig_rax` 读取系统调用号，从 `rax` 读取返回码。最后，我们清除 `expecting_syscall_exit_`，这样下一个系统调用事件就会被解释为一个入口事件 ❶。

对于入口事件，我们再次把系统调用号存在 `orig_rax` 里。根据 SysV ABI，系统把系统调用的参数依次存在寄存器 `rdi`、`rsi`、`rdx`、`r10`、`r8` 和 `r9` 中：

```cpp
--snip--
if (reason.info == (SIGTRAP | 0x80)) {
    auto& sys_info = reason.syscall_info.emplace();
    auto& regs = get_registers();

    if (expecting_syscall_exit_) {
        --snip--
    }
    else {

        sys_info.entry = true;
        sys_info.id = regs.read_by_id_as<std::uint64_t>(
            register_id::orig_rax);

        std::array<register_id, 6> arg_regs = {
            register_id::rdi, register_id::rsi, register_id::rdx,
            register_id::r10, register_id::r8, register_id::r9
        };
        for (auto i = 0; i < 6; ++i) {
            sys_info.args[i] = regs.read_by_id_as<std::uint64_t>(
                arg_regs[i]);
        }

        expecting_syscall_exit_ = true;
    }

    reason.info = SIGTRAP;
    reason.trap_reason = trap_type::syscall;
    return;
}
--snip--
```

如果 `expecting_syscall_exit_` 为 false，我们就知道这是一个入口事件。我们把 `entry` 设为 true，从 `orig_rax` 读取系统调用号，然后建立一个保存系统调用参数的寄存器 ID 数组。我们遍历这些寄存器，把每个寄存器读入 `sys_info` 的 `args` 成员。最后，我们把 `expecting_syscall_exit_` 设为 true，以便把下一个系统调用事件解释为一个出口事件。

在增强了停止信息之后，如果我们当前停在其上的系统调用并非用户要求追踪的那个，就可能需要恢复进程运行。给 `sdb::process` 加一个私有的 `maybe_resume_from_syscall` 成员。在 `sdb/include/libsdb/process.hpp` 中做如下修改：

```cpp
namespace sdb {
    class process {
        --snip--
    private:
        --snip--
        sdb::stop_reason maybe_resume_from_syscall(const stop_reason& reason);
        --snip--
    };
}
```

现在在 `sdb/src/process.cpp` 中实现这个成员：

```cpp
sdb::stop_reason sdb::process::maybe_resume_from_syscall(
      const stop_reason& reason) {
    if (syscall_catch_policy_.get_mode() ==
        syscall_catch_policy::mode::some) {
        auto& to_catch = syscall_catch_policy_.get_to_catch();
        auto found = std::find(
            begin(to_catch), end(to_catch), reason.syscall_info->id);

        if (found == end(to_catch)) {
            resume();
            return wait_on_signal();
        }
    }

    return reason;
}
```

首先，我们检查生效的系统调用捕获策略。如果我们只捕获某些系统调用，而当前的这个又不在清单里，我们就恢复运行并调用 `wait_on_signal`。注意，我们不需要检查 `syscall_catch_policy::mode::none`，因为那种情况下我们本来就不是用 `PTRACE_SYSCALL` 来让进程继续的，因此一开始就不会触发停止。

> **注意：** 对 `wait_on_signal` 的递归调用，可能导致调试器的栈变得非常大——前提是：只为某些系统调用设置了捕获点，而被调试进程在因为某个应当回报给用户的原因停下之前，又做出了许多不匹配捕获策略的系统调用。为了简单起见，我目前选择了这种递归解法，但我们最终会改写这个函数以消除这个问题。

从 `sdb::process::wait_on_signal` 里调用这个函数：

```cpp
sdb::stop_reason sdb::process::wait_on_signal() {
    --snip--
    if (state_ == process_state::stopped) {
        --snip--

        if (reason.info == SIGTRAP) {
            if (reason.trap_reason == trap_type::software_break and ...) {
                --snip--
            }
            else if (reason.trap_reason == trap_type::hardware_break) {
                --snip--
            }
         ❶ else if (reason.trap_reason == trap_type::syscall) {
                reason = maybe_resume_from_syscall(reason);
            }
        }
    }
    --snip--
}
```

我们加了一个分支来检查陷入是否由系统调用引起 ❶。如果是，我们就调用 `maybe_resume_from_syscall`，并用它返回的停止原因替换当前的停止原因。到这项工作完成，我们就可以加上面向用户的命令来启用系统调用追踪了。

#### 暴露系统调用捕获点

我们会支持几种不同的捕获点命令：`catchpoint syscall` 应当追踪所有系统调用，`catchpoint syscall none` 应当不追踪任何系统调用，而 `catchpoint syscall <syscall 列表>` 应当追踪由该列表给出的系统调用。所提供的系统调用列表应当以逗号分隔，并且允许同时使用系统调用编号和系统调用名。为了支持这个命令，我们需要一些函数把系统调用编号映射到名字。我们也会希望支持反向操作，这样当被调试进程陷入时，我们可以报告出用户可读的系统调用名。

你也许以为操作系统会为这些转换提供函数，但不幸的是它并没有。我们得自己实现它们。这看上去像是不少工作（例如，我的系统上有 360 个系统调用），但我们不必手动写每一对映射。借助一点巧思和 X-宏（X-Macro），我们可以把它自动化。

操作系统确实在 `asm/unistd_64.h` 提供了一个含有系统调用宏的头文件，它们长这样：

```cpp
--snip--
#define __NR_read 0
#define __NR_write 1
#define __NR_open 2
#define __NR_close 3
--snip--
```

我们可以稍微处理一下这个文件，得到我们想要的东西。我们的目标是生成类似下面这样的内容：

```cpp
DEFINE_SYSCALL(read,0)
DEFINE_SYSCALL(write,1)
DEFINE_SYSCALL(open,2)
DEFINE_SYSCALL(close,3)
--snip--
```

我们可以用 `sed` 把这个头文件转换成想要的格式，`sed` 是一个在所有 Unix 系统上都有的、用于过滤和转换文本的程序，通常借助正则表达式。`sed` 是一个在所有 Unix 系统上都有的、用于过滤和转换文本的程序，通常借助正则表达式。我们要用的命令如下：

```bash
$ sed -n -r 's/^#define __NR_(.+) (.+)/DEFINE_SYSCALL(\1,\2)/p' \
/usr/include/x86_64-linux-gnu/asm/unistd_64.h
```

`-n` 标志让命令不去打印任何东西。这样我们就只能打印出匹配正则表达式的那些行。接着，`-r` 指定使用扩展正则表达式（extended regular expression），这意味着我们不必对某些特殊字符进行转义。

`s/pattern/replacement/p` 这种形式会把匹配 pattern 的文本替换成给定的 replacement，然后打印出来。在正则表达式 `^#define __NR_(.+) (.+)` 中，`^` 匹配行首，`#define __NR_` 匹配那段确切的文字，而 `(.+) (.+)` 匹配系统调用名和编号，并把它们捕获下来供 replacement 字符串使用。我们用 `\1` 和 `\2` 这两个记号替换成那些圆括号分组捕获到的数据。最后，我们传入 `asm/unistd_64.h` 的路径，这个路径在你的平台上可能有所不同。

你可以把这条命令打印出来的文字粘贴进一个文件，或者用 `>filename` 重定向到某个文件。无论哪种方式，把这些 `DEFINE_SYSCALL` 行放进 `sdb/src/include/syscalls.inc`，并在顶部加一个保护宏。注意，我们把这个文件保存在 sdb/src 内部的私有包含目录里，而不是公共包含目录里。文件内容应当像这样：

```cpp
#ifndef DEFINE_SYSCALL
#error "This file is intended for textual inclusion with the\
DEFINE_SYSCALL macro defined"
#endif

DEFINE_SYSCALL(read,0)
DEFINE_SYSCALL(write,1)
DEFINE_SYSCALL(open,2)
DEFINE_SYSCALL(close,3)
--snip--
```

这个正则表达式技巧为我们省下了大量容易出错的敲打工作。现在我们用 `sdb/include/libsdb/syscalls.hpp` 里的一个新头文件把系统调用暴露给用户。这个头文件会声明把系统调用 ID 转换成系统调用名、以及反向转换的函数：

```cpp
#ifndef SDB_SYSCALLS_HPP
#define SDB_SYSCALLS_HPP

#include <string_view>

namespace sdb {
    std::string_view syscall_id_to_name(int id);
    int syscall_name_to_id(std::string_view name);
}

#endif
```

在一个名为 `sdb/src/syscalls.cpp` 的新文件里实现这些函数。我们会为 `syscall_id_to_name` 建一个大 switch 语句，并用 `std::unordered_map` 来实现 `syscall_name_to_id`。先写前者：

```cpp
#include <libsdb/syscalls.hpp>
#include <libsdb/error.hpp>

std::string_view sdb::syscall_id_to_name(int id) {
    switch (id) {
        #define DEFINE_SYSCALL(name,id) case id: return #name;
        #include "include/syscalls.inc"
        #undef DEFINE_SYSCALL
    default: sdb::error::send("No such syscall");
    }
}
```

我们把 `DEFINE_SYSCALL` 宏定义为 `case id: return #name;`，并在一个 switch 语句内部包含那个系统调用文件。那个 `#` 字符是字符串化运算符（stringification operator），它把宏参数变成字符串，从而生成像下面这样的代码：

```cpp
switch (id) {
case 0: return "read";
case 1: return "write";
case 2: return "open";
case 3: return "close";
--snip--
default: sdb::error::send("No such syscall");
}
```

为了实现 `syscall_name_to_id`，我们会在启动时初始化一个 `std::unordered_map`，然后在被请求时到这个 map 里查找 ID：

```cpp
#include <unordered_map>

namespace {
    const std::unordered_map<std::string_view, int> g_syscall_name_map = {
        #define DEFINE_SYSCALL(name,id) { #name, id },
        #include "include/syscalls.inc"
        #undef DEFINE_SYSCALL
    };
}

int sdb::syscall_name_to_id(std::string_view name) {
    if (g_syscall_name_map.count(name) != 1)
        sdb::error::send("No such syscall");
    return g_syscall_name_map.at(name);
}
```

我们把 `DEFINE_SYSCALL` 宏定义为 `{ #name, id }`，然后在一个 `std::unordered_map` 的初始化器内部包含那个系统调用文件。注意末尾的逗号，它会把各个 map 条目的初始化器分隔开。`syscall_name_to_id` 函数在这个 map 里查找给定的名字，如果存在对应的 ID 就返回它。那个宏生成的代码长这样：

```cpp
const std::unordered_map<std::string_view, int> g_syscall_name_map = {
    { "read", 0 },
    { "write", 1 },
    { "open", 2 },
    { "close", 3},
    --snip--
};
```

把 `syscalls.cpp` 加入 `sdb/src/CMakeLists.txt`：

```cmake
add_library(libsdb ... syscalls.cpp)
```

现在给 `sdb/test/tests.cpp` 加一个关于系统调用的快速测试：

```cpp
#include <libsdb/syscalls.hpp>

TEST_CASE("Syscall mapping works", "[syscall]") {
    REQUIRE(sdb::syscall_id_to_name(0) == "read");
    REQUIRE(sdb::syscall_name_to_id("read") == 0);
    REQUIRE(sdb::syscall_id_to_name(62) == "kill");
    REQUIRE(sdb::syscall_name_to_id("kill") == 62);
}
```

我们确保能够在 `read` 和 `kill` 这两个系统调用的名字与 ID 之间双向转换。这个测试应当能通过。

既然我们可以在系统调用编号和名字之间转换，我们就可以给 `sdb/tools/sdb.cpp` 加上新的捕获点命令，并在进程停止时报告系统调用信息。给 `handle_command` 加上新选项：

```cpp
--snip--
else if (is_prefix(command, "catchpoint")) {
    handle_catchpoint_command(*process, args);
}
--snip--
```

我们把系统调用捕获的处理推迟给一个 `handle_syscall_catchpoint_command` 函数，因为这样后面处理其他类型的捕获点会更方便：

```cpp
namespace {
    void handle_catchpoint_command(
          sdb::process& process, const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print_help({ "help", "catchpoint" });
            return;
        }

        if (is_prefix(args[1], "syscall")) {
            handle_syscall_catchpoint_command(process, args);
        }
    }
}
```

这个函数会解析参数，并在进程上设置系统调用捕获策略：

```cpp
#include <libsdb/syscalls.hpp>

namespace {
    void handle_syscall_catchpoint_command(
          sdb::process& process, const std::vector<std::string>& args) {
        sdb::syscall_catch_policy policy =
            sdb::syscall_catch_policy::catch_all();

        if (args.size() == 3 and args[2] == "none") {
            policy = sdb::syscall_catch_policy::catch_none();
        }
        else if (args.size() >= 3) {
            auto syscalls = split(args[2], ',');
            std::vector<int> to_catch;
            std::transform(begin(syscalls), end(syscalls),
                std::back_inserter(to_catch),
                [](auto& syscall) {
                    return isdigit(syscall[0]) ?
                        sdb::to_integral<int>(syscall).value() :
                        sdb::syscall_name_to_id(syscall);
                });
            policy = sdb::syscall_catch_policy::catch_some(std::move(to_catch));
        }

        process.set_syscall_catch_policy(std::move(policy));
    }
}
```

我们定义一个 `policy` 变量来保存新的系统调用捕获策略，并默认捕获所有系统调用。如果用户传了 `none` 作为参数，我们就把这个策略改成不捕获任何系统调用。

如果用户传了额外的参数，那些参数就代表用户想要追踪的系统调用。我们按逗号拆分参数，然后用 `std::transform` 算法来处理它们。这个算法对一个区间里的每个元素调用一个函数，把结果存到另一个区间里。这里，我们对每个参数调用一个 lambda 来检查该参数是否以数字开头。如果是，那它一定是个系统调用编号，于是我们把它解析成整数。否则，它一定是个系统调用名，于是我们对其调用 `syscall_name_to_id` 来取回对应的系统调用编号。

我们还给 `std::transform` 传了一个 `std::back_inserter(to_catch)` 值，让它对 lambda 的每次调用的结果在 `to_catch` 上调用 `push_back`。然后我们把策略设为捕获这份系统调用清单。最后，我们调用 `set_syscall_catch_policy` 来设置进程的捕获策略。

给 `print_help` 加一些关于捕获点的帮助信息：

```cpp
--snip--
if (args.size() == 1) {
    std::cerr << R"(Available commands:
--snip--
catchpoint - Commands for operating on catchpoints
--snip--
)";
}
--snip--
else if (is_prefix(args[1], "catchpoint")) {
    std::cerr << R"(Available commands:
syscall
syscall none
syscall <list of syscall IDs or names>
)";
}
```

最后，我们可以为系统调用打印扩展的停止信息。给 `get_sigtrap_info` 加一个新分支来打印这些新数据：

```cpp
--snip--
if (reason.trap_reason == sdb::trap_type::syscall) {
    const auto& info = *reason.syscall_info;
    std::string message = " ";
    if (info.entry) {
        message += "(syscall entry)\n";
        message += fmt::format("syscall: {}({:#x})",
            sdb::syscall_id_to_name(info.id),
            fmt::join(info.args, ","));
    }
    else {
        message += "(syscall exit)\n";
        message += fmt::format("syscall returned: {:#x}", info.ret);
    }
    return message;
}
--snip--
```

如果陷入是由系统调用引起的，我们就检查它是入口事件还是出口事件。对于入口事件，我们打印出系统调用的名字，后面跟着该系统的所有参数。对于出口事件，我们打印出系统调用的返回码。现在我们来测试系统调用捕获点。

#### 测试系统调用捕获点

我们在上一章写的 anti_debugger 程序，是测试系统调用追踪的一个好目标。我们用新的捕获点来试着抓它往披萨上放菠萝的现行！我们可以启动这个程序，并追踪 `write` 系统调用来在它这么做之前让程序停住。

启动程序，设置系统调用捕获策略，并越过最开始的几次 `write` 调用——它们不属于主程序。然后，你应该会遇到两次调用，其系统调用的第一个参数是 1（stdout 的指示符）。如果你越过这两次，你会看到它们分别对应函数指针的打印，以及那次被禁止的放菠萝行为：

```bash
$ tools/sdb test/targets/anti_debugger
Launched process with PID 2812
sdb> catch sys write
sdb> c
--snip--
Process 3499 stopped with signal TRAP at 0x7ffff7ea3a77 (syscall entry)
syscall: write(0x1,0x7fffffffdf30,0x8,0x7ffff7fc3908,0x7ffff7fa9f10,0x7ffff7fc9040)
0x00007ffff7ea3a77: cmp $-0x1000, %rax
0x00007ffff7ea3a7d: jnbe 0x00007FFFF7EA3AD0
0x00007ffff7ea3a7f: ret
0x00007ffff7ea3a80: sub $0x28, %rsp
0x00007ffff7ea3a84: mov %rdx, 0x18(%rsp)
sdb> c
Process 3499 stopped with signal TRAP at 0x7ffff7ea3a77 (syscall exit)
syscall returned: 0x8
0x00007ffff7ea3a77: cmp $-0x1000, %rax
0x00007ffff7ea3a7d: jnbe 0x00007FFFF7EA3AD0
0x00007ffff7ea3a7f: ret
0x00007ffff7ea3a80: sub $0x28, %rsp
0x00007ffff7ea3a84: mov %rdx, 0x18(%rsp)
sdb> c
Process 3499 stopped with signal TRAP at 0x7ffff7e259fc
0x00007ffff7e259fc: mov %eax, %r13d
0x00007ffff7e259ff: neg %r13d
0x00007ffff7e25a02: cmp $-0x1000, %eax
0x00007ffff7e25a07: mov $0x00, %eax
0x00007ffff7e25a0c: cmovbe %eax, %r13d
sdb> c
Process 3499 stopped with signal TRAP at 0x7ffff7ea3a77 (syscall entry)
syscall: write(0x1,0x5555555592a0,0x1e,0x77,0x0,0x5555555592a0)
0x00007ffff7ea3a77: cmp $-0x1000, %rax
0x00007ffff7ea3a7d: jnbe 0x00007FFFF7EA3AD0
0x00007ffff7ea3a7f: ret
0x00007ffff7ea3a80: sub $0x28, %rsp
0x00007ffff7ea3a84: mov %rdx, 0x18(%rsp)
sdb> c
Putting pineapple on pizza...
Process 3499 stopped with signal TRAP at 0x7ffff7ea3a77 (syscall exit)
syscall returned: 0x1e
0x00007ffff7ea3a77: cmp $-0x1000, %rax
0x00007ffff7ea3a7d: jnbe 0x00007FFFF7EA3AD0
0x00007ffff7ea3a7f: ret
0x00007ffff7ea3a80: sub $0x28, %rsp
0x00007ffff7ea3a84: mov %rdx, 0x18(%rsp)
```

我们来写一个简单的测试，确保进程会为这些捕获点停下来。我们会同时检查入口中断和出口中断是否都生效。给 `sdb/test/tests.cpp` 加上这个用例：

```cpp
#include <fcntl.h>

TEST_CASE("Syscall catchpoints work", "[catchpoint]") {
    auto dev_null = open("/dev/null", O_WRONLY);
    auto proc = process::launch("targets/anti_debugger", true, dev_null);

    auto write_syscall = sdb::syscall_name_to_id("write");
    auto policy = sdb::syscall_catch_policy::catch_some({ write_syscall });
    proc->set_syscall_catch_policy(policy);

    proc->resume();
    auto reason = proc->wait_on_signal();

    REQUIRE(reason.reason == sdb::process_state::stopped);
    REQUIRE(reason.info == SIGTRAP);
    REQUIRE(reason.trap_reason == sdb::trap_type::syscall);
    REQUIRE(reason.syscall_info->id == write_syscall);
    REQUIRE(reason.syscall_info->entry == true);

    proc->resume();
    reason = proc->wait_on_signal();

    REQUIRE(reason.reason == sdb::process_state::stopped);
    REQUIRE(reason.info == SIGTRAP);
    REQUIRE(reason.trap_reason == sdb::trap_type::syscall);
    REQUIRE(reason.syscall_info->id == write_syscall);
    REQUIRE(reason.syscall_info->entry == false);

    close(dev_null);
}
```

我们不想让这个程序的输出污染测试运行器的输出。通常确保这一点的办法，是把程序的输出重定向到 `/dev/null`——它就像一个吞掉任何发往它的东西的黑洞。为此，我们为 `/dev/null` 打开一个文件描述符，并在启动进程时把它作为 stdout 描述符传进去。然后我们找到 `write` 系统调用的 ID，设置进程的捕获策略，并恢复运行两次，确保我们这两次都是因系统调用而停止，系统调用与我们提供的 ID 相同，并且 `entry` 字段被正确设置。最后，我们关闭 `/dev/null` 的文件描述符。

### 信号与中断的内部机制

我们已经改进了调试器的信号处理，并实现了系统调用捕获点。让我们深入探究这些功能在 Linux 底下是如何工作的。以带 `PTRACE_PEEKUSER` 的 `ptrace` 为例：这个调用究竟是如何真正进入内核空间（kernel space）、保存当前寄存器，并把它们传达给用户的？Linux 内核在 `linux/kernel/ptrace.c` 把 `ptrace` 定义为一个系统调用：

```cpp
SYSCALL_DEFINE4(ptrace, long, request, long, pid, unsigned long, addr,
                unsigned long, data) {
    --snip--
}
```

这个相当丑陋又复杂的宏，负责搭建关于这个系统调用的元数据，比如它的名字和参数类型，然后定义一个名为 `sys_<name>` 的函数。在本例中，这个宏定义了 `sys_ptrace`。

不过，这并不是我们调用 `ptrace` 时所调用的函数。我们处在用户空间（user space），而不是内核空间，所以我们调用的是 C 标准库里的函数。在 GNU 的实现 glibc 里，这个函数位于 `glibc/sysdeps/unix/sysv/linux/ptrace.c`。它其实相当短：

```cpp
long int
ptrace (enum __ptrace_request request, ...)
{
  long int res, ret;
  va_list ap;
  pid_t pid;
  void *addr, *data;

  va_start (ap, request);
  pid = va_arg (ap, pid_t);
  addr = va_arg (ap, void *);
  data = va_arg (ap, void *);
  va_end (ap);

  if (request > 0 && request < 4)
    data = &ret;

❶ res = INLINE_SYSCALL (ptrace, 4, request, pid, addr, data);

  if (res >= 0 && request > 0 && request < 4)
    {
      __set_errno (0);
      return ret;
    }

  return res;
}
```

魔法就发生在那个 `INLINE_SYSCALL` 宏调用处 ❶。通过 glibc 构建系统里的一堆代码生成机制，它最终会执行一条 `syscall` 指令，并把 `rax` 设为 101。

为什么是 101？本质上，在 Linux 内核里，构建系统里的一些代码生成机制定义了系统调用的编号——无论它们是特定于 32 位还是 64 位架构，还是两者通用——以及每个系统调用的名字，还有该系统调用被执行时要调用的 C 函数。你可以在 https://github.com/torvalds/linux 找到 Linux 内核源代码。你会看到 `arch/x86/entry/syscalls/syscall_64.tbl` 里有一个像这样的条目：

```text
101     64    ptrace    sys_ptrace
```

这就是作为 `SYSCALL_DEFINE4` 调用一部分而定义的 `sys_ptrace` 函数。

让我们探究一下 `syscall` 指令的执行与 `sys_ptrace` 的调用之间的联系。内核初始化时会调用一个名叫 `syscall_init` 的函数，它位于 `arch/x86/kernel/cpu/common.c`。`syscall_init` 的头几行长这样：

```cpp
void syscall_init(void)
{
    wrmsr(MSR_STAR, 0, (__USER32_CS << 16) | __KERNEL_CS);
    wrmsrl(MSR_LSTAR, (unsigned long)entry_SYSCALL_64);
    --snip--
}
```

那个 `wrmsrl` 函数代表「write model specific 64-bit register（写模型专用 64 位寄存器）」，指的是那些允许对关键操作系统任务进行配置的寄存器。`MSR_LSTAR` 是用来配置系统调用的寄存器。当处理器执行一条 `syscall` 指令时，它会执行存储在该寄存器中的地址处的函数。这本质上是在硬件里设置了一个回调函数，让 CPU 在执行 `syscall` 指令时调用 `entry_SYSCALL_64`。

`entry_SYSCALL_64` 函数位于 `arch/x86/entry/entry_64.S`，它不是用 C 写的，而是用汇编写的。它的定义又长又细，但让我们看其中的几行：

```asm
SYM_CODE_START(entry_SYSCALL_64)
    --snip--
    PUSH_AND_CLEAR_REGS rax=$-ENOSYS
    --snip--
    call     do_syscall_64

 --snip--
SYM_CODE_END(entry_SYSCALL_64)
```

`PUSH_AND_CLEAR_REGS` 宏负责把系统寄存器的当前状态保存到栈上，格式与 `pt_regs` C 结构体精确匹配：

```asm
.macro PUSH_AND_CLEAR_REGS rdx=%rdx rcx=%rcx rax=%rax save_ret=0
    PUSH_REGS rdx=\rdx, rcx=\rcx, rax=\rax, save_ret=\save_ret
    CLEAR_REGS
.endm

.macro PUSH_REGS rdx=%rdx rcx=%rcx rax=%rax save_ret=0
    .if \save_ret
    pushq    %rsi          /* pt_regs->si */
    movq     8(%rsp), %rsi /* Temporarily store the return address in %rsi */
    movq     %rdi, 8(%rsp) /* pt_regs->di (overwriting original return address) */
    .else
    pushq    %rdi          /* pt_regs->di */
    pushq    %rsi          /* pt_regs->si */
    .endif
    pushq    \rdx          /* pt_regs->dx */
    pushq    \rcx          /* pt_regs->cx */
    pushq    \rax          /* pt_regs->ax */
    pushq    %r8           /* pt_regs->r8 */
    pushq    %r9           /* pt_regs->r9 */
    pushq    %r10          /* pt_regs->r10 */
    pushq    %r11          /* pt_regs->r11 */
    pushq    %rbx          /* pt_regs->rbx */
    pushq    %rbp          /* pt_regs->rbp */
    pushq    %r12          /* pt_regs->r12 */
    pushq    %r13          /* pt_regs->r13 */
    pushq    %r14          /* pt_regs->r14 */
    pushq    %r15          /* pt_regs->r15 */
    UNWIND_HINT_REGS

    .if \save_ret
    pushq    %rsi          /* Return address on top of stack */
    .endif
.endm
```

然后 `entry_SYSCALL_64` 函数调用 `do_syscall_64`，后者与从那个系统调用表生成的代码挂上钩，并调用 `sys_ptrace`。于是，我们已经从用户空间出发，穿过 glibc，经由 CPU 的系统调用处理函数进入内核空间，在那里保存了寄存器的状态，并调用了 `sys_ptrace`。

`sys_ptrace` 函数本身处理一些与架构无关的命令，比如 `PTRACE_ATTACH` 和 `PTRACE_INTERRUPT`，并执行安全检查以确保调用者确实被允许调用 `ptrace`。然后，它分派到架构相关的处理函数，在我们的例子里就是 `arch/x86/kernel/ptrace.c` 里的 `arch_ptrace`。`PTRACE_POKEUSER` 的代码长这样：

```cpp
case PTRACE_POKEUSR: /* Write the word at location addr in the USER area */
    ret = -EIO;
    if ((addr & (sizeof(data) - 1)) || addr >= sizeof(struct user))
        break;

    if (addr < sizeof(struct user_regs_struct))
        ret = putreg(child, addr, data);
    else if (addr >= offsetof(struct user, u_debugreg[0]) &&
             addr <= offsetof(struct user, u_debugreg[7])) {
        addr -= offsetof(struct user, u_debugreg[0]);
        ret = ptrace_set_debugreg(child,
                addr / sizeof(data), data);
    }
    break;
```

`PTRACE_POKEUSER` 命令给人一种它正在写入一块被整齐映射的内存区域的错觉，但在 x64 上这其实是彻头彻尾的谎言。如果你试图读取任何不是 GPR 或调试寄存器的东西，它会返回一个错误码。还记得吗？在第 5 章里，我们不得不对 FPU 寄存器使用 `PTRACE_SETFPREGS` 而不是 `PTRACE_POKEUSER`。原因就在这里。

`putreg` 函数包含好几层间接，但最终会写入前面展示过的 `pt_regs` 结构体——它是在系统调用处理函数被调用时构建在栈上的。

当系统调用退出时，控制权交还给 `arch/x86/entry/entry_64.S` 里的汇编代码。它可以从几种不同的方法中选择一种回到用户态进程，但在所有方法里，它首先都会调用 `POP_REGS`：

```asm
.macro POP_REGS pop_rdi=1
    popq %r15
    popq %r14
    popq %r13
    popq %r12
    popq %rbp
    popq %rbx
    popq %r11
    popq %r10
    popq %r9
    popq %r8
    popq %rax
    popq %rcx
    popq %rdx
    popq %rsi
    .if \pop_rdi
    popq %rdi

    .endif
.endm
```

这个函数从栈上恢复所有寄存器。因为 `putreg` 把所有的修改都写入了 `sys_ptrace` 调用内部的这个结构体，所以这个恢复操作就把期望的值写进了系统寄存器，从而完成了整个过程。

信号会触及 Linux 内核里非常相似的部分。特别地，让我们看看当进程执行一条 `int3` 指令时，一个 SIGTRAP 是如何被发送给它的。`int3` 指令是 `int <n>` 指令的一个特殊版本。当操作系统启动时，它会向硬件注册一堆中断处理函数（interrupt handler），这些函数在各种情况下被调用，而 `int <n>` 会产生对索引为 n 的中断处理函数的调用。在 x64 上，`int 3` 有自己专属的指令，这样它可以被编码成单个字节，从而让设置断点更容易。

内核在 `arch/x86/kernel/idt.c` 里设置中断处理函数，它把 `asm_exc_int3` 定义为中断 3 的处理函数：

```cpp
static const __initconst struct idt_data early_idts[] = {
    --snip--
    SYSG(X86_TRAP_BP, asm_exc_int3),
    --snip--
};

void __init idt_setup_early_traps(void)
{
    idt_setup_from_table(
        idt_table, early_idts, ARRAY_SIZE(early_idts), true);
    load_idt(&idt_descr);
}
```

你会发现 `X86_TRAP_BP` 在 `arch/x86/include/asm/trapnr.h` 里被定义为 3，所以这个文件把中断 3 的处理函数设成了 `asm_exc_int3`。在 `arch/x86/kernel/traps.c` 里，这个函数向进程发送一个 SIGTRAP：

```cpp
DEFINE_IDTENTRY_RAW(exc_int3)
{
    --snip--
    do_int3_user(regs);
    --snip--
}

static void do_int3_user(struct pt_regs *regs)
{
    if (do_int3(regs))
        return;

    cond_local_irq_enable(regs);
    do_trap(X86_TRAP_BP, SIGTRAP, "int3", regs, 0, 0, NULL);

    cond_local_irq_disable(regs);
}
```

那个 `do_trap` 调用触发了 SIGTRAP。我们成功地把 `int3` 指令的执行一直追踪到了内核向进程发送 SIGTRAP 的那一刻！

### 本章小结

在本章中，你扩展了你的调试器，使它能从命令行优雅地处理信号，并向用户汇报关于信号的详细信息。你还给调试器加上了系统调用追踪的支持。最后，我们深入探究了 Linux 内核如何处理信号和中断（interrupt），并看到了操作系统里为了支撑这些工具而真正执行的代码。

在下一章，你将实现一个 ELF 解析器，这是给你的调试器加上源码级调试支持的第一步。

### 自测题

1. 哪个函数负责在进程上安装信号处理函数？
2. 当在命令行按下 CTRL-C 时，会向进程发送哪个信号？
3. 什么是可重入函数？
4. 哪个函数用来设置进程的进程组？
5. x64 上哪个调试寄存器是状态寄存器？
6. 哪个 `ptrace` 请求会让它在系统调用入口和出口处停下？

（答案见附录）


## 第 11 章　目标文件

> 本章对应原书第 247–282 页。

> 精灵的厄运在于不朽，
> 在于热爱这世界的美，
> 在于以他们精致与完美的天赋，
> 令这美绽放到极致。
> ——J. R. R. 托尔金，《精灵宝钻》

是时候来读一读 ELF 这部"圣典"了。我说的不是《精灵宝钻》，而是 System V ABI 基础规范，它描述了 ELF 目标文件格式；此外还有规定了 x64 专属部分的 x64 补篇。调试器需要解析与正在运行的进程相关的 ELF 文件，这样它才能取出调试信息、为某个给定的函数定位代码，等等。要从 ELF 文件中抽取信息，我们本可以依赖众多现成的开源 ELF 解析器之一。不过，既然我们选择了"重造轮子"，那干脆把雕刻岩石所用的凿子也一并重造了吧。在本章中，我们将实现一个新的类 `sdb::elf`，它能够解析 ELF 文件，并把其中包含的数据暴露给库的其余部分。

### 什么是 ELF？

ELF 文件可以是可执行程序、共享库、静态库（在规范中称为重定位文件，relocatable file），以及核心转储（core dump，即为了调试崩溃进程而抓取的内存与寄存器快照）。为了容纳所有这些形态，ELF 文件使用节（section）和段（segment）来传达与链接和执行二进制文件都相关的信息。

#### 节与段

ELF 在节（section）中传达链接期信息——节是二进制文件中带有相应标志（flag）和属性（attribute）的命名区域。这些标志包含诸如"该节存放的是代码还是字符串"以及"链接器能否把它与正在链接的其他 ELF 文件中相同的节合并"之类的信息。

ELF 文件在执行期信息方面则通过段（segment）来传达。段没有名字，但包含与程序执行相关的标志和属性，例如应该把程序加载到内存的什么位置、那块内存应当具有怎样的访问权限（permission）。

重要的是，节和段提供了对同一份数据的不同视图（view）。我用一个例子来说明。如果你运行 `readelf --sections --segments test/targets/anti_debugger`，你会得到类似下面这样的输出：

```text
Section Headers:
  [Nr] Name              Type            Address           Offset
       Size              EntSize         Flags Link Info Align
  [ 0]                   NULL            0000000000000000 00000000
       0000000000000000 0000000000000000           0     0     0
  [ 1] .interp           PROGBITS        0000000000000318 00000318
       000000000000001c 0000000000000000   A       0     0     1
  [ 2] .note.gnu.pr[...] NOTE            0000000000000338 00000338
       0000000000000030 0000000000000000   A       0     0     8
  [ 3] .note.gnu.bu[...] NOTE            0000000000000368 00000368
       0000000000000024 0000000000000000   A       0     0     4
  [ 4] .note.ABI-tag     NOTE            000000000000038c 0000038c
       0000000000000020 0000000000000000   A       0     0     4
  [ 5] .gnu.hash         GNU_HASH        00000000000003b0 000003b0
       0000000000000024 0000000000000000   A       6     0     8

Program Headers:
  Type            Offset             VirtAddr           PhysAddr
                                  FileSiz            MemSiz              Flags Align
  PHDR            0x0000000000000040 0x0000000000000040 0x0000000000000040
                  0x00000000000002d8 0x00000000000002d8 R       0x8
  INTERP          0x0000000000000318 0x0000000000000318 0x0000000000000318
                  0x000000000000001c 0x000000000000001c R       0x1
       [Requesting program interpreter: /lib64/ld-linux-x86-64.so.2]

LOAD           0x0000000000000000 0x0000000000000000 0x0000000000000000
               0x00000000000005f0 0x00000000000005f0 R       0x1000
LOAD           0x0000000000001000 0x0000000000001000 0x0000000000001000
               0x0000000000000149 0x0000000000000149 R E     0x1000
LOAD           0x0000000000002000 0x0000000000002000 0x0000000000002000
               0x00000000000000c0 0x00000000000000c0 R       0x1000

 Section to Segment mapping:
  Segment Sections...
   01     .interp
   02     .interp .note.gnu.build-id .gnu.hash .dynsym .dynstr
   03     .text
   04     .eh_frame
   05     .dynamic
```

为了简洁起见，我把输出缩短为前五个节和前五个段。从中你可以看到三块信息：节头（section header），描述文件中的各个节；程序头（program header），描述文件中的各个段；以及节与段之间的映射关系。

以 0x318 到 0x334 之间的字节为例。这些字节既属于 `.interp` 节，也属于段 1：

```text
  [Nr] Name             Type             Address           Offset
       Size             EntSize          Flags Link Info Align
  [ 1] .interp          PROGBITS         0000000000000318 00000318
       000000000000001c 0000000000000000   A       0     0     1

  Type           Offset             VirtAddr           PhysAddr
                 FileSiz            MemSiz              Flags Align
  INTERP         0x0000000000000318 0x0000000000000318 0x0000000000000318
                 0x000000000000001c 0x000000000000001c R       0x1

 Section to Segment mapping:
   01     .interp
```

`.interp` 节跨越了文件偏移 0x318 到 0x334。段 1 的类型为 `INTERP`，跨越的也是同样的文件偏移。节到段的映射表明，段 1 与 `.interp` 节对应的是同一份数据。

注意，节与段之间的映射并不是一一对应的。段 0（即程序头）不映射到任何节。段 2 覆盖了多个节，这些节会被当成一个整体块加载进内存。`.interp` 节出现在多个段中，因为它既给出了动态加载器（dynamic loader）的路径（在 `INTERP` 段类型中），又被加载进了内存（在 `LOAD` 段类型中）。

在本章中，我们将完全聚焦于节，而不是段。当我们后续在第 17 章更详细地讨论程序加载时，你会学到更多关于段和程序头的内容。不过在那之前，我们先来看一看 ELF 文件的总体结构。

#### 文件结构

每个 ELF 文件都以一个 ELF 文件头（ELF header）开头，它给出关于文件的高层信息，例如去哪里找节头和程序头、文件面向的是什么架构、它属于哪一种目标文件（可执行文件、共享库、可重定位文件，还是核心转储）。通常程序头紧随其后，正如我们刚刚看到的，它描述了各个段。程序头之后是文件的主要数据，这些数据既可以被看作节，也可以被看作段。最后是节头，它描述各个节。因此，我们可以对 ELF 文件取两种视图：链接视图（linking view）和执行视图（execution view），如图 11-1 所示。

**图 11-1：ELF 文件的布局**

```text
                                       ELF header
                  Linking                               Execution
                   view         Program headers           view

                    Section 1                               Segment 1


                    Section 2
                                              Data              Segment 2

                    Section 3
                                                                Segment 3


                                     Section headers
```

有些节是特殊的，ELF 规范详细规定了它们的编码方式。例子包括用于存放文本数据的字符串表（string table），以及用于描述函数、变量等实体以供链接之用的符号表（symbol table）。我们将在本章后续部分详细考察这些格式。

### ELF 文件头解析

让我们从解析 ELF 文件头开始我们的解析器。在整段代码中，我们都会依赖 Linux 提供的 `elf.h` 头文件中已经定义好的类型。这能把我们要做的那些枯燥繁琐的活儿降到最少。`elf.h` 头文件定义了贯穿整个文件头所用到的数据类型：

```cpp
typedef uint64_t       Elf64_Addr;
typedef uint16_t       Elf64_Half;
typedef int16_t        Elf64_SHalf;
typedef uint64_t       Elf64_Off;
typedef uint32_t       Elf64_Sword;
typedef uint32_t       Elf64_Word;
typedef uint64_t       Elf64_Xword;
typedef int64_t        Elf64_Sxword;
```

这些方便的 typedef 让你不必去记地址之类的东西具体用的是哪种整型。该头文件还定义了用于 64 位 ELF 文件头的 `Elf64_Ehdr` 类型：

```cpp
typedef struct elf64_hdr {
    unsigned char e_ident[EI_NIDENT]; // ELF "magic number"
    Elf64_Half e_type;          // Executable, shared lib, relocatable, core
    Elf64_Half e_machine;       // Architecture, e.g., EM_X86_64 for x64
    Elf64_Word e_version;       // Version, must be 1
    Elf64_Addr e_entry;         // Entry point virtual address
    Elf64_Off e_phoff;          // Program header table file offset
    Elf64_Off e_shoff;          // Section header table file offset
    Elf64_Word e_flags;         // Processor-specific flags
    Elf64_Half e_ehsize;        // ELF header size
    Elf64_Half e_phentsize;     // Program header size
    Elf64_Half e_phnum;         // Number of program headers
    Elf64_Half e_shentsize;     // Section header size
    Elf64_Half e_shnum;         // Number of section headers
    Elf64_Half e_shstrndx;      // Section that holds the string table
} Elf64_Ehdr;
```

魔数（magic number）是一串固定的字节序列，用来标识这块二进制数据确实是一个 ELF 文件。其他字段的含义请查阅行内注释。

在 `sdb/include/libsdb/elf.hpp` 创建一个新文件，开始实现 `sdb::elf`：

```cpp
#ifndef SDB_ELF_HPP
#define SDB_ELF_HPP

#include <filesystem>
#include <elf.h>

namespace sdb {
    class elf {
    public:
        elf(const std::filesystem::path& path);
        ~elf();

        elf(const elf&) = delete;
        elf& operator=(const elf&) = delete;

        std::filesystem::path path() const { return path_; }
        const Elf64_Ehdr& get_header() const { return header_; }

    private:
        int fd_;
        std::filesystem::path path_;
        std::size_t file_size_;
        std::byte* data_;
        Elf64_Ehdr header_;
    };
}

#endif
```

构造函数接受一个磁盘上 ELF 文件的路径。我们声明了一个析构函数，因为在销毁一个 `elf` 对象时我们需要做一些清理工作。这些 `elf` 对象应当是唯一的，所以我们删除了拷贝操作，然后定义了一些成员，用来存放该 ELF 文件已打开的文件描述符（file descriptor）、文件路径与大小、指向文件字节的指针，以及文件头信息。

ELF 文件可能有数兆字节甚至数吉字节之大。处理大文件的一种便捷方式是使用 `mmap` 系统调用（syscall）把它们映射到我们进程的虚拟内存中，从而让我们装作已经把整个文件读进了内存。这样，操作系统便可以在需要的时候负责从磁盘加载文件的必要部分。创建一个 `sdb/src/elf.cpp` 文件，并这样实现构造函数：让它 `mmap` 这个 ELF 文件，并把文件头的字节复制到 `header_` 成员中：

```cpp
#include <sys/types.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <libsdb/elf.hpp>
#include <libsdb/error.hpp>
#include <libsdb/bit.hpp>

sdb::elf::elf(const std::filesystem::path& path) {
    path_ = path;

    if ((fd_ = open(path.c_str(), O_RDONLY)) < 0) {
        error::send_errno("Could not open ELF file");
    }

    struct stat stats;
    if (fstat(fd_, &stats) < 0) {
        error::send_errno("Could not retrieve ELF file stats");
    }
    file_size_ = stats.st_size;

    void* ret;

    if ((ret = mmap(0, file_size_, PROT_READ, MAP_SHARED, fd_, 0)) == MAP_FAILED) {
        close(fd_);
        error::send_errno("Could not mmap ELF file");
    }
    data_ = reinterpret_cast<std::byte*>(ret);

    std::copy(data_, data_ + sizeof(header_), as_bytes(header_));
}
```

首先，我们用 `open` 系统调用打开文件。接着用 `fstat` 找出文件的大小。这个函数接受一个文件描述符和一个指向 `stat` 对象的指针，并会用一大堆关于该文件的元数据填充这个 `stat` 对象。注意，当你声明 `stats` 时，必须写成 `struct stat stats` 而不是仅仅 `stat stats`，因为全局命名空间里已经存在一个名为 `stat` 的函数；`struct` 关键字消除这个声明的歧义。

在打开文件并获知它的大小之后，我们把它映射进虚拟内存。我们把 0 作为第一个参数，这指示 `mmap` 自行选择把这块内存映射到哪里。我们传入文件的大小，并告诉 `mmap` 以只读方式映射它（`PROT_READ`）。我们还需要传入一个标志，表明如何处理写入，不过在此场景下我们选择哪个标志都无所谓，因为内存是以只读方式映射的，所以我们传入 `MAP_SHARED`。如果我们映射期间底层文件被修改，内存映射会随之更新，但我们并不打算处理这种情况。最后，我们传入想要映射的那个文件的文件描述符，以及一个偏移量 0，表示映射整个文件。

映射完成后，我们把返回的指针转型为指向字节的指针，存入 `data_` 成员，并把文件头复制到 `header_` 成员中。现在我们可以从 `data_` 读取，从而从 ELF 文件内部的任意位置取回信息，而无需自己复制数据。漂亮！

请确保在析构函数里关闭文件并解除内存映射：

```cpp
sdb::elf::~elf() {
    munmap(data_, file_size_);
    close(fd_);
}
```

同时把 `elf.cpp` 加入 `sdb/src/CMakeLists.txt`：

```cmake
add_library(libsdb ... elf.cpp)
```

接下来，我们可以解析节头了。

### 节头解析

节头表（section header table）位于从文件开头起算、偏移量为 `header_.e_shoff` 的地方。换句话说，`header_.e_shoff` 字段给出的是节头表的文件偏移量。每个表项都是 `Elf64_Shdr` 类型：

```cpp
typedef struct elf64_shdr {
    Elf64_Word sh_name;        // Section name as string table index
    Elf64_Word sh_type;        // Type, e.g., code, string/symbol table
    Elf64_Xword sh_flags;      // Section attributes, e.g., writable during execution
    Elf64_Addr sh_addr;        // Virtual load address
    Elf64_Off sh_offset;       // File offset
    Elf64_Xword sh_size;       // Section size in bytes
    Elf64_Word sh_link;        // Index of an associated section
    Elf64_Word sh_info;        // Additional info, e.g., section group info
    Elf64_Xword sh_addralign;  // Section alignment
    Elf64_Xword sh_entsize;    // Entry size if the section holds a table
} Elf64_Shdr;
```

我们要给 `sdb::elf` 添加一个新成员来存放节头，以及一个私有的成员函数来解析它们：

```cpp
#include <vector>

namespace sdb {
    class elf {
        --snip--

    private:
        void parse_section_headers();

        --snip--
        std::vector<Elf64_Shdr> section_headers_;
    };
}
```

在 `sdb/src/elf.cpp` 中实现这个成员，从 `header_.e_shoff` 复制数据。节头的数量可以在 `header_.e_shnum` 中找到。同时，在 `elf` 构造函数的末尾加上对 `parse_section_headers` 的调用：

```cpp
sdb::elf::elf(const std::filesystem::path& path) {
    --snip--
    parse_section_headers();
}

void sdb::elf::parse_section_headers() {
    section_headers_.resize(header_.e_shnum);
    std::copy(data_ + header_.e_shoff,
        data_ + header_.e_shoff + sizeof(Elf64_Shdr) * header_.e_shnum,
        reinterpret_cast<std::byte*>(section_headers_.data()));
}
```

我们根据 ELF 文件头所声明的节的数量，调整 `section_headers_` 成员的大小。然后把这些节头全部复制到这个 vector 中。为了确定要复制的字节数，我们从文件头给出的偏移量开始，把单个节头的大小乘以节的总数。

我们必须处理一种特殊情况，它发生在文件含有大量节的时候。ELF 保留了一段节索引区间供特殊用途使用，如果节的数量达到了这个上限，文件就会把节的数量存到别的地方。更具体地说，如果一个文件含有 0xff00 个或更多节，它会把 `e_shnum` 置为 0，并把节的数量存进第一个节头的 `sh_size` 字段。为了适应这一事实，请像下面这样修改你刚刚写好的代码：

```cpp
void sdb::elf::parse_section_headers() {
    auto n_headers = header_.e_shnum;
    if (n_headers == 0 and header_.e_shentsize != 0) {
        n_headers = from_bytes<Elf64_Shdr>(data_ + header_.e_shoff).sh_size;
    }

    section_headers_.resize(n_headers);
    std::copy(data_ + header_.e_shoff,
        data_ + header_.e_shoff + sizeof(Elf64_Shdr) * n_headers,
        reinterpret_cast<std::byte*>(section_headers_.data()));
}
```

如果文件声明的头数量为 0，却又指定了节头大小这个字段，那就说明节的数量多于 0xff00，于是我们读取第一个节头的 `sh_size` 字段，从而得到真正的头数量。然后，我们像之前一样继续处理。

既然我们已经解析了节头，就可以编写函数来访问符号表和字符串表了，它们是特殊的节。我们先从字符串表开始。

### 字符串表

字符串表（string table）是一串以空字符（null）结尾的字符串的列表。它允许 ELF 文件的其余部分通过一个指向字符串表的字节偏移量来引用某个字符串。通常，一个 ELF 文件有两个字符串表：通用字符串表，存放在 `.strtab` 节中；以及节名字字符串表，存放在 `.shstrtab` 节中。某些文件可能还会有一个 `.dynstr` 表，其中包含用于动态链接的字符串。表 11-1 展示了一个字符串表的例子。

**表 11-1：一个字符串表的例子**

| 索引 | +0 | +1 | +2 | +3 | +4 | +5 | +6 | +7 | +8 | +9 |
|---|---|---|---|---|---|---|---|---|---|---|
| 0  | \0 | M  | i  | l  | k  | s  | h  | a  | k  | e  |
| 10 | \0 | s  | h  | a  | k  | e  | \0 | n  | o  | \0 |

字符串表总是以一个空终止符开头，这意味着对索引 0 的引用编码的是空字符串。正如你所见，表中可以重复字符串，也允许我们引用子串。例如，我们在这个表中能够引用的一些字符串包括 "Milkshake"（索引 1）、"shake"（索引 5）、"shake"（索引 11），以及 "no"（索引 17）。我们先从解析节名字字符串表开始。

#### 获取节名

为了支持取回节名，请在 `sdb/include/libsdb/elf.hpp` 中给 `sdb::elf` 添加一个 `get_section_name` 函数：

```cpp
#include <string_view>

namespace sdb {
    class elf {
    public:
        --snip--
        std::string_view get_section_name(std::size_t index) const;
        --snip--
    };
}
```

现在在 `sdb/src/elf.cpp` 中实现这个函数：先找到由 ELF 文件头给出的索引所对应的节名字字符串表，然后取出该节中给定偏移量处的字符串：

```cpp
std::string_view sdb::elf::get_section_name(std::size_t index) const {
    auto& section = section_headers_[header_.e_shstrndx];
    return { reinterpret_cast<char*>(data_) + section.sh_offset + index };
}
```

ELF 文件头的 `e_shstrndx` 字段标识了存放节名所用字符串表的那个节（通常是 `.shstrtab`）。我们取出这个节的节头，然后返回从该节内给定索引开始的那个字符串。

#### 构建节映射

接下来，我们构建一个从节名到节头的映射。这会让查找节变得容易得多。请在 `sdb/include/libsdb/elf.hpp` 中给 `sdb::elf` 添加一个存放节映射的新私有成员，以及一些按节名取回节信息的成员函数；同时添加一个用于构建映射的私有成员函数。请做如下修改：

```cpp
#include <unordered_map>
#include <optional>
#include <libsdb/types.hpp>

namespace sdb {
    class elf {
    public:
        --snip--

        std::optional<const Elf64_Shdr*>
        get_section(std::string_view name) const;
        span<const std::byte> get_section_contents(std::string_view name) const;

    private:
        --snip--
        void build_section_map();
        --snip--
        std::unordered_map<std::string_view, Elf64_Shdr*> section_map_;
    };
}
```

`get_section` 函数会返回一个指向具有给定名字的节对应的节头的指针（如果存在的话），而 `get_section_contents` 函数会返回一个包含该节数据的字节 `span`。我们将从构造函数里调用 `build_section_map` 这个私有成员，它会初始化 `section_map_` 成员，也就是把节名映射到节头。`build_section_map` 的实现方法是：从字符串表中取出每个节的节名，然后更新这个私有映射。同时请在 `elf` 构造函数中调用这个函数：

```cpp
sdb::elf::elf(const std::filesystem::path& path) {
    --snip--
    build_section_map();
}

void sdb::elf::build_section_map() {
    for (auto& section : section_headers_) {
        section_map_[get_section_name(section.sh_name)] = &section;
    }
}
```

我们遍历所有节头，往映射里添加一项，从那个节的名字指向该节的节头。接下来我们实现 `get_section`，它只是做一次带检查的映射查找：

```cpp
std::optional<const Elf64_Shdr*>
sdb::elf::get_section(std::string_view name) const {
    if (section_map_.count(name) == 0) {
        return std::nullopt;
    }
    return section_map_.at(name);
}
```

如果节映射中不包含给定的名字，我们就返回一个空的 `optional`。否则，我们返回指向相关节头的指针。`get_section_contents` 函数可以借用 `get_section`：

```cpp
sdb::span<const std::byte>
sdb::elf::get_section_contents(std::string_view name) const {
    if (auto sect = get_section(name); sect) {
        return { data_ + sect.value()->sh_offset, sect.value()->sh_size};
    }
    return { nullptr, std::size_t(0) };
}
```

我们尝试取回具有给定名字的节。`if (auto var = init; var)` 这种语法让我们可以初始化一个变量并测试它的值，而无需在 `if` 语句的作用域之外声明这个变量。如果我们找到了具有给定名字的节，就返回一个代表该节所包含区域的 `span`。否则，我们返回一个空的 `span`。

既然已经具备了节查找的能力，接下来我们要定位 `.strtab` 或 `.dynstr` 节，并添加在通用字符串表中按索引查找字符串的支持。

#### 解析通用字符串表

通用字符串表存放在 `.strtab` 节中，不过某些 ELF 文件可能只有一个简略版的 `.dynstr` 节，而没有 `.strtab` 节。为了按索引从表中取回一个字符串，请给 `sdb::elf` 添加一个 `get_string` 函数：

```cpp
namespace sdb {
    class elf {
    public:
        --snip--
        std::string_view get_string(std::size_t index) const;
        --snip--
    };
}
```

这个函数会类似于 `get_section_name`，但它是在 `.strtab` 或 `.dynstr` 节中查找字符串，而不是在 `.shstrtab` 节中。在 `sdb/src/elf.cpp` 中实现它：

```cpp
std::string_view sdb::elf::get_string(std::size_t index) const {
    auto opt_strtab = get_section(".strtab");
    if (!opt_strtab) {
        opt_strtab = get_section(".dynstr");
        if (!opt_strtab) return "";
    }
    return {
        reinterpret_cast<char*>(data_) + opt_strtab.value()->sh_offset + index
    };
}
```

我们取出对应 `.strtab` 或 `.dynstr` 节的节头，然后返回从该节内给定偏移量开始的那个字符串。

**注意**：尽管大多数 ELF 文件都有一个通用字符串表，但在某些情况下，它们可能会给不同的节分配不同的字符串表。处理字符串表更稳健的做法是，读取该字符串表索引所属节头的 `sh_link` 字段，它会提供那个节对应的字符串表的节索引。为了简单起见，我选择假设存在一个通用字符串表。

现在，在我们继续解析符号表之前，需要更仔细地思考一下系统中存在的各种地址。

### 文件地址、文件偏移与虚拟地址

目前，我们有一个存放虚拟地址的类型（`sdb::virt_addr`），但还没有存放文件地址（file address）或文件偏移（file offset）的类型。由于符号表以文件地址的形式提供某个函数的地址信息，所以我们需要一个表示它们的类型。我们还需要一个表示文件偏移的类型，因为下一章要解析的 DWARF 信息会大量使用文件偏移。

我们来写一个 `sdb::file_addr` 类型，用来存放文件地址，并实现文件地址与虚拟地址之间的转换例程。我们还要写一个 `sdb::file_offset` 类型，用来存放文件偏移。请在 `sdb/include/libsdb/types.hpp` 中给 `sdb::virt_addr` 添加一个函数，用来把虚拟地址转换成给定 ELF 文件中的 `sdb::file_addr` 类型：

```cpp
namespace sdb {
    class file_addr;
    class elf;
    class virt_addr {
    public:
        --snip--
        file_addr to_file_addr(const elf& obj) const;
        --snip--
    };
}
```

我们前向声明（forward-declare）`sdb::file_addr` 和 `sdb::elf`，以便能在 `to_file_addr` 的函数声明里用到它们。现在在同一个文件中定义 `sdb::file_addr`：

```cpp
namespace sdb {
    class file_addr {
    public:
        file_addr() = default;
        file_addr(const elf& obj, std::uint64_t addr)
            : elf_(&obj), addr_(addr) {}

        std::uint64_t addr() const {
            return addr_;
        }
        const elf* elf_file() const {
            return elf_;
        }

        virt_addr to_virt_addr() const;

    private:
        const elf* elf_ = nullptr;
        std::uint64_t addr_ = 0;
    };
}
```

这个类型类似于 `sdb::virt_addr`，但额外存放了一个指向 ELF 文件的指针。该地址是相对于这个文件的加载地址而言的。

我们还会编写一些运算符重载，让这个类型用起来更顺手。这一次，我们还需要一并处理那个指向 ELF 文件的指针。对于相等运算符，我们会测试两个 ELF 指针是否相等。然而，如果这些地址所对应的 ELF 文件不匹配，那么相对大小比较运算符就没有意义了；这种不匹配意味着一个编程错误，所以我们要断言（assert）两个 ELF 指针是相等的：

```cpp
#include <cassert>

namespace sdb {
    class file_addr {
    public:
        --snip--
        file_addr operator+(std::int64_t offset) const {
            return file_addr(*elf_, addr_ + offset);
        }
        file_addr operator-(std::int64_t offset) const {
            return file_addr(*elf_, addr_ - offset);
        }
        file_addr& operator+=(std::int64_t offset) {
            addr_ += offset;
            return *this;
        }
        file_addr& operator-=(std::int64_t offset) {
            addr_ -= offset;
            return *this;
        }
        bool operator==(const file_addr& other) const {
            return addr_ == other.addr_ and elf_ == other.elf_;
        }
        bool operator!=(const file_addr& other) const {
            return addr_ != other.addr_ or elf_ != other.elf_;
        }
        bool operator<(const file_addr& other) const {
            assert(elf_ == other.elf_);
            return addr_ < other.addr_;
        }
        bool operator<=(const file_addr& other) const {
            assert(elf_ == other.elf_);
            return addr_ <= other.addr_;
        }
        bool operator>(const file_addr& other) const {
            assert(elf_ == other.elf_);
            return addr_ > other.addr_;
        }
        bool operator>=(const file_addr& other) const {
            assert(elf_ == other.elf_);
            return addr_ >= other.addr_;
        }
        --snip--
    };
}
```

`file_offset` 类型要简单得多，因为我们不会在这个类型上做太多操作；我们用它来确保不会在代码里把文件偏移和文件地址搞混：

```cpp
namespace sdb {
    class file_offset {
    public:
        file_offset() = default;
        file_offset(const elf& obj, std::uint64_t off)
            : elf_(&obj), off_(off) {}

        std::uint64_t off() const {
            return off_;
        }
        const elf* elf_file() const {
            return elf_;
        }

    private:
        const elf* elf_ = nullptr;
        std::uint64_t off_ = 0;
    };
}
```

这个类型本质上与 `sdb::file_addr` 相同，但它存的是偏移量而不是地址，并且不需要比较运算符和转换函数。

要在文件地址与虚拟地址之间转换，我们需要知道 ELF 文件被加载到了虚拟内存的什么位置。确定这个位置需要一点技巧，所以请非常仔细地阅读下面的几段文字。

我们必须考虑三种不同的地址：从目标文件开头算起的绝对偏移量（对应 `sdb::file_offset` 类型）、ELF 文件中指定的虚拟地址（对应 `sdb::file_addr` 类型），以及正在执行的程序中的实际虚拟地址（对应 `sdb::virt_addr` 类型）。

ELF 文件中连续的节，映射到内存时不一定也是连续的；它们之间可能存在空隙。当这些节所对应的段被赋予了不同的内存访问权限时，这种情况很常见。例如，存放 `.data` 节的段应当被映射为可读/可写，而存放 `.text` 节的段通常被映射为可读/可执行。Linux 以页（page）为单位赋予内存访问权限，在 x64 上页大小是 4096 字节，所以如果带有不同权限的节没有按 4096 字节对齐，系统就必须让它们在加载时彼此之间留有空隙。

位于不同段中的 ELF 文件部分，可能会使用文件地址来相互引用，而我们需要这些地址无论在段被加载到内存的什么位置都保持有效。因此，ELF 文件规范规定了每个段被加载时所用的文件地址；并且，为了保证段之间的交叉引用能够正常工作，文件地址和真实的虚拟地址在整个 ELF 文件中只会相差一个单一的偏移量，这个偏移量被称为加载偏置（load bias）。也就是说，ELF 文件中规定的空隙，与加载后的段之间的空隙，总是相同的。图 11-2 形象化地展示了这一原理。

**图 11-2：ELF 节在内存中可能的布局**

```text
              文件偏移              文件地址              虚拟地址
            0x1000               0x1000             0x55555556000
              .text                .text                .text

            0x2400               0x2400             0x55555557400
              .data                .data
                                 0x3000             0x55555558000
                                                      .data

            0x3400                                  0x55555559000
                                                       .data
```

因此，要把一个文件地址翻译成虚拟地址，我们计算出 ELF 文件的加载偏置，然后把它加到文件地址上。我们来给 `sdb::elf` 添加跟踪 ELF 加载偏置的功能。在 `sdb/include/libsdb/elf.hpp` 中添加这些成员：

```cpp
namespace sdb {
    class elf {
    public:
        --snip--
        virt_addr load_bias() const {
            return load_bias_;
        }
        void notify_loaded(virt_addr address) {
            load_bias_ = address;
        }

    private:
        --snip--
        virt_addr load_bias_;
    };
}
```

关于如何真正找到加载偏置，我们要等到把 ELF 解析器接入调试器其余部分时再处理。眼下，我们可以假设 `load_bias_` 是正确的，并用它在虚拟地址和文件地址之间做转换。

我们需要一个辅助函数，用来取回某个给定的文件地址或虚拟地址所属的节。请在 `sdb/include/libsdb/elf.hpp` 中声明 `get_section_containing_address` 的两个重载：

```cpp
namespace sdb {
    class elf {
    public:
        --snip--
        const Elf64_Shdr* get_section_containing_address(
            file_addr addr) const;
        const Elf64_Shdr* get_section_containing_address(
            virt_addr addr) const;
    };
}
```

然后，在 `sdb/src/elf.cpp` 中定义它们：

```cpp
const Elf64_Shdr* sdb::elf::get_section_containing_address(
      file_addr addr) const {
    if (addr.elf_file() != this) return nullptr;
    for (auto& section : section_headers_) {
        if (section.sh_addr <= addr.addr() and
            section.sh_addr + section.sh_size > addr.addr()) {
            return &section;
        }
    }

    return nullptr;
}

const Elf64_Shdr* sdb::elf::get_section_containing_address(virt_addr addr) const {
    for (auto& section : section_headers_) {
        if (load_bias_ + section.sh_addr <= addr and
            load_bias_ + section.sh_addr + section.sh_size > addr) {
            return &section;
        }
    }
    return nullptr;
}
```

文件地址版本的辅助函数，会在给定地址落在节头 `sh_addr` 字段与 `sh_addr + sh_size`（即节的末尾）之间时，找到该地址所在的节。虚拟地址版本的辅助函数则使用 `sh_addr` 字段，并以 ELF 加载偏置作为偏移量。请在名为 `sdb/src/types.cpp` 的新文件中实现 `sdb::virt_addr::to_file_addr` 和 `sdb::file_addr::to_virt_addr`：

```cpp
#include <libsdb/types.hpp>
#include <libsdb/elf.hpp>
#include <cassert>

sdb::virt_addr sdb::file_addr::to_virt_addr() const {
    assert(elf_ && "to_virt_addr called on null address");
    auto section = elf_->get_section_containing_address(*this);
    if (!section) return virt_addr{};
    return virt_addr { addr_ + elf_->load_bias().addr() };
}

sdb::file_addr sdb::virt_addr::to_file_addr(const elf& obj) const {
    auto section = obj.get_section_containing_address(*this);
    if (!section) return file_addr{};
    return file_addr{ obj, addr_ - obj.load_bias().addr()};
}
```

`to_virt_addr` 函数首先断言 `elf_` 不为空，因为若为空就意味着发生了非常严重的错误。接着它尝试定位包含该文件地址的节，以确保这个文件地址对该 ELF 文件而言是有效的。如果找不到这样的节，我们就返回一个空的虚拟地址。否则，我们把存下的地址加上加载偏置，从而得到真实的虚拟地址。`to_file_addr` 函数做的正好相反，它减去加载偏置来计算出文件地址。

把这个新文件加入 `sdb/src/CMakeLists.txt`：

```cmake
add_library(libsdb ... syscalls.cpp elf.cpp types.cpp)
```

在处理文件地址的同时，我们给 `sdb::elf` 添加一个小辅助函数，按名字取回某个节的起始文件地址。请在 `sdb/include/libsdb/elf.hpp` 中声明它：

```cpp
namespace sdb {
    class elf {
    public:
        --snip--
        std::optional<file_addr> get_section_start_address(
            std::string_view name) const;
        --snip--
    };
}
```

在 `sdb/src/elf.cpp` 中定义它：

```cpp
std::optional<sdb::file_addr> sdb::elf::get_section_start_address(
    std::string_view name) const {
    if (auto sect = get_section(name); sect) {
        return file_addr{ *this, sect.value()->sh_addr };
    }
    return std::nullopt;
}
```

如果该节存在，我们就返回一个包含其起始地址的文件地址。否则，我们返回一个空的 `optional`。既然已经有了一个表示文件地址的类型，我们就可以实现一个 ELF 符号表的解析器了。

### 符号表解析

符号表（symbol table）包含关于全局程序实体（如变量和函数）的、与链接相关的信息。符号表包含的更基本层面的内容，不同于你或许能从调试信息中得到的那种高层源代码细节，例如：

- 该实体的大小（例如，对象的大小，或者一个函数的机器码所占的字节数）
- 该实体是否对其他可能会链接它的 ELF 文件可用
- 该实体所属的种类（例如，函数、变量、ELF 节，还是文件）

一个 ELF 文件可能有两个符号表：一个名为 `.symtab` 的完整符号表，其节头的 `sh_type` 成员为 `SHT_SYMTAB`；以及一个名为 `.dynsym` 的简略符号表，其节类型为 `SHT_DYNSYM`，它只包含动态链接所需的那部分符号。每种符号表，每个 ELF 文件最多只能有一个，而且文件可能根本没有任何符号表。许多开发者会把可执行文件中的符号剥离（strip）掉，以免它们占用不必要的空间。

在 64 位 ELF 文件中，符号具有如下布局：

```cpp
typedef struct {
    Elf64_Word st_name;     // Symbol name (string table offset)
    unsigned char st_info;  // Symbol's type (e.g., function, variable)
                            // and binding (e.g., local, global)
    unsigned char st_other; // Symbol's visibility
    Elf64_Half st_shndx;    // Which section the symbol is defined in
    Elf64_Addr st_value;    // Value of the symbol (e.g., address)
    Elf64_Xword st_size;    // Size of the symbol in bytes
} Elf64_Sym;
```

各成员的含义请查阅行内注释。

给 `sdb::elf` 添加用于存放符号表并解析它的新私有成员：

```cpp
namespace sdb {
    class elf {
        --snip--
    private:
        --snip--
        void parse_symbol_table();

        --snip--
        std::vector<Elf64_Sym> symbol_table_;
    };
}
```

接下来，实现 `parse_symbol_table`。如果 ELF 文件有一个 `.symtab` 表，我们就应当使用它；否则，我们应该尝试使用 `.dynsym` 表。请从 `elf` 构造函数中调用这个函数：

```cpp
sdb::elf::elf(const std::filesystem::path& path) {
    --snip--
    parse_symbol_table();
}

void sdb::elf::parse_symbol_table() {
    auto opt_symtab = get_section(".symtab");
    if (!opt_symtab) {
        opt_symtab = get_section(".dynsym");
        if (!opt_symtab) return;
    }

    auto symtab = *opt_symtab;
    symbol_table_.resize(symtab->sh_size / symtab->sh_entsize);
    std::copy(data_ + symtab->sh_offset,
        data_ + symtab->sh_offset + symtab->sh_size,
        reinterpret_cast<std::byte*>(symbol_table_.data()));
}
```

我们首先尝试取回符号表的节头。如果没有，我们就直接返回，让 `symbol_table_` 留空。否则，我们用符号表的总大小除以单个表项的大小，算出符号表里的表项数量，相应地调整 `symbol_table_` vector 的大小，然后把数据复制过来。

要解析节，我们所需要的能力仅仅是按名字查找节头。对于符号，我们要做的则不止于此。一方面，多个符号可能拥有相同的名字（例如，如果它们类型不同，或者是可以被覆盖的弱符号（weak symbol））。我们也希望有能力去查找位于某个给定文件地址之上、或包含某个给定文件地址的符号。这对于诸如"弄清楚当前正在执行的是哪个函数"这样的操作会很有用。

我们将构建两张映射来帮助我们执行这些操作：一张把名字映射到多个潜在的符号表表项，另一张把单一地址范围映射到单一符号。对于前者，我们可以使用 `std::unordered_multimap<std::string_view, Elf64_Sym*>`。对于后者，我们将使用 `std::map<std::pair<file_addr, file_addr>, Elf64_Sym*>`，并配上一个特殊的比较器，它只取地址范围的起始地址进行比较；这样一来，我们就能仅凭起始地址轻松查找符号，而无需知道它的大小。请把这些私有成员，连同用于解析它们的私有成员，以及若干暴露它们的公有成员函数，一起加入 `sdb::elf`：

```cpp
#include <map>

namespace sdb {
    class elf {
    public:
        --snip--
        std::vector<const Elf64_Sym*> get_symbols_by_name(
            std::string_view name) const;

        std::optional<const Elf64_Sym*> get_symbol_at_address(
            file_addr addr) const;
        std::optional<const Elf64_Sym*> get_symbol_at_address(
            virt_addr addr) const;

        std::optional<const Elf64_Sym*> get_symbol_containing_address(
            file_addr addr) const;
        std::optional<const Elf64_Sym*> get_symbol_containing_address(
            virt_addr addr) const;

    private:
        --snip--

        void build_symbol_maps();

        --snip--
        std::unordered_multimap<std::string_view, Elf64_Sym*>
        symbol_name_map_;

        struct range_comparator {
            bool operator()(
                  std::pair<file_addr, file_addr> lhs,
                  std::pair<file_addr, file_addr> rhs) const {
                return lhs.first < rhs.first;
            }
        };
        std::map<std::pair<file_addr, file_addr>, Elf64_Sym*, range_comparator>
        symbol_addr_map_;
    };
}
```

我们添加了用于取回与给定名字相对应的一组符号、取回起始于给定文件地址的那个符号，以及取回包含给定文件地址的那个符号的函数。对于最后两类函数，为了方便起见，我们为文件地址和虚拟地址都声明了重载。

`range_comparator` 类型就是我前面提到的那个特殊比较器；它接受两对地址，但只比较每对中的第一个元素（即低地址）。我们把它作为模板参数提供给 `std::map`，从而把它设为这个映射在比较键时所使用的类型。

现在我们来实现这些函数，先从 `build_symbol_maps` 开始。对于每个符号，这个函数都应当在名字映射和地址映射中做相应的插入。注意，我们只应该为那些确实拥有地址的符号在地址映射中建立表项，这就排除了各种不同类型的符号，例如文件符号以及那些未定义的符号。

对于符号名映射，我们既会为符号在 ELF 文件中原本写下的名字添加一项，也会为它的解体（demangled）名字（如果有的话）添加一项。解体重排（demangling）针对的是 C++ 语言支持函数重载和模板所带来的一个后果：同一个函数名可能对应许多个不同的物理函数。为了实现这一点，C++ 的符号名会被改编（mangled），或者说被转换，以同时携带关于命名空间、返回类型、函数参数、模板参数等等的信息。举例来说，`sdb::elf::build_symbol_maps` 会被改编（mangle）成符号 `_ZN3sdb3elf17build_symbol_mapsEv`。

我们不必操心名字究竟是如何改编的；只要知道这个方案定义于 C++ 的 Itanium ABI 之中，并且 `<cxxabi.h>` 头文件里一个名为 `abi::__cxa_demangle` 的函数可以帮我们解体重排就够了。如果你想了解所有令人头疼的细节，请阅读 Itanium C++ ABI 的第 5.1 节"外部名字（又称改编）"（https://itanium-cxx-abi.github.io/cxx-abi/abi.html#mangling）。在 `sdb/src/elf.cpp` 中实现 `build_symbol_maps`：

```cpp
#include <cxxabi.h>

sdb::elf::elf(const std::filesystem::path& path) {
    --snip--
    build_symbol_maps();
}

void sdb::elf::build_symbol_maps() {
    for (auto& symbol : symbol_table_) {
        auto mangled_name = get_string(symbol.st_name);
        int demangle_status;
        auto demangled_name = abi::__cxa_demangle(
            mangled_name.data(), nullptr, nullptr, &demangle_status);
        if (demangle_status == 0) {
            symbol_name_map_.insert({ demangled_name, &symbol });
            free(demangled_name);
        }
        symbol_name_map_.insert({ mangled_name, &symbol });


        if (symbol.st_value != 0 and
            symbol.st_name != 0 and
            ELF64_ST_TYPE(symbol.st_info) != STT_TLS) {
            auto addr_range = std::pair(
                file_addr{ *this, symbol.st_value },
                file_addr{ *this, symbol.st_value + symbol.st_size });
            symbol_addr_map_.insert({ addr_range, &symbol });
        }
    }
}
```

我们遍历符号表中的每个符号，从字符串表中取出该符号（可能已被改编的）名字，并尝试解体重排。`__cxa_demangle` 函数接受一个改编后的名字，以及一个用于填充解体重排后名字的缓冲区指针；如果这个名字是 `nullptr`，该函数会动态分配一个字符串并返回它。我们还给这个函数传了一个用于接收解体重排后名字大小的输出参数（如果是 `null`，则不会存储大小），以及一个用于报告状态的输出参数。

如果解体重排成功，`__cxa_demangle` 会把 0 存入状态参数，于是我们检查 `demangle_status`，如果解体重排成功就存一条新的映射项，并释放那个被分配出来的指针。无论解体重排是否成功，我们都会为符号（可能已被改编的）名字往符号名映射中加一条映射。如果符号拥有一个地址和一个名字（即 `st_value` 和 `st_name` 字段都不为 0），并且它指向的不是线程局部存储（由 `ELF64_ST_TYPE(st_info)` 等于 `STT_TLS` 来表示），我们就往地址映射中加一条表项，把符号的地址范围映射到指向该符号表项的指针。

现在我们把注意力转向 `get_symbols_by_name`。我们希望这个函数能在符号名映射中查找给定的名字，并返回所有与该名字匹配的符号的指针。虽然我们可以做一些额外的字符串处理，例如让 `begin` 能找到 `std::vector<Elf64_Sym, std::allocator<Elf64_Sym>>::begin()` 这个符号，但为了简单起见，我们这里不包含这个功能。在 `sdb/src/elf.cpp` 中实现这个函数：

```cpp
#include <algorithm>

std::vector<const Elf64_Sym*>
sdb::elf::get_symbols_by_name(std::string_view name) const {
    auto [begin, end] = symbol_name_map_.equal_range(name);

    std::vector<const Elf64_Sym*> ret;
    std::transform(begin, end, std::back_inserter(ret),
        [](auto& pair) { return pair.second; });
    return ret;
}
```

如果你习惯了标准库中那种一对一的映射类型，那么 `std::multimap` 的接口会显得有点奇怪。我们用 `equal_range` 取出键与给定名字相匹配的一组映射表项，并使用结构化绑定（structured bindings）立即给这个函数返回的那对（pair）的两个元素起好名字。（更多细节请参见"结构化绑定"边栏。）接着，我们声明一个 vector 来存放匹配的符号，并用 `std::transform` 把它填满。multimap 的迭代器提供的是键和值，但我们只需要值，所以我们将每个 pair 的第二个元素复制进返回用的 vector 中。

**结构化绑定（STRUCTURED BINDINGS）**

C++17 的结构化绑定特性可以把变量拆解（destructure）成若干部分，并给这些部分起名字。例如，我们可以把一个 `std::pair` 拆解开，给它的两个元素分别起名，像这样：

```cpp
std::pair<int,int> my_pair {0,1};
auto [first, second] = my_pair;
```

这段代码一旦运行，`first` 的值将是 0，而 `second` 的值将是 1。

接下来，我们来实现 `get_symbol_at_address` 函数中接受文件地址的那个版本。由于我们的地址映射只关注范围的起始地址，所以我们可以通过传入 `{address, <某个任意地址>}` 来调用 `std::map::find`，从而定位到相关的符号（如果存在的话）：

```cpp
std::optional<const Elf64_Sym*>
sdb::elf::get_symbol_at_address(file_addr address) const {
    if (address.elf_file() != this) return std::nullopt;

    file_addr null_addr;
    auto it = symbol_addr_map_.find({ address, null_addr });
    if (it == end(symbol_addr_map_)) return std::nullopt;

    return it->second;
}
```

如果文件地址指向了错误的 ELF 文件，我们就返回 `std::nullopt`。接着我们创建一个空的文件地址，并用 `{address, null_addr}` 调用 `find`，以查找映射中起始地址与给定地址相匹配的元素。如果找不到，我们就返回一个空的 `optional`。否则，我们返回指向该符号的指针。

`get_symbol_at_address` 函数的虚拟地址版本可以借用我们刚刚写好的那个：

```cpp
std::optional<const Elf64_Sym*>
sdb::elf::get_symbol_at_address(virt_addr address) const {
    return get_symbol_at_address(address.to_file_addr(*this));
}
```

在继续之前，我们必须处理文件地址场景下可能出现的两种情况：

- 包含该地址的符号恰好起始于该地址。
- 包含该地址的符号起始于该地址之前，并跨越过了该地址。

方便的是，`std::map` 自带一个 `lower_bound` 函数，它可以找到第一个大于或等于我们给定键的元素。借助它，这两种必要的情况我们都能处理：

```cpp
std::optional<const Elf64_Sym*>
sdb::elf::get_symbol_containing_address(file_addr address) const {
    if (address.elf_file() != this or symbol_addr_map_.empty())
        return std::nullopt;

    file_addr null_addr;
    auto it = symbol_addr_map_.lower_bound({ address, null_addr });

    if (it != end(symbol_addr_map_)) {
        if (auto [key, value] = *it; key.first == address) {
            return value;
        }
    }

    if (it == begin(symbol_addr_map_)) return std::nullopt;

    --it;
    if (auto [key, value] = *it;
        key.first < address and key.second > address) {
        return value;
    }

    return std::nullopt;
}
```

如果文件地址指向了错误的 ELF 文件，或者符号表为空，我们就返回 `std::nullopt`。否则，我们用 `lower_bound` 找到第一个起始地址大于或等于给定地址的地址表项。只要 `lower_bound` 没有返回 `end` 迭代器，我们就先处理"包含给定偏移量的符号恰好起始于该偏移量"这种情况。我们使用结构化绑定，给迭代器所指向的键和值起名字，而不是写成 `it->first.first`，并检查该地址范围的第一个元素是否与给定地址相匹配。如果匹配，我们就返回指向该符号的指针。

如果没有表项与给定地址精确匹配，那我们就去看一看紧挨着我们此前算出的下界的那个表项，因为该范围可能起始于给定地址之前，并跨越过了它。如果当前迭代器就是 `begin` 迭代器，那它前面就不存在表项了，于是我们返回一个空的 `optional`。否则，我们将迭代器递减，以取得它前面的那个表项，并检查目标地址是否落在它的范围之内。如果是，我们就找到了想要的表项，于是返回相关联的符号。否则，所有可能的情况都已穷尽，我们就返回一个空的 `optional`。

最后，`get_symbol_containing_address` 的虚拟地址版本可以借用我们刚刚写好的那个：

```cpp
std::optional<const Elf64_Sym*>
sdb::elf::get_symbol_containing_address(virt_addr address) const {
    return get_symbol_containing_address(address.to_file_addr(*this));
}
```

好耶！我们有了一个能用的符号表。（至少我们希望如此；等把它接入调试器其余部分之后，我们会测试它的。）

### 创建 target 类型

既然我们已经写好了 ELF 解析器，我们需要在自己的调试器状态中为这些目标文件找个安身之处。我们本可以加到 `sdb::process` 里，但这个类型本身已经相当庞大了，而且目标文件其实并不"包含"在进程之中；相反，它是与被调试进程相关的、更高层的、符号层面的信息。

在本节中，我们将引入一个新的类型，用来表示我们正在与之交互的这个程序的、更具符号化的一层：`sdb::target`。`sdb::process` 类型提供了诸如读写内存、管理断点位点（breakpoint site）、以及单步执行指令等底层操作；而 `sdb::target` 则提供诸如管理符号断点、单步执行源代码、以及查询调试信息等高层操作。

#### 辅助向量

`sdb::target` 类型会设定 ELF 文件 `.text` 节的加载地址。要在构造 `sdb::elf` 对象时找出代码的加载地址，我们原本可以像第 151 页"地址无关可执行文件"（Position-Independent Executables）一节中那样去解析 `/proc/<pid>/maps`。不过在这一节里，我们将用另一种方式来找出加载地址，因为它能让我们引入一个新概念：辅助向量（auxiliary vector，auxv）。

辅助向量在 SYSV ABI 的处理器补篇文档中定义，它是一个由标识符/值（identifier/value）对组成的数组，操作系统内核（kernel）用它来向用户空间提供关于某个进程的信息。它可以编码诸如"ELF 程序头被加载到了哪里""该进程的 PID"以及——对我们而言最重要的——"该程序真实的入口点（entry point）"这类信息。掌握了真实的入口点之后，我们就可以减去 ELF 文件头中存放的入口点偏移量，从而得到 ELF 文件的加载偏置。在定义了辅助向量 ID 的 `elf.h` 头文件中，我们可以看到我们想要的那个 ID 是 `AT_ENTRY`。

我们可以通过几种方式来获取一个进程的辅助向量。当进程被启动时，辅助向量被放置在紧挨着程序栈上方的那块内存里。好在，Linux 在 `/proc/<pid>/auxv` 文件中也提供了同样的数据。我们给 `sdb::process` 添加一个函数，用来获取该进程的辅助向量。请在 `sdb/include/libsdb/process.hpp` 中添加一个声明：

```cpp
#include <unordered_map>

namespace sdb {
    class process {
    public:
        --snip--
        std::unordered_map<int, std::uint64_t> get_auxv() const;
    };
}
```

这个函数把宏的值（例如 `AT_ENTRY`）映射到辅助向量中相应表项的值。请在 `sdb/src/process.cpp` 中实现这个函数。它应当不断从辅助向量中读取表项，直到找到 `AT_NULL` 表项为止：

```cpp
#include <elf.h>
#include <fstream>

std::unordered_map<int, std::uint64_t> sdb::process::get_auxv() const {
    auto path = "/proc/" + std::to_string(pid_) + "/auxv";
    std::ifstream auxv(path);

    std::unordered_map<int, std::uint64_t> ret;

    std::uint64_t id, value;

    auto read = [&](auto& into) {
        auxv.read(reinterpret_cast<char*>(&into), sizeof(into));
    };

    for (read(id); id != AT_NULL; read(id)) {
        read(value);
        ret[id] = value;
    }
    return ret;
}
```

我们算出了辅助向量文件的路径，并为它打开了一个输入流。我们声明了一些变量，用来存放要返回的映射，以及表项的 ID 和值。`/proc/<pid>/auxv` 中的表项是以 64 位整数为一对的二进制编码。我们做了一个小辅助函数，用来把数据读进给定变量，然后借助它持续读取成对的数值、把它们存入映射，直到读到一个 ID 为 `AT_NULL`（它标志列表结束）的表项为止。最后，我们返回生成的映射。

#### 目标

现在我们可以实现 `sdb::target` 类型了，它将管理我们正在调试的程序的符号层，例如存放该程序对应的 `sdb::elf` 对象、读取调试信息，以及在源代码层面执行调试器操作。请在一个新的 `sdb/include/libsdb/target.hpp` 文件中开始这个类型。它应当拥有一个进程、一个目标文件，以及取回它们的函数。与 `sdb::process` 一样，它应当是不可拷贝的，并且只能经由 `launch` 和 `attach` 静态成员来构造：

```cpp
#ifndef SDB_TARGET_HPP
#define SDB_TARGET_HPP

#include <memory>
#include <libsdb/elf.hpp>
#include <libsdb/process.hpp>

namespace sdb {
    class target {
    public:
        target() = delete;
        target(const target&) = delete;
        target& operator=(const target&) = delete;

        static std::unique_ptr<target> launch(
            std::filesystem::path path,
            std::optional<int> stdout_replacement = std::nullopt);

        static std::unique_ptr<target> attach(pid_t pid);

        process& get_process() { return *process_; }
        const process& get_process() const { return *process_; }
        elf& get_elf() { return *elf_; }
        const elf& get_elf() const { return *elf_; }

    private:
        target(std::unique_ptr<process> proc, std::unique_ptr<elf> obj)
            : process_(std::move(proc)), elf_(std::move(obj))
        {}

        std::unique_ptr<process> process_;
        std::unique_ptr<elf> elf_;
    };
}

#endif
```

`launch` 和 `attach` 这两个函数都应当对相关进程解析 ELF 文件，并设定 `.text` 节的加载地址。我们将把这部分抽取成一个 `create_loaded_elf` 函数。请创建一个带有如下内容的 `sdb/src/target.cpp` 新文件：

```cpp
#include <libsdb/target.hpp>
#include <libsdb/types.hpp>

namespace {
    std::unique_ptr<sdb::elf> create_loaded_elf(
        const sdb::process& proc, const std::filesystem::path& path) {
        auto auxv = proc.get_auxv();
        auto obj = std::make_unique<sdb::elf>(path);
        obj->notify_loaded(
            sdb::virt_addr(auxv[AT_ENTRY] - obj->get_header().e_entry));
        return obj;
    }
}
```

我们将在 `launch` 和 `attach` 内部使用这个 `create_loaded_elf` 函数。这个函数获取进程的辅助向量，为给定路径上的文件创建一个 `sdb::elf` 对象，然后通过"用 ELF 文件头中入口点的加载地址减去入口点的真实加载地址"，来设定其 `.text` 节的加载地址。把这个新文件加入 `sdb/src/CMakeLists.txt`：

```cmake
add_library(libsdb ... target.cpp)
```

在同一个文件中实现 `sdb::target::launch` 和 `attach`。`launch` 函数实现起来最简单；它只是用给定的路径构造出 `process_` 和 `elf_` 成员：

```cpp
std::unique_ptr<sdb::target>
sdb::target::launch(
      std::filesystem::path path, std::optional<int> stdout_replacement) {
    auto proc = process::launch(path, true, stdout_replacement);
    auto obj = create_loaded_elf(*proc, path);
    return std::unique_ptr<target>(
        new target(std::move(proc), std::move(obj)));
}
```

`attach` 函数要稍微棘手一些。我们需要一种方式来查找与某个给定 PID 相关联的 ELF 文件。在这里，proc 文件系统（procfs）再次派上了用场！`/proc/<pid>/exe` 文件是指向该给定进程所对应的可执行文件的一个符号链接（symbolic link）。我们可以把这个路径传给 `create_loaded_elf`：

```cpp
std::unique_ptr<sdb::target>
sdb::target::attach(pid_t pid) {
    auto elf_path = std::filesystem::path("/proc") / std::to_string(pid) / "exe";
    auto proc = process::attach(pid);
    auto obj = create_loaded_elf(*proc, elf_path);
    return std::unique_ptr<target>(
        new target(std::move(proc), std::move(obj)));
}
```

我们把可执行文件的路径拼接为 `/proc`、PID 以及 `exe`。注意 `std::filesystem::path` 支持用 `/` 运算符来拼接路径。接着我们用算出的路径创建 `sdb::elf` 文件，并返回一个新的 `sdb::target` 对象。

在后续章节中，我们会给 `sdb::target` 添加更多功能，不过眼下，我们先来重构命令行的驱动程序，让它创建一个 `sdb::target` 而不是 `sdb::process`，然后利用来自 ELF 文件的符号信息，算出当前正在执行的是哪个函数。在 `sdb/tools/sdb.cpp` 中，`attach` 应当创建这个 `target`：

```cpp
#include <libsdb/target.hpp>

namespace {
    std::unique_ptr<sdb::target> attach(int argc, const char** argv) {
        // Passing PID
        if (argc == 3 && argv[1] == std::string_view("-p")) {
            pid_t pid = std::atoi(argv[2]);
            return sdb::target::attach(pid);
        }

        // Passing program name
        else {
            const char* program_path = argv[1];
            auto target = sdb::target::launch(program_path);
            fmt::print("Launched process with PID {}\n", target->get_process().pid());
            return target;
        }
    }
}
```

我们把返回类型更新为 `std::unique_ptr<sdb::target>`，并把对 `attach` 和 `launch` 的调用更新为调用 `sdb::target` 中的版本，而不是 `sdb::process` 中的。我们还把对 `pid` 的调用更新为先从 `target` 取出进程对象，并把最后一条 `return` 语句更新为返回 `target`。

`main` 函数也需要更新，以便把 `target` 传给 `main_loop`，并设定好 `SIGINT` 信号处理函数：

```cpp
int main(int argc, const char* argv[]) {
    if (argc == 1) {
        std::cerr << "No arguments given\n";
        return -1;
    }

    try {
        auto target = attach(argc, argv);
        g_sdb_process = &target->get_process();
        signal(SIGINT, handle_sigint);
        main_loop(target);
    }
    catch (const sdb::error& err) {
        std::cout << err.what() << '\n';
    }
}
```

`attach` 函数现在返回的是一个 `sdb::target`，所以请把原来那个 `process` 变量改名为 `target`。把 `&target->get_process()` 存进 `g_sdb_process` 这个全局变量，并把 `target` 传给 `main_loop` 函数。

`main_loop` 函数应当把 `target` 传给 `handle_command`：

```cpp
namespace {
    void main_loop(std::unique_ptr<sdb::target>& target) {
        --snip--
        handle_command(target, line_str);
        --snip--
    }
}
```

眼下，`handle_command` 仅仅会把给定 `target` 的进程传给大多数的子命令。我们唯一会让它直接拿到 `target` 本身的，是 `handle_stop`，这样我们就能试着打印出当前正在执行的函数。在该函数靠近开头的地方取得一个指向 `target` 进程的引用，然后更新所有的调用：

```cpp
namespace {
 ❶ void handle_command(std::unique_ptr<sdb::target>& target,
        std::string_view line) {
        auto args = split(line, ' ');
        auto command = args[0];
     ❷ auto process = &target->get_process();

        if (is_prefix(command, "continue")) {
            process->resume();
            auto reason = process->wait_on_signal();
         ❸ handle_stop(*target, reason);
        }
        --snip--
        else if (is_prefix(command, "step")) {
            auto reason = process->step_instruction();
         ❹ handle_stop(*target, reason);
        }
        --snip--
    }
}
```

你需要做的更新位于：函数签名 ❶、创建一个局部的 `process` 变量 ❷，以及对 `handle_stop` 的两次调用 ❸ ❹。在 `handle_stop` 中，把 `target` 传给 `print_stop_reason`：

```cpp
namespace {
    void handle_stop(sdb::target& target, sdb::stop_reason reason) {
        print_stop_reason(target, reason);
        if (reason.reason == sdb::process_state::stopped) {
            print_disassembly(
                target.get_process(), target.get_process().get_pc(), 5);
        }
    }
}
```

更新参数类型，以及 `print_stop_reason` 和 `print_disassembly` 的参数。

现在，我们可以做一处非结构性的改动。在 `handle_stop` 中，如果进程是因为某个信号而停止的，我们就应当查找与当前程序计数器（program counter）相对应的符号，并且在存在符号的情况下打印出函数名。那段 `switch` 语句已经相当拥挤了，所以让我们把它抽取成一个 `get_signal_stop_reason` 函数：

```cpp
namespace {
    std::string get_signal_stop_reason(
          const sdb::target& target, sdb::stop_reason reason) {
        auto& process = target.get_process();
        std::string message = fmt::format("stopped with signal {} at {:#x}",
            sigabbrev_np(reason.info), process.get_pc().addr());

        auto func = target.get_elf().get_symbol_containing_address(process.get_pc());
        if (func and ELF64_ST_TYPE(func.value()->st_info) == STT_FUNC) {
            message += fmt::format(" ({})",
                target.get_elf().get_string(func.value()->st_name));
        }

        if (reason.info == SIGTRAP) {
            message += get_sigtrap_info(process, reason);
        }

        return message;
    }
}
```

在函数开头，我们取得一个指向进程的引用，这样就不必在多处重复书写 `target.get_process()`。我们初始化 `message` 变量，然后用 `get_symbol_containing_address` 取回当前程序计数器对应的符号。这个函数返回的是与当前函数相对应的那个符号的指针。要取得一个符号的类型有点麻烦，因为它被打包进了 `st_info` 成员里，不过我们使用 `ELF64_ST_TYPE` 宏来取出相关的比特位，并把它与 `STT_FUNC` 比较，以判断该符号是否代表一个函数。如果是，我们就用从字符串表中取出的名字，把它加到 `message` 中。

我们现在需要修改 `print_stop_reason`，让它调用这个新函数：

```cpp
namespace {
    void print_stop_reason(
          const sdb::target& target, sdb::stop_reason reason) {
        std::string message;
        switch (reason.reason)
        {
        --snip--
        case sdb::process_state::stopped:
            message = get_signal_stop_reason(target, reason);
            break;
        }

        fmt::print("Process {} {}\n", target.get_process().pid(), message);
    }
}
```

首先，我们把参数类型从 `const sdb::process&` 更新为 `const sdb::target&`。接着我们更新 `sdb::process_state::stopped` 这个分支，用我们刚刚写好的 `get_signal_stop_reason` 函数来填充 `message`。最后，我们把打印 PID 的部分更新为先从 `target` 中取出进程。

现在，如果我们停在某个函数内部的断点上、且我们拥有该符号的范围，调试器就会在被调试进程（inferior）停止时打印出该函数的名字：

```text
$ tools/sdb test/targets/hello_sdb
Launched process with PID 1647
sdb> break set 0x55555555515b
sdb> c
Process 1647 stopped with signal TRAP at 0x55555555515b (main) (breakpoint 1)
0x000055555555515b: call 0x0000555555555050
0x0000555555555160: mov $0x00, %eax
0x0000555555555165: pop %rbp
0x0000555555555166: ret
0x0000555555555167: add %dh, %bl
```

调试器正确地把 `(main)` 加到了输出里！现在我们可以测试调试器的这些新功能了。

### 测试

为了测试我们的新类型，我们不会覆盖所有可能的场景；相反，我们要确保的是，如果我们让某些核心功能发生了退化（regress），我们能立刻知道。

我们先来确保：在入口点偏移量处的符号是 `_start` 函数。这个由 C++ 工具链提供的函数，会在调用 `main` 之前，搭建好程序运行所需的支持环境：

```cpp
#include <libsdb/target.hpp>

TEST_CASE("ELF parser works", "[elf]") {
    auto path = "targets/hello_sdb";
    sdb::elf elf (path);
    auto entry = elf.get_header().e_entry;
    auto sym = elf.get_symbol_at_address(file_addr{ elf, entry });
    auto name = elf.get_string(sym.value()->st_name);
    REQUIRE(name == "_start");
```

我们也可以用 `get_symbols_by_name` 来查找 `_start` 符号，以确保取到的是正确的那一个：

```cpp
    --snip--
    auto syms = elf.get_symbols_by_name("_start");
    name = elf.get_string(syms.at(0)->st_name);
    REQUIRE(name == "_start");
```

最后，我们假装这个 ELF 文件被加载到了 `0xcafecafe`，并确保：如果我们按地址（而不是按偏移量）来查找符号，那么 `0xcafecafe + entry` 能够找到 `_start` 符号：

```cpp
TEST_CASE("ELF parser works", "[elf]") {
    --snip--
    elf.notify_loaded(virt_addr{ 0xcafecafe });
    sym = elf.get_symbol_at_address(virt_addr{ 0xcafecafe + entry });
    name = elf.get_string(sym.value()->st_name);
    REQUIRE(name == "_start");
}
```

这些测试都应当能通过。测试就先做到这里！

### 小结

在本章中，你了解了 ELF 文件的布局——它存放着程序代码，以及链接、加载与执行所必需的数据和元数据。你还实现了一个 ELF 文件解析器，并对它做了测试。

在下一章，你将开始实现一个用于解析 Linux 上所用调试信息格式 DWARF 的解析器。DWARF 比 ELF 要复杂得多，所以我们将用多个章节来实现解析器所需的全部必要部件，从而支撑起完整的调试体验。

### 自测题

1. ELF 文件可以表示哪四种目标文件？
2. ELF 的节（section）与段（segment）之间的区别是什么？
3. 哪个 Linux 系统调用可以把大文件映射到内存中？
4. ELF 字符串表是如何表示的？
5. 什么是辅助向量（auxv）？

（答案见附录）



<div class="pagebreak"></div>


## 第 12 章　调试信息

> 本章对应原书第 283–340 页。

> 山峦在月下升腾着烟霭；
> 矮人们听见了毁灭的跫音。
> 他们逃离厅堂，归于寂灭，
> 在他脚下，在月色之中。
> ——J.R.R. 托尔金，《霍比特人》

既然你已经掌握了 ELF 格式，接下来就该把注意力转向 DWARF 的国度了。DWARF 是 Linux 上使用的主流调试信息格式。它把二进制文件与其产生的源代码关联起来，让我们能够把机器指令匹配到源代码行、在运行中的进程里定位源函数与变量、描述程序中存在的类型，等等。

调试器必须能够解读 DWARF，才能执行那些需要理解源代码与机器码之间关系的操作，例如在源文件上设置断点、逐源代码行单步执行。在本章中，你将学习 DWARF 格式编码的信息，以及该如何解码它。

随后，你会编写一个解析器，在后续章节中用它来驱动你的调试器。

### DWARF 简介

写书时（at the time of writing），DWARF 信息有两种格式：32 位和 64 位。你也许会以为，为 64 位系统编写的调试器必须使用 64 位 DWARF，但 32 位 DWARF 完全能够表示 64 位系统的调试信息，而且大多数编译器默认生成 32 位 DWARF，因为它的表示更紧凑。因此，本书将聚焦 32 位 DWARF。

DWARF 标准的不同版本之间并不向后兼容，也就是说，用于 DWARF 5 的解析器无法解析 DWARF 4、3、2 或 1。这让 DWARF 标准能够演化而不必背负表示上的额外开销，但也带来一个权衡：消费者必须根据给定文件所采用的 DWARF 版本改变自己的行为（有时改动相当大）。本书聚焦 DWARF 4，它既足够新以教授现代技术，又足够旧，使你系统上安装的编译器应当已经支持它。

如果你想支持 64 位 DWARF 以及其他 DWARF 版本，请参阅 DWARF 规范：https://dwarfstd.org 。DWARF 5 标准第 1.4 到 1.7 节以及第 7.4 节列出了这些格式之间的差异。编写一个支持多种格式的 DWARF 消费者是完全可行的，但那样会让解析与数据表示变得更加复杂。本章转而聚焦于调试信息是如何编码的。

#### DWARF 节

按设计，DWARF 与 ELF 文件配合良好，但没有什么能阻止编译器把 DWARF 信息编码进另一种目标文件格式。目标文件只需提供一种方式，把数据存放在一组名字预先定义好的节中，并在它们之间进行交叉引用。DWARF 4 规定了如下一组节：

| 节 | 说明 |
|---|---|
| `.debug_info` | 核心 DWARF 数据，包含 DWARF 信息项（DIE） |
| `.debug_abbrev` | 用于简化 `.debug_info` 节的缩写（abbreviation） |
| `.debug_aranges` | 一张查找表，用于加速定位与某个地址范围相关的调试信息 |
| `.debug_frame` | 关于如何回溯（unwind）栈的信息；通常为空，因为 SYSV ABI 规定改用 `.eh_frame` 节 |
| `.debug_line` | 机器指令到源代码级指令的映射 |
| `.debug_loc` | 变量所在位置的描述 |
| `.debug_macinfo` | 宏的描述 |
| `.debug_ranges` | DIE 所引用的地址范围 |
| `.debug_str` | 一个被 `.debug_info` 使用的字符串表；格式与 ELF 字符串表相同 |
| `.debug_types` | 类型描述；也可能直接放在 `.debug_info` 节里 |
| `.debug_pubnames` | 全局对象与函数的查找表；属于遗留机制，基本已不再使用 |
| `.debug_pubtypes` | 全局类型的查找表；属于遗留机制，基本已不再使用 |

本章聚焦于 `.debug_info`、`.debug_abbrev` 和 `.debug_ranges` 节。解析 `.debug_info` 将使我们能够执行诸如“在某个函数名上设置断点”以及“查询当前身处哪个函数之中”这样的操作。我们在上一章解析过的符号表，对上述操作已经能帮上大半的忙，但它们无法支持像函数内联这样重要的任务。`.debug_info` 节中的某些元素依赖于存放在 `.debug_abbrev` 或 `.debug_ranges` 节中的信息，因此我们也一并解析它们，以获取必要的数据。

我们先从对 `.debug_info` 节的说明开始，因为它是有关你的程序“源代码级实体”以及它们如何映射到机器码的主要知识库。举例来说，如果你想了解编译某个可执行文件用到了哪些源文件、`had_existential_crisis` 这个变量存放在哪里，或者去哪里找 `pet_cat` 函数的代码，都应该去查 `.debug_info` 节。

这个节把信息按程序中涉及的每个编译单元（compile unit）分门别类。在 C++ 中，一个编译单元就是一个实现文件（通常以 `.cpp` 为后缀），加上该实现文件中所包含的头文件。对于每个编译单元，`.debug_info` 把所有相关源代码级实体的调试信息表示为一张 DWARF 信息项（DIE）的图。每个 DIE 表示一个单独的程序实体，比如命名空间、变量、函数或参数。你可以用 `dwarfdump` 命令查看它们的文本表示。下面是一个例子：

```text
$ dwarfdump test/targets/hello_sdb
< 0><0x0000000b> DW_TAG_compile_unit
                      DW_AT_producer             GNU C++17 11.3.0 -mtune=generic -march=x86-64 -g
                                                 -g -gdwarf-4 -O0 -fasynchronous-unwind-tables
                                                 -fstack-protector-strong -fstack-clash-protection
                                                 -fcf-protection
                      DW_AT_language           DW_LANG_C_plus_plus
                      DW_AT_name               ../../../test/targets/hello_sdb.cpp
                      DW_AT_comp_dir           /home/tartanllama/.vs/sdb_new/out/build/linux-debug
                      DW_AT_low_pc             0x00001149
                      DW_AT_high_pc            <offset-from-lowpc> 30 <highpc: 0x00001167>
                      DW_AT_stmt_list          0x00000000
< 1><0x0000002d>      DW_TAG_namespace
                        DW_AT_name               std
                        DW_AT_decl_file          0x00000003 /usr/include/x86_64-linux-gnu/c++/
                                                            11/bits/c++config.h
                        DW_AT_decl_line          0x00000116
                        DW_AT_decl_column        0x0000000b
                        DW_AT_sibling            <0x00000125>
< 2><0x0000003a>        DW_TAG_namespace
                          DW_AT_name               __cxx11
                          DW_AT_decl_file          0x00000003 /usr/include/x86_64-linux-gnu/c++/
                                                              11/bits/c++config.h
                          DW_AT_decl_line          0x0000012e
                          DW_AT_decl_column        0x00000041
                          DW_AT_export_symbols     yes(1)
< 2><0x00000043>        DW_TAG_imported_module
                          DW_AT_decl_file          0x00000003 /usr/include/x86_64-linux-gnu/c++/
                                                              11/bits/c++config.h
                           DW_AT_decl_line         0x0000012e
                           DW_AT_decl_column        0x00000041
                           DW_AT_import            <0x0000003a>
```

DWARF 把 DIE 组织成一种树形结构；嵌套更深的 DIE 是前面那个嵌套更浅的 DIE 的逻辑子节点。你可以通过最左列尖括号里的数字来识别每个 DIE 的起始位置。第一个数字是嵌套层级，第二个是从 `.debug_info` 节开头算起的 DIE 字节偏移。每个 DIE 都有一个标签（tag），例如 `DW_TAG_compile_unit` 或 `DW_TAG_namespace`，用来标识这个 DIE 所表示的源代码程序实体的类型。DIE 把自身的信息存为一个属性（attribute）列表。属性的类型指明了所表达信息的种类，例如 `DW_AT_name` 或 `DW_AT_language`，其后面跟着一个值。

利用这些信息，我们就能了解被编译程序的细节。例如，从编译单元 DIE 及其 `DW_AT_name` 属性，可以看出这次编译涉及了一个位于 `../../../test/targets/hello_sdb.cpp` 的文件。此外，`DW_AT_language` 属性告诉我们这个文件是用 C++ 写的。

在嵌套的 DIE 中，我们得知程序有一个名为 `std::__cxx11` 的嵌套命名空间，里面包含一个 `DW_TAG_imported_module` 实体（通常是一条 `using namespace` 语句），它导入了偏移为 `0x0000003a` 的那个 DIE 所表示的模块。有意思的是，最后这两个 DIE 指向了完全相同的源代码位置，因为它们的 `DW_AT_decl_file`、`DW_AT_decl_line` 和 `DW_AT_decl_column` 属性全都相同。这表明程序员使用了 C++11 的内联命名空间（inline namespace）特性来声明一个命名空间，并让它里面的内容对包含它的命名空间可见。如果我们去查看 DIE 中指定的文件，就会发现我们的推断是正确的：

```cpp
namespace std
{
    inline namespace __cxx11 __attribute__((__abi_tag__ ("cxx11"))) { }
}
```

再看这个文本表示中的另外几个细节：`DW_AT_low_pc`、`DW_AT_high_pc` 和 `DW_AT_sibling` 属性。`DW_AT_low_pc` 和 `DW_AT_high_pc` 属性指明了包含该编译单元代码的地址范围，而 `DW_AT_sibling` 则为 DWARF 解析器提供了一种快速定位某个给定 DIE 的兄弟（sibling）的办法，而不必去解析它的子节点。在本例中，那个兄弟就是偏移 `0x00000125` 处的 DIE。

现在你应该已经理解，可以怎样利用 `.debug_info` 节的内容来重建关于源程序的信息。接下来，我们看看编译器是如何编码 DIE 的。

#### DIE 的二进制编码

如果你要为刚才看到的文本表示设计一套二进制编码方案，你大概会选择存一个表示标签的整数，后面跟着一组“对子”：一个表示属性类型的整数，以及对应的属性值。但真正的 DIE 编码比这更复杂，原因有那么几条。

第一条理由是，编译器可以用不同的方式来编码同一个属性类型。例如，它既可以把 `DW_AT_high_pc` 类型编码成一个直接的地址常量，也可以编码成相对同一个 DIE 的 `DW_AT_low_pc` 属性的一个偏移量。而且，它还可以把这个偏移量编码成 1、2、4、8 字节的整数，或者多字节整数。如果一个地址范围非常小，编译器就可以选择用 8 个字节表示低 PC，然后用单个字节表示高 PC。这样做只能省下区区几个字节，但如果有成千上万个 DIE 都利用了这个优化，你转眼间就省下了几千个字节。

由于编译器能以多种方式编码属性，因此每个属性值还带有一个相关的形式（form），用来指明它的编码方式。你可以给 `dwarfdump` 加上 `-M` 标志（除了常用的 `-a` 标志之外）来查看每个属性值关联的形式。下面是前面例子的一个子集，附上了形式标注（为了节省空间，去掉了最左列）：

```text
DW_TAG_namespace
  DW_AT_name                 std <form DW_FORM_string> ❶
  DW_AT_decl_file            0x00000003 /usr/include/x86_64-linux-gnu/c++/
                                        11/bits/c++config.h <form DW_FORM_data1>
  DW_AT_decl_line            0x00000116 <form DW_FORM_data2>
  DW_AT_decl_column          0x0000000b <form DW_FORM_data1>
  DW_AT_sibling              <0x00000125> <form DW_FORM_ref4>
DW_TAG_namespace
  DW_AT_name                 __cxx11 <form DW_FORM_strp> ❷
  DW_AT_decl_file            0x00000003 /usr/include/x86_64-linux-gnu/c++/
                                        11/bits/c++config.h <form DW_FORM_data1>
  DW_AT_decl_line            0x0000012e <form DW_FORM_data2>
  DW_AT_decl_column          0x00000041 <form DW_FORM_data1>
  DW_AT_export_symbols       yes(1) <form DW_FORM_flag_present>
```

这个例子里的大多数整数都很小，所以编译器选择用 1 字节和 2 字节的整数来表示它们（`DW_FORM_data1` 和 `DW_FORM_data2`）。有趣的是，它选择把 `std` 这个字符串直接表示在 DIE 内部（`DW_FORM_string`）❶，却把 `__cxx11` 编码成了一个字符串表引用（`DW_FORM_strp`）❷。这是因为，当 `std` 被编码成一个以 null 结尾的字符串时，要占用 4 个字节（每个字符一个字节，再加一个 null 终止符），而 `__cxx11` 则会占用 8 个字节。编译器决定为 `__cxx11` 使用一个 4 字节的字符串表偏移，以在 `.debug_info` 节中省下 4 个字节的存储空间，代价是要求消费者必须去引用那个字符串表。DWARF 里到处都是这样的权衡。

那么，我们是不是不能简单地把每个属性类型和属性值作为一对来存储，而必须额外加一个整数来表示形式？嗯，那确实是一种做法，但 DWARF 并没有这么做。要理解原因，请看下面这个例子：

```text
DW_TAG_imported_declaration
  DW_AT_decl_file                0x00000002 /usr/include/c++/11/cstdio <form DW_FORM_data1>
  DW_AT_decl_line                0x00000062 <form DW_FORM_data1>
  DW_AT_decl_column              0x0000000b <form DW_FORM_data1>
  DW_AT_import                   <0x000003d6> <form DW_FORM_ref4>
DW_TAG_imported_declaration
  DW_AT_decl_file                0x00000002 /usr/include/c++/11/cstdio <form DW_FORM_data1>
  DW_AT_decl_line                0x00000063 <form DW_FORM_data1>
  DW_AT_decl_column              0x0000000b <form DW_FORM_data1>
  DW_AT_import                   <0x0000043d> <form DW_FORM_ref4>
DW_TAG_imported_declaration
  DW_AT_decl_file                0x00000002 /usr/include/c++/11/cstdio <form DW_FORM_data1>
  DW_AT_decl_line                0x00000065 <form DW_FORM_data1>
  DW_AT_decl_column              0x0000000b <form DW_FORM_data1>
  DW_AT_import                   <0x00000477> <form DW_FORM_ref4>
```

注意，这三个 DIE 拥有相同的标签、相同的属性类型，以及相同的形式；只有它们的属性值不同。这是一个非常常见的模式，在一个庞大的 `.debug_info` 节里，它会导致海量的、不必要的重复。一种荒谬数量级的、不必要的重复。比必要的重复还要多上好几船的重复。

为了解决这个问题，DWARF 使用了缩写表（abbreviation table）。缩写表的每一项都包含一个标签、一个指明该 DIE 是否有子节点的位、一组属性类型，以及用来编码每个属性的形式。DIE 随后只需存储一个指向缩写表的索引，再加上自身的属性值。DWARF 把缩写表放在 `.debug_abbrev` 节中，我们很快就能看到它们的编码细节。

既然你已经在较高层面上理解了 DWARF，我们就可以着手编写解析器了，首先要解决整数常量这一难题。

#### 获取一份常量头文件

由于 DWARF 有数不清的 DIE 标签、属性类型和形式，它需要一种紧凑的方式在二进制中表示这些元素。显而易见的解决方案是用枚举（enum）给每一个都分配一个整数值。遗憾的是，DWARF 需要数百个这样的常量，而如果我要求你不开任何错误地把数百个整数常量敲进你的文本编辑器，你完全有理由永远合上这本书。

与 ELF 不同，操作系统并没有提供一个现成的 `dwarf.h` 文件。不过好在，我已经为你写好了一个。请到 https://github.com/TartanLlama/sdb/blob/chapter-12/include/libsdb/detail/dwarf.h 获取这个文件，并把它放到你代码库里对应的位置。

现在你可以开始搭建调试器 DWARF 解析器的基础了。在 `sdb/include/libsdb/dwarf.hpp` 创建新文件，内容如下：

```cpp
#ifndef SDB_DWARF_HPP
#define SDB_DWARF_HPP

❶ #include <libsdb/detail/dwarf.h>

namespace sdb {
 ❷ class elf;
    class dwarf {
    public:
        dwarf(const elf& parent);
        const elf* elf_file() const { return elf_; }

    private:
        const elf* elf_;
    };
}

#endif
```

包含你刚刚准备好的 `dwarf.h` 文件 ❶。你只需要对父对象 `sdb::elf` 的引用或指针，因此与其包含 `libsdb/elf.hpp` 头文件，不如前向声明（forward-declare）`sdb::elf`，以免给编译器增加更多工作 ❷。最后，创建一个简单的 `dwarf` 类型，它存储一个指向其目标文件的指针，并提供一个取回该指针的方法。构造函数还得做一点工作，所以我们稍后再定义它。

既然已经做好了这些准备，我们就可以进入解析环节了。因为 DIE 的解析依赖于缩写表，所以我们先从 `.debug_abbrev` 节开始。

### 解析缩写表

`.debug_abbrev` 节包含若干个缩写表。`.debug_info` 节中的每个编译单元恰好使用一个缩写表，但不同的编译单元可以共享同一个表。

DWARF 用该表从 `.debug_abbrev` 节开头算起的字节偏移来标识每个缩写表，并给每个表项分配一个缩写码（abbreviation code）：一个从 1 开始、随表中后续每一项递增的整数。因此，我们可以把 `.debug_abbrev` 节存储成一个嵌套的映射（map），用如下类型来表示：

```cpp
std::unordered_map<std::size_t,
                   std::unordered_map<std::uint64_t, abbrev>>
```

这个类型把偏移映射到另一个“整数到缩写表项”的映射。我们很快就会讨论 `abbrev` 类型的内容。虽然其他类型可能会用对缓存更友好的方式来存这些数据，但我们为了简单起见使用了 `std::unordered_map`。

`.debug_abbrev` 节可能很大，所以我们在创建 `sdb::dwarf` 对象时不应该一次性把它全解析掉。相反，我们会在某个缩写表第一次被请求时才去解析它，然后缓存起来供日后查找。在 `sdb/include/libsdb/dwarf.hpp` 中声明获取缩写表的接口：

```cpp
#include <unordered_map>

namespace sdb {
    class dwarf {
    public:
        --snip--
        const std::unordered_map<std::uint64_t, abbrev>& get_abbrev_table(
             std::size_t offset);
    private:
        --snip--
        std::unordered_map<std::size_t,
             std::unordered_map<std::uint64_t, abbrev>> abbrev_tables_;
    };
}
```

我们新增了一个名为 `abbrev_tables_` 的成员，用来存放已解析的表，然后新增一个成员函数，它要么去解析这个表，要么返回一个已经解析过的表。`get_abbrev_table` 函数会把大部分工作下放给一个辅助函数 `parse_abbrev_table`。新建 `sdb/src/dwarf.cpp` 文件并实现 `get_abbrev_table`：

```cpp
#include <libsdb/dwarf.hpp>

const std::unordered_map<std::uint64_t, sdb::abbrev>&
sdb::dwarf::get_abbrev_table(std::size_t offset) {
    if (!abbrev_tables_.count(offset)) {
        abbrev_tables_.emplace(offset, parse_abbrev_table(*elf_, offset));
    }
    return abbrev_tables_.at(offset);
}
```

如果我们还没有解析过请求偏移处的缩写表，就调用目前还不存在的 `parse_abbrev_table` 函数去解析它，并把结果存进 `abbrev_tables_`。如果我们之前已经用这个偏移调用过 `get_abbrev_table`，就返回之前解析好的那个表。把 `dwarf.cpp` 文件加入 `sdb/src/CMakeLists.txt`：

```cmake
add_library(libsdb ... dwarf.cpp)
```

现在，在你准确理解缩写表项究竟存了什么、又是如何编码这些数据之前，你首先得弄懂 DWARF 用于某些整数的一种有点奇怪的编码方案：LEB128（Little Endian Base 128，小端序基 128）。

#### 整数编码

由于 DWARF 非常在意内存占用，它力求以尽可能合理的方式高效地编码调试信息。一个常见的难点是：它必须存储的大多数整数都很小，但又有一些比较大。

以 `DW_TAG_compile_unit` 这样的 DWARF DIE 标签为例。DWARF 标准规定标签的编码最高值为 `0x43`，但它保留了 `0x4080` 到 `0xffff` 这些数字供编译器实现者自行使用。因此，标签通常能放进单个字节，但偶尔也可能需要 2 个字节。这是否意味着我们应该总是用 2 个字节来编码标签？DWARF 的回答是否定的。相反，该格式使用 LEB128——一种针对整数的变长编码方案，它试图在尽量减小小整数存储开销的同时，又能编码较大的整数。

对于无符号整数（ULEB128），该方案把二进制表示按 7 位一组进行切分，并在每一组前面加一个 1 位，只有最高那一组例外——它前面加的是 0 位。这样一来，一个 LEB128 编码的整数，相对于正常编码该整数所需的每 7 位，要多出 1 位的开销。举个例子，我们把整数 624,485 编码成 LEB128，步骤如下：

1. 把整数编码成二进制：`10011000011101100101`
2. 把数值补齐到 7 位的整数倍：`010011000011101100101`
3. 把数值按 7 位一组切分：`0100110 0001110 1100101`
4. 给每组加上 0 或 1 前缀：`00100110 10001110 11100101`

编码有符号整数（SLEB128）要稍微复杂一点，它要求你熟悉第五章讲过的二进制补码（two's complement）编码。

SLEB128 的方案是：先用一个恰好能被 7 整除的位宽，以二进制补码来编码这个整数；然后，它遵循与无符号整数相同的切分和加前缀流程。例如，下面是我们编码数字 –123,456 的方式：

1. 把 123,456 编码成二进制：`11110001001000000`
2. 把数值补齐到 7 位的整数倍：`000011110001001000000`
3. 把所有位翻反（flip）：`111100001110110111111`
4. 给数值加 1：`111100001110111000000`
5. 把数值按 7 位一组切分：`1111000 0111011 1000000`
6. 给每组加上 0 或 1 前缀：`01111000 10111011 11000000`

你会发现 LEB128 在 DWARF 标准中无处不在，所以花点时间熟悉它是值得的。

#### 表项结构

每个缩写表项以用于引用该表的缩写码开头，它编码为一个 ULEB128 整数。紧跟在缩写码之后的，是另一个 ULEB128，用来编码该表项的标签（tag）。你可以在 DWARF 标准以及你早先准备好的 `dwarf.h` 文件中找到标签与整数值之间的映射关系。（例如，`DW_TAG_compile_unit` 映射到 `0x11`。）标签之后是一个单独的位，表明该 DIE 是否拥有子 DIE。这个位方便了 DIE 树形结构的表示。

最后是属性（attribute）规范。每个规范是一个编码属性类型的 ULEB128，后面跟着一个编码形式的 ULEB128。同样，这些映射关系你可以在 `dwarf.h` 中找到。属性规范列表以一个“类型和形式都为 0”的表项作为终止。

对于那些大多数属性与形式都相同、但又有一两个属性不同的 DIE，属性会使用 `DW_FORM_indirect` 这种形式。举例来说，假设大多数属性值能放进单字节整数，但有些需要 2 个字节。`DW_FORM_indirect` 形式让编译器能为这些 DIE 保留同一个缩写表项，同时要求 DIE 自身为任何“离群”的属性以 ULEB128 编码的前缀来提供其形式。

#### DWARF 游标

我们将从编写一个类型开始来辅助解析来自各个位置的“形式”。这个游标（cursor）类型会指向 DWARF 信息中的某个位置，让我们可以轻松地从那个位置访问信息。这样一来，如果我们想解析一个 ULEB128、一个 64 位整数，再接着一个字符串，就可以写出类似下面这样的代码：

```cpp
auto the_uleb = cur.uleb128();
auto the_int = cur.u64();
auto the_string = cur.string();
```

游标会负责解析数据，并推进它所指向的位置。只有 DWARF 解析器的代码会用到这个游标类型，所以我们将在 `sdb/src/dwarf.cpp` 中实现它。像下面这样开始它的实现：

```cpp
#include <libsdb/types.hpp>

namespace {
    class cursor {
    public:
     ❶ explicit cursor(sdb::span<const std::byte> data)
            : data_(data), pos_(data.begin()) {}

     ❷ cursor& operator++() { ++pos_; return *this; }
        cursor& operator+=(std::size_t size) { pos_ += size; return *this; }

     ❸ const std::byte* position() const { return pos_; }

     ❹ bool finished() const {
            return pos_ >= data_.end();
        }

    private:
        sdb::span<const std::byte> data_;
        const std::byte* pos_;
    };
}
```

游标存储一个 `sdb::span`，表示它正在查看的数据范围，以及一个指向 `std::byte` 的指针，表示游标的当前位置。我们在构造函数 ❶ 中初始化这些值，把初始位置设为 span 的起点。

我们希望能够手动地把游标向前走，以跳过一些字节，因此加了一些辅助函数来实现这一点 ❷。`operator++` 和 `operator+=` 这两个辅助函数让我们可以写出 `++cur` 和 `cur += n` 这样的代码来向前移动游标。我们还加了一种获取游标当前位置的方式 ❸，以及一种检查游标是否已经读完所有数据（即当前位置抵达或超过 span 末尾）的方式 ❹。

现在我们可以加入一些成员函数来执行解析。先从固定宽度整数的解析开始：

```cpp
#include <libsdb/bit.hpp>

namespace {
    class cursor {
    public:
        --snip--
        template <class T>
        T fixed_int() {
            auto t = sdb::from_bytes<T>(pos_);
            pos_ += sizeof(T);
            return t;
        }
        --snip--
    };
}
```

我们写了一个函数模板，能够解析任意固定宽度的整数。我们用 `sdb::from_bytes` 解析数据，把当前位置按所解析整数的字节大小向前推进，然后返回结果。

我们来加一批便利函数，针对具体类型调用这个模板：

```cpp
namespace {
    class cursor {
    public:
        --snip--
        std::uint8_t u8() { return fixed_int<std::uint8_t>(); }
        std::uint16_t u16() { return fixed_int<std::uint16_t>(); }
        std::uint32_t u32() { return fixed_int<std::uint32_t>(); }
        std::uint64_t u64() { return fixed_int<std::uint64_t>(); }
        std::int8_t s8() { return fixed_int<std::int8_t>(); }
        std::int16_t s16() { return fixed_int<std::int16_t>(); }
        std::int32_t s32() { return fixed_int<std::int32_t>(); }
        std::int64_t s64() { return fixed_int<std::int64_t>(); }
        --snip--
    };
}
```

这样能让游标类型的使用保持简洁。

稍微复杂一点的，是字符串的解析：

```cpp
#include <string_view>
#include <algorithm>

namespace {
    class cursor {
    public:
        --snip--
        std::string_view string() {
            auto null_terminator = std::find(pos_, data_.end(), std::byte{0});
            std::string_view ret(reinterpret_cast<const char*>(pos_),
                                 null_terminator - pos_);
            pos_ = null_terminator + 1;
            return ret;
        }
        --snip--
    };
}
```

我们在当前位置到数据末尾之间，找到第一个 0 字节（即 null 终止符）。然后构造一个 `std::string_view`，它从当前位置开始，大小等于到 null 终止符的距离。我们把新的游标位置设为 null 终止符后一个字节，然后返回结果。

现在我们来看更难的几种类型，先从 ULEB128 开始。回想一下，编码这些值需要把整数按 7 位一组切分，然后再在每组前面加一个位。要反过来解码，我们就一次读一个字节，去掉这个字节的第一位，然后把剩下的 7 位移到正确的位置上。当我们读到一个以 0 开头的字节时就停止。在 C++ 中，我们可以像下面这样执行这些步骤：

```cpp
namespace {
    class cursor {
    public:
        --snip--
        std::uint64_t uleb128() {
            std::uint64_t res = 0;
            int shift = 0;
            std::uint8_t byte = 0;
            do {
                 byte = u8();
                 auto masked = static_cast<uint64_t>(byte & 0x7f);
                 res |= masked << shift;
                 shift += 7;
            } while ((byte & 0x80) != 0);
            return res;
        }
        --snip--
    };
}
```

`res` 变量保存着我们正在计算的结果，`shift` 保存着要把下一个字节左移多少位，`byte` 保存着我们正在看的当前字节。我们循环执行：读一个字节，屏蔽掉第一位，然后把屏蔽后的字节左移到正确位置，并用按位或（bitwise OR）把它合并进 `res`，以设置相应的位。在继续循环之前，我们给 `shift` 加上 7，以便把下一组 7 位移到合适的位置。当我们读到的字节的最高位是 0 时，就终止循环。

SLEB128 整数的算法与之相似，但如果我们还没有把整个结果整数填满位、且这个数是负数，我们就必须通过把剩余位都填为 1 来执行符号扩展（sign extension）：

```cpp
namespace {
    class cursor {
    public:
        --snip--
        std::int64_t sleb128() {
            std::uint64_t res = 0;
            int shift = 0;
            std::uint8_t byte = 0;
            do {
                byte = u8();
                auto masked = static_cast<uint64_t>(byte & 0x7f);
                res |= masked << shift;
                shift += 7;
            } while ((byte & 0x80) != 0);

        ❶ if ((shift < sizeof(res) * 8) and (byte & 0x40)) {
        ❷     res |= (~static_cast<std::uint64_t>(0) << shift);
            }

            return res;
        }
        --snip--
    };
}
```

你会发现两个函数的差别在最后那个 `if` 块 ❶ 里。我们把 `shift` 与结果存储的大小进行比较，以判断是否已经填满结果整数；并通过检查最后读到的字节的第二高位是否为 1，来判断这个数是否应该是负的。如果是，我们就先把 0 按位翻反得到一个所有位都为 1 的整数，再把它左移、把不需要的高位推出末尾，从而用 1 填满结果中剩余的高位 ❷。

要小心这段代码里的类型。`res` 和 `byte` 变量都是无符号整数而不是有符号整数。在做位运算时，总是使用无符号整数是一种好习惯，因为对有符号整数做位运算可能会产生意想不到的行为。例如，在 C++17 中，对一个负的带符号整数做左移是未定义行为（undefined behavior）。

#### 提取

我们来创建一个 `sdb::abbrev` 类型，用来存放缩写表项中保存的值：一个缩写码、一个标签、一个表明 DIE 是否有子节点的标志，以及一组属性规范。在 `sdb/include/libsdb/dwarf.hpp` 中加入以下内容：

```cpp
#include <vector>
#include <cstdint>

namespace sdb {
    struct attr_spec {
        std::uint64_t attr;
        std::uint64_t form;
    };
    struct abbrev {
        std::uint64_t code;
        std::uint64_t tag;
        bool has_children;
        std::vector<attr_spec> attr_specs;
    };
    --snip--
}
```

这些结构让我们可以轻松地收集所有必要的数据。现在我们要实现 `parse_abbrev_table`。先在 `sdb/src/dwarf.cpp` 中搭好函数的主体结构：

```cpp
#include <libsdb/elf.hpp>

namespace {
    std::unordered_map<std::uint64_t, sdb::abbrev>
    parse_abbrev_table(const sdb::elf& obj, std::size_t offset) {
        cursor cur(obj.get_section_contents(".debug_abbrev"));
        cur += offset;

        std::unordered_map<std::uint64_t, sdb::abbrev> table;
        std::uint64_t code = 0;
        do {
             // Parse one entry.
        } while (code != 0);

        return table;
    }
}
```

当我们调用 `parse_abbrev_table` 时，会传入要解析的那个表的偏移。我们根据该节的内容创建一个游标，然后把游标向前移动所需的字节数。之后，我们声明一个无序映射作为返回值，并声明一个 `code` 变量，用来保存解析出的缩写码，供我们的循环终止条件使用。接着我们循环解析表项，直到遇到一个码为 0 的表项为止。最后，我们返回解析好的表。

主体结构搞定之后，就可以进行实际的解析了：

```cpp
std::unordered_map<std::uint64_t, sdb::abbrev>
parse_abbrev_table(const sdb::elf& obj, std::size_t offset) {
    --snip--
    do {
         code = cur.uleb128();
         auto tag = cur.uleb128();
         auto has_children = static_cast<bool>(cur.u8());

       std::vector<sdb::attr_spec> attr_specs;

          std::uint64_t attr = 0;
          do {
               attr = cur.uleb128();
               auto form = cur.uleb128();
               if (attr != 0) {
                   attr_specs.push_back(sdb::attr_spec{ attr, form });
               }
          } while (attr != 0);

          if (code != 0) {
              table.emplace(code,
                  sdb::abbrev{ code, tag, has_children, std::move(attr_specs) });
          }
      } while (code != 0);
      --snip--
}
```

由于使用了我们写好的游标类型，这段解析代码读起来就像是对我们正在解析的结构的一句直白描述。我们依次取出：编码为 ULEB128 的 `code`、编码为 ULEB128 的 `tag`、表示子节点标志的 1 字节无符号整数（其值会是 1 或 0），以及一组“属性类型与形式”的 ULEB128 配对，它们以一个 0 对作为终止。

既然我们已经处理完缩写表，就可以去解析 `.debug_info` 节了，首先从编译单元头（compile unit header）开始。

### 解析编译单元头

正如我们讨论过的，`.debug_info` 节被拆分成程序中每个编译单元所涉及的信息。每个编译单元都以一个编译单元头开头，它描述了该单元的四个重要特征：

- 一个 4 字节无符号整数，表示该编译单元信息的字节大小（不包含这个字段本身，但包含头的其余部分）
- 一个 2 字节无符号整数，表示该编译单元信息的 DWARF 版本（在我们这里是 4）
- 一个 4 字节无符号整数，表示本编译单元的缩写表在 `.debug_abbrev` 节中的起始偏移（我们会把这个值传给 `sdb::dwarf::get_abbrev_table`）
- 一个 1 字节无符号整数，表示系统上一个地址的字节大小（在我们这里是 8）

我们来建一个类型来存放这些信息。在 `sdb/include/libsdb/dwarf.hpp` 中加入以下内容：

```cpp
#include <libsdb/types.hpp>

namespace sdb {
 ❶ class dwarf;
    class compile_unit {
    public:
     ❷ compile_unit(dwarf& parent,
                     span<const std::byte> data,
                     std::size_t abbrev_offset)
            : parent_(&parent)
            , data_(data)
            , abbrev_offset_(abbrev_offset) {}

     ❸ const dwarf* dwarf_info() const { return parent_; }
        span<const std::byte> data() const { return data_; }

     ❹ const std::unordered_map<std::uint64_t, sdb::abbrev>&
        abbrev_table() const;

    private:
     ❺ dwarf* parent_;
        span<const std::byte> data_;
        std::size_t abbrev_offset_;
    };
    --snip--
}
```

我们先前向声明 `sdb::dwarf` ❶，这样就能在里面存一个指向它的指针。构造函数接受一个对父对象 `sdb::dwarf` 的引用、一个表示它在 `.debug_info` 节中数据的 span，以及该编译单元的缩写表偏移 ❷。它带有用于存放这些值的成员 ❺，以及用于取回父对象和那个数据范围的成员函数 ❸。我们没有暴露一个取回缩写表偏移的成员函数，而是声明了一个便利函数，直接取回本编译单元的缩写表 ❹。

在 `sdb/src/dwarf.cpp` 中实现 `abbrev_table`：

```cpp
const std::unordered_map<std::uint64_t, sdb::abbrev>&
sdb::compile_unit::abbrev_table() const {
    return parent_->get_abbrev_table(abbrev_offset_);
}
```

这个函数只是用存储好的偏移在父对象上调用 `get_abbrev_table`。现在我们可以给 `sdb:dwarf` 加一些成员来管理编译单元。对 `sdb/include/libsdb/dwarf.hpp` 做如下修改：

```cpp
#include <memory>

namespace sdb {
    class dwarf {
    public:
        --snip--
        const std::vector<std::unique_ptr<compile_unit>>&
        compile_units() const { return compile_units_; }

    private:
        --snip--
        std::vector<std::unique_ptr<compile_unit>> compile_units_;
    };
}
```

新增一个数据成员，存放一个 `sdb::compile_units` 的 vector，以及一个取回它们的成员函数。我们会在 `sdb::dwarf` 的构造函数里完成真正的解析工作。在 `sdb/src/dwarf.cpp` 中实现它：

```cpp
sdb::dwarf::dwarf(const sdb::elf& parent) : elf_(&parent) {
    compile_units_ = parse_compile_units(*this, parent);
}
```

构造函数先存下对所提供父对象的指针，然后调用一个 `parse_compile_units` 函数——我们接下来就会写它。这个函数应该不断尝试解析编译单元，直到抵达 `.debug_info` 节的末尾：

```cpp
namespace {
    std::vector<std::unique_ptr<sdb::compile_unit>> parse_compile_units(
          sdb::dwarf& dwarf, const sdb::elf& obj) {
        auto debug_info = obj.get_section_contents(".debug_info");
        cursor cur(debug_info);

        std::vector<std::unique_ptr<sdb::compile_unit>> units;
        while (!cur.finished()) {
            auto unit = parse_compile_unit(dwarf, obj, cur);
            cur += unit->data().size();
            units.push_back(std::move(unit));
        }

        return units;
    }
}
```

我们先为 `.debug_info` 节获取一个游标。在抵达该节末尾之前，我们调用一个 `parse_compile_unit` 函数（我们接下来会写它）去做实际解析，把游标按那个编译单元的大小向前推进，并存下解析好的单元。全部完成后，我们返回一个包含了所有已解析编译单元的 vector。

`parse_compile_unit` 函数会用游标类型来读取编译单元头的各个字段，并检查我们不支持的 DWARF 格式：

```cpp
#include <libsdb/error.hpp>

namespace {
    std::unique_ptr<sdb::compile_unit> parse_compile_unit(
          sdb::dwarf& dwarf, const sdb::elf& obj, cursor cur) {
        auto start = cur.position();
        auto size = cur.u32();
        auto version = cur.u16();
        auto abbrev = cur.u32();
        auto address_size = cur.u8();

        if (size == 0xffffffff) {
            sdb::error::send("Only DWARF32 is supported");
        }
        if (version != 4) {
            sdb::error::send("Only DWARF version 4 is supported");
        }
        if (address_size != 8) {
            sdb::error::send("Invalid address size for DWARF");
        }

        size += sizeof(std::uint32_t);

        sdb::span<const std::byte> data = { start, size };
        return std::make_unique<sdb::compile_unit>(dwarf, data, abbrev);
    }
}
```

我们先保存游标的当前位置，因为稍后还要再用到它，然后逐个解析编译单元头的各个字段。如果 `size` 字段的前 4 个字节是 `0xffffffff`，那我们看到的就是一个 DWARF64 编译单元，应当抛出一个错误，因为我们不支持 DWARF64。同样地，如果地址大小不是 8 字节，或者 DWARF 版本不是 4，我们也会抛出错误。在返回编译单元信息之前，我们给编译单元大小加上一个 `std::uint32_t` 的大小，因为编译单元头里报告的那个大小本身并不包含大小字段。

至此我们已经完成了编译单元头的解析，可以进入最重要的部分了：解析 DIE 本身。

### 解析 DIE

回想一下，DWARF 把 DIE 编码成一种树形结构。每个编译单元的根节点，就是表示这个编译单元本身的那个 DIE。如果一个 DIE 有子节点，那么它的缩写表项中“是否有子节点”这位就被设为 1（由枚举量 `DW_CHLIDREN_yes` 表示）；否则，这位就被设为 0（`DW_CHILDREN_no`）。如果一个 DIE 没有子节点，那么紧跟在它后面、位于 `.debug_info` 节中的那个 DIE 就是它的兄弟（sibling）。如果一个 DIE 有子节点，那么紧跟在它后面的那个 DIE 就是它的第一个子节点，而额外的子节点则是第一个子节点的兄弟。为了终止一串兄弟表项，DWARF 使用了一个空表项（null entry），它仅仅由一个值为 0 的缩写码组成。关于一棵树编码方式的简化示例，见图 12-1。

**图 12-1：DIE 树编码方式的简化示意**

```text
.debug_info                                                  .debug_abbrev

 1                                                          DW_TAG_compile_unit
 "hello_sdb.cpp"                                            DW_CHILDREN_yes
                                                             DW_AT_name

       2                                                   DW_TAG_namespace
       "std"                                               DW_CHILDREN_yes
                                                             DW_AT_name

               "__cxx11"                                   DW_TAG_imported_module
                                                             DW_CHILDREN_no
                                                             DW_AT_decl_file

                     "c++config.h"                         DW_TAG_typedef
                                                             DW_CHILDREN_no
                                                             DW_AT_name


                                     "size_t"
```

根节点，也就是表示编译单元的那个 DIE，由缩写码 1 组成，它指向 `.debug_abbrev` 节的第一个表项，外加一个与缩写表项中的 `DW_AT_name` 属性相对应的属性值。因为它的缩写表项存的是 `DW_CHILDREN_yes`，所以这个 DIE 有子节点，而后面紧跟的那个 DIE 就是它的第一个子节点。

第二个 DIE 指向第二个缩写表项，表示 `std` 命名空间。它同样拥有子节点。它的第一个子节点也指向第二个缩写表项，因为它的结构相同，它表示 `__cxx11` 命名空间。这个 DIE 唯一的子节点，是对应于 `c++config.h` 头文件的 `DW_TAG_imported_module` DIE。`__cxx11` 命名空间 DIE 的子节点列表以一个仅由缩写码 0 组成的 DIE 作为终止。

在 `__cxx11` DIE 的子节点列表终止之后，跟着的是一个表示 `size_t` typedef 的 DIE。由于一个 0 表项还没有终止 `std` DIE 的子节点列表，所以这个 `size_t` DIE 是那个 DIE 的一个子节点。最后，两个 0 表项分别终止了 `std` DIE 和编译单元 DIE 的子节点列表。

由于程序中的 DIE 树都从每个编译单元的根节点开始，我们应该从 `sdb::compile_unit` 类型把 DIE 暴露给用户。在 `sdb/include/libsdb/dwarf.hpp` 中给这个类加一个函数，用来获取该编译单元的根 DIE：

```cpp
namespace sdb {
    class die;
    class compile_unit {
    public:
        die root() const;
        --snip--
    };
}
```

你大概会注意到，我们立刻就需要一个 `sdb::die` 类型。我们来写它的开头部分。眼下，我们先把向用户暴露属性值和子节点的事放在一边，专注于这个类型需要存储什么数据：

- 一个指向它所属编译单元的指针
- 一个指向它的缩写表项的指针
- 一个指向紧跟在本 DIE 之后的那个 DIE 的指针（无论它是子节点还是兄弟节点）

我们还必须多存一份数据。我们不想在每次被请求时都去重新计算 DIE 属性的位置，所以我们将一次性算好这些位置，并存储在 `sdb::die` 中。在 `sdb/include/libsdb/dwarf.hpp` 中、`sdb::compile_unit` 的定义之后，定义这个类型：

```cpp
namespace sdb {
    class die {
    public:
        explicit die(const std::byte* next) : next_(next) {}
        die(const std::byte* pos, const compile_unit* cu, const abbrev* abbrev,
            std::vector<const std::byte*> attr_locs, const std::byte* next) :
            pos_(pos), cu_(cu), abbrev_(abbrev),
            attr_locs_(std::move(attr_locs)), next_(next) {}

       const compile_unit* cu() const { return cu_; }
       const abbrev* abbrev_entry() const { return abbrev_; }
       const std::byte* position() const { return pos_; }
       const std::byte* next() const { return next_; }

    private:
        const std::byte* pos_ = nullptr;
        const compile_unit* cu_ = nullptr;
        const abbrev* abbrev_ = nullptr;
        const std::byte* next_ = nullptr;
        std::vector<const std::byte*> attr_locs_;
    };
}
```

我们创建了两个构造函数：一个用于空 DIE，把 `next_` 指向下一个 DIE；另一个用于非空 DIE，把 DIE 的信息存进对象里。像往常一样，接着我们创建成员函数来取回这些信息，并创建数据成员来存放它们。注意，我们并没有把属性位置暴露给用户；我们只是在给 `sdb::die` 增加获取属性值的功能时，才会用到这个优化。

现在我们可以实现 `sdb::compile_unit::root` 函数了。我们会把大部分工作下放给一个 `parse_die` 函数，它会在多处被复用。在 `sdb/src/dwarf.cpp` 中实现 `root`：

```cpp
sdb::die sdb::compile_unit::root() const {
    std::size_t header_size = 11;
    cursor cur({ data_.begin() + header_size, data_.end() });
    return parse_die(*this, cur);
}
```

一个编译单元头的大小是 11 字节，所以编译单元的那个 DIE 位于其 `data_` 成员开头之后 11 字节处。我们为“从编译单元 DIE 开头一直到本编译单元数据末尾”这个范围创建一个游标，然后用一个指向本编译单元的引用以及我们刚创建的游标来调用 `parse_die`。

现在轮到大家翘首以盼的那个函数了：真正解析一个 DIE 的函数。回想一下，DWARF 把 DIE 编码成一个表示其缩写码的 ULEB128，后面跟着一组属性值。在 `sdb/src/dwarf.cpp` 中，我们先通过查找缩写码并处理空 DIE 来开始实现：

```cpp
namespace {
    sdb::die parse_die(const sdb::compile_unit& cu, cursor cur) {
        auto pos = cur.position();
        auto abbrev_code = cur.uleb128();

        if (abbrev_code == 0) {
            auto next = cur.position();
            return sdb::die{ next };
        }
```

我们保存游标的当前位置，以便把它存进最终得到的 `sdb::die` 里。然后我们读一个 ULEB128。如果它是 0，那这个 DIE 就是一个空 DIE。下一个 DIE 将位于游标当前所指向的位置，所以我们保存这个值，并返回一个存着这个指针的 DIE。如果这个 DIE 不是空的，我们就需要去取它的缩写表项：

```cpp
        --snip--
        auto& abbrev_table = cu.abbrev_table();
        auto& abbrev = abbrev_table.at(abbrev_code);
```

我们通过调用 `cu.abbrev_table` 来获取包含这个 DIE 的编译单元的缩写表。然后，用我们刚解析出的缩写码去查那张嵌套表，找到这个 DIE 对应的表项。

这个函数的下一部分要稍微复杂一点。我们需要找出下一个 DIE 的位置，同时我们还想预先算好这个 DIE 每个属性的位置。为此，我们需要知道它每个属性的大小。我们可以引用刚才找到的那个缩写表项里保存的属性规范，来获取每个属性值所使用的形式，但我们需要一种办法来取得给定形式的大小，以便跳过它。

我们将给游标加一个 `skip_form` 函数，让它按所需的字节数向前推进游标。眼下，我们姑且假设这个函数已经存在；等 `parse_die` 写完之后，我们再去实现它。借助这个（暂时只存在于想象中的）新函数，我们可以写出跳过 DIE 中每个属性、并保存它们位置的代码：

```cpp
        --snip--
        std::vector<const std::byte*> attr_locs;
        attr_locs.reserve(abbrev.attr_specs.size());
        for (auto& attr : abbrev.attr_specs) {
            attr_locs.push_back(cur.position());
            cur.skip_form(attr.form);
        }
```

我们先声明一个 `std::vector` 来存放这些位置。由于我们知道它和缩写表项里的属性规范 vector 大小相同，我们调用 `.reserve` 提前预留内存，避免一些不必要的动态分配。然后我们遍历每一个属性规范，把游标的当前位置存进属性位置 vector，并用它的形式信息跳过当前属性。

现在剩下的事情，就是返回一个装着刚才算好的那些值的 `sdb::die` 对象了：

```cpp
        --snip--
        auto next = cur.position();
        return sdb::die(pos, &cu, &abbrev, std::move(attr_locs), next);
    }
}
```

由于我们已经跳过了这个 DIE 里的所有属性，游标应当指向（如果存在的话）下一个 DIE。我们把所需的所有数据打包进一个 `sdb::die` 并返回。现在我们可以实现 `cursor::skip_form` 了。

#### 实现形式跳过

没有捷径可走：跳过属性值需要在一个庞大的 `switch` 语句里处理每一种可能的 DWARF 形式。写这段代码虽然不便，但我保证这份辛苦是值得的。它也会帮你更多地了解可用的 DWARF 形式。

首先，我们在 `sdb/src/dwarf.cpp` 中写出这个函数的主要结构：

```cpp
namespace {
    class cursor {
    public:
        --snip--
        void skip_form(std::uint64_t form) {
            switch (form) {
            // Many things go here.
            default: sdb::error::send("Unrecognized DWARF form");
            }
        }
    };
}
```

我们可以根据编码方式大致把 DWARF 形式归组，于是就按这些批次来逐个攻破。固定宽度形式是最简单的；无论内容如何，它们总是同样大小。这一组包括以下几种：

标志（Flags，即 `DW_FORM_flag` 和 `DW_FORM_flag_present`）
: 指明某个属性是否存在。前者编码为一个单字节，其中 1 表示属性存在、0 表示不存在；而后者总是表示存在，因此它的值不需要占用任何字节的存储空间。

固定宽度常量（`DW_FORM_data1,2,4,8`）
: 指定字节宽度的整数。例如，`DW_FORM_data8` 宽 8 字节。

地址（`DW_FORM_addr`）
: 一个整数，宽度等于系统上地址的字节大小（x64 上是 8）。

节偏移（`DW_FORM_sec_offset`）
: 一个 4 字节偏移，指向 `.debug_info` 或 `.debug_str` 之外的某个节。

固定宽度、单元局部的引用（`DW_FORM_ref1,2,4`）
: 一个 1、2 或 4 字节的偏移，相对于当前编译单元头的开头。

全局引用（`DW_FORM_ref_addr`）
: 一个 4 字节整数偏移，指向 `.debug_info` 节中的任意位置。

字符串引用（`DW_FORM_strp`）
: 一个 4 字节整数偏移，指向 `.debug_str` 节。

下面这段代码能处理所有这些形式：

```cpp
--snip--
case DW_FORM_flag_present:
    break;

case DW_FORM_data1:
case DW_FORM_ref1:
case DW_FORM_flag:
    pos_ += 1; break;

case DW_FORM_data2:
case DW_FORM_ref2:
    pos_ += 2; break;

case DW_FORM_data4:
case DW_FORM_ref4:
case DW_FORM_ref_addr:
case DW_FORM_sec_offset:
case DW_FORM_strp:
    pos_ += 4; break;

case DW_FORM_data8:
case DW_FORM_addr:
    pos_ += 8; break;
--snip--
```

正如你所见，这里并没有什么特别有趣的事情发生。我们只是把每种形式映射到游标当前位置的相应移动量。我们接着看下一组。

DWARF 用 ULEB128 或 SLEB128 整数来编码 LEB128 形式。这一组涵盖了 LEB128 常量 `DW_FORM_udata` 和 `DW_FORM_sdata`（分别是用 ULEB128 和 SLEB128 编码的整数），以及变宽、单元局部的引用（`DW_FORM_ref_udata`，它是相对于当前编译单元头开头的 ULEB128 偏移）。我们可以用如下代码来处理它们：

```cpp
--snip--
case DW_FORM_sdata:
    sleb128(); break;
case DW_FORM_udata:
case DW_FORM_ref_udata:
    uleb128(); break;
--snip--
```

我们解析一个 SLEB128 或一个 ULEB128，然后把结果丢弃。

接下来，我们处理显式带大小的形式，它们的大小就编码在属性值自身里面。这一组涵盖了数据块形式（`DW_FORM_block` 和 `DW_FORM_block{1,2,4}`），它们是一些数据块，其大小分别编码为一个 ULEB128 或固定宽度的整数；还涵盖了 DWARF 表达式（`DW_FORM_exprloc`，用于计算变量的位置），它前面带有一个以 ULEB128 表示的、表达式的大小。要跳过这些形式，我们必须解析相关的整数，并把当前位置向前推进那么多字节：

```cpp
--snip--
case DW_FORM_block1:
    pos_ += u8();
    break;
case DW_FORM_block2:
    pos_ += u16();
    break;
case DW_FORM_block4:
    pos_ += u32();
    break;
case DW_FORM_block:
case DW_FORM_exprloc:
    pos_ += uleb128();
    break;
--snip--
```

最后一组涵盖了尚未处理的形式，也就是字符串（`DW_FORM_string`，即一串连续的非 null 字节，后跟一个 null 字节），以及间接形式（`DW_FORM_indirect`，一个编码为 ULEB128 的值，给出它实际的形式，其后跟着一个以该形式编码的属性）。对于字符串，我们只需一直读字节，直到读到一个为 0 的字节为止：

```cpp
case DW_FORM_string:
    while (!finished() && *pos_ != std::byte(0)) {
        ++pos_;
    }
    ++pos_;
    break;
```

务必记得包含第二个 `++pos_`，以越过那个 null 终止符。最后，间接形式处理起来听起来可能很复杂，但实际上我们只需从游标读出形式，然后用得到的结果递归调用 `skip_form` 即可：

```cpp
case DW_FORM_indirect:
    skip_form(uleb128());
    break;
```

全部搞定！现在我们可以转向一个稍微更有意思的工程问题了：遍历 DIE 的树。

### 遍历 DIE 树

DWARF 解析器的用户现在可以获取每个编译单元的根 DIE 了。然而，单凭这一点其实没什么用处；我们需要能够去访问那些节点的子节点，以及子节点的子节点，依此类推。在 `sdb::stoppoint_collection` 类里，我们是通过写一个 `for_each` 函数模板来解决这个问题的。在这里你也可以这么做，但由于 DIE 是深度嵌套的结构，这段代码会迅速变得非常难看。相反，我们将写一个小型的范围（range）类型，用来遍历 DIE 的子节点。

在 `sdb/include/libsdb/dwarf.hpp` 中，给 `sdb::die` 加一个嵌套类声明和成员函数来实现这一点：

```cpp
namespace sdb {
    class die {
    public:
        --snip--
        class children_range;
        children_range children() const;
        --snip--
    };
}
```

我们并不打算让这个范围类型去符合 C++20 ranges 的预期，而是宁可偏向简单。这个 `sdb::die::children_range` 类型会包装一个 DIE，并提供 `begin` 和 `end` 成员函数，我们可以调用它们来获取指向子节点的迭代器。这将使我们能够写出类似下面这样的代码：

```cpp
for (auto child : my_die.children()) {
    do_something(child);
}
```

下面是它的实现，暂时略去了迭代器类型的代码：

```cpp
namespace sdb {
    class die::children_range {
    public:
        children_range(die die) : die_(std::move(die)) {}
        class iterator {
            // Blank for now
        };
        iterator begin() const {
            if (die_.abbrev_->has_children) {
                return iterator{ die_ };
            }
            return end();
        }
        iterator end() const { return iterator{}; }

    private:
        die die_;
    };
}
```

构造函数接受一个 `sdb::die` 并存储它。`begin` 函数返回一个用所存储 DIE 构造出来的迭代器——只要那个 DIE 有子节点。否则，它就返回 `end` 迭代器。`end` 函数返回一个空的迭代器，用来标记范围的末尾。

为了返回子 DIE，我们在某个时刻必须去解析它们。我们本可以提前把整棵树都解析好，并在内存里存下自己的表示。但是，这些树可能会变得非常庞大。更好的做法是按需解析——也就是每当一个 `children_range` 的迭代器被递增时才去解析。

迭代器类型的实现应当支持这些操作：默认构造（让迭代器为空，这在 C++ 中一般是迭代器所期望的）；用一个 `sdb::die` 构造；拷贝构造与拷贝赋值，以便我们能轻松拷贝迭代器；`operator*` 和 `operator->`，用于访问被包装的 DIE；`operator++`，用于推进到下一个 DIE；以及 `operator==` 和 `operator!=`，用于判断我们是否已经迭代完毕。

需要正确处理的棘手行为是递增运算符和相等运算符；其余的都相当直白。下面是声明：

```cpp
#include <optional>

namespace sdb {
    class die::children_range {
    public:
        --snip--
        class iterator {
        public:
         ❶ using value_type = die;
            using reference = const die&;
            using pointer = const die*;
            using difference_type = std::ptrdiff_t;
            using iterator_category = std::forward_iterator_tag;

         ❷ iterator() = default;
            iterator(const iterator&) = default;
            iterator& operator=(const iterator&) = default;

         ❸ explicit iterator(const die& die);

         ❹ const die& operator*() const { return *die_; }
            const die* operator->() const { return &die_.value(); }

         ❺ iterator& operator++();

            iterator operator++(int);

         ❻ bool operator==(const iterator& rhs) const;
         ❼ bool operator!=(const iterator& rhs) const {
                return !(*this == rhs);
            }

         private:
          ❽ std::optional<die> die_;
         };
         --snip--
    };
}
```

为了能让这个迭代器类型与 `<algorithm>` 或 `<numeric>` 头文件里的算法配合使用，这些类型必须暴露出关于自身的一些信息。我们通过给迭代器类型加上五个类型别名 ❶ 来实现这一点：`value_type` 是被迭代的类型，`reference` 是 `operator*` 返回的类型，`pointer` 是 `operator->` 返回的类型，`difference_type` 是两个迭代器相减时返回的类型，`iterator_category` 是迭代器的类别。类别可以是以下几种之一：

`std::output_iterator_tag`
: 可以被写入的迭代器（例如 `std::ostream_iterator`）

`std::input_iterator_tag`
: 单遍（one-pass）迭代器

`std::forward_iterator_tag`
: 多遍（multipass）迭代器

`std::bidirectional_iterator_tag`
: 既能递增也能递减的迭代器

`std::random_access_iterator_tag`
: 能在常数时间内移动到任意元素的迭代器

在我们的例子里，我们默认把 `difference_type` 设为指针之间的差（`std::ptrdiff_t`），因为我们并不支持迭代器相减。迭代器类别是 `std::forward_iterator_tag`，因为这些迭代器只能向前移动，但你可以在递增之前保存一个迭代器，从而多次遍历这个范围。

我们使用了默认的拷贝构造函数和赋值运算符，以及拷贝赋值运算符 ❷，因为这些操作本身就能正常工作。那个接受 `sdb::die` 的构造函数需要多一点工作，所以我们暂且只声明它 ❸，并务必把它标成 `explicit`，以避免暗中的隐式转换。间接运算符返回对所存 `die` 的引用或指针 ❹。递增运算符 ❺ 和相等运算符 ❻ 也需要更多工作，所以我们也暂且只声明它们。

如果你不熟悉 `operator++(int)` 这个函数，请注意那个 `int` 参数并不是一个真正的参数；它只是一种用来区分前递增（`++value`）和后递增（`value++`）运算符的方式。后递增运算符接受一个哑元 `int` 参数。我们借助相等运算符来实现不等运算符 ❼。最后，我们把 `sdb::die` 包在一个 `std::optional` 里，以支持默认构造 ❽。

我们还声明了另外三个需要去实现的函数，现在就来动手，先是默认构造函数——它应当解析所给 DIE 的第一个子 DIE。在 `sdb/src/dwarf.cpp` 中实现它：

```cpp
sdb::die::children_range::iterator::iterator(const sdb::die& d) {
    cursor next_cur({ d.next_, d.cu_->data().end() });
    die_ = parse_die(*d.cu_, next_cur);
}
```

我们创建一个游标，它从所给 DIE 的第一个子节点开始，一直延伸到拥有它的那个编译单元的末尾。然后我们调用 `parse_die` 来获取一个代表其内容的 `sdb::die`。

我们接着写相等运算符，因为它比递增运算符简单。这个运算符应当测试两个迭代器是否指向同一个 DIE，或者是否都为空：

```cpp
bool sdb::die::children_range::iterator::operator==(
      const iterator& rhs) const {
    auto lhs_null = !die_.has_value() or !die_->abbrev_entry();
    auto rhs_null = !rhs.die_.has_value() or !rhs.die_->abbrev_entry();
    if (lhs_null and rhs_null) return true;
    if (lhs_null or rhs_null) return false;

    return die_->abbrev_ == rhs->abbrev_ and die_->next() == rhs->next();
}
```

如果一个迭代器没有存 DIE，或者所存的 DIE 缩写码为 0，那它就是空的。因此，我们先检查两个迭代器是否都为空。如果是，它们就相等。如果只有其中一个为空，它们就不相等。如果两者都有效，我们就返回它们的缩写码和下一个 DIE 指针是否都匹配。

我们来看递增运算符。这个稍微棘手一点。如果我们正在看的 DIE 没有子节点，那下一个兄弟就只是下一个 DIE，所以我们解析 `next_` 处的 DIE 即可。否则，我们就得跳过这个 DIE 的所有子节点，才能找到它的兄弟。我们可以用一个嵌套的迭代器来做到这一点。下面是代码：

```cpp
sdb::die::children_range::iterator&
sdb::die::children_range::iterator::operator++() {
 ❶ if (!die_.has_value() or !die_->abbrev_) return *this;

 ❷ if (!die_->abbrev_->has_children) {
        cursor next_cur({ die_->next_, die_->cu_->data().end() });
        die_ = parse_die(*die_->cu_, next_cur);
    }
    else {
      ❸ iterator sub_children(*die_);
      ❹ while (sub_children->abbrev_) ++sub_children;
        cursor next_cur({ sub_children->next_, die_->cu_->data().end() });
      ❺ die_ = parse_die(*die_->cu_, next_cur);
    }
    return *this;
}
```

如果迭代器为空，我们就提前返回 ❶。如果 DIE 有效且没有子节点，我们就从 `next_` 到编译单元末尾构造一个游标，并在那里解析 DIE ❷。如果 DIE 确实有子节点，我们就构造一个迭代器来遍历它们 ❸，并把它推进到遇到一个空表项为止 ❹。空表项之后的下一个 DIE 就是我们要找的兄弟，所以我们解析它 ❺。

我们借助前递增运算符来实现后递增运算符：

```cpp
sdb::die::children_range::iterator
sdb::die::children_range::iterator::operator++(int) {
    auto tmp = *this;
    ++(*this);
    return tmp;
}
```

我们遵循了一个常见的 C++ 模式：先实现一个前递增函数，然后再通过“拷贝当前迭代器、对 `*this` 调用前递增、返回未经修改的那份拷贝”来写出后递增版本。做完所有这些工作之后，我们可以通过实现 `sdb::die::children` 把它们粘合起来：

```cpp
sdb::die::children_range sdb::die::children() const {
    return children_range(*this);
}
```

注意，DWARF 为编译器提供了一种快速获取某个 DIE 兄弟的办法：它们可以用一个 `DW_AT_sibling` 属性来编码一个指向兄弟的引用。不过，这要求我们已经能够获取属性的值，而目前我们还做不到。我们先给属性加上支持，然后再回过头来完善我们的迭代器类型。

### 读取属性

每个 DIE 都有一组属性，每个属性带有一个类型、一个形式和一个值。重要的是，一个 DIE 不能定义多个同类型的属性；它不能有两个名字、两个位置、两个兄弟，等等。这意味着我们可以为 DIE 的属性设计一种非常简单的接口：一个函数用来检查某个属性是否存在，另一个函数用来取回它的值。

我们将为前者加一个 `contains` 函数，为后者加一个 `operator[]`，这样用户就可以写出类似 `my_die[DW_AT_name]` 这样的代码来获取 DIE 的名字。我们还需要一个代表属性值的类型，我们把它叫做 `attr`。在 `sdb/include/libsdb/dwarf.hpp` 中加入这些声明：

```cpp
namespace sdb {
    class die {
    public:
        --snip--
        bool contains(std::uint64_t attribute) const;
        attr operator[](std::uint64_t attribute) const;
        --snip--
    };
}
```

这两个函数都接受一个属性标识符，比如 `DW_AT_sibling`。`contains` 函数返回这个 DIE 是否拥有那个类型的属性，而 `operator[]` 则取回其值。在 `sdb/src/dwarf.cpp` 中实现它们，先从 `contains` 开始。这个函数应当遍历本 DIE 缩写表项里的属性规范，并查找一个与给定属性类型匹配的规范：

```cpp
bool sdb::die::contains(std::uint64_t attribute) const {
    auto& specs = abbrev_->attr_specs;
    return std::find_if(begin(specs), end(specs),
        [=](auto spec) { return spec.attr == attribute; }) != end(specs);
}
```

我们从缩写表项里取出属性规范，然后用 `std::find_if` 去查找一个匹配的规范。如果找到了，`std::find_if` 就会返回一个指向它的迭代器；否则，它会返回末尾迭代器。所以，要检查这个 DIE 是否含有匹配的的属性，我们只需返回 `std::find_if` 返回的迭代器是否不等于末尾迭代器。

我们接着看 `operator[]`。在这里，`attr` 类型需要以下信息，才能正确地解释属性值的字节：

- 一个指向它所属编译单元的指针，因为某些形式编码的是相对于当前编译单元开头的偏移
- 属性的类型
- 属性的形式
- 属性值的字节从哪里开始

我们来写代码：

```cpp
sdb::attr sdb::die::operator[](std::uint64_t attribute) const {
    auto& specs = abbrev_->attr_specs;
    for (std::size_t i = 0; i < specs.size(); ++i) {
        if (specs[i].attr == attribute) {
            return { cu_, specs[i].attr, specs[i].form, attr_locs_[i] };
        }
    }

    error::send("Attribute not found");
}
```

我们遍历属性规范，查找一个与我们要找的属性匹配的规范。如果找到了，我们就返回一个 `sdb::attr`，它由编译单元、属性类型与形式，以及我们早先预计算好的相关属性起始位置构造而成。因为我们把 `attr_locs_` 列表排得和 `attr_specs` 列表顺序一致，所以我们用同一个下标去从两者里取对应的元素。如果不存在所请求类型的属性，我们就抛出一个异常。

现在，`sdb::attr` 类型应当保存我们在 `operator[]` 里传给构造函数的所有数据，并暴露出一些函数，以便根据形式的不同来取回属性值。眼下，我们将支持把值取作一个地址、一块数据、一个整数、一个字符串，或者一个指向 DIE 的引用。将来在实现 DWARF 表达式和范围列表时，我们还需要增加更多选项，但这些现在够用了。在 `sdb/include/libsdb/dwarf.hpp` 中、`sdb` 命名空间的最开头定义这个类型：

```cpp
#include <string_view>

namespace sdb {
 ❶ class compile_unit;
    class die;
    class attr {
    public:
     ❷ attr(const compile_unit* cu, std::uint64_t type,
             std::uint64_t form, const std::byte* location) :
            cu_(cu), type_(type), form_(form), location_(location) {}

        ❸ std::uint64_t name() const { return type_; }
          std::uint64_t form() const { return form_; }

        ❹ file_addr as_address() const;
          std::uint32_t as_section_offset() const;
          span<const std::byte> as_block() const;
          std::uint64_t as_int() const;
          std::string_view as_string() const;
          die as_reference() const;

    private:
     ❺ const compile_unit* cu_;
        std::uint64_t type_;
        std::uint64_t form_;
        const std::byte* location_;
    };
    --snip--
}
```

我们前向声明 `sdb::compile_unit` ❶ 和 `sdb::die`，以便引用它们。在 `sdb::attr` 的实现里，我们写了一个构造函数 ❷，它只是接收我们在 `sdb::die::operator[]` 里传进来的全部数据，并存入我们接下来定义的那些数据成员 ❺。我们暴露了属性的名字和形式 ❸，但没有暴露编译单元或属性位置——那两个仅供内部使用。然后我们声明了我提到的所有那些读值的函数 ❹。现在来实现它们。

我们先从 `as_address` 开始。由于我们把自己限制在 x64 上，我们可以直接从属性字节的开头读一个 64 位整数并返回它。在 `sdb/src/dwarf.cpp` 中加入以下内容：

```cpp
sdb::file_addr sdb::attr::as_address() const {
    cursor cur({ location_, cu_->data().end() });
    if (form_ != DW_FORM_addr) error::send("Invalid address type");
    auto elf = cu_->dwarf_info()->elf_file();
    return file_addr{ *elf, cur.u64() };
}
```

我们为这个数据范围创建一个游标，并用它读一个 `std::uint64_t`。如果形式不是 `DW_FORM_addr`，我们就抛出一个异常，因为地址总是这种形式。这个地址是这份 DWARF 信息所属 ELF 文件中的一个文件地址（file address），所以我们返回一个带着相关 `sdb::elf` 对象的 `sdb::file_addr`。

`as_section_offset` 函数与之类似，只是节偏移在 32 位 DWARF 中是 32 位的，并且使用 `DW_FORM_sec_offset` 形式：

```cpp
std::uint32_t sdb::attr::as_section_offset() const {
    cursor cur({ location_, cu_->data().end() });
    if (form_ != DW_FORM_sec_offset) error::send("Invalid offset type");
    return cur.u32();
}
```

其他几个函数要稍微复杂一点，因为我们必须根据属性所编码的形式来改变它们的行为。我们接着做 `as_int`。这个函数应当检查形式，以确定要解析的整数的大小：

```cpp
std::uint64_t sdb::attr::as_int() const {
    cursor cur({ location_, cu_->data().end() });
    switch (form_) {
    case DW_FORM_data1:
        return cur.u8();
    case DW_FORM_data2:
        return cur.u16();
    case DW_FORM_data4:
        return cur.u32();
    case DW_FORM_data8:
        return cur.u64();
    case DW_FORM_udata:
        return cur.uleb128();
    default:
        error::send("Invalid integer type");
    }
}
```

同样地，我们为这个数据范围创建一个游标。然后我们对属性的形式做 `switch`，解析相关的整数类型。如果形式不是我们期望的那些之一，我们就抛出一个异常。

接下来，我们处理数据块（block），DWARF 把它编码为“一个大小，后跟数据”。这个大小可以是一个 1、2 或 4 字节的整数，也可以是一个 ULEB128。因此，我们可以先读大小，然后返回一个从刚读过的整数之后立即开始的 span：

```cpp
sdb::span<const std::byte> sdb::attr::as_block() const {
    std::size_t size;
    cursor cur({ location_, cu_->data().end() });
    switch (form_) {
    case DW_FORM_block1:
        size = cur.u8();
        break;
    case DW_FORM_block2:
        size = cur.u16();
        break;
    case DW_FORM_block4:
        size = cur.u32();
        break;
    case DW_FORM_block:
        size = cur.uleb128();
        break;
    default:
        error::send("Invalid block type");
    }
    return { cur.position(), size };
}
```

这个过程与整数的处理非常相似：获取一个游标，解析我们想要的值，遇到意外情况就抛异常，然后返回所请求的数据。

DIE 引用的代码看起来也会类似。我们将解析一个与属性形式相符的大小的偏移，然后解析在那个偏移处、相对于编译单元开头的 DIE，并返回它。解析 `DW_FORM_ref_addr` 要稍微复杂一些，所以我暂且把它留到后面：

```cpp
sdb::die sdb::attr::as_reference() const {
    cursor cur({ location_, cu_->data().end() });
    std::size_t offset;
    switch (form_) {
    case DW_FORM_ref1:
        offset = cur.u8(); break;
    case DW_FORM_ref2:
        offset = cur.u16(); break;
    case DW_FORM_ref4:
        offset = cur.u32(); break;
    case DW_FORM_ref8:
        offset = cur.u64(); break;
    case DW_FORM_ref_udata:
        offset = cur.uleb128(); break;
    case DW_FORM_ref_addr: {
        // Something complicated
    }
    default:
        error::send("Invalid reference type");
    }

    cursor ref_cur({ cu_->data().begin() + offset, cu_->data().end() });
    return parse_die(*cu_, ref_cur);
}
```

在函数的末尾，我们基于刚读到的偏移构造一个新的游标，并在那个位置上解析 DIE。所有这些形式的偏移都是相对于当前 DIE 的编译单元开头计算的，所以我们把这个偏移加到 `cu_->data().begin()` 上，来计算被引用 DIE 的位置。而 `DW_FORM_ref_addr` 形式则不同，它可以引用其他编译单元里的数据，因此它的偏移是相对于 `.debug_info` 节的开头。我会把计算它的代码展示给你看，然后再逐步讲解：

```cpp
      case DW_FORM_ref_addr: {
          offset = cur.u32();
          auto section = cu_->dwarf_info()->elf_file()->get_section_contents(".debug_info");
          auto die_pos = section.begin() + offset;
          auto& cus = cu_->dwarf_info()->compile_units();
          auto cu_finder = [=](auto& cu) {
              return cu->data().begin() <= die_pos and cu->data().end() > die_pos;
          };

        auto cu_for_offset = std::find_if(begin(cus), end(cus), cu_finder);
        cursor ref_cur({ die_pos, cu_for_offset->get()->data().end() });
        return parse_die(**cu_for_offset, ref_cur);
    }
```

首先，我们读出相对于 `.debug_info` 节开头的偏移，并向父 ELF 文件请求那个节的内容。有了这些内容，我们把读到的偏移加到节的起始位置，从而计算出被引用 DIE 的位置。

困难的部分在于：要解析一个 DIE，我们需要知道它属于哪个编译单元，但我们手头只有一个偏移。因此，我们遍历调试信息里包含的所有编译单元，寻找一个数据范围覆盖了我们要找的那个 DIE 的编译单元。具体做法是：从调试信息里取出编译单元列表；定义一个 lambda，给定编译单元就返回 `die_pos` 是否落在那个编译单元的数据范围内；然后用 `std::find_if` 找到正确的编译单元。找到了正确的单元之后，我们为被引用 DIE 的位置创建一个游标，并在那里解析 DIE。

那段代码有点难，但我们可以暂时把引用放到一边，转向更容易一些的字符串。DWARF 把字符串要么编码成 `DW_FORM_string`（直接内嵌在 DIE 中的、以 null 结尾的字符串），要么编码成 `DW_FORM_strp`（一个 4 字节偏移，指向 `.debug_str` 节中字符串所在的位置）。下面是把一个字符串属性取回为 `std::string_view` 的代码：

```cpp
std::string_view sdb::attr::as_string() const {
    cursor cur({ location_, cu_->data().end() });
    switch (form_) {
    case DW_FORM_string:
        return cur.string(); ❶
    case DW_FORM_strp: {
        auto offset = cur.u32();
        auto stab = cu_->dwarf_info()->elf_file()->get_section_contents(".debug_str");
        cursor stab_cur({ stab.begin() + offset, stab.end() });
        return stab_cur.string(); ❷
    }
    default:
        error::send("Invalid string type");
    }
}
```

我们创建一个游标。如果看到的是内嵌在 DIE 里的字符串，我们就直接解析并返回它 ❶。如果看到的是字符串引用，我们就解析指向 `.debug_str` 节的偏移，获取那个节的内容，然后从那里解析字符串 ❷。像往常一样，如果我们遇到一个没预料到的形式，就抛出一个错误。

太好了！我们现在可以从 DIE 读取属性了。这意味着我们可以回过头去完善子迭代器，并加上对 `DW_AT_sibling` 属性的支持——对于庞大的 DIE 树，这将显著提升迭代速度。我们还会基于这个新增的解析能力，加一些别的扩展。

### 用属性支持增强 DIE

在本节中，我们将打磨 `sdb::die` 所提供的设施。我们会优化子迭代器类型，并加上一些辅助函数来获取 DIE 的地址范围。这些功能将使我们能够定位某个地址所属的编译单元，这在被调试进程（inferior）停下时找出我们身处哪个函数时会很有用。

#### 优化子迭代器

我们来给 `sdb::die::children_range::iterator` 类型加上对 `DW_AT_sibling` 的支持。（是的，这个名字挺拗口的。）因为我们之前已经给游标加过引用支持了，所以支持这种类型其实相当直白。当我们在一个有子节点的 DIE 上递增迭代器时，应该先检查这个 DIE 是否有 `DW_AT_sibling` 属性。如果有，我们就应该取回那个被引用的 DIE，而不是去创建一个嵌套迭代器、逐个跳过每一个子节点及其嵌套子节点。修改 `sdb/src/dwarf.cpp` 中 `operator++` 的实现：

```cpp
sdb::die::children_range::iterator&
sdb::die::children_range::iterator::operator++() {
    if (!die_.has_value() or !die_->abbrev_) return *this;

   if (!die_->abbrev_->has_children) {
       --snip--
   }
 ❶ else if (die_->contains(DW_AT_sibling)) {
       die_ = die_.value()[DW_AT_sibling].as_reference();
   }
   else {
       --snip--
   }
   return *this;
}
```

在现有的分支之间，我们加了一个新的 `else if` 分支 ❶，它检查这个 DIE 是否含有兄弟属性。如果有，我们就把 `die_` 设为把那个属性值解释为 DIE 引用所得到的结果。这可能是一个巨大的优化，有可能让我们免于解析成百上千个嵌套 DIE，从而直接跳到兄弟节点。

在测试解析器之前，我们需要添加的最后一样东西，是获取一个 `sdb::die` 地址范围的支持。

#### 提取 DIE 的地址范围

DWARF 可以用两种方式编码地址范围。为了表示连续的地址范围，它使用一对 `DW_AT_low_pc` 和 `DW_AT_high_pc` 属性（其中 PC 代表程序计数器）。对于不连续的地址范围，它使用 `DW_AT_ranges` 属性，它引用 `.debug_ranges` 节里的一个范围列表（range list）表项。我们先处理连续的情况。

##### 连续范围

`DW_AT_high_pc` 属性有点棘手，因为 DWARF 既可以把他表示成一个 `DW_FORM_addr`（此时它是一个直接的虚拟地址），也可以把它表示成任何一种整数形式（此时它是相对于 `DW_AT_low_pc` 属性的一个偏移，而 `DW_AT_low_pc` 总是编码成 `DW_FORM_addr`）。在 `sdb/include/libsdb/dwarf.hpp` 中，我们给 `sdb::die` 加几个成员函数来处理这些属性：

```cpp
namespace sdb {
    class die {
    public:
        --snip--
        file_addr low_pc() const;
        file_addr high_pc() const;
        --snip--
    };
}
```

像往常一样，在 `sdb/src/dwarf.cpp` 中实现这些函数：

```cpp
sdb::file_addr sdb::die::low_pc() const {
    return (*this)[DW_AT_low_pc].as_address();
}

sdb::file_addr sdb::die::high_pc() const {
    auto attr = (*this)[DW_AT_high_pc];
    std::uint64_t addr;
    if (attr.form() == DW_FORM_addr) {
        addr = attr.as_address();
    }
    else {
        addr = low_pc() + attr.as_int();
    }
    return file_addr{
        *cu_->dwarf_info()->elf_file(),
        addr
    };
}
```

低程序计数器的值总是一个文件地址，所以我们只需取出相关的 `sdb::attr` 并在它上面调用 `as_address` 函数。我们返回一个指向包含这份 DWARF 信息的 ELF 文件的 `sdb::file_addr`。

对于高程序计数器的值，我们检查它的形式。如果形式是地址，我们就直接提取它。否则，形式必然是一个相对于低程序计数器的偏移，于是我们提取低程序计数器，再用高程序计数器属性作为一个整数去给它加上偏移。现在我们可以转向范围列表了。

##### 不连续范围

范围列表比简单的“高/低”对要复杂一些，我们需要新增一个 `sdb::range_list` 类型，才能让它用起来方便。首先，我们来看 `.debug_range` 节的编码。

这个节由一系列表项组成，共有三种可能的类型：普通的范围列表表项；基址选择子（base address selector），它会改变我们应当如何解释普通表项；以及列表结束指示符。所有范围列表表项都由两个整数组成，这两个整数的字节大小与机器的地址大小相同（在 x64 上是 8 字节）。对于基址选择子，这两个整数分别是：

1. 一个所有位都被置 1 的整数，表明这个表项是一个基址选择子
2. 一个整数，它设定一个基址，从此以后所有范围列表表项都要被视为相对于这个基址的偏移（直到基址被再次改变，或者列表结束）

普通表项则使用下面这两个整数：

1. 一个相对于当前基址的起始地址偏移
2. 一个相对于当前基址的结束地址偏移

每一对偏移，连同基址，给出这个 DIE 所覆盖的一段地址范围。这些范围不能重叠。

如果在当前表项之前没有基址选择子表项，那么基址就被编码为引用该范围列表的那个 DIE 中的 `DW_AT_low_pc` 属性。这样的 DIE 会有一个 `DW_AT_low_pc` 属性，但没有与之匹配的 `DW_AT_high_pc` 属性。

列表结束指示符的两个整数都为 0。

我们用一个 `sdb::range_list` 类型来解析这些信息。与 DIE 树一样，范围列表也可能变得非常庞大，所以我们将惰式（lazily）解析它们。我们应该能够用一个 `sdb::span` 来构造这个范围列表类型，这个 span 从范围列表的开头一直延伸到 `.debug_range` 节的末尾（因为我们不知道一个范围列表会有多长）。它可以选择性地接受存放在 DIE 的 `DW_AT_low_pc` 属性中的基址（如果有的话）。此外，它还应该有一种方式，用来检查列表中任意一个范围是否包含某个给定地址，以及一种方式来遍历这个列表。与 DIE 子节点一样，我们将写一个小型的迭代器类型来实现这一切。在 `sdb/include/libsdb/dwarf.hpp` 中、`sdb::attr` 之前定义这个类型：

```cpp
namespace sdb {
    class compile_unit;
    class range_list {
    public:
     ❶ range_list(
        const compile_unit* cu, span<const std::byte> data,
        file_addr base_address)
            : cu_(cu), data_(data), base_address_(base_address) {}

     ❷ struct entry {
             file_addr low;
             file_addr high;

             bool contains(file_addr addr) const {
                 return low <= addr and addr < high;
             }
        };

     ❸ class iterator;
        iterator begin() const;
        iterator end() const;

     ❹ bool contains(file_addr address) const;

    private:
     ❺ const compile_unit* cu_;
        span<const std::byte> data_;
        file_addr base_address_;
    };
}
```

我们写了一个构造函数 ❶，用来填充我们在类底部提供的那些数据成员 ❺。对于范围列表表项，我们定义了一个小型的嵌套类型 ❷，它包装了一个低地址和一个高地址，并提供一个成员函数来检查某个给定地址是否落在这个范围内。我们暂且只声明迭代器类型 ❸，连同 `begin` 和 `end` 函数；我们接下来就会实现它们。我们还声明了一个函数，用来检查某个给定地址是否在范围列表的任一表项中 ❹。

接下来是迭代器类型，它应当呈现出范围列表逻辑视图，把基址表项在迭代器内部解析掉，而不暴露给用户。我们将把几乎所有的工作都放在 `operator++` 里完成。下面是这个类型的定义：

```cpp
namespace sdb {
    class range_list::iterator {
    public:
     ❶ using value_type = entry;
        using reference = const entry&;
        using pointer = const entry*;
        using difference_type = std::ptrdiff_t;
        using iterator_category = std::forward_iterator_tag;

        ❷ iterator(
               const compile_unit* cu,
               span<const std::byte> data,
               file_addr base_address);

        ❸ iterator() = default;
           iterator(const iterator&) = default;
           iterator& operator=(const iterator&) = default;

        ❹ const entry& operator*() const { return current_; }
           const entry* operator->() const { return &current_; }

        ❺ bool operator==(iterator rhs) const { return pos_ == rhs.pos_; }
           bool operator!=(iterator rhs) const { return pos_ != rhs.pos_; }

        ❻ iterator& operator++();
           iterator operator++(int);

       private:
        ❼ const compile_unit* cu_ = nullptr;
           span<const std::byte> data_{ nullptr,nullptr };
           file_addr base_address_;
           const std::byte* pos_ = nullptr;
           entry current_;
       };
}
```

与我们为子迭代器所做的那样，我们暴露了一些类型别名，使我们能把迭代器类型与标准算法配合使用 ❶。同样与子迭代器一样，范围列表迭代器是多遍（multipass）的，意味着我们将使用 `std::forward_iterator_tag` 作为迭代器类别。构造函数 ❷ 接受与 `range_list` 本身相同的数据和基址。迭代器应当是可默认构造、可拷贝的，而默认版本就能正常工作，所以我们把它们设为默认 ❸。迭代器持有当前指向的那个表项，所以 `operator*` 和 `operator->` 函数只需返回它 ❹。我们用 `pos_` 成员来判断相等性，对于表示范围末尾的迭代器，我们把它设为 `nullptr` ❺。然后我们声明了递增运算符 ❻ 以及所有成员数据 ❼，务必给成员们提供默认值，以便默认构造函数能够工作。

现在让我们实现这些成员函数，先从构造函数开始。这个函数应当初始化数据成员，并调用 `operator++` 来为范围的第一个元素“预热”（prime）。在 `sdb/src/dwarf.cpp` 中实现它：

```cpp
sdb::range_list::iterator::iterator(
        const compile_unit* cu,
        sdb::span<const std::byte> data,
        file_addr base_address)
    : cu_(cu), data_(data)
    , base_address_(base_address)
    , pos_(data.begin()) {
    ++(*this);
}
```

我们初始化成员，然后用 `++(*this)` 调用 `operator++`。

`operator++` 函数才是实际解析工作发生的地方。回想一下，每个表项都由两个 64 位整数组成，而我们要处理三种类型的表项：普通表项、基址表项（它的第一个整数是所有位都被置 1 的整数），以及列表结束指示符（两个整数都为 0）。下面是代码：

```cpp
sdb::range_list::iterator&
sdb::range_list::iterator::operator++() {
    auto elf = cu_->dwarf_info()->elf_file();
    constexpr auto base_address_flag = ~static_cast<std::uint64_t>(0);

 ❶ cursor cur({ pos_, data_.end() });
    while (true) {
        current_.low = file_addr{ *elf, cur.u64() };
        current_.high = file_addr { *elf, cur.u64() };

        ❷ if (current_.low.addr() == base_address_flag) {
              base_address_ = current_.high;
          }
        ❸ else if (current_.low.addr() == 0 and current_.high.addr() == 0) {
              pos_ = nullptr;
              break;
          }
        ❹ else {
              pos_ = cur.position();
              current_.low += base_address_.addr();
              current_.high += base_address_.addr();
              break;
          }
    }

    return *this;
}
```

我们先取出指向这个范围列表所属 ELF 文件的指针，并计算出用来指示基址表项的那个标志。这个标志是一个所有位都被置 1 的 64 位整数，我们可以拿一个所有位都为 0 的整数，再用取反（~）运算符来得到它。然后我们初始化一个游标来读取这些整数 ❶。

在设置代码之后，我们在一个循环里解析这个列表，不断地读成对的整数。如果这一对中的第一个是我们之前算出的基址表项标志 ❷，我们就把基址设为第二个整数的值。如果两个整数都是 0，那我们遇到的是一个列表结束指示符 ❸，于是我们把 `pos_` 设为 `nullptr` 以表示迭代已经完成，并跳出循环。否则，这个表项就是普通的 ❹，于是我们保存游标的当前位置，把当前地址加上基址以算出这个表项的正确取值，并跳出循环。

现在我们可以借助前递增运算符来实现后递增运算符：

```cpp
sdb::range_list::iterator
sdb::range_list::iterator::operator++(int) {
    auto tmp = *this;
    ++(*this);
    return tmp;
}
```

这个运算符与我们为子迭代器所写的那个类似，只是它用的是另一种迭代器类型。

解析器写好后，我们就可以实现 `sdb::attr::as_range_list`，把一个属性解析成一个 `sdb::range_list`。首先，在 `sdb/include/libsdb/dwarf.hpp` 中声明它：

```cpp
namespace sdb {
    class attr {
    public:
        --snip--
        range_list as_range_list() const;
        --snip--
    };
}
```

然后，在 `sdb/src/dwarf.cpp` 中定义它：

```cpp
sdb::range_list sdb::attr::as_range_list() const {
 ❶ auto section = cu_->dwarf_info()->elf_file()->get_section_contents(
       ".debug_ranges");
 ❷ auto offset = as_section_offset();
 ❸ span<const std::byte> data(section.begin() + offset, section.end());

    auto root = cu_->root();
 ❹ file_addr base_address = root.contains(DW_AT_low_pc)
        ? root[DW_AT_low_pc].as_address()
        : file_addr{};

    return { cu_, data, base_address };
}
```

DWARF 把范围列表属性编码成指向 `.debug_ranges` 节的偏移。我们从 ELF 文件里取出那个节的内容 ❶，然后解析当前属性位置处存放的偏移 ❷。有了这两个元素，我们就算出了范围列表可能的数据范围 ❸，它可能会一直延伸到 `.debug_ranges` 节的末尾。

`sdb::range_list` 需要的最后一条信息，是初始的基址（如果有的话）。回想一下，如果存在，我们可以在这个值位于 `DW_AT_low_pc` 属性中。因此，如果根编译单元 DIE 中存在 `DW_AT_low_pc` 属性，我们就用它；否则，我们就用一个空地址 ❹。最后，我们返回一个用刚才算好的数据构造出来的 `sdb::range_list`。

为了完成 `sdb::range_list`，我们需要实现 `begin`、`end` 和 `contains`：

```cpp
sdb::range_list::iterator
sdb::range_list::begin() const {
    return { cu_, data_, base_address_ };
}

sdb::range_list::iterator
sdb::range_list::end() const {
    return {};
}

bool sdb::range_list::contains(file_addr address) const {
    return std::any_of(begin(), end(),
        [=](auto& e) { return e.contains(address); });
}
```

`begin` 函数用所存的数据范围和基址构造迭代器，而 `end` 则构造一个空迭代器。`contains` 函数用 `std::any_of` 算法来检查列表中是否有任一表项包含了给定地址。

既然我们支持了范围列表，我们就可以给 `sdb::die` 加一个辅助函数来检查所包含的文件地址，然后扩展 `sdb::die::low_pc()` 和 `sdb::die::high_pc()`，让它们也能处理范围列表。

#### 检查偏移并支持范围列表

我们将给 `sdb::die` 加一个成员函数 `contains_address`，用来检查给定的文件地址是否落在该 DIE 的各个范围之中。这个功能将使我们能够找出包含某个给定程序计数器值的函数。我们还会给 `low_pc` 和 `high_pc` 加上对范围列表的支持，这在设置函数断点以及处理某些编译器优化时会特别有用。

在 `sdb/include/libsdb/dwarf.hpp` 中声明 `contains_address`：

```cpp
namespace sdb {
    class die {
    public:
        --snip--
        bool contains_address(file_addr address) const;
        --snip--
    };
}
```

在 `sdb/src/dwarf.cpp` 中实现这个函数：

```cpp
bool sdb::die::contains_address(file_addr address) const {
    if (address.elf_file() != this->cu_->dwarf_info()->elf_file()) {
        return false;
    }

    if (contains(DW_AT_ranges)) {
        return (*this)[DW_AT_ranges].as_range_list().contains(address);
    }
    else if (contains(DW_AT_low_pc)) {
        return low_pc() <= address and high_pc() > address;
    }
    return false;
}
```

首先，我们确保给定地址所属的 ELF 文件，与这个 DIE 所属的 ELF 文件是同一个。然后我们检查这个 DIE 是否含有 `DW_AT_ranges` 属性。如果有，我们就返回一个指示，说明范围列表是否包含了给定地址。如果相反，这个 DIE 含有 `DW_AT_low_pc` 属性，我们就返回一个指示，说明给定地址是否落在那个属性与高 PC 属性之间。

遵循类似的模式，像下面这样扩展 `low_pc`：

```cpp
sdb::file_addr sdb::die::low_pc() const {
    if (contains(DW_AT_ranges)) {
        auto first_entry = (*this)[DW_AT_ranges].as_range_list().begin();
        return first_entry->low;
    }
    else if (contains(DW_AT_low_pc)) {
        return (*this)[DW_AT_low_pc].as_address();
    }
    error::send("DIE does not have low PC");
}
```

如果这个 DIE 含有 `DW_AT_ranges` 属性，我们就返回第一个范围的低地址，因为地址范围是始终按地址升序排列的。如果它含有 `DW_AT_low_pc` 属性，我们就继续把它的值解释为一个地址。否则，我们就抛出一个异常。对 `high_pc` 做类似的修改：

```cpp
sdb::file_addr sdb::die::high_pc() const {
    if (contains(DW_AT_ranges)) {
        auto ranges = (*this)[DW_AT_ranges].as_range_list();
        auto it = ranges.begin();
        while (std::next(it) != ranges.end()) ++it;
        return it->high;
    }
    else if (contains(DW_AT_high_pc)) {
        auto attr = (*this)[DW_AT_high_pc];
        file_addr addr;
        if (attr.form() == DW_FORM_addr) {
            return attr.as_address();
        }
        else {
            return low_pc() + attr.as_int();
        }
    }
    error::send("DIE does not have high PC");
}
```

如果我们遇到一个 `DW_AT_ranges` 属性，我们就取最高那对地址的高地址。为此，我们取得指向第一个范围的迭代器，把它递增到指向末尾迭代器之前的元素（也就是列表的最后一个元素），然后返回那一对的高范围。如果我们遇到一个 `DW_AT_high_pc` 属性，我们就和从前一样处理，把这个属性解释成一个地址或者一个相对于低程序计数器的偏移。否则，我们就抛出一个异常。

`sdb::die` 类型现在拥有了一整套工具，让与其信息的交互变得更快、更容易。我们再来给主 `dwarf` 类型加上一些查找工具。

### 扩充 dwarf 类型

某些调试器操作将需要一次性查询所有可用的 DWARF 信息。例如，要在某个函数名上设置断点，或者找出与当前正在执行的代码相对应的函数 DIE，调试器可能需要检查它能访问到的所有函数 DIE。当可用的调试信息量很大时，这些操作会变得昂贵得让人望而却步；调试器可能得解析每一个 DIE 才能找到它想要的。

为了让这些操作变得可行，我们将给 `sdb::dwarf` 加一个索引（index）函数，以及一些用来与索引交互的查询函数。这个索引会记录 dwarf 对象中所有函数 DIE 的文件地址，并把函数名映射到它们。在 `sdb/include/libsdb/dwarf.hpp` 中加入以下函数：

```cpp
namespace sdb {
    class dwarf {
    public:
        --snip--
        const compile_unit* compile_unit_containing_address(
            file_addr address) const;
        std::optional<die> function_containing_address(
            file_addr address) const;

        std::vector<die> find_functions(std::string name) const;
        --snip--
    }
}
```

我们加了三个函数：两个用于取回某个给定文件地址所属的编译单元或函数，一个用于取回与给定名字匹配的函数 DIE。接下来，我们将为索引行为加上私有的成员：

```cpp
#include <string>

namespace sdb {
    class dwarf {
        --snip--

    private:
        --snip--
        void index() const;
        void index_die(const die& current) const;
        --snip--
        struct index_entry {
             const compile_unit* cu;
             const std::byte* pos;
        };
        mutable std::unordered_multimap<std::string, index_entry>
        function_index_;
    };
}
```

我们加了两个私有成员函数：一个用于为 dwarf 对象里的整组 DIE 建立索引，一个用于为单个 DIE 建立索引。索引表项由一个指向该函数所属编译单元的指针（因为在日后解析这个 DIE 时我们会需要这些信息），以及一个指向 DIE 开头的指针组成。`function_index_` 成员把函数名映射到索引表项。因为多个函数可以共享同一个名字，所以我们把这个成员做成 multimap 而不是一对一的 map。我们还把它标为 `mutable`，以便 `const` 成员函数也能修改它。C++ 里的 `mutable` 关键字正好允许我们这样做：实现那些不影响类型逻辑状态的缓存，从而加速某些操作。

我们先在 `sdb/src/dwarf.cpp` 中实现这两个函数，从 `compile_unit_containing_address` 开始：

```cpp
const sdb::compile_unit*
sdb::dwarf::compile_unit_containing_address(file_addr address) const {
    for (auto& cu : compile_units_) {
        if (cu->root().contains_address(address)) {
            return cu.get();
        }
    }
    return nullptr;
}
```

我们遍历这个 `sdb::dwarf` 对象的编译单元。如果找到一个其根 DIE 包含了给定地址的，我们就返回一个指向它的指针。如果没找到，我们就返回空指针。务必把循环变量声明为引用，这样 `return cu.get();` 才不会返回一个悬空指针（dangling pointer）。接下来我们实现 `function_containing_address`：

```cpp
std::optional<sdb::die>
sdb::dwarf::function_containing_address(file_addr address) const {
    index();
    for (auto& [name, entry] : function_index_) {
        cursor cur({ entry.pos, entry.cu->data().end() });
        auto d = parse_die(*entry.cu, cur);
        if (d.contains_address(address) and
             d.abbrev_entry()->tag == DW_TAG_subprogram) {
             return d;
        }
    }
    return std::nullopt;
}
```

我们先对 DWARF 信息建立索引，以确保我们填充了 `function_index_`。（在 `index` 的实现里，我们会只给 DWARF 信息建立一次索引。）然后我们遍历函数索引里的所有表项，在相关位置解析 DIE，并判断这个 DIE 是否包含了给定地址、并且是一个普通的函数。如果那个 DIE 确实包含了该地址，我们就返回它。如果在索引里没找到相关的表项，我们就返回 `std::nullopt`。例如，当那个地址处的代码属于别的某个共享库时，就可能发生这种情况。

现在我们可以实现最后一个面向用户的函数 `find_functions`：

```cpp
std::vector<sdb::die> sdb::dwarf::find_functions(std::string name) const {
    index();

    std::vector<die> found;

       auto [begin, end] = function_index_.equal_range(name);
       std::transform(begin, end, std::back_inserter(found), [](auto& pair) {
           auto [name, entry] = pair;
           cursor cur({ entry.pos, entry.cu->data().end() });
           return parse_die(*entry.cu, cur);
       });
       return found;
}
```

同样地，我们先对 DWARF 信息建立索引。我们将返回一个包含了与给定名字匹配的 DIE 的 vector，所以先声明一个空 vector。C++ 里 multimap 的接口与一对一 map 的接口有点不同：我们不是用 `.at` 或 `operator[]`，而是用 `.equal_range` 来取回一对迭代器，它们对应着匹配给定键的表项范围。然后我们用 `std::transform` 对这个范围内的每个元素调用一个 lambda，并把结果压入 `found` vector。`std::unordered_multimap` 解引用出来的迭代器指向键值对，所以 lambda 一开始就从这个对里取出函数名和索引表项。然后它用索引表项里的数据构造一个游标，并返回一个解析好的 DIE。最后，我们返回刚才解析好的那个 DIE 的 vector。

公开成员实现好之后，我们就可以着手最顶层的 `index` 函数了：

```cpp
void sdb::dwarf::index() const {
    if (!function_index_.empty()) return;
    for (auto& cu : compile_units_) {
        index_die(cu->root());
    }
}
```

在这里，我们靠检查索引是否已经填充好，来守护索引行为。如果已经填充，我们就立即返回。这个检查保证了我们只给 DWARF 信息建立一次索引。然后我们遍历所有的编译单元，并为它们的根 DIE 建立索引。`index_die` 函数会递归地为这个 DIE 的所有子节点建立索引。

不过，为一个 DIE 建立索引需要取回那个 DIE 的名字，而这可能比仅仅读取 `DW_AT_name` 属性要稍复杂一点。我们来写一个函数处理这种复杂性。

#### 取回 DIE 的名字

大多数函数 DIE 都把函数的名字编码成一个 `DW_AT_name` 属性，但有两类特殊的函数会间接地编码名字。表示离线条目定义（out-of-line definition，例如，当我们在头文件里声明一个成员函数、而在源文件里定义它时就会发生）的 DIE，含有一个 `DW_AT_specification` 属性，它指向表示原始声明的那个 DIE。此外，内联函数（即其函数体被编译器复制粘贴进另一个函数体里的函数）含有一个 `DW_AT_abstract_origin` 属性，它指向表示那个被复制函数的 DIE。

我们可以用已经加到 `sdb::die` 类型上的现有支持，轻松地处理这些情况。在 `sdb/include/libsdb/dwarf.hpp` 中声明一个 `sdb::die::name` 函数：

```cpp
namespace sdb {
    class die {
    public:
        --snip--
        std::optional<std::string_view> name() const;
        --snip--
    };
}
```

这个函数返回这个 DIE 的名字（如果有的话）。在 `sdb/src/dwarf.cpp` 中实现它：

```cpp
std::optional<std::string_view> sdb::die::name() const {
    if (contains(DW_AT_name)) {
        return (*this)[DW_AT_name].as_string();
    }
    if (contains(DW_AT_specification)) {
        return (*this)[DW_AT_specification].as_reference().name();
    }
    if (contains(DW_AT_abstract_origin)) {
        return (*this)[DW_AT_abstract_origin].as_reference().name();
    }
    return std::nullopt;
}
```

如果这个 DIE 有 `DW_AT_name` 属性，我们就把它作为字符串返回。如果它有 `DW_AT_specification` 或 `DW_AT_abstract_origin` 属性，我们就把那个属性解析成指向另一个 DIE 的引用，然后在它上面调用 `.name`。我们调用的是 `.name` 而不是直接取结果的 `DW_AT_name` 属性，是为了应对引用链的情况（例如，被内联了的离线条目定义）。如果这些属性都不存在，我们就返回 `std::nullopt`。现在我们可以实现 DIE 索引了。

#### 为 DIE 建立索引

`sdb::dwarf::index_die` 函数应当：只要给定的 DIE 有地址范围数据，就把它加入函数索引，然后递归地为它所有的子节点建立索引。我们在 `sdb/src/dwarf.cpp` 中实现它：

```cpp
void sdb::dwarf::index_die(const die& current) const {
    bool has_range = current.contains(DW_AT_low_pc) or current.contains(DW_AT_ranges);
    bool is_function = current.abbrev_entry()->tag == DW_TAG_subprogram or
        current.abbrev_entry()->tag == DW_TAG_inlined_subroutine;
    if (has_range and is_function) {
        if (auto name = current.name(); name) {
            index_entry entry{ current.cu(), current.position() };
            function_index_.emplace(*name, entry);
      }
  }
  for (auto child : current.children()) {
      index_die(child);
  }
}
```

一个 DIE 如果含有 `DW_AT_low_pc` 或 `DW_AT_ranges` 属性，那它就有地址范围。DWARF 用 `DW_TAG_subprogram` 标签来规定函数，如果 DIE 表示的是一个其函数体被编译器从别处复制过来的函数，则用 `DW_TAG_inlined_subroutine` 标签。如果一个 DIE 既有地址范围、又表示一个函数，我们就试着获取它的名字。如果它有名字，我们就为这个 DIE 创建一个索引表项，并把它加入索引。无论这个 DIE 是不是函数、有没有地址信息，我们都会递归地为它的子节点建立索引。

我们已经完成了 DIE 解析的实现。虽然这花了相当多的工作，但你应该已经学到了不少关于 DWARF 格式如何表示程序的知识。在测试这个新的调试器功能之前，我们先把解析器挂接到 `sdb::elf` 上。在 `sdb/include/libsdb/elf.hpp` 中加一个 `sdb::dwarf` 成员：

```cpp
namespace sdb {
    class dwarf;
    class elf {
    public:
        --snip--
        dwarf& get_dwarf() { return *dwarf_; }
        const dwarf& get_dwarf() const { return *dwarf_; }

    private:
        --snip--
        std::unique_ptr<dwarf> dwarf_;
    };
}
```

这个新成员持有一个指向 dwarf 对象的 unique 指针。我们还加了取回它的成员函数。在 `sdb/src/elf.cpp` 的构造函数末尾初始化这个成员：

```cpp
#include <libsdb/dwarf.hpp>

sdb::elf::elf(const std::filesystem::path& path) {
    --snip--
    dwarf_ = std::make_unique<dwarf>(*this);
}
```

现在我们来测试 DWARF 解析器。

### 测试解析器

穷尽地测试 DWARF 解析器是一项大工程，而且我们并不打算在这一节里达成这个目标。相反，我们将专注于写一小套测试，让你在改动代码库时能获得一份安全感。

在我们开始写测试之前，必须确保我们的编译器输出了 DWARF 4 信息。为此，在 `sdb/test/targets/CMakeLists.txt` 中，给 C++ 测试目标加上 `-gdwarf-4` 编译器标志：

```cmake
function(add_test_cpp_target name)
    --snip--
    target_compile_options(${name} PRIVATE -g -O0 -pie -gdwarf-4)
    --snip--
endfunction()
```

现在我们先从一个简单的测试开始，确保我们能够遍历编译单元并读取它们的元数据。我们来解析 `hello_sdb` 测试程序的 DWARF，并确保我们读到的编译单元信息表明它是用 C++ 写的。在 `sdb/test/tests.cpp` 中加入以下内容：

```cpp
#include <libsdb/dwarf.hpp>

TEST_CASE("Correct DWARF language", "[dwarf]") {
    auto path = "targets/hello_sdb";
    sdb::elf elf(path);
    auto& compile_units = elf.get_dwarf().compile_units();
    REQUIRE(compile_units.size() == 1);

    auto& cu = compile_units[0];
    auto lang = cu->root()[DW_AT_language].as_int();
    REQUIRE(lang == DW_LANG_C_plus_plus);
}
```

我们为这个程序创建一个 `sdb::elf` 对象，并为这个 ELF 文件创建一个 `sdb::dwarf` 对象。应当只有一个编译单元，所以我们要求必须如此。然后我们把根编译单元 DIE 的 `DW_AT_language` 属性解释为整数，并确保这个值对应于 C++。

接下来，我们要确保遍历 DIE 能产生出那些缩写码非零的 DIE。这个测试同时覆盖了 DIE 解析代码和缩写解析代码：

```cpp
TEST_CASE("Iterate DWARF", "[dwarf]") {
    auto path = "targets/hello_sdb";
    sdb::elf elf(path);
    auto& compile_units = elf.get_dwarf().compile_units();
    REQUIRE(compile_units.size() == 1);

    auto& cu = compile_units[0];
    std::size_t count = 0;

    for (auto& d : cu->root().children()) {
        auto a = d.abbrev_entry();
        REQUIRE(a->code != 0);
        ++count;
    }
    REQUIRE(count > 0);
}
```

我们还应该测试拥有多个编译单元的程序。我们来写一个带两个编译单元的小程序，并检查我们的解析器能否找到 `main` 函数的 DIE。创建一个 `sdb/test/targets/multi_cu_main.cpp` 文件，内容如下：

```cpp
void do_something();

int main() {
    do_something();
}
```

同时创建一个 `sdb/test/targets/multi_cu_other.cpp` 文件，用来定义 `do_something` 函数：

```cpp
void do_something() {
    // Surprise! It's nothing.
}
```

修改 `sdb/test/targets/CMakeLists.txt` 文件来构建这个目标。`add_test_cpp_target` 函数不支持多个源文件，所以我们将手动指定编译选项：

```cmake
--snip--
add_executable(multi_cu multi_cu_main.cpp multi_cu_other.cpp)
target_compile_options(multi_cu PRIVATE -g -O0 -pie -gdwarf-4)
add_dependencies(tests multi_cu)
```

现在，在 `sdb/test/tests.cpp` 里写一个测试，找出这个程序的 `main` 函数 DIE：

```cpp
TEST_CASE("Find main", "[dwarf]") {
    auto path = "targets/multi_cu";
    sdb::elf elf(path);
    sdb::dwarf dwarf(elf);

    bool found = false;
    for (auto& cu : dwarf.compile_units()) {
        for (auto& die : cu->root().children()) {
            if (die.abbrev_entry()->tag == DW_TAG_subprogram
                 and die.contains(DW_AT_name)) {
                auto name = die[DW_AT_name].as_string();

                if (name == "main") {
                    found = true;
                }
            }
    }
}
    REQUIRE(found);
}
```

我们解析这个程序的 DWARF 信息，然后遍历编译单元以及根编译单元 DIE 的子节点。如果我们找到一个表示函数（`DW_TAG_subprogram`）并且含有内容为 `main` 的 `DW_AT_name` 属性的 DIE，那我们就找到了想要的东西。在测试的末尾，我们加一条 `REQUIRE` 语句，确保我们找到了正确的 DIE。

我们还应该测试范围列表。我们将手动创建一些范围列表数据，并确保解释器能正确地破译它。我们先解析 DWARF 信息，以便有一个可以传给范围列表构造函数的编译单元。我们其实不会用到这个编译单元，但 `sdb::range_list` 需要它：

```cpp
TEST_CASE("Range list", "[dwarf]") {
    auto path = "targets/hello_sdb";
    sdb::elf elf(path);
    sdb::dwarf dwarf(elf);
    auto& cu = dwarf.compile_units()[0];
```

创建一个范围列表，它由：一个普通表项、一个基址选择子、另一个普通表项，以及一个列表结束指示符组成：

```cpp
    --snip--
    std::vector<std::uint64_t> range_data {
        0x12341234, 0x12341236,
        ~0ULL, 0x32,
        0x12341234, 0x12341236,
        0x0, 0x0
    };
```

把这个列表数据的指针强制转换成 `std::byte*`，并用它创建一个 `sdb::range_list`：

```cpp
    --snip--
    auto bytes = reinterpret_cast<std::byte*>(range_data.data());
    sdb::range_list list(cu.get(),
        { bytes, bytes + range_data.size() }, file_addr{});
```

第一个表项的低地址应为 `0x12341234`，高地址应为 `0x12341236`。这意味着它应当包含 `0x12341234` 和 `0x12341235`，但不包含 `0x12341236`。我们来测试所有这些条件：

```cpp
        --snip--
        auto it = list.begin();
        auto e1 = *it;
        REQUIRE(e1.low.addr() == 0x12341234);
        REQUIRE(e1.high.addr() == 0x12341236);
        REQUIRE(e1.contains(file_addr{ elf, 0x12341234 }));
        REQUIRE(e1.contains(file_addr{ elf, 0x12341235 }));
        REQUIRE(!e1.contains(file_addr{ elf, 0x12341236 }));
```

我们对第二个普通表项做同样的事情。这个表项里的值与第一个相同，但因为有了 `0x32` 这个基址选择子，它们应当被偏移 `0x32`：

```cpp
        --snip--
        ++it;
        auto e2 = *it;
        REQUIRE(e2.low.addr() == 0x12341266);
        REQUIRE(e2.high.addr() == 0x12341268);
        REQUIRE(e2.contains(file_addr{ elf, 0x12341266 }));
        REQUIRE(e2.contains(file_addr{ elf, 0x12341267 }));
        REQUIRE(!e2.contains(file_addr{ elf, 0x12341268 }));
```

最后，我们可以确保再次推进迭代器会抵达列表末尾，并且 `range_list::contains` 函数能正常工作：

```cpp
        --snip--
        ++it;
        REQUIRE(it == list.end());

        REQUIRE(list.contains(file_addr{ elf, 0x12341234 }));
        REQUIRE(list.contains(file_addr{ elf, 0x12341235 }));
        REQUIRE(!list.contains(file_addr{ elf, 0x12341236 }));
        REQUIRE(list.contains(file_addr{ elf, 0x12341266 }));
        REQUIRE(list.contains(file_addr{ elf, 0x12341267 }));
        REQUIRE(!list.contains(file_addr{ elf, 0x12341268 }));
    }
```

我们已经写出了一小套、但足够好的最小测试。如果你愿意，尽可以自己去扩充它，但与此同时，请确保所有这些测试都能通过。

### 小结

在本章中，你学习了 DWARF 格式编码的信息，以及该如何解码它。接着你编写了一个解析编译单元头、缩写表项、DIE 以及范围列表的解析器。在下一章中，你将学习 DWARF 行表（line table）格式，并为它实现一个解析器。

### 自测题

1. DIE 代表什么？
2. DWARF 格式的新版本与旧版本之间是否向后兼容？
3. DWARF 信息的主要部分位于哪个 ELF 节中？
4. 缩写表项的作用是什么？
5. LEB128 格式的作用是什么？
6. 范围列表中能找到哪三种表项？

（答案见附录）


## 第 13 章　行表

> 本章对应原书第 341–370 页。

> 穿越空间的连缀，
> 在梦中构想，
> 而后又被遗忘，
> 唯余那一点感受。

有些调试器的概念初看十分复杂，到头来却很简单。以从另一个进程读取通用寄存器为例，你只需调用 `ptrace` 就能做到。另一些概念看似简单，实则复杂，比如处理 DWARF 行表（line table），它让你能够把机器码指令与源代码行对应起来。

你也许会以为，行表是直白的、二进制编码的矩阵，可以轻松读入内存。遗憾的是，DWARF 使用了一种专为表达行表而设计的领域特定语言（domain-specific language），因此要读取它们，你必须编写一个解释器。本章中，我们就来做这件事。这个解释器将为我们下一章实现源代码级断点提供必要的支持。

### 行表的内容

你也许会好奇，DWARF 为什么要把行到行的映射定义成一种领域特定语言。毕竟，行表所编码的信息相当直白。下面是一段行表的开头，由 `dwarfdump` 以文本格式呈现：

```text
0x0003386c [   64, 5] NS uri: "/usr/include/c++/11/bits/exception.h"
0x00033878 [   64,34] NS
0x00033886 [   64,36] NS
```

第一列是这一映射所对应的机器指令的地址。方括号之间是源代码对应的行号与列号。NS 标记表示这个条目代表源代码中一条新语句的开始，uri 标记则定义了这段代码所属的文件。

被编码的信息本身并不算复杂。问题在于行表会变得非常庞大。例如，如果你把 sdb 行表的文本表示 dump 出来，会发现它稍大于 2MB。在 Clang 的调试构建中，行表高达 640MB。这个尺寸大得 impractical（不切实际），所以 DWARF 把表压缩成一段针对此目的专门设计的、二进制编码的程序。

DWARF 规范中对这个程序的定义由两大部分组成：一部分描述程序运行所依赖的抽象机（abstract machine），这部分我们必须在我们自己的解析器里建模；另一部分描述这门语言及其编码，我们必须通过解释它来操纵抽象机，并由此生成行表的行。

### 解释行表程序

本章中，我们会把行表程序（line number program）的定义拆成更小的片段，边实现边讲解，先从程序头（program header）开始。

#### 行表程序头

与编译单元（compile unit）一样，行表程序以一个头开始，头里包含关于这张表的元数据。这个头让生产者能够编码关于该表的高层信息，比如它的尺寸和版本，并能调整表的编码方式，以便把内存占用降到最低。行表程序头由 12 个字段组成：

| 字段 | 类型 | 说明 |
|---|---|---|
| `unit_length` | uint32_t | 此编译单元的行号信息的字节大小，不包含 `unit_length` 字段本身。 |
| `version` | uint16_t | 行号信息的版本。对于 DWARF 4，此值为 4。 |
| `header_length` | uint32_t | 从 `header_length` 字段末尾到行表程序开始之间的字节数。 |
| `minimum_instruction_length` | uint8_t | 最小机器指令的字节大小。在 x64 上，此值为 1。 |
| `maximum_operations_per_instruction` | uint8_t | 一条指令中可编码的最大操作数。对于非超长指令字（VLIW）架构，此值恒为 1。x64 不是 VLIW 架构，因此该字段恒为 1。 |
| `default_is_stmt` | uint8_t | 矩阵中的行是否默认被解释为源代码语句的开始。这能让生产者在大多数机器指令都按与源代码语句相同的顺序排列时节省空间，对于未优化的代码这通常成立。 |
| `line_base` | int8_t | 特殊操作码（special opcode）可以给行寄存器增加的最小值。稍后你会了解特殊操作码。 |
| `line_range` | uint8_t | 特殊操作码可以给行寄存器增加的值的范围。 |
| `opcode_base` | uint8_t | 分配给第一个特殊操作码的数字。 |
| `standard_opcode_lengths` | 一组 uint8_t 值构成的数组 | 每个标准操作码（standard opcode）所带操作数的个数。数组的第一个元素对应第一个标准操作码，第二个元素对应第二个，依此类推。这个字段让生产者能够把任何额外使用的标准操作码告知消费者。 |
| `include_directories` | 一串以 null 结尾的字符串 | 搜索被包含文件时所用的路径。每个条目要么是一个绝对路径，要么是一个相对于编译目录（由根编译单元 DIE 上的 `DW_AT_comp_dir` 属性指定）的路径。序列以一个单独的 null 字节结束。 |
| `file_names` | 一串文件条目 | 本次编译涉及到的源文件。每个条目包含：一个以 null 结尾的字符串，表示文件名，可以是绝对路径、相对于编译目录的路径，或相对于 `include_directories` 字段中某个目录的路径；一个 ULEB128，表示此路径所相对的目录（如果是相对路径的话；值为 0 表示路径位于编译目录中，大于 0 的值表示 `include_directories` 字段中的一个索引，其条目从 1 开始编号）；一个 ULEB128，表示文件的最后修改时间；以及一个 ULEB128，表示文件的字节大小。一个单独的 null 字节结束条目序列。 |

我们先添加一个类型来存储这些信息，并用于表示整张行表。我们把它命名为 `sdb::line_table`。先在 `sdb/include/libsdb/dwarf.hpp` 中、在 `sdb::die` 和 `sdb::compile_unit` 的定义之前，填入数据成员：

```cpp
#include <filesystem>

namespace sdb {
    class line_table {
    public:
     ❶ struct file {
            std::filesystem::path path;
            std::uint64_t modification_time;
            std::uint64_t file_length;
        };

    private:
     ❷ sdb::span<const std::byte> data_;
        const compile_unit* cu_;
        bool default_is_stmt_;
        std::int8_t line_base_;
        std::uint8_t line_range_;
        std::uint8_t opcode_base_;
        std::vector<std::filesystem::path> include_directories_;
     ❸ mutable std::vector<file> file_names_;
    };
}
```

我们定义了一个嵌套类型 `sdb::line_table::file`，用来表示文件条目 ❶。对于数据成员，我们需要一个数据区间（用于读取表）和一个指回编译单元的指针（用于取回编译目录之类的元素）❷。我们只存储行表程序头 12 个字段中的一部分；由于我们把自己限定在 x64 和 DWARF 4，并且不处理 DWARF 扩展，所以可以假定 `version`、`header_length`、`opcode_base`、`minimum_instruction_length`、`maximum_operations_per_instruction` 和 `standard_opcode_lengths` 这些字段都是固定的。我们也不需要存储 `unit_length`，因为 `data_` 成员会记录行表的末尾。

你也许会注意到，我们对 `file_names_` 成员 ❸ 做了一件有点别扭的事。我们希望库的使用者能够拿到一个 `const sdb::line_table&`，并遍历它的条目。然而，行表程序的指令（`DW_LNE_define_file`）会向 `file_names` 字段添加条目，作为编码本次编译所用文件集合的另一种方式。为了避免强迫调试器库的很大一部分代码去掉 const 限定符，我们给 `file_names_` 成员标上了 `mutable`，这使得即使在 `line_table` 被标记为 const 时，它也能被修改。这算是个小小的 hack，但就我们的目的而言，这是一个值得做的权衡。

接下来编写构造函数，以及用于取回编译单元和文件名的 getter。这个构造函数有点长、有点枯燥，但它不会自己写完。请务必把它定义在 `file` 类型的定义之后：

```cpp
namespace sdb {
    class line_table {
    public:
        --snip--

        line_table(sdb::span<const std::byte> data,
            const compile_unit* cu,
            bool default_is_stmt, std::int8_t line_base,
            std::uint8_t line_range, std::uint8_t opcode_base,
            std::vector<std::filesystem::path> include_directories,
            std::vector<file> file_names)
            : data_(data), cu_(cu)
            , default_is_stmt_(default_is_stmt)
            , line_base_(line_base)
            , line_range_(line_range)
            , opcode_base_(opcode_base)
            , include_directories_(std::move(include_directories))
            , file_names_(std::move(file_names))
        {}

        const compile_unit& cu() const { return *cu_; }
        const std::vector<file>& file_names() const { return file_names_; }
        --snip--
    };
}
```

构造函数只是用给定的实参填满各个成员。`sdb::line_table` 的值应当是唯一的，因此我们会禁用它们的拷贝行为：

```cpp
namespace sdb {
    class line_table {
    public:
        line_table(const line_table&) = delete;
        line_table& operator=(const line_table&) = delete;
        --snip--
    };
}
```

有了这个类，我们就可以给 `sdb::compile_unit` 添加一个字段来持有行表：

```cpp
namespace sdb {
    class compile_unit {
    public:
        --snip--
        const line_table& lines() const { return *line_table_; }

    private:
        --snip--
        std::unique_ptr<line_table> line_table_;
    };
}
```

我们添加了一个 `std::unique_ptr<line_table>` 成员和一个取回行表的函数。我们需要在 `sdb::compile_unit` 的构造函数中初始化 `line_table_` 成员，这将涉及解析行表，因此我们应该把构造函数的定义从头文件移到实现文件里。把当前的构造函数定义改成声明：

```cpp
namespace sdb {
    class compile_unit {
    public:
        compile_unit(dwarf& parent,
            span<const std::byte> data,
            std::size_t abbrev_offset);
        --snip--
    };
}
```

现在把旧的定义移进 `sdb/src/dwarf.cpp`，并添加一个对 `parse_line_table` 函数的调用，这个函数我们很快就会编写：

```cpp
sdb::compile_unit::compile_unit(
    dwarf& parent,
    span<const std::byte> data,
    std::size_t abbrev_offset)
    : parent_(&parent)
    , data_(data)
    , abbrev_offset_(abbrev_offset) {
    line_table_ = parse_line_table(*this);
}
```

构造函数唯一的改动，就是在函数体里调用了 `parse_line_table`，用来填充 `line_table_` 成员。我们现在就来实现这个函数，同样放在 `sdb/src/dwarf.cpp` 中。由于它相当长，我们每次写几行。

行表程序位于目标文件的 `.debug_line` 节中，而根编译单元 DIE 的 `DW_AT_stmt_list` 属性标明了某个给定编译单元所对应的具体行表程序。这个属性给出了一个偏移量，指向 `.debug_line` 节中程序头开始的位置。实现的开始部分就是取回这些信息，并创建一个解析游标（cursor）：

```cpp
namespace {
    std::unique_ptr<sdb::line_table>
    parse_line_table(const sdb::compile_unit& cu) {
        auto section = cu.dwarf_info()->elf_file()->get_section_contents(".debug_line");
        if (!cu.root().contains(DW_AT_stmt_list)) return nullptr;
        auto offset = cu.root()[DW_AT_stmt_list].as_section_offset();
        cursor cur({ section.begin() + offset, section.end() });
```

接下来的两段数据是程序的大小和版本。利用大小，我们可以算出程序的结束位置，稍后会用到它。对于版本，如果不是我们期望的值（4），我们就抛出一个错误：

```cpp
        --snip--
        auto size = cur.u32();
        auto end = cur.position() + size;

        auto version = cur.u16();
        if (version != 4) sdb::error::send("Only DWARF 4 is supported");
```

一些较老版本的 GCC 即便输出 DWARF 4，也会输出 DWARF 3 的行表信息。如果你的版本是这样做的，你可以通过修改刚才写的版本号检查，并在下一段清单中跳过 `maximum_operations_per_instruction` 字段，来支持版本 3。

现在我们可以继续解析各个字段：

```cpp
        --snip--
        (void)cur.u32(); // Header length

        auto minimum_instruction_length = cur.u8();
        if (minimum_instruction_length != 1)
            sdb::error::send("Invalid minimum instruction length");

        auto maximum_operations_per_instruction = cur.u8();
        if (maximum_operations_per_instruction != 1)
            sdb::error::send("Invalid maximum operations per instruction");
```

我们其实并不关心头部长度（header length），所以把它解析出来后便丢弃。强制转换成 `void` 是为了避免编译器告警。对于最小指令长度和每指令最大操作数，我们期望二者都为 1，因此若不是这样就会抛出错误。接着我们再解析四个字段：

```cpp
        --snip--
        auto default_is_stmt = cur.u8();
        auto line_base = cur.s8();
        auto line_range = cur.u8();
        auto opcode_base = cur.u8();
```

解释行表程序时我们需要这些字段，所以先把它们保存下来备用。

接下来是标准操作码长度。我们不会支持 DWARF 扩展，但我们会支持那些决定不全用标准操作码的生产者。行表程序操作码被编码为 uint8_t 值。每个标准操作码都被分配一个从 1 开始递增的编号。DWARF 4 有 12 个标准操作码，我们会在第 356 页的「标准操作码」一节中看到它们。

紧接在标准操作码之后的是 `opcode_base`，即第一个特殊操作码的编号。例如，如果生产者在此行表程序中用上了所有标准操作码，那么 `opcode_base` 就是 13，这是 `opcode_base` 可能取到的最大值。其余的特殊操作码使用从 `opcode_base` 到 255（uint8_t 能表示的最大数字）之间的编号。因此，生产者可以选择不使用其中某些标准操作码，从而降低 `opcode_base`，把更多编码空间让给特殊操作码。如果生产者认为拥有更多特殊操作码能减少编码行表所需的空间，它们就可能做这样的取舍。

为了解析标准操作码长度，我们会读取 `opcode_base - 1` 个值，然后确保这些长度与 DWARF 标准中规定的操作码长度相符（当我们接下来着手解析行表程序本身时，你就会确切知道标准操作码究竟做了什么）：

```cpp
        --snip--
        std::array<std::uint8_t, 12> expected_opcode_lengths {
            0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 0, 1
        };
        for (auto i = 0; i < opcode_base - 1; ++i) {
            if (cur.u8() != expected_opcode_lengths[i]) {
                sdb::error::send("Unexpected opcode length");
            }
        }
```

如果 `opcode_base` 小于 13，说明生产者没有使用全部标准操作码，因此我们不会去检查 `expected_opcode_lengths` 中与之对应的元素。接着我们解析包含目录：

```cpp
        --snip--
        std::vector<std::filesystem::path> include_directories;
        std::filesystem::path compilation_dir (cu.root()[DW_AT_comp_dir].as_string()); ❶
        for (auto dir = cur.string();
            !dir.empty();
            dir = cur.string()) {
            if (dir[0] == '/') { ❷
                include_directories.push_back(std::string(dir));
            }
            else { ❸
                include_directories.push_back(compilation_dir / std::string(dir));
            }
        }
```

回想一下，包含目录既可以是绝对路径，也可以是相对于此编译单元的编译目录的路径。我们通过读取根编译单元 DIE 的 `DW_AT_comp_dir` 属性来取得这个编译目录 ❶。我们循环读取，直到读到一个空字符串（一个单独的 null 字节）。如果目录名以 `/` 开头，那它就是绝对路径，因此原样保存 ❷。否则，我们先把编译目录作为前缀拼到路径之前 ❸。

最后一个字段包含文件名条目。我们可能还需要从 `DW_LNE_define_file` 指令中解析这些条目，因此我们把这项工作抽取成一个 `parse_line_table_file` 函数：

```cpp
        --snip--
        std::vector<sdb::line_table::file> file_names;
        while (*cur.position() != std::byte(0)) {
            file_names.push_back(
                parse_line_table_file(
                    cur, compilation_dir, include_directories));
        }
        cur += 1;
```

我们持续读取文件条目，直到读到一个 null 字节。读完之后，我们把游标前进 1 字节，越过那个 null 字节，使游标抵达行表程序本身的开头。现在我们构造返回值：

```cpp
        --snip--
        sdb::span<const std::byte> data {cur.position(), end};
        return std::make_unique<sdb::line_table>(data, &cu,
            default_is_stmt,
            line_base, line_range, opcode_base,
            std::move(include_directories), std::move(file_names));
    }
}
```

首先，我们构造数据区间（data span）。这个区间将从当前游标位置一直延伸到我们在函数开头保存的行表程序末尾。然后，我们用刚刚解析出的所有数据创建一个 `std::unique_ptr<sdb::line_table>` 并返回它。

我们至此收尾了这个长长的构造函数。在继续之前，先来实现 `parse_line_table_file`。这个函数应当解析文件路径、父目录索引、修改时间和文件长度，然后把任何相对路径转成绝对路径：

```cpp
namespace {
    sdb::line_table::file parse_line_table_file(cursor& cur,
          std::filesystem::path compilation_dir,
          const std::vector<std::filesystem::path>& include_directories) {
        ❶ auto file = cur.string();
         auto dir_index = cur.uleb128();
         auto modification_time = cur.uleb128();
         auto file_length = cur.uleb128();

         std::filesystem::path path = file;
        ❷ if (file[0] != '/') {
          ❸ if (dir_index == 0) {
                 path = compilation_dir / std::string(file);
             }
          ❹ else {
                 path = include_directories[dir_index - 1] / std::string(file);
             }
         }
        ❺ return {path.string(), modification_time, file_length};
    }
}
```

我们先解析条目中的数据 ❶，然后再修正路径。回想一下，如果 `dir_index` 为 0，相对路径就是相对于编译目录的；否则，它们相对于指定索引处的 `include_directories` 条目，且索引从 1 开始。我们首先通过检查路径是否不以斜杠（/）开头来判断它是否是相对路径 ❷，然后分别处理「相对于编译目录」❸ 和「相对于某个包含目录」❹ 这两种特殊情况。在索引 `include_directories` 时，务必从 `dir_index` 减去 1，因为这些索引是从 1 而非 0 开始编号的。最后，我们返回这个条目 ❺。

至此，我们已经成功解析了行表程序头，可以着手研究行表程序运行所依赖的抽象机了。

#### 抽象机

行表的抽象机包含用于存储行表单行所需的存储空间。例如，它包含程序计数器值、源代码行号与列号，以及源文件等字段。规范把这些字段称作寄存器（register），以类比 CPU 的寄存器。行表程序的指令操纵这些寄存器，比如让当前源代码行递增，或是改变该条目所涉及的源文件。把寄存器置入正确的状态可能需要好几条指令，因此寄存器未必始终持有一行完整的信息；要做到这一点，程序须使用某些特定的指令。我们将在下一节看到这样一个指令的例子。

下面是抽象机所存储的寄存器，以及它们的用途和解释过程开始时初始化为的值：

| 寄存器 | 说明 | 初始值 |
|---|---|---|
| `address` | 程序计数器值，标记正在提供映射的机器指令的起始位置。 | 0 |
| `op_index` | VLIW 指令内部操作的索引。对于非 VLIW 架构，此值恒为 0。 | 0 |
| `file` | 存放被映射地址对应代码的源文件；表示为行表程序头 `file_names` 字段的一个索引。 | 1 |
| `line` | 源代码行号。抽象机从 1 开始给行编号，用 0 表示不映射到任何源代码行的指令。 | 1 |
| `column` | 源行内的列号。抽象机从 1 开始给列编号。 | 0 |
| `is_stmt` | 此指令是否标记一条语句的开始，因而成为断点的推荐位置。初始值由行号程序头中的 `default_is_stmt` 字段决定。 | 由 `default_is_stmt` 决定 |
| `basic_block` | 此指令是否标记一个基本块（basic block，即一段没有分支的指令序列）的开始。 | false |
| `end_sequence` | 此条目是否特殊，标记一段指令序列紧后面的那个字节。 | false |
| `prologue_end` | 此指令是否标记函数序言（prologue）的结束，因而应用于函数入口断点。 | false |
| `epilogue_begin` | 此指令是否标记函数尾声（epilogue）的开始，因而应用于函数退出断点。 | false |
| `isa` | 此指令所用的指令集，由所用 ABI 定义。因为我们假定 x64，可以忽略此字段。 | 0 |
| `discriminator` | 一个标识符，用于向性能剖析器提供某条给定指令属于哪个基本块的信息。调试器不需要对这个字段做任何处理。 | 0 |

我们来写一个存储所有这些数据的类型，命名为 `sdb::line_table::entry`。在 `sdb/include/libsdb/dwarf.hpp` 中定义它：

```cpp
namespace sdb {
    class line_table {
    public:
        struct entry;
        --snip--
    };

    struct line_table::entry {
        file_addr address;
        std::uint64_t file_index = 1;
        std::uint64_t line = 1;
        std::uint64_t column = 0;
        bool is_stmt;
        bool basic_block_start = false;
        bool end_sequence = false;
        bool prologue_end = false;
        bool epilogue_begin = false;
        std::uint64_t discriminator = 0;
        file* file_entry = nullptr;
    };
}
```

我们在 `sdb::line_table` 的定义内部声明 `entry` 类型，然后在那个定义之下再定义 `sdb::line_table::entry`，就像之前那样把代码组织得整齐一些，因为这个定义有点长。该类型的成员应当与我前面描述的字段一一对应。我们额外添加了一个 `file_entry` 成员，用来存放指向该条目实际文件数据的指针，因为对使用者来说，这个信息比 `file_index` 成员有用得多。除了 `is_stmt` 和 `address` 之外，其余成员我们都做了初始化。前者我们需要根据行表程序头的 `default_is_stmt` 字段来填入信息，后者我们自动设为 0。

我们再添加一个比较两个条目是否相等的方法：

```cpp
    struct line_table::entry {
        --snip--
        bool operator==(const entry& rhs) const {
            return address == rhs.address and
                file_index == rhs.file_index and
                line == rhs.line and
                column == rhs.column and
                discriminator == rhs.discriminator;
        }
    };
```

我们不需要检查条目的每一个成员；检查 `address`、`file_index`、`line`、`column` 和 `discriminator` 就足够了。在一张结构良好的行表里，不可能出现这些成员相等、而其余成员不等的情况。

与解析 DIE 和范围列表时一样，我们这里也要用一个迭代器类型作为主要的解析引擎。我们往 `sdb::line_table` 里添加一个：

```cpp
namespace sdb {
    class line_table {
    public:
        class iterator;
        iterator begin() const;
        iterator end() const;
        --snip--
    };
}
```

我们在 `sdb::line_table` 的定义中声明迭代器类型。该类型需要以下成员：

- 一个指向它所属的 `sdb::line_table` 的指针
- 一个 `sdb::line_table::entry`，表示它当前所指向的整张矩阵条目
- 一个 `sdb::line_table::entry`，表示抽象机寄存器的当前状态
- 一个位于 `.debug_line` 节内部的字节位置，指向接下来要解析的数据

下面是该类型的定义：

```cpp
namespace sdb {
    class line_table::iterator {
    public:
        using value_type = entry; ❶
        using pointer = const entry*;
        using reference = const entry&;
        using difference_type = std::ptrdiff_t;
        using iterator_category = std::forward_iterator_tag;

        iterator(const line_table* table_); ❷

        iterator() = default; ❸
        iterator(const iterator&) = default;
        iterator& operator=(const iterator&) = default;

        const line_table::entry& operator*() const { return current_; } ❹
        const line_table::entry* operator->() const { return &current_; }

        bool operator==(const iterator& rhs) const { return pos_ == rhs.pos_; } ❺
        bool operator!=(const iterator& rhs) const { return pos_ != rhs.pos_; }

        iterator& operator++(); ❻
        iterator operator++(int);

    private:
        const line_table* table_; ❼
        line_table::entry current_;
        line_table::entry registers_;

        const std::byte* pos_;
    };
}
```

和我们在上一章写的迭代器一样，我们通过类型别名（type alias）来暴露迭代器类型的信息 ❶。我们再次用 `std::ptrdiff_t` 作为 `difference_type` 的默认值，用 `std::forward_iterator_tag` 作为迭代器类别，因为我们定义的是一个多遍（multipass）迭代器。构造函数需要解析逻辑行表矩阵的第一条条目，所以我们现在只是先声明它 ❷。默认构造、拷贝构造和拷贝赋值这些默认操作都能正常工作 ❸。当被解引用时，迭代器应当返回当前的矩阵条目 ❹。我们依据迭代器当前所指的字节位置来定义迭代器的相等性 ❺。我们把解析的主要工作放在 `operator++` 里，所以现在只是先声明它以及后增（post-increment）运算符 ❻。最后，我们声明数据成员 ❼。

我们还得定义几个成员。我们开始在 `sdb/src/dwarf.cpp` 中实现迭代器构造函数：

```cpp
sdb::line_table::iterator::iterator(const sdb::line_table* table)
    : table_(table), pos_(table->data_.begin()) {
    registers_.is_stmt = table->default_is_stmt_;
    ++(*this);
}
```

我们用传入的指针初始化表指针，并把当前位置设为表的起始处。有了表，我们现在就能依据程序头的 `default_is_stmt` 字段来初始化 `registers_.is_stmt` 了。然后我们对迭代器调用递增运算符，以解析矩阵的第一行。

`operator++` 我们将在下一节讨论行表程序本身时实现。眼下，我们可以先实现 `sdb::line_table::begin` 和 `end`：

```cpp
sdb::line_table::iterator
sdb::line_table::begin() const {
    return iterator(this);
}
sdb::line_table::iterator
sdb::line_table::end() const {
    return {};
}
```

这些函数分别调用接受 `sdb::line_table` 指针的迭代器构造函数，以及默认构造函数。现在我们可以着手研究行表程序的指令了。

#### 行表程序的指令

头之后，便是构成行表程序的指令。每条指令都属于以下三类之一：

- **标准操作码（standard opcode）**　一个 uint8_t 操作码，用来命名一个操作，比如 `DW_LNS_advance_line`，用于按给定量推进当前行；或者 `DW_LNS_set_basic_block`，用于把 `basic_block` 寄存器设为 true。一个标准操作码所带操作数的个数和类型，取决于它具体是哪个操作码。例如，`DW_LNS_advance_line` 带一个操作数，表示要推进的行数；而 `DW_LNS_set_basic_block` 不带任何操作数。
- **扩展操作码（extended opcode）**　用于编码更复杂的指令。扩展操作码以一个 null 字节开始，后面跟一个 ULEB128，给出下一条指令的大小。大小之后是一个 uint8_t，提供扩展操作码本身，再往后就是操作数。
- **特殊操作码（special opcode）**　用于在单个操作码内同时推进当前行和地址，并 Emit（发出）一行矩阵行。特殊操作码由一个不带任何操作数的 uint8_t 构成。

为了实现这些指令的解释器，我们先写一份 `operator++` 的骨架，它会推进行表迭代器，然后依次遍历这三类，逐个添加必要的支持。

递增迭代器应当运行行表程序，直到遇到一条会发出新矩阵行的指令。这意味着我们在从 `operator++` 返回之前，可能需要运行任意多条指令。为了处理这一点，我们会写一个 `execute_instruction` 函数，它执行单条行表程序指令，并返回一个指示，表明该指令是否应当发出一行新的矩阵。在 `sdb/include/libsdb/dwarf.hpp` 中，给 `sdb::line_table::iterator` 添加一个私有成员的声明：

```cpp
namespace sdb {
    class line_table::iterator {
        --snip--
    private:
        bool execute_instruction();
        --snip--
    };
}
```

在 `sdb/src/dwarf.cpp` 中依据这个函数实现 `operator++`：

```cpp
sdb::line_table::iterator&
sdb::line_table::iterator::operator++() {
    if (pos_ == table_->data_.end()) {
        pos_ = nullptr;
        return *this;
    }

    bool emitted = false;
    do {
        emitted = execute_instruction();
    } while (!emitted);

    current_.file_entry = &table_->file_names_[current_.file_index-1];
    return *this;
}
```

我们先检查是否已经抵达表的末尾。如果是，就把当前位置设为 `nullptr` 以表示这一事实，然后返回。否则，我们持续执行指令，直到其中某一条发出了新的一行矩阵。到这一步，`current_` 应当已经持有该行的数据。接着我们解析 `file_entry` 成员，依据矩阵行的 `file_index` 成员，把它填充为指向表中 `file_names_` 字段里正确条目的指针。记得从这个索引减去 1，因为文件索引是从 1 而非 0 开始的。最后，我们返回 `*this`，这是 `operator++` 惯用的行为。

正如我们对 DIE 子迭代器和范围列表迭代器所做的那样，我们用前增（pre-increment）运算符来实现后增运算符：

```cpp
sdb::line_table::iterator
sdb::line_table::iterator::operator++(int) {
    auto tmp = *this;
    ++(*this);
    return tmp;
}
```

我们先复制当前迭代器，对 `*this` 执行递增，然后返回那份未被修改的副本。完成了这个解释器的主要结构之后，我们就可以着手实现 `execute_instruction` 了，先从标准操作码开始。

##### 标准操作码

DWARF 4 规定了 12 个标准操作码，每个都有特定的含义。下面列出这些操作码、它们的操作数，以及各自的含义：

| 操作码 | 操作数 | 含义 |
|---|---|---|
| `DW_LNS_copy` | 无 | 用抽象机寄存器的当前值发出一行矩阵行，然后把 `discriminator` 寄存器重置为 0，并把 `basic_block`、`prologue_end`、`epilogue_begin` 三个寄存器重置为 false。 |
| `DW_LNS_advance_pc` | 一个 ULEB128 操作数 | 把操作数加到 `address` 寄存器上。 |
| `DW_LNS_advance_line` | 一个 SLEB128 操作数 | 把操作数加到 `line` 寄存器上。 |
| `DW_LNS_set_file` | 一个 ULEB128 操作数 | 把操作数存入 `file` 寄存器。 |
| `DW_LNS_set_column` | 一个 ULEB128 操作数 | 把操作数存入 `column` 寄存器。 |
| `DW_LNS_negate_stmt` | 无 | 把 `is_stmt` 寄存器设为当前值的取反。 |
| `DW_LNS_set_basic_block` | 无 | 把 `basic_block` 寄存器设为 true。 |
| `DW_LNS_const_add_pc` | 无 | 把 `address` 寄存器前进与特殊操作码 255 相同的量。特殊操作码的工作原理稍后详述，但你可以暂且相信其公式为 (255 - `opcode_base`) / `line_range`。 |
| `DW_LNS_fixed_advance_pc` | 一个 uint16_t 操作数 | 把操作数加到 `address` 寄存器上。这是唯一接受定长操作数的标准操作码。它的存在是为了支持那些不支持 LEB128 编码的汇编器。 |
| `DW_LNS_set_prologue_end` | 无 | 把 `prologue_end` 寄存器设为 true。 |
| `DW_LNS_set_epilogue_begin` | 无 | 把 `epilogue_begin` 寄存器设为 true。 |
| `DW_LNS_set_isa` | 一个 ULEB128 操作数 | 把操作数存入 `isa` 寄存器。 |

`execute_instruction` 函数的实现，多多少少就是把这些操作码直译为一条 `switch` 语句，两端再各加一点簿记工作。函数的结构大致如下：

```cpp
bool sdb::line_table::iterator::execute_instruction() {
    auto elf = table_->cu_->dwarf_info()->elf_file();
    cursor cur({ pos_, table_->data_.end() });
    auto opcode = cur.u8();
    bool emitted = false;

    if (opcode > 0 and opcode < table_->opcode_base_) {
        // Handle standard opcode
    }

    pos_ = cur.position();
    return emitted;
}
```

我们抓取指向本行表所属 ELF 文件的指针，为相关的数据区间创建一个游标，并从当前位置读出操作码。大多数指令不会发出矩阵行，所以我们创建一个名为 `emitted` 的变量，默认设为 false。标准操作码的编号在 1 到 `opcode_base – 1` 之间，因此我们检查这个条件。最后，我们把当前位置更新为游标最终抵达的位置，并返回我们是否发出了矩阵行。

接下来是 `if` 块内部那段庞大的 `switch` 语句：

```cpp
        --snip--
        if (opcode > 0 and opcode < table_->opcode_base_) {
            switch (opcode) {
            case DW_LNS_copy:
                current_ = registers_;
                registers_.basic_block_start = false;
                registers_.prologue_end = false;
                registers_.epilogue_begin = false;
                registers_.discriminator = 0;
            ❶ emitted = true;
                break;
            case DW_LNS_advance_pc:
                registers_.address += cur.uleb128();
                break;
            case DW_LNS_advance_line:
                registers_.line += cur.sleb128();
                break;
            case DW_LNS_set_file:
                registers_.file_index = cur.uleb128();
                break;
            case DW_LNS_set_column:
                registers_.column = cur.uleb128();
                break;
            case DW_LNS_negate_stmt:
                registers_.is_stmt = !registers_.is_stmt;
                break;
            case DW_LNS_set_basic_block:
                registers_.basic_block_start = true;
                break;
            case DW_LNS_const_add_pc:
                registers_.address +=
                    (255 - table_->opcode_base_) / table_->line_range_;
                break;
            case DW_LNS_fixed_advance_pc:
                registers_.address += cur.u16();
                break;
            case DW_LNS_set_prologue_end:
                registers_.prologue_end = true;
                break;
            case DW_LNS_set_epilogue_begin:
                registers_.epilogue_begin = true;
                break;
            case DW_LNS_set_isa:
            ❷ break;
            default:
            ❸ error::send("Unexpected standard opcode");
            }
        }
        --snip--
```

这段代码尽可能贴近前面展示的操作码文字描述。注意，`DW_LNS_copy` 是唯一会发出矩阵行的标准操作码，因此它把 `emitted` 设为 true ❶；而由于我们忽略 `isa` 寄存器，`DW_LNS_set_isa` 什么都不做 ❷。如果遇到了非预期的操作码，我们也会报错 ❸。

我们已经处理完了所有标准操作码。扩展操作码实现起来更容易，需要的代码也更少，尽管它们理解起来稍微费点劲。

##### 扩展操作码

我们使用扩展操作码来编码那些需要更多空间才能编码、或者出现得不够频繁、不值得占用分配给标准或特殊操作码那 255 个槽位之一的指令。

回想一下，扩展操作码以一个 0 字节开始，后面跟着一个 ULEB128 值（表示指令的长度）以及一个包含实际扩展操作码的字节。与标准操作码很相似，每个扩展操作码也都有特定的含义和一组操作数。下面是它们的名称、操作数和说明：

| 操作码 | 操作数 | 含义 |
|---|---|---|
| `DW_LNE_end_sequence` | 无 | 把 `end_sequence` 寄存器设为 true，并用抽象机寄存器的当前值发出一行矩阵行，然后把寄存器重置为默认值。每个行表程序都以这样一条指令结束。 |
| `DW_LNE_set_address` | 一个 uint64_t 操作数 | 把操作数存入 `address` 寄存器。 |
| `DW_LNE_define_file` | 一个文件条目 | 向 `file_names` 行表程序头字段追加一个文件条目。该文件条目与 `file_names` 行表程序头字段的格式相同。 |
| `DW_LNE_set_discriminator` | 一个 ULEB128 操作数 | 把操作数存入 `discriminator` 寄存器。 |

和标准操作码一样，我们用一条 `switch` 语句来实现扩展操作码：

```cpp
bool sdb::line_table::iterator::execute_instruction() {
    --snip--
    if (opcode > 0 and opcode < table_->opcode_base_) {
        --snip--
    }
    else if (opcode == 0) { ❶
        auto length = cur.uleb128();
        auto extended_opcode = cur.u8();

        switch (extended_opcode) {
        case DW_LNE_end_sequence: ❷
            registers_.end_sequence = true;
            current_ = registers_;
            registers_ = entry{};
            registers_.is_stmt = table_->default_is_stmt_;
            emitted = true;
            break;
        case DW_LNE_set_address: ❸
            registers_.address = file_addr(
                *elf, cur.u64());
            break;
        case DW_LNE_define_file: ❹
            auto compilation_dir =
                table_->cu_->root()[DW_AT_comp_dir].as_string();
            auto file = parse_line_table_file(
                cur, std::string(compilation_dir), table_->include_directories_);
            table_->file_names_.push_back(file);
            break;
        case DW_LNE_set_discriminator: ❺
            registers_.discriminator = cur.uleb128();
            break;
        default:
            error::send("Unexpected extended opcode");
        }
    }
    --snip--
}
```

有些条件比标准操作码的那些要复杂一些，所以我们更细致地过一遍。首先，扩展操作码以一个 0 字节开始，因此如果我们读到的原始操作码是 0，我们就知道面对的是一个扩展操作码 ❶。我们先读取指令的长度，然后读取扩展操作码本身。我们实际上不会用到这个长度，但它对某些用途可能很有用，比如跳过某个 DWARF 生产者作为厂商扩展而添加的扩展操作码——举一个例子。

设置地址 ❸ 和设置 discriminator ❺ 的指令非常简单；我们用自己的游标读取相应类型，再把结果存入正确的寄存器。对于 `DW_LNE_end_sequence` ❷，我们通过把一个新 `entry` 赋给寄存器来重置当前寄存器。我们还务必根据行表程序头中的默认值来设置 `is_stmt` 字段，然后把 `emitted` 设为 true，以表明有一行新的矩阵可用。

对于 `DW_LNE_define_file` ❹，我们需要先从根编译单元 DIE 抓取编译目录，然后调用我们之前写好的 `parse_line_table_file` 函数，再把结果压入 `file_names_` 成员。现在我们可以转向特殊操作码了。

##### 特殊操作码

特殊操作码有些古怪。如果你去读 DWARF 规范，会发现它几乎把所有的相关概念都解释得清清楚楚，唯独特殊操作码是个例外。因此，我会用一种绕弯子的方式来介绍它们，但愿能帮你用比我当初少得多的时间理解它们。

行表通常对未优化的代码最有价值，因为它们能把源代码行和机器码行对应起来，而不必费太大力气。在这种情况下，矩阵中每一后续行通常与前一行很相似。地址可能稍微前进了一点，行号大概也前进了一小段，但也可能倒退了几行（例如，当 if 语句的条件被拆散在多个行上时）。

由于我们处理的数据量如此之大，如果我们能找到办法，用最少的字节数来编码最常见的情形，就能实现巨大的存储优化。这正是特殊操作码的目的。每一个特殊操作码都会对当前地址和当前行做小幅度的调整，重置几个标志，并发出一行新的矩阵，而所有这一切都只占用一个字节的数据。最重要的是，特殊操作码指明了应当把地址和行各自调整多少。

特殊操作码带有一些细微之处。首先，一个 DWARF 生产者必须指定一个可以由特殊操作码表达的行调整范围。例如，在矩阵中的行号通常一次只上下浮动两三行的程序里，它可以选取 –3 到 3 的范围。而对于那些跳转往往更大、且最大跳变多半向前的程序，它可能会选取 –4 到 10 的范围。

一旦生产者做出了这个决定，我们就可以构造一张表，其各行描述行号应当调整多少，其各列指定地址应当调整多少。我们对这张表的每个单元格递增编号。实例见下表 13-1。

**表 13-1：为 –3 到 3 的范围建模**

| 地址前进量 | –3 | –2 | –1 | 0 | 1 | 2 | 3 |
|---|---|---|---|---|---|---|---|
| 0 | 0 | 1 | 2 | 3 | 4 | 5 | 6 |
| 1 | 7 | 8 | 9 | 10 | 11 | 12 | 13 |
| 2 | 14 | 15 | 16 | 17 | 18 | 19 | 20 |
| 3 | 21 | 22 | 23 | 24 | 25 | 26 | 27 |
| 4 | 28 | 29 | 30 | 31 | 32 | 33 | 34 |
| …… | …… | …… | …… | …… | …… | …… | …… |

现在，设想我们不再从 0 开始、没有固定终点地给这些单元格编号，而是从 `operand_base` 一直编号到 255（uint8_t 能表示的最大值），如下表 13-2。

**表 13-2：范围为 –3 到 3 的特殊操作码表**

| 地址前进量 | –3 | –2 | –1 | 0 | 1 | 2 | 3 |
|---|---|---|---|---|---|---|---|
| 0 | 13 | 14 | 15 | 16 | 17 | 18 | 19 |
| 1 | 20 | 21 | 22 | 23 | 24 | 25 | 26 |
| 2 | 27 | 28 | 29 | 30 | 31 | 32 | 33 |
| 3 | 34 | 35 | 36 | 37 | 38 | 39 | 40 |
| 4 | 41 | 42 | 43 | 44 | 45 | 46 | 47 |
| 5 | 48 | 49 | 50 | 51 | 52 | 53 | 54 |
| 6 | 55 | 56 | 57 | 58 | 59 | 60 | 61 |
| 7 | 62 | 63 | 64 | 65 | 66 | 67 | 68 |
| 8 | 69 | 70 | 71 | 72 | 73 | 74 | 75 |
| 9 | 76 | 77 | 78 | 79 | 80 | 81 | 82 |
| 10 | 83 | 84 | 85 | 86 | 87 | 88 | 89 |
| 11 | 90 | 91 | 92 | 93 | 94 | 95 | 96 |
| 12 | 97 | 98 | 99 | 100 | 101 | 102 | 103 |
| 13 | 104 | 105 | 106 | 107 | 108 | 109 | 110 |
| 14 | 111 | 112 | 113 | 114 | 115 | 116 | 117 |
| 15 | 118 | 119 | 120 | 121 | 122 | 123 | 124 |
| 16 | 125 | 126 | 127 | 128 | 129 | 130 | 131 |
| 17 | 132 | 133 | 134 | 135 | 136 | 137 | 138 |
| 18 | 139 | 140 | 141 | 142 | 143 | 144 | 145 |
| 19 | 146 | 147 | 148 | 149 | 150 | 151 | 152 |
| 20 | 153 | 154 | 155 | 156 | 157 | 158 | 159 |
| 21 | 160 | 161 | 162 | 163 | 164 | 165 | 166 |
| 22 | 167 | 168 | 169 | 170 | 171 | 172 | 173 |
| 23 | 174 | 175 | 176 | 177 | 178 | 179 | 180 |
| 24 | 181 | 182 | 183 | 184 | 185 | 186 | 187 |
| 25 | 188 | 189 | 190 | 191 | 192 | 193 | 194 |
| 26 | 195 | 196 | 197 | 198 | 199 | 200 | 201 |
| 27 | 202 | 203 | 204 | 205 | 206 | 207 | 208 |
| 28 | 209 | 210 | 211 | 212 | 213 | 214 | 215 |
| 29 | 216 | 217 | 218 | 219 | 220 | 221 | 222 |
| 30 | 223 | 224 | 225 | 226 | 227 | 228 | 229 |
| 31 | 230 | 231 | 232 | 233 | 234 | 235 | 236 |
| 32 | 237 | 238 | 239 | 240 | 241 | 242 | 243 |
| 33 | 244 | 245 | 246 | 247 | 248 | 249 | 250 |
| 34 | 251 | 252 | 253 | 254 | 255 | — | — |

特殊操作码就是那些单元格的值。例如，在表 13-2 中，特殊操作码 13 会把地址前进 0、把行前进 –3。特殊操作码 106 会把地址前进 13、把行前进 –1。我们用行表程序头中的 `line_base` 和 `line_range` 字段来编码这张特殊操作码表的范围。在这个例子中，`line_base` 会是 –3，`line_range` 会是 7，因为表中一共有七列。

理论铺垫结束后，我们就可以在解释器中定义特殊操作码的实现。大部分工作都涉及做一点数学运算，从表中某个给定的单元格算出地址和行的前进量。其中 `adjusted_opcode` 等于 `opcode - opcode_base`，每个特殊操作码会做如下事情：

1. 把 `adjusted_opcode / line_range` 加到 `address` 寄存器上。
2. 把 `line_base + (adjusted_opcode % line_range)` 加到 `line` 寄存器上。
3. 用抽象机寄存器的当前值发出一行矩阵。
4. 把 `basic_block` 寄存器设为 false。
5. 把 `prologue_end` 寄存器设为 false。
6. 把 `epilogue_begin` 寄存器设为 false。
7. 把 `discriminator` 寄存器设为 0。

我们来写下执行这些操作的代码：

```cpp
bool sdb::line_table::iterator::execute_instruction() {
    --snip--
    if (opcode > 0 and opcode < table_->opcode_base_) {
        --snip--
    }
    else if (opcode == 0) {
        --snip--
    }
    else {
        auto adjusted_opcode = opcode - table_->opcode_base_;
        registers_.address += adjusted_opcode / table_->line_range_;
        registers_.line +=
            table_->line_base_ + (adjusted_opcode % table_->line_range_);
        current_ = registers_;
        registers_.basic_block_start = false;
        registers_.prologue_end = false;
        registers_.epilogue_begin = false;
        registers_.discriminator = 0;
      ❶ emitted = true;
    }
    --snip--
}
```

这段代码是我刚才描述的算法直译。记得把 `emitted` 设为 true ❶，以表明有一行新的矩阵可用。恭喜！你已经为整个 DWARF 行表程序语言写完了一个解释器。不过，用目前的接口来做某些查找任务会相当繁琐，所以让我们添加一些函数，让它们用起来更顺手。

### 按行号或文件地址检索行表条目

我们在实现第 14 章的源代码级单步和断点时，需要能够根据给定的源代码行或程序计数器值，找到对应的行表条目（line table entry）。我们给 `sdb::line_table` 添加用于这些任务的函数。首先，在 `sdb/include/libsdb/dwarf.hpp` 中添加声明：

```cpp
namespace sdb {
    class line_table {
    public:
        --snip--
        iterator get_entry_by_address(file_addr address) const;
        std::vector<iterator> get_entries_by_line(
            std::filesystem::path path, std::size_t line) const;
    };
}
```

`get_entry_by_address` 函数接受一个文件地址，返回一个指向对应行表条目的迭代器。我们返回迭代器而不是条目本身，是因为用户代码也许想要查看附近的条目，比如在单步时跳过函数序言。

`get_entries_by_line` 函数返回一个迭代器组成的向量，因为单独一行源代码可能对应多个行表条目。举例来说，如果在一个表达式里发生了多个函数调用，比如 `pet_cat(get_cat("Marshmallow"));`，这种情况就可能发生。我们在 `sdb/src/dwarf.cpp` 中实现这些函数，先从 `get_entry_by_address` 开始：

```cpp
sdb::line_table::iterator
sdb::line_table::get_entry_by_address(file_addr address) const {
    auto prev = begin();
 ❶ if (prev == end()) return prev;

    auto it = prev;
 ❷ for (++it; it != end(); prev = it++) {
        if (prev->address <= address and
            it->address > address and
         ❸ !prev->end_sequence) {
            return prev;
        }
    }
    return end();
}
```

我们不能简单地去寻找地址等于给定值的那个条目，因为给定地址可能落在两个条目之间。相反，我们要寻找第一个地址小于或等于给定值、且其后继条目的地址大于给定值的条目。

我们先检查行表是否为空，若为空就返回 `end` 迭代器 ❶。然后我们遍历表中的条目 ❷，一旦找到包含给定地址的那个条目就返回它。注意，我们要确保不返回被标记为序列末尾（end of a sequence）的条目，因为它们并不是表中真正的条目 ❸。

接下来考虑 `get_entries_by_line`，它稍微棘手一点。我们希望同时支持绝对路径和子路径，这将让在源代码行上设置断点变得相当友好。例如，如果用户想在 `/home/marshmallow/find_treats.cpp` 的第 42 行设置断点，他们应当能够输入 `find_treats.cpp:42`、`marshmallow/find_treats.cpp:42`、`home/marshmallow/find_treats.cpp:42`，或者 `/home/marshmallow/find_treats.cpp:42`。

首先，我们实现一个 `path_ends_with` 辅助函数，用来判断一个路径是否以另一个路径结尾。在 `sdb/src/dwarf.cpp` 中编写它：

```cpp
namespace {
    bool path_ends_in(const std::filesystem::path& lhs,
                      const std::filesystem::path& rhs) {
        auto lhs_size = std::distance(lhs.begin(), lhs.end());
        auto rhs_size = std::distance(rhs.begin(), rhs.end());
        if (rhs_size > lhs_size) return false;
        auto start = std::next(lhs.begin(), lhs_size - rhs_size);
        return std::equal(start, lhs.end(), rhs.begin());
    }
}
```

我们先算出每条路径中的元素个数（也就是目录的个数，再加上文件名那一个）。如果第二个参数的元素比第一个多，那它就不可能是第一个的后缀，因此我们返回 false。否则，我们计算出第一条路径中应当开始比较两条路径的那个元素。这个元素位于距路径起点 `lhs_size - rhs_size` 偏移量处。最后，我们用 `std::equal` 检查从 `start` 到 `lhs.end()` 的子路径是否与 `rhs` 匹配。

现在我们可以在 `sdb/src/dwarf.cpp` 中实现 `get_entries_by_line` 了：

```cpp
std::vector<sdb::line_table::iterator>
sdb::line_table::get_entries_by_line(
      std::filesystem::path path, std::size_t line) const {
    std::vector<iterator> entries;

    for (auto it = begin(); it != end(); ++it) {
        auto& entry_path = it->file_entry->path;
        if (it->line == line) {
            if ((path.is_absolute() and entry_path == path) or
                (path.is_relative() and path_ends_in(entry_path, path))) {
                entries.push_back(it);
            }
        }
    }

    return entries;
}
```

我们先创建一个空的迭代器向量，在遍历表中的条目时逐步填充它。我们遍历条目。如果某个条目的行号与我们正在查找的行号匹配，我们就检查该条目的路径。在两种情况下，我们把该条目的迭代器压入结果向量：给定路径是绝对路径且与条目路径相等；或者给定路径是相对路径且是条目路径的后缀。最后，我们返回找到的那些条目。

这些函数应当能让查找条目容易得多。我们也来添加一些 DIE 属性辅助函数，用来返回行信息。

### DIE 行属性辅助函数

DIE 可能包含文件和行的信息。然而，用于编码这些信息的属性会随函数是否被内联（inlined）而有所不同。（内联我们将在下一章更详细地讨论。）我们来添加辅助函数，以简化这些特殊情况的处理。

在 `sdb/include/libsdb/dwarf.hpp` 中，给 `sdb::die` 添加文件和行相关的函数。再添加一个类型和一个成员函数，把这些值包裹进一次调用之中，这在第 16 章做栈回溯时会派上用场：

```cpp
namespace sdb {
    struct source_location {
        const line_table::file* file;
        std::uint64_t line;
    };
    class die {
    public:
        --snip--
        source_location location() const;
        const line_table::file& file() const;
        std::uint64_t line() const;
        --snip--
    };
}
```

请务必在 `sdb::die` 之前定义 `sdb::line_table`，否则由于依赖方向的关系，代码将无法编译。在 `sdb/src/dwarf.cpp` 中实现这些函数：

```cpp
sdb::source_location
sdb::die::location() const {
    return { &file(), line() };
}

const sdb::line_table::file&
sdb::die::file() const {
    std::uint64_t idx;
    if (abbrev_->tag == DW_TAG_inlined_subroutine) {
        idx = (*this)[DW_AT_call_file].as_int();
    }
    else {
        idx = (*this)[DW_AT_decl_file].as_int();
    }
    return this->cu_->lines().file_names()[idx-1];
}

std::uint64_t sdb::die::line() const {
    if (abbrev_->tag == DW_TAG_inlined_subroutine) {
        return (*this)[DW_AT_call_line].as_int();
    }
    return (*this)[DW_AT_decl_line].as_int();
}
```

行表把 DIE 对应的文件编码为它的文件名列表里一个从 1 开始的索引。如果函数被内联了，行表就把这个索引编码为 `DW_AT_call_file` 属性；否则，它使用 `DW_AT_decl_file` 属性。它把行编码为整数，同样地，对内联函数使用 `DW_AT_call_line`，对非内联函数使用 `DW_AT_decl_line`。

我们也来给 `sdb/include/libsdb/dwarf.hpp` 添加一个小辅助函数，用于取回与某个文件地址对应的行条目：

```cpp
namespace sdb {
    class dwarf {
    public:
        --snip--
        line_table::iterator line_entry_at_address(file_addr address) const {
            auto cu = compile_unit_containing_address(address);
            if (!cu) return {};
            return cu->lines().get_entry_by_address(address);
        }
        --snip--
    };
}
```

这段代码先找到给定文件地址对应的编译单元，取回该编译单元的行表，然后返回相关的条目。如果找不到给定地址对应的编译单元，它就返回一个空的迭代器。

我们已经完成了将要提供给行表库使用者的支持功能。不过，当然了，任何实现都离不开测试。

### 测试解释器

就像我们对主 DWARF 解析器所做的那样，我们为行表解释器写一个小的测试，以确保它的核心行为能够工作。我们将解析 `hello_sdb`，然后检查文件名是否正确，以及解释器是否为第 2、3、4 行生成了行条目：

```cpp
TEST_CASE("Line table", "[dwarf]") {
    auto path = "targets/hello_sdb";
    sdb::elf elf(path);
    sdb::dwarf dwarf(elf);

    REQUIRE(dwarf.compile_units().size() == 1);

    auto& cu = dwarf.compile_units()[0];
    auto it = cu->lines().begin();

    REQUIRE(it->line == 2);
    REQUIRE(it->file_entry->path.filename() == "hello_sdb.cpp");

    ++it;
    REQUIRE(it->line == 3);

    ++it;
    REQUIRE(it->line == 4);

    ++it;
    REQUIRE(it->end_sequence);
    ++it;
    REQUIRE(it == cu->lines().end());
}
```

我们先解析文件，并确保它只包含一个编译单元。然后我们抓取指向第一个条目的迭代器。行号应当是 2，文件名应当是 `hello_sdb.cpp`。我们把迭代器递增两次，每次都确保解析出了正确的行号。最后，我们把迭代器递增越过末尾序列（end sequence）标记，然后再递增一次，并确保我们已经抵达列表的末尾。

### 本章小结

在本章中，你学习了 DWARF 如何编码行表，并编写了一个解析器，它能够解释行表程序，从而逐位重建出程序的完整行表信息。在下一章，你终于能收获这份解析工作的回报——为你的调试器添加对源代码级断点和单步的支持。

### 自测题

1. 为什么 DWARF 的行表信息被编码成一个程序，而不是一张简单的二进制表？
2. 行表程序操作码有哪三大主要类别？
3. 特殊操作码的作用是什么？
4. 行表中的一条条目提供了哪些信息？

（答案见附录）


## 第 14 章　源码级断点与单步

> A higher plane, above the world
> where we live and dance
> in pure thought.

在本章中，你此前花在编写 DWARF 解析器上的时间终于要见成效了，因为你已经准备好给调试器加上源码级的断点与单步支持。这些功能几乎会用到你到目前为止实现的全部能力，而且大概也是调试器最常用的功能。调试器已经支持对机器指令做这些操作，但对用户来说，在源代码层面操作要有用得多，因为比起编译器生成的代码，源代码显然更容易让人看清执行和你写的代码之间的关系。

你将利用 DWARF 解析器来支持三种源码级单步算法和三种源码级断点。你还会学到函数内联是如何让这些功能变复杂的，以及调试器如何把内联对用户隐藏起来，从而呈现出一个一致的调试环境。我们先从讨论内联讲起，因为它同时影响着单步和断点。

### 函数内联

函数内联（function inlining）是一种编译器优化，它把对某个函数的调用替换成该函数本身的函数体。换句话说，编译器不再生成一条指向待跳转代码的调用指令，而是把函数体复制到调用点。

内联会增大代码体积，但作为交换，它省掉了一次函数调用的开销——调用开销要求编译器生成函数序言（prologue）或函数尾声（epilogue）（也就是负责必要准备和清理的那部分代码）。去掉函数调用还让编译器能够在外层函数的语境下对 callee 做更激进的优化。最后，内联还会和缓存性能产生交互。

即便在通常不做优化的调试构建里，编译器也会内联一些函数（例如被标记为 `always_inline` 的函数），以及某些函数模板特化。要具体看看内联做了什么，考虑下面这段代码：

```cpp
#include <cstdio>

void call_puts() {
    std::puts("Hello");
}

int main() {
    call_puts();
}
```

这个简单程序定义了一个 `call_puts` 函数，它打印一条消息，然后在 `main` 里调用这个函数。编译之后，生成的汇编大致像这样：

```asm
call_puts:
    endbr64                    ;start of prologue
    push    %rbp
    mov     %rsp,%rbp          ;end of prologue
    lea     0xeac(%rip),%rax
    mov     %rax,%rdi
    call    1050 <puts@plt>
    nop
    pop     %rbp               ;epilogue
    ret

main:
    endbr64
    push    %rbp
    mov     %rsp,%rbp
    call    1149 <call_puts>
    mov     $0x0,%eax
    pop     %rbp
    ret
```

这里要注意的关键点是：`call_puts` 函数里有四条指令属于函数序言或函数尾声，而 `main` 内部有一条对 `call_puts` 函数的调用。要强制内联，可以把 `call_puts` 标记为 `always_inline`，像这样：

```cpp
--snip--
__attribute__((always_inline))
void call_puts() {
    std::puts("Hello");
}
--snip--
```

代码随后应该生成类似下面这样的汇编：

```asm
main:
    endbr64
    push    %rbp
    mov     %rsp,%rbp
 ❶ lea     0xe92(%rip),%rax
    mov     %rax,%rdi
    call    1050 <puts@plt>
    nop
    mov     $0x0,%eax
    pop     %rbp
    ret
```

注意 `call_puts` 的函数序言和函数尾声都消失了，那个函数里的其余指令直接搬进了 `main`，取代了对 `call_puts` 的调用。

内联会给调试器带来麻烦，因为它模糊了函数之间的边界。设想程序计数器指向内联后的 `call_puts` 函数第一行的那条调用指令 ❶。我们应该向用户报告说我们正处于 `main` 里，还是 `call_puts` 里？从逻辑上讲，那条机器码指令同时属于这两个函数。

以下是我们遵循的模型：当程序停在内联函数顶部的指令上时，调试器应当维持「那里存在一条真正的函数调用指令」这种假象。它应该显示调用方（caller）的源代码；然后，如果用户单步进入（step in）这个函数调用，再显示被调用方（callee）的源代码。为了说明这条规则，我们来看一个有多层内联的例子：

```cpp
#include <cstdio>

__attribute__((always_inline))
void a() {
    std::puts("Hello");
}

__attribute__((always_inline))
void b() {
    a();
}

__attribute__((always_inline))
void c() {
    b();
}

int main() {
    c();
}
```

在这个例子中，我们有一条调用链：`main` 调用 `c`，`c` 调用 `b`，`b` 调用 `a`，`a` 调用 `puts`，而 `a`、`b`、`c` 都被标记为 `always_inline`。如果用户在 `main` 上设了断点并 `continue`，调试器应该报告程序停在 `main` 里，像这样：

```
sdb> break set main
sdb> c
Process 937 stopped with signal TRAP at 0x5555555551a2,
force_inline.cpp:4 (main) (breakpoint 1)
  15 }
  17 int main() {
> 18     c();
  19 }
```

由于编译器内联了 `a`、`b`、`c` 这几个函数，紧跟在 `main` 函数序言之后的第一条指令在技术上同时也属于那几个函数。但是，调试器应当假装执行只发生在 `main` 内部。如果用户随后在函数调用处做一次源码级单步进入，调试器应当假装程序状态发生了变化、现在执行已经到了 `c` 里面，尽管实际上它不需要执行任何指令就能到达那里：

```
sdb> step
Process 937 stopped with signal TRAP at 0x5555555551a2,
force_inline.cpp:4 (main) (single step)
  12 __attribute__((always_inline))
  13 void c() {
> 14     b();
  15 }
  17 int main() {
  18     c();
```

注意程序计数器（0x5555555551a2）并没有改变，但调试器现在显示执行位于 `c` 内部。如果用户再单步一次，执行应该进入 `b`：

```
sdb> step
Process 937 stopped with signal TRAP at 0x5555555551a2,
force_inline.cpp:4 (main) (single step)
   7 __attribute__((always_inline))
   8 void b() {
> 9      a();
  10 }
  12 __attribute__((always_inline))
  13 void c() {
```

同样，程序计数器没有改变。调试器在不存在调用的地方，营造出了常规调用的假象。

内联也会影响其他操作，比如单步跳出（step out）某个函数，或者在函数入口处下断点，因此我们必须构建一些设施，来识别内联函数并在调试器试图维持这种「正常」的假象时追踪它们的状态。

要实现这一切，你必须理解 DWARF 是如何表示内联的。DWARF 用带有 `DW_TAG_inlined_subroutine` 标签的 DIE 来表示内联。例如，`call_puts` 这个例子的 DWARF 看起来像这样：

```
DW_TAG_subprogram
  DW_AT_external (true)
  DW_AT_name      ("main")
  DW_AT_decl_file ("test/targets/force_inline.cpp")
  DW_AT_decl_line (8)
  DW_AT_decl_column        (0x05)
  DW_AT_type      (0x0000017d "int")
  DW_AT_low_pc     (0x0000000000001163)
  DW_AT_high_pc    (0x0000000000001182)
  DW_AT_frame_base         (DW_OP_call_frame_cfa)
  DW_AT_GNU_all_tail_call_sites    (true)
  DW_AT_sibling    (0x00000744)

  DW_TAG_inlined_subroutine
    DW_AT_abstract_origin (0x00000744 "call_puts")
    DW_AT_low_pc (0x000000000000116b)
    DW_AT_high_pc (0x000000000000117b)
    DW_AT_call_file       ("test/targets/force_inline.cpp")
    DW_AT_call_line       (9)
    DW_AT_call_column     (0x0e)
```

`main` 函数的 DIE 有一个子节点，代表那个被内联的函数。这个 DIE 带有一个 `DW_AT_abstract_origin` 属性，它引用了被内联函数的 `DW_TAG_subprogram` DIE。`DW_AT_low_pc` 和 `DW_AT_high_pc` 的值告诉我们内联代码的程序计数器范围。

### 取回内联函数栈

我们需要一种方法，针对给定的程序计数器值取回内联函数栈。例如，如果我们的偏移是 0x116b，就应该能推算出我们正处在被内联进 `main` 的 `call_puts` 函数内部。为了应对更深的内联链，调试器必须能够表示一个任意深度的内联栈。

#### 追踪内联

我们来给 `sdb::target` 加上内联栈追踪。每当进程停止时，`target` 对象都应当重新计算当前的内联栈。要启用这一点，需要给 `sdb::process` 增加一种方式，以便在停止时通知 `target`。我们现在就来实现。在 `sdb/include/libsdb/process.hpp` 中，给 `sdb::process` 加一个 `target*` 成员和一个设置它的成员函数：

```cpp
namespace sdb {
    class target;
    class process {
    public:
        --snip--
        void set_target(target* tgt) { target_ = tgt; }

    private:
        --snip--
        target* target_ = nullptr;
    };
}
```

我们对 `target` 做了前向声明（forward-declare），这样就能在不通过包含其头文件而引入循环依赖的前提下，形成指向 `target` 的指针。接着我们加了一个新的成员变量，指向父 `target`，以及一个修改它的成员函数。

现在我们需要在发生停止时通知 `target`。为此，在 `sdb/include/libsdb/target.hpp` 中给 `sdb::target` 加一个新的成员函数：

```cpp
namespace sdb {
    class target {
    public:
        --snip--
        void notify_stop(const sdb::stop_reason& reason);
        --snip--
    };
}
```

当我们调用 `sdb::target::launch` 时，应当初始化子进程里的 `target*`。修改 `sdb/src/target.cpp` 中的 `sdb::target::launch`：

```cpp
std::unique_ptr<sdb::target>
sdb::target::launch(
    std::filesystem::path path, std::optional<int> stdout_replacement) {
    --snip--
 ❶ auto tgt = std::unique_ptr<target>(
        new target(std::move(proc), std::move(obj)));
    tgt->get_process().set_target(tgt.get());
    return tgt;
}
```

我们不再立即返回创建的 `std::unique_ptr`，而是先把它存进一个变量 ❶，然后在返回创建好的 `target` 之前，对保存下来的 `process` 调用 `set_target`。在 `sdb::target::attach` 里我们也应该做同样的事：

```cpp
std::unique_ptr<sdb::target>
sdb::target::attach(pid_t pid) {
    --snip--
    auto tgt = std::unique_ptr<target>(
        new target(std::move(proc), std::move(obj)));
    tgt->get_process().set_target(tgt.get());
    return tgt;
}
```

我们需要在进程被停止时调用 `sdb::target::notify_stop`。在 `sdb/src/process.cpp` 的 `sdb::process::wait_on_signal` 里做这件事：

```cpp
#include <libsdb/target.hpp>

sdb::stop_reason sdb::process::wait_on_signal() {
    --snip--

    if (is_attached_ and state_ == process_state::stopped) {
        --snip--

         if (reason.info == SIGTRAP) {
             --snip--
         }
         if (target_) target_->notify_stop(reason);
    }

    return reason;
}
```

我们包含了 `sdb::target` 的头文件。在进程因信号而停止的那个分支里，如果有设置 `target`，就对其调用 `notify_stop`。

既然 `target` 能在停止时收到通知，我们就可以计算内联栈了。在 `sdb/include/libsdb/dwarf.hpp` 里，给 `sdb::dwarf` 加一个函数，用于计算给定文件地址处的内联栈：

```cpp
namespace sdb {
    class dwarf {
    public:
        --snip--
        std::vector<die> inline_stack_at_address(file_addr address) const;
        --snip--
    };
}
```

这个函数接受一个文件地址，返回一组代表该地址处内联函数栈的 DIE。第一个元素是最外层的、未被内联的函数。后续元素代表被内联进前一个函数、并且包含给定地址的那些函数。在 `sdb/src/dwarf.cpp` 中实现这个函数：

```cpp
std::vector<sdb::die> sdb::dwarf::inline_stack_at_address(file_addr address) const {
    auto func = function_containing_address(address);
    std::vector<sdb::die> stack;
    if (func) {
        stack.push_back(*func); ❶
        while (true) {
            const auto& children = stack.back().children();
            auto found = std::find_if(children.begin(), children.end(),
                [=](auto& child) {
                    return child.abbrev_entry()->tag == DW_TAG_inlined_subroutine and
                        child.contains_address(address);
                });
            if (found == children.end()) { ❷
                break;
            }
            else { ❸
                stack.push_back(*found);
            }
        }
    }
    return stack;
}
```

我们先查找一个包含给定地址的、未被内联的函数。如果找到了，我们就从这个函数 ❶ 开始构建栈。然后我们进入循环，寻找代表内联函数、并且包含给定地址的子 DIE。如果没找到任何这样的 DIE ❷，我们就停止查找；如果找到了 ❸，就把它压入栈的末尾，并继续搜索那个 DIE 的子节点。

#### 找到当前栈

既然我们能追踪内联栈了，就可以给 `sdb::target` 加上功能，指示调试器应该把内联栈的哪一帧作为「当前帧」呈现给用户。为此，我们会做一个 `sdb::stack` 类型。在第 16 章实现完整的栈回溯（stack unwinding）时，我们会扩充这个类型。

这个类型应当包含一个 `inline_height_` 成员，它代表我们将视为进程停止位置的那一处。具体来说，它表示一个位于最深层内联函数上方的帧数。每当进程停止、且执行位于一个或多个内联函数顶部时，我们都应当把这个高度重置为指向这些函数中最外层的一个。在一个新文件 `sdb/include/libsdb/stack.hpp` 中定义它：

```cpp
#ifndef SDB_STACK_HPP
#define SDB_STACK_HPP

#include <vector>
#include <libsdb/dwarf.hpp>

namespace sdb {
    class target;
    class stack {
    public:
        stack(target* tgt) : target_(tgt) {}
        void reset_inline_height();
        std::vector<sdb::die> inline_stack_at_pc() const;
        std::uint32_t inline_height() const { return inline_height_; }
        const target& get_target() const { return *target_; }

    private:
        target* target_ = nullptr;
        std::uint32_t inline_height_ = 0;
    };
}

#endif
```

`sdb::stack` 类型的构造函数接受这个栈所属的 `target`。我们声明了一个 `reset_inline_height` 函数，每当进程停止时就会调用它。我们还声明了一些辅助函数，用来取回当前程序计数器值处的内联栈、当前的 `inline_height`，以及我们正在检查的那个内联栈帧。最后，我们定义了两个数据成员，分别保存指向 `target` 的指针和当前的 `inline_height`。

我们将在一个新文件 `sdb/src/stack.cpp` 中实现这些成员，先从 `inline_stack_at_pc` 开始。要计算当前程序计数器处的内联栈，我们需要把程序计数器从虚拟地址转换成文件地址。由于本章我们会多次做这个操作，我们给 `sdb::target` 加一个函数来实现它。在 `sdb/include/libsdb/target.hpp` 中声明：

```cpp
namespace sdb {
    class target {
    public:
        --snip--
        file_addr get_pc_file_address() const;
        --snip--
    };
}
```

在 `sdb/src/target.cpp` 中实现这个函数：

```cpp
sdb::file_addr sdb::target::get_pc_file_address() const {
    return process_->get_pc().to_file_addr(*elf_);
}
```

这个函数从进程里取出程序计数器的虚拟地址，并将其转换成文件地址。现在我们可以在 `sdb/src/stack.cpp` 中实现 `inline_stack_at_pc`：

```cpp
#include <libsdb/stack.hpp>
#include <libsdb/target.hpp>

std::vector<sdb::die>
sdb::stack::inline_stack_at_pc() const {
    auto pc = target_->get_pc_file_address();
    if (!pc.elf_file()) return {};
    return pc.elf_file()->get_dwarf().inline_stack_at_address(pc);
}
```

我们取出作为文件地址的程序计数器，确认拿到了一个有效地址，然后在该地址处计算内联栈。把这个新文件加进 `sdb/src/CMakeLists.txt` 的 `add_library` 调用中：

```cmake
add_library(libsdb ... stack.cpp)
```

接下来看 `reset_inline_height` 函数。这个函数应当从后向前遍历每一个「执行位于其起始处」的内联栈帧，每遇到一个就把当前的 `inline_height` 加一：

```cpp
void sdb::stack::reset_inline_height() {
    auto stack = inline_stack_at_pc();

    inline_height_ = 0;
    auto pc = target_->get_pc_file_address();

    for (auto it = stack.rbegin();
        it != stack.rend() and it->low_pc() == pc;
        ++it) {
        ++inline_height_;
    }
}
```

首先，我们计算当前程序计数器处的内联栈。我们把 `inline_height_` 初始化为 0，指向最深层的内联函数。然后我们取出程序计数器的文件地址，以便把它和每一帧的起始地址做比较。利用反向迭代器（`rbegin` 和 `rend`），我们从最深的那个帧开始向后遍历，直到碰到开头，或者碰到某一帧的执行并不位于其起始处。每迭代一次，我们就把当前的 `inline_height` 加一。

我们把这段代码接入系统的其余部分。给 `sdb::target` 加一个 `sdb::stack` 成员：

```cpp
#include <libsdb/stack.hpp>

namespace sdb {
    class target {
    public:
        --snip--
        stack& get_stack() { return stack_; }
        const stack& get_stack() const { return stack_; }

    private:
        target(std::unique_ptr<process> proc, std::unique_ptr<elf> obj)
             : process_(std::move(proc)), elf_(std::move(obj)),
               stack_(this)
        {}
        --snip--
        stack stack_;
    };
}
```

我们包含 `stack.hpp`，把这个数据成员加到类型定义的末尾，在构造函数里初始化它，并加上取回栈的成员函数。最后，我们实现 `sdb::notify_stop`，让它在进程停止时调用 `stack_.reset_inline_height`：

```cpp
void sdb::target::notify_stop(const sdb::stop_reason& reason) {
    stack_.reset_inline_height();
}
```

现在，每次进程停止时，我们都会重新计算 `inline_height`。

### 源码级单步

源码级单步操作是在原始源代码（而非机器码）的语句层级上行走。调试器提供几种单步。我们将支持下面三种：

| 单步类型 | 说明 |
|---|---|
| 单步进入（Step in） | 单步到下一行源代码，并进入函数调用 |
| 单步跳过（Step over） | 单步到下一行源代码，跳过函数调用 |
| 单步跳出（Step out） | 单步跳出当前函数调用，回到调用方 |

我会在实现这三种单步类型时，分别介绍它们的算法。先在 `sdb::target` 中给它们声明函数。把下面内容加进 `sdb/include/libsdb/target.hpp`：

```cpp
namespace sdb {
    class target {
    public:
        --snip--
        sdb::stop_reason step_in();
        sdb::stop_reason step_out();
        sdb::stop_reason step_over();
        --snip--
    };
}
```

每个函数都会执行所请求的单步，并返回一个解释「进程为何停止」的说明。停止的原因可能并非单步请求；例如，如果用户在某个函数内的一行代码上设了断点，而用户又单步跳过了该函数的执行，调试器仍然应当命中那个断点并把它报告给用户。我们先从实现单步进入开始。

#### 单步进入

单步进入（step in）操作的基本思路是：不断单步执行单条机器指令，直到程序计数器落在一条约属于不同源代码行的指令上——这条指令要和它开始时的那一行不同。当程序计数器到达一条新的源代码行时，它可能进入了一个新函数。那样的话，我们还要跳过那个函数的函数序言（它负责搭建栈）。如果不这样做，调试器的其他功能（比如我们马上要写的单步跳出）可能无法正常工作，因为它们假定当前函数的栈已经正确搭好。

我们还需要处理执行位于某个内联函数起始处的情况。那种情况下，我们通过把当前的 `inline_height` 减一并返回，来假装单步进入了那个函数。给 `sdb::stack` 加一个支持这种行为的函数：

```cpp
namespace sdb {
    class stack {
    public:
        --snip--
        void simulate_inlined_step_in() {
            --inline_height_;
        }
    };
}
```

单步进入算法有好几个部分，所以我们分块来实现。把下面内容加进 `sdb/src/target.cpp`：

```cpp
#include <csignal>

sdb::stop_reason sdb::target::step_in() {
    auto& stack = get_stack();
    if (stack.inline_height() > 0) {
        stack.simulate_inlined_step_in();
        return stop_reason(process_state::stopped, SIGTRAP, trap_type::single_step);
    }
```

我们先取一个对 `target` 栈的引用。这样做看起来似乎没必要，因为我们本可以直接写 `stack_`，但等第 18 章加入多线程支持时，它会省掉一些重构工作。如果当前的 `inline_height` 大于 0，说明调试器当前是把程序状态表现为停在某个调用方里。为了维持「没有内联」的假象，我们把高度减一。结果就是，调试器应该告诉用户程序现在位于被调用方里。然后我们返回一个 `stop_reason`，表示进程是因为一次单步而停止的。`stop_reason` 类型目前还不支持这种手动构造，但我们很快就会加上。

接下来，我们处理单步到新源代码行的过程：

```cpp
                     --snip--
 ❶ auto orig_line = line_entry_at_pc();
                     do {
                      ❷ auto reason = process_->step_instruction();
                      ❸ if (reason.reason != process_state::stopped
                              or reason.info != SIGTRAP
                              or reason.trap_reason != trap_type::single_step) {
                              return reason;
                          }
                     } while ((line_entry_at_pc() == orig_line
                          or line_entry_at_pc()->end_sequence)
                          and line_entry_at_pc() != line_table::iterator{});
```

要判断什么时候单步结束，我们需要知道操作开始时执行所在的行表条目位置。我们会用一个马上要写的 `line_entry_at_pc` 函数来找到这个位置。眼下我们先假设这个函数返回程序计数器当前指向的行表条目 ❶。

一旦拿到行表条目，我们就进入循环。每次迭代，我们单步执行一条指令，并保存执行停止的原因 ❷。如果这个原因不是一次单步 ❸，那么程序可能是停在了某个断点上，或者已经完全终止。这种情况下，我们停止尝试单步，并把原因返回给用户。

否则，我们继续循环。循环在「当前程序计数器对应的行表条目，与我们在一开始存下的那个不同」时终止。不过，如果这条行表条目是一个特殊的序列结束标记（end-of-sequence marker），我们就继续单步，因为这个标记并不对应某一行真正的源代码，它只是终结一串行表条目。如果新的程序计数器值没有对应的行表条目，我们也终止循环。（注意，如果单步进入开始时的程序计数器值没有行表条目，我们仍然会单步执行一条指令。）

这个循环终止后，执行应该已经到达一行新的源代码。但是，如果我们进入了一个新函数，可能还需要跳过函数序言：

```cpp
                       --snip--
                       auto pc = get_pc_file_address();
                       if (pc.elf_file() != nullptr) {
                           auto& dwarf = pc.elf_file()->get_dwarf();
                           auto func = dwarf.function_containing_address(pc);
                           if (func and func->low_pc() == pc) {
                                auto line = line_entry_at_pc();
                                if (line != line_table::iterator{}) {
                                    ++line;
                                    return run_until_address(line->address.to_virt_addr());
                                }
                           }
                       }
```

要检查我们是否处在一个函数的函数序言里，我们取出作为文件地址的程序计数器值，找到包含该偏移的函数。如果程序计数器位于那个函数范围的开头，我们就知道进入了某个函数的函数序言。

DWARF 支持标记行表条目来指示函数序言的结束，但 GCC 不会输出这种信息。相反，一个函数的第一条行表条目标记的是函数序言的开始，第二条条目标记的是函数体的开始。因此，我们取出当前的行表条目（函数序言那条），把它加一，从而得到标记函数体开始的条目。然后程序应当运行，直到到达第二条行表条目给出的地址——这里我们先交给一个马上要写的 `run_until_address` 函数。如果我们找不到程序计数器对应的 ELF 文件、函数信息或行表条目，就放弃跳过序言。

最后一步是返回一个停止原因，说明我们是因为单步而停止的：

```cpp
    --snip--
    return stop_reason(
        process_state::stopped, SIGTRAP, trap_type::single_step);
}
```

`sdb::stop_reason` 类型目前还不支持手动构造，所以我们给它加一个构造函数，放在 `sdb/include/libsdb/process.hpp` 里。顺带，我们也加一个默认构造函数，以及几个方便检查「是否因单步停止」「是否因某地址处的断点停止」的函数，既能清理我们刚写的代码，也能让其余的单步算法更好实现：

```cpp
#include <csignal>

namespace sdb {
    struct stop_reason {
        --snip--
        stop_reason() = default;
        stop_reason(process_state reason, std::uint8_t info,
            std::optional<trap_type> trap_reason = std::nullopt,
            std::optional<syscall_information> syscall_info = std::nullopt)
            : reason(reason)
            , info(info)
            , trap_reason(trap_reason)
            , syscall_info(syscall_info)
        {}

         bool is_step() const {
             return reason == process_state::stopped
                 and info == SIGTRAP
                 and trap_reason == trap_type::single_step;
         }
         bool is_breakpoint() const {
             return reason == process_state::stopped
                 and info == SIGTRAP
                 and (trap_reason == trap_type::software_break
                     or trap_reason == trap_type::hardware_break);
         }
         --snip--
    };
}
```

这个构造函数接受 `stop_reason` 所持有的各项数据，并把它们存进数据成员。`is_step` 和 `is_breakpoint` 函数检查这些字段是否如预期那样被设置。现在我们可以替换前面那个检查，把

```cpp
                   if (reason.reason != process_state::stopped
                               or reason.info != SIGTRAP
                               or reason.trap_reason != trap_type::single_step) {
                       return reason;
                   }
```

改成这样：

```cpp
                   if (!reason.is_step()) return reason;
```

接下来，我们实现 `line_entry_at_pc` 和 `run_until_address` 这两个辅助函数。在 `sdb/include/libsdb/target.hpp` 中声明它们：

```cpp
#include <libsdb/dwarf.hpp>

namespace sdb {
    class target {
    public:
        --snip--
        sdb::line_table::iterator line_entry_at_pc() const;
        sdb::stop_reason run_until_address(virt_addr address);
        --snip--
    };
}
```

在 `sdb/src/target.cpp` 中写这两个函数，先从 `line_entry_at_pc` 开始：

```cpp
sdb::line_table::iterator
sdb::target::line_entry_at_pc() const {
    auto pc = get_pc_file_address();
    if (!pc.elf_file()) return line_table::iterator();
    auto cu = pc.elf_file()->get_dwarf().compile_unit_containing_address(pc);
    if (!cu) return line_table::iterator();
    return cu->lines().get_entry_by_address(pc);
}
```

我们取出作为文件地址的当前程序计数器。我们可能拿到一个空的文件地址（例如，如果当前正在执行的函数属于某个共享库），所以我们检查它，若无效就返回一个空迭代器。然后我们定位这个地址所在的编译单元（compile unit）。同样，如果拿到空指针，就返回空迭代器。否则，我们返回正确编译单元里对应当前程序计数器的那条条目。

接下来，我们实现 `run_until_address`。这个函数会在给定地址上设一个临时断点，继续运行直到命中该断点，然后移除这个断点。把它加进 `sdb/src/target.cpp`：

```cpp
sdb::stop_reason sdb::target::run_until_address(virt_addr address) {
    breakpoint_site* breakpoint_to_remove = nullptr;
 ❶ if (!process_->breakpoint_sites().contains_address(address)) {
        breakpoint_to_remove = &process_->create_breakpoint_site(
            address, false, true);
        breakpoint_to_remove->enable();
    }

 ❷ process_->resume();
    auto reason = process_->wait_on_signal();
    if (reason.is_breakpoint()
        and process_->get_pc() == address) {
        reason.trap_reason = trap_type::single_step;
    }

 ❸ if (breakpoint_to_remove) {
        process_->breakpoint_sites().remove_by_address(
            breakpoint_to_remove->address());
    }

    return reason;
}
```

给定地址上可能已经有了一个断点，那种情况下我们不能在那里再设新断点。为了应对这种情况，我们跟踪一个指向「continue 之后要移除的断点」的指针，但如果那里已经存在断点，就让它为空。如果给定地址上没有断点 ❶，我们就新建一个，标记为内部断点（internal），存一个指向它的指针，并启用它。然后我们恢复进程 ❷，并等待它停止。

注意，执行可能并非因为命中目标地址处的断点而停止：进程可能终止，也可能在到达我们预期的断点之前命中了别的断点。因此，我们检查停止的原因。如果确实是因为我们预期的那个断点，就把 trap 原因设成单步，调试器会把它报告给用户。否则，我们返回 `wait_on_signal` 给出的同一个原因。在返回停止原因之前，我们移除可能设置过的临时断点 ❸。

现在单步进入已经实现，我们可以继续看单步跳过。

#### 单步跳过

单步跳过（step over）比单步进入要复杂一点。这两种单步的基本思路相同：它们都不断单步执行指令，直到执行到达一个和开始时不同的行表条目。但是，如果执行到达一个函数调用，我们必须跳过这个调用，做法是在紧跟该调用之后的那条指令上下断点，然后继续进程。此外，如果我们当前位于某个内联函数上方，应当跳过整个内联块。同样，我们会一步一步实现这个函数。把下面内容加进 `sdb/src/target.cpp`：

```cpp
#include <optional>
#include <libsdb/disassembler.hpp>

sdb::stop_reason sdb::target::step_over() {
    auto orig_line = line_entry_at_pc();
    disassembler disas(*process_);
    sdb::stop_reason reason;
    auto& stack = get_stack();
    do {
         // Blank for now
    } while ((line_entry_at_pc() == orig_line
         or line_entry_at_pc()->end_sequence)
         and line_entry_at_pc() != line_table::iterator{});
    return reason;
}
```

和单步进入一样，我们先保存程序计数器当前指向的行表条目。接着，我们为进程创建一个反汇编器（disassembler），用来判断下一条要执行的指令是不是函数调用。我们取栈的引用，并像单步进入那样循环，直到执行到达一个新的、且不是序列结束标记的行表条目。

现在我们来处理循环体。如果我们位于某个内联函数的起始处，就跳过去。如果我们位于一条调用指令上，就跳到紧跟它的那条指令。否则，我们单步执行一条指令：

```cpp
sdb::stop_reason sdb::target::step_over() {
    --snip--
    do {
         auto inline_stack = stack.inline_stack_at_pc(); ❶
         auto at_start_of_inline_frame = stack.inline_height() > 0;
         if (at_start_of_inline_frame) {
             auto frame_to_skip = inline_stack[inline_stack.size() - stack.inline_height()]; ❷
             auto return_address = frame_to_skip.high_pc().to_virt_addr();
             reason = run_until_address(return_address);
             if (!reason.is_step() ❸
                 or process_->get_pc() != return_address) {
                 return reason;
             }
         }
         else if (auto instructions = disas.disassemble(2, process_->get_pc()); ❹
             instructions[0].text.rfind("call") == 0) {
             reason = run_until_address(instructions[1].address);

           if (!reason.is_step()
               or process_->get_pc() != instructions[1].address) {
               return reason;
           }
        }
        else { ❺
            reason = process_->step_instruction();
            if (!reason.is_step()) return reason;
        }
    } while (line_entry_at_pc() == orig_line or
             line_entry_at_pc()->end_sequence);
    --snip--
}
```

我们计算内联栈 ❶，并判断它是否包含任何内联帧；如果有，再判断我们是否位于其中一个的起始处。如果是，我们就跳到调试器当前当作「当前帧」来追踪的那个帧正下方的那个内联帧。我们弄清楚要跳过哪一帧 ❷，算出内联代码的末尾，然后运行到那个地址。如果进程因为别的原因停下了 ❸（比如内联函数内部设了断点），我们就报告这个情况。

这种跳过内联帧的实现，在大多数未优化代码的场景下都能工作，但控制流在内联块执行完之后，未必一定会命中内联块紧后面的那条指令。生产级调试器会去查找内联块里的任何分支指令，如果找到，就会在内联函数程序计数器范围内的每一条分支指令处下断点，一步步走完内联块，直到程序离开内联函数的程序计数器范围。这种做法要复杂得多，所以我在这里选择了更简单的方案。

如果我们不在内联帧的起始处，就检查是否需要改为跳过一条调用指令 ❹。我们在当前程序计数器处反汇编两条指令。我们需要两条指令，因为我们要知道两件事：当前指令是不是函数调用，以及下一条指令的地址，这样我们才能在那里下断点。

如果第一条指令以 "call" 开头，我们就运行到第二条指令的地址。同样，如果进程因为别的原因停下了，我们立即停止单步并返回那个原因。如果第一条指令不以 "call" 开头、且我们也不在内联帧上 ❺，我们就单步执行一条指令。到这里，单步跳过就完成了，可以继续看单步跳出。

#### 单步跳出

单步跳出（step out）和另外两种单步算法有点不一样。它不是持续单步，而是让进程一直运行，直到当前执行函数的返回地址（return address）。我们怎么计算返回地址呢？这有点棘手。

回想第 2 章讨论过的简化版 x64 栈：每个栈帧都包含当前函数的返回地址。但是，在程序运行期间，并不清楚返回地址到底在栈上的哪个确切位置。我们主要有两种办法弄清楚它。

更稳妥地确定这个位置的途径，是解析 DWARF 中关于调用帧（call frame）的信息。虽然解析 DWARF 是解决这个问题的稳妥办法，但它也相当复杂。我们会在第 16 章实现完整的栈回溯时再做这件事。

在本节，我教你简单办法，它依赖于在构建待调试程序时使用特定的编译器选项。如果你用 `-fno-omit-frame-pointer` 编译这个调试器程序，当前执行函数的帧基址（frame base）会存进 `rbp` 寄存器，而调用方函数的帧基址存在栈上、紧挨在返回地址之后、局部变量之前。一个栈帧的帧基址，就是紧接在保存的返回地址之后的那个内存地址。**图 14-1** 展示了一个函数用 `-fno-omit-frame-pointer` 编译时、简化版 x64 栈的样子。

**图 14-1：带有基址指针的简化版 x64 栈**

```
                              Parameters

                            Return address    give_cat_attention
                                              stack frame
void pet_cat(cat c);        Saved rbp

void give_cat_attention(cat c) {
    --snip--                 Local variables
    pet_cat(c);
    --snip--
}

                              Parameters

                            Return address
                                              pet_cat
                            Saved rbp         stack frame
                  rbp

                            Local variables
```

`rbp` 寄存器指向的，是当前执行函数的返回地址紧后面的那个内存位置，所以要想弄清楚该在哪里下断点来单步跳出，我们只需要读出当前 `rbp` 值上方 8 字节的内存。如果我们位于某个内联函数内部，则改为找出内联块的末尾地址。有了这些知识，我们现在就能实现单步跳出了：

```cpp
#include <libsdb/bit.hpp>

sdb::stop_reason sdb::target::step_out() {
    auto& stack = get_stack();
    auto inline_stack = stack.inline_stack_at_pc();
    auto has_inline_frames = inline_stack.size() > 1;
    auto at_inline_frame = stack.inline_height() < inline_stack.size() - 1;

    if (has_inline_frames and at_inline_frame) {
        auto current_frame = inline_stack[inline_stack.size() - stack.inline_height() - 1];
        auto return_address = current_frame.high_pc().to_virt_addr();
        return run_until_address(return_address);
    }

    auto frame_pointer = process_->get_registers()
        .read_by_id_as<std::uint64_t>(register_id::rbp);

    auto return_address = process_->read_memory_as<std::uint64_t>(
        virt_addr{ frame_pointer + 8 });

    return run_until_address(virt_addr{ return_address });
}
```

我们先取当前的内联栈。如果我们找到的帧多于一个，且当前的 `inline_height` 没有指向最外层帧，那我们面对的就是一个内联帧，应该单步到它的末尾。为此，我们取出当前帧，算出它的范围末尾（作为一个虚拟地址），然后运行到那个地址，并返回停止原因。注意，这里和单步跳出里跳过内联函数时同样的注意事项也成立：在控制流不命中内联块紧后面那条指令的情况下，这个办法不奏效。

如果我们不在内联帧上，就改为从栈上读返回地址。我们读出 `rbp` 寄存器的当前值，读出它上方 8 字节的内存，并把结果转换成一个整数。这个整数就是当前函数的返回地址，我们把它传给 `run_until_address` 来完成单步跳出操作。

这个算法有一个会失效的地方：如果程序停在某个至少一层深的递归函数内部。那种情况下，试图单步跳出实际上可能单步进入另一次函数调用，因为返回地址可能被一次递归调用命中。我们会在第 16 章实现栈回溯时处理这种情况。

#### 将单步暴露给用户

三种单步操作都完成后，我们可以给调试器的用户界面加上对应的命令。我们将支持以下单步命令：`next` 用来做单步跳过；`finish` 用来做单步跳出；`step` 用来做单步进入；`stepi` 用来做指令级单步。

修改已有的 `step` 命令，并在 `sdb/tools/sdb.cpp` 中加入新命令：

```cpp
namespace {
    void handle_command(std::unique_ptr<sdb::target>& target,
          std::string_view line) {
        --snip--
        else if (is_prefix(command, "next")) {
            auto reason = target->step_over();
            handle_stop(*target, reason);
        }
        else if (is_prefix(command, "finish")) {
            auto reason = target->step_out();
            handle_stop(*target, reason);
        }
        else if (is_prefix(command, "step")) {
            auto reason = target->step_in();
            handle_stop(*target, reason);
        }
        else if (is_prefix(command, "stepi")) {
            auto reason = process->step_instruction();
            handle_stop(*target, reason);
        }
        --snip--
    }
}
```

这些命令在 `target` 或 `process` 上调用相应的函数，然后调用 `handle_stop` 把停止情况报告给用户。我们也更新一下帮助信息，把这些命令记录进去：

```cpp
namespace {
    void print_help(const std::vector<std::string>& args) {
         if (args.size() == 1) {
             std::cerr << R"(Available commands:
                   breakpoint - Commands for operating on breakpoints
                   catchpoint - Commands for operating on catchpoints
                   continue     - Resume the process
                   disassemble - Disassemble machine code to assembly
                   finish       - Step-out
                   memory       - Commands for operating on memory
                   next         - Step-over
                   register     - Commands for operating on registers
                   step         - Step-in
                   stepi        - Single instruction step
                   watchpoint   - Commands for operating on watchpoints
        )";
         }
         --snip--
     }
}
```

单步的实现到此完成，接下来看断点。

### 源码级断点

设置源码级断点一般需要我们做两件事：把源码级请求解析成一组内存地址，并在所有这些地址上设置断点位点（breakpoint site）。

例如，如果用户请求在 `pet_cat` 函数上设断点，我们必须先找到当前程序里每个 `pet_cat` 函数起始处的地址，然后在每个地址上设置断点位点。另一方面，如果用户请求在 `cat_petting.cpp` 第 42 行设断点，我们就应该找到对应那一行的内存地址，并为它创建一个断点位点。

我们来创建一个新的 `sdb::breakpoint` 类型来表示断点，然后用继承来创建对应于不同断点种类的类型：

- `sdb::function_breakpoint`：设在函数名上的断点
- `sdb::line_breakpoint`：设在某个源文件某一行上的断点
- `sdb::address_breakpoint`：设在某个虚拟内存地址上的断点

最后这种类型本质上就对应一个 `sdb::breakpoint_site`，但有一个统一的处理断点的接口会让我们的日子好过些。先在 `sdb/include/libsdb/breakpoint.hpp` 中实现 `sdb::breakpoint`：

```cpp
#ifndef SDB_BREAKPOINT_HPP
#define SDB_BREAKPOINT_HPP

#include <cstdint>
#include <cstddef>
#include <string>
#include <libsdb/stoppoint_collection.hpp>
#include <libsdb/breakpoint_site.hpp>
#include <libsdb/types.hpp>

namespace sdb {
    class target;

    class breakpoint {
    public:
     ❶ virtual ~breakpoint() = default;

     ❷ breakpoint() = delete;
        breakpoint(const breakpoint&) = delete;
        breakpoint& operator=(const breakpoint&) = delete;

     ❸ using id_type = std::int32_t;
        id_type id() const { return id_; }

        void enable();
        void disable();

        bool is_enabled() const { return is_enabled_; }
        bool is_hardware() const { return is_hardware_; }
        bool is_internal() const { return is_internal_; }

     ❹ virtual void resolve() = 0;

     ❺ /*?*/ breakpoint_sites() { return breakpoint_sites_; }

    protected:
        friend target;
     ❻ breakpoint(
            target& tgt, bool is_hardware = false, bool is_internal = false);

        id_type id_;
        target* target_;
        bool is_enabled_ = false;
        bool is_hardware_ = false;
        bool is_internal_ = false;
        /*?*/ breakpoint_sites_;
        breakpoint_site::id_type next_site_id_ = 1;
    };
}
#endif
```

因为 `sdb::breakpoint` 是为继承而设计的，我们给它声明了一个虚析构函数 ❶。这样，任何时候一个派生类型通过 `sdb::breakpoint` 的指针被删除时，它也会调用派生类的析构函数。

和断点位点一样，断点应当是唯一的，而且只能经由它们的管理类型（这里是 `sdb::target`）来构造。因此，我们删除了默认构造函数和拷贝操作 ❷。和断点位点一样，我们定义了一个 ID 类型 ❸、一个取回断点 ID 的函数、启用和禁用断点的函数，以及查询断点是否启用、是否是硬件断点或是内部断点的函数。

为了定制 `sdb::breakpoint` 的子类型，我们用 `resolve` 函数 ❹，它根据断点类型和传给它的参数来创建断点位点。我们用 `virtual` 关键字把它声明成虚函数，并在声明末尾加上 `= 0`，强制子类型去重写它。我们还需要一个名为 `breakpoint_sites` 的函数，用来返回某个断点解析出来的断点位点集合，但返回什么类型我们还需要再想想，所以暂时留个问号 ❺。

断点位点的 ID 应当相对于每个断点而言。也就是说，如果一个断点有三个位点，它们的 ID 就是 1、2、3，而不管还有多少别的断点位点。为了实现这个设计，我们存了一个 `next_site_id_` 成员，它决定这个断点下一个解析出来的断点位点的 ID。

我们声明了一个受保护的构造函数（不是私有的，因为我们希望派生类型能访问所有成员）❻，并声明 `sdb::target` 为友元（friend），这样它就能构造新的 `sdb::breakpoint` 对象。最后，我们定义了所有需要的成员。

#### 扩展断点位点

断点位点现在可以属于断点了，所以它们应当追踪自己的父对象，并允许父对象给它们分配 ID。在 `sdb/include/libsdb/breakpoint_site.hpp` 里，加一个 `parent_` 成员，以及一个接收父断点和位点 ID 的新构造函数：

```cpp
namespace sdb {
    class breakpoint;
    class breakpoint_site {
        --snip--
    private:
        --snip--
        breakpoint_site(
             breakpoint* parent, id_type id,
             process& proc, virt_addr address,
             bool is_hardware = false, bool is_internal = false);
        --snip--
        breakpoint* parent_ = nullptr;
    };
}
```

在 `sdb/src/breakpoint_site.cpp` 中实现这个构造函数：

```cpp
sdb::breakpoint_site::breakpoint_site(
    breakpoint* parent, id_type id,
    process& proc, virt_addr address,
    bool is_hardware, bool is_internal)
    : parent_{ parent }, id_(id),
      process_{ &proc }, address_{ address },
      is_enabled_{ false }, saved_data_{},
      is_hardware_{ is_hardware }, is_internal_{ is_internal } {
}
```

同时在 `sdb/include/libsdb/process.hpp` 中给 `sdb::process::create_breakpoint_site` 加一个新的重载：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        breakpoint_site& create_breakpoint_site(
            breakpoint* parent, breakpoint_site::id_type id,
            virt_addr address,
            bool hardware = false, bool internal = false);
        --snip--
    };
}
```

在 `sdb/src/process.cpp` 中实现这个重载：

```cpp
sdb::breakpoint_site&
sdb::process::create_breakpoint_site(
      breakpoint* parent, breakpoint_site::id_type id, virt_addr address,
      bool hardware, bool internal) {
    if (breakpoint_sites_.contains_address(address)) {
        error::send("Breakpoint site already created at address " +
            std::to_string(address.addr()));
    }
    return breakpoint_sites_.push(
        std::unique_ptr<breakpoint_site>(
            new breakpoint_site(
                parent, id, *this, address, hardware, internal)));
}
```

这个函数确保那个地址上还没有断点位点，然后新建一个，把全部参数转发出去，并把它压进 `breakpoint_sites_` 集合。接下来，我们要决定在 `sdb::breakpoint` 内部用什么类型来存放 `breakpoint_sites_`。

#### 确定断点位点的类型

要存放一个断点解析出来的断点位点，你一开始可能想用第 9 章写的 `sdb::stoppoint_collection` 类型。然而，这样做会带来一个问题：`sdb::stoppoint_collection` 拥有它存放的停止点（stop point），以 `std::unique_ptr` 对象的形式持有。我们想要的，反而是持有存放在 `sdb::process` 对象内部的、已有的 `sdb::breakpoint_site` 对象的非拥有（non-owning）指针。

这样我们就能集中管理所有断点位点，并确保我们不会（举例来说）试图创建两个指向同一个断点位点的断点——那会成为数据损坏的温床。

我们不需要为此写一个全新的类型；我们可以扩展 `sdb::stoppoint_collection`，让它同时支持拥有和非拥有两种策略。我们给 `sdb::stoppoint_collection` 加一个模板参数，指示它应该拥有自己的停止点，还是只引用存放在别处的停止点。编辑 `sdb/include/libsdb/stoppoint_collection.hpp` 文件：

```cpp
namespace sdb {
    template <class Stoppoint, bool Owning = true>
    class stoppoint_collection {
        --snip--
    };
}
```

我们加了一个叫 `Owning` 的模板参数，默认值为 `true`。现在我们需要对存储的类型，以及 `push` 函数接受的参数类型做一些改动：

```cpp
#include <type_traits>

namespace sdb {
    template <class Stoppoint, bool Owning = true>
    class stoppoint_collection {
    public:
     ❶ using pointer_type = std::conditional_t<Owning,
            std::unique_ptr<Stoppoint>,
            Stoppoint*>;

     ❷ Stoppoint& push(pointer_type bs);
        --snip--

    private:
     ❸ using points_t = std::vector<pointer_type>;
        --snip--
    };
}
```

我们先引入一个叫 `pointer_type` 的成员类型。这个类型用了 `std::conditional_t`，它本质上是一个在编译期运行的 if 语句 ❶。如果第一个参数（`Owning`）为 `true`，那么 `pointer_type` 就是 `std::unique_ptr<Stoppoint>` 的别名；否则，它就是 `Stoppoint*` 的别名。我们把 `push` 函数更新为接受正确指针类型的参数 ❷，并把 `points_t` 更新为存放这种指针类型的向量 ❸。

借助模板的威力，成员函数的实现无需任何改动就能工作，但我们需要更新它们的签名。例如，`contains_id` 以前是这样的签名：

```cpp
template <class Stoppoint>
bool stoppoint_collection<Stoppoint>::contains_id(
      typename Stoppoint::id_type id) const {
    --snip--
}
```

因为加了新的模板参数，我们需要把模板参数更新成这样：

```cpp
template <class Stoppoint, bool Owning>
bool stoppoint_collection<Stoppoint,Owning>::contains_id(
      typename Stoppoint::id_type id) const {
    --snip--
}
```

加一个 `bool Owning` 模板参数，并把 `Owning` 作为模板实参提供给 `stoppoint_collection`。你需要对每个成员函数都做同样的调整。这有点繁琐，但可以在编辑器里跑一次查找替换快速搞定。例如，把整个文件里的 `<class Stoppoint>` 和 `stoppoint_collection<Stoppoint>` 替换成 `<class Stoppoint, bool Owning>` 和 `stoppoint_collection<Stoppoint,Owning>`。也别忘了像下面这样改掉 `push` 参数类型的定义：

```cpp
template <class Stoppoint, bool Owning>
Stoppoint&
stoppoint_collection<Stoppoint,Owning>::push(
     ❶ pointer_type bs) {
    --snip--
}
```

我们把参数 ❶ 更新成 `pointer_type`，而不是 `std::unique_ptr<Stoppoint>`。`sdb::stoppoint_collection` 类型现在可以在 `sdb::breakpoint` 内部使用了。

更新 `sdb/include/libsdb/breakpoint.hpp` 里的 `breakpoint_sites` 成员函数和 `breakpoint_sites_` 数据成员。同时加上 `stoppoint_collection` 用到的 `at_address` 和 `in_range` 成员函数，这样用户就能存放一个 `stoppoint_collection<breakpoint>`。最后，给 `breakpoint_sites` 加一个 `const` 重载：

```cpp
namespace sdb {
    class breakpoint {
    public:
        --snip--
        stoppoint_collection<breakpoint_site, false>&
        breakpoint_sites() { return breakpoint_sites_; }
        const stoppoint_collection<breakpoint_site, false>&
        breakpoint_sites() const { return breakpoint_sites_; }

        bool at_address(virt_addr addr) const {
            return breakpoint_sites_.contains_address(addr);
        }
        bool in_range(virt_addr low, virt_addr high) const {
            return !breakpoint_sites_.get_in_region(low, high).empty();
        }

    protected:
        --snip--
        stoppoint_collection<breakpoint_site, false> breakpoint_sites_;
    };
}
```

我们用 `stoppoint_collection<breakpoint_site, false>` 作为 `breakpoint_sites_` 的类型，传 `false` 让这个集合变成非拥有的。代码库里 `sdb::stoppoint_collection` 的其他用法都不需要修改，因为我们把第二个参数默认成了 `true`。`at_address` 和 `in_range` 的实现检查：这个断点解析出来的断点位点中，是否至少有一个位于请求的地址上、或位于请求的范围内。

#### 实现断点函数

现在我们可以实现 `sdb::breakpoint` 的成员函数了。它们应当负责构造、启用、禁用和解析断点。新建一个文件 `sdb/src/breakpoint.cpp`，内容如下：

```cpp
#include <libsdb/breakpoint.hpp>
#include <libsdb/target.hpp>

namespace {
 ❶ auto get_next_id() {
        static sdb::breakpoint::id_type id = 0;
        return ++id;
    }
}

sdb::breakpoint::breakpoint(
    target& tgt, bool is_hardware, bool is_internal)
    : target_{ &tgt }, is_hardware_{ is_hardware },
      is_internal_{ is_internal } {
 ❷ id_ = is_internal ? -1 : get_next_id();
}

void sdb::breakpoint::enable() {
    is_enabled_ = true;
    breakpoint_sites_.for_each([](auto& site) { site.enable(); });
}

void sdb::breakpoint::disable() {
    is_enabled_ = false;
    breakpoint_sites_.for_each([](auto& site) { site.disable(); });
}
```

我们处理和 `sdb::breakpoint_site` 里一样的方式来处理 ID：写一个 `get_next_id` 函数 ❶，它带一个局部静态 ID，每次调用都递增，然后只要这个断点不是内部的 ❷，就在构造函数里调用它。`enable` 和 `disable` 函数彼此相似：它们都把 `is_enabled_` 成员设成对应的值，然后对存放的集合里每一个断点位点调用 `.enable` 或 `.disable`。把这个文件加进 `sdb/src/CMakeLists.txt`：

```cmake
add_library(libsdb ... breakpoint.cpp)
```

基断点类型完成了。复杂度在子类型里。

#### 创建断点子类型

回想一下，我们要支持三种断点：函数、行和地址。我们为每种都创建类型，先从 `function_breakpoint` 开始。在 `sdb/include/libsdb/breakpoint.hpp` 中定义这三个类型：

```cpp
namespace sdb {
    class function_breakpoint : public breakpoint {
    public:
        void resolve() override;
        std::string_view function_name() const { return function_name_; }

    private:
        friend target;
        function_breakpoint(
             target& tgt, std::string function_name,
             bool is_hardware = false, bool is_internal = false)
             : breakpoint(tgt, is_hardware, is_internal)
             , function_name_(std::move(function_name)) {
             resolve();
        }
        std::string function_name_;
    };
}
```

我们用 `: public breakpoint` 语法把 `sdb::function_breakpoint` 声明为 `breakpoint` 的派生类型。我们需要实现一个自定义的 `resolve` 函数，所以声明它并标成 `override`。把它标成 `override` 并非完全必要，但这样做能帮助编译器更容易地诊断我们犯的任何错误，并且表明我们的意图。

`function_breakpoint` 类型在构造时存下传给它的函数名，所以我们写一个成员函数来取回这个名字，以及一个成员来保存它。因为 `sdb::target` 始终负责构造这个类型，我们把构造函数声明为私有的，并让 `target` 成为友元。构造函数用给定的 `target` 调用 `breakpoint` 的基类构造函数，保存函数名，然后调用 `resolve` 来初始化这个断点的断点位点。

在实现 `resolve` 之前，我们先定义另外两个断点类型。它们非常相似，只是根据要存的数据提供不同的成员：

```cpp
#include <filesystem>

namespace sdb {
    class line_breakpoint : public breakpoint {
    public:
        void resolve() override;
        const std::filesystem::path file() const { return file_; }
        std::size_t line() const { return line_; }

    private:
        friend target;
        line_breakpoint(target& tgt,
            std::filesystem::path file,
            std::size_t line,
            bool is_hardware = false,
            bool is_internal = false)
            : breakpoint(tgt, is_hardware, is_internal), file_(std::move(file)), line_(line) {
            resolve();
        }
        std::filesystem::path file_;
        std::size_t line_;
    };

    class address_breakpoint : public breakpoint {
    public:
        void resolve() override;
        virt_addr address() const { return address_; }
    private:
        friend target;
        address_breakpoint(
            target& tgt, virt_addr address,
            bool is_hardware = false, bool is_internal = false)
            : breakpoint(tgt, is_hardware, is_internal), address_(address) {
            resolve();
        }
        virt_addr address_;
    };
}
```

`line_breakpoint` 类型存一个它要设在其上的文件路径，以及期望的行号。`address_breakpoint` 类型改为存一个地址。

现在我们来处理 `resolve` 函数，它们为一个断点创建断点位点。`address_breakpoint` 版本最简单，我们先从它开始。在 `sdb/src/breakpoint.cpp` 里实现：

```cpp
void sdb::address_breakpoint::resolve() {
    if (breakpoint_sites_.empty()) {
        auto& new_site = target_->get_process()
            .create_breakpoint_site(
                this, next_site_id_++, address_, is_hardware_, is_internal_);
        breakpoint_sites_.push(&new_site);
        if (is_enabled_) new_site.enable();
    }
}
```

如果我们还没解析过这个断点，就在给定地址上新建一个断点位点，并在 `breakpoint_sites_` 成员里存一个指向它的指针。我们还要把 `next_site_id_` 成员递增，这样后续的断点位点就会拿到更大的 ID。目前，我们只在构造时解析一次断点，但在第 17 章，我们会实现共享库追踪，那时就需要在每次加载新的共享库时重新解析断点。因此，如果这个断点已经被标记为启用，我们就启用这个新断点位点。

我们接着看 `function_breakpoint`，它更复杂一些。我们需要找到我们感兴趣函数的 DIE，然后沿着那些函数的函数序言之后设置断点位点。如果 ELF 文件的 DWARF 信息不够用，我们就退回到 ELF 符号表来解析断点。我们给 `sdb::target` 加一个 `find_functions` 函数来实现这个行为。在 `sdb/include/libsdb/target.hpp` 中声明：

```cpp
namespace sdb {
    class target {
    public:
        --snip--
        struct find_functions_result {
            std::vector<die> dwarf_functions;
            std::vector<std::pair<const elf*, const Elf64_Sym*>> elf_functions;
        };
        find_functions_result find_functions(std::string name) const;
        --snip--
    };
}
```

这个函数返回一个结构体，里面包着为给定名字找到的 DWARF DIE 和 ELF 符号。眼下我们在每次调用时只填其中一种，但在第 17 章支持共享库时，有些 ELF 文件可能有 DWARF 信息，有些可能没有。正因如此，我们让这个值是一个结构体，而不是联合体（union）或 `std::variant`。在 `sdb/src/target.cpp` 里实现这个函数：

```cpp
sdb::target::find_functions_result
sdb::target::find_functions(std::string name) const {
    find_functions_result result;

    auto dwarf_found = elf_->get_dwarf().find_functions(name);
    if (dwarf_found.empty()) {
        auto elf_found = elf_->get_symbols_by_name(name);
        for (auto sym : elf_found) {
            result.elf_functions.push_back(std::pair{ elf_.get(), sym });
        }
    }
    else {
        result.dwarf_functions.insert(
            result.dwarf_functions.end(),
            dwarf_found.begin(), dwarf_found.end());
    }

    return result;
}
```

我们初始化一个 `find_functions_result` 实例来保存取回的 DWARF 数据。在那些信息里，我们尝试定位函数，把它们插入 `result` 对象。如果什么函数都没找到，我们就改去 ELF 符号表里查找，然后把它们压进 `result` 对象。最后，我们返回 `result`。

写好了这个函数，我们就可以在 `sdb/src/breakpoint.cpp` 里实现 `sdb::function_breakpoint::resolve`。我们先实现 DIE 的解析，再处理 ELF 符号：

```cpp
void sdb::function_breakpoint::resolve() {
    auto found_functions = target_->find_functions(function_name_);
    for (auto die : found_functions.dwarf_functions) {
        if (die.contains(DW_AT_low_pc) or die.contains(DW_AT_ranges)) {
            file_addr addr;
            if (die.abbrev_entry()->tag == DW_TAG_inlined_subroutine) { ❶
                addr = die.low_pc();
            }
            else { ❷
                auto function_line = die.cu()->lines()
                    .get_entry_by_address(die.low_pc());
                ++function_line;
                addr = function_line->address;
            }
            auto load_address = addr.to_virt_addr(); ❸

            if (!breakpoint_sites_.contains_address(load_address)) {
                auto& new_site = target_->get_process()
                    .create_breakpoint_site(
                        this, next_site_id_++, load_address, is_hardware_, is_internal_);

                breakpoint_sites_.push(&new_site);
                if (is_enabled_) new_site.enable();
            }
      }
    }
```

我们遍历所有匹配给定名字的 DIE。如果我们能取到函数的起始地址，就尝试解析函数序言之后的第一条指令。如果函数被内联了 ❶，它就没有函数序言，所以我们在函数起始处设断点。否则，我们找到函数起始对应的行表条目，然后把得到的迭代器往前推，找出指向函数序言之后第一条指令的那条条目 ❷。因为我们刚算出来的地址是文件地址而不是虚拟地址，我们计算这条指令被加载到了哪里 ❸，然后如果那里还没有断点位点，就创建一个。

现在我们可以实现 ELF 符号的解析，它更简单：

```cpp
      --snip--
      for (auto sym : found_functions.elf_functions) {
          auto file_address = file_addr{ *sym.first, sym.second->st_value };
          auto load_address = file_address.to_virt_addr();
          if (!breakpoint_sites_.contains_address(load_address)) {
              auto& new_site = target_->get_process().create_breakpoint_site(
                  this, next_site_id_++, load_address, is_hardware_, is_internal_);
              breakpoint_sites_.push(&new_site);
              if (is_enabled_) new_site.enable();
          }
      }
}
```

我们遍历在 ELF 符号表里找到的函数，取出它们的文件地址并转换成加载地址。如果那里还没有断点，我们就新建一个，压进这个断点追踪的断点位点集合里，并在断点启用的前提下启用它。

最后，我们实现行断点的解析。这个函数应当找到对应给定行的指令的内存地址，可能跳过函数序言，然后在正确的加载地址上创建断点位点：

```cpp
void sdb::line_breakpoint::resolve() {
    auto& dwarf = target_->get_elf().get_dwarf();
    for (auto& cu : dwarf.compile_units()) {
        auto entries = cu->lines().get_entries_by_line(file_, line_);

        for (auto entry : entries) {
            auto& dwarf = entry->address.elf_file()->get_dwarf(); ❶
            auto stack = dwarf.inline_stack_at_address(entry->address);

            auto no_inline_stack = stack.size() == 1; ❷
            auto should_skip_prologue = no_inline_stack and ❸
                (stack[0].contains(DW_AT_ranges) or stack[0].contains(DW_AT_low_pc)) and
                stack[0].low_pc() == entry->address;
            if (should_skip_prologue) {
                ++entry; ❹
            }
            auto load_address = entry->address.to_virt_addr();
            if (!breakpoint_sites_.contains_address(load_address)) {
            auto& new_site = target_->get_process()
                .create_breakpoint_site(
                    this, next_site_id_++, load_address, is_hardware_, is_internal_);

                breakpoint_sites_.push(&new_site);
                if (is_enabled_) new_site.enable();
            }
        }
    }
}
```

我们要查的那一行可能在任何一个编译单元里，所以我们遍历能访问到的编译单元。一行代码可能关联多个条目（例如，如果这个函数被内联到了某处），所以我们为所有条目解析断点位点。注意，我们从行表条目里取 DWARF 文件，而不是用从 `target` 拿到的那个 ❶；这是为了第 17 章支持共享库。如果给定的行位于一个未被内联的函数内部 ❷，我们可能需要跳过函数序言。只要我们发现没有内联栈、函数 DIE 带有地址范围信息、且我们找到的行表条目的地址位于函数起始处 ❸，我们就跳过序言。和函数名断点一样，我们通过选取函数起始条目之后的那条行表条目来跳过序言 ❹。一旦找到了正确的行表条目，我们就计算相关文件地址的加载地址，并在还没有断点位点时新建一个。

#### 创建断点

现在所有断点类型都能解析地址了，我们需要能通过 `sdb::target` 来创建它们。就像 `sdb::process` 管理断点位点那样，`sdb::target` 也应当管理源码级断点。

给 `sdb::target` 加一个断点集合，以及创建每种断点的函数，加进 `sdb/include/libsdb/target.hpp`：

```cpp
#include <libsdb/breakpoint.hpp>

namespace sdb {
    class target {
    public:
        --snip--
        breakpoint& create_address_breakpoint(
            virt_addr address,
            bool hardware = false, bool internal = false);
        breakpoint& create_function_breakpoint(
            std::string function_name,
            bool hardware = false, bool internal = false);
        breakpoint& create_line_breakpoint(
            std::filesystem::path file, std::size_t line,
            bool hardware = false, bool internal = false);


        stoppoint_collection<breakpoint>&
        breakpoints() { return breakpoints_; }
        const stoppoint_collection<breakpoint>&
        breakpoints() const { return breakpoints_; }

    private:
        --snip--
        stoppoint_collection<breakpoint> breakpoints_;
    };
}
```

我们包含 `sdb::breakpoint` 的头文件。`create_*_breakpoint` 函数会创建请求类型的断点，并把它加进这个 `target` 管理的断点集合里。我们还加了取回断点集合的成员函数。在 `sdb/src/target.cpp` 里实现这些创建断点的函数：

```cpp
sdb::breakpoint&
sdb::target::create_address_breakpoint(
      virt_addr address, bool hardware, bool internal) {
    return breakpoints_.push(
        std::unique_ptr<address_breakpoint>(
            new address_breakpoint(
                *this, address, hardware, internal)));
}

sdb::breakpoint&
sdb::target::create_function_breakpoint(
      std::string function_name, bool hardware, bool internal) {
    return breakpoints_.push(
        std::unique_ptr<function_breakpoint>(
            new function_breakpoint(
                *this, function_name, hardware, internal)));
}

sdb::breakpoint&
sdb::target::create_line_breakpoint(
      std::filesystem::path file, std::size_t line,
      bool hardware, bool internal) {
    return breakpoints_.push(
        std::unique_ptr<line_breakpoint>(
            new line_breakpoint(
                *this, file, line, hardware, internal)));
}
```

这些函数里没什么出人意料的地方；它们只是创建包在 `std::unique_ptr` 里的请求类型断点，并压进存好的断点集合里。我们这就完整支持了断点！把它们暴露给用户吧。

#### 将断点暴露给用户

我们已经写过一些调试器用户可以运行的、用来操作断点的命令，但到目前为止，这些命令操作的是断点位点。我们必须改成交由它们操作断点，这样用户才能创建源码级断点。

在 `sdb/tools/sdb.cpp` 里，修改 `handle_command`，让它把 `target` 而不是 `process` 传给 `handle_breakpoint`：

```cpp
namespace {
    void handle_command(std::unique_ptr<sdb::target>& target,
        std::string_view line) {
        --snip--
        else if (is_prefix(command, "breakpoint")) {
            handle_breakpoint_command(*target, args);
        }
        --snip--
    }
}
```

把 `handle_breakpoint_command` 的签名改成接受 `sdb::target&`：

```cpp
void handle_breakpoint_command(sdb::target& target,
      const std::vector<std::string>& args) {
    --snip--
}
```

现在我们来更新 `list` 命令，让它的输出像下面这样：

```
sdb> break set 0x5555555551ac
sdb> break set main
sdb> break set force_inline.cpp:15
sdb> break list
Current breakpoints:
1: address = 0x5555555551ac, enabled:
    .1: address = 0x5555555551ac, enabled
2: function = main, enabled:
    .2: address = 0x5555555551a2, enabled
3: file = force_inline.cpp, line = 15, enabled:
    .3: address = 0x555555555197, enabled
    .4: address = 0x5555555551b3, enabled
```

`list` 命令应当打印每个断点，以及为那个断点解析出来的断点位点列表。

我们要写的代码比塞进现有的 `handle_breakpoint_command` 函数里理想长度要长，所以我们把它实现在一个新的 `handle_breakpoint_list_command` 函数里：

```cpp
namespace {
    void handle_breakpoint_list_command(sdb::target& target) {
        if (target.breakpoints().empty()) { ❶
            fmt::print("No breakpoints set\n");
        }
        else {
            fmt::print("Current breakpoints:\n");
            target.breakpoints().for_each([](auto& bp) { ❷
                if (bp.is_internal()) return;
                fmt::print("{}: ", bp.id());
                if (auto func_bp = dynamic_cast<sdb::function_breakpoint*>(&bp)) { ❸
                    fmt::print("function = {}", func_bp->function_name());
                }
                else if (auto line_bp = dynamic_cast<sdb::line_breakpoint*>(&bp)) { ❹
                    fmt::print("file = {}, line = {}",
                        line_bp->file().string(), line_bp->line());
                }
                else if (auto addr_bp = dynamic_cast<sdb::address_breakpoint*>(&bp)) { ❺
                    fmt::print("address = {:#x}", addr_bp->address().addr());
                }
                fmt::print(", {}:\n", bp.is_enabled() ? "enabled" : "disabled");
                bp.breakpoint_sites().for_each([&](auto& site) { ❻
                    fmt::print("    .{}: address = {:#x}, {}\n",
                    site.id(), site.address().addr(),
                    site.is_enabled() ? "enabled" : "disabled");
                    });

            });
        }
    }
}
```

如果没有设置任何断点 ❶，我们就打印一条消息告知用户。否则，我们打印每个非内部断点 ❷ 的详情，从它的 ID 开始。然后我们用 `dynamic_cast` 来弄清楚这个断点的动态类型。当我们把一个指向 `sdb::breakpoint*` 的指针动态转换成派生类型时，如果动态类型不是我们请求的那个，它应该返回指向派生类型的指针，或者返回 `nullptr`。

如果这个断点是函数断点 ❸，我们就打印函数名。如果是行断点 ❹，我们就打印文件和行号。如果是地址断点 ❺，我们就以十六进制打印地址。处理完派生断点类型之后，我们打印一个指示，表明这个断点是启用还是禁用。最后，对于这个断点解析出来的每个断点位点 ❻，我们打印它的 ID、地址，以及它是启用还是禁用。我们在 ID 前面加一个点；用户在使用 `enable`、`disable` 和 `delete` 命令时，可以用这个值来引用单个断点位点。

接下来是 `set` 命令。我们应当为这个命令支持三种形式：`break set <函数名>`、`break set <文件>:<行>`，以及 `break set 0x<地址>`。在一个新的 `handle_breakpoint_set_command` 函数里实现代码：

```cpp
namespace {
    void handle_breakpoint_set_command(
          sdb::target& target, const std::vector<std::string>& args) {
        bool hardware = false;
        if (args.size() == 4) {
            if (args[3] == "-h") hardware = true;
            else sdb::error::send("Invalid breakpoint command argument");
        }

      ❶ if (args[2].find("0x") == 0) {
            auto address = to_integral<std::uint64_t>(args[2], 16);

            if (!address) {
                fmt::print(stderr,
                    "Breakpoint command expects address in "
                    "hexadecimal, prefixed with '0x'\n");
                return;
            }

            target.create_address_breakpoint(
                sdb::virt_addr{ *address }, hardware).enable();
        }

       ❷ else if (args[2].find(':') != std::string::npos) {
             auto data = split(args[2], ':');
             auto path = data[0];
             auto line = to_integral<std::uint64_t>(data[1]);
             if (!line) {
                 fmt::print(stderr,
                     "Line number should be an integer\n");
                 return;
             }
             target.create_line_breakpoint(path, *line, hardware).enable();
         }
       ❸ else {
             target.create_function_breakpoint(args[2]).enable();
         }
       }
    }
}
```

我们先记下用户是否指定了 `-h` 标志来设置硬件断点。如果子命令参数的头两个字符是 `0x` ❶，那它一定是个地址断点。我们尝试把这个十六进制字符串转换成一个整数。如果转换失败，就打印错误。否则，我们创建一个地址断点并启用它。

如果参数不是以 `0x` 开头，但包含冒号（`:`），那它一定是个行号断点 ❷。我们按冒号把参数切分开，把行号转换成整数，然后创建断点并启用它。如果行号转换失败，我们就报告给用户。你也可以检查一下那个文件是否真的存在，但为了简洁起见我略去了这个检查。

如果断点既不是地址断点也不是行断点，那它一定是个函数断点 ❸，所以我们把它传给 `create_function_breakpoint`。同样，你可能想检查一下这个函数是否真的存在。

更新已有的 `list` 和 `set` 子命令分支，让它们调用我们刚写的这些新函数：

```cpp
                             --snip--
                             if (is_prefix(command, "list")) {
                                 handle_breakpoint_list_command(target);
                                 return;
                             }
                             --snip--
                             if (is_prefix(command, "set")) {
                                 handle_breakpoint_set_command(target, args);
                                 return;
                             }
                             --snip--
```

把那些分支里当前的内容替换成对相关函数的调用。

现在我们来处理 `enable`、`disable` 和 `delete` 命令。我们希望 `enable` 和 `disable` 命令既能作用于断点，也能作用于断点位点，让用户既能禁用特定的断点位点，也能禁用整个断点。例如，用户可以输入 `break enable 1` 来启用 ID 为 1 的断点的所有断点位点，也可以输入 `break enable 1.2` 来只启用 ID 为 1 的断点里、ID 为 2 的那个断点位点。不过，我们不支持对断点位点做 `delete`，因为这需要通知父断点，并为会被多次解析的断点（这会在第 17 章实现共享库支持时发生）做额外的簿记工作。

我们会引入一个新函数来处理这些命令，因为它们涉及相当多的代码。把 `handle_breakpoint_command` 里剩下的代码替换成对一个名为 `handle_breakpoint_toggle` 的函数的调用，我们接下来实现它：

```cpp
        --snip--
        handle_breakpoint_toggle(target, args);
```

在同一个文件里实现 `handle_breakpoint_toggle`：

```cpp
namespace {
    void handle_breakpoint_toggle(
          sdb::target& target,
          const std::vector<std::string>& args) {
        auto command = args[1];

        auto dot_pos = args[2].find('.');
        auto id_str = args[2].substr(0, dot_pos);
        auto id = to_integral<sdb::breakpoint::id_type>(id_str);
        if (!id) {
            std::cerr << "Command expects breakpoint id";
            return;
        }
        auto& bp = target.breakpoints().get_by_id(*id);

        if (dot_pos != std::string::npos) {
            auto site_id_str = args[2].substr(dot_pos + 1);
            auto site_id = to_integral<sdb::breakpoint_site::id_type>(site_id_str);
            if (!site_id) {
                std::cerr << "Command expects breakpoint site id";
                return;
            }
            if (is_prefix(command, "enable")) {
                bp.breakpoint_sites().get_by_id(*site_id).enable();
            }
            else if (is_prefix(command, "disable")) {
                bp.breakpoint_sites().get_by_id(*site_id).disable();
            }
        }
        else if (is_prefix(command, "enable")) {
            bp.enable();
        }
        else if (is_prefix(command, "disable")) {
            bp.disable();
        }
        else if (is_prefix(command, "delete")) {
            bp.breakpoint_sites().for_each([&](auto& site) {
                target.get_process().breakpoint_sites().remove_by_address(site.address());
            });
            target.breakpoints().remove_by_id(*id);
        }
    }
}
```

我们先从提供的参数里取出断点子命令。我们在给定 ID 里找点字符，从里面取出断点 ID，如果失败就打印错误，然后找到对应的断点。如果点的位置不是 `std::string::npos`，那么给的 ID 一定是某个断点位点的。我们取出断点位点 ID（点后面的那部分），如果失败就打印错误。如果命令是 `enable`，我们就启用这个断点位点；如果命令是 `disable`，就禁用这个位点。如果没有点字符，我们就应当操作断点本身。根据给的命令是什么，我们启用、禁用或删除这个断点。删除断点时，我们也把所有它的断点位点从 `sdb::process` 里移除。

调试器的用户现在可以和源码级断点交互了！在测试断点和单步之前，我们先增强调试器的用户界面，让它能打印出当前正在执行的源代码。

### 打印当前正在执行的源代码

打印当前代码的反汇编没问题，但如果用户能看到与正在执行的指令对应的源代码，调试起来会容易得多。幸运的是，有了我们实现的行表和内联支持，这很容易做到。

眼下，`handle_stop` 在打印停止原因之后会调用 `print_disassembly`。我们会加一个 `print_source` 函数，并在我们有足够信息时调用它，而不是 `print_disassembly`。这些信息来自两个地方之一。如果调试器当前正基于内联栈模拟常规的函数调用，我们就去查内联栈里相关的文件和行。否则，我们就查与当前程序计数器值对应的行表条目。在 `src/tools/sdb.cpp` 里，像下面这样修改 `handle_stop`：

```cpp
namespace {
    void handle_stop(sdb::target& target, sdb::stop_reason reason) {
        print_stop_reason(target, reason);
        if (reason.reason == sdb::process_state::stopped) {
            if (target.get_stack().inline_height() > 0) { ❶
                auto stack = target.get_stack().inline_stack_at_pc();
                auto frame = stack[stack.size() - target.get_stack().inline_height()];
                print_source(frame.file().path, frame.line(), 3);
            }
            else if (auto entry = target.line_entry_at_pc(); ❷
                entry != sdb::line_table::iterator()) {
                print_source(entry->file_entry->path, entry->line, 3);
            }
            else { ❸
                print_disassembly(
                    target.get_process(), target.get_process().get_pc(), 5);
            }
        }
    }
}
```

和之前一样，我们先打印收到的停止原因的相关信息。如果进程是因为信号而停止的，我们就打印当前的执行位置。如果 `inline_height` 大于 0，我们当前正在模拟常规的函数调用 ❶，所以我们打印当前帧的源代码信息。我们取当前内联栈，然后定位当前帧下面的那一帧。这一帧的文件和行信息会指向函数被内联进去的那个确切源代码位置。然后我们打印那个位置周围的源代码。`print_source` 的第三个参数是要打印的上下文行数。我选了三行，因为它能在不给用户控制台塞太多内容的前提下，给出合理的上下文量。

如果我们当前没有在模拟非内联的函数调用 ❷，我们就取与当前程序计数器值对应的行表条目。如果我们收到的不是结束迭代器，这条条目就是有效的，于是我们打印那个位置周围的源代码。否则 ❸，我们没有足够信息来打印源代码，所以改为打印反汇编。

现在我们可以实现 `print_source` 了。这个函数相当长，所以我们分步走。在 `sdb/tools/sdb.cpp` 里开始写它：

```cpp
#include <fstream>
#include <filesystem>
#include <cmath>

namespace {
    void print_source(
          const std::filesystem::path& path, std::uint64_t line,
        std::uint64_t n_lines_context) {
        std::ifstream file{ path.string() };

        auto start_line = line <= n_lines_context ? 1 : line - n_lines_context;
        auto end_line = line + n_lines_context + 1;
```

我们先根据给定路径创建一个 `std::ifstream`，它会打开文件并准备好读取。然后我们根据给定行号和请求的上下文量，计算要打印的起始和结束行号。我们给源代码行从 1 开始编号。起始行绝不该小于 1，所以如果开始的那一行小于或等于要给的上下文行数，我们就直接把起始行设成 1。对于结束行，我们用当前行后一行，再加上请求的上下文行数。稍后我们会处理结束行落在文件范围之外的可能。

确定起始和结束行之后，我们丢弃出现在要找的起始行之前的任何源代码：

```cpp
                           --snip--
                           char c{};
                           auto current_line = 1u;
                           while (current_line != start_line && file.get(c)) {
                               if (c == '\n') {
                                   ++current_line;
                               }
                           }
```

我们循环，不断地读字符。每读到一个换行符，当前行就加一。当当前行等于想要的起始行时，我们就终止循环，因为我们已经准备好打印源代码了。

我们想在每一行源代码之前打印行号，并在当前正在执行的那一行开头打印一个小箭头（`>`）。我们会在几个地方重复这个过程，所以把做这件事的代码抽成一个 lambda 函数：

```cpp
                           --snip--
                           auto print_line_start = [&](auto current_line) {
                               auto fill_width = static_cast<int>(
                                   std::floor(std::log10(end_line))) + 1;
                               auto arrow = current_line == line ? ">" : " ";
                               fmt::print("{} {:>{}} ", arrow, current_line, fill_width);
                           };
```

这里的计算有点微妙。行号应该都等宽，这样它们才不会让源代码错位。例如，输出应该像这样：

```
 8 pet_cat();
 9 put_cat_to_bed();
10 contemplate_life();
```

我们想避免下面这样、把代码错误缩进的情况：

```
8 pet_cat();
9 put_cat_to_bed();
10 contemplate_life();
```

不过，我们也不应该随意设置行号的宽度。如果我们最后打印了一个 10000 行的源文件，却把数字对齐到 4 个字符宽，代码就会错位。另一方面，如果我们决定把数字对齐到 6 个字符宽，却只打印最多 100 行的源文件，那就浪费了很多空间。

所以，我们通过算出结束行格式化成字符串后的字符长度来计算一个填充宽度。`std::floor(std::log10(end_line)) + 1` 这个表达式就算出了它。如果你不熟悉对数这种用法，可以把它想成「这个数能被 10 除几次」。

如果源代码里的当前行等于传给 `print_source` 的当前行，我们就输出一个箭头；否则输出一个空格。接下来，我们用一个嵌套的格式说明符来生成文本。在 `"{} {:>{}} "` 里，一个箭头或空格会替换第一对花括号，填充宽度会替换第二对里内层的那组，当前行号会替换第二对里外层的那组，并带上必要的空白。这个说明符应当能正确地把行号格式化成合理的宽度。

有了这个辅助函数，我们就可以打印源代码了：

```cpp
        --snip--
        print_line_start(current_line);
        while (current_line <= end_line && file.get(c)) {
            std::cout << c;
            if (c == '\n') {
                ++current_line;
                print_line_start(current_line);
            }
        }

        std::cout << std::endl;
    }
}
```

我们先打印当前行的行起始信息。然后，我们持续读字符，直到到达前面算出的结束行，或文件里没有剩余内容。我们输出读到的每个字符。如果读到换行符，当前行就加一，并打印新行的行起始信息。最后，我们再输出一个换行符，并用 `std::endl` 冲刷流，让它立刻输出到控制台。

最后，我们在 `print_stop_reason` 里打印文件名、行号和源代码函数。消息大致应该像这样：

```
Process 2544 stopped with signal TRAP at 0x5555555551a2,
force_inline.cpp:4 (main) (breakpoint 1)
```

我们给 `sdb::target` 加一个 `function_name_at_address` 函数，用来取回给定程序计数器值的函数名。在 `sdb/include/libsdb/target.hpp` 中声明：

```cpp
namespace sdb {
    class target {
    public:
        --snip--
        std::string function_name_at_address(
            virt_addr address) const;
        --snip--
    };
}
```

我们返回 `std::string` 而不是 `std::string_view`，因为第 17 章里我们会用定义它的 ELF 文件来进一步限定函数名，所以我们不能只返回一个已有字符串的视图。在 `sdb/src/target.cpp` 里实现这个函数：

```cpp
#include <cxxabi.h>

std::string sdb::target::function_name_at_address(
      virt_addr address) const {
    auto file_address = address.to_file_addr(*elf_);
    auto obj = file_address.elf_file();
    if (!obj) return "";

    auto func = obj->get_dwarf().function_containing_address(file_address);
    if (func and func->name()) {
        return std::string{*func->name()};
    }
    else if (auto elf_func = obj->get_symbol_containing_address(file_address);
        elf_func and ELF64_ST_TYPE(elf_func.value()->st_info) == STT_FUNC) {
        auto elf_name = std::string{ obj->get_string(elf_func.value()->st_name) };
        return abi::__cxa_demangle(elf_name.c_str(), nullptr, nullptr, nullptr);
    }
    return "";
}
```

我们尝试找出包含程序计数器（作为文件地址）的函数 DIE。如果这个 DIE 存在且有名字属性，我们就返回这个名字。否则，我们沿用和 `get_signal_stop_reason` 里相同的过程：我们去找包含当前程序计数器偏移的 ELF 符号，如果找到一个函数符号，就对它做解码（demangle）并返回。如果没找到相关的 ELF 符号，我们就没有足够信息拿到函数名，于是返回一个空字符串。

现在我们可以在 `get_signal_stop_reason` 里用这个函数了。修改 `sdb/tools/sdb.cpp` 里已有的代码：

```cpp
namespace {
    std::string get_signal_stop_reason(
          const sdb::target& target, sdb::stop_reason reason) {
        auto& process = target.get_process();
        auto pc = process.get_pc();
        std::string message = fmt::format("stopped with signal {} at {:#x}",
            sigabbrev_np(reason.info), pc.addr());

        auto line = target.line_entry_at_pc();
        if (line != sdb::line_table::iterator()) {
            auto file = line->file_entry->path.filename().string();
            message += fmt::format(", {}:{}", file, line->line);
        }

        auto func_name = target.function_name_at_address(pc);
        if (func_name != "") {
            message += fmt::format(" ({})", func_name);
        }

        if (reason.info == SIGTRAP) {
            message += get_sigtrap_info(process, reason);
        }

        return message;
    }
}
```

我们加了一个 `pc` 变量，这样我们只需调用一次 `get_pc`。"stopped with signal ..." 消息保持不变。算出这条消息之后，我们找到当前程序计数器值处的行表条目。如果我们拿到的不是空迭代器，就把那条条目里的文件和行号追加进消息。

接下来，我们调用刚写的 `function_name_at_address` 函数取回函数名。只要确实拿到了一个，我们就把它加进消息。最后，像以前一样把 SIGTRAP 信息追加进消息，然后返回。现在，停在断点处应该会打印出像下面这样的源代码信息：

```
sdb> break set main
sdb> c
Process 2897 stopped with signal TRAP at 0x5555555551a2,
force_inline.cpp:4 (main) (breakpoint 1)

  15 }
  17 int main() {
> 18     c();
  19 }
sdb>
```

我们的工具开始表现得像个真正的源码级调试器了！在进入栈回溯之前，我们先测试一下代码。

### 测试

我们会以和编写这些功能相反的顺序来测试代码。这是因为函数断点会让单步例程更好测试。

#### 断点

要测试源码级断点，我们写一个涉及重载函数的短程序。在 `sdb/test/targets/overloaded.cpp` 新建一个文件，内容如下：

```cpp
#include <string>
#include <iostream>

void print_type(int) {
    std::cout << "int";
}

void print_type(double) {
    std::cout << "double";
}

void print_type(std::string) {
    std::cout << "string";
}

int main() {
    print_type(0);
    print_type(1.4);
    print_type("hello");
}
```

我们写了三个 `print_type` 的重载，打印它们被调用时所用参数的类型。在 `sdb/test/targets/CMakeLists.txt` 里为这个程序加一个目标：

```cmake
add_test_cpp_target(overloaded)
```

我们先跑一些手动测试，再把它们自动化。用 sdb 启动 `overloaded`，在 `overloaded.cpp` 第 17 行设断点，然后 `continue`。进程应该停在指定的那一行：

```
sdb> break set overloaded.cpp:17
sdb> c
Process 438 stopped with signal TRAP at 0x5555555564a9,
overloaded.cpp:17 (main) (breakpoint 1)
  14 }
  16 int main() {
> 17     print_type(0);
  18     print_type(1.4);
  19     print_type("hello");
  20 }
```

在 `print_type` 上设断点，列出断点，并禁用地址最低的那个重载（很可能是 `int` 重载）的断点位点。你应该创建了三个断点位点，而且禁用应当生效：

```
sdb> break set print_type
sdb> break list
Current breakpoints:
1: file = overloaded.cpp, line = 17, enabled:
    .1: address = 0x5555555564a9, enabled
2: function = print_type, enabled:
    .1: address = 0x555555556418, enabled
    .2: address = 0x555555556445, enabled
    .3: address = 0x555555556471, enabled
sdb> break disable 2.1
sdb> break list
Current breakpoints:
1: file = overloaded.cpp, line = 17, enabled:
    .1: address = 0x5555555564a9, enabled
2: function = print_type, enabled:
    .1: address = 0x555555556418, disabled
    .2: address = 0x555555556445, enabled
    .3: address = 0x555555556471, enabled
```

把进程 `continue` 三次。程序应该停在 `print_type` 两个不同的重载上，然后终止：

```
sdb> c
Process 438 stopped with signal TRAP at 0x555555556445,
overloaded.cpp:9 (print_type) (breakpoint 3)
   6 }
   8 void print_type(double) {
> 9      std::cout << "double";
  10 }
  12 void print_type(std::string) {
  13     std::cout << "string";
sdb> c
Process 438 stopped with signal TRAP at 0x555555556471,
overloaded.cpp:13 (print_type) (breakpoint 4)
  10 }
  12 void print_type(std::string) {
> 13     std::cout << "string";
  14 }
  16 int main() {
  17     print_type(0);
sdb> c
intdoublestringProcess 438 exited with status 0
```

现在我们把这个测试自动化。在 `sdb/test/tests.cpp` 里新建一个测试用例：

```cpp
#include <libsdb/target.hpp>

TEST_CASE("Source-level breakpoints", "[breakpoint]") {
    auto dev_null = open("/dev/null", O_WRONLY);
    auto target = target::launch("targets/overloaded", dev_null);
    auto& proc = target->get_process();

    target->create_line_breakpoint("overloaded.cpp", 17).enable();

    proc.resume();
    proc.wait_on_signal();

    auto entry = target->line_entry_at_pc();
    REQUIRE(entry->file_entry->path.filename() == "overloaded.cpp");
    REQUIRE(entry->line == 17);

    auto& bkpt = target->create_function_breakpoint("print_type");
    bkpt.enable();

    sdb::breakpoint_site* lowest_bkpt = nullptr;
    bkpt.breakpoint_sites().for_each([&lowest_bkpt](auto& site) {
        if (lowest_bkpt == nullptr or site.address().addr() < lowest_bkpt->address().addr()) {
            lowest_bkpt = &site;
        }
    });

    lowest_bkpt->disable();

    proc.resume();
    proc.wait_on_signal();

    REQUIRE(target->line_entry_at_pc()->line == 9);

    proc.resume();
    proc.wait_on_signal();

    REQUIRE(target->line_entry_at_pc()->line == 13);

    proc.resume();
    auto reason = proc.wait_on_signal();

    REQUIRE(reason.reason == sdb::process_state::exited);
    close(dev_null);
}
```

我们用把 stdout 重定向到 `/dev/null` 的方式启动目标，并在 `overloaded.cpp` 第 17 行创建断点。恢复进程并等它停止之后，我们确认停在了期望的位置。然后我们在重载的 `print_type` 函数上创建断点，并禁用地址最低的断点位点，那最可能是 `int` 的重载，因为它在源代码里排在最前。为此，我们初始化一个指向断点站点的指针，然后遍历属于这个断点的所有断点位点，找出地址最低的那个存进指针。循环结束后，我们禁用找到的断点位点。然后我们把进程恢复三次，确认我们停在了第 9 行和第 13 行，随后进程退出。最后，我们关闭 `/dev/null` 的文件句柄。这个测试应当通过。断点就先到这里。我们来看单步。

#### 单步

我们想对三种单步函数都做测试，既测内联函数，也测非内联函数。为此，我们写一个调用链有几层深、并且包含内联的程序。在 `sdb/test/targets/step.cpp` 新建一个文件，内容如下：

```cpp
#include <cstdio>

__attribute__((always_inline))
inline void scratch_ears() {
    std::puts("Scratching ears");
}

__attribute__((always_inline))
inline void pet_cat() {
    scratch_ears();
    std::puts("Done petting cat");
}

void find_happiness() {
    pet_cat();
    std::puts("Found happiness");
}

int main() {
    find_happiness();
    find_happiness();
}
```

在 `sdb/test/targets/CMakeLists.txt` 里为这个文件加一个目标：

```cmake
add_test_cpp_target(step)
```

我们再跑一些手动测试，然后把它们自动化。用 sdb 启动程序，在 `main` 上设断点，然后 `continue`。调试器应当命中这个断点：

```
Launched process with PID 1437
sdb> break set main
sdb> c
Process 1437 stopped with signal TRAP at 0x5555555551cf,
step.cpp:20 (main) (breakpoint 1)
  17 }
  19 int main() {
> 20     find_happiness();
  21     find_happiness();
  22 }
```

单步跳过第一次函数调用，并单步进入第二次。执行应当停在这个 `find_happiness` 内部的第一次调用上：

```
sdb> next
Scratching ears
Done petting cat
Found happiness
Process 1437 stopped with signal TRAP at 0x5555555551d4,
step.cpp:21 (main) (single step)
  19 int main() {
  20     find_happiness();
> 21     find_happiness();
  22 }
```

```
sdb> step
Process 1437 stopped with signal TRAP at 0x555555555195,
step.cpp:5 (find_happiness) (single step)
  12 }
  14 void find_happiness() {
> 15     pet_cat();
  16     std::puts("Found happiness");
  17 }
  19 int main() {
```

单步进入 `pet_cat`。由于这个调用被内联了，程序计数器不应改变，但源代码位置应该变：

```
sdb> step
Process 1437 stopped with signal TRAP at 0x555555555195,
step.cpp:5 (find_happiness) (single step)
   8 __attribute__((always_inline))
   9 void pet_cat() {
> 10     scratch_ears();
  11     std::puts("Done petting cat");
  12 }
  14 void find_happiness() {
```

单步跳过内联的 `scratch_ears` 调用，跳出 `pet_cat` 函数，再跳出 `find_happiness` 函数。执行应当停在 `main` 的末尾：

```
sdb> next
Scratching ears
Process 1437 stopped with signal TRAP at 0x5555555551a5,
step.cpp:11 (find_happiness) (single step)
   8 __attribute__((always_inline))
   9 void pet_cat() {
  10     scratch_ears();
> 11     std::puts("Done petting cat");
  12 }
  14 void find_happiness() {
  15     pet_cat();
sdb> finish
Done petting cat
Process 1437 stopped with signal TRAP at 0x5555555551b5,
step.cpp:16 (find_happiness) (single step)
  14 void find_happiness() {
  15     pet_cat();
> 16     std::puts("Found happiness");
  17 }
  19 int main() {
  20     find_happiness();
sdb> finish
Found happiness
Process 1437 stopped with signal TRAP at 0x5555555551d9,
step.cpp:22 (main) (single step)
  19 int main() {
  20     find_happiness();
  21     find_happiness();
> 22 }
```

如果这些测试如预期那样工作，你就成功实现了源码级单步，并可以把这个手动测试改成自动化的。在 `sdb/test/tests.cpp` 里加一个新的测试用例：

```cpp
TEST_CASE("Source-level stepping", "[target]") {
    auto dev_null = open("/dev/null", O_WRONLY);
    auto target = target::launch("targets/step", dev_null);
    auto& proc = target->get_process();

    target->create_function_breakpoint("main").enable();
    proc.resume();
    proc.wait_on_signal();

    auto pc = proc.get_pc();
    REQUIRE(target->function_name_at_address(pc) == "main");

    target->step_over();

    auto new_pc = proc.get_pc();
    REQUIRE(new_pc != pc);
    REQUIRE(target->function_name_at_address(pc) == "main");

    target->step_in();

    pc = proc.get_pc();
    REQUIRE(target->function_name_at_address(pc) == "find_happiness");
    REQUIRE(target->get_stack().inline_height() == 2);

    target->step_in();

    new_pc = proc.get_pc();
    REQUIRE(new_pc == pc);
    REQUIRE(target->get_stack().inline_height() == 1);

    target->step_out();

    new_pc = proc.get_pc();
    REQUIRE(new_pc != pc);
    REQUIRE(target->function_name_at_address(pc) == "find_happiness");

    target->step_out();

    pc = proc.get_pc();
    REQUIRE(target->function_name_at_address(pc) == "main");
    close(dev_null);
}
```

这段代码本质上走了一遍我们之前跑的手动测试。我们启动目标，在 `main` 上设断点，然后恢复进程。进程停止时，我们确认自己在 `main` 函数内部。我们单步跳过对 `find_happiness` 的第一次调用，确认程序计数器变了，但我们仍在 `main` 里。然后我们单步进入 `find_happiness`，确认调试器报告了正确的函数，并确认 `inline_height` 是 2（因为我们同时也位于被内联的 `pet_cat` 和 `scratch_ears` 函数的顶部）。

接下来，我们单步进入被内联的 `pet_cat` 函数，确认程序计数器没变、但 `inline_height` 降了。在那个偏移处查函数名不会返回 `pet_cat`，因为 `sdb::dwarf` 对带有内联帧的偏移查询会报告最外层的、未被内联的函数，所以我们不去查它。我们单步跳出 `pet_cat`，确认程序计数器变了、且我们仍在 `find_happiness` 里，然后单步进入 `main`。这个测试应当通过。

### 小结

在本章里，你学到了函数内联如何让调试变复杂，然后设计了一种办法来营造「没有内联」的假象。你实现了单步进入、单步跳过和单步跳出函数调用的例程，也实现了在源代码层面（而不是机器码层面）设置断点。你还加上了打印当前正在执行的源代码行的能力。

在下一章，你将开始实现一个完整的栈回溯器（stack unwinder），并给你的调试器加上生成回溯（backtrace）以及把寄存器恢复到「当前函数被调用之前的值」的能力。

### 自测题

1. 什么是函数内联？
2. 用哪个 DWARF 标签来表示一次内联调用？
3. 哪个寄存器有时会保存当前函数的栈帧基址？为什么我们不能总是依赖这个寄存器？

（答案见附录）


## 第 15 章　调用帧信息

> 本章对应原书第 427–448 页。

> 高塔无尽奔流，
> 穿过幽深之处，
> 我们追寻那光，
> 它标记着归处。

本章中，你将学习 DWARF 调用帧信息（call frame information，CFI），它将使你得以实现调用栈回溯（backtrace）——调试器用来定位程序中问题的、最有用的工具之一。对于任意一个程序状态，调用栈回溯都会显示出程序为了到达该状态而经过的一系列函数调用，这对于判断导致某个 bug 的操作而言，价值无可估量。

我们通过回溯函数调用栈来生成调用栈回溯：先找到当前函数的返回地址，再定位该地址所属的函数，找到那个函数的返回地址，依此类推。回溯栈还能让我们恢复被保存寄存器的状态，这样当用户程序停在一个被调用函数（callee）内部时，用户就能检查调用栈中更上层那些函数里的变量值。

我们将为调用帧信息的关键元素编写解析器，这些解析器将提供下一章回溯栈所需的信息。

### 一个调用栈回溯的例子

为了理解为什么调用栈回溯很有帮助，请看下面这个程序：

```cpp
#include <cstdio>

void say_hello() {
    puts("Hello");
    puts("My name is Marshmallow");
}

void say_hello_twice() {
 ❶ say_hello();
 ❷ say_hello();
}
int main() {
    say_hello_twice();
 ❸ say_hello();
}
```

如果我们在 `say_hello` 函数上设置断点并不断让程序继续运行，就会三次命中该断点：一次在 `say_hello_twice` 里的两次调用 ❶ ❷ 各自命中一次，另一次在 `main` 里的调用 ❸ 命中一次。当程序执行停在以上三个点时，调试器可以生成如下三份调用栈回溯：

```text
*[0]: 0x555555555151 say_hello
 [1]: 0x55555555517a say_hello_twice
 [2]: 0x55555555518f main

*[0]: 0x555555555151 say_hello
 [1]: 0x55555555517f say_hello_twice
 [2]: 0x55555555518f main

*[0]: 0x555555555151 say_hello
 [1]: 0x555555555194 main
```

调用栈回溯的每一行代表当前调用栈中的一个函数，编号从 0 开始。那些十六进制值是每个栈帧（stack frame）的程序计数器（program counter）的值。

前两份调用栈回溯的调用栈里有三个函数，因为 `main` 调用了 `say_hello_twice`，而后者又调用了 `say_hello`。在第三种情况下，`main` 直接调用了 `say_hello`。

注意，前两份调用栈回溯之间唯一的差别，是 `say_hello_twice` 内部程序计数器的值不同。造成这一差别的原因是：为那两次函数调用生成的代码中，各有一条 `call` 指令。如果我们看一下生成的汇编代码，就能更清楚地看到这一点：

```asm
say_hello_twice:
    endbr64
    push    %rbp
    mov     %rsp,%rbp
 ❶ call say_hello
 ❷ call say_hello
    nop
    pop     %rbp
    ret
```

在第一份调用栈回溯中，程序计数器指向第一条 `call` 指令 ❶。在第二份调用栈回溯中，它指向第二条 ❷。

接下来我们看看 DWARF 是如何编码关于栈回溯的信息的。

### DWARF 调用帧信息

回想第 2 章的内容，调用栈中包含了一个代表每次函数调用的栈帧。要回溯栈中的单个帧，我们必须知道如何定位规范帧地址（canonical frame address，CFA）——它是栈帧中一个特定的位置，我们把它用作其他计算的基础地址。我们还必须知道返回地址存放在哪里，以及怎样恢复那些作为被调用函数函数序言（prologue）的一部分而被保存到栈上的寄存器的值。

我们可以通过 DWARF 调用帧信息来获取这些细节，它本质上定义了一张巨大的表。表的每一行列出一个程序计数器值，该行中的规则适用于从那个地址开始、一直到（但不包含）表中下一行的程序计数器值（若是表中最后一行，则到函数末尾）的那段指令。表行编码了两样东西：当前栈帧起始处的 CFA，以及把寄存器恢复到「如果当前函数立即返回到其调用者时它们应当具有的值」的规则。

由于完整存储整张调用帧信息表会因体积过大而不可行，目标文件把它编码成一段空间利用率很高的二进制程序，交由 DWARF 解析器去运行，就像我们在第 13 章里解释过的行表程序那样。

遗憾的是，调用帧信息是体系结构相关的，所以单靠 DWARF 规范并不足以描述如何为某个给定平台回溯栈。相反，我们必须查阅该平台的 ABI。举例来说，DWARF 规定目标文件应当把它的调用帧信息存放在 `.debug_frame` 节中，但面向 Linux 和 SysV ABI 的编译器往往让那个节为空，转而在 `.eh_frame` 节中存放一种相似（但略有不兼容）的格式。这种格式由 SysV ABI 规定，并经由 Linux 标准基础（Linux Standard Base，LSB）规范扩展——后者标准化了 Linux 发行版的许多特性。我们将聚焦于这种格式，称之为 EH 格式。

更复杂的是，SysV ABI 和 LSB 文档已经过时，不再反映今天系统上的实际做法。它们描述的是一种基于 DWARF 2 的格式，但较新的编译器有时会输出基于更新版本 DWARF 的格式。更糟的是，它们输出的调用帧信息版本，与它们在 `.eh_frame` 节之外输出的 DWARF 信息版本并不绑定。例如，GCC 可能输出 DWARF 4 的调试信息，却对调用帧信息使用基于 DWARF 2 的 EH 格式。因此，我们将支持基于 DWARF 2、3、4 的调用帧信息。

调用帧信息中包含帧描述项（frame description entry，FDE），它们覆盖一段段的指令。通常，你会为程序中的每个函数找到一个这样的项。然而，许多项含有相同的部分信息；例如，它们可能把返回地址存放在距 CFA 相同的偏移处。为了避免重复，调用帧信息可以把这些公共部分放进公共信息项（common information entry，CIE）中，多个 FDE 可以链接到同一个 CIE。

CIE 与 FDE 一起，编码了一系列调用帧信息指令，这些指令描述了如何计算我们刚才讨论过的那张巨表的行。DWARF 解析器可以解释包含当前程序计数器值的那个项里的指令，从而弄清楚如何回溯当前的栈帧。利用导致当前函数的那条 `call` 指令的地址不断重复这个过程，解析器就能再回溯一个栈帧，如此继续，直到抵达程序的起点（就本章而言是 `main` 函数，但现实中通常是你的 C++ 工具链所提供的 `_start` 函数）。

### 公共信息项

在 EH 格式中，CIE 由 10 个字段组成：

| 字段 | 类型 | 说明 |
|---|---|---|
| `length` | std::uint32_t | 本 CIE 的字节大小，不包含 `length` 字段自身。 |
| `CIE_id` | std::uint32_t | 用于区分 CIE 与 FDE。DWARF 标准规定该字段对 CIE 为 `0xffffffff`，而 EH 格式规定其为 `0`。 |
| `version` | std::uint8_t | 本 CIE 所描述的调用帧信息的版本。基于 DWARF 2 的格式为 1，基于 DWARF 3 的为 3，基于 DWARF 4 的为 4。 |
| `augmentation_string` | 以 null 结尾的字符串 | ABI 相关的增强数据（augmentation）。我稍后会详述 EH 格式规定的各个选项。 |
| `address_size` | std::uint8_t | 目标机器上地址的字节大小。在 x64 上为 8。该字段仅出现在基于 DWARF 4 及更高版本的 CIE 中。 |
| `segment_size` | std::uint8_t | 目标机器上段选择子（segment selector）的字节大小。在 x64 上为 0。该字段仅出现在基于 DWARF 4 及更高版本的 CIE 中。 |
| `code_alignment_factor` | ULEB128 | 调整某些 CFI 指令的行为。 |
| `data_alignment_factor` | SLEB128 | 调整某些 CFI 指令的行为。 |
| `return_address_register` | DWARF 2 中为 std::uint8_t，否则为 ULEB128 | 存放返回地址的寄存器的 DWARF 寄存器编号。在 x64 上为寄存器 16，这是专门为返回地址编造的寄存器编号，但我们把它赋给了 `rip`，以便恢复 `rip` 就像从函数返回一样。 |
| `augmentation_data` | std::uint8_t 值数组 | 存放 `augmentation_string` 字段所描述的增强数据。该字段仅出现在 EH 格式中，不在 DWARF 中。 |
| `initial_instructions` | std::uint8_t 值数组 | 一串 CFI 指令，指定如何回溯栈，并被前置到所有链接到本 CIE 的 FDE 之前。 |

EH 格式可以指定增强数据（augmentation data），它提供平台相关以及语言相关的信息，以及替代的数据编码方案。`augmentation_string` 字段描述了增强数据的內容与顺序，`augmentation_data` 字段则包含数据本身。`augmentation_string` 字段可以包含以下说明符：

| 说明符 | 含义 |
|---|---|
| `z` | 表示存在一个 ULEB128，指定增强数据的大小（不包含 ULEB128 自身）。若有增强数据，该说明符必须是其中的第一个条目。 |
| `L` | 表示存在一个字节，指定指向异常处理例程所用的附加信息（称为语言特定数据区，language-specific data area，LSDA）的指针的编码。本调试器不会用到该指针。 |
| `R` | 表示存在一个字节，指定所链接 FDE 的 FDE 代码指针的编码。 |
| `P` | 表示存在一个字节，指定某指针的编码，后跟该编码后的指针本身，该指针指向一个 personality 函数，供异常处理例程处理语言相关任务。本调试器不会用到该指针。 |

指针编码字节由下列值构造而成。这套方案文档严重匮乏，而且真实的实现并不遵循规范，所以我列出了编译器实际输出的值，并注明它们与 SysV ABI 和 LSB 的偏差：

| 值 | 含义 |
|---|---|
| `0x0` | 该值以指针大小的整数形式存储（在 x64 上为 8 字节）。 |
| `0x1` | 该值以 LEB128 形式存储。 |
| `0x2` | 该值以 2 字节整数形式存储。 |
| `0x3` | 该值以 4 字节整数形式存储。 |
| `0x4` | 该值以 8 字节整数形式存储。 |
| `0x8` | 该值带符号。 |
| `0x10` | （程序计数器相对）该值相对于当前解析器位置（而非 SysV ABI 和 LSB 中规定的当前程序计数器）。 |
| `0x20` | （.text 节相对）该值相对于 `.text` 节的起始位置。GCC 不为 x64 生成此编码，但我们仍会实现它。 |
| `0x30` | （数据节相对）最棘手的值，因为它完全依赖于体系结构且几乎无文档可查。该值相对于 `.eh_frame_hdr` 节的起始位置（若指针位于 `.eh_frame_hdr` 节中），否则相对于 0（在 x64 上）。LSB 和 SysV ABI 对该值的描述各不相同，且都不反映真实工具的输出。 |
| `0x40` | （函数相对）该值相对于回溯信息所适用函数的起始位置。 |
| `0x50` | （对齐的绝对地址）编码后的指针值已被填充到字大小的地址边界上。x64 上从不使用；仅对异常信息需要在运行时更新且不支持非对齐写入的平台才必需。 |
| `0x80` | （间接）该值给出一个内存地址，其中存放着要使用的实际指针值。在 x64 上，这仅用于编码指向 personality 例程的指针。该例程通常位于标准库中，一般是动态加载的，意味着该指针需要在运行时更新。由于本调试器不使用 personality 例程，我们无需处理此编码。 |

趣闻：间接编码并非来自 DWARF 标准、SysV ABI 或 LSB，而是 GCC 的一个未文档化的扩展；由于 GCC 无处不在，整个生态如今都依赖于它。

指针编码字节通过按位或（bitwise OR）运算组合而成：整数类型标识符（第 0、1、2 位）、符号性（第 3 位），以及相对性（其余位）。

为了让这些信息更具体，我们来看一个增强数据的例子。如果 `augmentation_string` 字段包含字符串 `zR`，那么 `augmentation_data` 字段包含一个 ULEB128，它编码了其余增强数据的大小，后跟一个字节，给出链接到本 CIE 的 FDE 中代码指针的编码。该字节可以指定指针以相对于 `.text` 节起始位置的有符号 LEB128 值形式编码。这种情况下，位模式为 `0x1 | 0x8 | 0x20 = 0b00101001`。

### 帧描述项

与有 10 个字段的 CIE 相比，FDE 只有 6 个字段：

| 字段 | 类型 | 说明 |
|---|---|---|
| `length` | std::uint32_t | 本 FDE 的字节大小，不包含 `length` 字段自身。 |
| `CIE_id` | std::int32_t | 从当前解析位置到所链接 CIE 的负向距离。例如，值为 40 表示 CIE 位于当前解析位置之前 40 字节处。 |
| `initial_location` | 编码后的指针 | 指向本 FDE 所适用的第一条指令的指针。该指针的编码方式由所链接 CIE 的 `R` 增强数据指定，若没有 `R` 增强数据则默认为 64 位绝对值。 |
| `address_range` | 编码后的整数 | 本 FDE 所适用代码的字节大小。该指针的编码方式由所链接 CIE 的 `R` 增强数据指定，若没有 `R` 增强数据则默认为 64 位绝对值。然而，无论 `R` 增强数据如何规定，该值应始终被解释为一个绝对整数值。 |
| `augmentation_data` | std::uint8_t 数组 | 存放所链接 CIE 的 `augmentation_string` 字段所描述的增强数据。该字段仅出现在 EH 格式中，不在 DWARF 中。 |
| `instructions` | std::uint8_t 数组 | 一串调用帧信息指令，指定如何回溯栈。 |

为了实现栈回溯，我们将从解析调用帧信息开始，然后编写一个解释调用帧信息指令的解释器，它能够回溯单个栈帧。我们可以利用这个解释器来回溯整個栈。

### 解析公共信息项

我们先来写一个用来管理调用帧信息并存储 CIE 的类型。我们并不需要存储一个 CIE 的所有字段，因为 `version`、`CIE_id` 和 `return_address_register` 应当始终相同。此外，我们会检查链接的 FDE 是否含有增强数据（也就是说 CIE 的 augmentation 字符串非空），如果有，就记录下 FDE 代码指针的编码。在 `sdb/include/libsdb/dwarf.hpp` 中、`sdb::dwarf` 的定义之前开始定义这个类型：

```cpp
namespace sdb {
    class dwarf;
    class call_frame_information {
    public:
        struct common_information_entry {
            std::uint32_t length;
            std::uint64_t code_alignment_factor;
            std::int64_t data_alignment_factor;
            bool fde_has_augmentation;
            std::uint8_t fde_pointer_encoding;
            span<const std::byte> instructions;
          };

          call_frame_information() = delete;
          call_frame_information(const call_frame_information&) = delete;
          call_frame_information& operator=(const call_frame_information&) = delete;

          const dwarf& dwarf_info() const { return *dwarf_; }

      private:
          const dwarf* dwarf_;
      };
}
```

我们删除了该类型的拷贝构造与默认构造操作，不过很快会给这个类型加上一个构造函数。我们存了一个指向本调用帧信息所属的 `sdb::dwarf` 对象的指针，因为在解析器的几个地方会用到它。

FDE 通过 CIE 在目标文件中的偏移来引用 CIE。因此，在解析一个 FDE 时，我们需要能够根据这个偏移快速取回对应的 CIE。为了方便取回，我们将在需要时才解析 CIE，并把它们缓存进一张从偏移到 `sdb::call_frame_information` 对象的映射中。我们将在栈回溯器需要 FDE 时才解析 FDE。把这个映射加到 `sdb::call_frame_information` 中：

```cpp
namespace sdb {
    class call_frame_information {
    public:
        --snip--
        const common_information_entry& get_cie(file_offset at) const;

      private:
          --snip--
          mutable std::unordered_map<std::uint32_t, common_information_entry> cie_map_;
      };
}
```

我们加了一个成员来存放这张映射，以及一个用来从 CIE 起始偏移处取回 CIE 的函数。我们把 `cie_map_` 声明为 `mutable`，因为它被当作缓存使用。

接下来我们实现 `get_cie`，并假设我们已经写好了一个 `parse_cie` 函数，它能解析给定偏移处的 CIE。在 `sdb/src/dwarf.cpp` 中实现 `get_cie`：

```cpp
const sdb::call_frame_information::common_information_entry&
sdb::call_frame_information::get_cie(file_offset at) const {
    auto offset = at.off();
    if (cie_map_.count(offset)) {
        return cie_map_.at(offset);
    }

    auto section = at.elf_file()->get_section_contents(".eh_frame");
    cursor cur({ at.elf_file()->file_offset_as_data_pointer(at), section.end()});
    auto cie = parse_cie(cur);
    cie_map_.emplace(offset, cie);
    return cie_map_.at(offset);
}
```

我们按给定的偏移在 CIE 缓存中查找。如果已经解析过这个 CIE，就返回它。否则，我们依据从 ELF 文件指定偏移直到 `.eh_frame` 节末尾的位置构造一个游标（cursor）。我们在那里解析 CIE，把它放入映射，并返回所存 CIE 的引用。

现在我们可以开始写解析器了。给 `sdb/src/dwarf.cpp` 加一个 `parse_cie` 函数，它将解析给定游标位置上的一个 CIE。我们将分块编写它，先从解析到 augmentation 字符串之前的所有组成部分开始：

```cpp
namespace {
    sdb::call_frame_information::common_information_entry
    parse_cie(cursor cur) {
        auto start = cur.position();
        auto length = cur.u32() + 4;
        auto id = cur.u32();
        auto version = cur.u8();

        if (!(version == 1 or version == 3 or version == 4)) {
            sdb::error::send("Invalid CIE version");
        }

        --snip--
        auto augmentation = cur.string();

        if (!augmentation.empty() and augmentation[0] != 'z') {
            sdb::error::send("Invalid CIE augmentation");
        }

        if (version == 4) {
            auto address_size = cur.u8();
            auto segment_size = cur.u8();
            if (address_size != 8)
                sdb::error::send("Invalid address size");
            if (segment_size != 0)
                sdb::error::send("Invalid segment size");
        }

        auto code_alignment_factor = cur.uleb128();
        auto data_alignment_factor = cur.sleb128();
        auto return_address_register =
            version == 1 ? cur.u8() : cur.uleb128();

        --snip--
        std::uint8_t fde_pointer_encoding = DW_EH_PE_udata8 | DW_EH_PE_absptr;
        for (auto c : augmentation) {
            switch (c) {
            case 'z': cur.uleb128(); break;
            case 'R': fde_pointer_encoding = cur.u8(); break;
            case 'L': cur.u8(); break;
            case 'P': {
                auto encoding = cur.u8();
                (void)parse_eh_frame_pointer_with_base(cur, encoding, 0);
                break;
            }
            default: sdb::error::send("Invalid CIE augmentation");
            }
        }

        --snip--
        sdb::span<const std::byte> instructions = {
            cur.position(), start + length
        };
        bool fde_has_augmentation = !augmentation.empty();
        return { length, code_alignment_factor,
                 data_alignment_factor, fde_has_augmentation,
                 fde_pointer_encoding, instructions };
    }
}
```

我们记录下 CIE 的起始位置以备后用。然后我们逐个解析 CIE 的各个元素。我们给解析出的 `length` 加上 4，因为 `length` 字段不包含它自身的大小。如果 CIE 版本不是 1、3 或 4，我们就抛出一个错误。

接下来，我们解析到 augmentation 数据之前的部分：

我们最开始解析 augmentation 字符串。如果这个字符串非空，它必须以 `z` 开头——`z` 是 augmentation 数据大小说明符，这样消费者如果想要跳过增强数据，就能轻松做到。如果不是这样，我们就抛出一个错误。如果 CIE 版本是 4，那么就有存放地址与段大小的字段。我们解析它们，并在它们取值不符合预期时抛出错误。然后我们解析代码对齐因子（code alignment factor）与数据对齐因子（data alignment factor），以及返回地址寄存器（return address register），后者的编码取决于 CIE 版本。

接下来，我们要处理 augmentation 数据。`z`、`R` 和 `P` 说明符的数据长度固定，所以这几个说明符容易解析。`L` 说明符则更麻烦，因为指针的长度取决于所指定的编码。由于我们其实不会用到这个指针，所以并不关心编码中的相对部分。我们假设存在一个 `parse_eh_frame_pointer_with_base` 函数，它能以给定编码和给定基址，在给定游标位置解析一个指针。它的签名看起来像这样：

```cpp
std::uint64_t parse_eh_frame_pointer_with_base(
     cursor& cur, std::uint8_t encoding, std::uint64_t base);
```

基址与返回值是文件偏移还是文件地址，取决于我们解析该指针时的上下文，所以这里我们用裸整数。等我们写完 `parse_cie` 之后会实现这个函数，它接着这样继续：

我们定义了一个 `fde_pointer_encoding` 类型来保存编码。默认情况下，FDE 代码指针的编码使用一个绝对的 64 位地址。`DW_EH_PE_*` 宏为你在本章前面「公共信息项」一节（原书第 430 页）看到的那些位掩码值提供了易懂的名字。然后我们遍历 augmentation 字符串中的所有说明符。

`z` 说明符以 ULEB128 形式给出 augmentation 数据的大小。我们不需要这个值，所以解析它然后丢弃。`R` 说明符以一字节给出所链接 FDE 中代码指针的编码。解析 FDE 数据时确实需要这个信息，所以我们把它保存下来。

我们不需要 `L` 说明符，所以把它丢弃。`P` 说明符以一字节给出 personality 例程的指针编码，后跟一个用该方案编码的指针。我们不需要这个指针，所以先解析编码，再解析那个编码后的指针并丢弃。

最后，我们可以保存一个表示调用帧信息指令的 span，并把数据打包进一个 `common_frame_information` 对象：

`instructions` 这个 span 从 augmentation 数据的末尾一直延伸到 CIE 的末尾。我们现在就可以执行这些指令并保存解释器的状态，以避免重复计算相同的数据，但为了简单起见，我们只是把指令字节存下来。只要 CIE 也含有增强数据，链接的 FDE 就含有增强数据，所以我们据此计算出是否存在数据。然后返回这个 `common_frame_information` 对象。

现在我们可以实现 `parse_eh_frame_pointer_with_base` 这个指针解析函数。编码字节的最低 4 位告诉我们如何解释这个指针：

```cpp
namespace {
    std::uint64_t parse_eh_frame_pointer_with_base(
        cursor& cur, std::uint8_t encoding, std::uint64_t base) {
        switch (encoding & 0x0f) {
        case DW_EH_PE_absptr: return base + cur.u64();
        case DW_EH_PE_uleb128: return base + cur.uleb128();
        case DW_EH_PE_udata2: return base + cur.u16();
        case DW_EH_PE_udata4: return base + cur.u32();
        case DW_EH_PE_udata8: return base + cur.u64();
        case DW_EH_PE_sleb128: return base + cur.sleb128();
        case DW_EH_PE_sdata2: return base + cur.s16();
        case DW_EH_PE_sdata4: return base + cur.s32();
        case DW_EH_PE_sdata8: return base + cur.s64();
        default: sdb::error::send("Unknown eh_frame pointer encoding");
        }
    }
}
```

我们从编码字节中取出整数编码说明符，然后将其与二进制编码宏比较。用与数据匹配的宏，我们解析相应的整数类型并把它加到基址上。我们处理未知编码，然后返回计算出的指针值。

我们还需要处理编码字节的最高 4 位，它们告诉我们该指针是相对于哪个地址的。我们将定义一个 `parse_eh_frame_pointer` 函数，它接收游标、编码，以及我们要处理的四种相对编码方案所用的四个基址：

```cpp
namespace {
    std::uint64_t parse_eh_frame_pointer(
          const sdb::elf& elf,
          cursor& cur, std::uint8_t encoding,
          std::uint64_t pc, std::uint64_t text_section_start,
          std::uint64_t data_section_start, std::uint64_t func_start) {
        std::uint64_t base = 0;
        switch (encoding & 0x70) {
        case DW_EH_PE_absptr: break;
        case DW_EH_PE_pcrel:
            base = pc; break;
        case DW_EH_PE_textrel:
            base = text_section_start; break;
        case DW_EH_PE_datarel:
            base = data_section_start; break;
        case DW_EH_PE_funcrel:
            base = func_start; break;
        default: sdb::error::send("Unknown eh_frame pointer encoding");
        }

        return parse_eh_frame_pointer_with_base(cur, encoding, base);
    }
}
```

与 `parse_eh_frame_pointer_with_base` 中一样，基址和返回值是文件偏移还是文件地址是上下文相关的，所以我们对它们使用裸整数。我们把 `base` 初始化为 0。然后我们掩掉最低 4 位和最高位，判断结果对应哪个相关的 `DW_EH_PE_*` 宏。我们掩掉最高位（`0x80`），因为它对应于间接编码方案，而那个方案我们不需要处理。

如果指针是绝对的，基址就是 0。否则，基址就是作为参数给出的四个值之一。在每种情况下，如果没有为所请求的编码提供对应的基址，我们就抛出一个异常。然后我们用计算出的基址调用 `parse_eh_frame_pointer_with_base` 并返回结果。

这个函数完成了 CIE 解析器。我们会在实现完 FDE 解析之后，再把它接入代码的其余部分。现在我们就来做 FDE 解析。

### 解析帧描述项

FDE 比 CIE 简单，但结构十分相似，所以你不需要学习任何新概念就能解析它们。我们给 `sdb::call_frame_information` 加一个嵌套类型来存放它们的数据。我们不需要存 augmentation 信息，因为调试器不会用到它。在 `sdb/include/libsdb/dwarf.hpp` 中、`common_information_entry` 的定义之下定义这个类型：

```cpp
namespace sdb {
    class call_frame_information {
    public:
        --snip--
        struct frame_description_entry {
            std::uint32_t length;
            const common_information_entry* cie;
            file_addr initial_location;
            std::uint64_t address_range;
            span<const std::byte> instructions;
        };
        --snip--
    };
}
```

我们将在 `sdb/src/dwarf.cpp` 中实现 FDE 解析器。它接收一个指向该 FDE 所属的 `sdb::call_frame_information` 对象的引用，以及一个指向 FDE 起始处的游标。与 CIE 解析器一样，我们分块实现这个函数，从处理 `length` 的代码开始：

```cpp
namespace {
    sdb::call_frame_information::frame_description_entry
    parse_fde(const sdb::call_frame_information& cfi, cursor cur) {
        auto start = cur.position();
        auto length = cur.u32() + 4;
```

与 CIE 解析器一样，我们保存起始位置，并给解析出的 `length` 加上 4，因为 `length` 字段不包含它自身的大小。

接下来，我们解析到所链接 CIE 的偏移，FDE 把它表示成从当前解析位置起的负向偏移。为了在 CIE 映射中查找解析出的 CIE，我们需要把它转换成一个文件偏移。`sdb::elf` 中没有函数能完成这件事，所以我们给 `sdb/include/libsdb/elf.hpp` 加几个简单的辅助函数：

```cpp
namespace sdb {
    class elf {
    public:
        --snip--
        file_offset data_pointer_as_file_offset(const std::byte* ptr) const {
            return file_offset(*this, ptr - data_);
        }
        const std::byte* file_offset_as_data_pointer(file_offset offset) const {
            return data_ + offset.off();
        }
        --snip--
    };
}
```

这些函数在文件偏移与数据指针之间转换。现在，回到 `parse_fde` 的实现中，我们就能解析 CIE 偏移并在 CIE 映射中查找了：

```cpp
        --snip--
        auto elf = cfi.dwarf_info().elf_file();
        auto current_offset = elf->data_pointer_as_file_offset(cur.position());
        sdb::file_offset cie_offset { *elf, current_offset.off() - cur.s32() };
        auto& cie = cfi.get_cie(cie_offset);
```

我们取回本调用帧信息所属的 `sdb::elf` 对象，并把当前游标位置转换成一个文件偏移。然后我们解析到所链接 CIE 的距离，并从当前游标偏移中减去它，从而得到所链接 CIE 距目标文件起始位置的偏移。我们用这个偏移取回 CIE，必要时会解析并缓存它。

下一个要解析的字段是 `initial_location`。FDE 依据所链接 CIE 中的 `R` 增强数据来编码这个字段，所以我们将利用之前写好的 `parse_eh_frame_pointer` 函数来解码它：

```cpp
        --snip--
        current_offset = elf->data_pointer_as_file_offset(cur.position());
        auto text_section_start = elf->get_section_start_address(".text")
            .value_or(sdb::file_addr{});
        auto initial_location_addr = parse_eh_frame_pointer(
            *elf, cur, cie.fde_pointer_encoding, current_offset.off(),
            text_section_start.addr(), 0, 0);
        sdb::file_addr initial_location{ *elf, initial_location_addr };
```

我们重新计算当前解析偏移，并从 ELF 文件取回 `.text` 节的起始位置。然后我们把这些信息传给 `parse_eh_frame_pointer` 来解析那个编码后的指针。我们不在 `.eh_frame_hdr` 节中，所以倒数第二个参数传 0。当前没有函数正在执行，所以最后一个参数也传 0。

接下来，我们解析 `address_range` 字段。虽然它同样依据所链接 CIE 中的 `R` 增强数据编码，但只有低 4 位用于 `address_range`，所以我们可以调用 `parse_eh_frame_pointer_with_base` 而非 `parse_eh_frame_pointer` 来处理它：

```cpp
        --snip--
        auto address_range = parse_eh_frame_pointer_with_base(
            cur, cie.fde_pointer_encoding, 0);
```

接下来是 augmentation 数据。我们已经在所链接 CIE 的 `fde_has_augmentation` 字段里记录了这个数据是否应当存在。如果 FDE 有 augmentation 数据，第一个条目必须是 augmentation 数据的大小。因为我们不需要这些信息中的任何部分，我们只需读出数据的长度并跳过它：

```cpp
        --snip--
        if (cie.fde_has_augmentation) {
            auto augmentation_length = cur.uleb128();
            cur += augmentation_length;
        }
```

最后，我们创建一个捕获 CFI 指令位置的 span，并返回我们解析出的所有数据：

```cpp
        --snip--
        sdb::span<const std::byte> instructions = { cur.position(), start + length };
        return { length, &cie, initial_location, address_range, instructions };
    }
}
```

在把这些解析器接入我们的代码库、进而去解释调用帧信息指令之前，我们还必须再补上一块相当重要的支持：一种能快速查找对应于给定指令的 FDE 的方法。

### 查找帧描述项

如果我们想从某条指令回溯栈，就需要有能力拿到那条指令的地址，并找到存放着它的回溯信息的 FDE。然而，FDE 可能有成千上万个、上万个，甚至几十万个，所以做线性查找是不切实际的。

幸运的是，ELF 文件里有一个叫 `.eh_frame_hdr` 的节，其中包含一张用于 FDE 的快速查找表。你可以在 LSB 核心规范通用部分的 10.6.2 节找到对这个 EH 帧头（EH frame header）节的描述（`https://refspecs.linuxbase.org/LSB_5.0.0/LSB-Core-generic/LSB-Core-generic.html`）。

通过解析这个节，我们可以在 `initial_location` 值上做二分查找，从而定位对应于给定指令的 FDE。我们来实现这样一个解析器。

#### 解析 EH 帧头

`.eh_frame_hdr` 节包含一张二分查找表，它把地址映射到存放相应回溯信息的 FDE 的偏移。这个节由 7 个字段组成：

| 字段 | 类型 | 说明 |
|---|---|---|
| `version` | std::uint8_t | `.eh_frame_hdr` 格式的版本（必须为 1）。 |
| `eh_frame_ptr_enc` | std::uint8_t | `eh_frame_ptr` 字段的编码格式。 |
| `fde_count_enc` | std::uint8_t | `fde_count` 字段的编码格式。 |
| `table_enc` | std::uint8_t | 二分查找表中条目的编码格式。该值始终为定长编码（即不是 ULEB128），否则无法跳转到任意条目。 |
| `eh_frame_ptr` | 编码后的指针 | 指向 `.eh_frame` 节起始位置的指针。 |
| `fde_count` | 编码后的整数 | 二分查找表中的条目数量。该值始终为绝对编码。 |
| `binary_search_table` | 根据 `table_enc` 字段编码的整数数组 | 包含 `fde_count` 字段给定数量的条目。每个条目对应一个 FDE，由两个编码后的整数组成：FDE 的 `initial_location` 字段值，以及 FDE 距目标文件起始位置的偏移。条目按 `initial_location` 值升序排列。 |

指定编码格式的字段遵循 CIE 和 FDE 增强数据中所用的方案，详见本章前面「公共信息项」一节（原书第 430 页）。

为了存放这个头信息，我们给 `sdb::call_frame_information` 加一个嵌套的 `eh_hdr` 类型，放在 `sdb/src/dwarf.hpp` 中：

```cpp
namespace sdb {
    class call_frame_information {
    public:
        --snip--
        struct eh_hdr {
            const std::byte* start;
            const std::byte* search_table;
            std::size_t count;
            std::uint8_t encoding;
            call_frame_information* parent;
            const std::byte* operator[](file_addr address) const;
        };
        --snip--
    };
}
```

我们存了一个指向 `.eh_frame_hdr` 节起始位置的指针，因为解码某些指针时需要用到这个值。我们还需要一个指向查找表起始位置的指针、表中条目数量、条目的编码，以及一个指向父调用帧信息的指针。然后我们声明一个函数，它接收一个指令的目标文件偏移，并返回指向该指令对应 FDE 起始位置的指针。

为了实现解析，我们将在 `sdb/src/dwarf.cpp` 中写一个 `parse_eh_hdr` 函数。我们先从 ELF 文件收集关于各个节起始位置的信息，因为初始化游标和解析编码后的指针时都会用到：

```cpp
namespace {
    sdb::call_frame_information::eh_hdr
    parse_eh_hdr(sdb::dwarf& dwarf) {
        auto elf = dwarf.elf_file();
        auto eh_hdr_start = *elf->get_section_start_address(".eh_frame_hdr");
        auto text_section_start = *elf->get_section_start_address(".text");
```

我们取回给定 `sdb::dwarf` 对应的 `sdb::elf`，然后取回 `.eh_frame_hdr` 与 `.text` 节的起始地址，解码指针时会用到它们。接下来，我们用来自 `.eh_frame_hdr` 节的数据初始化游标，并解析前四个字段：

```cpp
        --snip--
        auto eh_hdr_data = elf->get_section_contents(".eh_frame_hdr");
        cursor cur(eh_hdr_data);

        auto start = cur.position();
        auto version = cur.u8();
        auto eh_frame_ptr_enc = cur.u8();
        auto fde_count_enc = cur.u8();
        auto table_enc = cur.u8();
```

现在我们解析指向 `.eh_frame` 节的编码后指针。我们其实不需要这个值，因为可以很容易地从 `sdb::elf` 取回这个指针，所以把编码后的指针丢弃：

```cpp
        --snip--
        (void)parse_eh_frame_pointer_with_base(cur, eh_frame_ptr_enc, 0);
```

接下来，我们解析 FDE 数量。这个值应当始终是绝对的，所以我们用 `parse_eh_frame_pointer_with_base`：

```cpp
        --snip--
        auto fde_count = parse_eh_frame_pointer_with_base(
            cur, fde_count_enc, 0);
```

最后，我们保存当前游标位置（它指向查找表的起始位置），并返回解析出的 `eh_frame_hdr` 对象：

```cpp
        --snip--
        auto search_table = cur.position();
        return { start, search_table, fde_count, table_enc, nullptr };
    }
}
```

我们现在还没有一个 `sdb::call_frame_information` 对象可存作这个对象的父对象，所以暂时传 `nullptr`；稍后我们会补上父对象。解析器完成后，我们就能实现 `[]` 运算符来在表中查找条目了。

#### 在 EH 帧表中查找

现在该写一个二分查找算法了。遗憾的是，我们不能使用 C++ 标准库里现有的 `std::binary_search` 函数，因为我们操作的是原始字节，必须边走边解释。而且，虽然我们要做的或多或少是一个标准的二分查找，但我们并不要求精确匹配。换句话说，我们寻找的未必是 FDE 的初始地址，而可能是一个落在该 FDE 地址范围内的地址。我们将实现的算法如下：

1. 令 `low = 0`，`high = fde_count - 1`。
2. 找到 `low` 与 `high` 之间的中点（`mid`）。
3. 解码索引为 `mid` 的表条目的初始地址。
4. 如果该地址小于我们要查找的地址，就把 `low` 设为 `mid + 1`。如果该地址大于我们要查找的地址，就把 `high` 设为 `mid - 1`。否则，把 `high` 设为 `mid` 并停止查找。
5. 只要 `low` 不超过 `high`，就回到第 2 步。

这个过程结束时，`high` 将包含初始地址最接近、但不超出我们要查找的地址的那个条目的索引。

为了跳转到任意表条目，我们必须知道每个条目的字节大小，它存放在 `.eh_frame_hdr` 节的 `table_enc` 字段中。我们在 `sdb/src/dwarf.cpp` 中写一个函数来获取给定编码方案的字节大小：

```cpp
namespace {
    std::size_t eh_frame_pointer_encoding_size(std::uint8_t encoding) {
        switch (encoding & 0x7) {
        case DW_EH_PE_absptr: return 8;
        case DW_EH_PE_udata2: return 2;
        case DW_EH_PE_udata4: return 4;
        case DW_EH_PE_udata8: return 8;
        default: sdb::error::send("Invalid pointer encoding");
        }
    }
}
```

回想本章前面「公共信息项」一节（原书第 430 页）的描述：编码字节的最低 3 位决定了该值是以 LEB128 形式、还是以 2 字节、4 字节或 8 字节整数形式编码。因此，我们掩掉其他位，把结果与相关的 `DW_EH_PE_*` 宏比较。注意我们不需要检查那些宏的有符号版本，因为我们已经把符号位掩掉了。

有了这个辅助函数，我们就能实现二分查找函数了。我们先取回 `.text` 节的起始位置，以便用来解码指针，然后计算每一行表的大小：

```cpp
const std::byte*
sdb::call_frame_information::eh_hdr::operator[](file_addr address) const {
    auto elf = address.elf_file();
    auto text_section_start = *elf->get_section_start_address(".text");
    auto encoding_size = eh_frame_pointer_encoding_size(encoding);
    auto row_size = encoding_size * 2;
```

表的每一行存两个值，所以行大小是指针编码大小的两倍。接下来是主循环，它把我在本节描述的算法翻译成代码：

```cpp
--snip--
std::size_t low = 0;
std::size_t high = count - 1;
while (low <= high) {
    std::size_t mid = (low + high) / 2;

   cursor cur({ search_table + mid * row_size, ❶
                search_table + count * row_size });
   auto current_offset = elf->data_pointer_as_file_offset(cur.position());
   auto eh_hdr_offset = elf->data_pointer_as_file_offset(start);
   auto entry_address = parse_eh_frame_pointer(*elf, cur, encoding, current_offset.off(),
       text_section_start.addr(), eh_hdr_offset.off(), 0);

   if (entry_address < address.addr()) {
       low = mid + 1;
   }
   else if (entry_address > address.addr()) {
       if (mid == 0)
           sdb::error::send("Address not found in eh_hdr");

       high = mid - 1;
   }
   else {
       high = mid;
       break;
   }
}
```

这个算法最棘手的地方在于计算游标位置，然后解析在那里找到的指针值 ❶。游标的起始位置是 `search_table + mid * row_size`，因为 `mid * row_size` 把中点的表索引翻译成了距查找表起始位置的字节偏移。把这个偏移加到指向查找表起始位置的指针上，就得到了指向索引为 `mid` 的表条目对应字节的指针。类似地，`count * row_size` 给出了查找表末尾的字节偏移。

当我们调用 `parse_eh_frame_pointer` 时，我们把当前解析偏移作为程序计数器值传入，并把 `.eh_frame_hdr` 节起始位置作为数据节基址传入。当前正在执行的函数与此无关，所以最后一个参数传 0。

这个算法另一个棘手的地方在末尾那几个 `if...else` 块。如果我们找到一个比目标地址低的条目，就把 `low` 设为 `mid + 1`。然而，如果在算法当时的那一步，目标地址位于 `mid` 与 `mid + 1` 处的条目之间，我们最终会去查看实际想要的那个条目之后的一个元素。这没关系，因为在发现一个比目标地址大的条目、从而把 `high` 设为 `mid - 1` 的情况下，我们最终会到达正确的条目。

这段代码运行之后，目标条目的表索引就存进了 `high`。剩下的工作就是解析该条目中的第二个指针，取回我们正在寻找的 FDE 的目标文件偏移：

```cpp
        --snip--
        cursor cur({ search_table + high * row_size + encoding_size,
                     search_table + count * row_size });
        auto current_offset = elf->data_pointer_as_file_offset(cur.position());
        auto eh_hdr_offset = elf->data_pointer_as_file_offset(start);
        auto fde_offset_int = parse_eh_frame_pointer(
            *elf, cur, encoding, current_offset.off(),
            text_section_start.addr(), eh_hdr_offset.off(), 0);
        sdb::file_addr fde_offset{ *elf, fde_offset_int };
        return elf->file_offset_as_data_pointer(fde_offset);
    }
```

游标的起始位置是 `search_table + high * row_size + encoding_size`，因为 `search_table + high * row_size` 给了我们一个指向目标条目起始位置的指针，加上 `encoding_size` 就跳过了 `initial_address` 值，从而得到一个指向编码后的 FDE 指针的指针。我们解析这个指针，把它转换成可以读取的数据指针，并返回它。

### 把解析器接入调试器

至此，我们已经创建好一个可用的 FDE 查找表。现在可以把我们的各个解析器接入 `sdb::dwarf` 和 `sdb::call_frame_information` 类型了。给 `sdb::call_frame_information` 加一个 `eh_hdr` 成员，以及一个填满所有成员的构造函数，放在 `sdb/include/libsdb/dwarf.hpp` 中：

```cpp
namespace sdb {
    class call_frame_information {
    public:
        --snip--
        call_frame_information(const dwarf* dwarf, eh_hdr hdr)
            : dwarf_(dwarf), eh_hdr_(hdr) {
            eh_hdr_.parent = this;
        }

    private:
        --snip--
        eh_hdr eh_hdr_;
    };
}
```

这个构造函数填好 `sdb::call_frame_information` 的成员，然后把 `eh_hdr_` 的父对象设为自己。给 `sdb::dwarf` 加上成员来存放并暴露调用帧信息：

```cpp
namespace sdb {
    class dwarf {
    public:
        --snip--
        const call_frame_information& cfi() const { return *cfi_; }

    private:
        --snip--
        std::unique_ptr<call_frame_information> cfi_;
    };
}
```

回想一下，`sdb::call_frame_information` 对象既不能拷贝也不能默认构造，所以我们存的是一个 `std::unique_ptr`，而不是直接存 `call_frame_information` 对象。

在 `sdb/src/dwarf.cpp` 中，我们实现一个 `parse_call_frame_information` 类型来解析 `.eh_frame_hdr` 节：

```cpp
namespace {
    std::unique_ptr<sdb::call_frame_information>
    parse_call_frame_information(sdb::dwarf& dwarf) {
        auto eh_hdr = parse_eh_hdr(dwarf);

        return std::make_unique<sdb::call_frame_information>(
            &dwarf, eh_hdr);
    }
}
```

我们解析 `.eh_frame_hdr` 节，然后把数据装进一个 `sdb::call_frame_information` 对象。

在 `sdb::dwarf` 的构造函数里调用 `parse_call_frame_information` 函数来初始化 CIE 映射：

```cpp
sdb::dwarf::dwarf(const sdb::elf& parent) : elf_(&parent) {
    compile_units_ = parse_compile_units(*this, parent);
    cfi_ = parse_call_frame_information(*this);
}
```

调用帧信息的全部解析与数据贯通工作现在都完成了。

### 小结

在本章中，你学习了 DWARF 调用帧信息如何编码调试器回溯程序栈所需的信息。你实现了 CIE 和 FDE 的解析器，并把它们接入了 libsdb。

在下一章，你将实现一个使用刚才这些解析器的栈回溯器。

### 自测题

1. DWARF 调用帧信息中的两类项分别是什么？
2. 为什么有两类项，而不是只有一类？
3. 什么是规范帧地址（CFA）？
4. 在 x64 上，返回地址用的是哪个 DWARF 寄存器编号？
5. 什么是 augmentation 数据？
6. 在 Linux 系统上，调用帧信息的格式由哪些文档规定？（答案见附录）



<div class="pagebreak"></div>


## 第 16 章　栈回溯

> 本章对应原书第 449–482 页。

> 我们的指尖掠过
> 光的螺旋边缘
> 盘旋而下
> 穿过龟裂的瓷砖。

在上一章里，你已经学习了 DWARF 调用帧信息（CFI），并为公共信息项（CIE）和帧描述项（FDE）编写了解析器。本章你将利用这些解析器来编写一个栈回溯器（stack unwinder）。首先，你会为单个栈帧编写一个回溯器；以此为基础，你还会编写一个完整的栈回溯器，它能处理任意数量的栈帧，包括内联栈帧；最后，你会把这项新功能暴露给命令行用户。

### 执行调用帧信息

回顾一下，DWARF 调用帧信息本质上描述了一个巨大的表。表中的每一行都列出了一个程序计数器（program counter）的值。当程序计数器的值落在该地址与下一行程序计数器值之间（不含两端）的范围内时，该行中的规则就告诉你如何回溯（unwind）当前的栈帧（若是表中的最后一行，则范围到对应 FDE 所表示的区间末尾为止）。表的每一行编码了两样东西：当前栈帧起始处的规范帧地址（CFA），以及一组寄存器规则——它们能把寄存器恢复到「假设当前函数立刻返回到其调用者（caller）」时寄存器应该具有的值。举例来说，考虑下面这四条构成函数序言（prologue）的指令：

```asm
1149:       endbr64
114d:       push %rbp
114e:       mov    %rsp,%rbp
1151:       lea    0xeac(%rip),%rax
```

这里关键的变化是，0x114d 处的指令把 `rbp` 压入栈，而 0x114e 处的指令把当前函数的基址指针（base pointer）设为栈指针的当前值。当程序计数器位于 0x114e 时，调用帧信息应当指明如何从栈上恢复 `rbp` 的值。下面是相关的 CFI 指令，由 `dwarfdump` 加上 `--print-eh-frame` 标志打印出来：

```text
0x00001149: <off cfa=08(r7) > <off r16=-8(cfa) >
0x0000114e: <off cfa=16(r7) > <off r6=-16(cfa) > <off r16=-8(cfa) >
0x00001151: <off cfa=16(r6) > <off r6=-16(cfa) > <off r16=-8(cfa) >
```

程序计数器值为 0x1149 的那一项，给出了程序计数器处于 0x1149（不含）到 0x114e（不含）之间时的回溯信息。它说明 CFA 位于 DWARF 编号为 7 的寄存器（即 `rsp`）偏移 8 字节处，并且 DWARF 编号为 16 的寄存器（即返回地址（return address），也就是 `rip`）的旧值保存在距 CFA 偏移 –8 字节的位置。当程序计数器到达 0x114e 时，出现了一组新的回溯信息。由于此时有一个 8 字节的值被压入了栈，CFA 现在距离 `rsp` 有 16 字节，并且新增了一条给出 `rbp`（DWARF 编号 6）的 CFA 偏移的规则。当程序计数器到达 0x1151 时，CFA 规则改为使用 `rbp` 而非 `rsp` 来计算 CFA，这样函数就可以自由地压栈和出栈，而无需再改动 CFA 规则。

为整个程序保存整张表是不可行的，所以它被编码成一条二进制指令流，像行表程序（line table program）那样一点一点地把它构建出来。我们可以在对应的 FDE 以及它所链接的 CIE 中，找到重建某个给定程序计数器值所对应的表项所需的一系列指令。本节我们要为 DWARF 调用帧信息编写一个解释器，它能计算出单个栈帧的回溯规则。

### 表示规则

恢复某个寄存器的规则可以是下列之一：

- **undefined（未定义）**：无法恢复该寄存器的值。
- **register(R)（寄存器(R)）**：该寄存器的旧值保存在另一个寄存器中，后者的 DWARF 寄存器编号为 R。
- **same_value（同值）**：该寄存器相对其旧值未被修改。（这是 register(R) 的一种特殊情况，其中 R 与该规则所针对的寄存器相同。）
- **offset(N)（偏移(N)）**：该寄存器的旧值保存在距当前 CFA 偏移 N 的位置。
- **val_offset(N)（值偏移(N)）**：该寄存器的旧值就是当前 CFA 加上 N。
- **expression(E)（表达式(E)）**：该寄存器的旧值位于执行 DWARF 表达式（DWARF expression）E 所得到的地址处。
- **val_expression(E)（值表达式(E)）**：该寄存器的旧值就是执行 DWARF 表达式 E 所得到的值。

本章我们会处理除最后两条之外的所有规则。DWARF 表达式要复杂得多，所以我们留到第 19 章再处理。除了寄存器规则，我们还必须处理下列用于计算 CFA 的规则：

- **register_and_offset(R,N)（寄存器与偏移(R,N)）**：CFA 的计算方法是取 DWARF 寄存器编号为 R 的寄存器中所存的地址，再加上偏移 N。
- **expression(E)（表达式(E)）**：CFA 的计算方法是执行 DWARF 表达式 E。

同样，我们先忽略 DWARF 表达式这个选项。在 `sdb/src/dwarf.cpp` 中，我们来创建表示这些规则的类型：

```cpp
namespace {
    struct undefined_rule {};
    struct same_rule {};
    struct offset_rule {
        std::int64_t offset;
    };
    struct val_offset_rule {
        std::int64_t offset;
    };
    struct register_rule {
        std::uint32_t reg;
    };
    struct cfa_register_rule {
        std::uint32_t reg;
        std::int64_t offset;
    };
}
```

现在我们可以考虑需要解释哪些调用帧信息指令，才能为给定的机器指令构建出回溯表的相关行。DWARF 4 有 25 条指令需要处理。这些指令操作于一台与行表程序类似的抽象机（abstract machine），它们会做诸如「为某个特定寄存器设置当前寄存器规则」或「设置当前表行所适用的指令地址」之类的事情。与行表程序不同，DWARF 标准并没有为调用帧信息的抽象机显式地列出一组寄存器，但你可以通过通读指令清单把它拼凑出来。所幸这件事我已经做过了，你不必亲自去翻。我们将为抽象机采用下列字段集合：

- **location（位置）**：表行所适用指令的文件地址。
- **cfa_rule（CFA 规则）**：用于计算 CFA 的规则。
- **register_rules（寄存器规则）**：用于恢复寄存器的规则集合。
- **cie_register_rule**：只用所链接 CIE 的 `initial_instructions` 字段中的指令运行所得到的寄存器恢复规则集合。我们需要它来支持一条能把这个 `register_rules` 字段重置回该状态的指令。
- **register_rule_stack（寄存器规则栈）**：一个可以压入和弹出的寄存器规则与 CFA 规则栈。我们需要它，因为某些指令可以通过栈操作来保存和恢复 `register_rules` 字段。

基于这些信息，我们可以定义一个类型来表示我们的抽象机，我们称之为 `unwind_context`。除了这些项目的字段之外，我们还会加一个字段来保存解析游标。把这个类型加到 `sdb/src/dwarf.cpp`：

```cpp
#include <variant>

namespace {
    struct unwind_context {
        cursor cur{ {nullptr, nullptr} };
        sdb::file_addr location;
        cfa_register_rule cfa_rule;

        using rule = std::variant<
            undefined_rule, same_rule, offset_rule,
            val_offset_rule, register_rule>;
        using ruleset = std::unordered_map<std::uint32_t, rule>;
        ruleset cie_register_rules;

        ruleset register_rules;
        std::vector<std::pair<ruleset, cfa_register_rule>> rule_stack;
    };
}
```

我们用一个空的 span 来初始化游标，稍后再手动填充它。我们用 `std::variant`（可辨识联合，discriminated union）来存储寄存器恢复的若干可能规则，并把 `ruleset` 定义为从 DWARF 寄存器编号到寄存器恢复规则的映射。

为方便起见，我们把本章涉及的规则类型汇总成下表：

**表 16-1：寄存器规则语义**

| 规则 | 含义 |
|---|---|
| `undefined` | 无法恢复该寄存器的值 |
| `register(R)` | 旧值保存在 DWARF 编号为 R 的寄存器中 |
| `same_value` | 该寄存器相对旧值未被修改 |
| `offset(N)` | 旧值保存在距当前 CFA 偏移 N 的位置 |
| `val_offset(N)` | 旧值就是当前 CFA 加上 N |
| `expression(E)` | 旧值位于执行 DWARF 表达式 E 所得地址处（本章只扫描/保存，不求值） |
| `val_expression(E)` | 旧值就是执行 DWARF 表达式 E 所得的值（本章只扫描/保存，不求值） |

**表 16-2：CFA 规则语义**

| 规则 | 含义 |
|---|---|
| `register_and_offset(R,N)` | CFA = 寄存器 R 中的地址 + N |
| `expression(E)` | CFA = 执行 DWARF 表达式 E 的结果（本章未实现） |

### 返回寄存器

定义好 `unwind_context` 之后，我们就可以开始勾勒本章所有工作的主入口了：`sdb::call_frame_information::unwind` 函数。这个函数应该接受正在被调试的 `sdb::process`、要回溯的程序计数器值（以文件地址的形式），以及当前的寄存器集合。它应当返回一个新的寄存器集合，表示调用者（caller）中的机器状态。

为了支持这种行为，我们需要对已有的 `sdb::registers` 类型做一些改动。目前这个类型既不能默认构造，也不能拷贝，这对我们当前的使用场景来说相当不便。它无法表达「未定义寄存器」，并且在修改寄存器值的时候，无法做到不把这些值也写入被调试进程（inferior）。它还应当追踪栈帧的 CFA，并提供一个函数把所有的寄存器更新写回被调试进程，以适应「我们把某套寄存器集合赋值给另一套，并希望把这些寄存器反映到正在运行的进程里」的情形。我们在 `sdb/include/libsdb/registers.hpp` 中修改这个类型：

```cpp
namespace sdb {
    class process;
    class registers {
    public:
        registers() = default;
        registers(const registers&) = default;
        registers& operator=(const registers&) = default;
        --snip--
        void write(const register_info& info, value val, bool commit=true);
        --snip--
        void write_by_id(register_id id, value val, bool commit=true) {
            write(register_info_by_id(id), val, commit);
        }
        bool is_undefined(register_id id) const;
        void undefine(register_id id);

        virt_addr cfa() const { return cfa_; }
        void set_cfa(virt_addr addr) { cfa_ = addr; }
        void flush();

    private:
        --snip--
        std::vector<std::size_t> undefined_;
        virt_addr cfa_;
    };
}
```

我们把默认构造函数和拷贝操作标记为默认（defaulted），而不是删除（deleted）。我们还给两个写寄存器的函数加上了 `commit` 形参，并默认为 `true`。这些函数控制是否还要把值写入被调试进程里的寄存器。

为了避免对寄存器的读写方式做大规模重构，我们用一个「应当被视为未定义的、指向用户区（user area）的偏移量」列表来实现未定义寄存器。我们追踪的是偏移量而不是寄存器 ID，这样把某个子寄存器（subregister）标记为未定义时，也会同时把它的父寄存器标记为未定义，反之亦然。请添加一个成员来追踪这一信息，并声明 `is_undefined` 和 `undefine` 两个函数，分别用来向这个列表压入值和查询它。还要加上一个保存 CFA 的成员，以及设置和获取它的成员函数。最后，加上一个 `flush` 函数，它会把当前所有寄存器写回进程。

在 `sdb/src/registers.cpp` 中实现 `is_undefined` 和 `undefine`：

```cpp
void sdb::registers::undefine(register_id id) {
    std::size_t canonical_offset = register_info_by_id(id).offset >> 1;
    undefined_.push_back(canonical_offset);
}

bool sdb::registers::is_undefined(register_id id) const {
    std::size_t canonical_offset = register_info_by_id(id).offset >> 1;
    return std::find(begin(undefined_), end(undefined_), canonical_offset)
        != end(undefined_);
}
```

在这两个函数里，我们都把寄存器偏移右移 1 位，这样像 `hl` 这种位于某字节偏移处的寄存器，会被认为与其所属的包含寄存器相同。然后我们把这个规范化后的偏移加入未定义集合，或从中查找。

在 `sdb/src/registers.cpp` 中，修改 `read` 函数，让它在被请求的寄存器是未定义时抛出一个异常：

```cpp
sdb::registers::value sdb::registers::read(const register_info& info) const {
    if (is_undefined(info.id))
        sdb::error::send("Register is undefined");
    --snip--
}
```

还要实现 `flush`，它应当写入所有的通用寄存器（GPR）、浮点寄存器（FPR）和调试寄存器：

```cpp
void sdb::registers::flush() {
    proc_->write_fprs(data_.i387);
    proc_->write_gprs(data_.regs);
    auto info = register_info_by_id(register_id::dr0);
    for (auto i = 0; i < 8; ++i) {
        if (i == 4 or i == 5) continue;
        auto reg_offset = info.offset + sizeof(std::uint64_t) * i;
        auto ptr = reinterpret_cast<std::byte*>(data_.u_debugreg + i);
        auto bytes = from_bytes<std::uint64_t>(ptr);
        proc_->write_user_area(reg_offset, bytes);
    }
}
```

我们调用 `write_gprs` 和 `write_fprs` 来写入通用寄存器和浮点寄存器。对于调试寄存器，我们循环 8 次（每个调试寄存器一次），把每个调试寄存器的数据写入用户区。注意 DR4 和 DR5 是 DR6 和 DR7 的废弃别名，所以我们不写这两个。

最后一项必需的改动，是实现向进程寄存器「有条件地写入」。在 `write` 函数里，用对 `commit` 形参的检查把最后那个 `if...else` 块保护起来：

```cpp
void sdb::registers::write(const register_info& info, value val, bool commit) {
    --snip--

    if (commit) {
        if (info.type == register_type::fpr) {
            proc_->write_fprs(data_.i387);
        }
        else {
            auto aligned_offset = info.offset & ~0b111;
            proc_->write_user_area(aligned_offset,
                from_bytes<std::uint64_t>(bytes + aligned_offset));
        }
    }
}
```

这样，只有当 `commit` 为 `true` 时，我们才会把新的寄存器值写入进程。现在可以开始编写栈回溯器了。

### 编写栈回溯器

栈回溯的实现会先找到给定程序计数器值对应的 FDE，解析它，并执行它的调用帧信息指令，直到产生与该程序计数器相对应的表行；然后，它会执行那一行的回溯规则。在 `sdb/include/libsdb/dwarf.hpp` 中声明这个 `unwind` 函数：

```cpp
#include <libsdb/registers.hpp>

namespace sdb {
    class process;

    class call_frame_information {
    public:
        --snip--
        registers unwind(
            const process& proc,
            file_addr pc,
            registers& regs) const;
        --snip--
    };
}
```

这个函数接受正在被调试的 `sdb::process`、要回溯的程序计数器值，以及当前的寄存器集合。我们把程序计数器值取成 `sdb::file_addr`，而不是直接从寄存器集合里取，是为了知道该值关联到哪个 ELF 文件。（在实现下一章的共享库支持时，这一点很重要。）我们不能把寄存器集合标记为 `const`，因为 `unwind` 会为当前寄存器集合填入 CFA 信息。函数返回一个新的寄存器集合，表示调用者的机器状态。

我们要假定存在两个函数。第一个是 `execute_cfi_instruction`，它接受 ELF 文件与 FDE，在给定游标处执行单条指令，并适当地更新回溯上下文。第二个是 `execute_unwind_rules`，它执行由这些指令计算出来的回溯规则，并返回调用者栈帧的寄存器集合。在 `sdb/src/dwarf.cpp` 中实现 `unwind`：

```cpp
#include <libsdb/process.hpp>

sdb::registers sdb::call_frame_information::unwind(
      const sdb::process& proc, file_addr pc, registers& regs) const {
    auto fde_start = eh_hdr_[pc];
    auto eh_frame_end = dwarf_->elf_file()->get_section_contents(".eh_frame").end();

    cursor cur({ fde_start, eh_frame_end }); ❶
    auto fde = parse_fde(*this, cur);
    if (pc < fde.initial_location
        or pc >= fde.initial_location + fde.address_range) {
        sdb::error::send("No unwind information at PC");
    }

    unwind_context ctx{}; ❷
    ctx.cur = cursor(fde.cie->instructions);

    while (!ctx.cur.finished()) {
        execute_cfi_instruction(*dwarf_->elf_file(), fde, ctx, pc);
    }

    ctx.cie_register_rules = ctx.register_rules; ❸
    ctx.cur = cursor(fde.instructions);
    ctx.location = fde.initial_location;

    while (!ctx.cur.finished() and ctx.location <= pc) {
        execute_cfi_instruction(*dwarf_->elf_file(), fde, ctx, pc);
    }

    return execute_unwind_rules(ctx, regs, proc); ❹
}
```

我们一开始先在 `.eh_frame_hdr` 查找表中查找程序计数器值，它给了我们一个指向相关 FDE 起始位置的指针。我们需要一个结束位置来构造用于解析 FDE 的游标，所以取回一个指向 `.eh_frame` 节末尾的指针。然后我们创建游标，解析 FDE，并确保这个 FDE 包含了给定的程序计数器值 ❶。

FDE 定位并解析好之后，我们创建一个回溯上下文（unwind context），并用链接到的 CIE 中保存的指令来初始化游标 ❷。接着我们循环，不断地执行指令，直到游标到达 span 的末尾。

循环结束之后，`ctx.register_rules` 里存放的就是当前的寄存器规则集合，所以我们把它复制到 `ctx.cie_register_rules` 字段，把寄存器规则保存下来以备后用 ❸。我们把游标重置为指向 FDE 的指令，并把当前位置设为 FDE 的 `initial_location` 字段的值。

现在我们执行保存在 FDE 中的指令，直到游标到达 span 末尾，或者表中当前条目的位置超过了我们正在回溯的程序计数器值——这表明我们已经计算出了正确的表行。回顾一下：表行适用于这样的程序计数器值范围——从该行所列的值开始，一直到（但不包含）下一行表项所列的值。这个循环结束之后，`ctx.register_rules` 和 `ctx.cfa_rule` 就会包含从这个程序计数器值回溯一帧（unwind one frame）所需的正确规则集合。我们执行刚刚计算出来的回溯规则，并返回结果 ❹。

我们最后要做的两个大块工作，是实现 `execute_cfi_instruction` 和 `execute_unwind_rules` 这两个函数。我们先从 `execute_cfi_instruction` 开始。

### 执行指令

调用帧信息指令的解释器本质上就是一个庞大的 `switch` 语句，它根据每条指令的操作码（opcode）和操作数来更新当前的回溯上下文。

我们必须实现 25 条指令。与其让我一次性把全部指令都解释一遍，我们还是分批来处理。先写出函数签名，并准备好一些便捷变量：

```cpp
namespace {
    void execute_cfi_instruction(
          const sdb::elf& elf,
          const sdb::call_frame_information::frame_description_entry& fde,
          unwind_context& ctx, sdb::file_addr pc) {
        auto& cie = *fde.cie;
        auto& cur = ctx.cur;

        auto text_section_start = *elf.get_section_start_address(".text");
        auto plt_start = elf.get_section_start_address(".got.plt")
            .value_or(sdb::file_addr{});

        --snip--
        auto opcode = cur.u8();
        auto primary_opcode = opcode & 0xc0;
        auto extended_opcode = opcode & 0x3f;
        if (primary_opcode) {
            switch (primary_opcode) {
            case DW_CFA_advance_loc:
                 ctx.location += extended_opcode * cie.code_alignment_factor;
                 break;
            case DW_CFA_offset: {
                 auto offset = ❶
                     static_cast<std::int64_t>(cur.uleb128()) * cie.data_alignment_factor;
                 ctx.register_rules.emplace(extended_opcode, offset_rule{ offset });
                 break;
            }
            case DW_CFA_restore:
                 ctx.register_rules.emplace(
                     extended_opcode, ctx.cie_register_rules.at(extended_opcode));
                 break;
            }
        }
    }
}
```

我们取 CIE 和当前游标的引用；我们会频繁用到这两个变量，较短的名字能让代码更干净。我们还取了 `.text` 和 `.got.plt` 节起始处的文件地址，因为在解析编码指针（encoded pointer）时会需要它们。

调用帧信息指令需要一到多个字节来编码。第一个字节的最高 2 位编码主操作码（primary opcode）。其余 6 位可以存放扩展操作码（extended opcode），也可以存放指令的操作数。

我们先来实现由主操作码编码的这三条指令，即 `DW_CFA_advance_loc`、`DW_CFA_offset` 和 `DW_CFA_restore`：

我们从游标读出操作码字节，并通过掩码取出可能的「主操作码」和「扩展操作码」。如果主操作码不为 0，我们就需要执行刚才提到的三条指令之一。

`DW_CFA_advance_loc` 指令把当前位置（location）前进「操作码最低 6 位所编码的值」乘以 `code_alignment_factor` 这么多。`DW_CFA_offset` 指令接受两个操作数：一个编码在操作码最低 6 位中的 DWARF 寄存器编号，以及额外的一个 ULEB128 偏移量；然后，它把给定寄存器的规则设为 `offset(N)`，其中 N 是给定偏移量乘以 `data_alignment_factor` 的结果。`DW_CFA_restore` 指令接受一个操作数——编码在操作码最低 6 位中的 DWARF 寄存器编号——然后把该寄存器的规则重置为它在 CIE 寄存器规则中的原始值。CIE 中保存了 `code_alignment_factor` 和 `data_alignment_factor` 的值。注意，GCC 的回溯器把 `DW_CFA_restore` 当作和 `DW_CFA_same_value` 一样处理，但我们要遵循规范（spec）以及 libunwind 的行为。

注意，我们用 `extended_opcode` 变量来指代编码在操作码最低 6 位中的操作数。请特别留意对解析出来的 ULEB128 的强制转换 ❶；我们必须这样做，否则 C++ 的整数提升（integer promotion）规则会把有符号的 `data_alignment_factor` 变量转换成无符号整数，从而可能丢弃符号位，在本不该变成正数的时候把偏移量变成正数。

其余的指令都用扩展操作码。我们关注的第一批，是那些改变当前代码位置（code location）的指令集合：

```cpp
--snip--
else if (extended_opcode) {
    switch (extended_opcode) {
    case DW_CFA_set_loc: {
         auto current_offset = elf.data_pointer_as_file_offset(cur.position());
         auto loc = parse_eh_frame_pointer(
             elf, cur, cie.fde_pointer_encoding,
             current_offset.off(), text_section_start.addr(),
             plt_start.addr(), fde.initial_location.addr());
         ctx.location = sdb::file_addr{ elf, loc };
         break;
    }
    case DW_CFA_advance_loc1:
         ctx.location += cur.u8() * cie.code_alignment_factor;
         break;
    case DW_CFA_advance_loc2:
         ctx.location += cur.u16() * cie.code_alignment_factor;
         break;
    case DW_CFA_advance_loc4:
         ctx.location += cur.u32() * cie.code_alignment_factor;
         break;
```

如果扩展操作码不为 0，我们就根据它的值进行 `switch`。`DW_CFA_set_loc` 指令接受一个编码指针，并把当前位置设成那个指针值。这个值只会让位置增大。接下来，`DW_CFA_advance_loc{1,2,4}` 指令接受指定字节宽度的定宽整数，并让当前位置前进这么多。

在 `DW_CFA_set_loc` 这个例子里，我们用 `parse_eh_frame_pointer` 来解析编码指针。和往常一样，我们把当前的解析偏移量，以及 `.text` 和 `.got.plt` 节的起始位置作为前两个基址传进去。不过，现在我们还多了一个函数基址：那就是 FDE 的 `initial_location` 字段。定宽的前进操作相对简单；我们只需解析相应的整数类型，然后让位置前进即可。

接下来是定义 CFA 规则的指令：

```cpp
--snip--
case DW_CFA_def_cfa:
    ctx.cfa_rule.reg = cur.uleb128();
    ctx.cfa_rule.offset = cur.uleb128();
    break;
case DW_CFA_def_cfa_sf:
    ctx.cfa_rule.reg = cur.uleb128();
    ctx.cfa_rule.offset = cur.sleb128() * cie.data_alignment_factor;
    break;
case DW_CFA_def_cfa_register:
    ctx.cfa_rule.reg = cur.uleb128();
    break;
case DW_CFA_def_cfa_offset:
    ctx.cfa_rule.offset = cur.uleb128();
    break;
case DW_CFA_def_cfa_offset_sf:
    ctx.cfa_rule.offset = cur.sleb128() * cie.data_alignment_factor;
    break;
case DW_CFA_def_cfa_expression:
    sdb::error::send("DWARF expressions not yet implemented");
```

我们实现六条指令：

- `DW_CFA_def_cfa` 指令接受一个代表 DWARF 寄存器编号 R 的 ULEB128，以及一个代表偏移量 N 的 ULEB128，然后把 CFA 规则定义为 `register_and_offset(R,N)`。
- `DW_CFA_def_cfa_sf` 指令接受一个代表 DWARF 寄存器编号 R 的 ULEB128，以及一个代表偏移量 N 的 SLEB128，然后把 CFA 规则定义为 `register_and_offset(R, N * data_alignment_factor)`。
- `DW_CFA_def_cfa_register` 指令接受一个代表 DWARF 寄存器编号的 ULEB128，并用给定编号替换 CFA 规则当前的寄存器编号，保留原有的偏移量。
- `DW_CFA_def_cfa_offset` 指令接受一个代表偏移量的 ULEB128，并用给定值替换 CFA 规则当前的偏移量，保留原有的寄存器。
- `DW_CFA_def_cfa_offset_sf` 指令接受一个代表偏移量的 SLEB128，并用「给定值乘以 `data_alignment_factor`」替换 CFA 规则当前的偏移量，保留原有的寄存器。
- `DW_CFA_def_cfa_expression` 指令接受一个编码了 DWARF 表达式 E 的 `DW_FORM_exprloc` 操作数，然后把 CFA 规则设为 `expression(E)`。

> 译者注：原书第五条对 `DW_CFA_def_cfa_offset` 的描述实际说的是接受 SLEB128 的情形，这对应的是 `DW_CFA_def_cfa_offset_sf`；代码块中的指令名是正确的。

我们要到第 19 章才会支持 DWARF 表达式，所以如果不得不执行它，我们就抛出一个异常。注意，与 `DW_CFA_offset` 指令不同，这里在把解析出来的偏移量乘以数据对齐因子之前，无需对它们做强制转换，因为它们本身就已经是有符号的。

现在我们来实现寄存器规则。同样地，我们要当心那些需要和有符号数据对齐因子相乘的无符号偏移量：

```cpp
--snip--
case DW_CFA_undefined:
    ctx.register_rules.emplace(cur.uleb128(), undefined_rule{});
    break;
case DW_CFA_same_value:
    ctx.register_rules.emplace(cur.uleb128(), same_rule{});
    break;
case DW_CFA_offset_extended: {
    auto reg = cur.uleb128();
    auto offset = static_cast<std::int64_t>(
        cur.uleb128()) * cie.data_alignment_factor;
    ctx.register_rules.emplace(reg, offset_rule{ offset });
    break;
}
case DW_CFA_offset_extended_sf: {
    auto reg = cur.uleb128();
    auto offset = cur.sleb128() * cie.data_alignment_factor;
    ctx.register_rules.emplace(reg, offset_rule{ offset });
    break;
}
case DW_CFA_val_offset: {
    auto reg = cur.uleb128();
    auto offset = static_cast<std::int64_t>(
        cur.uleb128()) * cie.data_alignment_factor;
    ctx.register_rules.emplace(reg, val_offset_rule{ offset });
    break;
}
case DW_CFA_val_offset_sf: {
    auto reg = cur.uleb128();
    auto offset = cur.sleb128() * cie.data_alignment_factor;
    ctx.register_rules.emplace(reg, val_offset_rule{ offset });
    break;
}
case DW_CFA_register: {
    auto reg = cur.uleb128();
    ctx.register_rules.emplace(
        reg, register_rule{ static_cast<std::uint32_t>(cur.uleb128()) });
    break;
}
case DW_CFA_expression:
    sdb::error::send("DWARF expressions not yet implemented");
case DW_CFA_val_expression:
    sdb::error::send("DWARF expressions not yet implemented");
case DW_CFA_restore_extended: {
    auto reg = cur.uleb128();
    ctx.register_rules.emplace(reg, ctx.cie_register_rules.at(reg));
    break;
}
```

每条指令都接受一个代表「其规则应当被改变的那个 DWARF 寄存器」的 ULEB128。首先，`DW_CFA_undefined` 指令把规则设为 `undefined`，而 `DW_CFA_same_value` 把它设为 `same_value`。

接下来的四条指令都额外接受一个代表偏移量 N 的参数。`DW_CFA_offset_extended` 指令接受一个 ULEB128 操作数，并把规则设为 `offset(N * data_alignment_factor)`。`DW_CFA_offset_extended_sf` 指令接受一个 SLEB128 操作数，并把规则设为 `offset(N * data_alignment_factor)`。`DW_CFA_val_offset` 指令接受一个 ULEB128 操作数，并把规则设为 `val_offset(N * data_alignment_factor)`。`DW_CFA_val_offset_sf` 接受一个 SLEB128 操作数，并把规则设为 `val_offset(N * data_alignment_factor)`。

接下来，`DW_CFA_register` 额外接受一个代表 DWARF 寄存器编号 R 的 ULEB128，并把第一个寄存器操作数的规则设为 `register(R)`。`DW_CFA_expression` 额外接受一个代表 DWARF 表达式 E 的 `DW_FORM_block` 操作数，并把该寄存器的规则设为 `expression(E)`。在执行 E 之前，它会把 CFA 压入 DWARF 表达式栈。（这层含义你会在第 19 章学到。）`DW_CFA_val_expression` 与上一条指令类似，只是它把寄存器的规则设为 `val_expression(E)`。`DW_CFA_restore_extended` 把寄存器规则恢复到 `cie_register_rules` 中的那一条。

最后，我们实现两个栈操作：

```cpp
--snip--
case DW_CFA_remember_state:
    ctx.rule_stack.push_back({ ctx.register_rules, ctx.cfa_rule });
    break;
case DW_CFA_restore_state:
    ctx.register_rules = ctx.rule_stack.back().first;
    ctx.cfa_rule = ctx.rule_stack.back().second;
    ctx.rule_stack.pop_back();
    break;
    }
}
```

`DW_CFA_remember_state` 指令把当前的寄存器规则压入规则栈，而不修改当前的规则集合；而 `DW_CFA_restore_state` 把当前的寄存器规则设为规则栈顶部的那个规则集合，然后从栈中移除该规则集合。

我们覆盖了很多指令，但指令解释器现在算是完成了。要让 `unwind` 函数能跑起来，剩下的工作就是实现寄存器规则的执行了。

为了便于查阅，下面把本章实现的 CFI 指令汇总成一张语义说明表（其余指令，如 `DW_CFA_nop` 等，由 `switch` 的默认分支当作无操作（no-op）处理）：

**表 16-3：本章实现的 CFI 指令语义**

| 指令 | 语义说明 |
|---|---|
| `DW_CFA_advance_loc` | 当前位置前进「低 6 位操作数 × `code_alignment_factor`」 |
| `DW_CFA_offset` | 设寄存器规则为 `offset(N)`，N = 操作数 × `data_alignment_factor` |
| `DW_CFA_restore` | 把该寄存器规则重置为 CIE 寄存器规则中的原始值 |
| `DW_CFA_set_loc` | 用编码指针设置当前位置（location） |
| `DW_CFA_advance_loc1` | 当前位置前进一个 1 字节宽的整数 |
| `DW_CFA_advance_loc2` | 当前位置前进一个 2 字节宽的整数 |
| `DW_CFA_advance_loc4` | 当前位置前进一个 4 字节宽的整数 |
| `DW_CFA_def_cfa` | 定义 CFA 规则为 `register_and_offset(R, N)` |
| `DW_CFA_def_cfa_sf` | 定义 CFA 规则为 `register_and_offset(R, N × data_alignment_factor)` |
| `DW_CFA_def_cfa_register` | 替换 CFA 规则的寄存器编号，保留偏移 |
| `DW_CFA_def_cfa_offset` | 替换 CFA 规则的偏移，保留寄存器 |
| `DW_CFA_def_cfa_offset_sf` | 把 CFA 规则的偏移替换为 N × `data_alignment_factor`，保留寄存器 |
| `DW_CFA_def_cfa_expression` | 把 CFA 规则设为 `expression(E)`（本章未实现） |
| `DW_CFA_undefined` | 设寄存器规则为 `undefined` |
| `DW_CFA_same_value` | 设寄存器规则为 `same_value` |
| `DW_CFA_offset_extended` | 设寄存器规则为 `offset(N × data_alignment_factor)` |
| `DW_CFA_offset_extended_sf` | 同上，N 为 SLEB128 |
| `DW_CFA_val_offset` | 设寄存器规则为 `val_offset(N × data_alignment_factor)` |
| `DW_CFA_val_offset_sf` | 同上，N 为 SLEB128 |
| `DW_CFA_register` | 设寄存器规则为 `register(R)` |
| `DW_CFA_expression` | 设寄存器规则为 `expression(E)`（本章未实现） |
| `DW_CFA_val_expression` | 设寄存器规则为 `val_expression(E)`（本章未实现） |
| `DW_CFA_restore_extended` | 把寄存器规则恢复为 `cie_register_rules` 中的值 |
| `DW_CFA_remember_state` | 把当前寄存器规则与 CFA 规则压入规则栈 |
| `DW_CFA_restore_state` | 从规则栈顶恢复寄存器规则与 CFA 规则，并弹出 |

### 执行寄存器规则

要执行这些寄存器规则，我们应该复制一份旧的寄存器值，遍历规则集合，并根据相关规则修改寄存器值。寄存器规则的类型是 `std::variant<undefined_rule, same_rule, offset_rule, val_offset_rule, register_rule>`，所以我们必须检查几种可能，判断一条规则到底存的是哪种类型，然后再对它操作。为了简单起见，我们选择用一个 `if...then...else` 链来做这件事。在 `sdb/src/dwarf.cpp` 中实现 `execute_unwind_rules`：

```cpp
namespace {
    sdb::registers execute_unwind_rules(
          unwind_context& ctx, sdb::registers& old_regs,
          const sdb::process& proc) {
        auto unwound_regs = old_regs;

        auto cfa_reg_info = sdb::register_info_by_dwarf(ctx.cfa_rule.reg);
        auto cfa = std::get<std::uint64_t>(
            old_regs.read(cfa_reg_info)) + ctx.cfa_rule.offset;
        old_regs.set_cfa(sdb::virt_addr{ cfa });
        unwound_regs.write_by_id(sdb::register_id::rsp, { cfa }, false);

        for (auto [reg, rule] : ctx.register_rules) {
            auto reg_info = sdb::register_info_by_dwarf(reg);

            if (auto undef = std::get_if<undefined_rule>(&rule)) {
                unwound_regs.undefine(reg_info.id);
            }
            else if (auto same = std::get_if<same_rule>(&rule)) {
                // Do nothing.
            }
            else if (auto reg = std::get_if<register_rule>(&rule)) {
                auto other_reg = sdb::register_info_by_dwarf(reg->reg);
                unwound_regs.write(reg_info, old_regs.read(other_reg), false);
            }
            else if (auto offset = std::get_if<offset_rule>(&rule)) {
                auto addr = sdb::virt_addr{ cfa + offset->offset };
                auto value = sdb::from_bytes<std::uint64_t>(
                    proc.read_memory(addr, 8).data());
                unwound_regs.write(reg_info, { value }, false);
            }
            else if (auto val_offset = std::get_if<val_offset_rule>(&rule)) {
                auto addr = cfa + val_offset->offset;
                unwound_regs.write(reg_info, { addr }, false);
            }
        }
        return unwound_regs;
    }
}
```

首先，我们复制一份旧的寄存器。然后，我们通过读取 CFA 规则中指定的那个寄存器的值并加上给定的偏移量，计算出 CFA。我们为旧的寄存器集合设置 CFA。这个栈帧的 CFA 既标记了当前栈帧的起始，也标记了上一个栈帧的结束——它本来就是上一个栈帧的栈指针值，所以我们把 `rsp` 恢复到 CFA 的值。

接着，我们遍历所有的寄存器规则，并把它们应用到我们复制出来的那份寄存器上。对于 `undefined_rule`，我们用给定的寄存器 ID 在新的寄存器集合上调用 `undefine`。如果规则是 `same_rule`，我们对该寄存器无需做任何事：恢复它就是一个无操作（no-op）。对于 `register_rule`，旧值保存在给定的寄存器里，所以我们读出它，并把它写入我们正在恢复的寄存器（务必传 `false` 作为 `commit` 参数，这样就不会把这个值也写回进程）。对于 `offset_rule`，我们读取「当前 CFA 加上给定偏移量」处的内存，并把读到的内容存进该寄存器。`val_offset` 的情况类似，但我们要写入的只是「CFA 加上偏移量」这个值，而不是去读那块内存。最后，我们返回新的寄存器集合。

现在我们可以回溯单个栈帧了，接下来就可以去回溯整个栈，包括处理内联栈帧。

### 回溯整个栈

我们要把栈回溯的代码放到（你猜对了）`sdb::stack` 里。我们需要一个新的类型来表示栈帧（stack frame）。我们还必须在 `sdb::stack` 中创建一个存放栈帧的地方，以及用来跟踪和操作当前栈帧集合的函数。

#### 创建栈帧类型

我们先来定义一个新类型 `sdb::stack_frame`。这个类型应当封装：该栈帧的寄存器集合、在 backtrace 中为该栈帧报告的地址、该栈帧所属函数的 DWARF 信息项（DIE）、该栈帧是否为内联（inlined）的，以及它指向的源位置（source location）。在 `sdb/include/libsdb/stack.hpp` 中添加这个类型：

```cpp
#include <libsdb/registers.hpp>

namespace sdb {
    struct stack_frame {
        registers regs;
        virt_addr backtrace_report_address;
        die func_die;
        bool inlined = false;
        source_location location;
    };
}
```

我们需要专门持有一个用于 backtrace 报告的地址成员，因为当我们回溯栈时，调用者栈帧的程序计数器值会指向那条 `call` 指令之后的指令——也就是被调用者（callee）执行完毕之后会返回到的地方。而我们希望在 backtrace 中报告的是那条 `call` 指令的地址，所以这个值我们要在回溯的过程中计算出来。

#### 跟踪与操作栈帧

现在我们可以用处理栈帧所需的功能来扩充 `sdb::stack` 了：

```cpp
#include <libsdb/types.hpp>

namespace sdb {
    class stack {
    public:
        --snip--
        void simulate_inlined_step_in() {
            --inline_height_;
            current_frame_ = inline_height_;
        }

       void unwind();
       void up() { ++current_frame_; }
       void down() { --current_frame_; }

       span<const stack_frame> frames() const;
       bool has_frames() const { return !frames_.empty(); }
       const stack_frame& current_frame() const { return frames_[current_frame_]; }

       std::size_t current_frame_index() const {
           return current_frame_ - inline_height_;
       }

       const registers& regs() const;
       virt_addr get_pc() const;

   private:
       --snip--
       std::vector<stack_frame> frames_;
       std::size_t current_frame_ = 0;
    };
}
```

我们添加了数据成员来跟踪当前的栈帧集合，以及调试器当前正在检查的那个栈帧。然后我们修改 `simulate_inlined_step_in`，让它在每次发生模拟单步进入（simulated step in）时同时更新当前帧。我们添加了一个 `unwind` 函数，用来填充 `frames_`，它会在进程每次停下时被调用。`up` 和 `down` 函数改变当前正在被调试的栈帧。

`frames` 函数会返回当前的栈帧集合，但其中不包含那些被编译器内联掉的栈帧（我们假装在进程尚未进入那些帧）。`has_frames`、`current_frame` 和 `current_frame_index` 都是简单的取值函数，所以我们以内联方式实现它们。最后，我们加了一些便捷辅助函数，用来获取当前栈帧的寄存器集合和程序计数器。

我们在 `sdb/src/stack.cpp` 中实现这些函数。`unwind` 函数是迄今为止最复杂的，所以我们留到最后再处理。先从 `sdb::stack::frames` 开始，在 `sdb/src/stack.cpp` 中：

```cpp
sdb::span<const sdb::stack_frame>
sdb::stack::frames() const {
    return { frames_.data() + inline_height_,
             frames_.size() - inline_height_ };
}
```

`frames_` 成员中低于 `inline_height_` 的所有帧，都是我们假装在进程尚未进入的内联帧。因此，我们返回的 span 从 `frames_` 向量的 `inline_height_` 偏移处开始，大小等于该向量减去内联高度。

接下来，`regs` 函数长这样：

```cpp
const sdb::registers& sdb::stack::regs() const {
    return frames_[current_frame_].regs;
}
```

我们只需从列表中取出当前帧，然后返回它 `regs` 成员的引用。

`get_pc` 函数只是从 `regs` 的结果中返回程序计数器：

```cpp
sdb::virt_addr sdb::stack::get_pc() const {
    return virt_addr{
        regs().read_by_id_as<std::uint64_t>(sdb::register_id::rip)
    };
}
```

现在我们进入本章可以说最难实现的一个函数：`sdb::stack::unwind`。回顾一下，我们会在进程每次停下时调用这个函数，它应当重新计算当前的栈帧集合。我们在 `sdb/src/target.cpp` 中把 `sdb::target::notify_stop` 的当前实现替换为下面这样：

```cpp
void sdb::target::notify_stop(const sdb::stop_reason& reason) {
    stack_.unwind();
}
```

回溯器的算法相当复杂，尤其是涉及到内联帧的时候。因此，在实现 `unwind` 函数之前，我们会先走查两个完整的例子。

#### 理解回溯算法

理解回溯算法最好的方式，就是走查几个例子，突出内联函数与非内联函数之间的差异。考虑下面这个来自 `force_inline.cpp` 文件的代码：

```cpp
#include <cstdio>

__attribute__((always_inline))
void inlined() {
    puts("I am inlined");
}

void not_inlined() {
    inlined();
    puts("I am not inlined");
}

int main() {
    not_inlined();
}
```

`always_inline` 属性会把跟在它后面的那个函数内联到所有的调用点。因此，这段代码包含一个内联函数和一个非内联函数。为这个程序生成的汇编代码大致如下：

```asm
not_inlined:
1163:        endbr64
1167:       push   %rbp
1168:       mov    %rsp,%rbp
116b:       lea    0xe92(%rip),%rax
1172:       mov    %rax,%rdi
1175:       call   puts
117a:       nop
117b:       lea    0xe8f(%rip),%rax
1182:       mov    %rax,%rdi
1185:       call   puts
118a:       nop
118b:       pop    %rbp
118c:       ret

main:
118d:       endbr64
1191:       push %rbp
1192:       mov    %rsp,%rbp
1195:       call not_inlined
119a:       mov    $0x0,%eax
119f:       pop    %rbp
11a0:       ret
```

在 `not_inlined` 中，从文件地址 0x116b 到 0x117a 的指令，代表的是那个内联函数的内联体（inlined body）。这段代码相关的 DWARF 信息看起来像这样：

```text
DW_TAG_subprogram
  DW_AT_external               yes(1)
  DW_AT_name                   not_inlined
  DW_AT_decl_file              0x00000001 force_inline.cpp
  DW_AT_decl_line              0x00000008
  DW_AT_decl_column            0x00000006
  DW_AT_low_pc                 0x00001163
  DW_AT_high_pc                0x0000118d
  DW_TAG_inlined_subroutine
    DW_AT_abstract_origin        <points to following DW_TAG_subprogram>
    DW_AT_low_pc                 0x0000116b
    DW_AT_high_pc                0x0000117b
    DW_AT_call_file              0x00000001 force_inline.cpp
    DW_AT_call_line              0x00000009
    DW_AT_call_column            0x0000000c

DW_TAG_subprogram
  DW_AT_name                   inlined
  DW_AT_decl_file              0x00000001 /force_inline.cpp
  DW_AT_decl_line              0x00000004
  DW_AT_decl_column            0x00000006
  DW_AT_inline                 DW_INL_inlined
```

它的行表（line table）看起来像这样：

```text
Source lines (from CU-DIE at .debug_info offset 0x0000000b):

          NS new statement, BB new basic block, ET end of text sequence
          PE prologue end, EB epilogue begin
          IS=val ISA number, DI=val discriminator value
<pc>          [lno,col] NS BB ET PE EB IS= DI= uri: "filepath"
0x00001149    [   4,16] NS uri: "force_inline.cpp"
0x00001151    [   5, 9] NS
0x00001160    [   6, 1] NS
0x00001163    [   8,20] NS
0x0000116b    [   5, 9] NS
0x0000117a    [   6, 1] NS
0x0000117b    [ 10, 9] NS
0x0000118a    [ 11, 1] NS
0x0000118d    [ 13,12] NS
0x00001195    [ 14,16] NS
0x0000119a    [ 15, 1] NS
0x000011a1    [ 15, 1] NS ET
```

现在假设进程已经停下，程序计数器指向文件地址 0x1185 所对应的那条指令的加载地址（也就是 `non_inlined` 内部的第二条 `call` 指令）。我们应该报告哪些栈帧，它们各自的内容又是什么？我们只关注 `rip` 寄存器的内容、该指令所属的源位置，以及这个栈帧是否代表一次内联函数调用。

在栈回溯开始的时候，`rip` 会是 0x1185（为简单起见，假设加载地址与文件地址相同）。这个程序计数器值落在 `not_inlined` 这个 DIE 的 `DW_AT_low_pc` 和 `DW_AT_high_pc` 值之间：

```text
DW_AT_low_pc                  0x00001163
DW_AT_high_pc                 0x0000118d
```

这个值并不落在任何一个 `DW_TAG_inlined_subroutine` DIE 的范围内，所以我们知道在这个程序计数器值处没有内联帧。要得到源位置，我们查找与 0x1185 相对应的行表条目：

```text
0x0000117b [    10, 9] NS
```

这是最后一个地址不超过我们所找值的条目，所以它就是正确的条目。因此，当前的栈帧看起来是这样：

```text
Program counter 0x1185
Source location     force_inline.cpp:10
Inlined     false
```

当我们回溯单个帧时，应该得到程序计数器值 0x119a。这一点非常重要：当我们回溯一个栈帧时，被回溯栈帧的程序计数器值会指向那条函数调用**之后**的指令，而不是指向函数调用指令本身。这是因为被回溯的程序计数器值，就是栈下方那个函数的返回地址。

然而，用户期望调试器把位于最深层帧之上的那些函数，报告成「停在了函数调用上」，所以我们需要修正执行调用帧信息指令时收到的那些程序计数器值。我们可以去检查机器码、找到 `call` 指令的开头，但更简单的做法是：直接从被回溯的 PC 值减去 1，然后再到行表里查找那个值。对 0x119a 这个值执行这个操作，会得到条目 `0x00001195 [ 14,16] NS`。于是，我们可以为 `main` 函数生成如下栈帧：

```text
Program counter 0x1195
Source location    force_inline.cpp:14
Inlined   false
```

再往上的帧会给出位于这个 ELF 文件之外的程序计数器值，所以我们就此停止回溯。

当涉及到内联时，栈回溯的过程要复杂一些。假设进程停下时，程序计数器指向文件地址 0x1175 所对应的那条指令的加载地址（也就是内联函数 `inlined` 内部的那条 `call` 指令）。

在栈回溯开始的时候，`rip` 会是 0x1175。我们可以判断出这里有一个内联帧，因为 0x1175 落在了一个 `DW_TAG_inlined_subroutine` DIE 的范围内：

```text
DW_TAG_inlined_subroutine
  DW_AT_abstract_origin       <points to following DW_TAG_subprogram>
  DW_AT_low_pc                0x0000116b
  DW_AT_high_pc               0x0000117b
  DW_AT_call_file             0x00000001 force_inline.cpp
  DW_AT_call_line             0x00000009
  DW_AT_call_column           0x0000000c
```

因为在这个程序计数器值处存在一个内联帧，我们需要为这个位置报告**两个**逻辑栈帧。如果 `inlined` 调用了一个本身也被内联的函数，我们就需要报告三个逻辑栈帧；理论上要报告的帧数量是没有上限的。

我们来试着为这个内联函数计算一个栈帧。程序计数器我们已经有了，然后从行表中取出如下源位置：`0x0000116b [ 5, 9] NS`。这个帧看起来是这样：

```text
Program counter 0x1175
Source location    force_inline.cpp:5
Inlined   true
```

我们现在需要弄清楚外层 `non_inlined` 函数的栈帧应该长什么样。程序计数器不应该是 0x1175：它应当指向内联帧的开头，因为这是与那个逻辑函数调用最贴近的机器指令。同样地，源位置应当指向 `non_inlined` 内部对 `inlined` 的调用所在的位置。

我们通过查看内联子程序 DIE 的 `DW_AT_low_pc` 值来取得程序计数器值：`0x0000116b`。我们不会通过到行表里查找这个值来获取源位置，因为行表会报告内联函数的源位置。相反，我们从内联子程序 DIE 上的 `DW_AT_call_*` 属性取得这个值：

```text
DW_AT_call_file             0x00000001 force_inline.cpp
DW_AT_call_line             0x00000009
```

这个帧看起来是这样：

```text
Program counter 0x116b
Source location    force_inline.cpp:9
Inlined   false
```

然后，我们就按照那个没有内联的例子同样的过程，去回溯代表 `main` 函数的最后一帧，得到这个帧：

```text
Program counter 0x1195
Source location    force_inline.cpp:14
Inlined   false
```

回溯到 `main` 函数之后，就大功告成了。

#### 编写回溯函数

既然我们已经手动走查了一遍回溯过程，现在就试着在 `sdb/src/stack.cpp` 中把 `unwind` 一块一块地实现出来。由于我们移除了 `sdb::target::notify_stop` 里对 `reset_inline_height` 的调用，所以这个函数应该是我们在 `unwind` 内部要调用的第一件事。我们还应该把当前帧设为我们计算出来的任何内联高度：

```cpp
void sdb::stack::unwind() {
    reset_inline_height();
    current_frame_ = inline_height_;
```

接下来，我们会声明一些变量，把当前程序计数器同时以虚拟地址和文件地址的形式存起来。我们还会保存进程和当前寄存器，然后清空旧的栈帧集合：

```cpp
    --snip--
    auto virt_pc = target_->get_process().get_pc();

    auto file_pc = target_->get_pc_file_address();
    auto& proc = target_->get_process();
    auto regs = proc.get_registers();

    frames_.clear();
```

我们要确保程序计数器指向一个有效的 ELF 文件，然后不断地回溯帧，直到我们碰到一个程序计数器位于我们正在操作的 ELF 文件之外的帧（这意味着这个函数属于某个共享库，或者我们已经到达了最顶层帧）：

```cpp
    --snip--
    auto elf = file_pc.elf_file();
    if (!elf) return;

    while (virt_pc.addr() != 0 and elf == &target_->get_elf()) {
        // Create stack_frame objects and unwind another frame.
    }
```

对于每一帧，我们都会计算该程序计数器处的内联栈（inline stack）。如果我们遇到了内联函数，就需要为这个物理帧创建多个 `sdb::stack_frame` 对象，并把它们压入 `frames_`。如果我们没有发现内联函数，则只需创建并压入一个帧。

我们会写一个 `create_base_frame` 函数，用来为内联栈中最底层的函数（它也可能是内联栈中唯一的帧）创建帧；再写第二个函数 `create_inline_stack_frames`，用来处理我们为内联栈需要额外创建的多个帧。在更新了 `frames_` 之后，我们使用调用帧信息再回溯一帧，并更新我们循环所使用的程序计数器值：

```cpp
    --snip--
    while (virt_pc.addr() != 0 and elf == &target_->get_elf()) {
        auto& dwarf = elf->get_dwarf();
        auto inline_stack = dwarf.inline_stack_at_address(file_pc);
        if (inline_stack.empty()) return;

        if (inline_stack.size() > 1) {
            create_base_frame(regs, inline_stack, file_pc, true);
            create_inline_stack_frames(regs, inline_stack, file_pc);
        }
        else {
            create_base_frame(regs, inline_stack, file_pc, false);
        }
        regs = dwarf.cfi().unwind(proc, file_pc, frames_.back().regs);
        virt_pc = virt_addr{
            regs.read_by_id_as<std::uint64_t>(register_id::rip) - 1
        };
        file_pc = virt_pc.to_file_addr(target_->get_elf());

        elf = file_pc.elf_file();
    }
}
```

我们取出计算内联栈所需的 DWARF 信息。如果取不到帧信息，我们就返回。然后我们调用那两个 `create_*` 函数，它们需要当前的寄存器集合以及我们当前正在操作的程序计数器。我们也传入内联栈，这样就不用重新计算它了。对于内联栈，我们给 `create_base_frame` 传入 `true` 作为最后一个参数，表示该帧应当被标记为内联的。反过来，如果我们没有发现内联栈，就传入 `false`，把它标记为非内联的。

注意，在我们回溯一帧之后，在循环之前，我们从返回帧的程序计数器值里减去了 1。回顾一下我们走查过的例子：返回地址指向调用者中那条函数调用**之后**的指令，但我们需要从那条函数调用指令本身继续回溯。把程序计数器减去 1，就把它放进了上一条指令的范围内；这样我们的行表解析器就能找到一个给出那条指令起始地址的行表条目。最后，我们把新的程序计数器计算成一个文件地址，并取出它所关联的 ELF 文件（如果程序计数器指向共享库里的代码，或者指向即时编译（just-in-time compiled）的代码，这个值可能是 `nullptr`）。

在 `sdb/include/libsdb/stack.hpp` 中声明这两个 `create_*` 函数：

```cpp
namespace sdb {
    class stack {
    public:
        --snip--

    private:
        void create_inline_stack_frames(
             const sdb::registers& regs,
             const std::vector<sdb::die> inline_stack,
             file_addr pc);

         void create_base_frame(
             const registers& regs,
             const std::vector<sdb::die> inline_stack,
             file_addr pc,
             bool inlined);

         --snip--
    };
}
```

现在我们来实现 `create_base_frame`，因为它是这两个函数里较简单的一个。它应该往 `frames_` 里添加一个新的栈帧：

```cpp
void sdb::stack::create_base_frame(
      const registers& regs,
      const std::vector<sdb::die> inline_stack,
      file_addr pc,
      bool inlined) {
    auto backtrace_pc = pc.to_virt_addr();
    auto line_entry = pc.elf_file()->get_dwarf().line_entry_at_address(pc);
    if (line_entry != line_table::iterator{})
        backtrace_pc = line_entry->address.to_virt_addr();

    frames_.push_back({ regs, backtrace_pc, inline_stack.back(), inlined });
    frames_.back().location = source_location{
        line_entry->file_entry, line_entry->line };
}
```

如果这不是整个调用栈最底层的帧，那么传给这个函数的程序计数器就指向导致本帧所属函数的那条 `call` 指令内部，所以我们首先得找到那条 `call` 指令的开头。我们做法是：找到与那条指令相对应的行表条目，然后把它的起始地址计算成一个虚拟地址。如果这一帧是整个调用栈最底层的帧，执行这个过程也无害，并且不该修改程序计数器的值。（这个做法会带来额外的开销，但代码更简单。）

我们用给定的寄存器、计算出来的 `call` 指令地址，以及内联栈末尾的那个 DIE，来创建一个新的帧。我们也传入给定的 `inlined` 形参，以便正确地标记这个帧。最后，我们更新该帧的位置，让它指向相关的文件和行。

最后一块拼图是 `create_inline_stack_frames` 函数。这个函数应当反向遍历除基帧（base frame）之外的所有帧，边遍历边创建 `sdb::stack_frame` 对象：

```cpp
void sdb::stack::create_inline_stack_frames(
      const registers& regs,
      const std::vector<sdb::die> inline_stack,
      file_addr pc) {
    for (auto it = inline_stack.rbegin() + 1; it != inline_stack.rend(); ++it) {
        auto inlined_pc = std::prev(it)->low_pc().to_virt_addr();
        frames_.push_back(stack_frame{ regs, inlined_pc, *it });
        frames_.back().inlined = std::next(it) != inline_stack.rend();
        frames_.back().location = std::prev(it)->location();
    }
}
```

我们反向遍历内联栈的帧（基帧已经处理过了），并为它们中的每一个创建条目。因此，我们使用 `rbegin` 和 `rend` 而不是 `begin` 和 `end` 来反向循环，并且给起始迭代器加上 1，以便从倒数第二个元素开始。

对于每一帧，我们往 `frames_` 里添加一个新的 `sdb::stack_frame` 对象。首先，我们计算出「本帧下方的那一帧被内联进来」所在地址，它就是这个下方帧的 `low_pc` 值。我们用与基帧相同的寄存器集合、计算出来的内联地址，以及指向相关函数的 DIE，来创建一个新的 `sdb::stack_frame`。

除了 `inline_stack` 上的第一个帧之外，所有帧都应该被标记为内联的，所以我们要根据「把这个迭代器递增是否能到达列表开头」（不是结尾，因为我们是反向走的）来设置该帧的 `inlined` 成员。我们还根据这个内联地址来更新该帧的位置。

如果你已经看到这里，那么你已经成功实现了一个完整的栈回溯器。这是整本书中最复杂的部分之一，所以花点时间自我庆祝一下吧。接下来，我们要把这个回溯器接入用户界面，而那部分要简单得多。

### 把栈回溯暴露给用户

我们必须从几个方面增强调试器的用户界面。首先，我们会添加 `up` 和 `down` 命令，用来改变当前正在被检查的栈帧。我们还会让读寄存器的命令作用于当前栈帧，并添加一个 backtrace 命令。

我们不会支持在当前栈帧上写寄存器，因为这样做并非在所有情况下都可行（例如，对于未定义的寄存器），而且在某些情况下，它还可能破坏程序状态（例如，如果某个 `register_rule` 的当前值同时也存在于被调用者中）。

我们先从 `up` 和 `down` 命令开始。

#### 添加 up 和 down 命令

`up` 和 `down` 命令应当调用目标（target）栈上的 `up` 和 `down` 函数，然后打印当前的代码位置。我们把打印代码的功能从 `handle_stop` 中抽出来，以便复用。在 `sdb/tools/sdb.cpp` 中像这样修改 `handle_stop`：

```cpp
namespace {
    void handle_stop(sdb::target& target, sdb::stop_reason reason) {
        print_stop_reason(target, reason);
        if (reason.reason == sdb::process_state::stopped) {
            print_code_location(target);
        }
    }
}
```

我们把 `if` 语句块里的主体拿出来，替换成对一个 `print_code_location` 的调用，稍后我们来实现它。在把那段旧代码搬到 `print_code_location` 里的同时，我们也可以简化它，因为现在栈会告诉我们应当打印哪段代码：

```cpp
namespace {
    void print_code_location(sdb::target& target) {
        if (target.get_stack().has_frames()) {
            auto& frame = target.get_stack().current_frame();
            print_source(frame.location.file->path, frame.location.line, 3);
        }
        else {
            print_disassembly(target.get_process(), target.get_process().get_pc(), 5);
        }
    }
}
```

如果我们有足够的调试信息来回溯栈，我们就取出当前帧，并打印对应的代码，附带三行上下文。否则，我们就打印程序计数器附近的反汇编（disassembly）。

我们会在 `handle_command` 函数中添加命令，用来更新当前帧并打印代码位置。在 `sdb/tools/sdb.cpp` 中，在 `disassemble` 命令的处理分支**之前**创建这些分支，这样 `d` 就会运行 `down` 命令而不是 `disassemble`：

```cpp
namespace {
    void handle_command(
          std::unique_ptr<sdb::target>& target,
          std::string_view line) {
        --snip--
        else if (is_prefix(command, "up")) {
            target->get_stack().up();
            print_code_location(*target);
        }
        else if (is_prefix(command, "down")) {
            target->get_stack().down();
            print_code_location(*target);
        }
        --snip--
    }
}
```

还要在 `print_help` 中为这些命令添加帮助信息：

```cpp
namespace {
    void print_help(const std::vector<std::string>& args) {
         if (args.size() == 1) {
             std::cerr << R"(Available commands:
--snip--
down         - Select the stack frame below the current one
--snip--
up           - Select the stack frame above the current one
--snip--
)";
         }
         --snip--
}
```

现在我们可以转到读取寄存器了。

#### 读取其他栈帧的寄存器

因为用户现在可以使用 `up` 和 `down` 命令来选择活跃的栈帧，他们会期望调试器报告的任何寄存器都对应于所选择的栈帧，而不是最深层那个。我们来修改当前的寄存器命令，让它们做到这一点。

由于寄存器命令必须查看调用栈，我们需要把 `sdb::target` 而不是 `sdb::process` 传给 `handle_register_command`。修改 `handle_command` 内部的调用：

```cpp
namespace {
    void handle_command(
          std::unique_ptr<sdb::target>& target,
          std::string_view line) {
        --snip--
        else if (is_prefix(command, "register")) {
            handle_register_command(*target, args);
        }
        --snip--
    }
}
```

更新 `handle_register_command`，让它接受 target，然后把它转发给 `handle_register_read`：

```cpp
namespace {
    void handle_register_command(
        sdb::target& target,
        const std::vector<std::string>& args) {
        --snip--
        if (is_prefix(args[1], "read")) {
            handle_register_read(target, args);
        }
        else if (is_prefix(args[1], "write")) {
            handle_register_write(target.get_process(), args);
        }
        --snip--
    }
}
```

把第一个形参从进程更新为 `sdb::target& target`，然后把 `target` 传给 `handle_register_read`。同时也要更新对 `handle_register_write` 的调用，从 target 中取出进程对象。

接下来，修改 `handle_register_read`，让它从调用栈而不是从进程里获取要打印的寄存器。同时也要处理未定义的寄存器：

```cpp
namespace {
    void handle_register_read(
       ❶ sdb::target& target,
          const std::vector<std::string>& args) {
        auto format = [](auto t) {
            --snip--
        };

        ❷ auto& regs = target.get_stack().regs();
         auto print_register_value = [&](auto info) {
             if (regs.is_undefined(info.id)) {
                 fmt::print("{}:\tundefined\n", info.name);
             }
             else {
                 auto value = regs.read(info);
                 fmt::print("{}:\t{}\n", info.name, std::visit(format, value));
             }
         };

         if (args.size() == 2 or
             (args.size() == 3 and args[2] == "all")) {
             for (auto& info : sdb::g_register_infos) {
                 if (args.size() == 3 or info.type == sdb::register_type::gpr) {
                     print_register_value(info);
                 }
             }
         }
         else if (args.size() == 3) {
             try {
                 auto info = sdb::register_info_by_name(args[2]);
                 print_register_value(info);
             }
             catch (sdb::error& err) {
                 std::cerr << "No such register\n";
                 return;
             }
         }
         else {
             print_help({ "help", "register" });
         }
     }
}
```

把第一个形参更新为 target 的引用 ❶。取出当前栈帧的寄存器引用，并声明一个 lambda 函数，用来打印某个寄存器的值，或者指明该寄存器是未定义的 ❷。然后，修改那些执行寄存器打印的代码块，让它们调用 `print_register_value`。

#### 打印回溯

现在我们可以去打印 backtrace 了。在 `sdb/tools/sdb.cpp` 中添加一个 `print_backtrace` 函数，把调用栈的概要打印到控制台：

```cpp
namespace {
    void print_backtrace(const sdb::target& target) {
        auto& stack = target.get_stack();
        auto i = 0;
        for (auto& frame : stack.frames()) {
            auto pc = frame.backtrace_report_address;
            auto func_name = target.function_name_at_address(pc);

            std::string message = i == stack.current_frame_index() ? "*" : " ";
            message += fmt::format("[{}]: {:#x} {}", i++, pc.addr(), func_name);
            if (frame.inlined) {
                message += fmt::format(" [inlined] {}", *frame.func_die.name());
            }
            fmt::print("{}\n", message);
        }
    }
}
```

我们从 target 取出调用栈，并为栈帧初始化一个循环计数器。然后我们遍历每个帧，打印出它的概要。对于每一帧，我们取出回溯器说要用于 backtrace 报告的那个地址，并取出与之对应的函数名。接下来，我们计算一条要打印的消息。如果循环计数器与当前帧索引（current frame index）相等，我们就在这条概要行的开头放一个星号（*），表示它是活跃帧。然后我们附上循环计数器、程序计数器值和函数名。如果这个帧是内联的，我们就给它加一个标记，并给出内联函数的名字。最后，我们把这条消息打印出来。

在 `handle_command` 中添加一个调用 `print_backtrace` 的命令：

```cpp
namespace {
    void handle_command(
          std::unique_ptr<sdb::target>& target,
          std::string_view line) {
        --snip--
        else if (is_prefix(command, "backtrace")) {
            print_backtrace(*target);
        }
        --snip--
    }
}
```

回溯的主要实现到这里就完成了！现在我们可以回到 `sdb::target::step_out` 的实现，改用栈回溯器，而不是用 `rbp` 寄存器。而且，因为我们已经知道当前有多少个栈帧，所以我们可以通过反复运行到返回地址，直到某个栈帧被弹出，从而支持从递归函数中单步跳出（step out）。在 `sdb/src/target.cpp` 中，把 `frame_pointer`、`return_address_bytes` 和 `return_address` 这几个变量的定义替换为下面这样：

```cpp
    --snip--
    auto& regs = stack.frames()[stack.current_frame_index() + 1].regs;
    virt_addr return_address{
        regs.read_by_id_as<std::uint64_t>(register_id::rip)
    };

    sdb::stop_reason reason;
    for (auto frames = stack.frames().size();
        stack.frames().size() >= frames;) {
        reason = run_until_address(return_address);
        if (!reason.is_breakpoint()
             or process_->get_pc() != return_address) {
             return reason;
        }
    }
    return reason;
    --snip--
```

我们取出本帧之上的那个栈帧，并取得该帧的程序计数器值，它将会是当前帧的返回地址。然后我们不断地运行到那个地址，直到栈帧的数量少于单步过程开始时的数量为止。和往常一样，如果进程因为某种其他原因而停下，我们就返回那个原因。

### 测试

现在我们可以写一个小小的测试来验证代码。启动 `test/targets/step`，在 `scratch_ears` 上设一个断点，然后让进程继续。由于在 `scratch_ears` 的第一条指令处有**两层**内联，进程会停在该函数之上两帧的 `find_happiness` 里。单步进入（step in）两次，进入 `scratch_ears` 内部，然后生成一个 backtrace。它应该看起来像这样：

```text
$ tools/sdb test/targets/step
Launched process with PID 3046
sdb> break set scratch_ears
sdb> c

Process 1716 stopped with signal TRAP at 0x555555555195,
step.cpp:5 (find_happiness) (breakpoint 1)
  12 }
  14 void find_happiness() {
> 15      pet_cat();
  16      std::puts("Found happiness");
  17 }
  19 int main() {
sdb> step
Process 1716 stopped with signal TRAP at 0x555555555195,
step.cpp:5 (find_happiness) (single step)
    8 __attribute__((always_inline))
    9 void pet_cat() {
> 10      scratch_ears();
  11      std::puts("Done petting cat");
  12 }
  14 void find_happiness() {
sdb> step
Process 1716 stopped with signal TRAP at 0x555555555195,
step.cpp:5 (find_happiness) (single step)
  3 __attribute__((always_inline))
  4 void scratch_ears() {
> 5      std::puts("Scratching ears");
  6 }
  8 __attribute__((always_inline))
  9 void pet_cat() {
sdb> back
*[0]: 0x555555555195 find_happiness [inlined] scratch_ears
 [1]: 0x555555555195 find_happiness [inlined] pet_cat
 [2]: 0x555555555195 find_happiness
 [3]: 0x5555555551cf main
```

注意，由于内联的关系，前三个帧都有相同的程序计数器值。

我们把这个练习变成一个自动化测试。在 `sdb/test/tests.cpp` 中添加一个新的测试用例：

```cpp
TEST_CASE("Stack unwinding", "[unwind]") {
    auto target = target::launch("targets/step");
    auto& proc = target->get_process();

    target->create_function_breakpoint("scratch_ears").enable();
    proc.resume();
    proc.wait_on_signal();
    target->step_in();
    target->step_in();

    std::vector<std::string_view> expected_names = {
        "scratch_ears",
        "pet_cat",
        "find_happiness",
        "main"
    };

    auto frames = target->get_stack().frames();
    for (auto i = 0; i < frames.size(); ++i) {
        REQUIRE(frames[i].func_die.name().value()
            == expected_names[i]);
    }
}
```

我们按照和之前相同的步骤：启动测试程序，在 `scratch_ears` 上设断点，恢复执行，单步进入两次，然后检查 backtrace。我们确保 backtrace 报告的函数正是我们所期望的那些。这个测试应该能通过。

这是一个非常小的测试，但如果我们把栈回溯彻底弄坏了，我们就会知道。

### 本章小结

在本章中，你学习了 ELF 文件如何表达栈回溯信息。你为这些信息编写了解析器，并据此创建了一个用来回溯调用栈中某一帧的函数。然后你基于这个设施实现了一个完整的栈回溯器。利用这个回溯器，你为调试器增加了切换正在被调试的活跃栈帧、从不同的帧读取寄存器值，以及生成 backtrace 的能力。

在下一章，我们会暂时离开 DWARF 解析，去看看进程如何加载共享库，以及我们如何追踪这种加载。

### 自测题

1. DWARF 调用帧信息支持哪些寄存器恢复规则？
2. 为什么 `undefined` 寄存器规则是必要的？
3. 在 DWARF 调用信息中可以表达哪些 CFA 规则？
4. 内联是如何让栈回溯变得复杂的？

（答案见附录）


## 第 17 章　共享库

> 我们在走廊中穿行，搜寻书架，把它们重新整理，在层层刺耳而语无伦次的嘈杂里寻找有意义的字句，阅读过去的歷史与我们的未来，收集我们自己的思绪，也收集他人的思绪，并不时瞥见一面面镜子，在镜中我们或许能认出信息所生的造物。
> ——豪尔赫·路易斯·博尔赫斯，《巴别图书馆》

到目前为止，我们的讨论一直局限于包含程序入口点的那个可执行文件内部的代码。然而，许多程序都依赖共享库，而共享库的代码位于一个完全不同的 ELF 文件中，并带有另一套 DWARF 信息。

更麻烦的是，程序并不总是在启动时加载共享库，因为它们可能会在运行时通过 `dlopen` 打开这些库。在 Linux 上，绝大多数插件系统都是这样工作的：程序的使用者把共享库放进一个已知的文件夹，程序再打开这些库，并调用其中具有已知名称的初始化例程。

在本章中，你将学习 Linux 系统是如何加载程序的，并为你的调试器添加追踪共享库加载与卸载的功能。借助这个追踪器，你将让调试器支持在跨共享库边界的位置设置断点，并执行栈回溯。

> 因为你到现在大概已经受够了处理 DWARF 信息，所以你愿意听到这个好消息：接下来的两章我们一行 DWARF 解析都不会做。

### 程序加载

程序加载（program loading）是把一个可执行文件从文件系统取出来、载入内存、为执行做好准备，然后跳转到其入口点的过程。回顾第 11 章可知，ELF 文件被划分为多个段（segment）。程序头（program header）描述了与程序加载相关的那些段。例如，下面是 `readelf` 生成的 hello_sdb 程序的程序头文本转储：

```text
$ readelf -l test/targets/hello_sdb
--snip--
  Type            Offset             VirtAddr           PhysAddr
                 FileSiz            MemSiz              Flags Align
  PHDR            0x0000000000000040 0x0000000000000040 0x0000000000000040
                 0x00000000000002d8 0x00000000000002d8 R       0x8
  INTERP          0x0000000000000318 0x0000000000000318 0x0000000000000318
                 0x000000000000001c 0x000000000000001c R       0x1
       [Requesting program interpreter: /lib64/ld-linux-x86-64.so.2]
  LOAD            0x0000000000000000 0x0000000000000000 0x0000000000000000
                 0x0000000000000628 0x0000000000000628 R       0x1000
  LOAD            0x0000000000001000 0x0000000000001000 0x0000000000001000
                 0x0000000000000175 0x0000000000000175 R E     0x1000
  LOAD            0x0000000000002000 0x0000000000002000 0x0000000000002000
                 0x00000000000000f4 0x00000000000000f4 R       0x1000
❶ LOAD            0x0000000000002db8 0x0000000000003db8 0x0000000000003db8
                 0x0000000000000258 0x0000000000000260 RW      0x1000
  DYNAMIC         0x0000000000002dc8 0x0000000000003dc8 0x0000000000003dc8
                 0x00000000000001f0 0x00000000000001f0 RW      0x8
  NOTE            0x0000000000000338 0x0000000000000338 0x0000000000000338
                 0x0000000000000030 0x0000000000000030 R       0x8
  NOTE            0x0000000000000368 0x0000000000000368 0x0000000000000368
                 0x0000000000000044 0x0000000000000044 R       0x4
  GNU_PROPERTY    0x0000000000000338 0x0000000000000338 0x0000000000000338
                 0x0000000000000030 0x0000000000000030 R       0x8
  GNU_EH_FRAME    0x0000000000002010 0x0000000000002010 0x0000000000002010
                 0x0000000000000034 0x0000000000000034 R       0x4
  GNU_STACK       0x0000000000000000 0x0000000000000000 0x0000000000000000
                 0x0000000000000000 0x0000000000000000 RW      0x10
  GNU_RELRO       0x0000000000002db8 0x0000000000003db8 0x0000000000003db8
                 0x0000000000000248 0x0000000000000248 R       0x1
--snip--
```

这个表中的每一对行描述一个段（你可以给 `readelf` 传 `-W` 标志，让它每个条目显示在一行上）。如你所见，每个段都指定了类型、起始的文件偏移、相关的文件地址、相关的物理地址（在 Linux 上被忽略，因为用户空间程序不允许直接访问物理内存）、它在 ELF 文件中的字节大小、载入内存后的字节大小、权限标志，以及段对齐。段对齐通常是一个内存页的大小（在 x64 上通常是 4KiB），并且 LOAD 段的偏移和虚拟地址相对于对齐边界的偏移量必须相同（换句话说，它们对对齐值同余）。这样就可以把文件页 `mmap` 进内存。

在某些情况下，内存中的大小可能与磁盘上的大小不同。例如，第 5 段 ❶（段编号从 0 开始）的文件大小是 `0x258`，但内存大小是 `0x260`。这是因为该段包含了程序未初始化的全局数据，也就是一批程序运行时才会填入的 0 字节。既然在二进制文件里存一堆 0 毫无意义，这个程序头就改为指示加载器为未初始化的全局变量多分配 8 个字节。

一个段的类型可以是下列任一一种：

```text
LOAD     指定一个要载入内存、位于给定文件地址的段。
DYNAMIC  指定动态链接信息。
INTERP   指定动态链接器路径的位置与大小。
NOTE     指定关于该二进制文件的辅助信息的位置与大小。这个段常用于提供核心转储相关的信息，或者在链接器与 C 标准库之间通信。
PHDR     指定程序头自身要载入到哪里，以便其他工具（比如调试器！）能够读取它们。
TLS      提供关于线程局部存储（TLS）的信息。
GNU_EH_FRAME  定位栈回溯信息（并指向与 .eh_frame 节相同的内存）。
GNU_PROPERTY  指定一个特殊的 NOTE 节，其中包含动态链接器专用的信息。它指向与 .note.gnu.property 节相同的内存。
GNU_RELRO  某些已载入的段需要重定位，即动态链接器把对外部符号的引用解析到它们在内存中的正确位置。类型为 GNU_RELRO 的节标记了重定位完成后应当设为只读的内存区域。
GNU_STACK  指示栈是否应当可执行。
```

你会在 SYSV ABI 中找到大多数段类型的定义，但 `GNU_*` 那些是 GCC 的扩展。

加载过程是否涉及动态链接器，差别很大；当可执行文件是地址无关的（position-independent），或者依赖共享库（包括标准库）时，就会用到动态链接器。我们先考虑动态链接器不参与时的程序加载，再考虑它参与时的情况。

#### 静态可执行文件

我们称那些不需要动态链接器的可执行文件为静态可执行文件（static executable），它们的程序头里不包含 INTERP 段。

因为程序加载是一项特权操作，加载可执行文件的代码位于 Linux 内核之中。当一个程序通过调用某个 `exec` 函数请求内核加载程序时，内核首先清理掉旧进程中它不再需要的任何信息。例子包括多余的正在运行的线程、旧的内存映射、任何标记了 `O_CLOEXEC` 的文件描述符，以及信号处理函数。

清理完旧进程之后，内核开始为新进程做准备。它分配内存来容纳进程的栈，然后遍历程序头里的所有 LOAD 段，把它们载入到正确的位置。

内核把一个特殊的 ELF 文件——虚拟动态共享对象（vDSO）——完整地映射进进程的地址空间。vDSO 是一个共享库，它通过直接从内核空间读取来实现某些系统调用，而无需切换到内核态，从而让这些系统调用的运行速度大约快四倍。在 x64 上，vDSO 里实现的系统调用有 `clock_gettime`、`getcpu`、`gettime` 和 `gettimeofday`。

一旦设好了虚拟地址空间，内核就初始化进程的栈。它在栈顶放上辅助向量（auxiliary vector，你在第 11 章学过）、进程的环境变量，以及命令行参数。最后，内核跳回用户空间中的程序入口点。

接下来我们看动态链接是如何改变这个加载过程的。

#### 动态可执行文件

动态可执行文件（dynamic executable）在其程序头中列出了 INTERP 段，并且以几种方式改变了我们刚刚讨论的加载过程。

其中一种方式是地址空间布局随机化（ASLR），在第 7 章讨论过。动态可执行文件并不一定是地址无关的，因为它们可能是依赖共享库的非 PIE 可执行文件；但对于没有显式禁用 ASLR 的 PIE，内核会把栈分配到一个随机位置，并把程序头中指定的文件地址整体偏移一个随机值。

下一个重大区别是：内核在设好程序执行环境后最终跳转去的入口点，并不是我们要运行的那个程序的入口点，而是动态链接器的入口点。动态链接器运行在用户空间而非内核中，这有几个好处。例如，我们可以给链接器打补丁、做改进，而不必重新加载内核；而且安全隐患也更少，因为链接器无法执行任意的特权操作。因此，内核加载 INTERP 段中指定的动态链接器，为它搭建一个可以运行其中的地址空间，把要加载的 ELF 文件交给它，然后切换到动态链接器去执行。

动态链接器有两项主要工作：加载依赖和进行重定位。第一项工作是找到它要加载的程序在磁盘上的依赖项，然后把这些依赖映射进新进程的虚拟内存。第二项工作是调整任何对程序加载位置敏感的引用，做法是把这些引用指向相关函数或变量的真实虚拟地址。这些引用可能指向主可执行文件内部的其他位置，也可能指向某个共享库的一部分。

在接下来的两节中，我会更详细地讨论依赖加载和重定位。

### 加载依赖

依赖的加载涉及几条通信通道。动态链接器需要关于新程序运行环境的信息，还必须知道要加载哪个程序。内核在加载动态链接器时提供了这些细节。链接器还需要关于程序所依赖的共享库的信息，这些信息它从程序 ELF 文件的 `.dynamic` 节获取，该节由程序头中的 DYNAMIC 段指向。最后，动态链接器必须把关于它已加载的共享库的信息（包括它们的虚拟地址是什么）传递给其他工具，比如我们的调试器。它借助一个 rendezvous 结构来完成这件事，该结构由链接器维护在运行进程的地址空间里。

#### .dynamic 节

大体上，`.dynamic` 节由编译器和静态链接器在生成被加载程序的 ELF 文件时填充。这个节向动态链接器传达关于依赖和重定位的信息。它作为常规加载过程的一部分被载入内存，动态链接器会更新它，以便向运行中的程序以及任何与它交互的工具提供额外信息。

`.dynamic` 节由一组条目构成。每个条目有一个 tag 和一个 value，列表以一个 tag 和 value 都为 0 的条目结束。SYSV ABI、LSB 和 GNU 扩展一起定义了这个节可以存放的好几十种条目类型。许多都与我们无关，所以我不会全部讨论。相反，我会给你看一个 hello_sdb 可执行文件的 `.dynamic` 节示例，并指出其中几个最有意思的条目：

```text
$ readelf -d test/targets/hello_sdb
Dynamic section at offset 0x2dc8 contains 27 entries:
  Tag               Type                 Name/Value
 0x0000000000000001 (NEEDED)             Shared library: [libc.so.6]
 0x000000000000000c (INIT)               0x1000
 0x000000000000000d (FINI)               0x1168
 0x0000000000000019 (INIT_ARRAY)         0x3db8
 0x000000000000001b (INIT_ARRAYSZ)       8 (bytes)
 0x000000000000001a (FINI_ARRAY)         0x3dc0
 0x000000000000001c (FINI_ARRAYSZ)       8 (bytes)
 0x000000006ffffef5 (GNU_HASH)           0x3b0
 0x0000000000000005 (STRTAB)             0x480
 0x0000000000000006 (SYMTAB)             0x3d8
 0x000000000000000a (STRSZ)              141 (bytes)
 0x000000000000000b (SYMENT)             24 (bytes)
 0x0000000000000015 (DEBUG)              0x0
 0x0000000000000003 (PLTGOT)             0x3fb8
 0x0000000000000002 (PLTRELSZ)           24 (bytes)
 0x0000000000000014 (PLTREL)             RELA
 0x0000000000000017 (JMPREL)             0x610
 0x0000000000000007 (RELA)               0x550
 0x0000000000000008 (RELASZ)             192 (bytes)
 0x0000000000000009 (RELAENT)            24 (bytes)
 0x000000000000001e (FLAGS)              BIND_NOW
 0x000000006ffffffb (FLAGS_1)            Flags: NOW PIE
 0x000000006ffffffe (VERNEED)            0x520
 0x000000006fffffff (VERNEEDNUM)         1
 0x000000006ffffff0 (VERSYM)             0x50e
 0x000000006ffffff9 (RELACOUNT)          3
 0x0000000000000000 (NULL)               0x0
```

如你所见，这个节有 27 个条目。你可以查阅 LSB 核心规范通用部分第 11.3 节中的名称来了解它们的更多信息。最有趣的条目包括下列这些：

```text
NEEDED    命名可执行文件所依赖的一个共享库。在本例中，程序依赖 libc.so.6，也就是 C 标准库。动态链接器会在多个目录中搜索这个库，包括 /lib 这类默认系统位置、本 .dynamic 节中 RPATH 条目所指定的任何目录，以及 LD_LIBRARY_PATH 环境变量指定的目录，等等。
INIT      指定在 main 之前调用的一个函数。
FINI      指定在 main 退出之后调用的一个函数。
DEBUG     指定一个指向动态链接器 rendezvous 结构的指针。注意，在 ELF 文件中它是 0；动态链接器会在把 .dynamic 节载入内存后对它进行重定位。
PLTGOT    指定一个指向过程链接表（PLT）的指针，用于实现对跨共享库的函数调用。
RELA      指定该二进制文件的重定位。
```

就我们的目的而言，这些条目里最重要的是 DEBUG。我们来看看它运行时所指向的结构体的格式。

#### rendezvous 结构

rendezvous 结构是一块内存区域，动态链接器用它来与需要追踪共享库加载与卸载的调试器及其他工具通信。它的结构如下：

```cpp
struct r_debug {
    int r_version;
    struct link_map *r_map;
    ElfW(Addr) r_brk;
    enum {
        RT_CONSISTENT,
        RT_ADD,
        RT_DELETE,
    } r_state;
    ElfW(Addr) r_ldbase;
};
```

`r_version` 字段指定 rendezvous 结构的版本号。通常它是 1，但如果库是用 `dlmopen` 系统调用而非 `dlopen` 打开的（注意多了一个 m），它就是 2。这个系统调用远没有那么常用，所以我们不去管它。`r_map` 字段是指向一个链表（linked list）的指针，该链表保存着已加载动态库的信息。我稍后会给你看 `link_map` 的定义。

`r_brk` 字段是指向动态链接器内部 `_dl_debug_state` 函数的指针。它是一个完全为空的函数，在链接器加载或卸载一个共享库之前和之后都会被调用。思路是：调试器可以在这个函数上设置断点，每当命中，就重新读取该结构的 `r_map` 成员，以了解已映射库的任何变化。

`r_state` 字段指定已加载库列表的状态。如果该成员是 `RT_ADD` 或 `RT_DELETE`，说明链接器即将向 `r_map` 添加或从中移除一个条目；而如果该成员是 `RT_CONSISTENT`，说明操作已完成，调试器可以读取更新后的 `r_map` 成员。最后，`r_ldbase` 字段是动态链接器自身的加载地址。

`link_map` 类型有十几个以上的字段，但我们可以把其中大多数视为链接器的实现细节，它们可能在不另行通知的情况下发生变化。我们只应当依赖这里给出的五个字段：

```cpp
struct link_map {
    ElfW(Addr) l_addr;
    char *l_name;
    ElfW(Dyn) *l_ld;
    struct link_map *l_next;
    struct link_map *l_prev;
    --snip--
};
```

已加载库列表中的每一项描述一个共享库或主可执行文件的信息。`l_addr` 条目是该库被加载到的虚拟地址，而 `l_name` 是已加载 ELF 文件的路径。对于主可执行文件，路径为空；对于 vDSO，路径是 `linux-vdso.so.1`，它在磁盘上其实并不存在。除此之外，它是磁盘上该 ELF 文件的绝对路径。

`l_ld` 字段是该目标文件已加载的 `.dynamic` 节的虚拟地址；`l_next` 是指向链表中下一项的指针，以空指针结束；`l_prev` 是指向链表中前一项的指针。对于列表中的第一项，它是空指针。

注意，在动态链接器完成工作、然后跳转到它正在加载的可执行文件的真实入口点之前，我们不能认为 rendezvous 结构已经初始化完毕。

至此，我们应该已经掌握了足够的信息，可以在调试器中追踪共享库的加载了。在实现这个功能之前，我们先讨论一下重定位，这能帮你理解动态链接器的工作，并理解那些对外部符号的引用是如何编码进汇编指令的。

### 重定位

动态链接器在进行重定位时需要解析两类重要的引用：对数据的引用和对函数的引用。数据引用处理起来要容易得多，所以我们先看它们。

主可执行文件里的代码可能会引用某个共享库里的全局变量，反之亦然。要看一个例子，把下面的代码保存到名为 `sdb/test/targets/marshmallow.cpp` 的文件中：

```cpp
#include <iostream>
int libmeow_client_cuteness = 100;
bool libmeow_client_is_cute();

int main() {
    std::cout << "Cuteness rating: " << libmeow_client_cuteness << '\n';
    std::cout << "Is cute: " << std::boolalpha << libmeow_client_is_cute() << '\n';
}
```

这个程序定义了一个 `libmeow_client_cuteness` 变量和一个名为 `libmeow_client_is_cute` 的函数，后者的定义存在于别处（我们接下来会写）。在 `main` 里，它打印出可爱度评分，然后打印调用 `libmeow_client_is_cute` 的结果（这里的 `std::boolalpha` 会让程序打印 `true` 或 `false`，而不是 1 或 0）。

在一个新的 `sdb/test/targets/libmeow.cpp` 文件中，定义 `libmeow_client_is_cute` 函数，并使用 `libmeow_client_cuteness` 变量：

```cpp
extern int libmeow_client_cuteness;

bool libmeow_client_is_cute() {
    return libmeow_client_cuteness > 50;
}
```

现在从这个文件构建一个共享库，从 `marshmallow.cpp` 文件创建一个可执行文件，并通过对 `sdb/test/targets/CMakeLists.txt` 添加这个文件把它们链接在一起：

```cmake
add_test_cpp_target(marshmallow)
add_library(meow SHARED "libmeow.cpp")
target_compile_options(meow PRIVATE -g -O0 -fPIC -gdwarf-4)
target_link_libraries(marshmallow PRIVATE meow)
```

`SHARED` 关键字指定我们要构建一个共享库而不是静态库。我们传入 `-fPIC` 参数来告诉编译器输出地址无关代码（position-independent code）。

在 `marshmallow` 可执行文件和 `libmeow.so` 中，加载 `libmeow_client_cuteness` 值的机器码必须指向同一块内存位置，程序才能运行。我的 GCC 版本选择对 `marshmallow` 可执行文件里的加载指令使用 RIP 相对寻址（RIP-relative addressing）；这会从相对于当前程序计数器的地址加载值，因此该地址无需重定位。你可以通过查看反汇编来确认这一点（这里我传了 `--no-show-raw-insn` 标志，以免显示机器码的原始字节）：

```text
$ objdump -D --no-show-raw-insn test/targets/marshmallow
--snip--
1252:       mov    0x2db8(%rip),%eax        # 4010 <libmeow_client_cuteness>
1258:       mov    %eax,%esi
--snip--
```

这从这样一个地址加载值：把当前指令之后的程序计数器虚拟地址偏移 `0x2db8`。如输出所示，那条指令之后的程序计数器拥有文件地址 `0x1258`，因此该值将从文件地址 `0x4010` 加载。如果我们导出可执行文件的 `.data` 节，就能看到这个地址存放着 100，也就是 `libmeow_client_cuteness` 的值：

```text
$ readelf -x .data test/targets/marshmallow
Hex dump of section '.data':
  0x00004000 00000000 00000000 08400000 00000000 .........@......
  0x00004010 64000000                            d...
```

`0x4010` 处的值是 `0x64`，即十进制的 100。

然而，对于 `libmeow.so` 内部的引用，过程要复杂一点。一个简单的办法是：把 `libmeow.so` 里对 `libmeow_client_cuteness` 的加载指令重定位，让它指向该变量在 `marshmallow` 可执行文件中所处的位置。但这个办法有个问题：链接器无法对 `libmeow_client_is_cute` 函数代码里对 `libmeow_client_cuteness` 的引用做重定位，因为 `.text` 节出于安全原因通常被加载为只读。即便它能重定位，程序也可能有一万处对 `libmeow_client_cuteness` 的引用，那样链接器就需要对代码做一万处修改，这可能显著拖慢进程的启动。

链接器用全局偏移表（GOT）解决了这个问题。

#### 全局偏移表

全局偏移表（GOT）使得更新那些位于只读节中的引用成为可能。它也通过只更新一个位置、而不是每处引用，来实现对一个符号的重定位。

基本思路是给外部符号引用引入一层间接。程序不是直接读一个地址来取变量，而是先从全局偏移表读取该变量的地址，再从那个地址处的内存读取变量本身。如果全局偏移表在内存中映射为可读写，而 `.text` 节中的引用指向全局偏移表，那么动态链接器就可以对 GOT 做重定位，而不是对 `.text` 节做重定位。

要看这个设计在 `libmeow_client_is_cute` 生成的代码里是怎样的，看看这段反汇编：

```text
$ objdump -D --no-show-raw-insn test/targets/libmeow.so
00000000000010f9 <_Z22libmeow_client_is_cutev>:
--snip--
    1101:       mov    0x2ee8(%rip),%rax    # 3ff0 <libmeow_client_cuteness>
    1108:       mov    (%rax),%eax
    110a:       cmp    $0x32,%eax
--snip--
```

`cmp $0x32,%eax` 指令等价于代码里的 `libmeow_client_cuteness > 50` 语句。不过注意，这里不是一条而是两条加载指令：先从文件地址 `0x3ff0` 取一个地址，再从刚刚加载的那个地址取 `libmeow_client_cuteness` 的值。如果我们查看 `libmeow.so` 的节头，就能看到文件地址 `0x3ff0` 位于全局偏移表、即 `.got` 节中：

```text
$ readelf -S test/targets/libmeow.so
Section Headers:
  [Nr] Name              Type            Address           Offset
       Size              EntSize         Flags Link Info Align
--snip--
  [17] .got              PROGBITS        0000000000003fd8 00002fd8
       0000000000000028 0000000000000008 WA        0     0     8
```

`.got` 节起始于文件地址 `0x3fd8`，大小为 `0x28`，因此它一直延伸到 `0x4000`，所以它包含了 `0x3ff0`。

现在我们知道了 `libmeow.so` 里对 `libmeow_client_cuteness` 的引用指向全局偏移表，接下来我们需要理解 GOT 中的那个条目是如何被更新、从而指向 `marshmallow` 可执行文件里 `libmeow_client_cuteness` 的定义的。这要靠一条重定位记录来完成。

#### 重定位记录

重定位记录位于名为 `.rel.<ID>` 或 `.rela.<ID>` 的节中，其中 `<ID>` 指定了重定位所应用的要素（通常是一个节名，或是 `dyn`，表示动态重定位）。

重定位记录由一个它所应用的文件地址、一个重定位类型，以及关于如何应用该重定位的附加信息构成，这些附加信息针对每种重定位类型各不相同。有些重定位还有一个称作 addend 的整数，动态链接器在把重定位写入内存之前，会把它加到计算出的值上。在以 `.rela` 开头的节中，addend 在重定位记录里显式给出；在以 `.rel` 开头的节中，addend 存放在将要被更新的内存里。你可以用 `readelf -r` 查看一个 ELF 文件的重定位。下面是从 `libmeow.so` 拷贝 `libmeow_client_cuteness` 变量数据的重定位记录：

```text
$ readelf -rW test/targets/libmeow.so
Relocation section '.rela.dyn' at offset 0x458 contains 8 entries:
Offset   Info             Type              Sym. Value       Sym. Name + Addend
--snip--
00003ff0 0000000400000006 R_X86_64_GLOB_DAT 0000000000000000 libmeow_client_cuteness + 0
```

这告诉动态链接器去定位符号 `libmeow_client_cuteness`，并把该符号的地址写入文件地址 `0x3ff0`，也就是我们前面看过的全局偏移表。链接器的工作是在它能访问到的目标文件中为 `libmeow_client_cuteness` 找一个定义。type 字段显示重定位类型，这里就是 x64 的全局数据重定位类型。info 字段指向 `libmeow_client_cuteness` 的符号表条目（也就是索引为 4 的符号），并给出了重定位类型的枚举值（`R_X86_64_GLOB_DAT` 的值为 6）。

为了把刚才讨论的整个重定位过程可视化，假设 `marshmallow` 被加载到 `0xab000000`（本例中 `libmeow.so` 的加载地址无关紧要）。图 17-1 展示了重定位之前的引用。

**图 17-1：重定位之前目标文件之间的引用**

```text
   marshmallow                                  libmeow.so
          .text                                      .text
mov 0x2db8(%rip),%eax                      mov 0x2ee8(%rip),%rax

       .data                                         .got
0x64000000                                 0x00000000
```

`marshmallow` 里对 `libmeow_client_cuteness` 的引用指向 `marshmallow` 的 `.data` 节中的值。`libmeow.so` 里的引用指向 `.got` 中的一个条目，该条目目前没有指向任何地方（它本质上是个空指针）。图 17-2 展示了重定位的结果。

**图 17-2：重定位之后目标文件之间的引用**

```text
   marshmallow                                  libmeow.so
          .text                                       .text
mov 0x2db8(%rip),%eax                        mov 0x2ee8(%rip),%rax

       .data                                          .got
0x64000000                                  0xab004010
```

动态链接器通过更新全局偏移表条目、让它指向 `marshmallow` 可执行文件里的定义，完成了对 `libmeow.so` 内 `libmeow_client_cuteness` 引用的重定位。

接下来，我们讨论跨库的函数调用是如何工作的。

#### 过程链接表（PLT）

你可能会以为函数调用和变量引用工作方式一样，也就是说程序通过全局偏移表中的一个指针来调用函数。这部分是对的，不过同样有几个问题。

首先，跨共享库边界对函数的引用通常远多于对变量的引用。在程序启动时为每一个被引用的共享库函数执行一次重定位，会对程序启动时间产生明显影响。

其次，直接调用和间接调用（那些通过指针进行的调用）的指令在 x64 上的编码和指令长度都不同，而且有些函数调用用的是 `jmp` 指令而非 `call` 指令。如果静态链接器从编译器拿到的是对未解析符号做直接调用的目标文件，它就无法把这些直接调用改成通过全局偏移表的间接调用，除非对执行重定位的那条指令做反汇编，并可能插入额外的 `nop` 指令。重定位应当易于应用，而不应该为了一种重定位类型就去反汇编指令。

过程链接表（PLT）解决了问题一：把真实函数地址的解析推迟到函数第一次被调用时（这种做法称为延迟绑定（lazy binding））；并通过提供一个固定的调用位置，把外部调用编码为直接调用，从而解决问题二。

> **注意：** 延迟绑定可能带来安全问题，因为某个恶意的函数定义可能在运行时被绑定。因此，工具链常常默认通过在该 ELF 文件的 `.dynamic` 节中设置 `BIND_NOW` 标志来禁用它。

下面是 `marshmallow` 可执行文件内 `libmeow_client_is_cute` 函数的 PLT：

```asm
0000000000001040 <_Z22libmeow_client_is_cutev@plt>:
    1040:       jmp    *0x2f52(%rip)        # 3f98 <_Z22libmeow_client_is_cutev@Base>
    1046:       push $0x1
    104b:       jmp    1020 <_init+0x20>
```

注意，我编译这个例子时用了 `-fcf-protection=none` 标志，以禁用某些会让 PLT 比需要的更复杂的安全特性。

你可以看到这个函数由三条指令组成。第一条是通过 `libmeow_client_is_cute` 的全局偏移表条目做的间接跳转（jmp），该条目被初始化为指向紧随其后的 `push` 指令，即 `0x1046`。这条指令把值 1 压栈，它是 `.rela.plt` 中的一个索引。该索引处的重定位随后通知动态链接器，用函数的真实地址覆盖 `libmeow_client_is_cute` 的全局偏移表条目。该条目如下所示：

```text
Offset   Info             Type               Sym. Value       Sym. Name + Addend
--snip--
00003f98 0000000300000007 R_X86_64_JUMP_SLOT 0000000000000000 _Z22libmeow_client_is_cutev + 0
```

通过一点间接，下一条 `jmp` 指令调用动态链接器内部的 `__dl_runtime_resolve` 函数，由它执行这条重定位，然后跳转到 `libmeow_client_is_cute` 函数。在后续调用中，`libmeow_client_is_cute` 的全局偏移表条目保存着 `libmeow.so` 内部该函数的真实地址。后续对 `libmeow_client_is_cute` 过程链接表条目的调用会命中第一条 `jmp` 指令，直接跳到 `libmeow_client_is_cute` 的定义。

### 追踪共享库加载

理论部分讲完了，我们可以开始写代码来追踪共享库的加载了。为此，我们遵循如下算法：

1. 在主可执行文件的真实入口点设置一个内部断点。当我们命中该断点时，动态链接器应当已经初始化完毕。
2. 遍历 rendezvous 结构中的已加载库列表，为那里记录的每个共享库解析 ELF 文件，并把它们加入 `sdb::target` 的一个集合中。我们还会把 vDSO 转储到磁盘，以便能像其他共享库一样引用它。
3. 在 `_dl_debug_state` 函数上设置一个内部断点，该函数的指针存放在 rendezvous 结构的 `r_brk` 成员中。
4. 每当我们命中 `_dl_debug_state` 函数断点，且 rendezvous 结构的 `r_state` 成员是 `RT_CONSISTENT` 时，重新读取 `r_map`，添加任何新的共享库，并卸载那些被移除的库。

在好几处，算法会在我们命中某个特定断点时执行某些动作。我们给 `sdb::breakpoint` 添加功能来实现这一点。

#### 添加断点命中回调

libsdb 的用户应当能够在 `sdb::breakpoint` 对象上注册一个回调，在该断点被命中时调用。这个回调不接受任何参数，并返回一个 `bool`，告诉进程是否应当立刻恢复。像下面这样修改 `sdb/include/libsdb/breakpoint.hpp`：

```cpp
#include <functional>
namespace sdb {
    class breakpoint {
    public:
        --snip--
        void install_hit_handler(std::function<bool(void)> on_hit) {
            on_hit_ = std::move(on_hit);
        }

        bool notify_hit() const {
            if (on_hit_) return on_hit_();
            return false;
        }

    protected:
        --snip--
        std::function<bool(void)> on_hit_;
    };
}
```

我们添加了一个 `on_hit_` 成员函数，用来存放命中处理器（hit handler）。这个成员的类型我们用 `std::function` 的一个特化，它可以持有任意类似函数的对象，比如函数指针、函数对象，或者闭包。我们还添加了一个名为 `install_hit_handler` 的函数来设置这个成员，以及一个 `notify_hit` 函数来调用命中处理器（如果有的话）。默认情况下，断点命中时进程不应立即恢复，所以如果没有安装命中处理器，`notify_hit` 返回 `false`。

我们应当从 `sdb::process::wait_on_signal` 内部调用 `notify_hit` 函数。像这样修改 `sdb/src/process.cpp` 里已有的代码：

```cpp
sdb::stop_reason sdb::process::wait_on_signal() {
    --snip--

    if (is_attached_ and state_ == process_state::stopped) {
        --snip--
        if (reason.info == SIGTRAP) {
            if (reason.trap_reason == trap_type::software_break and
                breakpoint_sites_.contains_address(instr_begin) and
                breakpoint_sites_.get_by_address(instr_begin).is_enabled()) {
                set_pc(instr_begin);

                auto& bp = breakpoint_sites_.get_by_address(instr_begin);
                if (bp.parent_) {
                    bool should_restart = bp.parent_->notify_hit();
                    if (should_restart) {
                        resume();
                        return wait_on_signal();
                    }
                }
            }
            --snip--
        }
        --snip--
    }
    --snip--
}
```

如果进程因信号而停止，该信号是 `SIGTRAP`，陷阱原因是软件断点，并且程序计数器上方存在一个已启用的断点位点，那么我们就尝试通知这个被命中的断点。我们用进程停止时的地址找到断点位点。如果该位点有一个父断点，我们就对它调用 `notify_hit`。如果 `notify_hit` 返回 `true`，我们就恢复进程，并再次调用 `wait_on_signal`，等待它下一次停下。

有了这个支持，我们就可以开始定位动态链接器的 rendezvous 结构了。

#### 定位 rendezvous 结构

回想一下，如果一个程序链接了动态库，进程会从动态链接器内部开始，而动态链接器在我们到达可执行文件的真实入口点之前不会初始化 rendezvous 结构。因此，在 `sdb::target::launch` 中，我们会在创建 target 之后，在 ELF 文件的入口点上设置一个内部断点。当该断点命中时，我们就知道 rendezvous 结构已经存在，并能在内存中定位它。我们会用一个名为 `sdb::target::resolve_dynamic_linker_rendezvous` 的函数来做这件事，稍后我们就会写它。把 `sdb/src/target.cpp` 中 `sdb::target::launch` 末尾的 `return tgt;` 语句替换为这段代码，以设置程序入口断点：

```cpp
std::unique_ptr<sdb::target>
sdb::target::launch(
    --snip--
    auto entry_point = virt_addr{ tgt->get_process().get_auxv()[AT_ENTRY] };
    auto& entry_bp = tgt->create_address_breakpoint(entry_point, false, true);
    entry_bp.install_hit_handler([target = tgt.get()] {
        target->resolve_dynamic_linker_rendezvous();
        return true;
    });
    entry_bp.enable();
    return tgt;
}
```

我们从辅助向量（auxiliary vector）中取出可执行文件的真实入口点。我们在它上面设置一个内部断点，然后安装一个命中处理器，调用 `resolve_dynamic_linker_rendezvous`。进程在解析出 rendezvous 结构的地址之后应当立刻重启，所以命中处理器返回 `true`。安装命中处理器之后，我们启用该断点，并返回创建好的 target。

注意，lambda 函数的捕获说明符是 `[target = tgt.get()]`。`tgt` 变量是一个 `std::unique_ptr`，所以我们不能按值捕获它，因为 `std::unique_ptr` 不可复制。我们也不应按引用捕获它，因为函数结束时它会离开作用域，我们就会留下一个悬空引用。取而代之，我们取出它包装的指针，并在闭包中捕获那个指针。

我们在附加到一个已有进程时，也应当调用 `resolve_dynamic_linker_rendezvous`。修改 `sdb::target::attach`，让它在返回之前调用这个函数：

```cpp
std::unique_ptr<sdb::target>
sdb::target::attach(pid_t pid) {
    --snip--
    tgt->resolve_dynamic_linker_rendezvous();
    return tgt;
}
```

现在我们可以写 `resolve_dynamic_linker_rendezvous` 函数了。在 `sdb/include/libsdb/target.hpp` 中声明它，同时声明一个用来存放解析出的地址的数据成员。还要声明一个 `reload_dynamic_libraries` 函数（我们将调用它来填充已加载库列表）和一个 `read_dynamic_linker_rendezvous` 函数（它将读取解析出的动态链接器 rendezvous 结构）：

```cpp
#include <link.h>
namespace sdb {
    class target {
        --snip--
        std::optional<r_debug> read_dynamic_linker_rendezvous() const;
    private:
        --snip--
        void resolve_dynamic_linker_rendezvous();
        void reload_dynamic_libraries();
        --snip--
        virt_addr dynamic_linker_rendezvous_address_;
    };
}
```

在 `sdb/src/target.cpp` 中实现 `resolve_dynamic_linker_rendezvous` 函数。它应当定位被调试进程（inferior）的 dynamic 节，读取它，在 `DT_DEBUG` 条目中找到动态链接器 rendezvous 结构的地址，读取已加载动态库列表，然后在 `_dl_debug_state` 函数上设置一个内部断点。每当该函数被调用，这个断点都应当重新读取动态库列表：

```cpp
void sdb::target::resolve_dynamic_linker_rendezvous() {
    if (dynamic_linker_rendezvous_address_.addr()) return;

    auto dynamic_section = main_elf_->get_section(".dynamic");
    auto dynamic_start = file_addr{ *main_elf_, dynamic_section.value()->sh_addr };
    auto dynamic_size = dynamic_section.value()->sh_size;
    auto dynamic_bytes = process_->read_memory(
        dynamic_start.to_virt_addr(), dynamic_size);

    std::vector<Elf64_Dyn> dynamic_entries(
        dynamic_size / sizeof(Elf64_Dyn));
    std::copy(dynamic_bytes.begin(), dynamic_bytes.end(),
        reinterpret_cast<std::byte*>(dynamic_entries.data()));

    for (auto entry : dynamic_entries) {
        if (entry.d_tag == DT_DEBUG) {
            dynamic_linker_rendezvous_address_ = sdb::virt_addr{ entry.d_un.d_ptr };
            reload_dynamic_libraries();

            auto debug_info = read_dynamic_linker_rendezvous();
            auto debug_state_addr = sdb::virt_addr{ debug_info->r_brk };
            auto& debug_state_bp = create_address_breakpoint(
                debug_state_addr, false, true);
            debug_state_bp.install_hit_handler([&] {
                reload_dynamic_libraries();
                return true;
            });
            debug_state_bp.enable();
        }
    }
}
```

这段片段用的是 `main_elf_` 而非 `elf_`，因为我们很快就要重命名那个成员。如果 rendezvous 结构的地址已经解析过，我们立刻返回。接着我们通过计算 `.dynamic` 节的起始位置和大小，用 `sdb::process::read_memory` 读取被调试进程（inferior）的该节数据。为了不必手动解释该节的字节，我们把数据复制进一个 `Elf64_Dyn` 对象的 vector，它长这样：

```cpp
typedef struct {
    Elf64_Sxword d_tag;

    union {
        Elf64_Xword d_val;
        Elf64_Addr d_ptr;
    } d_un;
} Elf64_Dyn;
```

每个对象存放该条目的 tag，然后是它的值，值要么是指针，要么是整数。

要把 `.dynamic` 节复制进 vector，我们先按正确数量的空条目初始化 vector（数量由节大小除以条目大小得到），再把 `.dynamic` 节的字节复制进 vector。

完成这次复制后，我们遍历 `.dynamic` 节的条目。`DT_DEBUG` 条目存放着 rendezvous 结构的地址，所以当我们找到那个 tag 时，就把地址存入 `dynamic_linker_rendezvous_address_` 成员，并调用 `reload_dynamic_libraries` 来初始化已加载库列表。

最后，我们在 `_dl_debug_state` 上设置断点。回想一下，rendezvous 结构的 `r_brk` 成员持有指向这个函数的指针。我们从被调试进程（inferior）读取 rendezvous 结构，并在其 `r_brk` 成员所存的地址上设置断点。我们安装一个命中处理器，重新加载已加载动态库集合并继续进程，然后启用该断点。

在读取已加载库列表之前，我们需要为调试器提供一种保存多个 ELF 文件的方式。

#### 处理多个 ELF 文件

目前，`sdb::target` 保存着一个指向恰好一个 `sdb::elf` 对象的指针。但要支持共享库，我们需要能够保存多个 `sdb::elf` 对象。为此，我们会创建一个相对简单的 `sdb::elf_collection` 类型。在 `sdb/include/libsdb/elf.hpp` 的底部定义它：

```cpp
#include <string_view>
namespace sdb {
    class elf_collection {
    public:
        void push(std::unique_ptr<elf> elf) {
            elves_.push_back(std::move(elf));
        }

        template <class F>
        void for_each(F f);
        template <class F>
        void for_each(F f) const;

        const elf* get_elf_containing_address(virt_addr address) const;
        const elf* get_elf_by_path(std::filesystem::path path) const;
        const elf* get_elf_by_filename(std::string_view name) const;

    private:
        std::vector<std::unique_ptr<elf>> elves_;
    };
}
```

该类型包装了一个指向 `sdb::elf` 的 unique 指针的 vector，外加几个附加功能。我们可以把新的 ELF 文件压入集合，用 `for_each` 遍历它们，并按完整路径、文件名或地址取回特定的 ELF 文件。因为 `for_each` 是模板，所以在同一个头文件中实现：

```cpp
namespace sdb {
    template <class F>
    void elf_collection::for_each(F f) {
        for (auto& elf : elves_) {
            f(*elf);
        }
    }
    template <class F>
    void elf_collection::for_each(F f) const {
        for (const auto& elf : elves_) {
            f(*elf);
        }
    }
}
```

在 `sdb/src/elf.cpp` 中实现另外三个函数：

```cpp
const sdb::elf* sdb::elf_collection::get_elf_containing_address(
      virt_addr address) const {
    for (auto& elf : elves_) {
        if (auto section = elf->get_section_containing_address(address); section) {
            return elf.get();
        }
    }
    return nullptr;
}

const sdb::elf* sdb::elf_collection::get_elf_by_path(
      std::filesystem::path path) const {
    for (auto& elf : elves_) {
        if (elf->path() == path) {
            return elf.get();
        }
    }
    return nullptr;
}

const sdb::elf* sdb::elf_collection::get_elf_by_filename(
      std::string_view name) const {
    for (auto& elf : elves_) {
        if (elf->path().filename() == name) {
            return elf.get();
        }
    }
    return nullptr;
}
```

这些函数只是遍历 ELF 文件，返回与给定数据相符的那一个，如果没有则返回空指针。

要把这段代码挂进 `sdb::target`，把已有的 `elf_` 成员替换为两个成员：一个用来存放 `sdb::elf_collection`，一个为了便利指向可执行文件的主 ELF 文件。同时把 `get_elf` 的各个重载替换为 `get_elves` 和 `get_main_elf`。最后在构造函数中填充 `elves_` 和 `main_elf_`：

```cpp
namespace sdb {
    class target {
    public:
        --snip--
        elf_collection& get_elves() { return elves_; }
        const elf_collection& get_elves() const { return elves_; }
        elf& get_main_elf() { return *main_elf_; }
        const elf& get_main_elf() const { return *main_elf_; }

    private:
        target(std::unique_ptr<process> proc, std::unique_ptr<elf> obj)
             : process_(std::move(proc))
             , stack_(this)
             , main_elf_(obj.get()) {
            elves_.push(std::move(obj));
        }
        --snip--
        elf_collection elves_;
        elf* main_elf_;
    };
}
```

这个改动对代码库的其余部分有一些连锁影响，因为「只有一个 ELF 文件存在」这个假设已经渗透进了实现。为了尽量减少对已有函数需要做的改动，我们给 `sdb::virt_addr::to_file_address` 添加一个重载，它接受一个 `sdb::elf_collection`，并在翻译到文件地址之前找出匹配所存虚拟地址的 ELF 文件。在 `sdb/include/libsdb/types.hpp` 中声明它：

```cpp
namespace sdb {
    class elf_collection;

    class virt_addr {
    public:
        --snip--
        file_addr to_file_addr(const elf_collection& elves) const;
        --snip--
    };
```

我们用前置声明 `sdb::elf_collection` 而非包含头文件，以避免循环依赖。在 `sdb/src/types.cpp` 中实现这个函数：

```cpp
sdb::file_addr sdb::virt_addr::to_file_addr(const elf_collection& elves) const {
    auto obj = elves.get_elf_containing_address(*this);
    if (!obj) return file_addr{};
    return to_file_addr(*obj);
}
```

这个函数调用 `sdb::elf_collection::get_elf_containing_address` 来定位应当执行翻译的正确 ELF 文件，然后——只要找到了一个 ELF 文件——就委托给已有的 `to_file_addr` 重载。

在代码库的好几处，我们假设只需检查单个 `sdb::dwarf` 对象。其中一处是 `sdb::line_breakpoint::resolve`，它只在主 ELF 文件的 DWARF 信息里查找行条目。我们给 `sdb::target` 添加一个函数，在任何 ELF 文件中查找行条目。在 `sdb/include/libsdb/target.hpp` 中声明它：

```cpp
namespace sdb {
    class target {
        --snip--
        std::vector<line_table::iterator> get_line_entries_by_line(
            std::filesystem::path path, std::size_t line) const;
        --snip--
    };
}
```

这个函数应当对每个 ELF 文件调用 `sdb::dwarf::line_table::get_entry_by_address`。在 `sdb/src/target.cpp` 中实现它：

```cpp
std::vector<sdb::line_table::iterator> sdb::target::get_line_entries_by_line(
      std::filesystem::path path, std::size_t line) const {
    std::vector<sdb::line_table::iterator> entries;
    elves_.for_each([&](auto& elf) {
        for (auto& cu : elf.get_dwarf().compile_units()) {
            auto new_entries = cu->lines().get_entries_by_line(path, line);
            entries.insert(entries.end(), new_entries.begin(), new_entries.end());
        }
    });
    return entries;
}
```

我们创建一个空 vector 来存放找到的条目。然后遍历 `elves_` 中的每个 ELF 文件，对该 ELF 文件 DWARF 信息中的每个编译单元调用 `get_entries_by_line`，并把结果收集进那个 vector。最后返回找到的条目。

在 `sdb/src/breakpoint.cpp` 的 `sdb::line_breakpoint::resolve` 中，我们去掉外层循环，改为调用 `sdb::target::get_line_entries_by_line`，而不是调用 `sdb::dwarf::line_table::get_entry_by_address`。其余代码保持不变：

```cpp
void sdb::line_breakpoint::resolve() {
    auto entries = target_->get_line_entries_by_line(file_, line_);
    for (auto entry : entries) {
        --snip--
    }
}
```

我们还必须更新 `sdb::stack::unwind`。过去只要程序计数器在主 ELF 文件范围内，我们就继续回溯；现在，只要有任何一个与程序计数器对应的 ELF 文件，我们就应当继续回溯。另外，在循环末尾，我们应当针对 target 的 `sdb::elf_collection` 而非仅主 ELF 文件调用 `to_file_addr`。在 `sdb/src/stack.cpp` 中做这些修改：

```cpp
void sdb::stack::unwind() {
    --snip--
    while (virt_pc.addr() != 0 and elf) {
        --snip--
        file_pc = virt_pc.to_file_addr(target_->get_elves());
        --snip--
    }
}
```

我们还有几处更新要做。出于与前面改动类似的原因，同一个文件中的 `sdb::target::get_pc_file_address` 和 `function_name_at_address` 函数应当把 `sdb::elf_collection` 传给 `to_file_addr`：

```cpp
sdb::file_addr sdb::target::get_pc_file_address() const {
    return process_->get_pc().to_file_addr(elves_);
}

std::string_view sdb::target::function_name_at_address(virt_addr address) const {
    auto file_address = address.to_file_addr(elves_);
    auto obj = file_address.elf_file();
    if (!obj) return "";
    --snip--
}
```

我们还给 `function_name_at_address` 加了一个检查：如果找不到给定地址对应的 ELF 文件，就返回空字符串。

`sdb::target::find_functions` 函数（在同一个文件中）需要遍历 target 中的所有 ELF 文件，我们可以把代码（除了首尾两条语句）包进一个 lambda，做几处小改动，然后传给 `sdb::elf_collection::for_each`：

```cpp
sdb::target::find_functions_result
sdb::target::find_functions(std::string name) const {
    find_functions_result result;

    elves_.for_each([&](auto& elf) {
        auto dwarf_found = ❶ elf.get_dwarf().find_functions(name);
        if (dwarf_found.empty()) {
            auto elf_found = ❷ elf.get_symbols_by_name(name);
            for (auto sym : elf_found) {
                result.elf_functions.push_back(std::pair{ ❸ &elf, sym });
            }
        }
        else {
            --snip--
        }
    });
    return result;
}
```

lambda 体内为了从 `elf_` 改成 `elf` 需要做三处改动 ❶ ❷ ❸。

我们已经完成了支持多个 ELF 文件所需的全部改动。现在可以继续读取已加载库列表了。

#### 读取已加载的库列表

我们在实现 `resolve_dynamic_linker_rendezvous` 时，留下了两个未实现的函数：`read_dynamic_linker_rendezvous` 和 `reload_dynamic_libraries`。前者应当在 rendezvous 结构地址已解析的情况下，从被调试进程（inferior）读取该结构，并以一个 `r_debug` 对象返回它。后者应当遍历 `r_debug` 对象内的已加载库列表，并把任何新的 ELF 文件填进 `sdb::target::elves_`。

我们先在 `sdb/src/target.cpp` 中实现 `read_dynamic_linker_rendezvous`：

```cpp
std::optional<r_debug>
sdb::target::read_dynamic_linker_rendezvous() const {
    if (dynamic_linker_rendezvous_address_.addr()) {
        return process_->read_memory_as<r_debug>(
            dynamic_linker_rendezvous_address_);
    }
    return std::nullopt;
}
```

如果 rendezvous 结构地址已经解析，我们就把该位置的内存作为一个 `r_debug` 对象读出来并返回结果。否则返回一个空的 optional。

`reload_dynamic_libraries` 函数要复杂不少，所以我们分步攻克它。为简单起见，我不会处理共享库的卸载，那需要更多工作来禁用设在被卸载库内位置上的任何断点。我们先读取 rendezvous 结构，读取失败就返回，并取走已加载库列表第一个条目的指针：

```cpp
void sdb::target::reload_dynamic_libraries() {
    auto debug = read_dynamic_linker_rendezvous();
    if (!debug) return;

    auto entry_ptr = debug->r_map;
```

我们会一直循环，直到遇到一个空指针表示的列表末尾。我们不能像遍历普通 C++ 链表那样遍历它，因为那些指针全指向被调试进程（inferior）内部，而非调试器内部。所以，我们需要用到 `sdb::process` 中的内存读取函数。对于映射中的每个条目，我们读取 `link_map` 结构，并让 `entry_ptr` 指向下一个条目：

```cpp
    while (entry_ptr != nullptr) {
        auto entry_addr = virt_addr(
            reinterpret_cast<std::uint64_t>(entry_ptr));
        auto entry = process_->read_memory_as<link_map>(entry_addr);
        entry_ptr = entry.l_next;
```

接下来，我们读取指向 ELF 文件的路径，它作为以 null 结尾的字符串编码在映射条目的 `l_name` 字段中。Linux 上路径的最大长度是 4096 字节，所以我们读取这个数量（回想一下，`sdb::process::read_memory` 支持部分读取，以防从那个地址读取 4KiB 时碰到不可访问的内存页）。按照惯例，空字符串标识可执行文件自身，所以如果我们读到的路径为空，就跳到下一个条目：

```cpp
        auto name_addr = virt_addr(
            reinterpret_cast<std::uint64_t>(entry.l_name));
        auto name_bytes = process_->read_memory(name_addr, 4096);
        auto name = std::filesystem::path{
            reinterpret_cast<char*>(name_bytes.data()) };
        if (name.empty()) continue;
```

我们应当检查是否已经为这个共享库创建过 `sdb::elf` 对象，这可以通过在 `sdb::target::elves_` 中按路径查找来实现。它应该是该共享库 ELF 文件的绝对路径，vDSO 除外。回想一下，vDSO 不在磁盘上，由名字 `linux-vdso.so.1` 标识。我们会把 vDSO 转储到磁盘，并在对应的 `sdb::elf` 对象中存一个绝对路径，所以如果列表条目里的库名标识的是 vDSO，我们就应当在 `sdb::elf_collection` 中按文件名而非按路径查找：

```cpp
        const elf* found = nullptr;
        const auto vdso_name = "linux-vdso.so.1";
        if (name == vdso_name) {
            found = elves_.get_elf_by_filename(name.c_str());
        }
        else {
            found = elves_.get_elf_by_path(name);
        }
```

如果我们没找到对应的 `sdb::elf` 对象，就应当创建一个，通知它自己被加载到了内存的什么位置，并把它加入 `sdb::target::elves_`。另外，如果这个条目是给 vDSO 的，我们应当先把 vDSO 转储到磁盘，这用一个名字恰如其分、但眼下还不存在的函数 `dump_vdso` 来做：

```cpp
        if (!found) {
            if (name == vdso_name) {
                name = dump_vdso(*process_, virt_addr{ entry.l_addr });
            }
            auto new_elf = std::make_unique<elf>(name);
            new_elf->notify_loaded(virt_addr{ entry.l_addr });
            elves_.push(std::move(new_elf));
        }
    }
```

最后，我们应当解析 target 中的所有断点，因为用户可能设置了一些需要某个共享库的 DWARF 信息才能解析的断点：

```cpp
    breakpoints_.for_each([&](auto& bp) {
        bp.resolve();
    });
}
```

剩下唯一要做的就是实现 `dump_vdso`，我们在同一个文件中定义它：

```cpp
#include <fstream>
namespace {
    std::filesystem::path dump_vdso(
          const sdb::process& proc, sdb::virt_addr address) {
        char tmp_dir[] = "/tmp/sdb-XXXXXX";
        mkdtemp(tmp_dir);
        auto vdso_dump_path = std::filesystem::path(tmp_dir) / "linux-vdso.so.1";
        std::ofstream vdso_dump(vdso_dump_path, std::ios::binary);

        auto vdso_header = proc.read_memory_as<Elf64_Ehdr>(address);
        auto vdso_size = vdso_header.e_shoff +
            vdso_header.e_shentsize * vdso_header.e_shnum;
        auto vdso_bytes = proc.read_memory(address, vdso_size);
        vdso_dump.write(
            reinterpret_cast<const char*>(vdso_bytes.data()), vdso_bytes.size());
        return vdso_dump_path;
    }
}
```

我们必须把 vDSO 转储进一个名为严格等于 `linux-vdso.so.1` 的文件，以便它的文件名与 rendezvous 结构中的条目相符。为此，我们用 `mkdtemp` 创建一个新的临时目录。这个命令接受一个字符串，其最后六个字符是 `XXXXXX`，用随机字符填充这些占位符以生成一个唯一目录名，然后在那个路径上创建一个目录。我们把变量声明为 `char tmp_dir[]` 而非 `const char*`，因为我们要用正确的路径更新这个字符串。然后我们通过追加 `linux-vdso.so.1` 构造出转储位置的完整路径，并构造一个用于写文件的 `std::ostream`。

接下来，我们取出 vDSO 的 ELF 文件头（位于传给 `dump_vdso` 的参数所给出的地址），并计算 ELF 文件的大小。计算任意 ELF 文件的大小很棘手，因为它不一定有能让我们轻松定位末尾的节头。所幸 vDSO 确有节头，所以我们把节头的起始偏移加上节条目数乘以条目大小，就能算出它的大小。然后我们从 vDSO 的起始处读取算出的字节数，写入临时文件，并返回它的路径。

在测试这段代码之前，我们让 sdb 在打印函数名时，包含该函数所属 ELF 文件的信息。像下面这样修改 `sdb/src/target.cpp` 中的 `sdb::target::function_name_at_address`：

```cpp
std::string sdb::target::function_name_at_address(virt_addr address) const {
    auto file_address = address.to_file_addr(elves_);
    auto obj = file_address.elf_file();
    auto func = obj->get_dwarf().function_containing_address(file_address);
 ❶ auto elf_filename = obj->path().filename().string();
 ❷ std::string func_name = "";

    if (func and func->name()) {
     ❸ func_name = *func->name();
    }
    else if (auto elf_func = obj->get_symbol_containing_address(file_address);
        elf_func and ELF64_ST_TYPE(elf_func.value()->st_info) == STT_FUNC) {
     ❹ func_name = obj->get_string(elf_func.value()->st_name);
    }

 ❺ if (!func_name.empty()) {
        return elf_filename + "`" + func_name;
    }
    return "";
}
```

我们添加一个变量来存放 ELF 文件名 ❶，以及一个变量来存放算出的函数名 ❷。我们不在分支里立即返回，而是把 `func_name` 设为找到的名字 ❸ ❹。在尝试算出函数名（如果我们找到了一个）之后，我们给它加上 ELF 文件名和一个反引号 ❺ 作为前缀，这样结果看起来就像 `libsdb.so`function_name_at_address。我们在 `marshmallow` 可执行文件上测试这个功能：

```text
$ tools/sdb test/targets/marshmallow
Launched process with PID 68736
sdb> break set libmeow_client_is_cute
sdb> c
Cuteness rating: 100
Process 68736 stopped with signal TRAP at 0x7ffff7fb7101,
libmeow.cpp:4 (libmeow.so`libmeow_client_is_cute) (breakpoint 1)
  1 extern int libmeow_client_cuteness;
  3 bool libmeow_client_is_cute() {
> 4     return libmeow_client_cuteness > 50;
  5 }
sdb> back
*[0]: 0x7ffff7fb7101 libmeow.so`libmeow_client_is_cute
 [1]: 0x5555555552a0 marshmallow`main
```

正如预期，当目标程序加载 `libmeow.so` 库时，调试器解析了 `libmeow_client_is_cute` 断点。注意函数名带有它所在的 ELF 文件作为限定，并且栈回溯能跨库工作。我们用写一个自动化测试来结束本章。

### 测试

在 `sdb/test/tests.cpp` 中添加一个新测试用例，做与我们手动测试相同的事情。它应当启动 `marshmallow`，在 `libmeow_client_is_cute` 上设置一个断点，并确保该断点被命中且回溯正确：

```cpp
TEST_CASE("Shared library tracing works", "[dynlib]") {
    auto dev_null = open("/dev/null", O_WRONLY);
    auto target = target::launch("targets/marshmallow", dev_null);
    auto& proc = target->get_process();

    target->create_function_breakpoint("libmeow_client_is_cute").enable();
    proc.resume();
    proc.wait_on_signal();

    REQUIRE(target->get_stack().frames().size() == 2);

    REQUIRE(
        target->get_stack().frames()[0].func_die.name().value() == "libmeow_client_is_cute");
    REQUIRE(target->get_stack().frames()[1].func_die.name().value() == "main");
    REQUIRE(target->get_pc_file_address().elf_file()->path().filename() == "libmeow.so");
    close(dev_null);
}
```

因为我们改了 `function_name_at_address` 的输出格式，需要修复源码级单步测试。给所有函数名加上 `step`` 前缀，像这样：

```cpp
TEST_CASE("Source-level stepping", "[target]") {
    --snip--
    REQUIRE(target->function_name_at_address(pc) == "step`main");
    --snip--
    REQUIRE(target->function_name_at_address(pc) == "step`main");
    --snip--
    REQUIRE(target->function_name_at_address(pc) == "step`find_happiness");
    --snip--
    REQUIRE(target->function_name_at_address(pc) == "step`find_happiness");
    --snip--
    REQUIRE(target->function_name_at_address(pc) == "step`main");
}
```

我们完成了！运行测试，它们应当全部通过。

### 小结

在本章中，你学习了当涉及动态链接器、以及不涉及动态链接器时，Linux 内核是如何加载程序的。你学习了 `.dynamic` 节如何在内核与动态链接器之间传达信息，以及动态链接器 rendezvous 结构如何向调试器提供关于进程中已加载共享库的信息。你还学习了重定位如何借助全局偏移表（用于变量）和过程链接表（用于函数调用）来修正跨共享库的引用。

你借助动态链接器 rendezvous 结构实现了对动态库加载的追踪，并给 `sdb::breakpoint` 添加了命中处理器。你还用共享库信息增强了调试器的文本输出，并测试了你的改动。

在下一章，你将学习 Linux 上的多线程程序，并为调试器添加对线程的支持。

### 自测题

1. 程序头描述了什么？
2. 哪种段类型提供了动态链接器的路径？
3. vDSO 的用途是什么？
4. 对于可执行文件是 PIE 或依赖动态库的程序，内核从哪里开始执行？
5. 哪种 `.dynamic` 节条目指定了一个动态库依赖？
6. 动态链接器 rendezvous 结构的用途是什么？
7. 如何定位动态链接器 rendezvous 结构？
8. 动态链接器 rendezvous 结构为调试器维护了一个指向哪个函数的指针，以便设置断点？
9. 重定位的用途是什么？
10. 全局偏移表（GOT）的用途是什么？
11. 为什么函数调用不直接使用全局偏移表（GOT）？
12. 什么是延迟绑定（lazy binding）？

（答案见附录）


## 第 18 章　多线程

> 本章对应原书第 513–552 页。

> 一团纠缠的羊毛，
> 针早在亿万年之前就已失落，
> 渴望被解开。

程序有时需要同时采取多个动作。例如，当用户点击某个按钮时，GUI 可能要执行大量繁重的处理；如果在这段处理进行期间整个界面都停止工作，用户体验会非常糟糕。相反，程序可以引入多个执行线程，以便一次性执行多个任务。在本章中，你将学习 Linux 系统如何处理线程，并为你的调试器添加在一个进程内追踪多个线程的能力。

### 线程在 Linux 上的实现

在 Linux 上，进程和线程关系密切。内核将二者都实现为任务（task），任务代表调度器的一个单一执行单元。线程与进程的关键区别在于：多个线程可以共享同一个虚拟地址空间、同一组文件描述符、以及同一组信号处理函数，而进程则不能。

由于线程和进程在内核中使用了相同的机制，线程拥有与自己所属进程不同的 PID。我们通常把这些 PID 称为线程 ID（TID，thread ID）。属于同一个进程的多个线程拥有相同的线程组 ID（TGID，thread group ID），它等于原始进程的 PID。

不同的线程可能处于不同的执行状态：当一个线程正在运行时，另一个线程可能已经退出，而第三个线程可能因为某个信号而停止。调试器通常运行在两种模式之一：全停模式（all-stop mode），即调试器在检查程序状态前必须停止所有线程；以及非停止模式（non-stop mode），即在其他线程继续运行的同时，调试器可以停止并单独检查某个线程。LLDB 始终运行在全停模式下。GDB 默认运行在全停模式，但用户可以启用非停止模式。我们将实现全停模式，因为在其他线程没有运行、也不会修改程序状态时，检查程序行为通常更为容易。

#### pthreads 库

Linux 使用 clone 系统调用创建线程，但由于这是一个非常底层的工具，应用程序员一般改用 pthreads 库。作为示例，在 sdb/test/targets/multi_threaded.cpp 新建一个文件，内容如下，它使用 pthreads 生成多个线程：

```cpp
#include <pthread.h>
#include <vector>
#include <iostream>
#include <unistd.h>

void* say_hi(void*) {
    std::cout << "Thread " << gettid() << " reporting in\n";
    return nullptr;
}

int main() {
    std::vector<pthread_t> threads(10);

    for (auto& thread : threads) {
        pthread_create(&thread, nullptr, say_hi, nullptr);
    }

    for (auto& thread : threads) {
        pthread_join(thread, nullptr);
    }
}
```

say_hi 函数会打印出它所运行在的线程的 TID。main 函数创建了一个包含 10 个线程句柄的 vector。随后它遍历这些句柄，依次为每个句柄调用 pthread_create。第一个参数是指向线程句柄的指针，第二个参数包含新线程的可选属性（例如为其栈分配多少内存），第三个参数是一个指向线程启动时会调用的初始函数的指针，第四个参数是要传给该初始函数的实参。一旦程序调用 pthread_create，就会创建一个新线程并执行 say_hi 函数。在创建完所有线程之后，它通过 pthread_join 函数等待它们全部完成。该函数接受要等待的线程，以及一个可选的、用于存放线程返回值的输出参数。

把这段代码加入 sdb/test/targets/CMakeLists.txt：

```text
--snip--
add_test_cpp_target(multi_threaded)
target_link_libraries(multi_threaded pthread)
```

构建并运行程序，你应该会看到类似（但很可能不同于）下面的输出：

```text
$ test/targets/multi_threaded
Thread Thread 11774 reporting in
Thread 11776 reporting in
11775 reporting in
Thread 11779 reporting in
Thread 11780 reporting in
Thread 11777 reporting in
Thread 11778 reporting in
Thread 11781 reporting in
Thread 11782 reporting in
Thread 11783 reporting in
```

注意一个问题：文本的顺序是乱的，而且某些地方被打断了。这是由于竞态条件（race condition）造成的，我们接下来就讨论它。

#### 竞态条件

当程序的行为依赖于两个或多个线程执行某个动作的时机时，就会出现竞态条件。相关的线程被称为在「竞争」（race），而这类程序的输出是非确定性的（nondeterministic）；我们无法准确预测其行为，因为我们不知道哪个线程会先完成。在 multi_threaded 程序中，各行输出的顺序取决于线程执行的顺序。此外，某些线程的输出可能会打断其他线程的输出，因为线程（和进程）在退出之前并不一定会完整执行——它们可能被操作系统抢占（preempted），即操作系统暂停它们的执行，转去恢复其他某个线程或进程。

程序员通常会通过在程序中引入显式同步（synchronization）来避免竞态条件，从而使操作的顺序变得确定，或者防止线程同时执行本应互斥的动作。我们在本书中一直编写的这个调试器是单线程的，并且将保持如此，但我们仍然需要警惕竞态条件，因为调试器拦截发往被调试进程（inferior）的信号时的顺序可能是非确定性的。在实现调试器的多线程支持时，我们会看到这种行为的若干例子。

#### ptrace 与 procfs

为了向用户准确呈现某个给定进程中正在运行的线程，我们需要在附加（attach）到该进程时获取当前的线程列表，并随后接收关于新线程创建的通知。前者可以借助 Linux 的 proc 文件系统（procfs）实现，后者则借助 ptrace。

/proc/<pid>/task 目录下为每个线程都有一个以其 TID 命名的子目录。例如，如果 PID 为 42 的进程生成了两个线程，那么 task 目录可能看起来像这样：

```text
$ ls /proc/42/task
42 43 44
```

TID 为 42 的线程是该进程的主线程，另外两个是进程生成的线程。因此，当我们附加到一个进程时，可以读取 task 目录下的子目录列表，从而找到当前的线程集合。

ptrace 系统调用有一个名为 `PTRACE_O_TRACECLONE` 的选项，我们可以把它传给 `PTRACE_SETOPTIONS` 请求。启用该选项后，每当有线程生成新线程时，内核就会向该线程发送一个 `SIGTRAP`，并向新线程发送一个 `SIGSTOP`。我们可以通过检查 `waitpid` 返回的状态来判断某个 `SIGTRAP` 是否表示线程的创建：如果 `status>>8 == (SIGTRAP | (PTRACE_EVENT_EXEC<<8))` 为真，则该 `SIGTRAP` 是由新线程的创建引起的。

我们也可以使用 ptrace 来检查和操纵除主线程以外的线程，方法是传入它们的 TID，而不是进程的 PID。例如，用新线程的 TID 加上 `PTRACE_GETREGS` 请求调用 ptrace，就能获取新线程的寄存器。像 `PTRACE_CONT` 和 `PTRACE_SINGLESTEP` 这样的请求只作用于单个线程，因此向运行中的进程的 PID 发送 `PTRACE_CONT`，只会继续运行主线程，而不会继续其他任何线程。

> 译者注：原文此处写作 `PTRACE_EVENT_EXEC`，应为 `PTRACE_EVENT_CLONE`（与下文代码一致）。

### 追踪线程

背景知识介绍完毕，我们可以在调试器中实现线程追踪了。

#### 陷住新线程

我们将从调试器附加到进程时启用 `PTRACE_O_TRACECLONE` 请求开始。我们可以在 sdb/src/process.cpp 现有的 `set_ptrace_options` 函数中完成这件事：

```cpp
namespace {
    void set_ptrace_options(pid_t pid) {
        if (ptrace(PTRACE_SETOPTIONS, pid, nullptr,
                   PTRACE_O_TRACESYSGOOD | PTRACE_O_TRACECLONE) < 0) {
            sdb::error::send_errno(
                "Failed to set TRACESYSGOOD and TRACECLONE options");
        }
    }
}
```

ptrace 的选项是一些位标志（bit flag），因此我们把 `PTRACE_O_TRACECLONE` 标志与已有的 `PTRACE_O_TRACESYSGOOD` 标志做按位或运算，得到最终要设置的值。

#### 识别线程创建

我们需要识别出由线程创建事件引起的停止，因此来扩展 `sdb::stop_reason` 以做到这一点。我们要给 `sdb::trap_type` 枚举增加一个 `clone` 选项，并为 `sdb::stop_reason` 增加一个成员来记录报告该停止的线程的 TID。在 sdb/include/libsdb/process.hpp 中做这些修改：

```cpp
namespace sdb {
    enum class trap_type {
        single_step, software_break, hardware_break,
        syscall, clone, unknown
    };

    struct stop_reason {
        --snip--
        stop_reason(pid_t tid, int wait_status);

        stop_reason(pid_t tid, process_state reason, std::uint8_t info,
            std::optional<trap_type> trap_reason = std::nullopt,
            std::optional<syscall_information> syscall_info = std::nullopt)
            : reason(reason)
            , info(info)
            , trap_reason(trap_reason)
            , syscall_info(syscall_info)
            , tid(tid)
        {}
        --snip--

        pid_t tid;
    };
}
```

我们给 `trap_type` 增加了 `clone` 枚举项，给 `stop_reason` 增加了 `tid` 成员，并给两个构造函数都加上了用于传入 TID 的参数，确保在第二个构造函数中初始化 `tid` 成员。

修改 sdb/src/process.cpp 中第一个构造函数的实现，使其保存 TID，并在该停止是由 clone 事件引起时设置 trap reason：

```cpp
sdb::stop_reason::stop_reason(pid_t tid, int wait_status)
    : tid(tid) {
    if ((wait_status >> 8) == (SIGTRAP | (PTRACE_EVENT_CLONE << 8))) {
        trap_reason = trap_type::clone;
    }
    --snip--
}
```

我们用给定的参数初始化 `tid` 成员。在构造函数体的开头，我们检查该停止是否由 clone 引起，如果是，就把 `trap_type::clone` 存为 trap reason。

#### 表示线程状态

我们需要一种数据结构来表示线程的状态。它应当保存线程的 TID、寄存器、最近的停止原因，以及当前状态。我们把它加入 sdb/include/libsdb/process.hpp，然后给 `sdb::process` 增加一些成员，用来追踪当前的线程集合，并标识调试器当前正在交互的线程。由于 `thread_state` 类型负责追踪某个给定线程的寄存器，我们还将从 `sdb::process` 中移除已有的 `registers_` 成员：

```cpp
namespace sdb {
    struct thread_state {
        pid_t tid;
        registers regs;
        stop_reason reason;
        process_state state = process_state::stopped;
    };

    class process {
        --snip--
        void set_current_thread(pid_t tid) { current_thread_ = tid; }
        pid_t current_thread() const { return current_thread_; }

        std::unordered_map<pid_t, thread_state>&
        thread_states() { return threads_; }

        const std::unordered_map<pid_t, thread_state>&
        thread_states() const { return threads_; }

    private:
        --snip--
        std::unordered_map<pid_t, thread_state> threads_;
        pid_t current_thread_ = 0;
    };
}
```

数据结构就位之后，我们需要填充它们。给 `sdb::process` 增加一个名为 `populate_existing_threads` 的函数，并从构造函数中调用它。同时把 `current_thread` 初始化为给定的 PID，并移除对旧的 `registers_` 成员的初始化：

```cpp
namespace sdb {
    class process {
        --snip--
    private:
        --snip--
        process(pid_t pid, bool terminate_on_end, bool is_attached)
             : pid_(pid)
             , terminate_on_end_(terminate_on_end)
             , is_attached_(is_attached)
             , current_thread_(pid) {
             populate_existing_threads();
        }

         void populate_existing_threads();
    };
}
```

在 sdb/src/process.cpp 中实现 `populate_existing_threads`。这个函数应当读取 /proc/<pid>/task 的内容，并为列出的每个 TID 创建 `sdb::thread_state` 对象：

```cpp
void sdb::process::populate_existing_threads() {
    auto path = "/proc/" + std::to_string(pid_) + "/task";
    for (auto& entry : std::filesystem::directory_iterator(path)) {
        auto tid = std::stoi(entry.path().filename().string());
        threads_.emplace(tid, thread_state{ tid, registers(*this, tid) });
    }
}
```

我们计算出正确的 task 目录的路径，遍历所有子目录，把它们的名字转换成代表 TID 的整数，并为每个 TID 在 `threads_` 映射中创建新条目。`sdb::registers` 类型目前并不保存其所属寄存器对应的 TID，因此我们在 sdb/include/libsdb/registers.hpp 中增加一个成员来保存这一信息，并在构造时初始化它：

```cpp
namespace sdb {
    class registers {
        --snip--
    private:
        --snip--
        registers(process& proc, pid_t tid) : proc_(&proc), tid_(tid) {}
        --snip--
        pid_t tid_;
    };
}
```

线程除了拥有操作系统层面的状态信息（包括寄存器和 TID）之外，还拥有符号层面的状态信息，例如它们的调用栈，这些信息应当放在 `sdb::target` 里，而不是 `sdb::process` 里。我们来添加一个名为 `sdb::thread` 的类型，以及一个用于保存它们集合的成员到 `sdb::target`。我们还应当添加一个函数，供 `sdb::process` 调用，以通知 target 某个新线程已创建或已终止。

与我们之前从 `sdb::process` 中移除 `registers_` 的方式类似，我们也要从 `sdb::target` 中移除 `stack_` 成员。在 sdb/include/libsdb/target.hpp 中做这些修改：

```cpp
namespace sdb {
    struct thread {
        thread(thread_state* state, stack frames)
            : state(state), frames(std::move(frames)) {}
        thread_state* state;
        stack frames;
    };

    class target {
    public:
        --snip--
        std::unordered_map<pid_t, thread>& threads() {
            return threads_;
        }
        const std::unordered_map<pid_t, thread>& threads() const {
            return threads_;
        }

        void notify_thread_lifecycle_event(const sdb::stop_reason& reason);

    private:
        --snip--
        std::unordered_map<pid_t, thread> threads_;
    };
}
```

`thread` 类型指向一个存活在 `sdb::process` 中的 `thread_state` 对象，并保存该线程的栈帧（stack frame）。我们用一个 `threads_` 成员替换掉 `stack_` 成员，`threads_` 用于保存线程栈帧，并提供取回这个映射的函数。最后，我们添加一个 `notify_thread_lifecycle_event` 函数，当新线程出现或某个线程退出时，进程就可以调用它。

在构造函数中为 target 的线程做初始化：

```cpp
target(std::unique_ptr<process> proc, std::unique_ptr<elf> obj)
    : process_(std::move(proc))
    , main_elf_(obj.get()) {
    elves_.push(std::move(obj));
    auto pid = process_->pid();
    for (auto& [tid, state] : process_->thread_states()) {
        threads_.emplace(tid, thread(&state, stack{this, tid}));
    }
}
```

我们移除了对旧 `stack_` 成员的初始化。在构造函数体内，我们遍历 `process_` 中保存的所有线程状态，并创建对应的 `thread` 对象。`sdb::stack` 的构造函数目前并不接受 TID，但我们接下来就要修改它。

给 `sdb::stack` 增加一个成员，用于保存该栈所属的 TID：

```cpp
namespace sdb {
    class stack {
    public:
        stack(target* tgt, pid_t tid) : target_(tgt), tid_(tid) {}
        pid_t tid() const { return tid_; }

    private:
        --snip--
        pid_t tid_ = 0;
    };
}
```

我们还给它的构造函数增加了一个用于初始化该成员的参数，以及一个取回该成员的成员函数。

### 支持多线程进程

遗憾的是，我们现在面临一次大规模的重构。`sdb::process` 和 `sdb::target` 中的许多函数，例如 `resume` 和 `step_in`，都假设一个进程只有一个线程。我们有几种方案来处理这个问题：

1. 把 `sdb::process` 中的所有函数移到 `sdb::thread_state`，并把 `sdb::target` 中的函数移到 `sdb::thread`。
2. 给所有这些函数增加一个 TID 参数，用来指明要在哪个线程上操作。
3. 增加一个可选的 TID 参数，如果调用者没有传入 TID，就默认使用当前活动线程的 TID。

方案 1 从 API 设计角度看是最佳决定，但这需要大量枯燥、手工的工作，而本书并不是一本讲 API 设计的书。方案 2 会破坏命令行驱动程序和我们测试中的大量代码，并让 libsdb 的使用变得相当痛苦。方案 3 是一个不错的折中：我们既有的客户端代码可以继续工作，API 应当保持对用户友好，而且我们不必对库代码做太多修改。

我们从 `sdb::process` 开始。给 sdb/include/libsdb/process.hpp 中的 `resume`、`get_registers`、`write_user_area`、`write_fprs`、`write_gprs`、`get_pc`、`set_pc`、`get_registers`、`step_instruction` 和 `get_current_hardware_stoppoint` 函数增加可选的 TID 参数：

```cpp
namespace sdb {
    class process {
        void resume(std::optional<pid_t> otid = std::nullopt);

        registers& get_registers(
              std::optional<pid_t> otid = std::nullopt);
        const registers& get_registers(
              std::optional<pid_t> otid = std::nullopt) const;

        void write_user_area(
            std::size_t offset, std::uint64_t data,
            std::optional<pid_t> otid = std::nullopt);
        void write_fprs(
            const user_fpregs_struct& fprs,
            std::optional<pid_t> otid = std::nullopt);
        void write_gprs(
            const user_regs_struct& fprs,
            std::optional<pid_t> otid = std::nullopt);

        virt_addr get_pc(
              std::optional<pid_t> otid = std::nullopt) const;

        void set_pc(
              virt_addr address,
              std::optional<pid_t> otid = std::nullopt);

        sdb::stop_reason step_instruction(
            std::optional<pid_t> otid = std::nullopt);

        std::variant<breakpoint_site::id_type, watchpoint::id_type>
        get_current_hardware_stoppoint(
            std::optional<pid_t> otid = std::nullopt) const;

        --snip--

    private:
        void read_all_registers(pid_t tid);
        bool should_resume_from_syscall(const stop_reason& reason);
        --snip--
    };
}
```

我们还把 `maybe_resume_from_syscall` 函数改成一个返回该线程是否应当恢复运行的函数，名为 `should_resume_from_syscall`。对于那些目前声明为内联的函数，我们将它们的定义移到实现文件中，因为头文件已经相当杂乱了。因此，我们把它们变成声明。我们还给私有的 `read_all_registers` 函数增加了一个非可选的 TID 参数。

遗憾的是，C++ 不允许我们把一个数据成员的值设为默认实参，所以我们用了一个小技巧：我们接受一个 `std::optional<pid_t>` 作为参数，并把 `std::nullopt` 设为默认实参。然后，我们调用 `otid.value_or(current_thread_)`，从而在调用者传入了实参时得到该实参，否则得到当前线程。

我们需要对头文件做的最后一个修改在 `wait_on_signal` 中。这个函数应当可以可选地接受一个要等待的 TID，但默认情况下它会等待所有线程。`waitpid` 函数用 -1 来表示「等待所有线程」，因此我们在这里也采用同样的做法：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        void wait_on_signal(pid_t to_await = -1);
        --snip--
    };
}
```

我们来对 sdb/src/process.cpp 做必要的修改，先从那些原本在头文件中定义为内联的函数的实现开始：

```cpp
sdb::virt_addr sdb::process::get_pc(std::optional<pid_t> otid) const {
    return virt_addr{
        get_registers(otid).read_by_id_as<std::uint64_t>(register_id::rip)
    };
}

void sdb::process::set_pc(
      virt_addr address, std::optional<pid_t> otid) {
    get_registers(otid).write_by_id(register_id::rip, address.addr());
}

sdb::registers& sdb::process::get_registers(
      std::optional<pid_t> otid) {
    auto tid = otid.value_or(current_thread_);
    return threads_.at(tid).regs;
}

const sdb::registers& sdb::process::get_registers(
      std::optional<pid_t> otid) const {
    return const_cast<process*>(this)->get_registers(otid);
}
```

在 `get_pc` 中，我们把 `otid` 参数透传给 `get_registers`，其余部分保持不变。在 `set_pc` 函数中，我们做了同样的修改，把参数透传给 `get_registers`。`get_registers` 的非 const 重载首先计算它应当返回寄存器的线程的 TID，然后从 `threads_` 成员中取回那一组寄存器。const 重载使用了我们此前多次用过的 `const_cast` 技巧，把实现委托给非 const 重载。

现在我们需要修复其余那些我们改了声明的函数。`write_user_area`、`write_fprs` 和 `write_gprs` 函数都需要计算出正确的 TID，并把它传给 ptrace：

```cpp
void sdb::process::write_user_area(
      std::size_t offset, std::uint64_t data, std::optional<pid_t> otid) {
    auto tid = otid.value_or(current_thread_);
    if (ptrace(PTRACE_POKEUSER, tid, offset, data) < 0) {
        error::send_errno("Could not write to user area");
    }
}

void sdb::process::write_fprs(
      const user_fpregs_struct& fprs, std::optional<pid_t> otid) {
    auto tid = otid.value_or(current_thread_);
    if (ptrace(PTRACE_SETFPREGS, tid, nullptr, &fprs) < 0) {
        error::send_errno("Could not write floating point registers");
    }
}

void sdb::process::write_gprs(const user_regs_struct& gprs, std::optional<pid_t> otid) {
    auto tid = otid.value_or(current_thread_);
    if (ptrace(PTRACE_SETREGS, tid, nullptr, &gprs) < 0) {
        error::send_errno("Could not write general purpose registers");
    }
}
```

私有的 `read_all_registers` 函数需要把 TID 透传给它的三次 ptrace 调用，以及三次对 `get_registers` 的调用：

```cpp
void sdb::process::read_all_registers(pid_t tid) {
    if (ptrace(PTRACE_GETREGS, tid, nullptr, &get_registers(tid).data_.regs) < 0) {
        error::send_errno("Could not read GPR registers");
    }
    if (ptrace(PTRACE_GETFPREGS, tid, nullptr, &get_registers(tid).data_.i387) < 0) {
        error::send_errno("Could not read FPR registers");
    }
    for (int i = 0; i < 8; ++i) {
        --snip--
        std::int64_t data = ptrace(PTRACE_PEEKUSER, tid, info.offset, nullptr);
        --snip--
        get_registers(tid).data_.u_debugreg[i] = data;
    }
}
```

`resume` 函数必须计算 TID，并把它传给对 `get_pc`、`waitpid` 和 `ptrace` 的调用。此外，在函数的末尾，它应当设置它所操作的那个线程的状态，以及整个进程的状态：

```cpp
void sdb::process::resume(std::optional<pid_t> otid) {
    auto tid = otid.value_or(current_thread_);
    auto pc = get_pc(tid);
    if (--snip--) {
        --snip--
        if (ptrace(PTRACE_SINGLESTEP, tid, nullptr, nullptr) < 0) {
            error::send_errno("Failed to single step");
        }
        --snip--
        if (waitpid(tid, &wait_status, 0) < 0) {
            error::send_errno("waitpid failed");
        }
        --snip--
    }

    --snip--
    if (ptrace(request, tid, nullptr, nullptr) < 0) {
        error::send_errno("Could not resume");
    }
    threads_.at(tid).state = process_state::running;
    state_ = process_state::running;
}
```

`step_instruction` 函数需要计算 TID，并把它传给 `get_pc`、`ptrace` 和 `wait_on_signal`：

```cpp
sdb::stop_reason sdb::process::step_instruction(std::optional<pid_t> otid) {
    auto tid = otid.value_or(current_thread_);
    --snip--
    auto pc = get_pc(tid);
    --snip--
    if (ptrace(PTRACE_SINGLESTEP, tid, nullptr, nullptr) < 0) {
        error::send_errno("Could not single step");
    }
    auto reason = wait_on_signal(tid);
    --snip--
}

std::variant<sdb::breakpoint_site::id_type, sdb::watchpoint::id_type>
sdb::process::get_current_hardware_stoppoint(std::optional<pid_t> otid) const {
    auto& regs = get_registers(otid);
    --snip--
}
```

`get_current_hardware_stoppoint` 函数只需把可选的 TID 透传给它对 `get_registers` 的调用。

我们还必须更新另外几个函数调用，尽管我们没有改变它们的签名。`augment_stop_reason` 函数应当从给定的 `sdb::stop_reason` 中提取 TID。它有一处对 ptrace 的调用和一处理应更新的对 `get_registers` 的调用：

```cpp
void sdb::process::augment_stop_reason(sdb::stop_reason& reason) {
    auto tid = reason.tid;
    --snip--
    if (ptrace(PTRACE_GETSIGINFO, tid, nullptr, &info) < 0) {
        error::send_errno("Failed to get signal info");
    }

    if (reason.info == (SIGTRAP | 0x80)) {
        --snip--
        auto& regs = get_registers(tid);
        --snip--
    }
    --snip--
}
```

我们还需要修改 `maybe_resume_from_syscall` 函数，让它只返回是否应当恢复：

```cpp
bool sdb::process::should_resume_from_syscall(
      const stop_reason& reason) {
    --snip--
        if (found == end(to_catch)) {
             return true;
        }
    --snip--
    return false;
}
```

我们更新了函数签名，并把 if 语句里的代码改成返回 true 而不是重启线程，然后我们返回 false 而不是停止原因。这种做法也消除了我在第 10 章提到过的一个问题：当从大量系统调用恢复时，栈有可能会变得过大，因为我们最终会对 `wait_on_signal` 做的递归调用更易于编译器优化。

`sdb::process` 中我们还需要更新的最后两个函数是 `set_hardware_stoppoint` 和 `clear_hardware_stoppoint`。每个线程的调试寄存器是独立的，因此我们需要在每一个线程上设置和清除硬件停止点。我们只需为活动线程计算必要的修改，然后把相同的数据复制到其它线程的寄存器中：

```cpp
int sdb::process::set_hardware_stoppoint(
    virt_addr address, stoppoint_mode mode, std::size_t size) {
    --snip--
    for (auto& [tid, _] : threads_) {
        if (tid == current_thread_) continue;
        auto& other_regs = get_registers(tid);
        other_regs.write_by_id(
             static_cast<register_id>(id), address.addr());
        other_regs.write_by_id(register_id::dr7, masked);
    }

    return free_space;
}

void sdb::process::clear_hardware_stoppoint(int index) {
    --snip--
    for (auto& [tid, _] : threads_) {
        if (tid == current_thread_) continue;
        auto& other_regs = get_registers(tid);
        other_regs.write_by_id(static_cast<register_id>(id), 0);
        other_regs.write_by_id(register_id::dr7, masked);
    }
}
```

在返回之前，我们遍历所有非活动线程，把计算好的值写入它们的寄存器。接下来，我们对 `clear_hardware_stoppoint` 做同样的事情：再次遍历除活动线程以外的所有线程，把我们刚刚写入活动线程的那些值同样写入那些线程的寄存器。

`sdb::register::write` 函数目前只写给活动线程，因此我们修改它。像下面这样修改 sdb/src/registers.cpp，使得对 `write_fprs` 和 `write_user_area` 的调用也传入这些寄存器所对应的线程的 TID：

```cpp
void sdb::registers::write(
      const register_info& info, value val, bool commit) {
    --snip--
    if (commit) {
        if (info.type == register_type::fpr) {
            proc_->write_fprs(data_.i387, tid_);
        }
        else {
            --snip--
            proc_->write_user_area(aligned_offset,
                from_bytes<std::uint64_t>(bytes + aligned_offset), tid_);
        }
    }
}
```

类似地，`sdb::register::flush` 应当在它对 `write_fprs`、`write_gprs` 和 `write_user_area` 的调用中透传正确的 TID：

```cpp
void sdb::registers::flush() {
    proc_->write_fprs(data_.i387, tid_);
    proc_->write_gprs(data_.regs, tid_);
    --snip--
    for (auto i = 0; i < 8; ++i) {
        --snip--
        proc_->write_user_area(reg_offset, bytes, tid_);
    }
}
```

完成了所有这些修改之后，我们可以接着去更新 `wait_on_signal` 了。

### 多线程信号处理

我们需要彻底重写 `wait_on_signal`，它负责处理进程状态的变化，因为当多个线程同时运行时，信号的处理要比只有一个线程时复杂得多。我们会把现有的大量代码搬进一个 `handle_signal` 函数，但即便那个函数也需要修改。

在我们写任何代码之前，先仔细思考一下，当 `waitpid` 在 `wait_on_signal` 内部返回时，我们应当处理的几种情况：

**我们不应该上报这个信号，也不应该停止其它线程。**
我们可能会拦截到一个不该报告给用户的信号，例如线程创建或共享库加载事件。在那些情况下，我们应当重启被信号中断的线程，并等待另一个信号。

**我们不应该上报这个信号，但其它线程已经停止。**
如果前面讨论的情况发生了，但其它线程也已经停止（可能是由于某些我们应当上报的原因），我们可以再次重启第一个被信号中断的线程，并等待另一个信号。一旦我们再次调用 `waitpid`，就会从某个其它已停止的线程那里收到一个信号，并可以决定如何处理它。

**我们应当上报这个信号，而其它线程仍在运行。**
回想一下，调试器应当运行在全停模式下，意味着它必须在检查或操纵程序状态之前停止所有线程。因此，如果我们拦截到一个应当上报给用户的信号，就必须首先停止所有线程。我们可以向除被信号中断的那个线程以外的所有线程发送一个 `SIGSTOP` 来做到这一点。在把控制权交还给用户之前，我们应当使用 `waitpid` 等待所有其它线程停止。

**我们应当上报这个信号，而其它线程已经停止。**
这是最复杂的情况。多个线程可能在同一时刻命中一个断点，或者某些线程在另一些线程停在断点处时退出。甚至可能出现：调试器从一个线程拦截到 `SIGTRAP` 之后、但在发出 `SIGSTOP` 之前，另一个线程就退出了。我们甚至无法在给某个线程发送 `SIGSTOP` 之前检测它是否已经终止，因为它可能在检测与发送信号之间就退出了。更糟的是，如果我们向一个已经因为某个信号而停止的线程发送 `SIGSTOP`，这个 `SIGSTOP` 会被排队，并在该线程恢复时立即发给它，于是调试器会报告一个本不该报告的 `SIGSTOP`。
为了处理这种情况，当我们转而要去停止所有运行中的线程时，我们会向除最初被信号中断的那个线程以外的所有线程发送 `SIGSTOP`。然后我们使用 `waitpid` 等待它们全部停止。我们会检查 `waitpid` 返回的状态，看看每个线程真正停止的原因。如果线程退出了，我们就把它从被追踪的线程列表中移除。如果它是因为 `SIGSTOP` 而停止的，我们就假定那是我们发出的 `SIGSTOP`。如果它是因为某个其它信号（例如 `SIGTRAP`）而停止的，我们就记录该线程有一个待处理的 `SIGSTOP`。然后，下次该线程收到信号时，如果那是一个 `SIGSTOP`，我们就直接重启该线程，当作什么都没发生过。
在有些线程因为某个我们不该上报的信号而停止的情况下，我们仍然要上报它，因为我们运行在全停模式下，不应该重启那个线程。

**主线程已退出。**
如果主线程（其 TID 与进程的 PID 相同的那个线程）退出，我们就认为整个进程已经退出。这未必是真的，因为只要还有任何线程在运行，进程就可以继续，但这样能简化我们的实现。

**一个非主线程已退出。**
如果除主线程以外的某个线程退出，我们会打印一条消息说明该线程已退出，但我们不会停止进程，也不会认为整个进程已经终止。

**用户请求对带有一个待处理 SIGSTOP 的线程做单步。**
这是一个棘手的情况：`step_instruction` 当前的实现是先发出一个 `PTRACE_SINGLESTEP` 请求，然后调用 `wait_on_signal`。但如果存在一个待处理的 `SIGSTOP`，该线程会立即停止，然后 `wait_on_signal` 会重启它。我们可以在 `wait_on_signal` 内部、当一个线程正在单步、并因为某个我们不该上报的信号而需要重启时，追踪该线程是否应当单步，并调用 `step_instruction` 而不是 `resume`。不过，我们会采取更简单的做法：在单步之前先检查该线程是否有一个待处理的 `SIGSTOP`。如果存在，我们就先恢复该线程、并调用 `waitpid` 来消耗掉这个信号，然后再发出 `PTRACE_SINGLESTEP` 请求。在某些情形下，这种做法会做错事。例如，如果线程单步进入了一个不该上报的系统调用，那么它收到的就会是 `PTRACE_CONT` 而不是 `PTRACE_SINGLESTEP`。不过，这些都是相当罕见的情况，所以我们选择更简单的实现。

#### 更新信号处理函数

我们开始实现 `wait_on_signal`。这个函数有不少细微之处，因此我们分块来写。我们从对 `waitpid` 的调用开始：

```cpp
sdb::stop_reason sdb::process::wait_on_signal(pid_t to_await) {
    int wait_status;
    int options = __WALL;
    pid_t tid;
    if ((tid = waitpid(to_await, &wait_status, options)) < 0) {
        error::send_errno("waitpid failed");
    }
```

我们在这里做了几处修改。首先，我们现在传入 `__WALL` 而不是 0 作为 `options` 参数。这个参数告诉 `waitpid` 同时等待进程和线程。我们把 `to_await` 作为要等待的 TID 传入，它默认是 -1，表示该函数应当等待任意一个子进程/子线程改变状态，而不只是给定 TID 的那个。我们还保存了 `waitpid` 的返回值，也就是状态发生变化的线程的 TID。

接下来，我们要处理这个信号，其中可能涉及：用关于该停止的附加信息来增广（augment）停止原因、为软件断点修正程序计数器、读取寄存器，以及回溯（unwind）调用栈（这些都是我们以前在 `wait_on_signal` 内部执行过的动作）。当我们检查这个信号时，我们可能会决定应当恢复被停止的线程（例如，当某个停止发生在一个内部断点或某个不该被捕获的系统调用上时）。因此，我们会写一个 `handle_signal` 函数，它返回一个 `std::optional<sdb::stop_reason>`。`wait_on_signal` 拦截到的初始信号，以及当我们试图停止所有运行中的线程时拦截到的信号，都会用到这个函数。它接受 `waitpid` 给出的初始停止原因，以及一个 bool 值，用来表明这是最初的那个信号，还是我们正在试图强行停止的某个线程的信号，然后它要么返回一个增广后的停止原因，要么返回一个空的 optional，表示我们应当重启该线程。

我们在 `wait_on_signal` 内部调用这个函数：

```cpp
    --snip--
    stop_reason reason(tid, wait_status);
    auto final_reason = handle_signal(reason, true);

    if (!final_reason) {
        resume(tid);
        return wait_on_signal(to_await);
    }
```

我们用 `waitpid` 返回的状态计算出初始停止原因。然后处理这个信号，传入 `true` 作为第二个参数，表明这是最初的停止。如果 `handle_signal` 返回一个空的 optional，我们就恢复被停止的线程，并重新调用 `wait_on_signal`。

如果 `handle_signal` 返回了一个增广后的停止原因，我们就应当更新相关的 `sdb::thread_state` 对象：

```cpp
    --snip--
    reason = *final_reason;
    auto& thread = threads_.at(tid);
    thread.reason = reason;
    thread.state = reason.reason;
```

如果线程提前退出或终止了，我们就应当把这个事实同时报告给 target 和命令行。我们会把这些信息提炼进一个 `report_thread_lifecycle_event` 函数。如果主线程结束了，我们就应当报告进程本身已经结束。否则，我们就应当等待另一个信号：

```cpp
    --snip--
    if (reason.reason == process_state::exited or
        reason.reason == process_state::terminated) {
        report_thread_lifecycle_event(reason);
        if (tid == pid_) {
             state_ = reason.reason;
             return reason;
        }
        else {
             return wait_on_signal(-1);
        }
    }
```

此时，我们有一个代表应当上报给用户的停止的信号，因此我们会停止所有运行中的线程、清理任何已经退出的线程、设置进程的当前状态和活动线程，然后返回：

```cpp
    stop_running_threads();
    reason = cleanup_exited_threads(tid).value_or(reason);

    state_ = reason.reason;
    current_thread_ = tid;
    return reason;
}
```

我们把最初拦截到信号的那个线程的 TID 传给 `cleanup_exited_threads`，这样该函数就可以跳过最初那个线程进行清理，因为我们已经处理过它了。这个函数可能会发现主线程已退出，因此它会返回一个 `std::optional<sdb::stop_reason>`，在主线程退出的情况下，它会保存要报告给用户的停止原因。

我们来把刚才假装存在的所有这些函数的声明加到 sdb/include/libsdb/process.hpp 中。我们还要给 `sdb::thread_state` 增加另一个成员，用来追踪该线程是否有一个待处理的 `SIGSTOP`。我们还要给 `sdb::process` 增加一些函数，用于恢复所有线程以及吞掉（swallow）待处理的 `SIGSTOP`。最后，我们声明两个私有函数 `send_continue` 和 `step_over_breakpoint`，我们将用它们来实现 `resume_all_threads`：

```cpp
namespace sdb {
    struct thread_state {
        --snip--
        bool pending_sigstop = false;
    };

    class process {
    public:
        --snip--

        void stop_running_threads();
        void resume_all_threads();

        std::optional<sdb::stop_reason> cleanup_exited_threads(
            pid_t main_stop_tid);
        void report_thread_lifecycle_event(const stop_reason& reason);

        std::optional<stop_reason> handle_signal(
            stop_reason reason, bool is_main_stop);
        --snip--

    private:
        --snip--
        void swallow_pending_sigstop(pid_t tid);
        void send_continue(pid_t tid);
        void step_over_breakpoint(pid_t tid);
        --snip--
    };
}
```

接下来，我们来实现 `stop_running_threads` 和 `resume_all_threads`。

#### 停止与恢复线程

实现 `resume_all_threads` 函数最显然的方式，就是遍历进程正在追踪的所有线程，并用它们的 ID 调用 `resume`。然而，这是错的，原因非常微妙：如果一个线程在运行，而另一个线程试图跨过（step over）一个断点，那么第一个线程可能会在该断点被禁用时一闪而过（zoom past）。为解决这个问题，我们把现有的 `resume` 函数拆成两半：`step_over_breakpoint` 和 `send_continue`。在 sdb/src/process.cpp 中实现它们，并替换掉 `resume` 的现有实现：

```cpp
void sdb::process::resume(std::optional<pid_t> otid) {
    auto tid = otid.value_or(current_thread_);
    step_over_breakpoint(tid);
    send_continue(tid);
}

void sdb::process::step_over_breakpoint(pid_t tid) {
    auto pc = get_pc(tid);
    if (breakpoint_sites_.enabled_stoppoint_at_address(pc)) {
        --snip--
    }
}

void sdb::process::send_continue(pid_t tid) {
    auto request =
    --snip--
    state_ = process_state::running;
}

void sdb::process::resume_all_threads() {
    for (auto& [tid, _] : threads_) {
        step_over_breakpoint(tid);
    }
    for (auto& [tid, _] : threads_) {
        send_continue(tid);
    }
}
```

`resume` 函数保留它的第一行（取出要操作的 TID），然后调用这两个新函数。`resume` 中其余的旧代码被拆分到这两个函数之间：第二行以及随后的 if 语句进入 `step_over_breakpoint` 函数，其余部分进入 `send_continue`。

拆分完成之后，我们就能实现 `resume_all_threads` 了：

不要试图把这两个 for 循环合并；如果合并了，你就会遇到原来那个 `resume` 函数存在的同样问题。我们现在可以恢复线程了，那么来考虑如何停止它们。要停止一个线程，我们应当给它发送一个 `SIGSTOP`。我们通常可以用 `kill` 系统调用实现这一点，但 `kill` 是把信号发给整个进程，而不是单个线程，因此错误的线程可能会去处理它。相反，我们可以使用 `tgkill`（thread group kill，线程组 kill），它接受线程组的 TGID、要发信号的线程的 TID，以及要发送的信号。

一旦我们发出了停止信号，就应当等待该线程停止、处理这个信号，并记录停止原因。我们还应当记录现在是否有一个待处理的 `SIGSTOP`，以防我们拦截到的是一个不同的信号（这表明该线程已经停止，因为我们拦截到了最初的那个信号）。在 sdb/src/process.cpp 中实现这个函数：

```cpp
void sdb::process::stop_running_threads() {
    for (auto& [tid, thread] : threads_) {
        if (thread.state == process_state::running) {
            if (!thread.pending_sigstop) {
                tgkill(pid_, tid, SIGSTOP);
            }

            int wait_status;
            waitpid(tid, &wait_status, 0);

            stop_reason thread_reason(tid, wait_status);
            if (thread_reason.reason == process_state::stopped) {
                if (thread_reason.info != SIGSTOP) {
                    thread.pending_sigstop = true;
                }
                else if (thread.pending_sigstop) {
                    thread.pending_sigstop = false;
                }
            }

            thread_reason = handle_signal(
                thread_reason, false).value_or(thread_reason);
            threads_.at(tid).reason = thread_reason;
            threads_.at(tid).state = thread_reason.reason;
        }
    }
}
```

我们遍历所有线程。如果线程状态表明该线程正在运行（如果线程中途已经停止了，这一点可能并不准确），并且它还没有一个待处理的 `SIGSTOP`，我们就给它发送一个 `SIGSTOP`。我们等待那个特定线程，把它的 TID 传给 `waitpid`，并用得到的结果状态初始化一个 `sdb::stop_reason` 对象。

如果该进程是因为某个信号而停止的，那么有两种我们关心的可能性。如果那个信号不是 `SIGSTOP`，那么该线程现在必然有一个待处理的 `SIGSTOP`，于是我们记录下来。反过来，如果那个信号是 `SIGSTOP`，并且已经记录有一个待处理的 `SIGSTOP`，那么我们就假定这就是我们一直在等待的 `SIGSTOP`，并重置 `pending_sigstop`。

无论信号是什么，我们都调用 `handle_signal`，并传入 `false` 作为第二个参数，因为这个信号不是导致最初停止的那个信号。`handle_signal` 函数绝不应该强制要求除导致最初停止的线程以外的线程重启，因此我们可以安全地从返回的 `std::optional` 中取出值，而不必检查它。最后，我们更新线程停止的原因，以及它的状态。

#### 清理已退出的线程

接下来，我们来清理在停止和恢复过程中退出的任何线程。我们会遍历除导致主停止的那个线程以外的所有线程。如果它们退出了，我们就把这个事实报告给 target 和命令行，然后把它们从 `threads_` 成员中移除：

```cpp
std::optional<sdb::stop_reason>
sdb::process::cleanup_exited_threads(pid_t main_stop_tid) {
    std::vector<pid_t> to_remove;
    std::optional<stop_reason> to_report;
    for (auto& [tid, thread] : threads_) {
        if (tid != main_stop_tid and
            (thread.state == process_state::exited or
             thread.state == process_state::terminated)) {
            report_thread_lifecycle_event(thread.reason);
            to_remove.push_back(tid);
            if (tid == pid_) {
                to_report = thread.reason;
            }
        }
    }

    for (auto tid : to_remove) {
        threads_.erase(tid);
    }
    return to_report;
}
```

在遍历容器的同时从中移除元素可能是一场灾难，因为这会使指向容器内部的任何迭代器失效。有一些办法可以通过调用接收迭代器的 `erase` 版本来处理这个问题，但我更倾向于先遍历一次、把需要移除的元素记录下来，然后在另一次遍历中把它们全部移除，这样更清晰。因此，我们初始化一个 `to_remove` 变量来保存要移除的元素。我们还初始化一个可选的停止原因，以便在发现主线程已退出时上报。我们遍历所有线程。如果当前线程不是触发停止的那个，并且已经退出或终止，我们就报告这一事件，并把它的 TID 压入 `to_remove`。如果主线程已退出，我们就记录它的停止原因。然后，我们擦除 `threads_` 中所有被记录为需要移除的条目。最后，如果有需要上报的，我们就返回调试器应当报告的停止原因。

#### 报告生命周期事件

如果一个线程被创建或退出，我们应当同时通知 target 和命令行。target 会利用这些信息更新它自己的数据结构，而命令行会打印一条诸如「Thread 42 exited.」（线程 42 已退出）的消息。不过，我们不应该从 libsdb 里向命令行打印；那应当是命令行驱动程序的职责。因此，我们会给 `sdb::process` 增加一个回调函数，命令行可以安装它，以便在某个线程启动或退出时接收通知。

在 sdb/include/libsdb/process.hpp 中给 `sdb::process` 增加一个用于保存该回调函数的数据成员，以及一个用于安装它的成员函数：

```cpp
#include <functional>
namespace sdb {
    class process {
    public:
        --snip--
        void install_thread_lifecycle_callback(
              std::function<void(const stop_reason&)> callback) {
            thread_lifecycle_callback_ = std::move(callback);
        }

    private:
        --snip--
        std::function<void(const stop_reason&)> thread_lifecycle_callback_;
    };
}
```

我们保存任何接受停止原因、且不返回任何东西的函数式对象。`install_thread_lifecycle_callback` 函数设置这个回调。我们将在 sdb/tools/sdb.cpp 中，等到需要为驱动程序做支持多线程的修改时，再调用这个函数。

与此同时，我们在 sdb/src/process.cpp 中实现 `report_thread_lifecycle_event`，让它同时调用这个回调，以及我们前面声明过、但还没实现的 `sdb::target::notify_thread_lifecycle_event` 函数：

```cpp
void sdb::process::report_thread_lifecycle_event(
      const sdb::stop_reason& reason) {
    if (thread_lifecycle_callback_) {
        thread_lifecycle_callback_(reason);
    }
    if (target_) {
        target_->notify_thread_lifecycle_event(reason);
    }
}
```

我们需要对 `sdb::process` 做的最后一个修改，就是实现 `handle_signal`。

#### 处理信号

`handle_signal` 函数会记录程序生成的任何新线程，处理待处理的 `SIGSTOP`，计算停止原因，并处理停止点（stop point）。`handle_signal` 的大部分实现来自 `wait_on_signal` 最初的实现，但差别足够大，值得我们完整地、逐块地过一遍。我们首先从给定的停止原因中提取线程的 TID，因为我们会在这个函数里多次用到它，然后再检查线程创建信号：

```cpp
std::optional<sdb::stop_reason> sdb::process::handle_signal(
      stop_reason reason, bool is_main_stop) {
    auto tid = reason.tid;

    if (reason.trap_reason and
        *reason.trap_reason == trap_type::clone and
        is_main_stop) {
        return std::nullopt;
    }
```

如果这个停止是由于 clone 事件（因为创建了一个线程）引起的，并且这个信号导致了最初的停止，我们就立即返回并重启该线程。我们会在拦截到发给新线程的 `SIGSTOP` 时再处理线程创建。

如果调试器附加到了这个进程，并且线程因为某个信号而停止，我们可能需要采取几种潜在动作中的某一种。首先，我们处理拦截到发给新线程的信号这种情况：

```cpp
    --snip--
    if (is_attached_ and reason.reason == process_state::stopped) {
        if (!threads_.count(tid)) {
             threads_.emplace(tid, thread_state{ tid, registers(*this, tid) });
             report_thread_lifecycle_event(reason);
             if (is_main_stop) {
                 return std::nullopt;
             }
        }
```

如果我们拦截到一个进程尚未追踪的线程的信号，那么必定是创建了一个新线程，于是我们创建一个新的 `sdb::thread_state` 对象，把它加入 `threads_`，然后把创建事件报告给 target 和命令行。如果这个信号导致了最初的停止，我们就不想上报该信号，因此返回并重启该线程。

接下来，我们处理这样一种情况：我们当时正在试图停止所有线程，并向一个已经停止的线程发送了 `SIGSTOP`：

```cpp
        --snip--
        if (threads_.at(tid).pending_sigstop and reason.info == SIGSTOP) {
            threads_.at(tid).pending_sigstop = false;

            return std::nullopt;
        }

        read_all_registers(tid);
        augment_stop_reason(reason);
```

如果我们拦截到的信号是一个 `SIGSTOP`，并且发给它的那个线程有一个待处理的 `SIGSTOP`，我们就重置 `pending_sigstop` 字段、返回，并重启该线程。否则，我们很可能要上报这个信号的停止，因此读取被信号中断的线程的所有寄存器，并用关于该信号的附加信息来增广停止原因。

现在我们来处理断点、观察点和系统调用陷阱（trap）。这里的代码大体上和它在 `wait_on_signal` 中的最初实现相同，因此我们不会花太长时间：

```cpp
        --snip--
        if (reason.info == SIGTRAP) {
            auto instr_begin = get_pc(tid) - 1;
            if (reason.trap_reason == trap_type::software_break and
                breakpoint_sites_.contains_address(instr_begin) and
                breakpoint_sites_.get_by_address(instr_begin).is_enabled()) {
                set_pc(instr_begin, tid);

                auto& bp = breakpoint_sites_.get_by_address(instr_begin);
                if (bp.parent_) {
                    bool should_restart = bp.parent_->notify_hit();
                    if (should_restart and is_main_stop) {
                        return std::nullopt;
                    }
                }
            }
            else if (reason.trap_reason == trap_type::hardware_break) {
                auto id = get_current_hardware_stoppoint(tid);
                if (id.index() == 1) {
                    watchpoints_.get_by_id(std::get<1>(id)).update_data();
                }
            }
            else if (reason.trap_reason == trap_type::syscall and
                     is_main_stop and
                     should_resume_from_syscall(reason)) {
                return std::nullopt;
            }
        }
```

如果信号是因为紧挨在程序计数器上方位置处启用的软件断点而发生的，我们就把程序计数器往回设置一步，并在该断点的命中处理函数（hit handler）告诉我们应当重启、且这个信号导致了最初停止时，重启该线程。如果信号是因为观察点而发生的，我们就更新它的数据。如果信号是因为系统调用而发生的、这个信号导致了最初的停止、并且该系统调用未被追踪，我们就恢复该线程。

最后，我们通知 target 这个停止，以便它能回溯该线程的调用栈，然后返回增广后的停止原因：

```cpp
        if (target_) target_->notify_stop(reason);
    }
    return reason;
}
```

最后，如果某个线程被单步，我们必须吞掉任何待处理的 `SIGSTOP`。我们需要在调用 `sdb::process::step_instruction` 时，以及在 `sdb::process::resume` 中为跨过断点而单步时，做这件事：

```cpp
void sdb::process::resume(std::optional<pid_t> otid) {
    --snip--
    if (breakpoint_sites_.enabled_stoppoint_at_address(pc)) {
        --snip--
        swallow_pending_sigstop(tid);
        if (ptrace(PTRACE_SINGLESTEP, tid, nullptr, nullptr) < 0) {
             --snip--
        }
        --snip--
    }
    --snip--
}

sdb::stop_reason sdb::process::step_instruction(
      std::optional<pid_t> otid) {
    --snip--
    swallow_pending_sigstop(tid);
    if (ptrace(PTRACE_SINGLESTEP, tid, nullptr, nullptr) < 0) {
        --snip--
    }
}
```

在这两种情况下，我们都在发出 `PTRACE_SINGLESTEP` 请求之前调用 `swallow_pending_sigstop`。`swallow_pending_sigstop` 的实现如下：

```cpp
void sdb::process::swallow_pending_sigstop(pid_t tid) {
    if (threads_.at(tid).pending_sigstop) {
        ptrace(PTRACE_CONT, tid, nullptr, nullptr);
        waitpid(tid, nullptr, 0);
        threads_.at(tid).pending_sigstop = false;
    }
}
```

如果线程有一个待处理的 `SIGSTOP`，我们就恢复它，并调用 `waitpid` 来消耗掉这个信号。然后我们记录该线程不再有待处理的 `SIGSTOP`。这就完成了 `sdb::process` 所需的所有修改。现在我们必须对 `sdb::target` 做一组类似但规模更小的修改。

### 在 target 中追踪线程

与 `sdb::process` 中一样，我们必须更新 `sdb::target` 中的几个函数，让它们接受一个可选的 TID 作为参数，该参数默认是当前线程的 TID。对于 `sdb::target` 来说，这些函数包括 `step_in`、`step_out`、`step_over`、`line_entry_at_pc`、`run_until_address`、`get_pc_file_address`，以及 `get_stack` 的两个重载。在 sdb/include/libsdb/target.hpp 中更新它们：

```cpp
namespace sdb {
    class target {
    public:
        --snip--
        stack& get_stack(std::optional<pid_t> otid = std::nullopt) {
            auto tid = otid.value_or(process_->current_thread());
            return threads_.at(tid).frames;
        }
        const stack& get_stack(std::optional<pid_t> otid = std::nullopt) const {
            return const_cast<target*>(this)->get_stack(otid);
        }

        sdb::stop_reason step_in(std::optional<pid_t> otid = std::nullopt);
        sdb::stop_reason step_out(std::optional<pid_t> otid = std::nullopt);
        sdb::stop_reason step_over(std::optional<pid_t> otid = std::nullopt);

        sdb::line_table::iterator line_entry_at_pc(
            std::optional<pid_t> otid = std::nullopt) const;
        sdb::stop_reason run_until_address(
            virt_addr address, std::optional<pid_t> otid = std::nullopt);

        file_addr get_pc_file_address(std::optional<pid_t> otid = std::nullopt) const;
        --snip--
    };
}
```

这些修改大部分完全发生在参数列表中；唯一的功能性改动在两个 `get_stack` 重载的实现里。非 const 版本从给定 TID（如果调用者没有传入 TID，则为当前线程）的线程那里取回栈，而 const 版本把工作委托给非 const 版本。

我们来更新 sdb/src/target.cpp 中 `get_pc_file_address` 和 `line_entry_at_pc` 的定义：

```cpp
sdb::file_addr sdb::target::get_pc_file_address(
      std::optional<pid_t> otid) const {
    return process_->get_pc(otid).to_file_addr(elves_);
}

sdb::line_table::iterator
sdb::target::line_entry_at_pc(std::optional<pid_t> otid) const {
    auto pc = get_pc_file_address(otid);
    --snip--
}
```

在前一个函数里，我们把参数透传给 `get_pc`。在后一个函数里，我们把参数透传给 `get_pc_file_address`。接下来，我们更新 `run_until_address`：

```cpp
sdb::stop_reason sdb::target::run_until_address(
      virt_addr address, std::optional<pid_t> otid) {
    auto tid = otid.value_or(process_->current_thread());
    --snip--
    process_->resume(tid);
    auto reason = process_->wait_on_signal(tid);
    if (reason.is_breakpoint()
        and process_->get_pc(tid) == address) {
        --snip--
    }
    --snip--
    threads_.at(tid).state->reason = reason;
    return reason;
}
```

我们把 TID 透传给对 `resume`、`wait_on_signal` 和 `get_pc` 的调用，并把计算出的原因存进相关的 `thread_state` 对象。

`step_*` 函数需要相当多的改动，但它们都相当机械化。我们从 `step_out` 开始：

```cpp
sdb::stop_reason sdb::target::step_out(std::optional<pid_t> otid) {
    auto tid = otid.value_or(process_->current_thread());
    auto& stack = get_stack(tid);
    --snip--
    if (has_inline_frames and at_inline_frame) {
        --snip--
        return run_until_address(return_address, tid);
    }
    --snip--
    for (auto frames = stack_.frames().size();
         stack_.frames().size() >= frames;) {
        reason = run_until_address(return_address, tid);
        --snip--
    }
    return reason;
}
```

在函数开头，我们计算出正确的 TID。我们更新对 `get_stack` 的调用，以及对 `run_until_address` 的两次调用。接下来看 `step_in`：

```cpp
sdb::stop_reason sdb::target::step_in(std::optional<pid_t> otid) {
    auto tid = otid.value_or(process_->current_thread());
    auto& stack = get_stack(tid);
    auto& thread = threads_.at(tid);
    if (stack.inline_height() > 0) {
        --snip--
        stop_reason reason(tid, process_state::stopped, SIGTRAP, trap_type::single_step);
        thread.state->reason = reason;
        return reason;
    }

    auto orig_line = line_entry_at_pc(tid);
    do {
        auto reason = process_->step_instruction(tid);
        if (!reason.is_step()) {
            thread.state->reason = reason;
            return reason;
        }
    } while ((line_entry_at_pc(tid) == orig_line
        or line_entry_at_pc(tid)->end_sequence)
        and line_entry_at_pc(tid) != line_table::iterator{});

    auto pc = get_pc_file_address(tid);
    --snip--
    if (pc.elf_file() != nullptr) {
        --snip--
        if (func and func->low_pc() == pc) {
            auto line = line_entry_at_pc(tid);
            --snip--
            if (line != line_table::iterator{}) {
                --snip--
                return run_until_address(line->address.to_virt_addr(), tid);
            }
        }
    }

    stop_reason reason(
        tid, process_state::stopped, SIGTRAP, trap_type::single_step);
    thread.state->reason = reason;
    return reason;
}
```

在函数开头，我们计算出正确的 TID，并取回要操作的栈和线程的引用。在所有的 `return reason;` 语句之前，我们都把原因存进线程的状态里。我们还把 TID 传给了 `sdb::stop_reason` 的两个构造、对 `line_entry_at_pc` 的四次调用、对 `get_pc_file_address` 的调用、对 `step_instruction` 的调用，以及对 `run_until_address` 的调用。

我们快完成了；最后更新 `step_over`：

```cpp
sdb::stop_reason sdb::target::step_over(std::optional<pid_t> otid) {
    auto tid = otid.value_or(process_->current_thread());
    auto& thread = threads_.at(tid);
    auto& stack = get_stack(tid);
    auto orig_line = line_entry_at_pc(tid);
    --snip--
    do {
        --snip--
        if (has_inline_frames and at_start_of_inline_frame) {
            --snip--
            reason = run_until_address(return_address, tid);
            if (!reason.is_step()
                or process_->get_pc(tid) != return_address) {
                thread.state->reason = reason;
                return reason;
            }
        }
        else if (auto instructions = disas.disassemble(2, process_->get_pc(tid));
            instructions[0].text.rfind("call") == 0) {
            reason = run_until_address(instructions[1].address, tid);
            if (!reason.is_step()
                or process_->get_pc(tid) != instructions[1].address) {
                thread.state->reason = reason;
                return reason;
            }
        }
        else {
            reason = process_->step_instruction(tid);
            if (!reason.is_step()) {
                thread.state->reason = reason;
                return reason;
            }
        }
    } while (line_entry_at_pc(tid) == orig_line or
        line_entry_at_pc(tid)->end_sequence and
        line_entry_at_pc(tid) != line_table::iterator{});
    thread.state->reason = reason;
    return reason;
}
```

同样，我们在函数开头计算出正确的 TID，并取回栈和线程的引用。我们还在所有 return 语句之前把计算出的停止原因存进线程状态。然后我们更新对 `line_entry_at_pc` 的调用、对 `run_until_address` 的两次调用、对 `get_pc` 的三次调用、对 `run_until_address` 的调用、对 `step_instruction` 的调用，以及对 `line_entry_at_pc` 的两次调用。

最后，我们需要更新 `notify_stop`：

```cpp
void sdb::target::notify_stop(const sdb::stop_reason& reason) {
    threads_.at(reason.tid).frames.unwind();
}
```

我们对信号所对应的那个线程回溯其调用栈。现在来点新东西！实现 `notify_thread_lifecycle_event` 来更新 `threads_` 结构：

```cpp
void sdb::target::notify_thread_lifecycle_event(
      const stop_reason& reason) {
    auto tid = reason.tid;
    if (reason.reason == process_state::stopped) {
        auto& state = process_->thread_states()[tid];
        threads_.emplace(
            tid, thread{ &state, stack{this, tid} });
    }
    else {
        threads_.erase(tid);
    }
}
```

如果停止原因是某个信号，这就是一个新线程创建事件，因此我们创建一个新的 `sdb::thread` 对象。否则，这就是一个线程退出事件，于是我们擦除具有给定 TID 的那个对象。

在我们能够把线程暴露到命令行之前，我们还必须对 `sdb::stack` 做一些修改。在 sdb/src/stack.cpp 中，更新 `inline_stack_at_pc` 函数，把该栈所对应的 TID 透传给对 `get_pc_file_address` 的调用：

```cpp
std::vector<sdb::die>
sdb::stack::inline_stack_at_pc() const {
    auto pc = target_->get_pc_file_address(tid_);
    --snip--
}
```

还要更新 `unwind` 函数，把 TID 透传给对 `get_pc`、`get_pc_file_address` 和 `get_registers` 的调用：

```cpp
void sdb::stack::unwind() {
    --snip--
    auto virt_pc = target_->get_process().get_pc(tid_);
    auto file_pc = target_->get_pc_file_address(tid_);

    auto& proc = target_->get_process();
    auto regs = proc.get_registers(tid_);
    --snip--
}
```

完成了！现在我们可以在命令行上把这个新功能暴露出来。

### 向用户暴露线程

sdb/tools/sdb.cpp 中目前的代码大部分应当能照常工作，因为我们把向 `sdb::process` 和 `sdb::target` 中大多数函数传入 TID 都改成了可选的。不过，我们仍然必须做几处更新，并增加一些额外的功能。

首先，我们写一个 `thread_lifecycle_callback` 函数，并把它安装到 `sdb::process` 上，以便在某个线程被创建或销毁时打印一条消息：

```cpp
namespace {
    void thread_lifecycle_callback(const sdb::stop_reason& reason) {
        std::string_view action;
        switch (reason.reason) {
        case sdb::process_state::exited: action = "exited"; break;
        case sdb::process_state::terminated: action = "terminated"; break;
        case sdb::process_state::stopped: action = "created"; break;
        }
        fmt::print("Thread {} {}\n", reason.tid, action);
    }
}
```

我们创建一个空的 string view，稍后用事件类型填充它。我们针对停止原因做 switch，并用要打印的字符串填充 `action` 变量。最后，我们根据计算出的 `action` 以及事件所对应的线程的 TID，打印出类似「Thread 42 exited.」（线程 42 已退出）的消息。在 `main` 函数中、在调用 `main_loop` 之前，安装这个回调：

```cpp
int main(int argc, const char* argv[]) {
    --snip--
    try {
        --snip--
        target->get_process().install_thread_lifecycle_callback(
             thread_lifecycle_callback);
        main_loop(target);
    }
    --snip--
}
```

我们还要给驱动程序添加一个新的 `thread` 命令。这个命令将有两个子命令：`list`，用于列出当前线程及其停止原因；以及 `select <TID>`，用于设置活动线程。`list` 子命令的输出应当像这样：

```text
 Thread 12124: stopped with signal TRAP at 0x5555555552fa,
 multi_threaded.cpp:8 (multi_threaded`say_hi) (breakpoint 1)
*Thread 12123: stopped with signal TRAP at 0x5555555552fa,
 multi_threaded.cpp:8 (multi_threaded`say_hi) (breakpoint 1)
 Thread 12122: stopped with signal TRAP at 0x7ffff7c65a2d
```

你可以看到这些线程、关于它们停止原因的信息，以及当前选中的、以星号前缀标识的线程。在 `handle_command` 中为这个命令添加一个分支。在你处理那个函数时，还要把 `continue` 命令更新为调用 `resume_all_threads`，而不仅仅是 `resume`：

```cpp
namespace {
    void handle_command(
          std::unique_ptr<sdb::target>& target, std::string_view line) {
        --snip--
        if (is_prefix(command, "continue")) {
            process->resume_all_threads();
            auto reason = process->wait_on_signal();
            handle_stop(*target, reason);
        }
        --snip--
        else if (is_prefix(command, "thread")) {
            handle_thread_command(*target, args);
        }
        --snip--
    }
}
```

`thread` 命令把执行交给一个 `handle_thread_command` 函数，我们现在来实现它：

```cpp
namespace {
    void handle_thread_command(
          sdb::target& target, const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print_help({ "help", "thread" });
            return;
        }

        if (is_prefix(args[1], "list")) {
            for (auto& [tid, thread] : target.threads()) {
                auto prefix = tid == target.get_process().current_thread() ? "*" : " ";
                fmt::print(
                    "{}Thread {}: {}\n", prefix, tid,
                    get_signal_stop_reason(target, thread.state->reason));
            }
        }
        else if (is_prefix(args[1], "select")) {
            if (args.size() != 3) {
                print_help({ "help", "thread" });
                return;
            }
            auto tid = sdb::to_integral<pid_t>(args[2]);
            if (!tid) {
                std::cerr << "Invalid thread id\n";
                return;
            }
            target.get_process().set_current_thread(*tid);
        }
    }
}
```

如果用户传入的参数数量不正确，我们就打印一条帮助消息并返回。否则，如果子命令是 `list`，我们就遍历所有线程。我们计算该行的 前缀（prefix），如果是当前选中的线程则为星号，否则为空格。然后我们打印出该线程的信息。如果子命令是 `select`，我们就把 TID 解析为整数，并在 target 的进程中设置当前线程。如果用户传入了错误数量的参数，我们再次打印一条帮助消息；如果解析 TID 失败，我们就打印一条错误消息。

在 `print_help` 函数中添加常用的帮助消息：

```cpp
namespace {
    void print_help(const std::vector<std::string>& args) {
        if (args.size() == 1) {
            std::cerr << R"(Available commands:
            --snip--
            thread       - Commands for operating on threads
            --snip--
        )";
        }
        --snip--
        else if (is_prefix(args[1], "thread")) {
            std::cerr << R"(Available commands:
            list
            select <thread ID>
        )";
        }
        --snip--
    }
}
```

我们需要更新三个已有的函数。第一个是 `get_sigtrap_info`，它对 `get_pc` 和 `get_current_hardware_stoppoint` 的调用需要更新。第二个是 `get_signal_stop_reason`，它对 `get_pc` 和 `line_entry_at_pc` 的调用需要更新：

```cpp
namespace {
    std::string get_sigtrap_info(
          const sdb::process& process, sdb::stop_reason reason) {
        if (reason.trap_reason == sdb::trap_type::software_break) {
            auto& site = process.breakpoint_sites().get_by_address(
                process.get_pc(reason.tid));
            --snip--
        }
        if (reason.trap_reason == sdb::trap_type::hardware_break) {
            auto id = process.get_current_hardware_stoppoint(reason.tid);
            -snip--
        }
    }

    std::string get_signal_stop_reason(
          const sdb::target& target, sdb::stop_reason reason) {
        --snip--
        auto pc = process.get_pc(reason.tid);
        --snip--
        auto line = target.line_entry_at_pc(reason.tid);
        --snip--
    }
}
```

最后一个、也是改动更具功能性的地方在 `print_stop_reason` 中，它应当在停止是由信号引起时引用停止的那个线程，而在退出或终止的情况下引用整个进程：

```cpp
namespace {
    void print_stop_reason(
          const sdb::target& target, sdb::stop_reason reason) {
        switch (reason.reason) {
        case sdb::process_state::exited:
            fmt::print("Process {} exited with status {}\n",
                target.get_process().pid(),
                static_cast<int>(reason.info));
            return;
        case sdb::process_state::terminated:
            fmt::print("Process {} terminated with signal {}\n",
                target.get_process().pid(),
                sigabbrev_np(reason.info));
            return;
        case sdb::process_state::stopped:
            fmt::print("Thread {} {}\n",
                reason.tid, get_signal_stop_reason(target, reason));
            return;
        }
    }
}
```

如果发生的是退出事件，我们就报告进程以给定状态退出。如果发生的是终止，我们就报告进程以给定信号的信号名终止。对于常规信号，我们报告该线程已停止，并调用 `get_signal_stop_reason` 来获取要打印的详细消息。实现完成，接下来做点测试。

### 测试

我们将用本章开头写的 multi_threaded 程序来测试新功能。回想一下，它会生成 10 个线程，每个线程都调用 say_hi 函数。我们在 say_hi 上设置一个断点，对命中断点的其中一个线程做单步，再对另一个线程做单步，并确保一切看起来都是一致的。下面是一种可能的输出结果。你的输出可能看起来不同，因为命中断点的线程数量取决于调度器：

```text
$ tools/sdb test/targets/multi_threaded
Launched process with PID 16478
sdb> break set say_hi
sdb> c
Thread 16479 created
Thread 16480 created
Thread 16481 created
--snip--
sdb> thread list
 Thread 16481: stopped with signal TRAP at 0x5555555552fa,
 multi_threaded.cpp:7 (multi_threaded`say_hi) (breakpoint 1)
*Thread 16480: stopped with signal TRAP at 0x5555555552fa,
 multi_threaded.cpp:7 (multi_threaded`say_hi) (breakpoint 1)
 Thread 16479: stopped with signal TRAP at 0x5555555552fa,
 multi_threaded.cpp:7 (multi_threaded`say_hi) (breakpoint 1)
 Thread 16478: stopped with signal TRAP at 0x7ffff7c65a2d
sdb> next
--snip--
sdb> thread list
 Thread 16481: stopped with signal TRAP at 0x5555555552fa,
 multi_threaded.cpp:7 (multi_threaded`say_hi) (breakpoint 1)
*Thread 16480: stopped with signal TRAP at 0x555555555316,
 multi_threaded.cpp:7 (multi_threaded`say_hi) (single step)
 Thread 16479: stopped with signal TRAP at 0x5555555552fa,
 multi_threaded.cpp:7 (multi_threaded`say_hi) (breakpoint 1)
 Thread 16478: stopped with signal TRAP at 0x7ffff7c65a2d
sdb> thread select 16481
sdb> next
--snip--
sdb> thread list
*Thread 16481: stopped with signal TRAP at 0x555555555316,
 multi_threaded.cpp:7 (multi_threaded`say_hi) (single step)
 Thread 16480: stopped with signal TRAP at 0x555555555316,
 multi_threaded.cpp:7 (multi_threaded`say_hi) (single step)
 Thread 16479: stopped with signal TRAP at 0x5555555552fa,
 multi_threaded.cpp:7 (multi_threaded`say_hi) (breakpoint 1)
 Thread 16478: stopped with signal TRAP at 0x7ffff7c65a2d
```

我们启动程序、设置断点并继续运行。进程生成了三个线程，每个都命中了断点。如果我们对其中一个线程做单步，它的程序计数器会发生改变，而其它线程的状态都没有变化，这正是我们所期望的。如果我们随后选中另一个线程并对其做单步，那么只有那个线程的状态发生了变化，正如我们所期望的。

我们来写一个自动化测试。我们在 say_hi 函数上设置一个断点，并不断恢复进程，直到所有线程都命中断点。然后我们再恢复一次，进程应当退出。把这段加入 sdb/test/tests.cpp：

```cpp
#include <set>
TEST_CASE("Multi-threading works", "[threads]") {
    auto dev_null = open("/dev/null", O_WRONLY);
    auto target = target::launch("targets/multi_threaded", dev_null);
    auto& proc = target->get_process();

    target->create_function_breakpoint("say_hi").enable();

    std::set<pid_t> tids;

    stop_reason reason;
    do {
        proc.resume_all_threads();
        reason = proc.wait_on_signal();
        for (auto& [tid, thread] : proc.thread_states()) {
            if (thread.reason.reason == sdb::process_state::stopped and
                tid != proc.pid()) {
                tids.insert(tid);
            }
        }
    } while (tids.size() < 10);


    REQUIRE(tids.size() == 10);

    proc.resume_all_threads();
    reason = proc.wait_on_signal();
    REQUIRE(reason.reason == sdb::process_state::exited);
    close(dev_null);
}
```

我们启动程序，并在 say_hi 上设置一个断点。我们不能简单地把程序恢复 10 次，因为在一次恢复中可能会有多个线程命中断点。因此，我们创建一个 TID 的 `std::set`。每次我们恢复进程时，如果有非主线程停止了，我们就把它的 TID 插入到这个集合中。理想情况下，我们应当先检查它是否因为 `SIGTRAP` 而停止，但在某线程即将执行一条带有断点的指令、却收到了一个 `SIGSTOP` 的情况下，我们的调试器会漏掉那个断点。我们一直进行下去，直到所有 10 个线程都命中了断点，确保我们收到了预期数量的 TID，然后再把进程恢复一次，并确保它退出了。

### 小结

在本章中，你学习了 Linux 系统如何处理线程，并为你的调试器添加了在一个进程内追踪多个线程的能力。你探究了竞态条件，并解决了其中一些可能影响调试器的问题。你还学习了 ptrace 和 `waitpid` 在面对多线程程序时如何运作，并利用它们来精确控制调试器操纵哪些线程。随后，你重构了调试器中已有的类型以支持多个线程，并添加了追踪能力。在下一章，你将重新回到处理 DWARF 信息，并实现 DWARF 表达式（DWARF expression）支持，它用于一些调用栈回溯的场景。这个调试器特性还将支撑最后两个主要章节的任务：在被调试进程（inferior）内部操纵变量和调用函数。

### 自测题

1. Linux 系统上线程与进程的区别是什么？
2. 哪个系统调用创建线程？
3. 哪个 ptrace 选项会在进程生成新线程时停止进程？
4. 通常用哪个更高层的库来管理线程（因为它省去了程序员不得不与系统调用打交道的麻烦）？
5. 什么是竞态条件？
6. 哪个 procfs 目录列出了属于某个进程的所有线程？

（答案见附录）


## 第 19 章　DWARF 表达式

> 本章对应原书第 553–590 页。

**图 19-0：章节题图**

```
DWARF EXPRESSIONS
        A figure
        of speech
      guiding you
      to the forest.
```

我们目前写好的 DWARF 解析器能够定位函数，却还无法定位变量。找到函数相当容易，因为它们在程序运行的整个生命周期里都从二进制文件加载到内存中的同一个位置；而变量则要飘忽得多：它们在函数的某一段可能存放在寄存器里，之后为了腾出寄存器去做别的事而移到栈上，然后再搬回寄存器。此外，正如你在第 16 章学到的，定位当前函数的栈帧也并非易事，这进一步增加了定位变量的难度。

DWARF 表达式提供了一种机制，让编译器能够为「如何在运行时定位变量」编码出任意复杂的方案。它们用一种自定义的二进制方案编码，维护一个值栈，每条指令都以某种方式操作这个栈：把值压入栈、从栈中弹出值、把栈顶的两个值相加，等等。

这门语言足够强大，你可以用它完成任何算法计算。我们把具备这种性质的语言称为图灵完备（Turing-complete），以纪念早期计算机科学家 Alan Turing。你大概没想到，为了定位一个变量，居然要去写一个图灵完备编程语言的解释器，但我保证它不会太难。在本章里，你将实现一个 DWARF 表达式的解释器，并为你的调试器添加读取全局变量的基础支持。


### DWARF 表达式的分类

在深入细节之前，我们先看几个 DWARF 表达式的例子：

```
DW_OP_reg3
DW_OP_fbreg -50
DW_OP_bregx 54 32 DW_OP_deref
DW_OP_reg3 DW_OP_piece 4 DW_OP_reg10 DW_OP_piece 2
```

每一行代表一个表达式。第一个表示值存放在 DWARF ID 为 3 的寄存器里；第二个表示值存放在距帧基址（frame base）字节偏移为 –50 的位置，帧基址是你在第 16 章学过的规范帧地址（CFA）的另一个叫法。第三个表达式表示，值所存储的地址位于寄存器 54 的内容加上 32 字节偏移处。最后一个表达式表示，寄存器 3 存放该对象的前 4 字节，寄存器 10 存放最后的 2 字节。

这些 DWARF 表达式位于编码位置的 DIE 属性里。对变量而言，这就是代表该变量的 `DW_TAG_variable` 或 `DW_TAG_formal_parameter` DIE 中的 `DW_AT_location` 属性。

本节我将详细介绍 DWARF 表达式的分类，如图 19-1 所示。

**图 19-1：DWARF 表达式的分类**

```
                      DWARF 表达式

       单一位置描述               位置列表

         简单          复合

    地址    寄存器     隐含      空
```

一个 DWARF 表达式编码的要么是单一位置描述（single location description），要么是位置列表（location list）。单一位置描述定位在其整个生命周期中使用单一地址的变量，而位置列表则定位那些位置随程序计数器当前值而变化的变量。位置列表由多个单一位置描述组成，并附带它们各自生效的程序计数器值范围。


#### 单一位置描述

单一位置描述有两种类型：简单位置描述（simple location description）和复合位置描述（composite location description）。简单位置描述定位存放在一个连续块中的变量（例如单个寄存器或一段连续的内存区域），而复合位置描述定位那些存储分散在多个区域之间的变量（例如两个成员分别位于不同寄存器中的结构体）。复合位置描述由两个或更多简单位置描述组成，每个都附带存储在该位置的数据的大小。

一个表达式有时显式声明其类型；否则，我们可以从上下文中推导出来。目前只需知道，DWARF 用 `DW_FORM_exprloc` 这种形式编码单一位置描述，它是一个 ULEB128，保存表达式的字节大小，后面跟着表达式的数据；而位置列表则用 `DW_FORM_sec_offset` 这种形式编码，它是一个指向 `.debug_loc` 节的偏移量，该节存储了位置列表的数据。

DWARF 使用一系列操作栈上值的表达式指令来编码单一位置描述，而单个位置的类型取决于表达式中使用的指令种类。如果一个表达式使用了 `DW_OP_piece` 或 `DW_OP_bit_piece` 指令，它就表示一个复合位置描述；否则，它表示一个简单位置描述。


#### 简单位置描述

简单位置描述本身又有多个类别：

- **寄存器（Register）** 由单条指令组成，指定存放相关变量的寄存器。DWARF ID 在 0 到 31（含）之间的寄存器用 `DW_OP_reg0` 到 `DW_OP_reg31` 之间的操作码编码。也就是说，操作码 `DW_OP_reg0` 表示变量存放在 DWARF ID 为 0 的寄存器中，操作码 `DW_OP_reg15` 表示它存放在 DWARF ID 为 15 的寄存器中，依此类推。DWARF ID 超出该范围的寄存器用操作码 `DW_OP_regx` 编码，它带有一个 ULEB128 操作数，给出存放变量的寄存器的 DWARF ID。但是，如果表达式处于调用帧信息上下文中（无论是在 `.eh_frame` 节中，还是在 `DW_AT_frame_base` 属性里），那么这些操作码就转而用于通过计算得到一个地址位置描述——做法是把相关寄存器的值压入栈。

- **隐含（Implicit）** 表示变量没有存储位置；表达式计算出变量的值。隐含位置描述可以用两种方式之一来编码位置。最简单的是用 `DW_OP_implicit_value` 操作码，它带一个 ULEB128 参数，给出变量数据的长度，后面跟着一块该大小的数据块，编码数据本身。更复杂的方案是使用那些用于表示地址位置描述时的栈操作操作码，然后用 `DW_OP_stack_value` 操作码结束 DWARF 表达式，该操作码表示栈顶的值是变量的实际值，而不是它的地址。

- **地址（Address）** 表示变量位于由表达式计算出的地址处。所有不使用前面提到的那些操作码的非空 DWARF 表达式，编码的都是地址位置描述。在 DWARF 表达式的所有指令执行完毕之后，栈顶的值给出变量的地址。

- **空（Empty）** 一个空位置描述。如果一个 DWARF 表达式的长度为 0，它就表示一个空位置描述，意味着被描述的变量的地址和内容都未知。这通常发生在编译器把某个变量优化掉的时候。


#### 复合位置描述

DWARF 把复合位置描述编码为一系列简单位置描述，每个都以单个 `DW_OP_piece` 或 `DW_OP_bit_piece` 操作码结尾。`DW_OP_piece` 操作码带一个 ULEB128 操作数，给出由它前面的简单位置描述所指定的位置处存储数据的字节大小。`DW_OP_bit_piece` 操作码有两个操作数：一个 ULEB128 给出数据的 bit 大小（不是字节大小），另一个 ULEB128 给出相对于前面简单位置描述所给位置的 bit 偏移，数据就存储在该偏移处。你会主要发现 `DW_OP_bit_piece` 操作码用于带有位域成员的类型。


### 执行简单位置描述

我们来编写代码，解析并执行简单位置描述。我们将创建一个 `sdb::dwarf_expression` 类型来表示这些描述，并能对它们求值。


#### 定义结果类型

首先定义一些类型，表示简单位置描述求值后可能出现的各种结果。把下面的代码添加到 `sdb/include/libsdb/dwarf.hpp`，放在 `sdb::attr` 的定义之前：

```cpp
namespace sdb {
    class dwarf;
    class dwarf_expression {

public:
        struct address_result {
            virt_addr address;
        };
        struct register_result {
            std::uint64_t reg_num;
        };
        struct data_result {
            span<const std::byte> data;
        };
        struct literal_result {
            std::uint64_t value;
        };
        struct empty_result {};
        using simple_location = std::variant<
            address_result, register_result,
            data_result, literal_result, empty_result>;

        struct pieces_result {
            struct piece {
                simple_location location;
                std::uint64_t bit_size;
                std::uint64_t offset = 0;
            };
            std::vector<piece> pieces;
        };
        using result = std::variant<simple_location, pieces_result>;
    };
}
```

我们创建了 `address_result`、`register_result` 和 `empty_result` 这几个类型，它们分别对应地址、寄存器和空位置描述。`data_result` 和 `literal_result` 这两个类型，对应编码隐含位置描述的两种不同方式：`data_result` 用于 `DW_OP_implicit_value` 操作码（它保存的数据大小可变），而 `literal_result` 用于 `DW_OP_stack_value` 操作码，在 x64 上其结果始终是 64 位大小。我们定义了一个 `simple_location` 类型别名，它是所有可能出现的简单位置描述类型的 `std::variant`。

接着我们创建了 `pieces_result` 类型，它保存一个分片（piece）描述的向量，每个分片描述都保存一个位置、数据的 bit 大小，以及数据真正存储于其中的、相对该位置成员起始处的 bit 偏移。我们可以用同一个类型来表示 `DW_OP_piece` 与 `DW_OP_bit_piece` 两种操作码的结果，因为 `DW_OP_piece <字节大小>` 等价于 `DW_OP_bit_piece (<字节大小>*8) 0`。


#### 求值表达式

接下来，我们添加数据成员、一个构造函数，以及一个 `eval` 成员函数，该函数将对表达式求值并返回结果：

```cpp
namespace sdb {
    class dwarf;
    class dwarf_expression {
    public:
        --snip--
        dwarf_expression(const dwarf& parent,
                         span<const std::byte> expr_data,
                         bool in_frame_info)
            : parent_(&parent)
            , expr_data_(expr_data)
            , in_frame_info_(in_frame_info) {}

        result eval(
            const sdb::process& proc,
            const registers& regs,
            bool push_cfa = false) const;
    private:
        const dwarf* parent_;
        span<const std::byte> expr_data_;
        bool in_frame_info_;
    };
}
```

我们保存一个指向父对象 `sdb::dwarf` 的指针，以便向它查询求值表达式所需的额外信息，同时也保存表达式的数据。有些指令需要根据表达式是位于 `.eh_frame` 节中还是在 `DW_AT_frame_base` 属性里，而采取不同的解释方式，因此我们还保存了一个 `in_frame_info_` 成员来记录这一点。`eval` 函数需要能够读取内存和寄存器，所以它把这些值作为参数传入。它还接受一个可选参数，用来指示在求值表达式之前是否应当把 CFA 压入栈。这用于在执行表达式以及执行 `val_expression` 寄存器恢复规则（register restore rule）时进行栈回溯（unwinding）。

我们从在 `sdb/src/dwarf.cpp` 中实现 `eval` 开始。这个函数比较长，所以我们分块来做，先写一些初始化代码：

```cpp
#include <functional>

sdb::dwarf_expression::result
sdb::dwarf_expression::eval(
      const sdb::process& proc, const registers& regs, bool push_cfa) const {
    cursor cur({ expr_data_.begin(), expr_data_.end() });

    std::vector<std::uint64_t> stack;
    if (push_cfa) stack.push_back(regs.cfa().addr());

    std::optional<simple_location> most_recent_location;
    std::vector<pieces_result::piece> pieces;

    bool result_is_address = true;
```

我们创建一个游标（cursor）来解析所需的数据。我们初始化一个空的值栈，并在需要时把 CFA 压入其中。我们还初始化一个变量，用于保存最近计算出的位置，以及一个向量，用于保存收集到的所有分片。默认情况下，我们假设 DWARF 表达式的结果是一个地址，但 `DW_OP_stack_value` 操作码可能会改写这个值，所以我们用一个布尔变量来跟踪它。


#### 执行栈操作

接下来，我们为一些栈操作定义辅助函数。有若干栈操作会对栈顶的两个元素执行算术或逻辑运算。我们创建一对 lambda 函数，让这段代码更简洁：

```cpp
    --snip--
    auto binop = [&](auto op) {
        auto rhs = stack.back();
        stack.pop_back();
        auto lhs = stack.back();
        stack.pop_back();
        stack.push_back(op(lhs, rhs));
    };

    auto relop = [&](auto op) {
        auto rhs = static_cast<std::int64_t>(stack.back());
        stack.pop_back();
        auto lhs = static_cast<std::int64_t>(stack.back());
        stack.pop_back();
        stack.push_back(op(lhs, rhs) ? 1 : 0);
    };
```

这两个 lambda 都接受一个代表算术或关系运算符的函数。算术版本从栈中弹出顶部两个值，并把用这两个值调用给定运算符所得的结果压回栈中。关系版本从栈中弹出顶部两个值，把它们解释成有符号整数，然后根据给定运算符返回真还是假，压回 1 或 0。

有些运算需要当前的程序计数器值，以及当前正在执行的那个函数所对应的 DIE，所以我们把它们取出来：

```cpp
        --snip--
        auto virt_pc = virt_addr{
            regs.read_by_id_as<std::uint64_t>(register_id::rip)
        };
        auto pc = virt_pc.to_file_addr(*parent_->elf_file());
        auto func = parent_->function_containing_address(pc);
```

我们读取当前的程序计数器值，把它转换成文件地址（file address），然后查找出包含该地址的函数。


#### 找到当前的简单位置描述

在开始执行指令之前的最后一点准备工作中，我们要写一个 lambda，用来判断表达式解释器的当前状态代表的是哪个简单位置描述：

```cpp
        --snip--
        auto get_current_location = [&]() {
            simple_location loc;
            if (stack.empty()) {
                loc = most_recent_location.value_or(empty_result{});
                most_recent_location.reset();
            }
            else if (result_is_address) {
                loc = address_result{ virt_addr{stack.back()} };
                stack.pop_back();
            }
            else {
                loc = literal_result{ stack.back() };
                stack.pop_back();
                result_is_address = true;
            }
            return loc;
        };
```

如果栈当前为空，那么当前位置要么是最近计算出的位置（一个变量或隐含数据位置），要么是一个空位置。在检查了最近的位置之后，我们把这个位置复位。如果结果是一个地址，那么当前位置就是一个地址位置，我们在栈顶找到它的值。否则，当前位置就是一个隐含的字面量位置，我们把 `result_is_address` 复位成默认值。


#### 处理操作码区间

现在我们可以开始执行指令了。我们循环直到游标抵达数据的末尾，边走边执行每条指令。我们先从覆盖一段值区间的操作码开始。这些包括你已经见过的 `DW_OP_reg0` 到 `DW_OP_reg31` 操作码；`DW_OP_lit0` 到 `DW_OP_lit31` 操作码，它们把指定的整数压入栈；以及 `DW_OP_breg0` 到 `DW_OP_breg31` 操作码，它们把给定寄存器中所存的值加上单个 SLEB128 操作数之后的偏移，压入栈：

```cpp
    --snip--
    while (!cur.finished()) {
        auto opcode = cur.u8();

        if (opcode >= DW_OP_lit0 and opcode <= DW_OP_lit31) {
            stack.push_back(opcode - DW_OP_lit0);
        }
        else if (opcode >= DW_OP_breg0 and opcode <= DW_OP_breg31) {
            auto reg = opcode - DW_OP_breg0;
            auto reg_val = regs.read(sdb::register_info_by_dwarf(reg));
            auto offset = cur.sleb128();
            stack.push_back(std::get<std::uint64_t>(reg_val) + offset);
        }
        else if (opcode >= DW_OP_reg0 and opcode <= DW_OP_reg31) {
            auto reg = opcode - DW_OP_reg0;
            if (in_frame_info_) {
                auto reg_val = regs.read(sdb::register_info_by_dwarf(reg));
                stack.push_back(std::get<std::uint64_t>(reg_val));
            }
            else {
                most_recent_location = register_result{
                    static_cast<std::uint64_t>(reg)
                };
            }
        }
```

我们解析操作码，它是一个无符号 8 位整数。如果操作码是某个 `DW_OP_lit<数字>` 操作码，我们就把 `<数字>` 压入栈。如果它是某个 `DW_OP_breg_<DWARF 寄存器 ID>` 操作码，我们就以 64 位整数形式读取具有该寄存器 ID 的寄存器，用 SLEB128 操作数对值做偏移，然后把结果压入栈。如果它是某个 `DW_OP_reg_<DWARF 寄存器 ID>` 操作码，我们需要根据这个表达式是否处于调用帧信息上下文而改变行为。如果是，我们就读取该寄存器的值并把结果压入栈；这等价于参数为 0 的 `DW_OP_bregN`，但编码占用更少空间。如果表达式不在调用帧信息上下文中，我们就记录下「最近的位置」命名了给定的寄存器 ID。这里的 `static_cast` 是为了消除编译器的警告。


#### 逐个处理操作码

我们接着来看需要逐个处理的操作码。先从 `DW_OP_addr` 开始，它把单个 64 位文件地址操作数压入栈；以及 `DW_OP_const<限定符>` 操作码，它们把单个整数操作数压入栈。限定符是一个可选的字节大小（1、2、4 或 8），后面跟着一个 `u`（表示无符号整数）或一个 `s`（表示有符号整数）。如果操作码不包含字节大小，那么这个整数就是一个 LEB128：

```cpp
        --snip--
        switch (opcode) {
        case DW_OP_addr: {
            auto addr = file_addr{
                *parent_->elf_file(), cur.u64()
            };
            stack.push_back(addr.to_virt_addr().addr());
            break;
        }
        case DW_OP_const1u:
            stack.push_back(cur.u8());
            break;
        case DW_OP_const1s:
            stack.push_back(cur.s8());
            break;
        case DW_OP_const2u:
            stack.push_back(cur.u16());
            break;
        case DW_OP_const2s:
            stack.push_back(cur.s16());
            break;
        case DW_OP_const4u:
            stack.push_back(cur.u32());
            break;
        case DW_OP_const4s:
            stack.push_back(cur.s32());
            break;
        case DW_OP_const8u:
            stack.push_back(cur.u64());
            break;
        case DW_OP_const8s:
            stack.push_back(cur.s64());
            break;
        case DW_OP_constu:
            stack.push_back(cur.uleb128());
            break;
        case DW_OP_consts:
            stack.push_back(cur.sleb128());
            break;
```

对于 `DW_OP_addr` 操作码，我们解析地址，先把它转换成一个真正的虚拟地址，然后再压入栈。对于其他操作码，我们只需解析由限定符所指定的类型并将其压入栈。

接下来是 `DW_OP_bregx` 和 `DW_OP_fbreg` 操作码。前者本质上和我们前面已经添加支持的 `DW_OP_breg_<数字>` 操作码相同，只是它用一个 ULEB128 操作数来指定寄存器，而不是把寄存器编码进操作码里。`DW_OP_fbreg` 操作码把「对当前函数的 `DW_AT_frame_base` 属性所保存的 DWARF 表达式求值」的结果，加上单个 SLEB128 操作数后的偏移，压入栈。`DW_AT_frame_base` 通常指向函数的 CFA：

```cpp
        --snip--
        case DW_OP_bregx: {
            auto reg_val = regs.read(
                sdb::register_info_by_dwarf(cur.uleb128()));
            stack.push_back(
                std::get<std::uint64_t>(reg_val) + cur.sleb128());
            break;
        }
        case DW_OP_fbreg: {
            auto offset = cur.sleb128();
            auto fb_loc = func.value()[DW_AT_frame_base]
                .as_evaluated_location(proc, regs, /*in_frame_info=*/true);
            auto fb_addr = read_frame_base_result(fb_loc, regs);
            stack.push_back(fb_addr.addr() + offset);
            break;
        }
```

对于 `DW_OP_bregx`，我们读取由 ULEB128 操作数给出的寄存器，用下一个 SLEB128 操作数对它的值做偏移，然后把结果压入栈。

`DW_OP_fbreg` 操作码要稍微复杂一些，因为我们需要求值时嵌套的 DWARF 表达式。我们解析 SLEB128 偏移并保存它。然后，我们通过取出当前函数的 `DW_AT_frame_base` 属性并在其上调用一个 `as_evaluated_location` 函数，来对帧基址 DWARF 表达式求值，这个函数我们稍后会写。这将对该属性中的 DWARF 表达式求值，并把结果作为 `sdb::dwarf_expression::result` 对象返回。回想一下，`DW_AT_frame_base` 中的表达式必须被略微不同地解释，所以我们把 `in_frame_info` 的实参传为 `true`。

接下来，我们需要从这个 DWARF 表达式结果中取出帧基址。我们会写一个名为 `read_frame_base_result` 的函数来做这件事，这样代码能保持整洁。目前，我们用计算出的位置和当前寄存器集合来调用这个函数。最后，我们用一开始解析出的整数对该地址做偏移，并把结果压入栈。

我们在 `sdb/src/dwarf.cpp` 中实现 `read_frame_base_result`：

```cpp
namespace {
    sdb::virt_addr read_frame_base_result(
          const sdb::dwarf_expression::result& loc,

          const sdb::registers& regs) {
        auto simple_loc = std::get_if<sdb::dwarf_expression::simple_location>(&loc);
        if (!simple_loc) sdb::error::send("Unsupported frame base location");
        if (auto addr_res = std::get_if<sdb::dwarf_expression::address_result>(simple_loc)) {
            return addr_res->address;
        }
        sdb::error::send("Unsupported frame base location");
    }
}
```

结果应当永远只是一个简单位置地址；让地址分散在多个寄存器中确实说不通，而且寄存器位置也不应当出现，因为相关的 DWARF 表达式指令在调用帧信息上下文中是当作地址来处理的。我们取出简单位置地址结果，如果有问题就抛出异常。


#### 执行栈操作

接下来这几个操作码实现了几个经典的栈操作，包括复制栈顶的值、向栈中压入或弹出值，等等：

```cpp
        --snip--
        case DW_OP_dup:
            stack.push_back(stack.back());
            break;
        case DW_OP_drop:
            stack.pop_back();
            break;
        case DW_OP_pick:
            stack.push_back(stack.rbegin()[cur.u8()]);
            break;
        case DW_OP_over:
            stack.push_back(stack.rbegin()[1]);
            break;
        case DW_OP_swap:
            std::swap(stack.rbegin()[0], stack.rbegin()[1]);
            break;
        case DW_OP_rot:
            std::rotate(
                stack.rbegin(), stack.rbegin() + 1, stack.rbegin() + 3);
            break;
```

`DW_OP_dup` 操作码复制栈顶的值，而 `DW_OP_drop` 弹出并丢弃栈顶的值。

`DW_OP_pick` 操作码把位于 `stack.rbegin()[N]` 处的值压入栈，其中 N 是该指令的一个无符号 8 位操作数。`std::vector::rbegin` 函数取出一个反向迭代器，所以 `stack.rbegin()[N]` 取出向量从尾部数第 N 个元素，即栈顶往下第 N 个位置的值。

`DW_OP_over` 操作码复制栈顶值下面那个值，`DW_OP_swap` 交换栈顶的两个值，而 `DW_OP_rot` 旋转栈顶的三个值，使得 `stack[0]` 变成 `stack[2]`，`stack[1]` 变成 `stack[0]`，`stack[2]` 变成 `stack[1]`。我们通过调用带反向迭代器的 `std::rotate` 来完成这件事。


#### 执行解引用指令

接着，我们处理解引用指令。按如下方式继续实现：

```cpp
        --snip--
        case DW_OP_deref: {
            auto addr = virt_addr{ stack.back() };
            stack.back() = proc.read_memory_as<std::uint64_t>(addr);
            break;
        }
        case DW_OP_deref_size: {
            auto addr = virt_addr{ stack.back() };
            auto size_to_read = cur.u8();
            auto mem = proc.read_memory(addr, size_to_read);
            std::uint64_t res = 0;
            std::copy(mem.data(), mem.data() + mem.size(),
                reinterpret_cast<std::byte*>(&res));
            stack.back() = res;
            break;
        }
        case DW_OP_xderef:
            sdb::error::send("DW_OP_xderef not supported");
        case DW_OP_xderef_size:
            sdb::error::send("DW_OP_xderef_size not supported");
```

`DW_OP_deref` 操作码把栈顶地址处所存的值压入栈。`DW_OP_deref_size` 取出栈顶地址处所存的值，读取由单个无符号 8 位操作数指定数量的字节，然后把该值零扩展（zero-extend）到 64 位并压入栈。

`DW_OP_xderef` 操作码是一种扩展解引用，它还要额外接受一个要操作的地址空间（address space）。这是给那些拥有多个地址空间的机器（比如 GPU）用的，在 x64 上用不到，所以我们不实现它。`DW_OP_xderef_size` 是一种同样带地址空间的扩展定长解引用。类似地，我们也不实现它。

栈上的地址都是虚拟地址。对于 `DW_OP_deref`，我们从栈中弹出顶部地址，并从该地址读取 64 位。对于 `DW_OP_deref_size`，我们读取由参数指定数量的字节，然后把它们拷贝进一个填满 0 位的 64 位整数中。我们对那两个不支持的操作码抛出异常。


#### 把特定实体压入栈

某些指令会把特定实体的地址压入栈：

```cpp
        --snip--
        case DW_OP_push_object_address:
            sdb::error::send("Unsupported opcode DW_OP_push_object_address");
        case DW_OP_form_tls_address:
            sdb::error::send("Unsupported opcode DW_OP_form_tls_address");
        case DW_OP_call_frame_cfa:
            stack.push_back(regs.cfa().addr());
            break;
```

这些「压入实体」的操作码里面有两条我们不会实现。`DW_OP_push_object_address` 操作码支持某些 Fortran 动态类型，我们不关心它。`DW_OP_form_tls_address` 操作码把栈顶的地址翻译成该地址所属目标文件的线程局部存储（TLS）块内的一个地址，实现它需要大量额外的代码。我们对这两条操作码抛出异常。

我们确实实现了 `DW_OP_call_frame_cfa`，它把当前栈帧的 CFA 压入 DWARF 表达式栈的栈顶。对于这条操作码，我们取出 CFA 地址并把它压入栈。


#### 执行算术、位与关系运算

大多数算术和位运算都遵循同一种模式：它们从栈中弹出顶部两个值，并把对它们执行位运算符所得的结果压回栈。栈顶的值成为右侧操作数，栈顶下面那个值成为左侧操作数。

我不会逐一描述这些操作码，因为它们相当直白。唯一稍微打破这种模式的是除法运算符 `DW_OP_div`，它把操作数解释成有符号整数：

```cpp
        --snip--
        case DW_OP_minus:
            binop(std::minus{});
            break;
        case DW_OP_mod:
            binop(std::modulus{});
            break;
        case DW_OP_mul:
            binop(std::multiplies{});
            break;
        case DW_OP_and:
            binop(std::bit_and{});
            break;
        case DW_OP_or:
            binop(std::bit_or{});
            break;
        case DW_OP_plus:
            binop(std::plus{});
            break;
        case DW_OP_shl:
            binop([](auto lhs, auto rhs) { return lhs << rhs; });
            break;
   ❶ case DW_OP_shr:
            binop([](auto lhs, auto rhs) { return lhs >> rhs; });
            break;
   ❷ case DW_OP_shra:
            binop([](auto lhs, auto rhs) {
                return static_cast<std::int64_t>(lhs) >> rhs; });
            break;
        case DW_OP_xor:
            binop(std::bit_xor{});
            break;
        case DW_OP_div: {
            auto rhs = static_cast<std::int64_t>(stack.back());
            stack.pop_back();
            auto lhs = static_cast<std::int64_t>(stack.back());
            stack.pop_back();
            stack.push_back(static_cast<std::uint64_t>(lhs / rhs));
            break;
        }
```

我们通过把 `<functional>` 头文件里的函数对象之一传给前面定义的 `binop` lambda，来实现这些操作码中的绝大多数。标准库里没有用于移位运算的函数对象，所以那几个我们用闭包来传。

`DW_OP_shr`（逻辑移位）❶ 和 `DW_OP_shra`（算术移位）❷ 的区别在于：逻辑移位用 0 来填补移出的位，而算术移位在移出的整数是负数时用 1 填补、是正数时用 0 填补。我们对前者用移位栈顶的无符号整数来实现，对后者则先把它解释成有符号整数。在 C++ 里对带符号整数做右移是实现定义（implementation-defined）的行为，而 x64 上的 GCC 把它定义为执行算术移位（大多数实现也都如此）。最后，我们实现除法的方式是：先把两个整数解释成有符号的，再相除，然后把结果压回。

有几个算术和位运算并不遵循我们刚才描述的模式。其中包括 `DW_OP_abs`，它把栈顶的值解释为有符号整数，并把它替换成其绝对值（如果有符号就去掉符号）；`DW_OP_neg`，它把栈顶的值解释为有符号整数，并把它替换成其相反数；`DW_OP_plus_uconst`，它接受一个 ULEB128 参数，并把它加到栈顶的值上；以及 `DW_OP_not`，它对栈顶的值执行按位取反。

继续实现，处理这些操作码：

```cpp
        --snip--
        case DW_OP_abs: {
            auto sval = static_cast<std::int64_t>(stack.back());
            sval = std::abs(sval);
            stack.back() = static_cast<std::uint64_t>(sval);
            break;
        }
        case DW_OP_neg: {
            auto neg = -static_cast<std::int64_t>(stack.back());
            stack.back() = static_cast<std::uint64_t>(neg);
            break;
        }
        case DW_OP_plus_uconst:
            stack.back() += cur.uleb128();
            break;
        case DW_OP_not:
            stack.back() = ~stack.back();
            break;
```

接下来是六个关系运算符，分别对应 `<`、`<=`、`>`、`>=`、`==` 和 `!=`：

```cpp
        --snip--
        case DW_OP_le:
            relop(std::less_equal{});
            break;
        case DW_OP_ge:
            relop(std::greater_equal{});
            break;
        case DW_OP_eq:
            relop(std::equal_to{});
            break;
        case DW_OP_lt:
            relop(std::less{});
            break;
        case DW_OP_gt:
            relop(std::greater{});
            break;
        case DW_OP_ne:
            relop(std::not_equal_to{});
            break;
```

我们用前面定义的 `relop` lambda 来实现这些操作码。


#### 执行控制流指令

接下来我们执行几个控制流指令。`DW_OP_skip` 表示一条无条件分支；它让游标向前或向后移动由有符号 2 字节操作数给定的量。另一方面，`DW_OP_bra` 表示一条条件分支；如果栈顶的值不为 0，它就让游标向前或向后移动由有符号 2 字节操作数给定的量。按如下方式实现这两条分支指令：

```cpp
        --snip--
        case DW_OP_skip:
            cur += cur.s16();
            break;
        case DW_OP_bra:
            if (stack.back() != 0) {
                cur += cur.s16();
            }
            stack.pop_back();
            break;
        case DW_OP_call2:
            sdb::error::send("Unsupported opcode DW_OP_call2");
        case DW_OP_call4:
            sdb::error::send("Unsupported opcode DW_OP_call4");
        case DW_OP_call_ref:
            sdb::error::send("Unsupported opcode DW_OP_call_ref");
```

注意，我们并不实现 `DW_OP_call[2/4/_ref]` 这几个表示函数调用的操作码。这些指令把执行权移交给由操作数所标识的 DIE 之 `DW_AT_location` 属性中的 DWARF 表达式，该操作数可以是 2 字节、4 字节，或者一个标识应当执行其位置的 DIE 的偏移量。

`DW_OP_call_ref` 的规范实际上按字面是无法实现的；连 GDB 都没有实现它，所以我们可以忽略它。另外两个版本极少被使用，而且会显著增加实现的负担，所以我们也忽略它们。LLDB 同样没有实现这些操作中的任何一个，因此我们这样做并不孤单。


#### 执行非地址型位置类型

某些指令可以指示出「地址之外」的变量位置类型。`DW_OP_regx` 指令带一个 ULEB128 操作数，编码一个 DWARF 寄存器编号。和你已经实现过的 `DW_OP_regN` 指令一样，它的功能取决于是否用在调用帧信息上下文中。如果是，这条指令就把指定寄存器的值压入栈（在这种情况下，变量位置是一个地址位置）。如果这个 DWARF 表达式不在调用帧信息上下文中，那么 `DW_OP_regx` 指令就表示变量存放在指定的寄存器里。

还有另外两种非地址型位置类型要处理：`DW_OP_implicit_value` 表示变量没有位置，但有一个已知的值，该值由一个 ULEB128 操作数给出数据长度、后面跟着数据本身来编码；而 `DW_OP_stack_value` 表示变量没有位置，但有一个已知的值存放在栈顶。

继续实现，处理这些操作码：

```cpp
        --snip--
        case DW_OP_regx:
            if (in_frame_info_) {
                auto reg_val = regs.read(
                    sdb::register_info_by_dwarf(cur.uleb128()));
                stack.push_back(
                    std::get<std::uint64_t>(reg_val));
            }
            else {
                most_recent_location = register_result{
                    cur.uleb128() };
            }
            break;

        case DW_OP_implicit_value: {
            auto length = cur.uleb128();
            most_recent_location = data_result{
                span<const std::byte>{cur.position(), length} };
            break;
        }
        case DW_OP_stack_value:
            result_is_address = false;
            break;
```

对于 `DW_OP_regx`，我们把一个带已解析寄存器编号的 `register_result` 保存为最近的位置。对于 `DW_OP_implicit_value`，我们则保存一个带已解析数据块的 `data_result`。对于 `DW_OP_stack_value`，我们只需记录「结果不是一个地址」；我们前面写过的 `get_current_location` 函数会处理余下的事情。

还要处理 `DW_OP_nop` 指令，它什么都不做：

```cpp
        --snip--
        case DW_OP_nop:
            break;
```

这条操作码的作用是：在那些需要把地址对齐到特定边界的平台上，用来做地址对齐。


#### 处理复合位置

最后，我们执行那两条用于定义复合位置的指令。`DW_OP_piece` 表示最近的位置存储了这个变量的一块数据，其操作数给出该分片的字节大小。`DW_OP_bit_piece` 表示最近的位置存储了这个变量的一块数据，但它的位置或大小并没有对齐到字节边界。一个 ULEB128 操作数给出该分片的 bit 大小，第二个 ULEB128 操作数给出数据实际存储处相对于该分片位置起始处的 bit 偏移。

我们按如下方式执行这些指令：

```cpp
        --snip--
        case DW_OP_piece: {
            auto byte_size = cur.uleb128();
            simple_location loc = get_current_location();
            pieces.push_back(pieces_result::piece{ loc, byte_size*8 });
            break;
        }
        case DW_OP_bit_piece: {
            auto bit_size = cur.uleb128();
            auto offset = cur.uleb128();
            simple_location loc = get_current_location();
            pieces.push_back(pieces_result::piece{ loc, bit_size, offset });
            break;
        }
        }
    }
```

对于 `DW_OP_piece`，我们解析字节大小，取得当前位置，并记录这个分片。分片类型用 bit 而不是字节来存储分片的大小，所以我们在保存之前把字节大小乘以 8。对于 `DW_OP_bit_piece`，我们解析 bit 大小与偏移，取得当前位置，并记录这个新分片。

处理完所有可能的操作码之后，我们需要返回结果。如果收集到任何分片描述，我们就应当返回一个保存了这些描述的 `pieces_result`。否则，我们只需返回由 `get_current_location` 计算出的单个结果：

```cpp
    --snip--
    if (!pieces.empty()) {
        return pieces_result{ pieces };
    }

    return get_current_location();
```

我们已经完成了简单位置描述的实现。接下来转到位置列表。


### 执行位置列表

DWARF 编码位置列表的方式，与你在第 12 章实现过的范围列表（range list）非常相似。它们都由一串条目（entry）组成。

每个条目要么是一个位置条目（location entry），要么是一个列表结束条目（end-of-list entry），要么是一个基址选择条目（base address selection entry）。

位置条目由两个 64 位无符号整数组成，它们编码该条目的起止范围，后面跟着一个 16 位无符号整数，给出紧随其后的表达式的长度，以及一份简单位置描述的数据。这些条目把起止范围值表达成相对当前基址的偏移量，并表示它们所适用的程序计数器值的非包含（noninclusive）范围。

和范围列表里一样，列表结束条目编码列表的结束，由两个值都是 0 的 64 位整数组成。每个基址选择条目由一个所有位都置为 1 的 64 位整数，以及一个表示后续位置条目之基址的 64 位整数组成。此位置列表所属 DIE 的 `DW_AT_low_pc` 属性给出了初始基址。

我们在 `sdb/include/libsdb/dwarf.hpp` 中，在 `sdb::dwarf_expression` 的定义之下，定义一个表示位置列表的类型：

```cpp
namespace sdb {
    class location_list {
    public:
        location_list(
            const dwarf& parent, const compile_unit& cu,
            span<const std::byte> expr_data, bool in_frame_info)
            : parent_(&parent)
            , cu_(&cu)
            , expr_data_(expr_data)
            , in_frame_info_(in_frame_info) {}

        dwarf_expression::result eval(
            const sdb::process& proc, const registers& regs) const;
    private:
        const dwarf* parent_;
        const compile_unit* cu_;
        span<const std::byte> expr_data_;
        bool in_frame_info_;
    };
}
```

这个接口和 `sdb::dwarf_expression` 的非常相似。区别是 `sdb::location_list` 还需要一个指向该列表所属编译单元的引用，这样我们才能读取它的 `DW_AT_low_pc` 属性来计算初始基址。

在 `sdb/src/dwarf.cpp` 中实现 `eval` 函数。它应当找出与给定寄存器集合中的程序计数器值相对应的那一份简单位置描述，并对该表达式求值：

```cpp
sdb::dwarf_expression::result
sdb::location_list::eval(
      const sdb::process& proc, const registers& regs) const {
    auto virt_pc = virt_addr{
        regs.read_by_id_as<std::uint64_t>(register_id::rip)
    };
    auto pc = virt_pc.to_file_addr(*parent_->elf_file());
    auto func = parent_->function_containing_address(pc);

    cursor cur({ expr_data_.begin(), expr_data_.end() }); ❶
    constexpr auto base_address_flag = ~static_cast<std::uint64_t>(0);
    auto base_address = cu_->root()[DW_AT_low_pc].as_address().addr();

    auto first = cur.u64();
    auto second = cur.u64();
    while (!(first == 0 and second == 0)) { ❷
        if (first == base_address_flag) { ❸
            base_address = second;
        }

        else { ❹
            auto length = cur.u16();
            if (pc.addr() >= base_address + first and ❺
                pc.addr() < base_address + second) {
                dwarf_expression expr(
                    *parent_, { cur.position(), cur.position() + length }, in_frame_info_);
                return expr.eval(proc, regs);
            }
            else { ❻
                cur += length;
            }
        }
        first = cur.u64();
        second = cur.u64();
    }

    return dwarf_expression::empty_result{};
}
```

首先，我们把程序计数器值计算成文件地址，并取出与当前正在执行的函数相对应的 DIE。我们为位置列表的数据初始化一个游标 ❶，创建一个保存基址标志（一个所有位都置为 1 的 64 位整数）的变量，并从根编译单元 DIE 中取出初始基址。接着，我们读取列表的第一个条目，并循环直到读到一个列表结束条目（两个元素都是 0 的那一个）❷。

如果条目的第一个元素是基址标志 ❸，那么该条目就是一个基址选择器，于是我们把基址更新为第二个元素中保存的值。否则，这个条目就是一个位置条目 ❹。这样一个条目以一个 2 字节无符号整数开头，它编码该条目的数据长度，所以我们解析它。

如果条目的范围包含当前的程序计数器值 ❺，我们就找到了要找的条目，于是我们用该条目的数据构造一个 `sdb::dwarf_expression`，对它求值并返回结果。我们传入 `in_frame_info_`，好让 DWARF 表达式对寄存器指令实现正确的行为。如果这个条目的范围不包含当前的程序计数器值 ❻，我们就跳过这段数据，读取下一个条目。最后，如果我们走到了列表末尾却没有找到与当前程序计数器匹配的条目，我们就返回一个空结果。

我们现在已经同时支持了简单位置描述和位置列表。接下来我们给 `sdb::attr` 添加一些辅助函数，通过 DIE 属性把这些暴露出去。


### 把属性暴露给用户

libsdb 的用户应当能够在某个 DIE 属性上调用 `as_expression`，把它内容取回为一个 `sdb::dwarf_expression`；以及调用 `as_location_list`，把它内容取回为一个位置列表。为了方便，他们还应当能够调用 `as_evaluated_location`，它应当判断给定属性代表的是简单位置描述还是位置列表，然后对内容求值。在 `sdb/include/libsdb/dwarf.hpp` 中，把这些函数的声明添加到 `sdb::attr`：

```cpp
namespace sdb {
    class attr {
    public:
        --snip--
        dwarf_expression as_expression(bool in_frame_info) const;
        location_list as_location_list(bool in_frame_info) const;
        dwarf_expression::result as_evaluated_location(
            const sdb::process& proc,
            const registers& regs,
            bool in_frame_info) const;

        --snip--
    };
}
```

前两个函数只需要一个参数来说明表达式是否处于调用帧信息上下文，因为 `sdb::attr` 已经跟踪了所有其他必要的数据。最后一个函数还需要一个进程和寄存器集合，以便传给表达式求值器。

在 `sdb/dwarf.cpp` 中实现这些函数，先从前面两个开始：

```cpp
sdb::dwarf_expression sdb::attr::as_expression(bool in_frame_info) const {
    cursor cur({ location_, cu_->data().end() });

    auto length = cur.uleb128();
    span<const std::byte> data{ cur.position(), length };
    return dwarf_expression{ *cu_->dwarf_info(), data, in_frame_info };
}

sdb::location_list sdb::attr::as_location_list(bool in_frame_info) const {
    auto section = cu_->dwarf_info()->elf_file()->get_section_contents(
        ".debug_loc");

    cursor cur({ location_, cu_->data().end() });
    auto offset = cur.u32();

    span<const std::byte> data(section.begin() + offset, section.end());
    return location_list{ *cu_->dwarf_info(), *cu_, data, in_frame_info };
}
```

`as_expression` 函数创建一个游标，解析单一位置表达式的长度，创建一个覆盖该表达式数据的 `span`，并返回一个代表该简单位置描述的 `sdb::dwarf_expression`。

DWARF 把位置列表编码为指向 `.debug_loc` 节的一个偏移量，所以 `as_location_list` 先定位那个节，解析属性中保存的 4 字节偏移，为数据计算一个 `span`，并返回一个代表该位置列表的 `sdb::location_list`。注意，在求值之前我们并不知道位置列表的长度，所以就直接用 `.debug_loc` 节的末尾作为数据结束的标记。这没关系，因为位置列表的列表结束条目会告诉我们何时停止解析条目。

现在我们已经定义了这两个函数，可以实现 `as_evaluated_location` 函数了：

```cpp
sdb::dwarf_expression::result
sdb::attr::as_evaluated_location(
      const sdb::process& proc,
      const registers& regs,
      bool in_frame_info) const {
    if (form_ == DW_FORM_exprloc) {
        auto expr = as_expression(in_frame_info);
        return expr.eval(proc, regs);
    }
    else if (form_ == DW_FORM_sec_offset) {
        auto loc_list = as_location_list(in_frame_info);
        return loc_list.eval(proc, regs);
    }
    else {
        error::send("Invalid location type");
    }
}
```

DWARF 用 `DW_FORM_exprloc` 这种形式编码简单位置描述，所以如果属性是这种形式，我们就调用 `as_expression` 并对其结果求值。位置列表则用的是 `DW_FORM_sec_offset` 形式；如果我们遇到它，就调用 `as_location_list`，然后对结果求值。如果属性的形式是别的什么，那就说明出错了，于是我们抛出异常。

在把我们新添的 DWARF 表达式支持用于读取一些变量之前，我们给栈回溯器添加对 DWARF 表达式的支持。


### 增强栈回溯器

我们在第 16 章第一次实现栈回溯时，跳过了 DWARF 表达式。回想一下，有两个寄存器恢复规则涉及 DWARF 表达式：`val_expression(E)` 和 `expression(E)`。在第一种情况 `val_expression(E)` 中，执行 DWARF 表达式 E 得到的是该寄存器的前一个值。在第二种情况 `expression(E)` 中，执行 DWARF 表达式 E 得到的是那个前一个值的地址。

还有一个 CFA 规则，同样命名为 `expression(E)`，也涉及 DWARF 表达式。该规则通过计算 DWARF 表达式 E 来算出 CFA。最后，DWARF 表达式可能出现在这三条 DWARF 调用帧信息指令中：

- `DW_CFA_expression` 带一个 ULEB128 操作数，表示正在定义规则的 DWARF 寄存器编号，以及一个额外的 `DW_FORM_block` 操作数，表示一个 DWARF 表达式 E，并把该寄存器的规则设为 `expression(E)`。在执行 E 之前，这条表达式会把 CFA 压入 DWARF 表达式栈。
- `DW_CFA_val_expression` 与 `DW_CFA_expression` 相同，但把寄存器的规则定义为 `val_expression(E)` 而不是 `expression(E)`。
- `DW_CFA_def_cfa_expression` 带一个 `DW_FORM_exprloc` 操作数，编码一个 DWARF 表达式 E，并把 CFA 规则设为 `expression(E)`。

我们给这些规则类型和指令添加支持。在 `sdb/src/dwarf.cpp` 中，为 `expression(E)` 和 `val_expression(E)` 添加新寄存器规则类型，并为 `expression(E)` 添加一个新的 CFA 规则类型：

```cpp
namespace {
    struct register_rule {
        --snip--
    };
    struct expr_rule {
        sdb::dwarf_expression expr;
    };
    struct val_expr_rule {
        sdb::dwarf_expression expr;
    };
    struct cfa_register_rule {
        --snip--
    };
    struct cfa_expr_rule {
        sdb::dwarf_expression expr;
    };
}
```

把 `unwind_context` 类型中当前的 `cfa_rule` 成员替换成一个覆盖两种可能规则类型的 `std::variant`，把那两个新的寄存器恢复规则类型加进规则（rule）类型别名，并修改 `rule_stack` 以对新类型使用 CFA 规则：

```cpp
namespace {
    struct unwind_context {
        --snip--
        using cfa_rule_type = std::variant<cfa_register_rule, cfa_expr_rule>;
        cfa_rule_type cfa_rule;
        using rule = std::variant<
            undefined_rule, same_rule, offset_rule,
            val_offset_rule, register_rule,
            expr_rule, val_expr_rule>;
        --snip--
        std::vector<std::pair<ruleset, cfa_rule_type>> rule_stack;
    };
}
```

我们还需要更新在 `execute_cfi_instruction` 中对 CFA 寄存器规则指令的现有处理，因为规则现在是一个 `std::variant` 而不是一个 `cfa_register_rule` 了：

```cpp
--snip--
case DW_CFA_def_cfa:
    ctx.cfa_rule = cfa_register_rule{
     ❶ static_cast<std::uint32_t>(cur.uleb128()),
        static_cast<std::uint32_t>(cur.uleb128())
    };
    break;
case DW_CFA_def_cfa_sf:
    ctx.cfa_rule = cfa_register_rule{
     ❷ static_cast<std::uint32_t>(cur.uleb128()),
        cur.sleb128() * cie.data_alignment_factor
    };
    break;
case DW_CFA_def_cfa_register:
    std::get<cfa_register_rule>(ctx.cfa_rule).reg = cur.uleb128();
    break;
case DW_CFA_def_cfa_offset:
    std::get<cfa_register_rule>(ctx.cfa_rule).offset = cur.uleb128();
    break;
case DW_CFA_def_cfa_offset_sf:
    std::get<cfa_register_rule>(ctx.cfa_rule).offset =
        cur.sleb128() * cie.data_alignment_factor;
    break;
--snip--
```

对于前两条指令，我们用一个内容和以前相同的新 `cfa_register_rule` 替换掉现有的 `cfa_rule` 成员。对于另外三条指令，我们假设当前的 CFA 规则是一个寄存器规则，于是用 `std::get` 取出 `cfa_register_rule` 对象，并把相关成员更新成和以前相同的值。这段代码片段里所有的 `static_cast` 都是用来消除编译器警告的。

对于那些担心 C++ 求值顺序的人（我们在单个表达式里从游标解析两个值 ❶ ❷），不必担心，因为在使用列表初始化（也就是这里用花括号的初始化形式）时，求值顺序是明确定义为从左到右的。

现在我们可以添加对 `DW_CFA_def_cfa_expression` 的支持了。把现有的代码（它只是抛出一个异常）替换成这样：

```cpp
--snip--
case DW_CFA_def_cfa_expression: {
    auto length = cur.uleb128();
    auto expr = sdb::dwarf_expression{
        elf, { cur.position(), cur.position() + length }, true };
    ctx.cfa_rule = cfa_expr_rule{ expr };
    break;
}
--snip--
```

我们读取 ULEB128 数据长度，用表达式的数据创建一个 `sdb::dwarf_expression`，并把一个以该表达式为内容的 `cfa_expr_rule` 存为当前的 CFA 规则。我们把最后一个实参传为 `true`，因为这个表达式处于调用帧信息上下文中。

同样替换对 `DW_CFA_expression` 和 `DW_CFA_val_expression` 指令的现有处理，如下：

```cpp
--snip--
case DW_CFA_expression: {
    auto reg = cur.uleb128();
    auto length = cur.uleb128();
    auto expr = sdb::dwarf_expression{
        elf, { cur.position(), cur.position() + length }, true };
    ctx.register_rules.emplace(reg, expr_rule{ expr });
    break;
}
case DW_CFA_val_expression: {
    auto reg = cur.uleb128();
    auto length = cur.uleb128();
    auto expr = sdb::dwarf_expression{
        elf, { cur.position(), cur.position() + length }, true };
    ctx.register_rules.emplace(reg, val_expr_rule{ expr });
    break;
}
--snip--
```

这些实现和我们用于 `DW_CFA_def_cfa_expression` 指令的非常相似。不过，我们还解析了 DWARF 寄存器编号操作数，并把它保存在所创建的寄存器规则里。

我们需要在 `execute_unwind_rules` 中处理两种可能的 CFA 规则。这应当解析出 CFA 的真实地址，更新旧寄存器集合的 CFA，然后像之前一样继续：

```cpp
namespace {
    sdb::registers execute_unwind_rules(
          unwind_context& ctx, sdb::registers& old_regs,
          const sdb::process& proc) {
        auto unwound_regs = old_regs;

        auto dwexp_addr_result = [&](const auto& res) {
            auto& loc = std::get<sdb::dwarf_expression::simple_location>(res);
            auto& addr_res = std::get<sdb::dwarf_expression::address_result>(loc);
            return sdb::virt_addr{ addr_res.address.addr() };
        };

        std::uint64_t cfa;
        if (auto reg_rule = std::get_if<cfa_register_rule>(&ctx.cfa_rule)) {
            auto reg_info = sdb::register_info_by_dwarf(reg_rule->reg);
            cfa = std::get<std::uint64_t>(old_regs.read(reg_info)) +
                 reg_rule->offset;
        }
        else if (auto expr = std::get_if<cfa_expr_rule>(&ctx.cfa_rule)) {
            auto res = expr->expr.eval(proc, old_regs);
            cfa = dwexp_addr_result(res).addr();
        }
        old_regs.set_cfa(sdb::virt_addr{ cfa });
        --snip--
    }
}
```

调用帧信息指令中的所有 DWARF 表达式结果都是单一地址结果，所以我们引入了一个 lambda 函数，用来方便地取出表达式计算出的地址。如果 CFA 规则是一个寄存器规则，我们就遵循和以前相同的步骤：我们读取规则的寄存器，把规则的偏移加到结果上，并把它存为 CFA。如果 CFA 规则是一个 DWARF 表达式规则，我们就对它求值，从结果中取出地址，并把它存为 CFA。在计算出 CFA 之后，我们像以前那样把它存进旧的寄存器集合。

在同一个函数里，我们还需要处理那两个新的寄存器恢复规则。添加代码来处理它们，放在处理 `val_offset` 规则的现有分支下面新开的分支里：

```cpp
    else if (auto val_offset = std::get_if<val_offset_rule>(&rule)) {
        --snip--
    }
    else if (auto expr = std::get_if<expr_rule>(&rule)) {
        auto res = expr->expr.eval(proc, old_regs, true);
        auto addr = dwexp_addr_result(res);
        auto value = proc.read_memory_as<std::uint64_t>(addr);
        unwound_regs.write(reg_info, { value }, false);
    }
    else if (auto val_expr = std::get_if<val_expr_rule>(&rule)) {
        auto res = val_expr->expr.eval(proc, old_regs, true);
        auto addr = dwexp_addr_result(res);
        unwound_regs.write(reg_info, { addr.addr() }, false);
    }
```

在每一种情况里，我们都对 DWARF 表达式求值，并取出计算出的地址。我们把最后一个实参传为 `true`，以便在求值之前把 CFA 压入栈。对于 `expression` 规则，我们读取该地址处的内存，并把它存为回溯得到的寄存器值。对于 `val_expression` 规则，我们把计算出的地址存为回溯得到的寄存器值。

至此，DWARF 表达式的实现就完成了！如果你以前从未实现过一门图灵完备语言的解释器，那么现在你终于可以说你实现过了。


### 读取全局变量

把带有正确类型信息的变量内容显示给用户，是一个更复杂的话题，我们大部分留到下一章再讲。不过在本节里，我们会添加一些非常基础的支持，用来读取全局整型变量，这样我们就能测试刚刚添加的功能了。


#### 读取 DWARF 表达式结果

我们先给 `sdb::target` 添加一个函数，它接受一个 DWARF 表达式结果，并返回组成存储在那里的变量的那些字节。在 `sdb/include/libsdb/target.hpp` 中声明这个函数：

```cpp
namespace sdb {
    class target {
    public:
        --snip--
        std::vector<std::byte> read_location_data(
            const dwarf_expression::result& loc, std::size_t size,
            std::optional<pid_t> otid = std::nullopt) const;
        --snip--
    };
}
```

这个函数接受定位数据的 DWARF 表达式结果、要读取的字节数，以及要在哪个线程上操作（因为我们可能得从某个特定线程的寄存器里读取）。

在 `sdb/src/target.cpp` 中实现它。这个实现相当复杂，尤其是复合位置的情况，所以我们一点一点来看。我们先按常规流程，通过检查 `otid` 参数来计算应当在哪个线程上操作，它可能有默认值 `std::nullopt`：

```cpp
std::vector<std::byte> sdb::target::read_location_data(
      const dwarf_expression::result& loc, std::size_t size,
      std::optional<pid_t> otid) const {
    auto tid = otid.value_or(process_->current_thread());
```

接下来，我们开始处理简单位置，先从寄存器位置开始。我们想把寄存器的内容拷贝进一个字节向量，但 `std::register::read` 返回的是一个 `std::variant`，它的大小和类型取决于正在读取的是哪个寄存器。我们可以用 `std::visit` 从这个 variant 中取出字节：

```cpp
--snip--
if (auto simple_loc = std::get_if<sdb::dwarf_expression::simple_location>(&loc)) {
    if (auto reg_loc = std::get_if<sdb::dwarf_expression::register_result>(simple_loc)) {
        auto reg_info = register_info_by_dwarf(reg_loc->reg_num);
        auto reg_value = threads_.at(tid).frames.current_frame().regs.read(reg_info);
        auto get_bytes = [](auto value) {
            std::vector<std::byte> bytes(sizeof(value));
            auto begin = reinterpret_cast<const std::byte*>(&value);
            std::copy(begin, begin + sizeof(value), bytes.data());
            return bytes;
        };
        return std::visit(get_bytes, reg_value);
    }
```

我们尝试从给定结果中取出一个简单位置。如果操作成功，我们再尝试取出一个寄存器结果，如果也成功，就执行拷贝。我们为结果对象中保存的 DWARF 寄存器编号取出寄存器信息，然后读取所请求线程中相关寄存器的值。接下来我们定义一个通用的 `get_bytes` lambda 函数，它把它参数里的内容作为字节向量返回。我们把它和寄存器值一起传给 `std::visit`。因为我们会用 variant 的内容来调用 `get_bytes` lambda，所以 `value` 参数在 variant 存的是 `std::uint64_t` 时就是 `std::uint64_t` 类型，存的是 `sdb::byte64` 时就是 `sdb::byte64` 类型，依此类推。

接下来，我们处理地址结果，它应当从结果所存地址处的内存中读取请求数量的字节：

```cpp
    --snip--
    else if (
        auto addr_res = std::get_if<sdb::dwarf_expression::address_result>(simple_loc)) {
        return process_->read_memory(addr_res->address, size);
    }
```

数据结果也同样相当直白。我们用数据 span 的起止迭代器构造返回值（一个 `std::vector<std::byte>`），这就把数据从 span 拷进了向量：

```cpp
    --snip--
    else if (auto data_res = std::get_if<sdb::dwarf_expression::data_result>(simple_loc)) {
        return { data_res->data.begin(), data_res->data.end() };
    }
```

字面量结果也类似。我们把指向所存值的指针重新解释成指向字节的指针，并把该值传给 `std::vector` 构造函数，以便把字节拷进返回值：

```cpp
    --snip--
    else if (auto literal_res =
          std::get_if<sdb::dwarf_expression::literal_result>(simple_loc)) {
        auto begin = reinterpret_cast<const std::byte*>(&literal_res->value);
        return { begin, begin + size };
    }
}
```

最后，我们需要处理复合结果。这比前面几种情况要棘手得多，因为分片不一定对齐到字节边界。我们先实现简单的情况，也就是数据对齐在字节边界上的情况：

```cpp
    --snip--
    else if (auto pieces_res = std::get_if<sdb::dwarf_expression::pieces_result>(&loc)) {
        std::vector<std::byte> data(size);
        std::size_t offset = 0;
        for (auto& piece : pieces_res->pieces) {
            auto byte_size = (piece.bit_size + 7) / 8;
            auto piece_data = read_location_data(piece.location, byte_size, otid);
            if (offset % 8 == 0 and piece.offset == 0 and piece.bit_size % 8 == 0) {
                std::copy(piece_data.begin(), piece_data.end(), data.begin() + offset / 8);
                offset += piece.bit_size;
            }
```

我们尝试取出 `pieces_result` 对象。如果成功，我们就初始化返回向量，并创建一个变量来保存应当把新数据写入这个向量的当前 bit 偏移。我们遍历结果中的所有分片，通过递归调用 `read_location_data` 来读取当前分片所在位置的数据。

我们传入这个函数应当读取的字节数，这个数量我们通过把分片的 bit 大小加上 7 再除以 8 来计算。我们之所以必须这样做，是因为如果 bit 大小不能被 8 整除，整数除法会截掉余数，但我们想要的是向上取整到最近的字节。

如果当前的 bit 偏移和分片的 bit 大小都对齐到字节，并且分片的 bit 偏移为 0，那么我们就处于简单情况，可以把这些字节拷进数据向量。

现在我们要处理更复杂的情况，也就是我们需要处理拷贝没有对齐到字节边界的数据。这个算法需要能处理任意大小的数据，从可能未对齐到字节的源位置，拷贝到另一个可能也未对齐到字节的目标位置。我们假装有一个名为 `memcpy_bits` 的函数来完成这项工作，它的签名如下：

```cpp
void memcpy_bits(std::uint8_t* dest, std::uint32_t dest_bit,
    const std::uint8_t* src, std::uint32_t src_bit,
    std::uint32_t n_bits);
```

我们就用这个函数来执行数据拷贝：

```cpp
    --snip--
            else {
                auto dest = reinterpret_cast<std::uint8_t*>(data.data());
                auto src = reinterpret_cast<const std::uint8_t*>(piece_data.data());
                memcpy_bits(dest, 0, src, piece.offset, piece.bit_size);
            }
        }

        return data;
    }
    sdb::error::send("Invalid location type");
}
```

我们把目标指针和源指针转换成正确的类型。我们用这些指针调用 `memcpy_bits`，传入 0 作为应当把数据拷贝进去的目标数据的 bit 偏移，`piece.offset` 作为我们应当开始拷贝的源数据的 bit 偏移，以及 `piece.bit_size` 作为要拷贝的 bit 数量。结尾的 `error::send` 主要是为了消除编译器警告，但如果将来某个 DWARF 版本中添加了别的位置类型，它也许能派上用场。

我们在 `sdb/include/bit.hpp` 中实现 `memcpy_bits`：

```cpp
namespace sdb {
    inline void memcpy_bits(std::uint8_t* dest, std::uint32_t dest_bit,
          const std::uint8_t* src, std::uint32_t src_bit,
          std::uint32_t n_bits) {
        for (; n_bits; --n_bits, ++src_bit, ++dest_bit) {
            std::uint8_t dest_mask = 1 << (dest_bit % 8);
            dest[dest_bit / 8] &= ~dest_mask;
            auto src_mask = 1 << (src_bit % 8);
            auto corresponding_src_bit_set = src[src_bit / 8] & src_mask;
            if (corresponding_src_bit_set) {
                dest[dest_bit / 8] |= dest_mask;
            }
        }
    }
}
```

我们一次拷贝一个 bit 的数据。对于每个 bit，我们先清除目标数据中的那个 bit。然后我们检查源数据中对应的那个 bit 是否被置位，如果是，就把目标数据中相关的那个 bit 置位。我们本可以用更高效的方式来实现这个函数，但这种方式要简单得多，而且我们不认为拷贝 DWARF 表达式分片结果会是一个很常见的操作。


#### 索引全局变量

目前，`sdb::dwarf` 让我们能够查找在该 DWARF 文件中以 DIE 定义的函数。我们对这些函数做了索引，这样就不必每次查找函数时都遍历整个 DIE 树。我们把这个索引扩展一下，让它也包含全局变量。

给 `sdb::dwarf` 添加一个全局变量索引，放在 `sdb/include/libsdb/dwarf.hpp`。同时给 `index_die` 添加一个 `in_function` 参数，用来跟踪当前正在被索引的 DIE 是否嵌套在某个函数内部，从而不是全局变量：

```cpp
namespace sdb {
    class dwarf {
        --snip--
    private:
        --snip--
        void index_die(const die& current, bool in_function = false) const;
        --snip--
        mutable std::unordered_multimap<std::string, index_entry>
        global_variable_index_;
    };
}
```

我们给 `in_function` 参数一个默认实参 `false`，以尽量减小对现有调用所需做的改动。在 `sdb/src/dwarf.cpp` 中更新 `index_die` 的实现，让它也把条目添加进全局变量索引：

```cpp
void sdb::dwarf::index_die(const die& current, bool in_function) const {
    --snip--
    if (has_range and is_function) {
        --snip--
    }

    auto has_location = current.contains(DW_AT_location);
    auto is_variable = current.abbrev_entry()->tag == DW_TAG_variable;
    if (has_location and is_variable and !in_function) {
        if (auto name = current.name()) {
            index_entry entry{ current.cu(), current.position() };
            global_variable_index_.emplace(*name, entry);
        }
    }

    if (is_function) in_function = true;
    for (auto child : current.children()) {
        index_die(child, in_function);
    }
}
```

如果某个 DIE 同时拥有 `DW_AT_location` 属性和 `DW_TAG_variable` 标签，并且没有嵌套在某个函数 DIE 内部，那么这个 DIE 就属于一个我们能定位的全局变量。这种情况下，我们尝试取出它的名字。如果成功，我们就为那个全局变量创建一个新的索引条目并加进索引。处理完变量之后，如果当前 DIE 属于一个函数，我们就更新 `in_function`。然后我们对所有子 DIE 做索引，传入新的 `in_function` 值，这样任何嵌套在函数 DIE 内部的变量 DIE 都不会被加进索引。

我们给 `sdb::dwarf` 添加一个 `find_global_variable` 函数，用于查询这个索引。在 `sdb/include/libsdb/dwarf.hpp` 中声明这个函数：

```cpp
namespace sdb {
    class dwarf {
    public:
        --snip--
        std::optional<die> find_global_variable(std::string name) const;
        --snip--
    };
}
```

在 `sdb/src/dwarf.cpp` 中实现它。目前它只会去查看全局变量索引：

```cpp
std::optional<sdb::die> sdb::dwarf::find_global_variable(std::string name) const {
    index();
    auto it = global_variable_index_.find(name);
    if (it != global_variable_index_.end()) {
        cursor cur({ it->second.pos, it->second.cu->data().end() });
        return parse_die(*it->second.cu, cur);
    }
    return std::nullopt;
}
```

首先，我们调用 `index` 以确保索引已就绪（回想一下，`index` 函数保证这个检查只发生一次）。然后我们在全局变量索引中搜索具有该名字的变量。如果没找到，我们就返回 `std::nullopt`。如果找到了，我们就解析从索引中保存的位置开始的 DIE 并返回它。注意，为了简单起见，我们并不处理命名空间，那主要就是字符串处理，并不十分有趣。不过，欢迎你自己去实现这个功能。


#### 加入变量查找接口

我们给命令行驱动程序添加一个非常简单的变量读取接口。在 `sdb/tools/sdb.cpp` 的 `handle_command` 中，添加一个新的 `variable` 命令：

```cpp
namespace {
    void handle_command(
          std::unique_ptr<sdb::target>& target,
          std::string_view line) {
        --snip--
        else if (is_prefix(command, "variable")) {
            handle_variable_command(*target, args);
        }
        --snip--
    }
}
```

目前，我们实现一个基础的 `handle_variable_command` 版本，你会在下一章扩展它。我们将支持单个子命令 `read <变量名>`，它把具有给定名字的变量作为一个 64 位整数读取并打印出来：

```cpp
namespace {
    void handle_variable_command(
          sdb::target& target, const std::vector<std::string>& args) {
        if (args.size() < 3) {
            print_help({ "help", "variable" });
            return;
        }

        if (is_prefix(args[1], "read")) {
            auto die = target.get_main_elf().get_dwarf().find_global_variable(args[2]);
            auto loc = die.value()[DW_AT_location].as_evaluated_location(
                target.get_process(), target.get_stack().current_frame().regs, false);
            auto value = target.read_location_data(loc, 8);
            std::uint64_t res = 0;
            std::copy(value.begin(), value.end(), reinterpret_cast<std::byte*>(&res));
            std::cout << "Value: " << res << '\n';
        }
    }
}
```

如果用户没有提供足够的参数，我们就打印一条帮助信息。否则，我们尝试读取具有给定名字的变量。我们定位它的 DIE，对它的位置求值，读取值，把结果拷贝进一个 64 位整数，然后打印这个值。这段代码相当脆弱，因为我们假设变量是一个 64 位整数，但它用于一些初步测试应该够了。

把这条新命令补充进帮助信息：

```cpp
namespace {
    void print_help(const std::vector<std::string>& args) {
        if (args.size() == 1) {
            std::cerr << R"(Available commands:
            --snip--
            variable     - Commands for operating on variables
            --snip--
        )";
        }
        else if (is_prefix(args[1], "variable")) {
            std::cerr << R"(Available commands:
            read <variable>
        )";
        }
        --snip--
    }
}
```

现在我们可以转到测试了。


### 测试

为了测试这个新加的变量读取功能，我们在 `sdb/test/targets/global_variable.cpp` 创建一个新测试目标，内容如下：

```cpp
#include <cstdint>

std::uint64_t g_int = 0;

int main() {
    g_int = 1;
    g_int = 42;
}
```

我们创建了一个名为 `g_int` 的全局变量，我们把它初始化为 0，并在 `main` 函数体内赋值两次。在 `sdb/test/targets/CMakeLists.txt` 中把这个目标加进去：

```cmake
--snip--
add_test_cpp_target(global_variable)
--snip--
```

构建测试，并手动确保读取变量能够工作。在 `main` 上设置一个断点，让程序继续运行，然后单步执行，在每一步打印 `g_int` 的值。它应当依次打印 0、1，然后是 42：

```text
$ tools/sdb test/targets/global_variable
Launched process with PID 1280
sdb> break set main
sdb> c
Thread 1280 stopped with signal TRAP at 0x555555555131,
global_variable.cpp:5 (global_variable`main) (breakpoint 1)
  2 std::uint64_t g_int = 0;
  4 int main() {
> 5      g_int = 1;
  6      g_int = 42;
  7 }
sdb> var read g_int
Value: 0
sdb> next
Thread 1280 stopped with signal TRAP at 0x55555555513b,
global_variable.cpp:6 (global_variable`main) (single step)
  4 int main() {
  5     g_int = 1;
> 6       g_int = 42;
  7 }
sdb> var read g_int
Value: 1
sdb> next
Thread 1280 stopped with signal TRAP at 0x555555555145,
global_variable.cpp:7 (global_variable`main) (single step)
  4 int main() {
  5     g_int = 1;
  6     g_int = 42;
> 7 }
sdb> var read g_int
Value: 42
```

我们把这套流程翻译成一个自动化测试：

```cpp
TEST_CASE("Can read global integer variable", "[variable]") {
    auto target = target::launch("targets/global_variable");
    auto& proc = target->get_process();

    target->create_function_breakpoint("main").enable();
    proc.resume();
    proc.wait_on_signal();

    auto var_die = target->get_main_elf().get_dwarf().find_global_variable("g_int");
    auto var_loc = var_die.value()[DW_AT_location]
        .as_evaluated_location(proc, proc.get_registers(), false);
    auto res = target->read_location_data(var_loc, 8);
    auto val = from_bytes<std::uint64_t>(res.data());

    REQUIRE(val == 0);

    target->step_over();
    res = target->read_location_data(var_loc, 8);
    val = from_bytes<std::uint64_t>(res.data());

    REQUIRE(val == 1);

    target->step_over();
    res = target->read_location_data(var_loc, 8);
    val = from_bytes<std::uint64_t>(res.data());

    REQUIRE(val == 42);
}
```

我们启动 `global_variable`，在 `main` 上设置一个断点，然后让进程继续运行。当进程命中断点时，我们查找 `g_int` 变量的 DIE，读取它的位置属性，取出其中的数据，并把它转换成一个 `std::uint64_t`。我们要求它的值为 0，然后我们单步，重新读取变量，要求它为 1，再单步，重新读取，并要求它为 42。我们不需要重新对位置 DWARF 表达式求值，因为它是一个全局变量，所以它的位置不会依赖于程序计数器或寄存器。

最后，我们再添加一个针对更复杂 DWARF 表达式的测试：

```cpp
TEST_CASE("DWARF expressions work", "[dwarf]") {
    std::vector<std::uint8_t> piece_data = {
        DW_OP_reg16, DW_OP_piece, 4, DW_OP_piece, 8, DW_OP_const4u,
        0xff, 0xff, 0xff, 0xff, DW_OP_bit_piece, 5, 12
    };

    auto target = target::launch("targets/step");
    auto& proc = target->get_process();

    sdb::span<const std::byte> data {
        reinterpret_cast<std::byte*>(piece_data.data()), piece_data.size() };
    auto expr = sdb::dwarf_expression(target->get_main_elf().get_dwarf(), data, false);
    auto res = expr.eval(proc, proc.get_registers());

    auto& pieces = std::get<sdb::dwarf_expression::pieces_result>(res).pieces;
    REQUIRE(pieces.size() == 3);
    REQUIRE(pieces[0].bit_size == 4 * 8);
    REQUIRE(pieces[1].bit_size == 8 * 8);
    REQUIRE(pieces[2].bit_size == 5);
    REQUIRE(std::get<dwarf_expression::register_result>(pieces[0].location).reg_num == 16);
    REQUIRE(std::get_if<dwarf_expression::empty_result>(&pieces[1].location) != nullptr);
    REQUIRE(std::get<dwarf_expression::address_result>(pieces[2].location)
        .address.addr() == 0xffffffff);
    REQUIRE(pieces[0].offset == 0);
    REQUIRE(pieces[1].offset == 0);
    REQUIRE(pieces[2].offset == 12);
}
```

我们手动创建了一个由三个分片组成的 DWARF 表达式。第一个分片长 4 字节，位于寄存器 16 中。第二个分片长 8 字节，没有位置。第三个分片长 12 bit，起始于地址 `0xffffffff` 处内存内部一个 5 bit 的偏移。我们创建了一个哑目标（dummy target），因为我们的解析器需要一个；然后用我们创建的数据构造一个 `sdb::dwarf_expression` 并对它求值。我们对结果发出一系列要求：应当有三个分片，且大小、内容和偏移与我们指定的相符。这些测试应当都能通过。


### 小结

在本章里，你实现了一个 DWARF 表达式的解释器，并为你的调试器添加了对读取全局变量的基础支持。你学习了 DWARF 表达式的分类、栈式虚拟机（stack machine）是如何编码的，以及调用帧信息是如何使用 DWARF 表达式的。你还在现有的栈回溯器中添加了对 DWARF 表达式的支持。

在下一章里，你将给你的 DWARF 解析器添加类型信息解析，并用这个解析器去读取、写入和可视化更复杂的变量。


### 自测题

1. DWARF 表达式可以编码哪些不同类型的位置描述？
2. 位置列表与哪一种其他 DWARF 实体拥有几乎完全相同的编码？
3. 哪一条 DWARF 表达式指令允许从栈的任意位置复制数据？
4. 哪一条 DWARF 表达式指令按规范是无法实现的？

（答案见附录）


### 附表：DWARF 表达式操作码语义一览

下表汇总了本章实现（或显式跳过）的 DWARF 表达式操作码及其语义。操作码名一律保留原文。

| 操作码 | 语义说明 |
|---|---|
| `DW_OP_reg0` … `DW_OP_reg31` | 指定变量所在的寄存器（DWARF ID 0–31）；在调用帧信息上下文中改为把该寄存器的值压栈。 |
| `DW_OP_regx` | 同上，但寄存器编号由 ULEB128 操作数给出。 |
| `DW_OP_lit0` … `DW_OP_lit31` | 把编号 0–31 直接压入栈。 |
| `DW_OP_breg0` … `DW_OP_breg31` | 把指定寄存器的值加上一个 SLEB128 偏移后压栈。 |
| `DW_OP_bregx` | 同 `DW_OP_bregN`，但寄存器编号由 ULEB128 给出。 |
| `DW_OP_fbreg` | 把帧基址（当前函数的 `DW_AT_frame_base` 求值结果）加上一个 SLEB128 偏移后压栈。 |
| `DW_OP_addr` | 把单个 64 位文件地址压栈。 |
| `DW_OP_const1u` / `const1s` | 压入 1 字节无符号 / 有符号立即数。 |
| `DW_OP_const2u` / `const2s` | 压入 2 字节无符号 / 有符号立即数。 |
| `DW_OP_const4u` / `const4s` | 压入 4 字节无符号 / 有符号立即数。 |
| `DW_OP_const8u` / `const8s` | 压入 8 字节无符号 / 有符号立即数。 |
| `DW_OP_constu` | 压入 ULEB128 无符号整数。 |
| `DW_OP_consts` | 压入 SLEB128 有符号整数。 |
| `DW_OP_dup` | 复制栈顶的值。 |
| `DW_OP_drop` | 弹出并丢弃栈顶的值。 |
| `DW_OP_pick` | 把距栈顶 N（u8 操作数）处的值压栈。 |
| `DW_OP_over` | 复制栈顶下面那个值。 |
| `DW_OP_swap` | 交换栈顶的两个值。 |
| `DW_OP_rot` | 旋转栈顶三个值。 |
| `DW_OP_deref` | 弹出栈顶地址，读取该地址处的 64 位值并压栈。 |
| `DW_OP_deref_size` | 弹出栈顶地址，读取由 u8 操作数指定字节数的值（零扩展至 64 位）并压栈。 |
| `DW_OP_xderef` / `DW_OP_xderef_size` | 带地址空间的扩展解引用（x64 不支持）。 |
| `DW_OP_push_object_address` | 压入对象地址（Fortran 动态类型用，不支持）。 |
| `DW_OP_form_tls_address` | 把栈顶地址翻译成 TLS 地址（不支持）。 |
| `DW_OP_call_frame_cfa` | 把当前栈帧的 CFA 压栈。 |
| `DW_OP_plus` / `minus` / `mul` / `mod` | 弹出栈顶两值，做加法 / 减法 / 乘法 / 取模并压栈。 |
| `DW_OP_and` / `or` / `xor` | 弹出栈顶两值，做按位与 / 或 / 异或并压栈。 |
| `DW_OP_shl` | 逻辑左移（对无符号整数）。 |
| `DW_OP_shr` | 逻辑右移（移出位补 0）。 |
| `DW_OP_shra` | 算术右移（负数补 1，正数补 0）。 |
| `DW_OP_div` | 弹出栈顶两值，按有符号整数相除并压栈。 |
| `DW_OP_abs` | 把栈顶值替换为它的绝对值（有符号解释）。 |
| `DW_OP_neg` | 把栈顶值替换为它的相反数（有符号解释）。 |
| `DW_OP_plus_uconst` | 把栈顶值加上一个 ULEB128 常量。 |
| `DW_OP_not` | 对栈顶值做按位取反。 |
| `DW_OP_le` / `ge` / `eq` / `lt` / `gt` / `ne` | 关系运算，弹出栈顶两值（有符号解释），结果为 1 或 0 压栈。 |
| `DW_OP_skip` | 无条件分支，游标按有符号 2 字节偏移移动。 |
| `DW_OP_bra` | 条件分支，若栈顶非 0 则按有符号 2 字节偏移移动，随后弹出栈顶。 |
| `DW_OP_call2` / `call4` / `call_ref` | 子表达式调用（本章不支持）。 |
| `DW_OP_implicit_value` | 变量无位置但有已知值，值由 ULEB128 长度加数据块给出。 |
| `DW_OP_stack_value` | 栈顶的值即变量的值（而非地址）。 |
| `DW_OP_nop` | 空操作（地址对齐用）。 |
| `DW_OP_piece` | 结束一个分片，操作数为该分片的字节大小。 |
| `DW_OP_bit_piece` | 结束一个分片，操作数为该分片的 bit 大小与 bit 偏移。 |



<div class="pagebreak"></div>


## 第 20 章　变量与类型

> 本章对应原书第 591–628 页。

> 变化降临，无论我们是否情愿。

程序员在调试程序时最常做的一件事，就是打印出变量的值，借此观察程序执行过程中数据是如何变化的。既然调试器现在已经支持 DWARF 表达式了，你就能在本章实现变量打印功能。

目前，调试器只能打印 64 位无符号整型的全局变量。通过对 DWARF 中存储的类型信息进行解析，你将把这种支持扩展到几乎任何类型的全局变量和局部变量。你将支持对复杂类型进行可视化，并支持可视化子对象和数组元素，例如 `cats[1].name`。

我不会逐步讲解如何实现「向变量写入值」的功能。这个过程与读取变量非常相似，只不过方向相反，但实现它会额外增加许多页代码。我也不会讲解如何从线程局部存储（thread-local storage）读取，不过我会在第 22 章大致说明线程局部存储的工作原理。


### 类型 DIE

DWARF 用 DIE 来表达类型，不同的 DIE 标签（tag）适用于不同类型的类别：

- `DW_TAG_base_type`　用于语言内建的类型，如 `int`、`float` 和 `char`
- `DW_TAG_unspecified_type`　在 DWARF 规范里定义得相当模糊，但在 C++ 中用于 `auto`、`decltype(auto)` 以及 `decltype(nullptr)` 这类不指名具体类型的「类型」
- `DW_TAG_const_type`　一个 const 限定类型
- `DW_TAG_pointer_type`　一个指针类型
- `DW_TAG_ptr_to_member_type`　C++ 的指向成员的指针（pointer-to-member）类型，本节稍后会详细解释
- `DW_TAG_reference_type`　一个左值引用类型（T&）
- `DW_TAG_rvalue_reference_type`　一个右值引用类型（T&&）
- `DW_TAG_volatile_type`　一个 volatile 限定类型
- `DW_TAG_typedef`　一个 typedef 或类型别名（例如 `using T = int;`）
- `DW_TAG_array_type`　一个可能是多维的数组类型
- `DW_TAG_class_type`　用 `class` 关键字定义的类
- `DW_TAG_structure_type`　用 `struct` 关键字定义的结构体
- `DW_TAG_union_type`　一个联合体类型
- DWARF 还用若干其他标签表示特定语言，但这些和 C++ 无关。

类型 DIE 通常通过它们的 `DW_AT_type` 属性互相引用。例如，DWARF 信息可以用下面这组 DIE 来表示 C++ 声明 `const int* const i;`：

```text
<0x0000002e>    DW_TAG_variable
                                    DW_AT_name                     i
                                    DW_AT_type                     <0x00000042>
<0x00000042>    DW_TAG_const_type
                                    DW_AT_type                     <0x00000047>
<0x00000047>    DW_TAG_pointer_type
                                    DW_AT_byte_size                0x00000008
                                    DW_AT_type                     <0x0000004d>
<0x0000004d>    DW_TAG_const_type
                                    DW_AT_type                     <0x00000053>
<0x00000053>    DW_TAG_base_type
                                    DW_AT_byte_size                0x00000004
                                    DW_AT_encoding                 DW_ATE_signed
                                    DW_AT_name                     int
```

变量 `i` 的 DIE 指向位于 `0x42` 处的 DIE，也就是第一个 `DW_TAG_const_type` DIE。它又引用指针类型的 DIE，指针类型的 DIE 再引用第二个 `DW_TAG_const_type` DIE，最终引用到 int 基础类型 DIE。


#### 基础类型

基础类型有一个名字、一个大小（编码为 `DW_AT_byte_size` 或 `DW_AT_bit_size` 属性），以及一个编码（encoding）。这些 DIE 使用如下几种编码：

- `DW_ATE_boolean`　布尔类型
- `DW_ATE_float`　浮点类型（包括 `double` 和 `long float`）
- `DW_ATE_signed`　有符号整数类型
- `DW_ATE_signed_char`　有符号字符类型；在 x64 上，它包括 `char` 和 `signed char`，尽管它们是不同的类型
- `DW_ATE_unsigned`　无符号整数类型
- `DW_ATE_unsigned_char`　无符号字符类型
- `DW_ATE_UTF`　一个 Unicode 字符类型；在 C++17 中，它用于 `char16_t` 和 `char32_t` 类型

举个具体的例子，看看前面展示的 DWARF 信息中描述 `int` 类型的 DIE。和 DIE 标签一样，DWARF 还有其他几种基础类型编码在 C++ 中不会被用到。


#### 数组类型

数组 DIE 有一个 `DW_AT_type` 属性，给出数组元素的类型，还有类型为 `DW_TAG_subrange_type` 的子 DIE，用于指定数组每一维的边界。第一个子 DIE 指定第一维的边界，第二个子 DIE 指定第二维的边界，依此类推。这些子 DIE 带有 `DW_AT_upper_bound` 属性，给出该维最大的有效下标（换句话说，就是该维大小减一）。例如，声明 `int my_ints[3][5];` 会生成如下一棵 DIE 子树：

```text
DW_TAG_array_type
    DW_AT_type        (0x0000004b "int")

    DW_TAG_subrange_type
        DW_AT_type    (0x00000044 "long unsigned int")
        DW_AT_upper_bound     (0x02)

    DW_TAG_subrange_type
        DW_AT_type    (0x00000044 "long unsigned int")
        DW_AT_upper_bound     (0x04)
```

元素的类型是 `int`，所以数组类型的 `DW_AT_type` 属性指向 int 基础类型的 DIE。该 DIE 有两个子 DIE，给出数组两维的上界。C++ 中的数组下标类型为 `std::size_t`，在 x64 上就是 `long unsigned int`，所以子范围 DIE 的 `DW_AT_type` 属性指向 `long unsigned int` 类型的 DIE。


#### 类与联合体类型

DWARF 用 `DW_TAG_member` 子 DIE 来描述类类型和联合体类型的成员。这些 DIE 通常带有一个 `DW_AT_name` 属性（保存成员的名字）、一个 `DW_AT_type` 属性（引用该成员的类型 DIE），以及一个 `DW_AT_data_member_location` 属性（给出该成员在外层对象中的字节偏移）。例如，考虑如下类型定义：

```cpp
struct cat {
    const char* name;
    int age;
};
```

这个类型的类型 DIE 看起来像这样：

```text
DW_TAG_structure_type
    DW_AT_name      ("cat")
    DW_AT_byte_size (0x10)

    DW_TAG_member
        DW_AT_name    ("name")
        DW_AT_type    (0x00000072 "const char *")
        DW_AT_data_member_location    (0x00)
    DW_TAG_member
        DW_AT_name    ("age")
        DW_AT_type    (0x00000043 "int")
        DW_AT_data_member_location    (0x08)
```

`name` 成员是这个对象的第一个成员，因此位于字节偏移 0 处。`name` 成员大小为 8 字节，因此 `age` 成员从偏移 8 开始。`DW_AT_data_member_location` 属性已经把对象内部的任何填充都考虑在内，所以引用这个属性总是比简单地把前面各成员的大小加起来更准确。

位域（bitfield）因为一些历史原因要稍微复杂一些。位域是 C++ 的一个特性，它允许整型占用不在字节边界上对齐的若干比特。它们通常用于把数据打包得非常紧凑，以提升缓存性能，或者用来对接那些要求把数据打包在一起的硬件。考虑对前面展示的类型做的如下修改：

```cpp
#include <cstdint>

struct cat {
    const char* name;
    std::uint8_t age : 5;
    std::uint8_t color : 3;
};
```

这里，`age` 和 `color` 成员分别占用 5 位和 3 位。DWARF 信息有两种方式可以编码这个事实，其中一种在 DWARF 4 中已被弃用，尽管编译器有时仍会输出它。

被弃用的存储方式是使用 `DW_AT_bit_offset` 属性。下面是一个精简后的例子：

```text
DW_TAG_structure_type
  DW_AT_name                  cat
  DW_AT_byte_size             0x00000010
  DW_TAG_member
    DW_AT_name                  name
    DW_AT_data_member_location 0
  DW_TAG_member
    DW_AT_name                  age
    DW_AT_byte_size             0x00000001
    DW_AT_bit_size              0x00000005
    DW_AT_bit_offset            0x00000003
    DW_AT_data_member_location 8
  DW_TAG_member
    DW_AT_name                  color
    DW_AT_byte_size             0x00000001
    DW_AT_bit_size              0x00000003
    DW_AT_bit_offset            0x00000000
    DW_AT_data_member_location 8
```

`DW_AT_bit_offset` 属性存储的是：对齐后的存储空间（其大小由 `DW_AT_byte_size` 属性给出）的最高有效位，与该数据最高有效位之间的距离（以比特为单位）。这对小端序（little-endian）机器来说很别扭，因为该属性表达的是「从存储末尾到数据末尾」的距离，你需要做额外的计算才能找到数据的起始位置。

描述位域的推荐方式是使用 `DW_AT_data_bit_offset` 属性：

```text
DW_TAG_structure_type
  DW_AT_name                   cat
  DW_AT_byte_size              0x00000010
  DW_TAG_member
    DW_AT_name                   name
    DW_AT_data_member_location   0
  DW_TAG_member
    DW_AT_name                   age
    DW_AT_bit_size               0x00000005
    DW_AT_data_bit_offset        64
  DW_TAG_member
    DW_AT_name                   color
    DW_AT_bit_size               0x00000003
    DW_AT_data_bit_offset        69
```

`DW_AT_data_bit_offset` 属性存储的是：从外层类型起点到数据起点之间的距离（以比特为单位）。这两种编码位域的方式我们都要处理。


#### 成员指针类型

成员指针（member pointer）是 C++ 中一个不常用的特性，它让你可以间接引用某个类型的成员数据或成员函数。为了演示它是如何工作的（也为后面测试准备一个程序），请在 `sdb/test/targets/member_pointer.cpp` 创建如下内容的文件：

```cpp
#include <iostream>

struct cat {
    const char* name;
    void meow() const { std::cout << "meow\n"; }
};
int main() {
    const char* (cat::*data_ptr) = &cat::name;
    void (cat::*func_ptr)() const = &cat::meow;

     cat marshmallow{ "Marshmallow" };

     auto name = marshmallow.*data_ptr;
     (marshmallow.*func_ptr)();
}
```

我们定义了一个 `cat` 类型，它有一个 `name` 数据成员和一个 `meow` 成员函数。在 `main` 开头，我们定义了一个名为 `data_ptr` 的成员指针，它可以指向 `cat` 中任何类型为 `const char*` 的数据成员，并把它初始化为指向 `cat::name`。（没错，这个语法非常奇怪。）类似地，我们定义了一个名为 `func_ptr` 的成员函数指针，它可以指向 `cat` 中任何无参数、返回 `void` 的成员函数。我们把这个指针初始化为指向 `cat::meow`。

重要的是，成员指针并不指向某个具体类实例的成员；它们必须作用于一个类实例，才能提取出该实例相关的成员。为了演示这一点，我们创建了一个名为 Marshmallow 的 `cat`，用 `data_ptr` 成员指针取出它的 `name`，然后用 `func_ptr` 成员函数指针调用 `meow`。

这些成员指针的用处可能并不一目了然，但在处理高阶函数（higher-order function）时它们会非常方便。例如，C++20 的 ranges 让你可以写出 `std::views::transform(cats, &cat::name)`，从而得到一个表示 `cats` 范围里所有猫的名字的范围。

把 `member_pointer` 加入 `sdb/test/targets/CMakeLists.txt`：

```text
--snip--
add_test_cpp_target(member_pointer)
--snip--
```

现在我们可以设计一个类型，用来存储目标程序的类型信息了。


### 存储类型信息

我们来创建一个 `sdb::type` 类型，我们将通过它来可视化类型数据，并检索目标程序中类型的相关信息。把这段代码放进一个名为 `sdb/include/libsdb/type.hpp` 的新文件：

```cpp
#ifndef SDB_TYPE_HPP
#define SDB_TYPE_HPP

#include <string_view>
#include <optional>
#include <libsdb/dwarf.hpp>

namespace sdb {
    class type {
    public:
        type(die die)
            : die_(std::move(die)) {}

         die get_die() const { return die_; }
         std::size_t byte_size() const;
         bool is_char_type() const;

    private:
        std::size_t compute_byte_size() const;

         die die_;
         mutable std::optional<std::size_t> byte_size_;
    };
}

#endif
```

我们写了一个构造函数，它接收该类型的 DIE 并存入 `die_` 成员。我们还写了一个取回这个 DIE 的函数，并声明了一个取回该类型字节大小的函数。计算这个值可能需要相当多的工作，所以我们把真正的计算提取到一个 `compute_byte_size` 私有成员函数里，它会在我们第一次调用 `byte_size` 时被调用，用来填充 `byte_size_` 成员。我们把这个成员声明为 `mutable`，因为它是一个缓存变量，`const` 成员函数可以修改它。最后，我们声明了一个辅助函数 `is_char_type`，用来判断一个类型是否是类字符（character-like）类型，这会让后面的工作轻松一些。

我们大多会从 `DW_AT_type` 属性取得类型，所以给 `sdb::attr` 加一个 `as_type` 成员函数。在 `sdb/include/libsdb/dwarf.hpp` 中声明它：

```cpp
namespace sdb {
    class type;
    class attr {
    public:
        --snip--
        type as_type() const;
        --snip--
    };
}
```

我们先前置声明 `sdb::type`，然后加上一个 `as_type` 成员函数，它返回这个类型的一个实例。在 `sdb/src/dwarf.cpp` 里实现这个函数：

```cpp
#include <libsdb/type.hpp>

sdb::type sdb::attr::as_type() const {
    return sdb::type{ as_reference() };
}
```

DWARF 把 `DW_AT_type` 类型的属性编码为对相关类型 DIE 的引用，所以我们调用 `as_reference` 取回这个 DIE，再把它传给 `sdb::type` 的构造函数。

现在我们可以开始实现 `sdb::type` 的成员函数了，先从 `byte_size` 开始。在 `sdb/src/type.cpp` 创建如下内容的新文件：

```cpp
#include <libsdb/type.hpp>

std::size_t sdb::type::byte_size() const {
    if (!byte_size_.has_value())
        byte_size_ = compute_byte_size();
    return *byte_size_;
}
```

我们检查是否已经计算过这个类型的字节大小。如果没有，就计算它并缓存结果。最后返回缓存的结果。把这个新文件加进 `sdb/src/CMakeLists.txt`：

```cmake
add_library(libsdb ... type.cpp)
```

接下来，实现 `compute_byte_size`，回到 `sdb/src/type.cpp`：

```cpp
std::size_t sdb::type::compute_byte_size() const {
    auto tag = die_.abbrev_entry()->tag;

    if (tag == DW_TAG_pointer_type) { ❶
        return 8;
    }
    if (tag == DW_TAG_ptr_to_member_type) { ❷
        auto member_type = die_[DW_AT_type].as_type();
        if (member_type.get_die().abbrev_entry()->tag == DW_TAG_subroutine_type) {
            return 16;
        }
        return 8;
    }
    if (tag == DW_TAG_array_type) { ❸
        auto value_size = die_[DW_AT_type].as_type().byte_size();
        for (auto& child : die_.children()) {
            if (child.abbrev_entry()->tag == DW_TAG_subrange_type) {
                value_size *= child[DW_AT_upper_bound].as_int() + 1;
            }
        }
        return value_size;
    }
    if (die_.contains(DW_AT_byte_size)) { ❹
        return die_[DW_AT_byte_size].as_int();
    }
    if (die_.contains(DW_AT_type)) { ❺
        return die_[DW_AT_type].as_type().byte_size();
    }

    return 0;
}
```

首先，我们从类型的缩写条目（abbreviation entry）中取出标签（tag）。如果类型是一个指针类型 ❶，我们返回 8。

如果该类型是指向成员的指针 ❷，大小取决于它指向的类型。在 Linux 系统上，指向成员函数的指针实际上是有指向成员数据的指针的两倍大，因为它们额外存储了 8 字节，用来支持多重继承。你可以在 Itanium C++ ABI 中找到这个事实，它最初是为已停止开发的 Intel Itanium 处理器设计的，但 Linux 上几乎所有的 C++ 实现都用它。因此，我们检查成员指针所指向的类型，如果该类型是子例程（函数）类型就返回 16，否则返回 8。

如果类型是数组类型 ❸，计算就复杂一些。回想一下，数组 DIE 有类型为 `DW_TAG_subrange_type` 的子 DIE，用来指定数组每一维的边界，还有一个 `DW_AT_type` 属性用来指定数组的元素类型。所以，我们计算数组类型的字节大小时，先算出类型 DIE 的 `DW_AT_type` 属性的字节大小，再把这个结果乘以每一维的大小（即 `DW_AT_upper_bound` 属性的值加一）。

如果 DIE 既不是指针也不是数组，我们检查它的其他属性。如果 DIE 有 `DW_AT_byte_size` 属性 ❹，我们就用那个值。如果它改而有 `DW_AT_type` 属性，我们就沿用该属性所指向类型的字节大小 ❺。否则，我们不知道这个类型的大小，于是返回 0。

在实现 `is_char_type` 之前，我们先创建一个在本章和下一章多处有用的函数模板辅助函数：`strip<Tags>`，用来把限定符、指针或引用类型的若干层从类型上剥离掉。例如，我们可以用 `strip<DW_TAG_const_type, DW_TAG_volatile_type>` 来剥离一层层的 `const` 和 `volatile`。这种方法用到了两个便于减少代码重复的 C++ 特性：可变参数模板（variadic templates）和折叠表达式（fold expressions）。在 `sdb/include/libsdb/type.hpp` 的 `sdb::type` 内部定义这个辅助函数：

```cpp
namespace sdb {
    class type {
    public:
        --snip--
     ❶ template<int... Tags>
        type strip() const {
            auto ret = *this;
            auto tag = ret.get_die().abbrev_entry()->tag;
         ❷ while (((tag == Tags) or ...)) {
                ret = ret.get_die()[DW_AT_type].as_type().get_die();
                tag = ret.get_die().abbrev_entry()->tag;
            }
            return ret;
        }
        --snip--
    };
}
```

这个模板形参列表 ❶ 表示 `strip` 函数模板接受任意数量的整型模板实参。它把这些实参存进 `Tags`，我们称之为形参包（parameter pack）。在定义中，我们把 `ret` 初始化为当前类型，并取回它的 DIE 的标签。然后我们循环，把 `ret` 替换为 `DW_AT_type` 属性所引用的 DIE，从而一次剥离一个 DIE。

`while` 条件里的代码 ❷ 是一个折叠表达式，它对形参包里的每个元素运行某个表达式，并用一个二元运算符把结果收集起来。注意这里多出来的一对括号是必须的，那是折叠表达式语法的一部分。在这个例子里，我们把 `Tags` 形参包里的每个标签和当前 DIE 的标签做比较，并用 `or` 运算符把结果合并起来。最终结果会表明：给定的一组模板实参里，是否有任何一个标签与我们当前正在检查的标签匹配。

用这个函数模板，我们可以定义额外的辅助函数 `strip_cv_typedef`（只剥离限定符和 typedef）、`strip_cvref_typedef`（额外剥离引用类型），以及 `strip_all`（再额外剥离引用和指针类型）：

```cpp
namespace sdb {
    class type {
    public:
        --snip--
        type strip_cv_typedef() const {
            return strip<DW_TAG_const_type,
                         DW_TAG_volatile_type,
                         DW_TAG_typedef>();
        }
        type strip_cvref_typedef() const {
            return strip<DW_TAG_const_type,
                         DW_TAG_volatile_type,
                         DW_TAG_typedef,
                         DW_TAG_reference_type,
                         DW_TAG_rvalue_reference_type>();
        }
        type strip_all() const {
            return strip<DW_TAG_const_type,
                         DW_TAG_volatile_type,
                         DW_TAG_typedef,
                         DW_TAG_reference_type,
                         DW_TAG_rvalue_reference_type,
                         DW_TAG_pointer_type>();
        }
        --snip--
    };
}
```

接下来，在 `sdb/src/type.cpp` 中实现 `is_char_type`：

```cpp
bool sdb::type::is_char_type() const {
    auto stripped = strip_cv_typedef().get_die();
    if (!stripped.contains(DW_AT_encoding)) return false;
    auto encoding = stripped[DW_AT_encoding].as_int();
    return stripped.abbrev_entry()->tag == DW_TAG_base_type and
        encoding == DW_ATE_signed_char or
        encoding == DW_ATE_unsigned_char;
}
```

`is_char_type` 函数先剥离类型上的限定符，并确保该类型有 `DW_AT_encoding` 属性。如果它是基础类型，且编码是 `DW_ATE_signed_char` 或 `DW_ATE_unsigned_char`，我们就返回 `true`。

这段代码完成了 `sdb::type` 的实现。


### 带类型数据的可视化

为了可视化变量，除了类型之外，我们还需要操作值。为此，我们要实现一个名为 `sdb::typed_data` 的类型，它把一个 `sdb::type` 与一串字节序列结合起来，并支持我们所需要的操作。在 `sdb/include/libsdb/type.hpp` 中定义它：

```cpp
#include <vector>

namespace sdb {
    class process;
    class typed_data{
    public:
        typed_data(std::vector<std::byte> data, type value_type,
                   std::optional<virt_addr> address = std::nullopt)
            : data_(std::move(data)), type_(value_type), address_(address) {}

        const std::vector<std::byte>& data() const { return data_; }
        const std::byte* data_ptr() const { return data_.data(); }
        const type& value_type() const { return type_; }
        std::optional<virt_addr> address() const { return address_; }

        typed_data fixup_bitfield(
            const sdb::process& proc, const sdb::die& member_die) const;
        std::string visualize(const sdb::process& proc, int depth = 0) const;

    private:
        std::vector<std::byte> data_;
        type type_;
        std::optional<virt_addr> address_;
    };
}
```

我们声明了一个 `visualize` 成员函数，它返回一个表示该类型对象内容的字符串。这个函数接收一个 `sdb::process` 的引用（因为它可能需要读取内存）、一个表示该对象数据的 `span`，以及一个用于可视化嵌套对象（例如类）的可视化深度。我们声明了保存数据和其类型的成员，以及一个可选的、保存数据地址的成员。这个地址在实现表达式求值时会有用，但并不是所有数据都有一个虚拟内存地址，比如生活在寄存器里的数据就没有。

我们还定义了取回成员的函数，以及一个取回指向数据起始处的 `const std::byte*` 的便捷函数，这会简化一些可视化代码。我们在构造函数里初始化成员数据。我们还声明了一个 `fixup_bitfield` 函数，在对位域成员可视化之前，我们会用它做预处理。

我们来开始写类型可视化器。我们把这个函数的大部分提取成处理不同种类类型的函数：

```cpp
std::string sdb::typed_data::visualize(
      const sdb::process& proc, int depth) const {
    auto die = type_.get_die();
    switch (die.abbrev_entry()->tag) {
    case DW_TAG_base_type:
        return visualize_base_type(*this);
    case DW_TAG_pointer_type:
        return visualize_pointer_type(proc, *this);
    case DW_TAG_ptr_to_member_type:
        return visualize_member_pointer_type(*this);
    case DW_TAG_array_type:
        return visualize_array_type(proc, *this);
    case DW_TAG_class_type:
    case DW_TAG_structure_type:
    case DW_TAG_union_type:
        return visualize_class_type(proc, *this, depth);
    case DW_TAG_enumeration_type:
    case DW_TAG_typedef:
    case DW_TAG_const_type:
    case DW_TAG_volatile_type:
        return sdb::typed_data{ data_, die[DW_AT_type].as_type() }
            .visualize(proc);
    default: sdb::error::send("Unsupported type");
    }
}
```

我们根据类型 DIE 的标签做分发，交给相关的处理函数。类、结构体、联合体这三种标签我们用同一个可视化器处理，而枚举、typedef、`const`、`volatile` 这几种标签，则通过取回它们的 `DW_AT_type` 属性、对底层类型做可视化来处理。

在实现具体的可视化器之前，我们要做一堆字符串格式化工作，所以让 `libsdb` 链接 fmtlib（第 6 章介绍过的一个库，可以帮上忙）。按如下方式修改 `sdb/src/CMakeLists.txt` 里的 `target_link_libraries` 命令：

```cmake
target_link_libraries(libsdb PRIVATE Zydis::Zydis fmt::fmt)
```

现在我们可以深入各个具体的可视化器了，先从简单的入手，把困难的留到最后。


#### 成员指针

我们从成员指针的可视化器开始。把这段代码加进 `sdb/src/type.cpp`：

```cpp
#include <fmt/format.h>

namespace {

    std::string visualize_member_pointer_type(const sdb::typed_data& data) {
        return fmt::format("0x{:x}",
            sdb::from_bytes<std::uintptr_t>(data.data_ptr()));
    }

}
```

对于成员数据指针和成员函数指针，我们都读取数据的前 64 位，并把它当作一个指针来可视化。我们忽略成员函数指针为了支持多重继承而额外存储的数据。


#### 指针

接下来，写一个稍微复杂一点的、处理常规指针类型的处理函数。额外的复杂之处在于：如果指针指向字符类型，我们应该打印出一个字符串：

```cpp
#include <libsdb/process.hpp>

namespace {
    std::string visualize_pointer_type(
          const sdb::process& proc, const sdb::typed_data& data) {
        auto ptr = sdb::from_bytes<std::uint64_t>(data.data_ptr());
        if (ptr == 0) return "0x0";
        if (data.value_type().get_die()[DW_AT_type].as_type().is_char_type()) {
            return fmt::format("\"{}\"", proc.read_string(sdb::virt_addr{ ptr }));
        }
        return fmt::format("0x{:x}", ptr);
    }
}
```

首先，我们把数据解释成一个 64 位整数。如果指针值是 0，我们就返回 `0x0`。然后我们检查这个指针所指向的类型是不是字符类型。如果是，我们就用一个函数 `sdb::process::read_string`（我们接下来实现它）从进程中读取字符串，并把它放在引号里返回。如果指针不指向字符类型，我们只是返回该指针的十六进制表示。

`visualize_pointer_type` 函数依赖于 `sdb::process::read_string`。在 `sdb/include/libsdb/process.hpp` 中声明这个函数：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        std::string read_string(virt_addr address) const;
        --snip--
    };
}
```

这个函数接收一个要读取的虚拟地址，并返回位于该地址的、以 null 结尾的字符串。在 `sdb/src/process.cpp` 中实现它：

```cpp
std::string sdb::process::read_string(virt_addr address) const {
    std::string ret;
    while (true) {
        auto data = read_memory(address, 1024);
        for (auto c : data) {
            if (c == std::byte{ 0 }) return ret;
            ret.push_back(static_cast<char>(c));
        }
    }
}
```

我们每次读取 1KiB 数据：这个量对于较小的字符串不算太浪费，又不至于小到读大字符串要成千上万次系统调用。每读到一块新数据，我们就遍历其中的字符，把它们压入字符串，直到遇到 null 字节。我们不把 null 字节压入返回的字符串，因为 `std::string` 会替我们处理 null 结尾。


#### 类

接下来，处理类类型。我们希望生成对象成员的一棵嵌套可视化结果。例如，考虑如下类型和变量的声明：

```cpp
struct cat {
    const char* name;
    int age;
};

struct person {
    const char* name;
    int age;
    cat pet;
};

cat marshmallow { "Marshmallow", 4 };
person sy { "Sy", 33, marshmallow };
```

我们创建表示猫的类型（有名字和年龄），以及表示人的类型（有名字、年龄和宠物）。然后我们创建一只 4 岁的猫 Marshmallow，以及一个人 Sy（33 岁，宠物是 Marshmallow）。

`sy` 的可视化结果应该像这样：

```text
{
    name: "Sy"
    age: 33
    pet: {
        name: "Marshmallow"
        age: 4
    }
}
```

嵌套的类成员用制表符缩进，并包在大括号里。在 `sdb/src/type.cpp` 里实现 `visualize_class_type` 函数：

```cpp
namespace {
    std::string visualize_class_type(
          const sdb::process& proc, const sdb::typed_data& data, int depth) {
        std::string ret = "{\n";
        for (auto& child : data.value_type().get_die().children()) {
            if (child.abbrev_entry()->tag == DW_TAG_member and
                child.contains(DW_AT_data_member_location) or
                child.contains(DW_AT_data_bit_offset)) {
                auto indent = std::string(depth + 1, '\t');
                auto byte_offset = child.contains(DW_AT_data_member_location) ?
                    child[DW_AT_data_member_location].as_int() :
                    child[DW_AT_data_bit_offset].as_int() / 8;
                auto pos = data.data_ptr() + byte_offset;
                auto subtype = child[DW_AT_type].as_type();
                std::vector<std::byte> member_data{
                    pos, pos + subtype.byte_size() };
                auto data = sdb::typed_data{ member_data, subtype }
                    .fixup_bitfield(proc, child);
                auto member_str = data.visualize(proc, depth + 1);
                auto name = child.name().value_or("<unnamed>");
                ret += fmt::format("{}{}: {}\n", indent, name, member_str);
            }
        }
        auto indent = std::string(depth, '\t');
        ret += indent + "}";
        return ret;
    }
}
```

我们先用一个新行的左大括号开始可视化。然后遍历类型 DIE 的所有子 DIE，挑出那些是类成员（由 `DW_TAG_member` 标签指示）、且不是声明为 `static` 的（由存在 `DW_AT_data_member_location` 或 `DW_AT_data_bit_offset` 属性来指示）成员。

我们计算这个成员的缩进字符串，它的内容是若干个制表符（`\t`），数量等于当前嵌套深度加一。我们还计算该成员数据的字节偏移，它取自 `DW_AT_data_member_location` 属性或 `DW_AT_data_bit_offset` 属性（后者我们除以八以取回以字节为单位的偏移）。要计算成员数据的起点，我们把这个偏移加到外层对象数据的起点上。我们还从成员的 `DW_AT_type` 属性取回成员的类型。

利用数据起始位置和成员类型信息，我们计算出一个包含该成员数据的 `vector`。如果这个成员是一个位域，在可视化之前我们可能需要对数据进行移位，并用掩码把它mask到正确位置，这通过我们马上要写的 `fixup_bitfield` 函数完成。然后我们用 `visualize` 函数可视化这些数据。我们把 `depth + 1` 作为 `depth` 参数传入，以提高嵌套层级。成员不一定都有名字（例如匿名联合体成员），所以我们尝试取回成员的名字，如果成员没有名字就用 `<unnamed>` 作为默认。然后我们把新的成员信息追加到当前的可视化数据里。最后，我们加上一个缩进的右大括号，并返回算好的可视化结果。

在这个函数里，你也可以选择可视化基类。要做到这一点，你需要遍历这个类由 `DW_TAG_inheritance` 类型的子 DIE 所指向的类型的非静态成员。

我们转到 `fixup_bitfield` 函数。为了支持它的实现，我们给 `sdb::die` 加一个 `get_bitfield_information` 成员函数。这个成员函数会负责从 DIE 中提取我们修正数据所需的信息。在 `sdb/include/libsdb/dwarf.hpp` 中声明它：

```cpp
namespace sdb {
    class die {
    public:
        --snip--
        struct bitfield_information {
            std::uint64_t bit_size;
            std::uint64_t storage_byte_size;
            std::uint8_t bit_offset;
        };
        std::optional<bitfield_information> get_bitfield_information(
            std::uint64_t class_byte_size) const;
        --snip--
    };
}
```

我们定义一个 `bitfield_information` 类型，用来保存数据的比特大小、外层存储空间的字节大小，以及数据所在存储空间的偏移（以比特为单位）。`get_bitfield_information` 函数接收该字段所属类的字节大小（在某些情况下我们会把它用作存储字节大小），并返回这个 DIE 的位域信息（只要它存在）。在 `sdb/src/dwarf.cpp` 中定义这个函数：

```cpp
std::optional<sdb::die::bitfield_information> sdb::die::get_bitfield_information(
      std::uint64_t class_byte_size) const {

    if (!contains(DW_AT_bit_offset) and !contains(DW_AT_data_bit_offset)) {
        return std::nullopt;
    }
    auto bit_size = (*this)[DW_AT_bit_size].as_int();
    auto storage_byte_size = contains(DW_AT_byte_size) ?
        (*this)[DW_AT_byte_size].as_int() :
        class_byte_size;
    auto storage_bit_size = storage_byte_size * 8;
    std::uint8_t bit_offset = 0;
    if (contains(DW_AT_bit_offset)) {
        auto offset_field = (*this)[DW_AT_bit_offset].as_int();
        bit_offset = storage_bit_size - offset_field - bit_size;
    }
    if (contains(DW_AT_data_bit_offset)) {
        bit_offset = (*this)[DW_AT_data_bit_offset].as_int() % 8;
    }
    return bitfield_information{ bit_size, storage_byte_size, bit_offset };
}
```

如果 DIE 不含 `DW_AT_bit_offset` 或 `DW_AT_data_bit_offset` 字段，它就不是一个位域，所以我们返回 `std::nullopt`。位域总是有 `DW_AT_bit_size` 字段，所以我们从那里取回数据的比特大小。DIE 可能有一个 `DW_AT_byte_size` 成员给出对齐后存储空间的大小，但也可能没有，这时我们就用外层类的大小。

回想一下，位偏移是用 `DW_AT_bit_offset` 或 `DW_AT_data_bit_offset` 属性编码的。在前一种情况下，该值是「对齐存储空间的末尾」到「数据末尾」之间的距离。我们通过用存储空间的位大小，减去「比特大小」与「到数据末尾的距离」之和，来计算出数据起始处的偏移。

如果偏移是用 `DW_AT_data_bit_offset` 属性编码的（它给出的是从外层对象起点到数据起点的偏移），计算就简单了。因为我们在调用这个函数之前，已经在 `visualize_class_type` 里算好了数据的起始字节，并把一个从那里开始的数据 `span` 传给了 `visualize_member`，所以我们只需要取 `DW_AT_data_bit_offset` 对 8 取模，就得到数据参数起点处的比特偏移。最后，我们返回算好的数据。

有了这个支持，我们就能实现 `fixup_bitfield` 了。这个函数应该提取出位域的数据，并返回一个 `sdb::typed_data` 对象，把它当作一个普通的整型来存储。我们可以复用上一章写的 `memcpy_bits` 函数来做这件事：

```cpp
sdb::typed_data sdb::typed_data::fixup_bitfield(
      const sdb::process& proc,
      const sdb::die& member_die) const {
    auto stripped = type_.strip_cv_typedef();
    auto bitfield_info = member_die.get_bitfield_information(stripped.byte_size());
    if (bitfield_info) {

       auto [bit_size, storage_byte_size, bit_offset] = *bitfield_info;

       std::vector<std::byte> fixed_data;
       fixed_data.resize(storage_byte_size);

       auto dest = reinterpret_cast<std::uint8_t*>(fixed_data.data());
       auto src = reinterpret_cast<const std::uint8_t*>(data_.data());
       memcpy_bits(dest, 0, src, bit_offset, bit_size);

        return { fixed_data, type_ };
    }
    return *this;
}
```

我们剥离成员类型上的限定符和 typedef，然后尝试提取它的位域信息。如果我们拿到了位域信息，就执行修正：创建一个 `vector` 来保存提取出的数据，并只把位域成员的那些比特拷贝到这个 `vector` 的开头；然后返回修正后的数据。如果成员不是位域，我们就直接返回现有数据和类型的一个副本。


#### 数组

我们转到数组类型的可视化。我们把大部分工作放在一个递归的 `visualize_subrange` 函数里，它由 `visualize_array_type` 调用：

```cpp
namespace {
    std::string visualize_array_type(
          const sdb::process& proc, const sdb::typed_data& data) {
        std::vector<std::size_t> dimensions;
        for (auto& child : data.value_type().get_die().children()) {
            if (child.abbrev_entry()->tag == DW_TAG_subrange_type) {
                dimensions.push_back(child[DW_AT_upper_bound].as_int() + 1);
            }
        }
        std::reverse(dimensions.begin(), dimensions.end());
        auto value_type = data.value_type().get_die()[DW_AT_type].as_type();
        return visualize_subrange(proc, value_type, data.data(), dimensions);
    }
}
```

首先，我们收集一个保存各维大小的 `vector`。回想一下，由一个 `DW_TAG_subrange_type` DIE 表示的维度大小，比该 DIE 的 `DW_AT_upper_bound` 属性值大一。我们希望按数组定义的顺序递归处理各维。在 `visualize_subrange` 里，我们会把 `dimensions` 向量的尾部当作当前要处理的维度，在递归之前把它从尾部弹出。因此，我们在把 `dimensions` 传给 `visualize_subrange` 之前先把它反转，这样第一维就会位于向量的尾部。

现在来实现 `visualize_subrange`。这个递归函数应该可视化当前位于 `dimensions` 向量尾部的那一维。如果向量为空，它就可视化数组的一个元素：

```cpp
#include <numeric>

namespace {
    std::string visualize_subrange(
          const sdb::process& proc, const sdb::type& value_type,
          sdb::span<const std::byte> data, std::vector<std::size_t> dimensions) {
        if (dimensions.empty()) { ❶
            std::vector<std::byte> data_vec { data.begin(), data.end() };
            return sdb::typed_data{ std::move(data_vec), value_type }.visualize(proc);
        }

        std::string ret = "[";
        auto size = dimensions.back();
        dimensions.pop_back();
        auto sub_size = std::accumulate(
            dimensions.begin(), dimensions.end(),
            value_type.byte_size(), std::multiplies<>());
        for (std::size_t i = 0; i < size; ++i) { ❷
            sdb::span<const std::byte> subdata{ data.begin() + i * sub_size, data.end() };
            ret += visualize_subrange(proc, value_type, subdata, dimensions);

            if (i != size - 1) { ❸
                ret += ", ";
            }
        }
        return ret + "]";
    }
}
```

首先，我们处理 `dimensions` 为空的基本情况 ❶。在这种情况下，我们可视化存放在 `data` 参数里的数组元素。否则，我们就处理递归情况，它可视化数组的一维。我们先用一个左方括号开始可视化。然后移除 `dimensions` 向量的尾部元素，把当前值暂存起来。我们遍历这一维的每个元素，可视化该元素 ❷。

如果要可视化的数组是多維的，那么这一维的元素本身可能也是数组，所以我们需要计算元素的字节大小：把剩余各维的大小相乘，再乘以 `value_size`。我们用 `std::accumulate` 来做。然后我们计算一个覆盖该元素数据的 `span`。这个 `span` 会从「维度数据起点」偏移 `当前元素下标 × 元素大小` 处开始。

我们用 `data.end()` 来标记数据的结尾；我们传的 `span` 可能比需要的更大，但可视化器只会取它所需的数据。然后我们带着 `subdata` 这个 `span` 递归调用 `visualize_subrange`，并把它的结果追加到当前可视化数据。如果这不是最后一个元素 ❸，我们就往可视化数据里追加一个逗号和空格。最后，在循环之外，我们追加一个右方括号字符并返回结果。


#### 基础类型

我们转到最后一个可视化器：基础类型的那个。因为我们在实现 `visualize_member` 时已经处理过位域了，这个函数相当直白。一个限制是我们不打算实现 `DW_ATE_UTF` 编码的支持，因为这会显著增加复杂度，而文本编码不是本书的重点：

```cpp
namespace {
    std::string visualize_base_type(const sdb::typed_data& data) {
        auto& type = data.value_type();
        auto die = type.get_die();
        auto ptr = data.data_ptr();

        switch (die[DW_AT_encoding].as_int()) {
        case DW_ATE_boolean:
            return sdb::from_bytes<bool>(ptr) ? "true" : "false";
        case DW_ATE_float:
            if (die.name() == "float")
                return fmt::format("{}", sdb::from_bytes<float>(ptr));
            if (die.name() == "double")
                return fmt::format("{}", sdb::from_bytes<double>(ptr));
            if (die.name() == "long double")
                return fmt::format("{}", sdb::from_bytes<long double>(ptr));
            sdb::error::send("Unsupported floating point type");
        case DW_ATE_signed:
            switch (type.byte_size()) {
            case 1: return fmt::format("{}", sdb::from_bytes<std::int8_t>(ptr));
            case 2: return fmt::format("{}", sdb::from_bytes<std::int16_t>(ptr));
            case 4: return fmt::format("{}", sdb::from_bytes<std::int32_t>(ptr));
            case 8: return fmt::format("{}", sdb::from_bytes<std::int64_t>(ptr));
            default: sdb::error::send("Unsupported signed integer size");
            }
        case DW_ATE_unsigned:
            switch (type.byte_size()) {
            case 1: return fmt::format("{}", sdb::from_bytes<std::uint8_t>(ptr));
            case 2: return fmt::format("{}", sdb::from_bytes<std::uint16_t>(ptr));
            case 4: return fmt::format("{}", sdb::from_bytes<std::uint32_t>(ptr));
            case 8: return fmt::format("{}", sdb::from_bytes<std::uint64_t>(ptr));
            default: sdb::error::send("Unsupported unsigned integer size");
            }
        case DW_ATE_signed_char:
            return fmt::format("{}", sdb::from_bytes<signed char>(ptr));
        case DW_ATE_unsigned_char:
            return fmt::format("{}", sdb::from_bytes<unsigned char>(ptr));
        case DW_ATE_UTF:
            sdb::error::send("DW_ATE_UTF is not implemented");
        default:
            sdb::error::send("Unsupported encoding");
        }
    }
}
```

我们先取回数据的类型、该类型的 DIE，以及一个指向对象数据起点的指针。然后我们针对类型的编码做分发。对于布尔类型，如果值为 `true` 就打印 `true`，否则打印 `false`。对于浮点类型，我们检查类型的名字并可视化相关的类型。对于有符号和无符号整数，我们针对类型的字节大小做分发，并可视化相关的类型。对于有符号和无符号字符类型，我们可视化匹配的类型。最后，对 UTF 码点类型我们抛出异常。


### 查找局部变量

我们来给 `libsdb` 加上查找局部变量的能力。DWARF 用类型为 `DW_TAG_variable` 和 `DW_TAG_formal_parameter` 的 DIE 来表达局部变量的调试信息。（第二种类型适用于函数参数。）函数内部额外的作用域（例如，由 `if` 语句的大括号界定的作用域）使用类型为 `DW_TAG_lexical_block` 的 DIE。要看看这些 DIE 实际长什么样，请在 `sdb/test/targets/blocks.cpp` 创建如下内容的文件：

```cpp
#include <iostream>

int main(int argc, const char** argv) {
    int i = 1;
    std::cout << i;
    {
        int i = 2;
        std::cout << i;
        {
            int i = 3;
            std::cout << i;
        }
    }
}
```

这段代码声明了两个嵌套的词法作用域（lexical scope），都对变量 `i` 重新做了定义。把它加入 `test/targets/CMakeLists.txt`，因为我们稍后会用这个文件做测试：

```text
--snip--
add_test_cpp_target(blocks)
```

这是我们刚写的代码的缩写版 DWARF 信息示例：

```text
DW_TAG_subprogram
  DW_AT_name                  main
  DW_AT_low_pc                0x00001129
  DW_AT_high_pc               <offset-from-lowpc> 43 <highpc: 0x00001154>
  DW_TAG_formal_parameter
    DW_AT_name                  argc
  DW_TAG_formal_parameter
    DW_AT_name                  argv
  DW_TAG_variable
    DW_AT_name                  i
  DW_TAG_lexical_block
    DW_AT_low_pc                0x00001146
    DW_AT_high_pc               <offset-from-lowpc> 7 <highpc: 0x0000114d>
    DW_TAG_variable
      DW_AT_name                    i
    DW_TAG_lexical_block
      DW_AT_low_pc                  0x0000114d
      DW_AT_high_pc                 <offset-from-lowpc> 7 <highpc: 0x00001154>
      DW_TAG_variable
        DW_AT_name                      i
```

`main` 函数的 `DW_TAG_subprogram` DIE 包含表示参数和局部变量的 DIE。在更深作用域里声明的局部变量，是代表它们所处作用域的 `DW_TAG_lexical_block` DIE 的子 DIE。

因此，要定位一个给定名字的局部变量，我们可以找到与当前程序计数器值对应的最深作用域，然后向外走到主的 `DW_TAG_subprogram` DIE，检查这些作用域中声明的所有变量，直到找到一个匹配的。

我们给 `sdb::dwarf` 加一个 `scopes_at_address` 函数，它会返回所有包含给定程序计数器值的 `DW_TAG_lexical_block` DIE，再加上这些作用域所属的 `DW_TAG_subprogram` DIE。我们再添加一个名为 `find_local_variable` 的成员函数，用来查找局部变量。因为找到的变量会随当前执行位置不同而不同，这个函数应该接收一个程序计数器值，作为执行查找的位置。在 `sdb/include/libsdb/dwarf.hpp` 中做这些改动：

```cpp
namespace sdb {
    class dwarf {
    public:
        --snip--
        std::optional<die> find_local_variable(std::string name, file_addr pc) const;
        std::vector<die> scopes_at_address(file_addr address) const;
        --snip--
    };
}
```

在 `sdb/src/dwarf.cpp` 中实现 `scopes_at_address`。我们会让它调用一个递归的 `scopes_at_address_in_die` 函数（我们接下来写）：

```cpp
std::vector<sdb::die> sdb::dwarf::scopes_at_address(file_addr address) const {
    auto func = function_containing_address(address);
    if (!func) return {};

    std::vector<sdb::die> scopes;
    scopes_at_address_in_die(*func, address, scopes);
    scopes.push_back(*func);
    return scopes;
}
```

首先，我们尝试定位包含给定地址的函数。如果找不到，就返回一个空向量。然后我们定义一个 `vector` 来保存找到的作用域，并调用 `scopes_at_address_in_die`，它会用 `DW_TAG_lexical_block` 类型的 DIE 填满这个向量。最后，我们把代表函数的 DIE 压入 `scopes` 并返回它们。

我们来实现 `scopes_at_address_in_die`：

```cpp
namespace {
    void scopes_at_address_in_die(
          const sdb::die& die, sdb::file_addr address,
          std::vector<sdb::die>& scopes) {
        for (auto& c : die.children()) {
            if (c.contains_address(address)) {
                scopes_at_address_in_die(c, address, scopes);
                scopes.push_back(c);
            }
        }
    }
}
```

我们遍历给定 DIE 的子 DIE。如果某个子 DIE 包含给定的地址，我们就递归调用 `scopes_at_address_in_die`，然后把这个子 DIE 压入向量的尾部。这样，向量的头部就是包含给定地址的最深层嵌套作用域。

我们来实现 `find_local_variable` 成员函数：

```cpp
std::optional<sdb::die> sdb::dwarf::find_local_variable(
      std::string name, file_addr pc) const {
    auto scopes = scopes_at_address(pc);

    for (auto& scope : scopes) {
        for (auto& child : scope.children()) {
            auto tag = child.abbrev_entry()->tag;
            if ((tag == DW_TAG_variable or
                tag == DW_TAG_formal_parameter) and
                child.name() == name) {
                return child;
            }
        }
    }
    return std::nullopt;
}
```

我们先算出程序计数器所属的作用域列表。然后遍历每个作用域的子 DIE，如果找到一个声明了与给定名字匹配的变量的 DIE，就返回它。如果没找到匹配的局部变量，我们就返回一个空的 `optional`。

在把所有这些新功能通过命令行暴露给用户之前，我们还需要 `libsdb` 里的最后一块支持：解析成员变量名和数组元素的能力。


### 解析间接的名字

用户应该能够读取像 `marshmallow.age`、`cat_pointer->name`，或者 `my_cats[0].friend_cat->cuteness` 这样的变量。为了支持这个特性，我们给 `sdb::target` 加一个成员函数，用来解析这样的间接名字，再加上一个名为 `find_variable` 的函数，它会在当前作用域里找一个局部变量（如果存在的话），否则就尝试找一个同名的全局变量。在 `sdb/include/libsdb/target.hpp` 中声明这些函数：

```cpp
namespace sdb {
    class typed_data;
    class target {
    public:
        --snip--
        typed_data resolve_indirect_name(std::string name, file_addr pc) const;
        std::optional<die> find_variable(std::string name, file_addr pc) const;
        --snip--
    };
}
```

`resolve_indirect_name` 函数接收要读取的数据的完整名字，以及解析这个名字所用的程序计数器值，并返回相关的类型与值。在第 21 章，我们会扩展这个函数来处理成员函数名字。`find_variable` 在 `sdb/src/target.cpp` 里实现：

```cpp
std::optional<sdb::die> sdb::target::find_variable(
      std::string name, sdb::file_addr pc) const {
    auto& dwarf = pc.elf_file()->get_dwarf();
    auto local = dwarf.find_local_variable(name, pc);
    if (local) return local;

    std::optional<die> global = std::nullopt;
    elves_.for_each([&](auto& elf) {
        auto& dwarf = elf.get_dwarf();
        auto found = dwarf.find_global_variable(name);
        if (found) {
            global = *found;
        }
    });
    return global;
}
```

我们在包含当前程序计数器值的 ELF 文件的 DWARF 里查找局部变量。如果在那里找到了给定名字的局部变量，我们就返回它。否则，我们就查找全局变量。全局变量可能在我们加载的任何一个 ELF 文件里，所以我们遍历所有 ELF 文件，搜索给定名字的全局变量。如果找到了，我们就返回它。否则，我们就返回 `std::nullopt`。

接下来，我们在同一个文件里实现 `resolve_indirect_name`。这个函数应该支持用于访问成员和数组元素的 `.`、`->` 和 `[]` 运算符（我们不支持用于解引用和取地址的 `*` 或 `&` 运算符，因为只保留后缀运算符能大幅简化解析；用户总是可以用 `[0]` 代替 `*` 运算符，而且我们还会加一个「变量位置」命令，让他们用来代替 `&` 运算符）：

```cpp
#include <libsdb/type.hpp>
#include <libsdb/parse.hpp>

sdb::typed_data sdb::target::resolve_indirect_name(
      std::string name, sdb::file_addr pc) const {
    auto op_pos = name.find_first_of(".-[");

    auto var_name = name.substr(0, op_pos);
    auto& dwarf = pc.elf_file()->get_dwarf();

    auto data = get_initial_variable_data(*this, var_name, pc);

    while (op_pos != std::string::npos) {
     ❶ if (name[op_pos] == '-') {
        if (name[op_pos + 1] != '>') {
            sdb::error::send("Invalid operator");
        }
        data = data.deref_pointer(get_process());
        op_pos++;

    }
    ❷ if (name[op_pos] == '.' or name[op_pos] == '>') {
        auto member_name_start = op_pos + 1;
        op_pos = name.find_first_of(".-[", member_name_start);
        auto member_name = name.substr(
            member_name_start, op_pos - member_name_start);
        data = data.read_member(get_process(), member_name);
        name = name.substr(member_name_start);
    }
    ❸ else if (name[op_pos] == '[') {
        auto int_end = name.find(']', op_pos);
        auto index_str = name.substr(op_pos + 1, int_end - op_pos - 1);
        auto index = to_integral<std::size_t>(index_str);
        if (!index) {
            sdb::error::send("Invalid index");
        }
        data = data.index(get_process(), *index);
        name = name.substr(int_end + 1);
    }
    op_pos = name.find_first_of(".-[");
    }

    return data;
}
```

我们先找到字符串里第一个 `.`、`-` 或 `[` 字符（如果没有，就是 `std::string::npos`），它标志着要读取的初始变量名字的结尾。基于这个下标，我们取从字符串起点到运算符位置之间的子串，作为初始变量的名字。例如，在名字 `marshmallow.age` 里，我们会取到 `marshmallow`。接下来，我们取得与给定程序计数器值对应的 DWARF 文件，并用一个我们很快就会写的 `get_initial_variable_data` 函数取回初始变量名。

在这个初始化过程之后，我们循环处理名字里的不同组成部分。如果我们找到的运算符以 `-` 开头，那它一定是一个 `->` 运算符 ❶。如果不是，我们就抛出异常；否则就用我们马上要写的 `sdb::typed_data::deref_pointer` 函数解引用指针值。读取解引用后的值里具名成员的过程，和我们要对 `.` 运算符做的处理一样，所以我们把它放到一个公共分支里。现在，我们只是把 `op_pos` 自增，这样 `name[op_pos]` 右边紧邻的那个字符，就是成员变量名字的开头。

如果运算符是 `.` 或 `->` ❷，我们现在需要读取具名的成员变量。这个名字的起点位于 `op_pos` 紧后面的那个下标，所以我们创建一个 `member_name_start` 变量来保存它。然后我们把 `op_pos` 重置为字符串里下一个 `.`、`-` 或 `[` 字符的下标，做法是以 `member_name_start` 为起始下标传给 `find_first_of`。成员名字就是 `member_name_start` 到我们刚算出的下标之间的子串。例如，在 `marshmallow.friend_cat->age` 里，第一次迭代名字会是 `friend_cat`，第二次会是 `age`。我们用一个我们马上要写的 `sdb::typed_data::read_member` 函数读取成员，然后把 `name` 设为从我们刚读到的成员名字开始的子串，为循环的下一次迭代做准备。

我们支持的最后一个运算符是 `[]` 运算符 ❸。如果我们找到的第一个字符是左方括号，我们就找到对应的右方括号。这两个字符之间就是要读取的下标。我们把这个下标解析成整数，如果解析失败就抛出异常。如果转换成功，我们就用我们很快会写的 `sdb::typed_data::index` 函数对前一个值取下标，并把 `name` 设为从右方括号字符之后开始。

在开始循环的下一次迭代之前，我们把 `op_pos` 设为下一个运算符的起点（如果没有后续运算符，就是 `std::string::npos`）。最后，我们返回最近一次读到的值的数据。

我们来实现 `get_initial_variable_data`。它会定位间接名字第一部分的所在数据。例如，在名字 `marshmallow.friend_cat->age` 里，它会返回 `marshmallow` 的数据：

```cpp
namespace {
    sdb::typed_data get_initial_variable_data(
          const sdb::target& target, std::string name, sdb::file_addr pc) {
        auto var = target.find_variable(name, pc);
        if (!var) {
            sdb::error::send("Variable not found");
        }
        auto var_type = var.value()[DW_AT_type].as_type();

        auto loc = var.value()[DW_AT_location].as_evaluated_location(
            target.get_process(), target.get_stack().current_frame().regs, false);
        auto data_vec = target.read_location_data(loc, var_type.byte_size());

        std::optional<sdb::virt_addr> address;
        if (auto single_loc = std::get_if<sdb::dwarf_expression::simple_location>(&loc)) {
            if (auto addr_res =
                  std::get_if<sdb::dwarf_expression::address_result>(single_loc)) {
                address = addr_res->address;
            }
        }
        return { std::move(data_vec), var_type, address };
    }
}
```

我们找到算出的初始变量的 DIE，并取回它的类型。然后我们求值它的位置，取回它的值，并取回它的地址（只要它位于单一地址处）。最后，我们返回刚算好的数据。

我们在 `resolve_indirect_name` 里调用了三个需要加到 `sdb::typed_data` 的函数，它们是 `deref_pointer`、`read_member` 和 `index`。在 `sdb/include/libsdb/type.hpp` 中声明它们：

```cpp
namespace sdb {
    class typed_data {
    public:
        --snip--
        typed_data deref_pointer(
            const sdb::process& proc) const;
        typed_data read_member(
            const sdb::process& proc,
            std::string_view member_name) const;
        typed_data index(
            const sdb::process& proc,
            std::size_t index) const;
        --snip--
    };
}
```

在 `sdb/src/type.cpp` 里实现这些函数，先从 `deref_pointer` 开始。它应该把给定数据解释成一个指针，并读取该指针所指地址处的内存：

```cpp
sdb::typed_data sdb::typed_data::deref_pointer(
      const sdb::process& proc) const {
    auto stripped_type_die = type_.strip_cv_typedef().get_die();
    auto tag = stripped_type_die.abbrev_entry()->tag;
    if (tag != DW_TAG_pointer_type) {
        sdb::error::send("Not a pointer type");
    }
    sdb::virt_addr address{ sdb::from_bytes<std::uint64_t>(data_.data()) };
    auto value_type = stripped_type_die[DW_AT_type].as_type();
    auto data_vec = proc.read_memory(
        address, value_type.byte_size());
    return { std::move(data_vec), value_type, address };
}
```

指针类型可能带有 `const` 或 `volatile` 限定符，或者有几层 typedef，所以在检查类型的标签之前，我们先把这些剥离。如果它不是指针，我们就抛出异常。否则，我们把数据转换成一个虚拟地址，取回指针所指向的类型，并读取相关地址处的内存。我们读取的字节数由值类型的 DIE 给出，然后把读到的数据连同数据的类型和它的地址一起返回。

我们转到 `read_member`。这个函数应该找到与给定名字对应的成员的 DIE，并读取它所在位置的数据：

```cpp
sdb::typed_data sdb::typed_data::read_member(
      const sdb::process& proc, std::string_view member_name) const {
    auto die = type_.get_die();
    auto children = die.children();
    auto it = std::find_if(children.begin(), children.end(),
        [&](auto& child) { return child.name().value_or("") == member_name; });
    if (it == children.end()) {
        sdb::error::send("No such member");
    }
    auto var = *it;
    auto value_type = var[DW_AT_type].as_type();

    auto byte_offset = var.contains(DW_AT_data_member_location) ?
        var[DW_AT_data_member_location].as_int() :
        var[DW_AT_data_bit_offset].as_int() / 8;
    auto data_start = data_.begin() + byte_offset;
    std::vector<std::byte> member_data{ data_start, data_start + value_type.byte_size() };

    auto data = address_ ?
        typed_data{ std::move(member_data), value_type, *address_ + byte_offset } :
        typed_data{ std::move(member_data), value_type };
    return data.fixup_bitfield(proc, var);
}
```

我们取回类型的 DIE，以及该 DIE 的子 DIE。我们尝试找一个名字与给定成员匹配的子 DIE。如果没找到，就抛出异常。否则，这个 DIE 就代表类型的一个成员，所以我们提取这个成员的类型，并算出它的字节偏移。

这个 DIE 既可能用 `DW_AT_data_member_location` 属性表达字节偏移，也可能用 `DW_AT_data_bit_offset` 属性给出位偏移（我们除以八来取回字节偏移）。我们把字节偏移加到外层对象数据范围的起点上，算出数据的起点。

基于这个起始位置和成员的字节大小，我们把成员的数据拷贝进一个 `vector`。然后我们创建一个代表这个成员的 `sdb::typed_data` 对象。如果外层对象有地址信息，我们就在结果对象里存上更新后的地址信息；否则就不存地址信息。最后，如果成员是位域，我们就修正数据。

我们要实现的最后一个成员函数是 `index`，它应该同时支持指针类型和数组类型：

```cpp
sdb::typed_data sdb::typed_data::index(
      const sdb::process& proc, std::size_t index) const {
    auto parent_type = type_.strip_cv_typedef().get_die();
    auto tag = parent_type.abbrev_entry()->tag;
    if (tag != DW_TAG_array_type and tag != DW_TAG_pointer_type) {
        sdb::error::send("Not an array or pointer type");
    }
    auto value_type = parent_type[DW_AT_type].as_type();
    auto element_size = value_type.byte_size();
    auto offset = index * element_size;
    if (tag == DW_TAG_pointer_type) {
        sdb::virt_addr address{ sdb::from_bytes<std::uint64_t>(data_.data()) };
        address += offset;
        auto data_vec = proc.read_memory(
            address, element_size);
        return { std::move(data_vec), value_type, address };
    }
    else {
        std::vector<std::byte> data_vec{
            data_.begin() + offset,
            data_.begin() + offset + element_size };
        if (address_) {
            return { std::move(data_vec), value_type, *address_ + offset };
        }
        return { std::move(data_vec), value_type };
    }
}
```

和 `deref_pointer` 里一样，我们先从类型上剥离所有限定符和 typedef。如果类型既不是指针也不是数组类型，我们就抛出异常。接下来，我们计算被指向或存储在数组里的值的大小。我们用这个大小乘以给定的下标，算出目标值的偏移。如果类型是指针，我们就把给定数据解释成一个虚拟地址，给它加上算好的偏移，读取那个地址处的内存，并返回它。否则，类型必然是数组，于是我们把相关数据里的那几个字节拷贝进一个新 `vector`。如果这些数据有地址，我们就把它偏移后存进返回值；否则就只返回算好的数据和类型。

我们完成了给 `libsdb` 加上变量可视化支持的工作。现在我们可以在命令行驱动程序里加上对它的支持了。


### 把变量暴露给用户

命令行驱动程序目前有一个 `variable read` 命令，但只支持全局整型变量。我们要扩展它，让它支持可视化任意类型的局部或全局变量。我们还会加一个 `variable locals` 命令（打印当前作用域里所有局部变量），以及一个 `variable location` 命令（打印给定变量的位置）。我们会把这些实现在独立的辅助函数里：

```cpp
namespace {
    void handle_variable_command(
          sdb::target& target, const std::vector<std::string>& args) {
        if (args.size() < 2) {
            print_help({ "help", "variable" });
            return;
        }

        if (is_prefix(args[1], "locals")) {
            handle_variable_locals_command(target);
            return;
        }

        if (args.size() < 3) {
            print_help({ "help", "variable" });
            return;
        }

        if (is_prefix(args[1], "read")) {
            handle_variable_read_command(target, args);
        }
        else if (is_prefix(args[1], "location")) {
            handle_variable_location_command(target, args);
        }
    }
}
```

我们检查传入的参数个数，如果用户传错了个数，就打印一条错误信息。根据子命令的不同，我们分派到相关的 `handle_variable_*_command` 函数。

先来实现 `handle_variable_locals_command`：

```cpp
#include <libsdb/type.hpp>
#include <unordered_set>

namespace {
    void handle_variable_locals_command(sdb::target& target) {
        auto pc = target.get_pc_file_address();
        auto scopes = pc.elf_file()->get_dwarf().scopes_at_address(pc);
        std::unordered_set<std::string> seen;
        for (auto& scope : scopes) {
            for (auto& var : scope.children()) {
                std::string name(var.name().value_or(""));

                auto tag = var.abbrev_entry()->tag;
                if (tag == DW_TAG_variable or tag == DW_TAG_formal_parameter and
                    !name.empty() and !seen.count(name)) {
                    auto loc = var[DW_AT_location].as_evaluated_location(
                        target.get_process(), target.get_stack().current_frame().regs, false);
                    auto type = var[DW_AT_type].as_type();
                    auto value = target.read_location_data(loc, type.byte_size());
                    auto str = sdb::typed_data{ std::move(value), type }
                        .visualize(target.get_process());
                    fmt::print("{}: {}\n", name, str);
                    seen.insert(name);
                }
            }
        }
    }
}
```

我们取回当前的程序计数器，以及包含该地址的作用域列表。如果嵌套作用域里的变量遮蔽了外层作用域里的变量，我们应该只打印最内层那个变量。为此，我们维护一个 `std::unordered_set`，记录已经见过的变量名字。然后我们从最深嵌套的作用域，向外走到最外层的函数 DIE，遍历所有包含该程序计数器值的作用域。

对那个作用域里的每个子 DIE，我们取回 DIE 的名字和标签。如果 DIE 代表一个有名字、且我们还没见过的变量，我们就计算它的位置，读取该位置的数据，取回数据的可视化结果，并打印这个可视化结果。最后，我们把变量的名字插入 `seen` 集合，这样我们就不会打印任何被遮蔽变量的值了。

接下来，写 `handle_variable_read_command`：

```cpp
namespace {
    void handle_variable_read_command(
          sdb::target& target, const std::vector<std::string>& args) {
        auto name = args[2];
        auto pc = target.get_pc_file_address();
        auto data = target.resolve_indirect_name(name, pc);
        auto str = data.visualize(target.get_process());
        fmt::print("Value: {}\n", str);
    }
}
```

我们取回要读取的变量名字，取得当前线程当前的程序计数器值，解析这个间接名字，取回结果值的可视化结果，然后把可视化结果打印出来。

为了完成实现，我们来写 `handle_variable_location_command`：

```cpp
namespace {
    void handle_variable_location_command(
           sdb::target& target, const std::vector<std::string>& args) {
         auto name = args[2];
         auto pc = target.get_pc_file_address();
         auto var = target.find_variable(name, pc);
         if (!var) {
             std::cerr << "Variable not found\n";
             return;
         }

         auto loc = var.value()[DW_AT_location].as_evaluated_location(
             target.get_process(), target.get_stack().current_frame().regs, false);

         auto print_simple_location = [](auto* loc) {
             if (auto reg_loc = std::get_if<sdb::dwarf_expression::register_result>(loc)) {
                 auto name = sdb::register_info_by_dwarf(reg_loc->reg_num).name;
                 fmt::print("Register: {}\n", name);
             }
             else if (auto addr_res = std::get_if<sdb::dwarf_expression::address_result>(loc)) {
                 fmt::print("Address: {:#x}\n", addr_res->address.addr());
             }
             else {
                 fmt::print("None");
             }
         };

         if (auto simple_loc = std::get_if<sdb::dwarf_expression::simple_location>(&loc)) {
             print_simple_location(simple_loc);
         }
         else if (auto pieces_res = std::get_if<sdb::dwarf_expression::pieces_result>(&loc)) {
             for (auto& piece : pieces_res->pieces) {
                 fmt::print("Piece: offset = {}, bit size = {}, location = ",
                     piece.offset, piece.bit_size);
                 print_simple_location(&piece.location);
             }
         }
    }
}
```

我们取得要查找的变量名和当前程序计数器，然后尝试查找这个变量。如果没找到，就打印一条错误信息并返回。如果找到了，我们就求值它的位置。我们定义一个 lambda 函数，用来打印单个位置。如果变量位于一个寄存器或某个内存地址，我们就打印相关寄存器或地址的信息；否则就打印 `None`。如果我们找到的变量只有一个位置，我们就用刚写的 lambda 打印它的信息。如果变量由若干片段（piece）组成，我们就打印每个片段的信息，外加 `print_single_location` lambda 打印的常规信息。

我们现在完成了变量与类型的支持。在结束本章之前，我们来写几个测试。


### 测试

首先，我们要测试全局变量、数组、指针和位域。按如下方式修改已有的 `sdb/test/targets/global_variable.cpp` 文件：

```cpp
#include <cstdint>

std::uint64_t g_int = 0;

int main() {
    g_int = 1;
    g_int = 42;
}

struct cat {
    const char* name;
    int age : 5;
    int color : 3;
};

struct person {
    const char* name;
    int age;
    cat* pets;
    int num_pets;
};

cat marshmallow { "Marshmallow", 4, 1 };
cat lexical_cat { "Lexical Cat", 8, 2 };
cat milkshake { "Milkshake", 4, 3 };
cat cats[] = { marshmallow, lexical_cat, milkshake };
person sy { "Sy", 33, cats, 3 };
```

在 `main` 函数之后，我们加了几个新的类型和全局变量。`cat` 类型有一个 C 字符串成员和两个位域成员。`person` 类型有一个字符串成员、两个 `int` 成员，还有一个指针成员。然后我们用这些类型定义了几个全局变量，包括一个数组。

你现在应该能构建并启动这个程序，在 `main` 函数上设断点，命中后检查这些变量的值。下面是一个例子：

```text
$ tools/sdb test/targets/global_variable
Launched process with PID 2759
sdb> break set main
sdb> c

Thread 3596 stopped with signal TRAP at 0x555555555131, global_variable.cpp:5
(global_variable`main) (breakpoint 1)
  2 std::uint64_t g_int = 0;
  4 int main() {
> 5     g_int = 1;
  6     g_int = 42;
  7 }
  9 struct cat {
sdb> var read sy.pets[0].name
Value: "Marshmallow"
sdb> var read cats
Value: [{
        name: "Marshmallow"
        age: 4
        color: 1
}, {
        name: "Lexical Cat"
        age: 8
        color: 2
}, {
        name: "Milkshake"
        age: 4
        color: 3
}]
```

注意，变量值都如预期显示。你可以随意试试打印其他变量的值，确认它们都能正常工作。

我们为这个程序写一个简短的自动化测试。在 `sdb/test/tests.cpp` 里加一个测试用例：

```cpp
#include <libsdb/type.hpp>

TEST_CASE("Global variables", "[variable]") {
    auto target = target::launch("targets/global_variable");
    auto& proc = target->get_process();

    target->create_function_breakpoint("main").enable();
    proc.resume();
    proc.wait_on_signal();

    auto name = target->resolve_indirect_name(
        "sy.pets[0].name", target->get_pc_file_address());
    auto name_vis = name.visualize(target->get_process());
    REQUIRE(name_vis == "\"Marshmallow\"");

    auto cats = target->resolve_indirect_name(
        "cats[1].age", target->get_pc_file_address());
    auto cats_vis = cats.visualize(target->get_process());
    REQUIRE(cats_vis == "8");
}
```

我们启动 `global_variable` 程序，在 `main` 函数上设断点，然后继续直到命中。接着我们可视化 `sy.pets[0].name` 和 `cats[1].age`，确认值符合预期。这个测试应该能通过。

我们再为前面实现的 `blocks` 和 `member_pointer` 程序加上测试，先从前者开始：

```cpp
TEST_CASE("Local variables", "[variable]") {
    auto dev_null = open("/dev/null", O_WRONLY);
    auto target = target::launch("targets/blocks", dev_null);
    auto& proc = target->get_process();

    target->create_function_breakpoint("main").enable();
    proc.resume();
    proc.wait_on_signal();
    target->step_over();

    auto var_data = target->resolve_indirect_name("i", target->get_pc_file_address());
    REQUIRE(from_bytes<std::uint32_t>(var_data.data_ptr()) == 1);

    target->step_over();
    target->step_over();

    var_data = target->resolve_indirect_name("i", target->get_pc_file_address());
    REQUIRE(from_bytes<std::uint32_t>(var_data.data_ptr()) == 2);

    target->step_over();
    target->step_over();

    var_data = target->resolve_indirect_name("i", target->get_pc_file_address());
    REQUIRE(from_bytes<std::uint32_t>(var_data.data_ptr()) == 3);
    close(dev_null);
}
```

我们启动 `blocks` 程序，在 `main` 上设断点，命中后单步跳过一行，到达第一条 `std::cout` 语句。此时 `i` 的值应该是 1。我们再单步跳过两次，到达第二条输出语句，确认 `i` 现在是 2。最后，我们再单步跳过两次，到达最后一条输出语句，确认值是 3。在每一步，`resolve_indirect_name` 函数都会找到与那三个 `i` 变量对应的三个不同 DIE 之一，并根据当前的程序计数器值挑出正确的那个。这个测试应该能通过。

剩下要做的，就是为 `member_pointer` 程序写一个简短的测试：

```cpp
TEST_CASE("Member pointers", "[variable]") {
    auto target = target::launch("targets/member_pointer");
    auto& proc = target->get_process();
    target->create_line_breakpoint("member_pointer.cpp", 10).enable();
    proc.resume();
    proc.wait_on_signal();

    auto data_ptr = target->resolve_indirect_name(
        "data_ptr", target->get_pc_file_address());
    auto data_vis = data_ptr.visualize(proc);
    REQUIRE(data_vis == "0x0");

    auto func_ptr = target->resolve_indirect_name(
        "func_ptr", target->get_pc_file_address());
    auto func_vis = func_ptr.visualize(proc);
    REQUIRE(func_vis != "0x0");
}
```

我们启动 `member_pointer` 程序，在 `member_pointer.cpp` 的第 10 行（也就是 `marshmallow` 变量的定义处）设断点，并命中它。然后我们可视化 `data_ptr` 和 `func_ptr` 变量。`data_ptr` 变量应该是 `0x0`，因为它应该指向 `cat` 类型的第一个成员，而该成员位于偏移 0 处。`func_ptr` 变量应该指向 `cat::meow` 函数。我们目前还没有简单的方法查找这个函数的地址（这个任务我们会在下一章处理），所以我们就确认没有收到空指针值。

这就结束了本章的测试。和往常一样，如果你愿意，可以随意做更严格的测试。


### 本章小结

在本章中，你把一个原本只支持可视化 64 位全局整数变量的功能，扩展到了几乎任意种类的变量——无论是全局的还是局部的。在下一章，你会实现一个最小的表达式求值器，让用户能从调试器里调用正在运行的程序中的函数。


### 自测题

1. `DW_AT_bit_offset` 和 `DW_AT_data_bit_offset` 的区别是什么？
2. 数组类型的边界是如何编码的？
3. 为什么成员函数指针比普通函数指针更大？

（答案见附录）


## 第 21 章　表达式求值

> 本章对应原书第 629–680 页。

> 轻声呼唤，期待着
> 来自世界另一端的
> 一声回应，
> 双手合十，温柔地。

在本书最后一个动手写代码的章节里，你将为调试器实现最强大、也最复杂的功能之一：表达式求值（expression evaluation）。表达式求值允许用户用被调试程序所使用的编程语言输入一个表达式，并让它在进程当前的执行上下文里运行。例如，用户可以输入 `expr marshmallow.have_birthday()`，以此在当前作用域里对 `marshmallow` 变量调用 `have_birthday` 成员函数，这有可能会修改它的状态。比如，如果该变量有一个 `age` 成员，这个函数大概会把它的值加一。在本章中，你将为自己的调试器增加支持，使其能够在运行中的进程里对单个函数调用表达式求值。

### 支持表达式求值

表达式求值给我们提出了一个问题：到底应该支持哪些表达式？像 GDB 和 LLDB 这样的成熟调试器，试图支持我们所能写出的几乎所有 C 和 C++ 表达式。遗憾的是，要做到这一点，它们必须实现一个即时（just-in-time）C++ 编译器。而本书并不是一本讲编译器的书，所以我们要把自己限制在一个非常小的 C++ 表达式子集里。

表达式求值中最有趣的部分，是调试器如何能在运行中的进程里执行一个函数并取回结果，因此我们专注于这个任务。以下是我们会支持的一些表达式例子：

- 向单个函数传递实参，例如 `feed(marshmallow)`
- 调用成员函数，例如 `marshmallow.have_birthday()`
- 传递字符串实参、整数、浮点数和布尔值，例如 `get_cat("Marshmallow")`

我们不会支持实参的隐式转换。换句话说，实参的类型必须与形参的类型精确匹配。我们也不支持默认实参。不过，我们会支持调用重载函数。以下是一些我们**不支持**的表达式例子：

- 赋值，例如 `my_cat = marshmallow`
- 算术或布尔表达式，例如 `42 + 1 == 43`
- 嵌套函数调用，例如 `feed(get_cat("Marshmallow"))`
- 链式函数调用，例如 `get_cat("Marshmallow").have_birthday()`

通过限制调试器所能支持的表达式集合，我们就能让"增加表达式求值支持"这件事变得切实可行。我们的表达式求值器需要完成的主要步骤如下：

1. 解析函数名与实参。
2. 定位要调用的函数（必要时执行重载决议）。
3. 按照 SYSV 与 Itanium ABI 的规定，用程序实参设置好栈与寄存器。
4. 把返回地址压入栈中（稍后我们会详细讨论函数调用究竟应该返回到哪里）。
5. 在返回地址上设置一个断点。
6. 把程序计数器设置为我们想要调用的函数的起始位置。
7. 让进程继续运行，直到命中返回地址上的断点。
8. 按照 SYSV 与 Itanium ABI 的规定，从栈或寄存器中读取函数的返回值。

为了解析函数名与实参，我们将扩展上一章写过的 `sdb::target::resolve_indirect_name` 函数，让它也支持函数名。我们会利用 DWARF 信息来定位要调用的函数并执行重载决议。

ABI 文档里规定的实参与返回值的位置，是调用约定（calling convention）的一部分。调用约定是一组编译器必须遵循的规则，这样函数调用的代码与 callee（被调用方）的代码才能协同工作。这些规则让我们能够做到：比如，在一台电脑上用一个编译器编译一个共享库，在另一台电脑上用另一个编译器编译一个可执行文件，而它们之间的函数调用仍能正常工作。SYSV ABI 规定了这些规则中的大部分；而一些 C++ 特有的细节（比如传递引用的规则）则可以在 Itanium ABI 中找到。

寻找返回地址需要一点思考，因为我们需要在它上面设一个断点，以便在函数调用结束时得到通知。你或许会考虑使用程序计数器当前的位置，但在一般情况下，如果用户通过求值表达式来调用正在执行的函数，就可能会命中内部的断点，这样是有问题的。我们通常也不能使用栈，因为栈在内存映射中往往没有被标记为可执行，那样会导致段错误（segmentation violation）。另一个选项是：在运行中的进程里调用 `mmap` 来分配一块肯定被标记为可执行、且不会用于其他用途的内存，但这只是把问题往后推，因为要调用 `mmap`，我们同样需要一个能设断点的返回地址。

取而代之，我们会依赖这样一个事实：等到用户尝试求值表达式时，调试器应该已经命中过我们用来扫描共享库的内部入口点断点，并且不会再进入入口点。因此，我们可以把入口点的地址当作返回地址，并复用我们已经设置好的入口点断点，从而在函数调用结束时得到通知。

### 扩展名字查找

目前，调试器只能查找变量的名字，但我们可以修改 `sdb::target::resolve_indirect_name` 函数，让它也支持函数。首先，我们要改变它的返回类型，使其既可以返回变量的数据、匹配函数的 DIE，也可以在成员函数的情况下两者都返回：

```cpp
#include <libsdb/type.hpp>

namespace sdb {
    class target {
    public:
        --snip--
        struct resolve_indirect_name_result {
            std::optional<typed_data> variable;
            std::vector<die> funcs;
        };
        resolve_indirect_name_result resolve_indirect_name(
            std::string name, sdb::file_addr pc) const;
        --snip--
    };
}
```

我们引入了一个新类型，用来存放所有需要返回的数据，并把 `resolve_indirect_name` 的返回类型改成了使用它。接下来，我们要对 `sdb/src/target.cpp` 中的实现做如下修改：

```cpp
sdb::target::resolve_indirect_name_result
sdb::target::resolve_indirect_name(std::string name, sdb::file_addr pc) const {
    auto op_pos = name.find_first_of(".-[("); ❶

    if (name[op_pos] == '(') { ❷
        auto func_name = name.substr(0, op_pos);
        auto funcs = find_functions(func_name);
        return { std::nullopt, std::move(funcs.dwarf_functions) };
    }
    --snip--
    while (op_pos != std::string::npos) {
        --snip--
        if (name[op_pos] == '.' or name[op_pos] == '>') {
            auto member_name_start = op_pos + 1;
            op_pos = name.find_first_of(".-[(,", member_name_start); ❸
            auto member_name = name.substr(member_name_start, op_pos - member_name_start);
            if (name[op_pos] == '(') { ❹
                std::vector<die> funcs;
                auto stripped_value_type = data.value_type().strip_cvref_typedef();
                for (auto& child : stripped_value_type.get_die().children()) {
                    if (child.abbrev_entry()->tag == DW_TAG_subprogram and
                        child.contains(DW_AT_object_pointer) and
                        child.name() == member_name) {
                        funcs.push_back(child);
                    }
                }
                if (funcs.empty()) {
                    sdb::error::send("No such member function");
                }
                return { std::move(data), std::move(funcs) };
            }
            --snip--
        }
        else if (name[op_pos] == '[') {
            --snip--
        }
        op_pos = name.find_first_of(".-[(,"); ❺
    }

    return { std::move(data), {} }; ❻
}
```

我们更新了返回类型以匹配声明，并在对 `find_first_of` 的调用中增加了 `(` 选项 ❶ ❸ ❺，以及给最后两个调用增加了 `,` 选项。接着，我们在 `op_pos` 的声明之后加了一个分支，用来处理所给名字属于非成员函数的情况 ❷。这个分支使用已有的 `sdb::target::find_functions` 函数来定位相关的 DIE，然后返回它们，并把 `std::nullopt` 作为找到的变量（因为这里并没有变量）。

我们还在 `member_name` 的声明之后加了一个分支，用来处理所给名字属于成员函数的情况 ❹。这个分支遍历该函数所属变量的 DIE 的子节点，收集所有名字匹配的非静态成员函数对应的 DIE。我们通过 `DW_AT_object_pointer` 属性来定位非静态成员函数，该属性标识了对应 `this` 指针的形参 DIE。如果我们没有找到任何函数，就抛出一个异常。否则，我们既返回该函数所属的变量，也返回我们找到的名字匹配的函数列表。

最后，我们更新了最终的 `return` 语句，以处理所给名字属于某个变量而非任何函数的情况 ❻。

我们再来增加对"把此前已求值的表达式的结果当作实参，传给其他函数"的支持。例如，我们应该支持下面这样的用法：

```text
sdb> expr get_cat("Marshmallow")
$0: {
        name: "Marshmallow"
        age: 4
}
sdb> expr get_age($0)
$1: 4
sdb> expr $0.give_command("get off the table")
Marshmallow, get off the table
```

我们会给后续求值出来的结果编号，并允许用户传递这些结果——既可以作为普通的函数实参，也可以作为成员函数调用时的对象。在本章后面，我们会给 `sdb::target` 增加一个 `get_expression_result` 函数，它会返回一个表示指定下标处表达式结果的 `sdb::typed_data` 对象。现在，我们先假设它已经存在，并从已有的 `get_initial_variable_data` 里调用它。在 `sdb/src/target.cpp` 中更新这个函数：

```cpp
namespace {
    sdb::typed_data get_initial_variable_data(
          const sdb::target& target, std::string name, sdb::file_addr pc) {
        if (name[0] == '$') {
            auto index = sdb::to_integral<std::size_t>(name.substr(1));
            if (!index) {
                sdb::error::send("Invalid expression result index");
            }
            return target.get_expression_result(*index);
        }

        --snip--
    }
}
```

我们新增了一个 `if` 块，用于处理名字以 `$` 字符开头的情况。如果名字以 `$` 开头，我们就解析跟在它后面的整数，解析失败时抛出异常，然后返回对应下标的表达式结果。

由于我们更改了 `resolve_indirect_name` 的接口，我们需要更新它在 `sdb/tools/sdb.cpp` 的 `handle_variable_command` 中的用法：

```cpp
namespace {
    void handle_variable_read_command(
          sdb::target& target, const std::vector<std::string>& args) {
        --snip--
        auto str = data.variable->visualize(target.get_process());
        --snip--
    }
}
```

我们把 `data->visualize` 改成了 `data.variable->visualize`。

### 解析实参

现在我们可以着手把实参解析成 `sdb::typed_data` 实例了。我们会支持以下几类实参：用 `"` 字符括起来的字符串；用 `'` 字符括起来的字符；布尔值（`true` 或 `false`）；整数；浮点数；变量（可能是间接的，例如 `sy.pet`）；以及我们在上一节增加对支持的表达式先前求值结果。

把实参数据转换成字节向量相当直接，但要生成一个表示数据类型的 `sdb::type` 就复杂得多了，因为 `sdb::type` 是以 DIE 作为主要信息来源的。我们可以去搜索一个类型正确的 DIE；例如，如果用户传入一个整数，我们就可以去找代表 `int` 类型的 DIE，并把这个 DIE 当作数据的类型存下来。但是，因为我们没有实现像整型提升（integral promotions）那样的隐式转换，用户就只能把这些整数传给形参类型恰好是 `int` 的函数，而不能传给 `long`、`unsigned int` 等等。对于 `float` 和 `double` 来说也是同样的道理。因此，我们要扩展 `sdb::type`，使其能表示一些内建类型，并在其余代码里以特殊的方式处理它们。

#### 表示内建类型

扩展 `sdb/include/libsdb/type.hpp` 中 `sdb::type` 的定义，使其能表示内建类型：

```cpp
#include <variant>

namespace sdb {
    enum class builtin_type {
        string, character, integer, boolean, floating_point
    };
    class process;
    class type {
    public:
        type(die die)
            : info_(std::move(die))
        --snip--
        type (builtin_type type)
            : info_(type) {}

        die get_die() const {
            if (!std::holds_alternative<die>(info_)) {
                sdb::error::send("Type is not from DWARF info");
            }
            return std::get<die>(info_);
        }

        builtin_type get_builtin_type() const {
            if (!std::holds_alternative<builtin_type>(info_)) {
                sdb::error::send("Type is not a builtin type");
            }
            return std::get<builtin_type>(info_);
        }

        bool is_from_dwarf() const { return std::holds_alternative<die>(info_); }

    private:
        --snip--
        std::variant<die, builtin_type> info_;
    };
}
```

新增一个 `builtin_type` 枚举，用来表示我们将要支持的各类字面量类型。去掉 `die_` 字段，并引入一个 `info_` 字段，它是一个 `sdb::die` 或 `builtin_type` 的 `std::variant`。把已有的构造函数改成填充 `info_` 字段，然后新增一个接收 `builtin_type` 的构造函数，把它存进这个 variant 成员里。已有的、用于 DIE 的构造函数会继续照常工作，所以我们不需要修改它。把 `get_die` 的实现改成：如果 variant 当前没有持有 `sdb::die`，就抛出异常，否则返回它。同时再增加一个等价的函数，用于取回内建类型。最后，增加一个成员函数，用于返回这个类型是否由 DIE 创建而来。

我们再给 `sdb/src/type.cpp` 中的 `sdb::type::compute_byte_size` 增加对内建类型的支持。在函数的开头做如下修改：

```cpp
std::size_t sdb::type::compute_byte_size() const {
    if (!is_from_dwarf()) {
        switch (get_builtin_type()) {
        case builtin_type::boolean: return 1;
        case builtin_type::character: return 1;
        case builtin_type::integer: return 8;
        case builtin_type::floating_point: return 8;
        case builtin_type::string: return 8;
        }
    }

    auto& die_ = std::get<sdb::die>(info_);
    --snip--
}
```

如果类型不是来自 DWARF 信息，那它就是内建类型。对于布尔值和字符，我们返回 1；对于整数类型，我们返回 8（也就是说，对于整数和浮点类型，我们分别默认使用 `long` 和 `double`）。如果类型确实来自 DWARF 信息，我们就取一个对 DIE 的引用。我把它命名为结尾带下划线的 `die_`，这样就不必改动函数其余部分的代码；当然，如果你愿意，也可以给它起一个不带下划线的名字，并做相应的查找替换。

我们再来实现 `to_byte_vec` 和 `to_byte_span` 函数，它们在本章中会很有用，用于把一个对象转换成它的字节表示的 vector 或 span。在 `sdb/include/bit.hpp` 中实现这两个函数：

```cpp
namespace sdb {
    template <class From>
    sdb::span<const std::byte> to_byte_span(const From& from) {
        return { as_bytes(from), sizeof(From) };
    }

    template <class From>
    std::vector<std::byte> to_byte_vec(const From& from) {
        std::vector<std::byte> ret(sizeof(From));
        std::memcpy(ret.data(), as_bytes(from), sizeof(From));
        return ret;
    }
}
```

`to_byte_span` 函数返回一个从对象开头一直到结尾的字节 span。`to_byte_vec` 函数则把字节表示拷贝进一个 vector。

#### 解析单个实参

有了这些支持，我们就能实现一个 `parse_argument` 函数，把一个字符串实参转换成一个 `sdb::typed_data` 对象。在 `sdb/src/target.cpp` 中实现它。这个函数相当长，所以我们分几段来实现：

```cpp
namespace {
    sdb::typed_data parse_argument(
        sdb::target& target, pid_t tid, std::string_view arg) {
        if (arg.empty()) {
            sdb::error::send("Empty argument");
        }
        if (arg.size() > 2 and arg[0] == '"' and arg[arg.size() - 1] == '"') {
            auto ptr = target.inferior_malloc(arg.size() - 1);
            std::string arg_str{ arg.substr(1, arg.size() - 2) };
            auto data_ptr = reinterpret_cast<const std::byte*>(arg_str.data());
            sdb::span<const std::byte> data = {
                data_ptr, arg_str.size() + 1 };
            target.get_process().write_memory(ptr, data);
            return { sdb::to_byte_vec(ptr), sdb::builtin_type::string };
        }

        else if (arg == "true" or arg == "false") {
            auto value = arg == "true";
            return { sdb::to_byte_vec(value), sdb::builtin_type::boolean };
        }
        else if (arg[0] == '\'') {
            if (arg.size() != 3 or arg[2] != '\'') {
                sdb::error::send("Invalid character literal");
            }
            return { sdb::to_byte_vec(arg[1]), sdb::builtin_type::character };
        }
        else if (arg[0] == '-' or std::isdigit(arg[0])) {
            if (arg.find(".") != std::string::npos) {
                auto value = sdb::to_float<double>(arg);
                if (!value) {
                    sdb::error::send("Invalid floating point literal");
                }
                return { sdb::to_byte_vec(*value), sdb::builtin_type::floating_point };
            }
            else {
                auto value = sdb::to_integral<std::int64_t>(arg);
                if (!value) {
                    sdb::error::send("Invalid integer literal");
                }
                return { sdb::to_byte_vec(*value), sdb::builtin_type::integer };
            }
        }
        else {
            auto pc = target.get_pc_file_address(tid);
            auto res = target.resolve_indirect_name(std::string(arg), pc);
            if (!res.funcs.empty()) {
                sdb::error::send("Nested function calls not supported");
            }
            return *res.variable;
        }
    }
}
```

如果实参为空，我们就抛出一个异常。否则，如果实参是用 `"` 字符括起来的，那它就是一个字符串实参，我们需要把这个字符串拷贝进运行中的进程的内存里。在执行这次拷贝之前，我们需要先在被调试进程里分配足够的内存来存放数据。为此，我们会在本章后面写一个 `sdb::target::inferior_malloc` 函数，它会在运行中的进程里调用 `malloc` 并返回结果。现在，我们先假设这个函数已经存在，并用字符串的大小去调用它。这个大小是所给实参减一，因为我们既不包含任何一个引号字符，但确实需要包含空终止符。完成分配之后，我们把数据拷贝进分配好的内存，并返回一个以得到的指针值为内容的 `sdb::typed_data` 对象。

其余几种情况更简单，因为我们不需要分配任何东西。如果实参是 `true` 或 `false`，我们就把它作为 `builtin_type::boolean` 返回其值。对于字符字面量，我们取出引号之间的中间那个字符，并以 `builtin_type::character` 类型返回，如果字面量不合法就抛出异常。如果实参以 `-` 字符或数字开头，那它要么是浮点字面量，要么是整数字面量。如果它包含小数点，我们就尝试把它解析成浮点数；否则，就把它当作有符号整数来解释。最后，如果以上都不是，那它就应当是一个变量名，于是我们调用 `resolve_indirect_name` 去查找这个变量，如果我们拿到了任何函数 DIE 就抛出异常，然后返回找到的变量。

#### 收集所有实参

既然已经能解析单个实参，我们就可以写一个函数来解析所有实参。这次解析应当产生一个 `std::vector<sdb::typed_data>`，其中放着我们打算传给函数的全部实参。它还需要处理隐式对象实参（即 `this` 指针）——在用户试图调用成员函数的情况下就会出现这种实参。按照 Itanium ABI 的规定，隐式对象实参是通过在函数的形参列表最前面加上一个指向该对象的指针来传递的。在 `sdb/src/target.cpp` 中实现 `collect_arguments`：

```cpp
namespace {
    std::vector<sdb::typed_data> collect_arguments(
          sdb::target& target, pid_t tid, std::string_view arg_string,
          const std::vector<sdb::die>& funcs,
          std::optional<sdb::typed_data> object) {
        std::vector<sdb::typed_data> args;
        auto& proc = target.get_process();

        if (object) {
            std::vector<std::byte> data;
            if (object->address()) { ❶
                data = sdb::to_byte_vec(*object->address());
            }
            else { ❷
                auto& regs = proc.get_registers(tid);
                auto rsp = regs.read_by_id_as<std::uint64_t>(sdb::register_id::rsp);
                rsp -= object->value_type().byte_size();
                proc.write_memory(sdb::virt_addr{ rsp }, object->data());
                regs.write_by_id(sdb::register_id::rsp, rsp, true);
                data = sdb::to_byte_vec(rsp);
            }
            auto obj_ptr_die = funcs[0][DW_AT_object_pointer].as_reference(); ❸
            auto this_type = obj_ptr_die[DW_AT_type].as_type();
            args.push_back({ std::move(data), this_type });
        }

        auto args_start = 1; ❹
        auto args_end = arg_string.find(')');

        while (args_start < args_end) {
            auto comma_pos = arg_string.find(',', args_start);
            if (comma_pos == std::string::npos) {
                comma_pos = args_end;
            }
            auto arg_expr = arg_string.substr(args_start, comma_pos - args_start);
            args.push_back(parse_argument(target, tid, arg_expr));
            args_start = comma_pos + 1;
        }
        return args;
    }
}
```

我们先初始化要返回的容器，并取一个对当前进程的引用。如果有一个要传给成员函数的隐式对象实参，我们就处理它。如果我们手上有这个变量的地址 ❶，那事情就简单了：我们直接把这个指针存为实参的数据。否则，我们就把这个对象溢出（spill）到栈上 ❷。为此，我们读出当前的栈指针值，再减去对象的大小。（我们做减法而不是加法，是因为在 x64 上栈是向零方向向下生长的。）我们把对象的数据写入新的栈指针位置，更新线程寄存器里的栈指针，并把栈指针的新值作为实参数据存下来。

在算好实参的数据之后，我们取出由函数的 `DW_AT_object_pointer` 属性所引用的 DIE ❸。这个 DIE 应当带有 `DW_TAG_formal_parameter` 标签，并有一个 `DW_AT_type` 属性指向 `this` 指针的类型。这样我们就能创建一个新的 `typed_data` 对象来表示 `this` 指针，并把它压入空的 `args` vector。

处理完隐式对象实参之后，我们再来处理所有其他的实参。我们期望 `arg_string` 是一个包含了函数全部实参的字符串，包括左右两个括号。因此，第一个实参的起始字符串下标是 1，而结束位置则是右括号所在的位置。我们把这两个值存下来 ❹，然后只要还有数据要处理就一直循环。对于每一个实参，我们找到标记它结尾的逗号。如果找不到逗号，我们就改用右括号的下标作为这个实参的结束标记。我们抽出包含下一个实参的子串，把它传给前面写好的 `parse_argument` 函数，并把结果压入 `args` vector。在下一次循环迭代之前，我们把 `args_start` 更新为逗号之后的第一个字符。最后，我们返回算好的实参。

### 重载决议

既然已经能找出程序可能调用的那一组函数，并把它们的实参解析出来，我们就可以着手做重载决议（overload resolution）了。重载决议是指：把传给函数的实参，与众多潜在重载的形参逐一比对，然后选出形参与实参最匹配的那一个重载。要像 C++ 编译器那样精确地做重载决议，是极其复杂的；我们这里要实现的是一个大幅简化过的版本，虽然不够精确、也不够完整，但在很多情况下都够用。

为了支持重载决议，我们给 `sdb::die` 增加一个 `parameter_types` 函数，以便更轻松地取回一个函数 DIE 的形参类型列表。在 `sdb/include/libsdb/dwarf.hpp` 中声明它：

```cpp
namespace sdb {
    class die {
    public:
        --snip--
        std::vector<type> parameter_types() const;
    };
}
```

在 `sdb/src/dwarf.cpp` 中定义这个函数：

```cpp
std::vector<sdb::type> sdb::die::parameter_types() const {
    std::vector<type> ret;
    if (!abbrev_->tag == DW_TAG_subprogram) return ret;
    for (auto& c : children()) {
        if (c.abbrev_entry()->tag == DW_TAG_formal_parameter) {
            ret.push_back(c[DW_AT_type].as_type());
        }
    }
    return ret;
}
```

如果 DIE 不是一个 subprogram，我们就返回一个空 vector。否则，我们就遍历该 DIE 的所有子节点，把找到的任何一个 `DW_TAG_formal_parameter` DIE 的类型压入容器。最后，返回算好的 vector。

现在我们可以实现 `resolve_overload`，在 `sdb/src/target.cpp` 中执行那个被大幅简化过的重载决议：

```cpp
namespace {
    sdb::die resolve_overload(
          const std::vector<sdb::die>& funcs,
          const std::vector<sdb::typed_data>& args) {
        std::optional<sdb::die> matching_func;
        for (auto& func : funcs) {
            bool matches = true;
            auto arg_it = args.begin();
            auto params = func.parameter_types();

            if (args.size() == params.size()) {
                for (auto param_it = params.begin();
                    arg_it != args.end();
                    ++param_it, ++arg_it) {
                    if (*param_it != arg_it->value_type()) {
                        matches = false;
                        break;
                    }
                }
            }
            else {
                matches = false;
            }

         ❶ if (matches) {
                if (matching_func) sdb::error::send("Ambiguous function call");
                matching_func = func;
            }
        }
        if (!matching_func) sdb::error::send("No matching function");
        return *matching_func;
    }
}
```

我们遍历所给的候选函数，寻找匹配项。如果实参的数量与形参的数量相等，并且每个形参类型都等于对应实参的值类型，我们就认为这是一个匹配。

如果我们找到了一个匹配 ❶，就把它存为已匹配的函数。如果我们此前已经找到了一个匹配函数，那我们就认为这次函数调用是模棱两可的（ambiguous），并抛出一个异常。在检查完所有候选之后，如果我们没有找到任何匹配函数，就抛出一个异常；否则，返回那个匹配项。

我们的重载决议实现依赖于 `sdb::type` 的相等检查。接下来就来实现它。在 `sdb/include/libsdb/type.hpp` 中，为 `operator==` 添加一个声明，并以它为基础实现 `operator!=`：

```cpp
namespace sdb {
    class type {
    public:
        --snip--
        bool operator==(const type& rhs) const;
        bool operator!=(const type& rhs) const {
            return !(*this == rhs);
        }
        --snip--
    }
}
```

`operator!=` 的实现就是对 `operator==` 的结果取反。

在 `sdb/src/type.cpp` 中实现 `operator==`。因为我们走的是简化路线，所以这个结果在很多情况下是不准确的。举例来说，我们不会考虑 const 限定，因此也就无法调用那些基于 constness 进行重载的函数。我们会分几段来实现这个函数。首先，处理两个类型都是内建类型的情况：

```cpp
bool sdb::type::operator==(const type& rhs) const {
    if (!is_from_dwarf() and !rhs.is_from_dwarf()) {
        return get_builtin_type() == rhs.get_builtin_type();
    }
```

在这种情况下，我们比较每个类型的内建类型是否相等。

接下来，处理其中一个类型是内建类型、另一个不是的情况。我们希望同时支持 `a_builtin_type == a_dwarf_type` 和 `a_dwarf_type == a_builtin_type`，但又不想为检查两边各重复写一大堆代码，所以我们要先尝试取出指向每个类型的指针：

```cpp
    const sdb::type* from_dwarf = nullptr;
    const sdb::type* builtin = nullptr;
    if (!is_from_dwarf()) {
        from_dwarf = &rhs;
        builtin = this;
    }
    else if (!rhs.is_from_dwarf()) {
        from_dwarf = this;
        builtin = &rhs;
    }
```

我们根据哪一边是 DWARF 类型、哪一边是内建类型，把 `from_dwarf` 和 `builtin` 指针分别赋给左操作数和右操作数。

接下来，我们处理类型比较。对于基础的 DWARF 类型，我们根据它的编码（encoding）与内建类型进行比对。对于指针类型，我们唯一支持的内建类型是字符串，因此我们要确保这个 DWARF 指针类型指向一个字符类型，并且内建类型是字符串：

```cpp
if (from_dwarf and builtin) {
    auto die = from_dwarf->strip_cvref_typedef().get_die();
    auto tag = die.abbrev_entry()->tag;
    if (tag == DW_TAG_base_type) {
        switch (die[DW_AT_encoding].as_int()) {
        case DW_ATE_boolean:
            return builtin->get_builtin_type() == builtin_type::boolean;
        case DW_ATE_float:
            return builtin->get_builtin_type() == builtin_type::floating_point;
        case DW_ATE_signed:
        case DW_ATE_unsigned:
            return builtin->get_builtin_type() == builtin_type::integer;
        case DW_ATE_signed_char:
        case DW_ATE_unsigned_char:
            return builtin->get_builtin_type() == builtin_type::character;
        default:
            return false;
        }
    }
    if (tag == DW_TAG_pointer_type) {
        return die[DW_AT_type].as_type().is_char_type() and
            builtin->get_builtin_type() == builtin_type::string;
    }
    return false;
}
```

最后，处理两个类型都来自 DWARF 的情况。在这种情况下，我们会去掉两个类型上的限定符、引用、typedef 和指针，然后比较它们的名字。如果名字相等，就返回 `true`；否则返回 `false`：

```cpp
    auto lhs_stripped = strip_all();
    auto rhs_stripped = rhs.strip_all();

    auto lhs_name = lhs_stripped.get_die().name();
    auto rhs_name = rhs_stripped.get_die().name();
    if (lhs_name and rhs_name and *lhs_name == *rhs_name)
        return true;

    return false;
}
```

这对我们的需求来说已经够用了。如果你希望支持更多的表达式求值场景，随时可以自行扩充这个实现。

### 调用约定

我们要调用的函数，期望所有传入的实参都处在 SYSV 与 Itanium ABI 的调用约定（calling convention）所规定的位置上。这些规则相当复杂，因为我们需要能够传递任意类型的对象，而且出于性能考虑，在可能的情况下还应该使用寄存器而不是 RAM。在动手写求值表达式的代码之前，我们先来复习一下这些调用约定。

#### 参数分类

SYSV ABI 定义了若干参数类（parameter class），用来指示不同实参应该放在哪里：

| 类 | 说明 |
|---|---|
| INTEGER | 在通用寄存器（GPR）中传递和返回的类型 |
| SSE | 在 xmm 寄存器的低 8 字节中传递和返回的类型 |
| SSEUP | 在 xmm 寄存器的高位字节中传递和返回的类型 |
| X87 | 在 st 寄存器的低 8 字节中返回的类型 |
| X87UP | 在 st 寄存器的高 2 字节中返回的类型 |
| COMPLEX_X87 | 在两个 st 寄存器中返回的类型 |
| NO_CLASS | 用作填充、空结构体与联合体的默认类 |
| MEMORY | 在栈上传递和返回的类型 |

为了定位实参与返回值，我们必须按照这些类来对类型排序。我们把所有实参按每 8 字节一组进行分类，SYSV ABI 形象地把这样的 8 字节称为八字节组（eightbyte）。下面是对基本类型（即除类类型与数组类型之外的所有类型）进行分类的规则：

- 我们把指针，以及能够放进一个八字节组的整数类型，归入 INTEGER 类。
- 我们把能够放进一个八字节组的浮点类型，以及 `__m64`（配合某些 MMX 函数使用的类型），归入 SSE 类。
- 我们把 `__m128`（配合某些 XMM 函数使用的类型）以及能够放进 2 个八字节组的浮点类型拆成两半，把低有效位的一半归入 SSE 类、高有效位的一半归入 SSEUP 类。
- 我们把 `__m256`（配合某些 AVX 函数使用的类型）拆成 4 个八字节组，把最低有效位的那个归入 SSE 类，其余的归入 SSEUP 类。
- 我们把 `long double` 拆成 2 个八字节组，把最低有效位的 64 比特归入 X87 类，把最高有效位的 16 比特（外加 6 字节的填充）归入 X87UP 类。
- 我们把 `__int128` 当作由两个 64 位整数组成，但有一个例外：存放在内存中的 `__int128` 类型实参必须按 16 字节而非 8 字节对齐。
- 我们把 C++ 中的 `std::complex<T>` 或 C99 中的 `complex T` 当作由两个类型为 `T` 的对象组成。
- 我们把 `complex long double` 归入 COMPLEX_X87 类。

其中有一些类型（比如 `complex long double`）非常罕见，连 GDB 都不支持。为了简单起见，也与我们现有的寄存器支持保持一致，我们不会支持 `__m64`、`__m128`、`__m256`、`__int128` 或复数类型。其他所有类型我们都会支持。

类类型与联合类型的分类要复杂得多，并且分为多个阶段。某些 C++ 类型无法在寄存器里传递，因为拷贝或销毁它们还需要额外的步骤。我们用一个相当长的术语来称呼这类类型：对调用而言非平凡（NTFPOC，non-trivial for the purposes of calls）。按照 Itanium ABI 的定义，如果一个类型拥有非平凡的拷贝构造函数、移动构造函数或析构函数，或者它的所有拷贝和移动构造函数都已被删除，那它就是 NTFPOC。

在以下几种情形下，一个类型会拥有非平凡的拷贝或移动构造函数或析构函数：如果它是由用户定义的、而非在首次声明时隐式或默认（defaulted）定义的；如果该类型拥有任何虚成员或虚基类；或者如果有任何成员或基类拥有非平凡的拷贝或移动构造函数或析构函数。对调用而言非平凡的类型是通过不可见引用（invisible reference）传递的：它们在实参列表中被替换成一个指向该对象的指针，而这个指针被归入 INTEGER 类。

NTFPOC 与 C++ 中"平凡可复制（trivial copyability）"的概念非常接近，但两者并不完全一样：平凡可复制性还对赋值运算符有额外的约束。我们不会支持以值的方式传递 NTFPOC 类型，因为这需要我们手动为函数里每一个 NTFPOC 实参调用拷贝构造函数，并且可能还需要手动调用析构函数。借助本章将要写出的支持，这当然是可以实现的，但它会让实现进一步复杂化，而这一章已经够长、够复杂了。

如果一个类型大于 8 个八字节组，或者包含未能按预期边界对齐的字段，那它就被归入 MEMORY 类。这个类型的每个八字节组会被分别分类。属于某个八字节组的每个字段都会被分类，并依照下列规则合并成该八字节组的一个类（这些规则自上而下执行，也就是说，一旦某条规则匹配，合并结果就确定了）：

- 如果两个类相同，结果就是这个类。
- 如果其中一个类是 NO_CLASS，结果就是另一个类。
- 如果其中一个类是 MEMORY，结果就是 MEMORY。
- 如果其中一个类是 INTEGER，结果就是 INTEGER。
- 如果其中一个类是 X87、X87UP 或 COMPLEX_X87，结果就是 MEMORY。
- 否则，结果就是 SSE。

在类型的所有八字节组都分类完毕之后，还要进行一个合并后的清理步骤，它遵循下列规则，同样是自上而下执行：

- 如果其中一个类是 MEMORY，我们就把所有类都设为 MEMORY。
- 如果一个 X87UP 类前面没有 X87 类，我们就把所有类都设为 MEMORY。
- 如果类型大于 2 个八字节组，且第一个类不是 SSE，或者其他任何类不是 SSEUP，我们就把所有类都设为 MEMORY。这是为了支持把带有大型向量成员（如 `__m256`）的类型通过寄存器传递。注意，既然我们并不支持传递向量类型，我们可以把大于 2 个八字节组的所有类类型都视为在内存中传递。
- 如果 SSEUP 前面没有 SSE 或 SSEUP，它就改成 SSE。

#### 传递实参

为了把实参传给一个函数，我们首先按照你刚刚读到的算法，从左到右把所有实参分类。根据每个实参的类，该实参可能被放置在内存里，也可能被拷贝进寄存器。每个实参的每个八字节组都会被单独考虑。分配算法如下：

- 如果类是 MEMORY，这个八字节组就被分配到栈上。此外，如果一个实参的某个八字节组本应分配到寄存器、但已经没有可用的寄存器了，那么整个实参都会被分配到栈上。
- 如果类是 INTEGER，这个八字节组就被分配到 `rdi`、`rsi`、`rdx`、`rcx`、`r8`、`r9` 中下一个可用的寄存器。
- 如果类是 SSE，这个八字节组就被分配到 xmm 寄存器中下一个可用的那个，从 `xmm0` 开始，一直用到 `xmm7`。
- 如果类是 SSEUP，这个八字节组就被分配到前一个已分配的 xmm 寄存器里的下一个可用的八字节组。
- 如果类是 X87、X87UP 或 X87_COMPLEX，这个八字节组就被分配到栈上；X87 对象只有在作为函数返回值时才会被分配到寄存器。

**表 21-1：整型与 SSE 参数的寄存器分配顺序**

| 顺序 | 整型寄存器（INTEGER 类） | SSE 寄存器（SSE 类） |
|---|---|---|
| 1 | rdi | xmm0 |
| 2 | rsi | xmm1 |
| 3 | rdx | xmm2 |
| 4 | rcx | xmm3 |
| 5 | r8 | xmm4 |
| 6 | r9 | xmm5 |
| 7 | — | xmm6 |
| 8 | — | xmm7 |

分配到栈上的实参按逆序压栈：从右到左。也就是说，在所有实参都压栈之后，最左边的实参会出现在栈顶。这是为了简化 varargs 函数的实现。如果被调用的函数是一个 varargs 函数，那么 `al` 寄存器必须存放所分配的向量（SSE）寄存器的数量。

#### 返回值

为了确定函数返回值的位置，我们用前面描述的算法对返回类型分类，并单独考虑该类型的每一个八字节组。然后，我们执行下列算法：

- 如果类是 MEMORY，调用者必须给返回值分配存储空间，并把这块存储的地址当作函数的第一个实参（放在 `rdi` 寄存器里）传进去。这通常是通过在调用者的栈上分配空间来完成的。返回时，`rax` 寄存器会存放刚才传进去的那个地址。
- 如果类是 INTEGER，这个八字节组就被分配到 `rax` 和 `rdx` 中下一个可用的寄存器。
- 如果类是 SSE，这个八字节组就被分配到 `xmm0` 和 `xmm1` 中下一个可用的寄存器。
- 如果类是 SSEUP，这个八字节组就被分配到前一个已分配的 xmm 寄存器里的下一个可用的八字节组。
- 如果类是 X87，这个八字节组就被分配到 `st0` 寄存器。
- 如果类是 X87UP，这个八字节组就被分配到 `st0` 寄存器的高位比特。
- 如果类是 COMPLEX_X87，表示该数实部的八字节组被分配到 `st0`，表示虚部的八字节组被分配到 `st1`。

**表 21-2：返回值的寄存器分配**

| 类 | 寄存器 |
|---|---|
| MEMORY | rax（存放调用者所分配的返回槽地址） |
| INTEGER | rax、rdx（按顺序） |
| SSE | xmm0、xmm1（按顺序） |
| SSEUP | 前一个已分配的 xmm 寄存器中的下一个八字节组 |
| X87 | st0 |
| X87UP | st0 的高位比特 |
| COMPLEX_X87 | 实部在 st0，虚部在 st1 |

### 在调试器里调用函数

理论部分告一段落，我们可以开始为实现"在调试器里调用函数"写一些必要的支持了。我们先写一个函数，来处理在 inferior 中调用（inferior call）一个函数的底层细节。

#### 执行低级的 inferior 调用

我们要写的第一个函数不会去处理实参或返回值；它只负责设置好返回地址、跳转到标记某个函数起始位置的地址，并在函数执行完毕后恢复原先那一组寄存器。我们把这个函数命名为 `sdb::process::inferior_call`。在 `sdb/include/libsdb/process.hpp` 中声明它：

```cpp
namespace sdb {
    class process {
    public:
        --snip--
        sdb::registers inferior_call(
            sdb::virt_addr func_addr, sdb::virt_addr return_addr,
            const sdb::registers& regs_to_restore,
            std::optional<pid_t> otid = std::nullopt);
        --snip--
    };
}
```

`inferior_call` 函数接收一个要调用的函数的地址、一个返回地址（调用者应当已经在它上面设好了断点）、一组在函数调用结束后要恢复的寄存器，以及一个可选的、用来执行这次调用的线程。它返回函数调用结束后、但在寄存器被恢复成旧值之前的那一组寄存器状态。

在 `sdb/src/process.cpp` 中实现 `inferior_call`：

```cpp
sdb::registers sdb::process::inferior_call(
      sdb::virt_addr func_addr, sdb::virt_addr return_addr,
      const sdb::registers& regs_to_restore, std::optional<pid_t> otid) {
    auto tid = otid.value_or(current_thread_);
    auto& regs = get_registers(tid);

    regs.write_by_id(sdb::register_id::rip, func_addr.addr(), true);

    auto rsp = regs.read_by_id_as<std::uint64_t>(sdb::register_id::rsp);

    rsp -= 8;
    write_memory(
        sdb::virt_addr{ rsp }, sdb::to_byte_span(return_addr.addr()));
    regs.write_by_id(sdb::register_id::rsp, rsp, true);

    resume(tid);
    auto reason = wait_on_signal(tid);
    if (reason.reason != sdb::process_state::stopped) {
        sdb::error::send("Function call failed");
    }

    auto new_regs = regs;
    regs = regs_to_restore;
    regs.flush();
    if (target_) target_->notify_stop(reason);

    return new_regs;
}
```

我们照例先确定要操作的线程 ID，具体取决于用户传进来的参数。为了省事，我们也取一个对该线程寄存器的引用。我们把程序计数器设为要调用的那个函数的地址。返回地址应当正好放在栈顶，因此我们在栈上分配 8 字节，把返回地址拷贝进这块分配好的空间，并更新 inferior 里的栈指针。

这个函数假设返回地址上已经设好了断点（由调用者负责），于是我们恢复线程运行，等到它停下，如果它退出了就抛出一个异常。最后，我们把寄存器恢复到它们原先的值，并通知 target 发生了一次停止，以便它能更新自己的数据结构。注意，`regs` 是一个引用，所以把 `regs_to_restore` 赋给它，就是对当前线程的寄存器执行了更新。最后，我们返回调用结束后的寄存器状态。

#### 为实参分配内存

有了 `inferior_call` 在手，我们现在可以实现 `sdb::inferior_malloc` 了，我们在解析字符串实参时用过它。它接收一个要分配的字节数，并返回一个标记着已分配区域起始位置的虚拟地址。我们也可以定义一个 `inferior_free` 函数，但我们要分配的区域应该在整个程序的生命周期内都存在，所以我们就懒得去释放它们了。在 `sdb/include/libsdb/target.hpp` 中声明 `inferior_malloc`：

```cpp
namespace sdb {
    class target {
    public:
        --snip--
        virt_addr inferior_malloc(std::size_t size);
        --snip--
    };
}
```

在 `sdb/src/target.cpp` 中定义 `inferior_malloc`：

```cpp
sdb::virt_addr sdb::target::inferior_malloc(std::size_t size) {
    auto saved_regs = process_->get_registers();

    auto malloc_funcs = find_functions("malloc").elf_functions;
    auto malloc_func = std::find_if(
        malloc_funcs.begin(), malloc_funcs.end(), [](auto& sym) {
            return sym.second->st_value != 0;
        });
    if (malloc_func == malloc_funcs.end()) {
        error::send("malloc not found");
    }

    file_addr malloc_addr{
        *malloc_func->first, malloc_func->second->st_value };
    auto call_addr = malloc_addr.to_virt_addr();

    auto entry_point = virt_addr{ process_->get_auxv()[AT_ENTRY] };
    breakpoints_.get_by_address(entry_point).install_hit_handler([&] {
        return false;
    });

    process_->get_registers().write_by_id(register_id::rdi, size, true);

    auto new_regs = process_->inferior_call(
        call_addr, entry_point, saved_regs);
    auto result = new_regs.read_by_id_as<std::uint64_t>(register_id::rax);

    return virt_addr{ result };
}
```

首先，我们保存下寄存器的当前状态，以便 `inferior_call` 能够恢复它们。然后我们去找 `malloc` 的定义，它位于 libc 的实现里。我们假设用户没有在使用 libc 的调试版本，所以 `sdb::target::find_functions` 会在 ELF 符号表里找到它，而不是在 DWARF 信息里。如果你愿意支持 libc 的调试版本，也可以两边都查一下。

可能会有好几个符号都匹配 `malloc`，其中一些是未定义的，所以我们去找第一个拥有符号值的，它会对应于 libc 共享库里 `malloc` 的文件地址。如果我们找不到 `malloc`，就抛出一个错误；否则，我们就用找到的符号创建一个 `file_addr`，并把它转换成虚拟地址。

回想一下本章开头说过，我们会用入口点作为调用的返回地址。我们定位入口点断点，并用一个返回 `false` 的命中处理器替换掉它原来的命中处理器——这样一来，当断点被命中时，进程就不会立即恢复运行。我们按照调用约定，把要分配的字节数写入 `rdi`，以此作为 `malloc` 的实参。然后我们调用 `inferior_call`，并把调用 `malloc` 所得到的寄存器保存下来。回想一下，指针返回值通常存放在 `rax` 寄存器里。因此，我们从返回的寄存器里读出 `rax`，并把它当作虚拟地址返回。

#### 参数分类（实现）

既然已经在底层支持了函数调用，我们就可以考虑再往上一层：设置实参。为此，我们需要实现本章前面学过的那些用于分类实参的算法。

我们会创建一个枚举来表示实参类，并扩展 `sdb::type`，为其增加一些函数：获取该类型的参数类、检查它是否含有未对齐的字段、计算它的预期对齐、以及检查该实参是否为 NTFPOC。在 `sdb/include/libsdb/type.hpp` 中做如下修改：

```cpp
namespace sdb {
    enum class parameter_class {
        integer, sse, sseup, x87, x87up, complex_x87,
        memory, no_class
    };

    class type {
    public:
        --snip--
        std::size_t alignment() const;
        bool has_unaligned_fields() const;
        bool is_non_trivial_for_calls() const;
        std::array<parameter_class, 2> get_parameter_classes() const;
        --snip--
    };
}
```

`sdb::parameter_class` 枚举对应于你已经了解过的那一组类。因为我们不会支持传递像 `__m256` 这样的向量类型，所以对于任何给定的类型，我们都只需要考虑 2 个八字节组，因此 `get_parameter_classes` 返回的是一个长度为 2 的 `parameter_class` 数组，每个八字节组对应一个。

#### 获取参数类

接下来，我们来获取类型的参数类。在 `sdb/src/type.cpp` 中实现 `get_parameter_classes`：

```cpp
std::array<sdb::parameter_class, 2> sdb::type::get_parameter_classes() const {
    std::array<parameter_class, 2> classes = {
        parameter_class::no_class, parameter_class::no_class };

    if (!is_from_dwarf()) {
        switch (get_builtin_type()) {
        case builtin_type::boolean: classes[0] = parameter_class::integer; break;
        case builtin_type::character: classes[0] = parameter_class::integer; break;
        case builtin_type::integer: classes[0] = parameter_class::integer; break;
        case builtin_type::floating_point: classes[0] = parameter_class::sse; break;
        case builtin_type::string: classes[0] = parameter_class::integer; break;
        }
        return classes;
    }

    auto stripped = strip_cv_typedef();
    auto die = stripped.get_die();
    auto tag = die.abbrev_entry()->tag;
    if (tag == DW_TAG_base_type and stripped.byte_size() <= 8) {
        switch (die[DW_AT_encoding].as_int()) {
        case DW_ATE_boolean: classes[0] = parameter_class::integer; break;
        case DW_ATE_float: classes[0] = parameter_class::sse; break;
        case DW_ATE_signed: classes[0] = parameter_class::integer; break;
        case DW_ATE_signed_char: classes[0] = parameter_class::integer; break;
        case DW_ATE_unsigned: classes[0] = parameter_class::integer; break;
        case DW_ATE_unsigned_char: classes[0] = parameter_class::integer; break;
        default: sdb::error::send("Unimplemented base type encoding");
        }
    }
    else if (tag == DW_TAG_pointer_type or
        tag == DW_TAG_reference_type or
        tag == DW_TAG_rvalue_reference_type) {
        classes[0] = parameter_class::integer;
    }
    else if (tag == DW_TAG_base_type and
        die[DW_AT_encoding].as_int() == DW_ATE_float and
        stripped.byte_size() == 16) {
        classes[0] = parameter_class::x87;
        classes[1] = parameter_class::x87up;
    }
    else if (tag == DW_TAG_class_type or
        tag == DW_TAG_structure_type or
        tag == DW_TAG_union_type or
        tag == DW_TAG_array_type) {
        classes = classify_class_type(*this);
    }
    return classes;
}
```

我们把类初始化为 `no_class` ❶。我们先处理内建类型，也就是用户在命令行上传入的字面量实参 ❷。除了浮点数我们给它归入 SSE 类之外，我们给其他所有类型都归入 INTEGER 类。我们给字符串实参归入 INTEGER 类，是因为我们会传一个指向字符串起始位置的指针，而指针是归入 INTEGER 类的。

接着，我们处理来自程序本身的实参（即具名变量），从能放进单个八字节组的基础类型开始 ❸。我们按照分类算法为它们指定相应的类。

接下来，我们处理指针与引用类型 ❹。Itanium ABI 规定，我们应该把 C++ 引用（包括左值引用和右值引用）当作指向被引用对象的指针来传递，因此我们把它们归入 INTEGER 类，和指针一样。我们还处理大于单个八字节组的基础类型 ❺。由于我们在实现中做了简化，这些类型里只包含 `long double`。

最后，我们通过调用一个我们接下来要写的 `classify_class_type` 函数来处理类类型与数组类型，然后返回 ❻。注意，在 C 和 C++ 中，数组形式的函数形参实际上是指针形参。也就是说，下面这两个函数声明是等价的：

```cpp
void takes_pointer(int p[]);
void takes_pointer(int* p);
```

DWARF 信息反映了这一点；在这两种情况下，它都会有一个指向 `DW_TAG_pointer_type` DIE 的 formal parameter DIE。不过，在调用者传入一个带有数组成员的类类型时，我们仍然需要处理数组类型。在那种情形下，我们应该把这个数组当作一个拥有数组每个元素的成员的类来对待。只要它足够小、并且所存储的类型能用寄存器传递，我们就能通过寄存器来传递它。

#### 对类类型与数组类型分类

为了对类和数组分类，我们接下来实现 `classify_class_type`：

```cpp
namespace {
    std::array<sdb::parameter_class, 2> classify_class_type(
          const sdb::type& type) {
        if (type.is_non_trivial_for_calls()) {
            sdb::error::send("NTFPOC types are not supported");
        }

        if (type.byte_size() > 16 or
            type.has_unaligned_fields()) {
            return {
                sdb::parameter_class::memory,
                sdb::parameter_class::memory
            };
        }

        std::array<sdb::parameter_class, 2> classes = {
            sdb::parameter_class::no_class,
            sdb::parameter_class::no_class
        };

        if (type.get_die().abbrev_entry()->tag == DW_TAG_array_type) {
            auto value_type = type.get_die()[DW_AT_type].as_type();
            classes = value_type.get_parameter_classes();
            if (type.byte_size() > 8 and classes[1] == sdb::parameter_class::no_class) {
                classes[1] = classes[0];
            }
        }
        else {
            for (auto child : type.get_die().children()) {
                if (child.abbrev_entry()->tag == DW_TAG_member and
                    child.contains(DW_AT_data_member_location) or
                    child.contains(DW_AT_data_bit_offset)) {
                    classify_class_field(type, child, classes, 0);
                }
            }
        }

        if (classes[0] == sdb::parameter_class::memory or
            classes[1] == sdb::parameter_class::memory) {
            classes[0] = classes[1] = sdb::parameter_class::memory;
        }
        else if (classes[1] == sdb::parameter_class::x87up and
            classes[0] != sdb::parameter_class::x87) {
            classes[0] = classes[1] = sdb::parameter_class::memory;
        }

        return classes;
    }
}
```

如果类型是 NTFPOC，我们就抛出一个异常，因为我们不支持以值的方式传递这类类型 ❶。如果类型大于 2 个八字节组，或者含有未对齐的字段，我们就通过内存来传递它 ❷。

接下来，我们处理这个类型可以放在寄存器里的情况——具体取决于它的成员是什么。我们把类初始化为 NO_CLASS 类 ❸。如果类型是数组 ❹，我们就对它的元素类型进行分类，并把结果当作这个数组的类。如果数组大于一个八字节组、但它的元素能放进单个八字节组，我们就把第一个八字节组的参数类复制给第二个，让它们以相同的方式处理。如果类型是类类型或联合类型 ❺，我们就遍历所有非静态数据成员，并用一个我们稍后会写的 `classify_class_field` 函数对它们进行分类。传给这个函数的最后一个参数是该字段的位偏移，我们会用它来支持把嵌套类型通过寄存器传递。

现在来到合并后的清理步骤 ❻。由于我们并不支持好几种类型，所以这个步骤我们只会实现一部分。如果任何一个八字节组是通过内存传递的，或者 X87UP 前面没有 X87，我们就把整个类型都通过内存传递。最后，我们返回算好的类。

#### 对类字段分类

在对类字段分类之前，我们先给 `sdb::type` 增加几个辅助函数，用来识别类类型和引用类型。在 `sdb/include/libsdb/type.hpp` 中声明它们：

```cpp
namespace sdb {
    class type {
    public:
        --snip--
        bool is_class_type() const;
        bool is_reference_type() const;
        --snip--
    };
}
```

在 `sdb/src/type.cpp` 中定义它们：

```cpp
bool sdb::type::is_class_type() const {
    if (!is_from_dwarf()) return false;
    auto stripped = strip_cv_typedef().get_die();
    auto tag = stripped.abbrev_entry()->tag;
    return tag == DW_TAG_class_type or
        tag == DW_TAG_structure_type or
        tag == DW_TAG_union_type;
}

bool sdb::type::is_reference_type() const {
    if (!is_from_dwarf()) return false;
    auto stripped = strip_cv_typedef().get_die();
    auto tag = stripped.abbrev_entry()->tag;
    return tag == DW_TAG_reference_type or
        tag == DW_TAG_rvalue_reference_type;
}
```

这些辅助函数会去掉类型上的限定符，并检查它的标签是否属于预期的那几个之一。现在我们可以实现 `classify_class_field` 了，它应当递归地对该类型的字段进行分类，并把每个八字节组的类合并在一起：

```cpp
namespace {
    void classify_class_field(
          const sdb::type& type,
          const sdb::die& field,
          std::array<sdb::parameter_class, 2>& classes,
          int bit_offset) {
        auto bitfield_info = field.get_bitfield_information(type.byte_size());
        auto field_type = field[DW_AT_type].as_type();

        auto bit_size = bitfield_info ?
            bitfield_info->bit_size :
            field_type.byte_size() * 8;
        auto current_bit_offset = bitfield_info ?
            bitfield_info->bit_offset + bit_offset :
            field[DW_AT_data_member_location].as_int() * 8 + bit_offset;
        auto eightbyte_index = current_bit_offset / 64;

        if (field_type.is_class_type()) {
            for (auto child : field_type.get_die().children()) {
                if (child.abbrev_entry()->tag == DW_TAG_member and
                    child.contains(DW_AT_data_member_location) or
                    child.contains(DW_AT_data_bit_offset)) {
                    classify_class_field(type, child, classes, current_bit_offset);
                }
            }
        }
        else {
            auto field_classes = field_type.get_parameter_classes();
            classes[eightbyte_index] = merge_parameter_classes(
                classes[eightbyte_index], field_classes[0]);

            if (eightbyte_index == 0) {
                classes[1] = merge_parameter_classes(classes[1], field_classes[1]);
            }
        }
    }
}
```

因为这个字段可能是位域（bitfield），所以我们先尝试获取它的位域信息。为了方便，我们也提取出字段的类型。

字段的位大小可能存于位域信息里；如果没有，我们可以通过把字段的字节大小乘以八来算出来。类似地，我们在所分类的实参里当前的位偏移，等于 `bit_offset` 实参加上：要么是位域的偏移，要么是字段的字节偏移乘以八。而这个字段所属的八字节组下标（0 或 1），就是把当前位偏移除以一个八字节组的大小（64 比特）的结果。

如果这个字段本身是一个类类型 ❶，我们就递归地对它的字段分类。我们遍历该类的非静态数据成员，用成员以及被传递实参里外层类的当前位偏移去调用 `classify_class_field`。

如果这个字段不是类类型 ❷，我们就对它分类，并用一个我们接下来要写的 `merge_parameter_classes` 函数，把它的参数类和我们已经算出来的类合并。我们总是把这个字段的第一个参数类，与它所归属的八字节组里当前的参数类合并 ❸。不过，这个字段也可能横跨 2 个八字节组，所以如果它属于第一个八字节组，我们也要合并第二个参数类 ❹。

在着手实现我们已经声明过的其他成员函数之前，先来实现 `merge_parameter_classes`。这个函数就是前文第 644 页"参数分类"一节里那个合并算法的直译：

```cpp
namespace {
    sdb::parameter_class merge_parameter_classes(
          sdb::parameter_class lhs, sdb::parameter_class rhs) {
        using namespace sdb;
        if (lhs == rhs) return lhs;

        if (lhs == parameter_class::no_class) return rhs;
        if (rhs == parameter_class::no_class) return lhs;

        if (lhs == parameter_class::memory or
            rhs == parameter_class::memory) {
            return parameter_class::memory;
        }

        if (lhs == parameter_class::integer or
            rhs == parameter_class::integer) {
            return parameter_class::integer;
        }

        if (lhs == parameter_class::x87 or
            rhs == parameter_class::x87 or
            lhs == parameter_class::x87up or
            rhs == parameter_class::x87up or
            lhs == parameter_class::complex_x87 or
            rhs == parameter_class::complex_x87) {
            return parameter_class::memory;
        }

        return parameter_class::sse;
    }
}
```

这个函数对我们之前讨论过的那个文字版算法做了相当直接的翻译。

#### 检查调用平凡性

现在我们可以回过头来实现前面声明过的 `is_non_trivial_for_calls` 函数了。这个函数返回该类型是否为 NTFPOC：

```cpp
bool sdb::type::is_non_trivial_for_calls() const {
    auto stripped = strip_cv_typedef().get_die();
    auto tag = stripped.abbrev_entry()->tag;
    if (tag == DW_TAG_class_type or
        tag == DW_TAG_structure_type or
        tag == DW_TAG_union_type) {
        for (auto& child : stripped.children()) {
            if (child.abbrev_entry()->tag == DW_TAG_member and
                child.contains(DW_AT_data_member_location) or
                child.contains(DW_AT_data_bit_offset)) {
                if (child[DW_AT_type].as_type().is_non_trivial_for_calls()) {
                    return true;
                }
            }
            if (child.abbrev_entry()->tag == DW_TAG_inheritance) {
                if (child[DW_AT_type].as_type().is_non_trivial_for_calls()) {
                    return true;
                }
            }
            if (child.contains(DW_AT_virtuality) and
                child[DW_AT_virtuality].as_int() != DW_VIRTUALITY_none) {
                return true;
            }
            if (child.abbrev_entry()->tag == DW_TAG_subprogram) {
                if (is_copy_or_move_constructor(*this, child)) {
                    if (!child.contains(DW_AT_defaulted) or
                        !child[DW_AT_defaulted].as_int() != DW_DEFAULTED_in_class) {
                        return true;
                    }
                }
                else if (is_destructor(child)) {
                    if (!child.contains(DW_AT_defaulted) or
                        !child[DW_AT_defaulted].as_int() != DW_DEFAULTED_in_class) {
                        return true;
                    }
                }
            }
        }
    }
    if (tag == DW_TAG_array_type) {
        return stripped[DW_AT_type].as_type().is_non_trivial_for_calls();
    }
    return false;
}
```

对于类类型和联合类型，我们遍历所有的子 DIE。如果任何非静态数据成员 ❶ 或基类 ❷ 是 NTFPOC，我们就返回 `true`。如果该类型拥有任何虚数据成员或虚基类（由值为 `DW_VIRTUALITY_virtual` 或 `DW_VIRTUALITY_pure_virtual` 的 `DW_AT_virtuality` 成员表示），我们也返回 `true` ❸。如果该类型有一个未被默认（defaulted）的拷贝/移动构造函数或析构函数子节点，我们同样返回 `true` ❹。注意，虽然 `DW_AT_defaulted` 是 DWARF 5 规范的一部分，但 GCC 在 DWARF 4 模式下仍然会省略它。我们接下来会写 `is_copy_or_move_constructor` 和 `is_destructor` 函数。

对于数组类型 ❺，我们返回该数组的元素类型是否为 NTFPOC。

#### 识别构造函数与析构函数

我们来实现 `is_copy_or_move_constructor` 和 `is_destructor`，它们用来识别那些要么是拷贝/移动构造函数、要么是析构函数的函数。我们先从后者开始，因为它简单得多：

```cpp
namespace {
    bool is_destructor(const sdb::die& func) {
        auto name = func.name();
        return name and
            name.value().size() > 1 and
            name.value()[0] == '~';
    }
}
```

我们返回这个函数是否有一个以波浪号开头的名字，因为只有析构函数才会这样。

接下来，我们考虑拷贝和移动构造函数。要快速而简单地识别它们并没有什么好办法。如果一个函数与类型同名、并且有两个形参——一个是指向该类型的指针、另一个是指向该类型的左值或右值引用——我们就认为它是一个拷贝或移动构造函数。实现如下：

```cpp
namespace {
    bool is_copy_or_move_constructor(
          const sdb::type& class_type, const sdb::die& func) {
        auto class_name = class_type.get_die().name();
        if (class_name != func.name()) return false;

        int i = 0;
        for (auto child : func.children()) {
            if (child.abbrev_entry()->tag == DW_TAG_formal_parameter) {
                 if (i == 0) {
                     auto type = child[DW_AT_type].as_type();
                     if (type.get_die().abbrev_entry()->tag != DW_TAG_pointer_type)
                         return false;
                     if (type.get_die()[DW_AT_type].as_type().strip_cv_typedef() != class_type)
                         return false;
                 }
                 else if (i == 1) {
                     auto type = child[DW_AT_type].as_type();
                     auto tag = type.get_die().abbrev_entry()->tag;
                     if (tag != DW_TAG_reference_type and
                         tag != DW_TAG_rvalue_reference_type)
                         return false;
                     auto ref = type.get_die()[DW_AT_type].as_type().strip_cv_typedef();
                     if (ref != class_type)
                         return false;
                 }
                 else {
                     return false;
                 }
            }
            ++i;
        }
        return i == 2;
    }
}
```

我们先确保类和函数同名。然后我们遍历函数 DIE 的子节点，从而访问到它的各个形参。如果第一个形参不是指向类类型的指针，我们就返回 `false`；如果第二个形参不是指向类类型的引用，我们也返回 `false`；如果形参多于两个，我们同样返回 `false`。否则，我们就返回 `true`。

#### 检查未对齐的字段

我们最后要实现的函数是 `alignment` 和 `has_unaligned_fields`，它们用来检查一个类型的字段是否对齐正确。SYSV ABI 规定了一个类型的预期对齐。类类型应当与它对齐要求最严格（即对齐边界最大）的那个成员对齐；数组应当与其元素类型对齐；其他类型则应当与自己的字节大小对齐。`alignas` 说明符可以加强一个类型的对齐要求，但为了简单起见，我们忽略这种可能性。我们来实现 `alignment`，以反映上述规则：

```cpp
std::size_t sdb::type::alignment() const {
    if (!is_from_dwarf()) {
        return byte_size();
    }
    if (is_class_type()) {
        std::size_t max_alignment = 0;
        for (auto child : get_die().children()) {
            if (child.abbrev_entry()->tag == DW_TAG_member and
                child.contains(DW_AT_data_member_location) or
                child.contains(DW_AT_data_bit_offset)) {
                auto member_type = child[DW_AT_type].as_type();
                if (member_type.alignment() > max_alignment) {
                    max_alignment = member_type.alignment();
                }
            }
        }
        return max_alignment;
    }
    if (get_die().abbrev_entry()->tag == DW_TAG_array_type) {
        return get_die()[DW_AT_type].as_type().alignment();
    }
    return byte_size();
}
```

如果类型是内建的，我们就返回该类型的字节大小。如果它是类类型，我们就遍历该类型的非静态成员，找到对齐要求最大的那一个，并返回那个对齐值。如果类型是数组，我们就返回其元素类型的对齐。否则，我们就返回该类型的字节大小。

`has_unaligned_fields` 函数应当检查该类的任何成员是否没有处于预期的对齐位置。例如，如果用户用 `#pragma pack` 定义了一个类，以避免字段之间的填充，就可能出现这种情况。实现如下：

```cpp
bool sdb::type::has_unaligned_fields() const {
    if (!is_from_dwarf()) {
        return false;
    }
    if (is_class_type()) {
        for (auto child : get_die().children()) {
            if (child.abbrev_entry()->tag == DW_TAG_member and
                child.contains(DW_AT_data_member_location)) {
                auto member_type = child[DW_AT_type].as_type();
                if (child[DW_AT_data_member_location].as_int() %
                    member_type.alignment() != 0) {
                    return true;
                }
                if (member_type.has_unaligned_fields()) {
                    return true;
                }
            }
        }
    }
    return false;
}
```

如果类型是内建的，我们就返回 `false`。如果它是类类型，我们就遍历非静态成员。如果某个成员的字节偏移没有按照预期的边界对齐，或者该成员本身含有未对齐的字段，我们就返回 `true`。这标志着我们对类型分类的支持全部完成了。

#### 实现实参传递

现在我们可以实现传递函数实参的算法了。我们会在 `sdb/src/target.cpp` 里一个名为 `setup_arguments` 的函数中完成。这个函数相当长、也相当复杂，所以我们分几段来写。

这个函数接收：函数运行于其中的 target、一个代表我们要调用的函数的 DIE、调用它所用的实参、机器里当前的那一组寄存器，以及一个可选的、指向返回值存放位置的虚拟地址。我们先按照调用约定，定义用于整型与 SSE 实参的寄存器序列：

```cpp
namespace {
    void setup_arguments(
          sdb::target& target, sdb::die func,
          std::vector<sdb::typed_data> args,
          sdb::registers& regs,
          std::optional<sdb::virt_addr> return_slot) {
        std::array<sdb::register_id, 6> int_regs = {
            sdb::register_id::rdi,
            sdb::register_id::rsi,
            sdb::register_id::rdx,
            sdb::register_id::rcx,
            sdb::register_id::r8,
            sdb::register_id::r9
        };

        std::array<sdb::register_id, 8> sse_regs = {
            sdb::register_id::xmm0,
            sdb::register_id::xmm1,
            sdb::register_id::xmm2,
            sdb::register_id::xmm3,
            sdb::register_id::xmm4,
            sdb::register_id::xmm5,
            sdb::register_id::xmm6,
            sdb::register_id::xmm7
        };
```

接下来，我们初始化执行分配算法时所需的一些变量：下一个空闲整型寄存器与 SSE 寄存器的下标、一份我们已分配到栈上的实参列表，以及当前的栈指针值。我们还要定义一个 lambda 函数，用于把一个给定的大小向上取整到八字节组的大小：

```cpp
        auto current_int_reg = 0;
        auto current_sse_reg = 0;
        struct stack_arg {
            sdb::typed_data data;
            std::size_t size;
        };
        auto stack_args = std::vector<stack_arg>{};
        auto rsp = regs.read_by_id_as<std::uint64_t>(sdb::register_id::rsp);

        auto round_up_to_eightbyte = [](std::size_t size) {
            return (size + 7) & ~7;
        };
```

我们同时记录栈实参的 typed data 和一个大小，因为它们的尺寸会被向上取整到最接近的八字节组，所以在栈上分配的大小不一定等于实参数据本身的大小。

回想一下，如果函数返回值的参数类是 MEMORY，那么调用者需要分配一块内存来存放返回值，并把指向这块内存的指针作为函数的第一个实参传进去。我们通过把 `current_int_reg` 加一，来记录第一个整型寄存器已经不再空闲，然后把返回槽（return slot）的地址写入那个寄存器，以此处理这一情况。当我们调用 `setup_arguments` 时，对于应当存放在内存里的返回类型，我们会保证 `return_slot` 始终拥有一个有效的地址，所以这里无需检查 `return_slot` 是否为空：

```cpp
        if (func.contains(DW_AT_type)) {
            auto ret_type = func[DW_AT_type].as_type();
            auto ret_class = ret_type.get_parameter_classes()[0];
            if (ret_class == sdb::parameter_class::memory) {
                current_int_reg++;
                regs.write_by_id(int_regs[0], return_slot->addr(), true);
            }
        }
```

> 译者注：上面这段就是隐藏返回值指针（hidden return pointer / sret）机制——当返回类型按 MEMORY 类传递时，调用者把一块返回槽的地址作为第一个整型实参（rdi）传给被调用函数。

处理完返回值之后，我们就可以开始处理实参了。在分配实参之前，我们先对整个实参列表做一遍扫描，把那些应当通过引用传递的实参替换成指向其数据的指针。如果这个要传递的实参本来就位于内存里，我们就传一个指向它所在位置的指针；否则，我们就把它拷贝到栈上，并传一个指向这份拷贝的指针：

```cpp
        auto params = func.parameter_types();
        for (auto i = 0; i < params.size(); ++i) {
            auto& param = params[i];
            auto param_classes = param.get_parameter_classes();

            if (param.is_reference_type()) {
                if (args[i].address()) {
                    args[i] = sdb::typed_data{
                        sdb::to_byte_vec(*args[i].address()),
                        sdb::builtin_type::integer };
                }
                else {
                    rsp -= args[i].value_type().byte_size();
                    rsp &= ~(args[i].value_type().alignment() - 1);
                    target.get_process().write_memory(
                        sdb::virt_addr{ rsp }, args[i].data());
                    args[i] = sdb::typed_data{
                        sdb::to_byte_vec(rsp),
                        sdb::builtin_type::integer };
                }
            }
        }
```

在把值拷贝到栈上之前，我们先把栈指针按照所传递类型的对齐要求对齐 ❶。

现在我们可以开始分配实参了。我们遍历各个实参，把它们分配到栈上或相应的寄存器里：

```cpp
        for (auto i = 0; i < params.size(); ++i) {
            auto& arg = args[i];
            auto& param = params[i];
            auto param_classes = params[i].get_parameter_classes();
            auto param_size = param.byte_size();

            auto required_int_regs = std::count(
                param_classes.begin(), param_classes.end(),
                sdb::parameter_class::integer);
            auto required_sse_regs = std::count(
                param_classes.begin(), param_classes.end(),
                sdb::parameter_class::sse);

         ❶ if (current_int_reg + required_int_regs > int_regs.size() or
                current_sse_reg + required_sse_regs > sse_regs.size() or
                (required_int_regs == 0 and required_sse_regs == 0)) {
                auto size = round_up_to_eightbyte(param_size);
                stack_args.push_back({ args[i], size });
            }
         ❷ else {
                for (auto i = 0; i < param_size; i += 8) {
                    sdb::register_id reg;
                    switch (param_classes[i / 8]) {
                    case sdb::parameter_class::integer:
                        reg = int_regs[current_int_reg++];
                        break;
                    case sdb::parameter_class::sse:
                        reg = sse_regs[current_sse_reg++];
                        break;
                    case sdb::parameter_class::no_class:
                        break;
                    default:
                        sdb::error::send("Unsupported parameter class");
                    }

                    sdb::byte64 data;
                    std::copy(
                        arg.data().begin() + i,
                        arg.data().begin() + i + 8,
                        data.begin());
                    regs.write_by_id(reg, data, true);
                }
            }
        }
```

我们先建几个方便使用的变量，然后算出这个实参需要多少个整型寄存器和 SSE 寄存器。如果它不需要任何寄存器，或者它需要寄存器但可用的寄存器太少了 ❶，我们就必须把这个实参分配到栈上。在这种情况下，我们把实参连同"参数类型大小向上取整到最接近的八字节组"后的尺寸一起，压入 `stack_args` vector。如果我们可以通过寄存器来传递这个实参 ❷，我们就遍历实参里的各个八字节组，为它们各分配一个正确类型的寄存器，然后把实参的数据拷贝进分配好的寄存器。

接下来，我们处理那些应当通过栈传递的实参。SYSV ABI 要求：栈上实参末尾的地址要对齐到 16 字节边界。还要回想一下，栈实参是按从右到左的逆序压栈的。因此，我们要先从栈指针里减去所需的存储字节数，把它对齐到 16 字节边界，然后再拷贝各个实参，使得最左边的实参位于栈顶：

```cpp
        for (auto& [_,size] : stack_args) {
            rsp -= size;
        }
        rsp &= ~0xf;

        auto start_pos = rsp;
        for (auto& [arg,size] : stack_args) {
            target.get_process().write_memory(
                sdb::virt_addr{ start_pos }, arg.data());
            start_pos += size;
        }
```

把栈指针与 `0xf` 的补码做按位与，就把它对齐到了 16 字节边界 ❶。最后，我们按照 varargs 函数的期望，把用掉的 SSE 寄存器数量写入 `rax`：

```cpp
        regs.write_by_id(sdb::register_id::rax, current_sse_reg, true);
        regs.write_by_id(sdb::register_id::rsp, rsp, true);
    }
}
```

我们也更新了栈指针。

#### 读取返回值

一旦我们调用了一个带有返回值的函数，我们可能就需要从寄存器里把返回值取出来。我们来写一个名为 `read_return_value` 的函数来完成这件事。

回想一下，我们希望用户在求值完一个表达式之后，能够用编号的变量（例如 `$0`、`$1`）来引用返回值。这意味着返回值所用的内存必须在整个调试会话期间都保留着。还要回想一下，当返回值被归入 MEMORY 类时，调用者会分配内存来存放返回值。

为了支持所有这些，我们的表达式求值器会为返回值动态分配存储空间，无论它是否属于 MEMORY 类。如果返回值确实属于 MEMORY 类，求值器就会把指向它应当使用的已分配存储的指针，作为返回存储（return storage）传进去。否则，返回值就存放在寄存器里，而把数据拷贝进已分配存储、以便用户之后能够访问，就是 `read_return_value` 的职责了。

`read_return_value` 函数会接收：正在执行的 target、我们所调用函数的 DIE、指向为返回值分配的存储的虚拟地址，以及函数调用之后的寄存器状态。在 `sdb/src/target.cpp` 中实现它：

```cpp
namespace {
    sdb::typed_data read_return_value(
          sdb::target& target, sdb::die func,
          sdb::virt_addr return_slot, sdb::registers& regs) {
        auto ret_type = func[DW_AT_type].as_type();
        auto ret_classes = ret_type.get_parameter_classes();

        bool used_int = false;
        bool used_sse = false;

        if (ret_classes[0] == sdb::parameter_class::memory) {
            auto value = target.get_process().read_memory(
                return_slot, ret_type.byte_size());
            return { sdb::typed_data{
                std::move(value), func[DW_AT_type].as_type(), return_slot } };
        }

        if (ret_classes[0] == sdb::parameter_class::x87) {
            auto data = regs.read_by_id_as<long double>(sdb::register_id::st0);
            auto value = sdb::to_byte_vec(data);
            target.get_process().write_memory(return_slot, value);
            return { sdb::typed_data{
                std::move(value), func[DW_AT_type].as_type(), return_slot } };
        }

        std::vector<std::byte> value;
        for (auto ret_class : ret_classes) {
            if (ret_class == sdb::parameter_class::integer) {
                auto reg = used_int ? sdb::register_id::rdx : sdb::register_id::rax;
                used_int = true;
                auto data = regs.read_by_id_as<std::uint64_t>(reg);
                auto new_value = sdb::to_byte_vec(data);
                value.insert(value.end(), new_value.begin(), new_value.end());
            }
            else if (ret_class == sdb::parameter_class::sse) {
                auto reg = used_sse ? sdb::register_id::xmm1 : sdb::register_id::xmm0;
                used_sse = true;
                auto data = regs.read_by_id_as<sdb::byte128>(reg);
                value = { data.begin(), data.end() };
                target.get_process().write_memory(return_slot, value);
            }
            else if (ret_class != sdb::parameter_class::no_class) {
                sdb::error::send("Unsupported return type");
            }
        }

        target.get_process().write_memory(return_slot, value);
        return { sdb::typed_data{
            std::move(value), func[DW_AT_type].as_type(), return_slot } };
    }
}
```

我们先取出返回类型以及返回类型的类，以方便使用。我们初始化两个布尔值，用来追踪是否已经用过整型或 SSE 寄存器，这样我们才能返回跨越两个整型或两个 SSE 寄存器存放的结构体。

如果第一个类是 MEMORY，返回值已经存放在返回槽里了，所以我们读出这个值并返回它。如果第一个类是 X87，那这个值必定是一个存放在 `st0` 寄存器里的 `long double`。我们读出这个寄存器，把结果写入返回槽，然后返回。

否则，我们就要在整型或 SSE 寄存器里（或者两者兼有）找到返回值。我们初始化一个空的字节 vector 来存放返回值。然后我们遍历各个类。如果当前的类是 INTEGER，那么寄存器就是：如果我们之前已经读过一个整型返回值，就用 `rdx`，否则用 `rax`。我们把 `used_int` 置为 `true`，以确保如果这个函数还要返回另一个整型值，我们能使用正确的寄存器。然后我们从相关寄存器里读出数据，并把它的值插入到整体返回值 vector 的末尾。

我们对 SSE 类执行同样的过程，只是我们从 `xmm1` 或 `xmm0` 中读取，并且从寄存器里读出的是一个 `sdb::byte128` 而不是整数。如果类是其他情况（且不是 NO_CLASS），我们就抛出一个异常。最后，我们把读出的值写入返回槽，并返回我们算出的全部数据。

#### 索引成员函数

我们离"从调试器里调用函数"越来越近了。接下来缺的一块拼图，是把我们创建的底层机制，与 DWARF 信息以及我们的实参分配器联系到一起。不过，我们要做到这一点，还依赖一个用我们现有的 DWARF 支持难以完成的操作：根据一个成员函数的声明，找到它的定义。我们再来为这个操作增加更好的支持。

给 `sdb::dwarf` 增加一个 `get_member_function_definition` 函数，以及一个我们用来把声明映射到其定义的新索引变量。在 `sdb/include/libsdb/dwarf.hpp` 中做如下修改：

```cpp
namespace sdb {
    class dwarf {
    public:
        --snip--
        std::optional<die> get_member_function_definition(
            const sdb::die& declaration) const;
        --snip--
    private:
        --snip--
        mutable std::unordered_map<const std::byte*, index_entry>
        member_function_index_;
        --snip--
    };
}
```

`get_member_function_definition` 函数返回一个代表与所给声明相对应的定义的 DIE（如果找到了的话）。`member_function_index_` 变量把"成员函数声明 DIE 的字节位置"映射到"代表定义 DIE 的索引项"。

成员函数的定义会以几种方式指向它们的声明。最简单的情况是：只有一个 DIE 代表声明，以及一个用 `DW_AT_specification` 属性引用该声明的 DIE 代表定义。不过在某些情况下，编译器会把一个定义的信息拆分到两个 DIE 里，以支持表示内联信息，如图 21-1 所示。

**图 21-1：成员函数 DIE 链**

```text
Declaration DIE


        DW_AT_specification


Partial definition DIE


         DW_AT_abstract_origin


Concrete definition
       DIE
```

在这些情况下，DWARF 信息会把定义的一部分细节存放在一个用 `DW_AT_specification` 属性指向声明的 DIE 里，而把其余的信息存放在一个用 `DW_AT_abstract_origin` 属性指向第一部分信息的 DIE 里。

通过修改 `sdb/src/dwarf.cpp` 中的 `sdb::dwarf::index_die` 函数，为它所找到的、带有 `DW_AT_specification` 或 `DW_AT_abstract_origin` 属性的任何函数添加索引项，来填充成员函数索引：

```cpp
void sdb::dwarf::index_die(const die& current, bool in_function) const {
    --snip--
    if (has_range and is_function) {
        --snip--
    }

    if (is_function) {
        if (current.contains(DW_AT_specification)) {
            index_entry entry{ current.cu(), current.position() };
            member_function_index_.insert(std::make_pair(
                current[DW_AT_specification].as_reference().position(), entry));
        }
        else if (current.contains(DW_AT_abstract_origin)) {
            index_entry entry{ current.cu(), current.position() };
            member_function_index_.insert(std::make_pair(
                current[DW_AT_abstract_origin].as_reference().position(), entry));
        }
    }
    --snip--
}
```

如果当前 DIE 代表一个函数，只要它带有 `DW_AT_specification` 或 `DW_AT_abstract_origin` 属性，我们就创建一个索引项。这个索引项把那个属性所指向的 DIE 的字节位置，映射到一个对应于定义 DIE 的索引项。

在同一个文件里实现 `get_member_function_definition`：

```cpp
std::optional<sdb::die>
sdb::dwarf::get_member_function_definition(
      const sdb::die& declaration) const {
    index();
    auto it = member_function_index_.find(declaration.position());
    if (it != member_function_index_.end()) {
        cursor cur({ it->second.pos, it->second.cu->data().end() });
        auto die = parse_die(*it->second.cu, cur);
        if (die.contains(DW_AT_low_pc) or die.contains(DW_AT_ranges)) {
             return die;
        }
        return get_member_function_definition(die);
    }
    return std::nullopt;
}
```

首先，我们调用 `index`，以确保 DWARF 信息已经被索引过。然后我们在成员函数索引里查找声明 DIE 的字节位置，如果找到了，就在所得的位置上解析出一个 DIE。如果那个 DIE 带有地址信息，那我们就找到了最终的定义。如果没有，那我们可能正面对一条如前文所述、带有 `DW_AT_abstract_origin` 属性的定义链路。在这种情况下，我们递归地调用 `get_member_function_definition` 来找到那个具体的（concrete）定义。如果我们没有找到任何带地址信息的定义，就返回 `std::nullopt`。

#### 执行高级的 inferior 调用

现在我们可以把所有这些功能整合到一个更高级的 inferior 调用函数里，我们把它命名为 `inferior_call_from_dwarf`。它应当接收：被调试的 target、它要调用的函数的 DIE、调用它所用的实参、要跳回的返回地址，以及执行这次调用的线程。在完成了函数调用之后，如果该函数有返回值，它应当返回这个返回值。

我们会分几段来实现这个函数。把它加到 `sdb/src/target.cpp`：

```cpp
namespace {
    std::optional<sdb::typed_data> inferior_call_from_dwarf(
          sdb::target& target, sdb::die func,
          const std::vector<sdb::typed_data>& args,
          sdb::virt_addr return_addr, pid_t tid) {
        auto& regs = target.get_process().get_registers(tid);
        auto saved_regs = regs;

        sdb::virt_addr call_addr;
        if (func.contains(DW_AT_low_pc) or func.contains(DW_AT_ranges)) {
            call_addr = func.low_pc().to_virt_addr();
        }
        else {
            auto def = func.cu()->dwarf_info()->get_member_function_definition(func);
            if (!def) {
                sdb::error::send("No function definition found");
            }
            call_addr = def->low_pc().to_virt_addr();
        }

        std::optional<sdb::virt_addr> return_slot;
        if (func.contains(DW_AT_type)) {
            auto ret_type = func[DW_AT_type].as_type();
            return_slot = target.inferior_malloc(ret_type.byte_size());
        }

        setup_arguments(target, func, args, regs, return_slot);
        auto new_regs = target.get_process().inferior_call(
            call_addr, return_addr, saved_regs, tid);

        if (func.contains(DW_AT_type)) {
            return read_return_value(
                target, func, *return_slot, new_regs);
        }
        return std::nullopt;
    }
}
```

我们先保存当前的寄存器组，然后找到我们要调用的函数的地址。如果我们拿到的 DIE 带有地址范围信息，我们就用那个信息。否则，它很可能代表一个成员函数声明，于是我们就去查找这个成员函数的定义，并使用它。如果这一步失败了，我们就抛出一个异常。

如果函数有返回值，我们就为它分配空间。我们希望用户之后能通过 `$0` 这样的编号变量访问这些返回值，所以我们是动态地为返回值分配存储空间，而不是把它分配在栈上——否则它会在当前表达式求值结束后被回收。

最后，我们为函数调用设置好实参，并执行这次调用。如果函数有返回值，我们就读出它并返回结果；否则，我们返回 `std::nullopt`。

### 求值表达式

我们已经写了相当多的支持代码，现在可以把它全部串起来了。我们表达式求值引擎的主入口将是 `sdb::target::evaluate_expression`。我们还会增加一个数据成员，用于追踪已求值表达式的返回值历史，以及一个用于按索引取回结果的成员函数。在 `sdb/include/libsdb/target.hpp` 中增加它们：

```cpp
namespace sdb {
    class target {
    public:
        --snip--
        struct evaluate_expression_result {
            typed_data return_value;
            std::uint64_t id;
        };
        std::optional<evaluate_expression_result> evaluate_expression(
            std::string_view expr,
            std::optional<pid_t> otid = std::nullopt);

        const typed_data& get_expression_result(std::size_t i) const;

    private:
        --snip--
        mutable std::vector<typed_data> expression_results_;
    };
}
```

`evaluate_expression` 函数接收一个要表达式求值的表达式，以及（可选的）一个要在其上求值的线程。如果所调用的函数有返回值，`evaluate_expression` 就返回这个值，连同赋给该结果的整数下标——用户将能通过 `$1` 这样的变量来访问它。`get_expression_result` 函数接收这个标识符，并返回对相应结果的引用。我们把 `expression_results_` 标记为 `mutable`，是因为 `get_expression_result` 函数可能需要重新读取某个结果槽里的数据——当那个变量作为另一个表达式求值的一部分、以引用的方式传给某个函数时就会出现这种情况。

在 `sdb/src/target.cpp` 中实现这两个成员函数，先从 `evaluate_expression` 开始：

```cpp
std::optional<sdb::target::evaluate_expression_result>
sdb::target::evaluate_expression(
      std::string_view expr, std::optional<pid_t> otid) {
    auto tid = otid.value_or(process_->current_thread());
    auto pc = get_pc_file_address(tid);

    auto paren_pos = expr.find('(');
    if (paren_pos == std::string::npos) {
        sdb::error::send("Invalid expression");
    }

    std::string name{ expr.substr(0, paren_pos + 1) };
    auto [variable, funcs] = resolve_indirect_name(name, pc);
    if (funcs.empty()) {
        sdb::error::send("Invalid expression");
    }

    auto entry_point = virt_addr{ process_->get_auxv()[AT_ENTRY] };
    breakpoints_.get_by_address(entry_point).install_hit_handler([&] {
        return false;
    });

    auto arg_string = expr.substr(paren_pos);
    auto args = collect_arguments(
        *this, tid, arg_string, funcs, variable);
    auto func = resolve_overload(funcs, args);
    auto ret = inferior_call_from_dwarf(
        *this, func, args, entry_point, tid);
    if (ret) {
        expression_results_.push_back(*ret);
        return evaluate_expression_result{
            std::move(*ret), expression_results_.size() - 1
        };
    }
    return std::nullopt;
}
```

首先，我们算出要在哪个线程上运行，并把程序计数器取为文件地址。我们在指令里找到第一个左括号，如果找不到就抛出一个异常。要调用的函数名（在成员函数的情况下可能是间接的）是表达式的一个子串，从表达式开头一直取到括号位置。注意，我们在把括号位置传给 `substr` 时加了 1，因为它期望的是大小，而不是结束下标。我们解析函数的名字，如果没有找到，就抛出一个异常。

就像在 `inferior_malloc` 里那样，我们替换掉入口点断点的命中处理器，这样我们就能把入口点用作这次函数调用的返回地址。

我们在从第一个左括号开始、一直到表达式结尾的子串里找到函数的实参。我们把这个子串传给 `collect_arguments`，以取回所有实参的值与类型。基于这些细节，我们为要调用的函数做重载决议。然后我们调用这个函数，并保存任何返回值——我们把它压入 `expression_results_` 的末尾，并连同它的结果下标一起返回。否则，我们就返回 `std::nullopt`。接下来，我们来实现 `get_expression_result`：

```cpp
const sdb::typed_data& sdb::target::get_expression_result(
      std::size_t i) const {
    auto& res = expression_results_[i];
    auto new_data = process_->read_memory(
        *res.address(), res.value_type().byte_size());
    res = typed_data{
        std::move(new_data), res.value_type(), res.address() };
    return res;
}
```

我们取出对所求表达式结果的引用。因为在表达式被执行之后，内存里的值可能已经改变了——用户可能会把这个结果以引用的方式传给某个会修改它的函数调用。因此，在返回数据之前，我们要从内存里重新读一次这个值。

### 把表达式求值暴露给用户

剩下要做的，就是把这项新功能暴露给用户，并测试它。在 `sdb/tools/sdb.cpp` 里，给 `handle_command` 增加一个分支，以支持一个新的 `expression <expression>` 命令：

```cpp
namespace {
    void handle_command(std::unique_ptr<sdb::target>& target,
          std::string_view line) {
        --snip--
        else if (is_prefix(command, "expression")) {
            auto expr = line.substr(line.find(' ') + 1);
            auto ret = target->evaluate_expression(expr);
            if (ret) {
                auto str = ret->return_value.visualize(target->get_process());
                fmt::print("${}: {}\n", ret->id, str);
            }
        }
        --snip--
    }
}
```

要执行的表达式，是所输入命令行中、在 `expression` 命令名之后的那个空格字符之后的子串。我们对这个表达式求值，如果它有返回值，就把它可视化。

### 测试求值器

这是全书代码量最大的一章，但你的所有工作马上就要结出果实了。因为这是最后一个写程序的章节，我不会再一步步地讲解如何添加自动化测试，因为除非你自己扩展这个项目，否则你再没有机会把代码改坏了。取而代之，我会带着你走几个手动测试的场景。不过，我们还是需要对现有测试做几处修改，好让它们能编译通过。

在 `sdb/test/tests.cpp` 中，修改所有用到 `resolve_indirect_name` 的代码，让它们在做任何其他事情之前先取出 `variable` 成员：

```cpp
TEST_CASE("Global variables", "[variable]") {
    --snip--
    auto name_vis = name.variable->visualize(proc);
    --snip--
    auto cats_vis = cats.variable->visualize(proc);
    --snip--
}

TEST_CASE("Local variables", "[variable]") {
    --snip--
    REQUIRE(from_bytes<std::uint32_t>(var_data.variable->data_ptr()) == 1);
    --snip--
    REQUIRE(from_bytes<std::uint32_t>(var_data.variable->data_ptr()) == 2);
    --snip--
    REQUIRE(from_bytes<std::uint32_t>(var_data.variable->data_ptr()) == 3);
}

TEST_CASE("Member pointers", "[variable]") {
    --snip--
    auto data_vis = data_ptr.variable->visualize(proc);
    --snip--
    auto func_vis = func_ptr.variable->visualize(proc);
    --snip--
}
```

所有测试现在应当都能编译并通过。

在 `sdb/test/targets/expr.cpp` 新建一个文件。我们会往这个文件里加几种类型和函数。首先，定义一个带有一些成员函数的 `cat` 类型，再创建几个全局的 `cat` 实例，以及一个通过名字查找 `cat` 的 `get_cat` 函数：

```cpp
#include <iostream>
#include <cstring>
#include <cstdint>
#include <stdexcept>

struct cat {
    const char* name;
    int age;
    void give_command(const char* command);
    void increase_age();
};
void cat::give_command(const char* command) {
    std::cout << name << ", " << command << std::endl;
}
void cat::increase_age() {
    age++;
}

cat marshmallow{ "Marshmallow", 4 };
cat milkshake{ "Milkshake", 4 };
cat lexa{ "Lexa", 8 };

cat get_cat(const char* name) {
    for (auto c : { marshmallow, milkshake, lexa }) {
        if (strcmp(c.name, name) == 0) {
            return c;
        }
    }
    throw std::runtime_error("No cat with that name");
}
```

`give_command` 成员函数会输出一条消息，而 `increase_age` 函数只是把 `age` 成员加一。我们把它们定义在外面（out of line），是为了即使它们没有被使用，也强制编译器为它们生成定义。`get_cat` 函数会把所给的名字与我的几只猫的名字逐一比较，并返回正确的那只。

接下来，定义几个重载函数，它们接收不同类型的实参、把它们打印出来，并原样返回：

```cpp
int print_type(int i) {
    std::cout << "int " << i << '\n';
    return i;
}

double print_type(double d) {
    std::cout << "double " << d << '\n';
    return d;
}

const char* print_type(const char* s) {
    std::cout << "string " << s << '\n';
    return s;
}

char print_type(char c) {
    std::cout << "char " << c << '\n';
    return c;
}
```

我们用到了 `int`、`double`、`const char*` 和 `char`，因为我们支持所有这些内建类型。现在再定义几个不同大小的结构体，以及针对它们的更多 `print_type` 重载：

```cpp
struct small {
    int i, j;
};

struct two_eightbyte {
    std::uint64_t i, j;
};

struct big {
    std::uint64_t i, j, k;
};

small print_type(small s) {
    std::cout << "small " << s.i << ' ' << s.j << '\n';
    return s;
}

two_eightbyte print_type(two_eightbyte t) {
    std::cout << "two_eightbyte " << t.i << ' ' << t.j << '\n';
    return t;
}

big print_type(big b) {
    std::cout << "big " << b.i << ' ' << b.j << ' ' << b.k << '\n';
    return b;
}

small s = { 1, 2 };
two_eightbyte t = { 3, 4 };
big b = { 5, 6, 7 };

int main() {

}
```

我们应当把 `small` 类型放进单个寄存器里传递，把 `two_eightbyte` 类型拆分到两个寄存器里传递，并把 `big` 类型通过内存传递。我们还定义了一个空的 `main` 函数。

编译并启动这个程序。在 `main` 函数里命中一个断点，然后试着对这些不同的函数求值表达式。下面是我在自己的调试器里进行的一段对话，展示了表达式求值应当是什么样子：

```text
$ tools/sdb test/targets/expr
Launched process with PID 13122
sdb> break set main
sdb> c
Thread 13122 stopped with signal TRAP at 0x555555555708, expr.cpp:84
(expr`main) (breakpoint 1)
  82 int main() {
> 84 }
sdb> expr get_cat("Marshmallow")
$0: {
        name: "Marshmallow"
        age: 4
}
sdb> expr $0.give_command("have a nap")
Marshmallow, have a nap
sdb> expr $0.increase_age()
sdb> var read $0
Value: {
        name: "Marshmallow"
        age: 5
}
sdb> expr print_type(42)
int 42
$1: 42
sdb> expr print_type(42.42)
double 42.42
$2: 42.42
sdb> expr print_type('e')
char e
$3: 101
sdb> expr print_type(s)
small 1 2
$4: {
        i: 1
        j: 2
}
sdb> expr print_type(t)
two_eightbyte 3 4
$5: {
        i: 3
        j: 4
}
sdb> expr print_type(b)
bigg 5 6 7
$6: {
        i: 5
        j: 6
        k: 7
}
```

调用 `get_cat` 会返回正确的猫。然后我可以用 `$0` 语法在结果上调用成员函数。调用 `give_command` 打印出了预期的消息，证明传递字符串字面量是可行的；而调用 `increase_age` 正确地把年龄加了 1，这一点我们通过重新读取 `$0` 结果变量做了确认。所有的 `print_type` 调用都工作正常，既打印出了预期的值、也返回了这些值，证明我们既能传递、也能返回这些类型。

### 小结

在本章中，你学习了 SYSV 与 Itanium ABI 的调用约定。然后你实现了一个面向这些调用约定的表达式求值器，让用户能够在运行中的进程里执行简单的函数调用。

现在你已经拥有了一个相当完整的 x64 原生调试器。在下一章里，你会了解到一些进阶主题，如果你想给这个项目增加更多功能，可以去研究和实现它们。

### 自测题

1. Linux 上 C++ 程序的调用约定规定在哪两份文档里？
2. 函数的第一个整型实参是通过哪个寄存器传递的？
3. 对于 varargs 函数，会生效什么特殊的调用约定规则？
4. 在一次函数调用序列中，参数类为 X87 的类型在什么情况下会被放进寄存器？
5. "对调用而言非平凡（NTFPOC）"这个术语指的是什么？
6. 在函数调用之前，实参是以什么顺序压入栈的？
7. 函数调用对栈对齐有什么限制？（答案见附录）



<div class="pagebreak"></div>


## 第 22 章　高级话题

> 本章对应原书第 681–688 页。

> 所有的远翔
> 终将落地
> 重新呼吸清新的空气。

在这一章里，我会介绍一些进阶主题，你可以自己研究并把它们加到你的调试器里。这些功能我并不认为是本书核心概念所必需的部分，而且实现它们可能需要相当多的额外代码。我们将覆盖调试器的客户端-服务器架构用途、「时光回溯」（time-travel）调试、异常捕获点（exception catchpoint）、非停止模式（non-stop mode），以及 follow-fork 模式。

### 远程调试

远程调试（remote debugging）让你可以调试运行在与调试器本身不同的机器上的进程。这对于处理嵌入式系统，以及调试运行在生产机器或不同操作系统上的程序非常有用。它还在高层调试操作和与操作系统、硬件的低层交互之间建立了一道有用的逻辑分界，类似于我们用 `sdb::target` 和 `sdb::process` 类型所做的那道分界。事实上，即便在本地运行（也就是调试器和被调试程序在同一系统时），某些调试器的工作方式也和远程调试场景完全一样。

为了调试远程进程，调试器会在目标机器上启动一个名为调试桩（debug stub）的小型服务器，并通过一个名为 GDB 远程串行协议（GDB remote serial protocol，GDB RSP）的、基于文本的远程协议与这个桩通信。图 22-1 展示了一个远程调试配置的例子。

**图 22-1：一种远程调试架构**

```
                主机（Host machine）                          目标机（Target machine）


                                          GDB RSP
                  调试器（Debugger）                               调试桩（Debug stub）

                                                                 OS 相关的


                                                                        被调试进程（Debugee）
```

主机上运行着调试器进程，它通过 GDB RSP 与目标机器上的调试桩通信。调试桩使用目标机器操作系统特有的技术（例如 Linux 上的 `ptrace`）与被调试进程通信。主机和目标机可以是同一台机器。

GDB RSP 是一种在 GDB 文档中描述的、ASCII 编码的纯文本协议。它用数据包（packet）来传输数据。下面是为设置断点而发送的一个 GDB RSP 数据包示例：

```text
$Z0,400570,1#43
```

`$` 字符标记了数据包的开始。接下来是命令类型；在上面的例子里，它是 `Z0`，指示调试桩设置一个软件断点。命令与操作数之间用逗号分隔。这个数据包有两个操作数：设置断点的地址（`0x400570`）和断点的大小（1 字节）。每个数据包都以一个 `#` 字符和一个校验和结尾，以保证数据没有损坏。

该协议高度可扩展，允许为平台相关或语言相关的操作和查询自定义数据包类型。

### 开发工具通信

许多开发工具需要以编程方式与调试器交互。例如，如果你用 Visual Studio Code 来编辑程序，你可能会想在编辑器内部调试代码，并让它和 GDB 对接。有几种协议促成了这种对接，其中最流行的两种是 GDB 机器接口（GDB Machine Interface，GDB/MI）和调试适配器协议（Debug Adapter Protocol，DAP）。

这两种协议都是基于文本的。它们区别于 GDB RSP 的关键设计点在于抽象层级：GDB RSP 的命令是抽象掉调试器操作系统层的低层操作，而 GDB/MI 和 DAP 支持的是高层的操作，它们以编程方式驱动调试器，而不是通过命令行。例如，GDB RSP 没有在源代码行上设置断点的命令，但 GDB/MI 和 DAP 都有。

在一个调试场景里同时用到 GDB RSP、GDB/MI 和 DAP 的情况，比你想象的要常见得多。例如，如果你用 Visual Studio Code、官方的 C++ 扩展和 LLDB 来调试你的应用，编辑器通过 DAP 与 C++ 扩展通信，扩展通过 GDB/MI 与 LLDB 通信，而 LLDB 即便是本地调试也以客户端-服务器模式工作，所以它通过 GDB RSP 与调试桩通信。

#### GDB 机器接口

GDB/MI 是一种 ASCII 编码的协议，它大体上镜像了命令行界面，但面向的是机器交互。例如，下面是用命令行界面在 `overloaded.cpp` 的第 5 行设置一个临时断点的命令与响应：

```text
(gdb) tbreak -source overloaded.cpp -line 5
Temporary breakpoint 1 at 0x2418: file /home/tartanllama/.vs/sdb/test/
targets/overloaded.cpp, line 5.
```

临时断点（temporary breakpoint）只会被命中一次，随后便被删除。下面是用机器接口实现的等价操作：

```text
-break-insert -t --source overloaded.cpp --line 5
^done,bkpt={number="1",type="breakpoint",disp="del",enabled="y",addr=
"0x0000000000002418",func="print_type(int)",file="/home/tartanllama/.vs/sdb/
test/targets/overloaded.cpp",fullname="/home/tartanllama/.vs/sdb/
test/targets/overloaded.cpp", line="5",thread-groups=["i1"],times="0",
original-location="-source overloaded.cpp -line 5"}
```

GDB/MI 命令倾向于使用标志（例如 `-t`）来指定命令的特殊情况，而不是用单独命名的命令（例如 `tbreak`）。机器接口还会返回更多的上下文信息，这样客户端就无需为了获取新建断点的信息而再发送额外的查询。

命令行和 GDB/MI 命令之间并非一一精确对应，尽管大多数重要命令在两者中都可用。例如，命令行有 `whatis` 命令来打印关于符号的格式化信息，但由于那主要是为了人类可读的输出，GDB/MI 没有 `-what-is` 命令；客户端应当改用 `-symbol-info-XXX` 命令。类似地，GDB/MI 有几个用于查询 MI 驱动对各种 GDB/MI 功能的支持程度的命令，而命令行驱动没有。不过，除了 GDB/MI 命令之外，MI 驱动也接受常规命令行格式的命令，所以客户端始终可以回退到那种格式。

你可以和 GDB 的常规文档一起找到 GDB/MI 的文档。

#### 调试适配器协议

DAP 是一种基于 JSON 的协议，用于在 IDE / 编辑器和调试器之间通信。虽然 GDB 和 GDB/MI 主要面向 C、C++、Rust 这类系统编程语言，DAP 设计成与语言无关，意在支持任何编程范式。

所有 DAP 消息都以前置的内容长度（content length）开头，其格式由官方规范描述，位于 https://microsoft.github.io/debug-adapter-protocol/。下面是把下一条命令发送给调试器的一个请求示例：

```json
{
    "command": "setBreakpoints",
    "arguments": {
      "source": {
         "name": "overloaded.cpp",
         "path": "sdb/src/test/targets/overloaded.cpp"
      },
      "breakpoints": [
         {
           "line": 5
         }
      ],
      "sourceModified": false
    },
    "type": "request",
    "seq": 3
}
```

`seq` 字段用于标识和排序请求与响应。下面是调试器返回的响应：

```json
{
    "seq": 7,
    "type": "response",
    "request_seq": 3,
    "success": true,
    "command": "setBreakpoints",
    "body": {
        "breakpoints": [
          {
            "id": 1,
            "verified": false,
            "message": "The breakpoint is pending and will be resolved when debugging starts.",
            "line": 5
          }
        ]
    }
}
```

注意 `request_seq` 字段与 `setBreakpoints` 请求的 `seq` 字段相匹配。

如你所见，这种格式比 GDB/MI 啰嗦得多，但它得益于 JSON 无处不在的支持，以及该格式所提供的灵活性。

#### 你应该用哪个

如果你打算为你的调试器添加 IDE 支持，最合适的选择是实现 GDB/MI 接口，因为大多数常见的 C++ 开发环境已经懂得如何说这种协议。你可能会发现，为了让现有 IDE 能够用它来完成常见的调试任务，你需要给你的调试器增加更多功能。

### 线程局部存储

线程局部存储（thread-local storage，TLS）为那些生命周期和可见性都绑定到单个线程的变量提供支持。在 C++ 里，你用 `thread_local` 关键字来声明它们。例如，考虑下面这段代码：

```cpp
#include <iostream>
#include <thread>

int count_calls() {
    thread_local int times_called = 0;
    times_called++;
    return times_called;
}

int main() {
    auto job = []{
        std::cout << count_calls() << '\n'
                  << count_calls() << '\n'
                  << count_calls() << '\n';
    };

    std::thread t1(job);
    std::thread t2(job);
    std::thread t3(job);

    t1.join();
    t2.join();
    t3.join();
}
```

我们定义了一个 `count_calls` 函数，它有一个名为 `times_called` 的线程局部变量。我们每个线程只初始化它一次，方式类似于我们恰好初始化一次函数作用域内声明的 `static` 变量——在控制流第一次到达它们的定义处时初始化一次。然后我们在每次调用时把它递增，并返回新的值。

在 `main` 函数里，我们定义了一个 lambda 函数，它会调用 `count_calls` 三次，每次把结果输出到新的一行。我们创建了三个线程来运行这个任务，并等待它们全部执行完毕。因为 `times_called` 被声明为 `thread_local`，每个线程都得到该变量的自己的副本。这样一来，你会看到序列 1、2、3 被打印三次，可能彼此交错。

ELF 文件把线程局部变量存放在它们的节头（section header）的 `sh_flags` 字段中带有 `SHF_TLS` 标志的特殊节里。未初始化的变量存放在 `.tbss` 节，已初始化的变量存放在 `.tdata` 节。这两者分别类似于 `.bss` 和 `.data` 节。类似地，引用了线程局部数据的段（segment）的程序头（program header）其类型为 `PT_TLS`。

引用线程局部变量的符号在 ELF 文件中具有 `STT_TLS` 符号类型。它们的符号值不是一个文件地址，而是从它们所属线程的 TLS 块（TLS block）起始处算起的偏移量。`.tbss` 节总是紧接在 `.tdata` 节之后加载，所以调试器不需要知道一个线程局部变量属于哪个节，只需要知道它从 TLS 块起始地址起的偏移量。

当程序运行时，`fs` 寄存器存放着当前执行线程的 TLS 块的地址。C++ 运行时负责处理这种存储，所以你不需要做什么特别的事情去追踪它。这个寄存器给了调试器它所需要了解的最后一点信息，使它能够读取线程局部变量。调试器读取 `fs` 寄存器，加上该变量的 TLS 块偏移量，然后读取结果。

DWARF 调试信息用 DWARF 表达式指令 `DW_OP_form_tls_address` 来处理 TLS，该指令弹出栈顶的值，并将其加到本线程的 TLS 块的地址上。

### 时光回溯调试

支持时光回溯调试（time-travel debugging）的工具让你可以倒回你的程序，从而让你在难以确定如何复现错误状态（例如调试带有潜在竞态条件（race condition）的多线程程序）的棘手情况下更容易找到 bug。

不同的工具在实现这个功能时采取了不同的思路，各自有着不同的权衡。WinDbg 在调试器内部运行一个模拟器，捕获程序的所有行为，这使得它非常精确、易于使用，即便面对复杂的多线程应用也如此，代价则是显著的运行时开销。UndoDB 对代码进行插桩，并创建轻量级快照，只捕获非确定性部分（例如系统调用、原子内存访问和 I/O）。Mozilla 的 rr 工具使用硬件性能计数器来建立对程序执行的理解，其运行时开销极低，但代价是强制程序在单线程上执行。

如果你想更详细地了解时光回溯调试，这些项目都发布了讲述实现细节的视频，而且 rr 是开源的，所以你可以阅读它的代码。

### 异常捕获点

我们在第 10 章实现了对系统调用捕获点（syscall catchpoint）的支持，但还有另外几种你可以实现的捕获点（catchpoint）类型。例如，每当一个 C++ 异常被抛出或捕获时就让程序停住，然后打印关于它的信息，这可能会很有用。

Itanium C++ ABI 规定了 Linux 上 C++ 异常处理的规则。当抛出一个异常时，C++ 运行时会调用 `__cxa_throw` 函数，它的签名如下：

```cpp
void __cxa_throw (
    void *thrown_exception, std::type_info *tinfo, void (*dest) (void *) );
```

`thrown_exception` 参数指向正在被抛出的异常的数据，`tinfo` 参数指向描述该异常动态类型（dynamic type）的 `std::type_info` 对象，而 `dest` 参数指向代码在抛出的异常对象被处理掉之后应当调用以销毁它的析构函数。

通过在 `__cxa_throw` 上设置断点，调试器可以收到有关被抛出异常的通知。基于该函数的参数，它可以检索异常的数据，并按照动态类型信息加以解释，从而把它呈现给用户。

类似地，当异常被捕获时，运行时会调用 `__cxa_begin_catch` 函数，它的签名如下：

```cpp
void *__cxa_begin_catch ( void *exceptionObject );
```

这个函数接受一个指向正在被捕获的异常的指针。为了检索这个异常的类型信息，调试器可以从与之匹配的 `__cxa_throw` 函数那里追踪它。

### 非停止模式

回想一下第 18 章，大多数调试器运行在全停模式（all-stop mode）下，意思是只要任意一条线程停住，它们就会停住所有线程。某些操作系统，尤其是 Windows，默认运行在全停模式下。然而 Linux 运行在非停止模式（non-stop mode）下，在这种模式下，一些线程可以继续运行，而另一些被停住。我们通过在发生停止时手动停住任何正在运行的线程，强制它运行在全停模式。

GDB 允许用户用 `set non-stop on` 命令来设置非停止模式。你也可以在调试器里支持类似的东西。因为操作系统已经替我们完成了大部分工作，所以支持非停止模式所需的大多数改动涉及调试器如何处理线程。最明显的改动是：当一条线程停住时，不要停住其他线程；但你还需要修改 `continue` 命令，让它只作用于当前线程。

此外，你需要确保不要试图对那些正在运行的线程执行需要该线程处于停止状态的操作，例如读取寄存器。调试器的很多代码都是基于这样一个假设来写的：只要用户在与程序交互，所有线程就都是停止的。所以如果你决定实现非停止模式，就得做大量修改。

### Follow-Fork 模式

当一个程序调用 `fork` 系统调用来派生（spawn）一个新进程时，调试器会保持附加到原始进程上。有时，用户会想要改为调试新派生出来的进程。某些调试器，例如 GDB，在 follow-fork 模式下支持这一点。例如，用户可以执行 `set follow-fork-mode child` 命令，从而调试子进程而不是父进程。

幸运的是，`ptrace` 支持追踪对 `fork` 的调用。如果你在一个 `PTRACE_SETOPTIONS` 请求中设置了 `PTRACE_O_TRACEFORK` 选项，那么当一个进程调用 `fork` 时，新进程会以一个 `SIGSTOP` 被停住，并且 `ptrace` 会开始追踪它。

如果新进程调用了 `exec`，它很可能会开始执行一个完全不同的程序，所以你必须把当前已加载的 ELF 和 DWARF 文件集替换成新的文件。你可以通过在 `ptrace` 中设置 `PTRACE_O_TRACEEXEC` 选项来追踪对 `exec` 的调用。

### 小结

在这一章里，你粗略地领略了一些可以加到调试器里的额外功能。你了解了调试器如何使用客户端-服务器架构来支持本地和远程调试，并探索了调试器用来在时间里穿梭的一些技术。你也体会了如何追踪 C++ 异常、实现非停止调试，以及跟踪被 `fork` 出来的进程。

如果你读到了这里，你现在对调试器的了解已经超过了业内绝大多数人。希望你喜欢这段旅程，并且能够在日常工作中把其中一些思想和技巧付诸实践。


## 附录：自测题答案

> 本附录对应原书第 689–694 页。各章题目编号与正文「自测题（Check Your Knowledge）」小节一一对应。

### 第 2 章：编译与计算机体系结构

1. ELF
2. DWARF
3. 用户空间（user space）
4. 系统调用（syscall）
5. SIGINT
6. 程序计数器（program counter）或指令指针（instruction pointer）
7. 操作码（opcode）与操作数（operand）
8. 汇编器（assembler）
9. 0x11, 0xba, 0x5e, 0xba

### 第 3 章：附加到进程

1. `fork` 与 `exec` 系统调用
2. `ptrace`
3. `waitpid`

### 第 4 章：管道、procfs 与自动化测试

1. 进程间（inter-process）
2. 64KiB
3. 设置额外的标志
4. proc 文件系统（procfs）
5. `stat` 文件

### 第 5 章：寄存器

1. GPR、x87、MMX、SSE、SSE2、AVX、AVX-512 和调试寄存器
2. `rip`
3. 以 e 前缀
4. MMX 与 x87
5. SysV ABI
6. Marshmallow、Milkshake 和 Lexa
7. `long double`
8. 除 GPR 和调试寄存器以外的任何寄存器
9. IEEE 754

### 第 6 章：用 x64 汇编测试寄存器

1. 四字（quadword）
2. `.` 与 `:`
3. `.text`
4. `rax`
5. x87
6. `.asciz`

### 第 7 章：软件断点

1. 我们用调试寄存器来设置硬件断点，而设置软件断点则是通过修改被调试进程（inferior）正在运行的代码来实现。软件断点没有数量限制，但硬件断点可以用在某些安全场景下，而软件断点在这些场景下无法使用。
2. `PTRACE_PEEKDATA` 与 `PTRACE_POKEDATA`
3. `int3`
4. 通过在 `file` 工具的输出里查找 "pie executable" 或 "shared object"
5. 通过以 `ADDR_NO_RANDOMIZE` 调用 `personality` 函数
6. `maps` 文件

### 第 8 章：内存与反汇编

1. 它们每次操作一个字（word）。
2. 把机器码转换成人类可读的汇编
3. 15

### 第 9 章：硬件断点与观察点

1. 4
2. `DR7`
3. 跟踪该地址处的值，设置一个读/写停止点（stop point），并吞掉任何在该地址处的值发生了变化时的陷阱。
4. 当被调试进程（inferior）修改它自己的代码，或者尝试检测软件断点时。

### 第 10 章：信号与系统调用

1. 信号（signal）
2. SIGINT
3. 能够被安全地中断和恢复、而不会引发问题的函数
4. `setpgid`
5. `DR6`
6. `PTRACE_SYSCALL`

### 第 11 章：目标文件

1. 可执行文件、共享库、静态库、核心转储（core dump）
2. ELF 的节（section）表示与链接相关的信息；段（segment）表示与加载和执行相关的信息。
3. `mmap`
4. 一个以空字符结尾的字符串列表，其中每个字符串由它在字符串表中的字节偏移量来表示。
5. 一个标识符/值对的数组，操作系统内核用它来向用户空间提供关于某个进程的信息。

### 第 12 章：调试信息

1. DWARF 信息项（DWARF information entry）
2. 否
3. `.debug_info`
4. 把 DIE 之间共同的结构抽取出来
5. 以节省空间的方式对变长整数进行编码
6. 常规项、基地址选择器（base address selector）和列表结束指示符

### 第 13 章：行表

1. 为了节省空间
2. 标准、扩展和特殊
3. 在单个操作码里同时推进当前行和地址，并发出一行矩阵。
4. 该条目所适用的程序计数器值；与那个程序计数器值相对应的源文件、行和列；该条目是表示一个新语句、开始一个基本块（basic block）、结束一个序列、结束一个函数序言（prologue）还是开始一个函数尾声（epilogue）；以及一个判别值（discriminator value）。

### 第 14 章：源码级断点与单步

1. 一种编译器优化，把函数体粘贴到调用点处。
2. `DW_TAG_inlined_subroutine`
3. `rbp`，编译器可能选择把它用于其他目的

### 第 15 章：调用帧信息

1. 帧描述项（FDE）和公共信息项（CIE）
2. 以便公共部分可以被复用
3. 栈帧上的一个特定点，我们把它用作其他计算的基地址
4. 16
5. 它提供平台相关和语言相关的信息，以及替代的数据编码方案。
6. SysV ABI 与 LSB

### 第 16 章：栈回溯

1. `undefined`、`register(R)`、`same_value`、`offset(N)`、`val_offset(N)`、`expression(E)` 和 `val_expression(E)`
2. 因为寄存器的值可能无法被恢复
3. `register_and_offset(R,N)` 和 `expression(E)`
4. 在只有一个物理栈帧（physical frame）的地方，可能存在多个逻辑栈帧（logical frame）。

### 第 17 章：共享库

1. ELF 文件的段（segment）
2. `INTERP`
3. 通过在用户空间执行某些系统调用来加速它们
4. 在动态链接器（dynamic linker）内部
5. `NEEDED`
6. 为了让动态链接器能够和那些需要跟踪共享库加载与卸载的工具通信
7. 通过读取 `.dynamic` 节的 `DEBUG` 字段
8. `_dl_debug_state`
9. 调整那些对程序各部分的加载位置敏感的重定位引用，使它们指向相关符号的真实虚拟地址。
10. 使得能够更新位于只读节中的引用，并且通过只更新一个位置来方便地对符号进行重定位。
11. 因为要执行的重定位数量太多，而且指令编码可能也需要被修改。
12. 把函数地址的解析推迟到该函数第一次被调用时才进行的行为。

### 第 18 章：多线程

1. 线程可以共享同一个虚拟地址空间、一组文件描述符和信号处理函数，而进程不能。
2. `clone`
3. `PTRACE_O_TRACECLONE`
4. pthreads
5. 当一个程序的行为依赖于两个或更多线程执行某个动作的时机时
6. 任务目录（task directory）

### 第 19 章：DWARF 表达式

1. 地址、寄存器、隐式、空、复合和位置列表
2. 范围列表（range list）
3. `DW_OP_pick`
4. `DW_OP_call_ref`

### 第 20 章：变量与类型

1. `DW_AT_bit_offset` 属性存储的是「成员对齐存储的最高有效位」与「真实数据的最高有效位」之间的位距离，而 `DW_AT_data_bit_offset` 属性存储的是从外层类型的起始处到数据起始处的位距离。
2. 用 `DW_TAG_subrange_type` 类型的 DIE
3. 为了支持多重继承

### 第 21 章：表达式求值

1. SysV 与 Itanium ABI
2. `rdi`
3. 所使用的向量寄存器（vector register）的数量必须通过 `al` 寄存器来传递。
4. 仅在从一个函数返回时
5. 必须通过隐式引用（invisible reference）在栈上传递的类型
6. 以逆词法顺序（reverse lexical order）
7. 栈参数末尾的地址必须对齐到 16 字节边界。
