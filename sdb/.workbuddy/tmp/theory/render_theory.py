#!/usr/bin/env python3
"""Merge theory parts + render to HTML/PDF."""
import os, sys, markdown
from pygments.formatters import HtmlFormatter

BASE = '/home/hermes/Documents/Workspace/MyLearning/sdb'
T = os.path.join(BASE, '.workbuddy/tmp/theory')
OUT_DIR = os.path.join(BASE, 'Documents')

parts = ['front.md'] + [f'part{i}.md' for i in range(1, 10)]
buf = []
for p in parts:
    txt = open(os.path.join(T, p), encoding='utf-8').read().rstrip()
    buf.append(txt)
    if p != 'front.md':
        buf.append('\n\n---\n')
md_text = '\n\n'.join(buf).rstrip() + '\n'

MD_OUT = os.path.join(OUT_DIR, 'sdb-理论基础手册.md')
open(MD_OUT, 'w', encoding='utf-8').write(md_text)
print('md ->', MD_OUT, len(md_text))

body = markdown.markdown(
    md_text,
    extensions=['tables', 'fenced_code', 'attr_list', 'md_in_html', 'sane_lists',
                'toc', 'codehilite'],
    extension_configs={'codehilite': {'linenums': False, 'guess_lang': False,
                                      'noclasses': False, 'css_class': 'highlight'}},
)
pygments_css = HtmlFormatter(style='friendly').get_style_defs('.highlight')

CSS = """
@page {
  size: A4;
  margin: 18mm 15mm 20mm 15mm;
  @top-center {
    content: string(booktitle);
    font-family: "Noto Sans CJK SC", sans-serif;
    font-size: 8.5pt; color: #888;
  }
  @bottom-center { content: counter(page); font-size: 8.5pt; color: #888; }
}
@page :first {
  @top-center { content: ""; }
  @bottom-center { content: ""; }
}
html { font-size: 10.5pt; }
body {
  font-family: "Noto Sans CJK SC", "Source Han Sans SC", "Noto Sans SC", sans-serif;
  line-height: 1.75; color: #1a1a1a;
  text-align: justify; word-wrap: break-word;
}
h1 { string-set: booktitle content(); font-size: 26pt; text-align: center;
     margin-top: 55mm; border: none; color: #111; }
h1 + h3 { text-align: center; font-size: 14pt; color: #555; border: none; margin-bottom: 22mm; }
h2 { break-before: page; break-after: avoid; font-size: 19pt; color: #0b3d62;
     border-bottom: 2px solid #0b3d62; padding-bottom: 6px; margin-top: 0; }
h3 { break-after: avoid; font-size: 14.5pt; color: #14496d; margin-top: 22px; }
h4 { break-after: avoid; font-size: 12.5pt; color: #1d5b85; margin-top: 18px; }
h5, h6 { font-size: 11pt; color: #333; }
h2 > *, h3 > * { break-before: avoid; }
p { margin: 0.7em 0; }
blockquote {
  margin: 1em 0; padding: 0.5em 1em; border-left: 4px solid #cfd8dc;
  background: #f7f9fb; color: #455a64;
}
blockquote p { margin: 0.3em 0; }
code {
  font-family: "JetBrains Mono", "Noto Sans Mono", monospace;
  font-size: 8.8pt; background: #f2f4f6; padding: 1px 3px; border-radius: 3px;
  color: #0d3b66; white-space: pre-wrap; word-break: break-word;
}
pre { margin: 0.9em 0; white-space: pre-wrap; word-break: break-all; }
div.highlight {
  background: #fbfbfb; border: 1px solid #e3e6e8; border-radius: 4px;
  padding: 8px 10px; margin: 0.9em 0; break-inside: avoid;
  font-size: 8.8pt; line-height: 1.45;
}
div.highlight pre { white-space: pre-wrap; word-break: break-all; margin: 0; }
table { border-collapse: collapse; width: 100%; margin: 0.9em 0; font-size: 9.0pt;
        break-inside: avoid; }
th, td { border: 1px solid #c8d0d6; padding: 4px 6px; text-align: left;
         vertical-align: top; }
th { background: #eef3f7; font-weight: 600; }
tr:nth-child(even) td { background: #fafbfc; }
ul, ol { padding-left: 1.5em; }
li { margin: 0.25em 0; }
hr { border: none; border-top: 1px solid #ddd; margin: 2em 0; }
strong { color: #000; }
a { color: #0b63a3; text-decoration: none; }
"""

TMPL = """<!DOCTYPE html>
<html lang="zh-CN"><head><meta charset="utf-8"><title>sdb 理论基础手册</title>
<style>{CSS}
{PYG}</style></head><body>
{BODY}
</body></html>"""

html = TMPL.format(CSS=CSS, PYG=pygments_css, BODY=body)
HTML_OUT = os.path.join(OUT_DIR, 'sdb-理论基础手册.html')
open(HTML_OUT, 'w', encoding='utf-8').write(html)
print('html ->', HTML_OUT, len(html))

if '--no-pdf' not in sys.argv:
    from weasyprint import HTML
    PDF_OUT = os.path.join(OUT_DIR, 'sdb-理论基础手册.pdf')
    HTML(string=html, base_url=OUT_DIR).write_pdf(PDF_OUT)
    print('pdf  ->', PDF_OUT, os.path.getsize(PDF_OUT))
