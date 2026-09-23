#!/bin/bash
# Usage: ocr_chapter.sh <out_prefix> <start_pdf_page> <end_pdf_page>
# Phase 1: render whole range once with pdftoppm into .work/img/prefix-NNN.png
# Phase 2: OCR pages in parallel (-P4, OMP_THREAD_LIMIT=2), retry each failed page once
# PNGs removed after OCR.
set -u
PDF="/home/hermes/Documents/Workspace/MyLearning/myMuduo/Linux多线程服务端编程：使用muduo C++网络库 (陈硕) (Z-Library).pdf"
ROOT="/home/hermes/Documents/Workspace/MyLearning/myMuduo"
TS="$ROOT/.work/tessdata"
PREFIX="$1"; START="$2"; END="$3"
mkdir -p "$ROOT/.work/img" "$ROOT/.work/ocr"
IMG="$ROOT/.work/img"
OCR="$ROOT/.work/ocr"

echo "[$PREFIX] phase1 render $START-$END"
pdftoppm -f "$START" -l "$END" -gray -r 150 -png "$PDF" "$IMG/$PREFIX" 2>"$ROOT/.work/img/${PREFIX}_render.err"
RC=$?
echo "[$PREFIX] render exit=$RC"
ls "$IMG"/${PREFIX}-*.png 2>/dev/null | wc -l

echo "[$PREFIX] phase2 OCR"
export OMP_THREAD_LIMIT=2
export TESSDATA_PREFIX="$TS"
ls "$IMG"/${PREFIX}-*.png | sort -t- -k2 -n | xargs -P 4 -I{} bash -c '
  f="$1"; pfx="${f##*/}"; pfx="${pfx%.png}"
  TESSDATA_PREFIX="$TESSDATA_PREFIX" tesseract "$f" "'$OCR'/${pfx}" -l chi_sim --psm 3 2>/dev/null
  if [ ! -s "'$OCR'/${pfx}.txt" ]; then
    TESSDATA_PREFIX="$TESSDATA_PREFIX" tesseract "$f" "'$OCR'/${pfx}" -l chi_sim --psm 3 2>/dev/null
  fi
  rm -f "$f"
  if [ -s "'$OCR'/${pfx}.txt" ]; then echo "ok ${pfx}"; else echo "FAIL ${pfx}"; fi
' _ {}
echo "[$PREFIX] ALL_DONE"
