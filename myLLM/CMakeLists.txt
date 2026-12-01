cmake_minimum_required(VERSION 3.21)

project(myLLM VERSION 0.1.0 LANGUAGES CXX)

# 本书示例统一使用 C++17。
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 供 clangd / IDE 使用。
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# 默认使用 Release，便于观察向量化带来的性能差异。
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
  set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

message(STATUS "Build type: ${CMAKE_BUILD_TYPE}")
message(STATUS "C++ standard: ${CMAKE_CXX_STANDARD}")

# Eigen 由 vcpkg 提供（见 vcpkg.json）。
# 在 manifest 模式下，CMake 配置阶段会自动安装依赖。
find_package(Eigen3 CONFIG REQUIRED)

# 全书共用的编译警告选项。
add_library(myllm_warnings INTERFACE)
add_library(myllm::warnings ALIAS myllm_warnings)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(myllm_warnings INTERFACE
    -Wall
    -Wextra
    -pedantic
  )
elseif(MSVC)
  target_compile_options(myllm_warnings INTERFACE /W4)
endif()

# 添加一个示例程序：可执行文件统一输出到 build/bin。
function(myllm_add_example name)
  add_executable(${name} ${ARGN})
  target_link_libraries(${name} PRIVATE myllm::warnings Eigen3::Eigen)
  set_target_properties(${name} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin"
  )
endfunction()

# ---------------------------------------------------------------------------
# 第 2 章　用 Modern C++ 编写深度学习代码
# ---------------------------------------------------------------------------

# 编写并编译 C++ 程序
myllm_add_example(ch02_hello_world
  examples/ch02/hello_world.cpp
)

# 使用函数式编程
myllm_add_example(ch02_functional
  examples/ch02/functional.cpp
)

# 理解 mutable Lambda
myllm_add_example(ch02_mutable_lambda
  examples/ch02/mutable_lambda.cpp
)

# C++ 中的矩阵运算
myllm_add_example(ch02_eigen_basics
  examples/ch02/eigen_basics.cpp
)

# 生成随机数
myllm_add_example(ch02_random_numbers
  examples/ch02/random_numbers.cpp
)

# 向量化：单样本逐个计算 vs. 批量矩阵乘法
myllm_add_example(ch02_vectorization
  examples/ch02/vectorization.cpp
)

# 向量化示例开启本机 SIMD 指令集，确保 Eigen 与编译器能生成向量指令。
if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
  target_compile_options(ch02_vectorization PRIVATE -O3 -march=native)
endif()

# ---------------------------------------------------------------------------
# 第 2 章练习
# ---------------------------------------------------------------------------

myllm_add_example(ch02_ex1_flip
  examples/ch02/exercises/ex1_flip.cpp
)
myllm_add_example(ch02_ex2_rotate
  examples/ch02/exercises/ex2_rotate.cpp
)
myllm_add_example(ch02_ex3_kth_smallest
  examples/ch02/exercises/ex3_kth_smallest.cpp
)
