#!/bin/sh
# 编译 learn/ 目录下的所有演示程序
set -e

cd "$(dirname "$0")"

echo ">>> 编译 01_epoll_lt_vs_et"
g++ -std=c++20 -Wall -Wextra -g 01_epoll_lt_vs_et.cpp -o 01_epoll

echo ">>> 编译 02_eventfd_wakeup"
g++ -std=c++20 -Wall -Wextra -g 02_eventfd_wakeup.cpp -o 02_eventfd -pthread

echo
echo "编译完成。运行方式："
echo "  ./01_epoll lt     # 水平触发"
echo "  ./01_epoll et     # 边缘触发"
echo "  ./02_eventfd      # 跨线程唤醒"
