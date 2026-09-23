#!/usr/bin/env python3
"""Split the extracted PDF text into per-chapter source files.
Printed page N -> pages index N+31 (0-based).
"""
import os, re, sys

BASE = os.path.dirname(os.path.abspath(__file__))
RAW = os.path.join(BASE, 'out.txt')
OUT = os.path.join(BASE, 'en')
OFFSET = 31

# (key, printed_start, printed_end_inclusive, title)
SECTIONS = [
    ('front',      -99, 0,   'Front Matter & Introduction'),
    ('intro',      None, None, None),
    ('ch01', 1,   10,  'Project Setup'),
    ('ch02', 11,  24,  'Compilation and Computer Architecture'),
    ('ch03', 25,  50,  'Attaching to a Process'),
    ('ch04', 51,  66,  'Pipes, procfs, and Automated Testing'),
    ('ch05', 67,  96,  'Registers'),
    ('ch06', 97,  126, 'Testing Registers with x64 Assembly'),
    ('ch07', 127, 164, 'Software Breakpoints'),
    ('ch08', 165, 184, 'Memory and Disassembly'),
    ('ch09', 185, 212, 'Hardware Breakpoints and Watchpoints'),
    ('ch10', 213, 246, 'Signals and Syscalls'),
    ('ch11', 247, 282, 'Object Files'),
    ('ch12', 283, 340, 'Debug Information'),
    ('ch13', 341, 370, 'Line Tables'),
    ('ch14', 371, 426, 'Source-Level Breakpoints and Stepping'),
    ('ch15', 427, 448, 'Call Frame Information'),
    ('ch16', 449, 482, 'Stack Unwinding'),
    ('ch17', 483, 512, 'Shared Libraries'),
    ('ch18', 513, 552, 'Multithreading'),
    ('ch19', 553, 590, 'DWARF Expressions'),
    ('ch20', 591, 628, 'Variables and Types'),
    ('ch21', 629, 680, 'Expression Evaluation'),
    ('ch22', 681, 688, 'Advanced Topics'),
    ('appendix', 689, 694, 'Check Your Knowledge Answers'),
    ('glossary', 695, 700, 'Glossary'),
    ('index', 701, 716, 'Index'),
]

pages = open(RAW, encoding='utf-8').read().split('\f')
print('total pages', len(pages))

num_pat = re.compile(r'^\s*(?:\d{1,3}|[ivxlc]{1,7})\s*$')

def clean(page_text):
    lines = page_text.split('\n')
    out = []
    for ln in lines:
        s = ln.rstrip()
        if num_pat.match(s):          # bare page number
            continue
        out.append(s)
    return '\n'.join(out)

def grab(a, b):
    return '\n'.join(clean(pages[i]) for i in range(a, b + 1))

os.makedirs(OUT, exist_ok=True)

# front matter: pages index 0 .. 31 -> but split into prelim + intro + abbreviations
front_idx = None
intro_idx = None
abbr_idx = None
intro_idx = None
abbr_idx = None
for i in range(0, 32):
    p = pages[i]
    if intro_idx is None and 'INTRODUCTION' in p and 'ACKNOWLEDGMENTS' not in p:
        intro_idx = i
    if abbr_idx is None and intro_idx is not None and i > intro_idx and 'ABBREVIATIONS' in p:
        abbr_idx = i

print('intro idx', intro_idx, 'abbr idx', abbr_idx)

def write(name, text):
    path = os.path.join(OUT, name + '.txt')
    with open(path, 'w', encoding='utf-8') as f:
        f.write(text)
    print('%-12s %7d chars %6d words' % (name, len(text), len(text.split())))

# front matter before the introduction (title, TOC, acknowledgments)
write('front', grab(0, intro_idx - 1) if intro_idx else grab(0, 31))
write('introduction', grab(intro_idx, abbr_idx - 1))
write('abbreviations', grab(abbr_idx, 31))

for key, a, b, title in SECTIONS:
    if a is None or key in ('front', 'intro'):
        continue
    write(key, grab(a + OFFSET, b + OFFSET))
