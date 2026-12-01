cmake_minimum_required(VERSION 3.19)
project(sdb LANGUAGES CXX ASM)

include(CTest)

# 依赖查找必须在 add_subdirectory 之前：子目录要用到这里生成的 PkgConfig::libedit
# libedit 是 autotools 项目，只有 libedit.pc，没有 CMake config，所以只能走 pkg-config
find_package(PkgConfig REQUIRED)
pkg_check_modules(libedit REQUIRED IMPORTED_TARGET libedit)

# 第 6 章引入：find_package(fmt CONFIG REQUIRED)
# 第 8 章引入：find_package(zydis CONFIG REQUIRED)
# Catch2 属于测试目录，在 test/CMakeLists.txt 里 find_package(Catch2 CONFIG REQUIRED)

add_subdirectory("src")
add_subdirectory("tools")
if(BUILD_TESTING)
	find_package(Catch2 CONFIG REQUIRED)
	add_subdirectory("test")
endif()  

