#!/usr/bin/env python3
"""Merge per-chapter Chinese markdown into one book file, and render HTML + PDF."""
import os, re, sys

BASE = '/home/hermes/Documents/Workspace/MyLearning/sdb'
ZH = os.path.join(BASE, 'sdb-zh')

ORDER = [
    ('00-前言.md', True),
    ('00-引言.md', True),
    ('00-术语对照表.md', True),
    ('ch01-项目搭建.md', False),
    ('ch02-编译与计算机体系结构.md', False),
    ('ch03-附加到进程.md', False),
    ('ch04-管道procfs与自动化测试.md', False),
    ('ch05-寄存器.md', False),
    ('ch06-用x64汇编测试寄存器.md', False),
    ('ch07-软件断点.md', False),
    ('ch08-内存与反汇编.md', False),
    ('ch09-硬件断点与观察点.md', False),
    ('ch10-信号与系统调用.md', False),
    ('ch11-目标文件.md', False),
    ('ch12-调试信息.md', False),
    ('ch13-行表.md', False),
    ('ch14-源码级断点与单步.md', False),
    ('ch15-调用帧信息.md', False),
    ('ch16-栈回溯.md', False),
    ('ch17-共享库.md', False),
    ('ch18-多线程.md', False),
    ('ch19-DWARF表达式.md', False),
    ('ch20-变量与类型.md', False),
    ('ch21-表达式求值.md', False),
    ('ch22-高级话题.md', False),
    ('附录-自测题答案.md', False),
]

# 22 chapters -> splits, each 2-3 chapters (unnumbered parts are "front")
SPLIT = {
    'ch04-管道procfs与自动化测试.md': 'break_1',
    'ch08-内存与反汇编.md': 'break_2',
    'ch12-调试信息.md': 'break_3',
    'ch16-栈回溯.md': 'break_4',
    'ch20-变量与类型.md': 'break_5',
    'ch22-高级话题.md': 'break_6',
}


def demote(text):
    out = []
    for ln in text.split('\n'):
        m = re.match(r'^(#+)(\s)', ln)
        if m:
            ln = '#' + ln
        out.append(ln)
    return '\n'.join(out).replace('\n#', '\n##')  # safety no-op; handled above


parts = []
total = 0
for name, is_front in ORDER:
    path = os.path.join(ZH, name)
    text = open(path, encoding='utf-8').read().rstrip() + '\n'
    if is_front:
        # demote every atx heading by one level
        lines = []
        for ln in text.split('\n'):
            m = re.match(r'^(#+)(\s)', ln)
            if m:
                ln = '#' + ln
            lines.append(ln)
        text = '\n'.join(lines)
    parts.append('\n\n<div class="pagebreak"></div>\n\n' if name in SPLIT else '')
    parts.append(text)
    total += len(text)

header = """# BUILDING A DEBUGGER
## Write a Native x64 Debugger from Scratch

> **Sy Brand** 著　|　张（WorkBuddy）译　|　依据 No Starch Press 2025 年第一版（747 页）全本翻译

本书带你从空目录开始，用 C++ 在 Linux 上从零写一个 x64 原生调试器 **sdb**。

本中译本包含：前言与全书目录、引言、术语对照表、第 1–22 章全文、附录自测题答案。
代码、命令、寄存器名、ELF/DWARF 常量一律保留原文；术语以《00-术语对照表》为唯一基准。

---
"""

merged = header + '\n'.join(parts)
out_md = os.path.join(ZH, 'Building-A-Debugger-中文版.md')
open(out_md, 'w', encoding='utf-8').write(merged)
print('merged ->', out_md, len(merged), 'chars')
