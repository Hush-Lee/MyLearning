#!/bin/bash
# Usage: ocr_range.sh <out_prefix> <start_pdf_page> <end_pdf_page> [parallel]
# Renders gray 150dpi PNGs in .work/img and OCRs them into .work/ocr/<out_prefix>-<page>.txt
# PNGs are deleted after each page is OCRed to keep disk usage low.
set -u
export PDF="/home/hermes/Documents/Workspace/MyLearning/myMuduo/Linux多线程服务端编程：使用muduo C++网络库 (陈硕) (Z-Library).pdf"
export ROOT="/home/hermes/Documents/Workspace/MyLearning/myMuduo"
export TS="$ROOT/.work/tessdata"
export PREFIX="$1"
START="$2"; END="$3"; PAR="${4:-4}"
mkdir -p "$ROOT/.work/img" "$ROOT/.work/ocr"
cd "$ROOT"
seq "$START" "$END" | xargs -P "$PAR" -I{} bash -c '
  p="{}"
  PNG="$ROOT/.work/img/${PREFIX}-${p}.png"
  pdftoppm -f "$p" -l "$p" -gray -r 150 -png "$PDF" "$ROOT/.work/img/${PREFIX}" 2>/dev/null
  ZP=$(printf "%03d" "$p")
  if [ -f "$ROOT/.work/img/${PREFIX}-${ZP}.png" ]; then
    mv "$ROOT/.work/img/${PREFIX}-${ZP}.png" "$PNG"
  fi
  if [ -f "$PNG" ]; then
    TESSDATA_PREFIX="$TS" tesseract "$PNG" "$ROOT/.work/ocr/${PREFIX}-${p}" -l chi_sim --psm 3 2>/dev/null
    rm -f "$PNG"
    echo "ocr ${PREFIX}-${p} done"
  else
    echo "ocr ${PREFIX}-${p} RENDER FAILED"
  fi
'
echo "ALL_DONE ${PREFIX} ${START}-${END}"
