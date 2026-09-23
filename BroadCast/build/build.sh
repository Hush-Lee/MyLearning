#!/bin/sh
# BroadCast 构建脚本
# 用法: ./build.sh [clean]
set -e

BUILD_DIR="$(cd "$(dirname "$0")" && pwd)"
SRC_DIR="$(cd "${BUILD_DIR}/.." && pwd)"

cd "${BUILD_DIR}"

if [ "$1" = "clean" ]; then
	echo ">>> 清理构建缓存"
	rm -rf CMakeCache.txt CMakeFiles
fi

echo ">>> 配置"
cmake "${SRC_DIR}"

echo ">>> 编译"
cmake --build . -j"$(nproc)"

echo ">>> 测试"
ctest --output-on-failure

echo ">>> 完成: ${BUILD_DIR}/src/BroadCast"
